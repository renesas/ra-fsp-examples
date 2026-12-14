"""
cbs_example_win.py
Windows-compatible version using Scapy 2.x with paced sending for steady per-class rates

Requirements:
- Run as Administrator
- Npcap installed (WinPcap compatible mode)
"""

import ctypes
import gc
import sys
import time

# ── Import Scapy safely ────────────────────────────────────────────────────────
try:
    from scapy.all import conf, get_if_list, get_if_hwaddr

    try:
        from scapy.arch.windows import get_windows_if_list
        HAS_WINDOWS_IF_LIST = True
    except ImportError:
        HAS_WINDOWS_IF_LIST = False

except ImportError as e:
    print("[ERROR] Failed to import Scapy")
    print("Details:", e)
    print("Make sure Scapy is installed in the current environment")
    sys.exit(1)

winmm = ctypes.WinDLL("winmm")
kernel32 = ctypes.WinDLL("kernel32")
kernel32.GetCurrentProcess.restype = ctypes.c_void_p
kernel32.GetPriorityClass.argtypes = [ctypes.c_void_p]
kernel32.GetPriorityClass.restype = ctypes.c_uint32
kernel32.SetPriorityClass.argtypes = [ctypes.c_void_p, ctypes.c_uint32]
kernel32.SetPriorityClass.restype = ctypes.c_int


# ── Constants ──────────────────────────────────────────────────────────────────
TEST_DURATION = 10.0  # seconds

# CBS bandwidth limits (percentage of 100 Mbps link) [1][2]
CBS_LIMIT_TRAFFIC_A = 10  # 10% = 10 Mbps
CBS_LIMIT_TRAFFIC_B = 30  # 30% = 30 Mbps

# Paced send rates in Mbps, both above their CBS limits
PACED_RATE_A_MBPS = 15
PACED_RATE_B_MBPS = 45
PACED_BURST_FRAMES = 4          # frames per burst
FRAME_LEN = 1514                # 14 B Ethernet header + 1500 B payload
FRAME_BITS = FRAME_LEN * 8
RESYNC_LIMIT_S = 0.010          # a burst more than 10 ms late restarts from now
SPIN_S = 0.002                  # sleep until 2 ms before the burst time, spin-wait the rest

HIGH_PRIORITY_CLASS = 0x80
TIMER_RESOLUTION_MS = 1


# ── Interface Selection ────────────────────────────────────────────────────────
def select_interface():
    """List only main Ethernet interfaces"""
    print("\n" + "=" * 55)
    print("Available Ethernet Interfaces")
    print("=" * 55)

    ethernet_ifaces = []

    if HAS_WINDOWS_IF_LIST:
        try:
            win_ifaces = get_windows_if_list()

            for iface in win_ifaces:
                name = iface.get('name', '')
                description = iface.get('description', '').lower()
                mac = iface.get('mac', '')

                # Skip filter layers and virtual adapters
                skip_keywords = [
                    'wfp', 'npcap', 'qos', 'filter', 'lightweight',
                    'loopback', 'virtual', 'vpn', 'bluetooth',
                    'vmware', 'virtualbox', 'hyper-v', 'wsl',
                    'teredo', 'isatap', '6to4', 'kernel debug',
                    'wi-fi', 'wifi', 'wireless'
                ]

                if any(kw in description for kw in skip_keywords):
                    continue

                # Skip if MAC is empty or all zeros
                if not mac or mac == '00:00:00:00:00:00':
                    continue

                # Only show Ethernet interfaces
                ethernet_keywords = ['ethernet', 'realtek', 'intel', 'broadcom',
                                    'gigabit', 'usb', 'asix', 'ax88']

                if any(kw in description for kw in ethernet_keywords):
                    ethernet_ifaces.append({
                        'name': name,
                        'description': iface.get('description', 'N/A'),
                        'mac': mac,
                        'guid': iface.get('guid', '')
                    })

            # Display filtered interfaces
            for i, iface in enumerate(ethernet_ifaces):
                print(f"\n  [{i}] {iface['name']}")
                print(f"      MAC: {iface['mac']}")

            if not ethernet_ifaces:
                print("\n  No Ethernet interfaces found!")
                return select_interface_fallback()

            print("\n" + "=" * 55)

            choice = input("\nSelect interface number: ").strip()
            idx = int(choice)
            selected = ethernet_ifaces[idx]
            iface_name = f"\\Device\\NPF_{selected['guid']}"

            return iface_name, selected['mac']

        except Exception as e:
            print(f"Error: {e}")
            return select_interface_fallback()
    else:
        return select_interface_fallback()


def select_interface_fallback():
    """Fallback to basic interface list"""
    ifaces = get_if_list()

    for i, iface in enumerate(ifaces):
        try:
            mac = get_if_hwaddr(iface)
        except:
            mac = "N/A"
        print(f"  [{i}] {iface} ({mac})")

    choice = input("\nSelect interface number: ").strip()
    idx = int(choice)
    selected = ifaces[idx]
    return selected, get_if_hwaddr(selected)


# ── Packet builder ────────────────────────────────────────────────────────────
class CBSTestPacket:
    def __init__(self, mac_dst, mac_src, etype, payload):
        self.mac_dst = bytes.fromhex(mac_dst)
        self.mac_src = bytes.fromhex(mac_src)
        self.etype   = bytes.fromhex(etype)
        self.payload = bytes.fromhex(payload)

    def create_packet(self, repeat):
        return self.mac_dst + self.mac_src + self.etype + self.payload * repeat


# ── Paced sender ──────────────────────────────────────────────────────────────
class SenderSystemState:
    """Raise timer resolution and process priority, disable GC; restore all on exit"""
    def __enter__(self):
        self.proc = kernel32.GetCurrentProcess()
        self.old_priority = kernel32.GetPriorityClass(self.proc)
        self.gc_was_enabled = gc.isenabled()
        winmm.timeBeginPeriod(TIMER_RESOLUTION_MS)
        kernel32.SetPriorityClass(self.proc, HIGH_PRIORITY_CLASS)
        gc.disable()
        return self

    def __exit__(self, exc_type, exc, tb):
        if self.old_priority:
            kernel32.SetPriorityClass(self.proc, self.old_priority)
        winmm.timeEndPeriod(TIMER_RESOLUTION_MS)
        if self.gc_was_enabled:
            gc.enable()
        return False


class PacedStream:
    def __init__(self, label, frame, rate_mbps):
        self.label = label
        self.frame = frame
        self.interval = PACED_BURST_FRAMES * FRAME_BITS / (rate_mbps * 1_000_000)
        self.next_t = 0.0
        self.frames = 0
        self.sec_frames = 0


def paced_send(iface, streams, duration):
    """Send paced bursts of every stream for duration seconds, return elapsed seconds"""
    sock = conf.L2socket(iface=iface)
    try:
        with SenderSystemState():
            t0 = time.perf_counter()
            end = t0 + duration
            for s in streams:
                s.next_t = t0
            next_report = t0 + 1.0
            sec = 0
            while True:
                s = min(streams, key=lambda x: x.next_t)
                if s.next_t >= end:
                    break
                wait = s.next_t - time.perf_counter()
                if wait > SPIN_S:
                    time.sleep(wait - SPIN_S)
                while time.perf_counter() < s.next_t:
                    pass
                now = time.perf_counter()
                if now - s.next_t > RESYNC_LIMIT_S:
                    s.next_t = now
                for _ in range(PACED_BURST_FRAMES):
                    sock.send(s.frame)
                s.frames += PACED_BURST_FRAMES
                s.sec_frames += PACED_BURST_FRAMES
                s.next_t += s.interval
                if now >= next_report:
                    sec += 1
                    parts = [f"{x.label}: {x.sec_frames * FRAME_BITS / 1e6:.2f} Mbps" for x in streams]
                    print(f"  [t={sec:02d}s] " + " | ".join(parts), flush=True)
                    for x in streams:
                        x.sec_frames = 0
                    next_report += 1.0
            elapsed = time.perf_counter() - t0
    finally:
        sock.close()
    return elapsed


# ── Test functions ────────────────────────────────────────────────────────────
def cbs_test(iface, packet, traffic_name, cbs_limit, rate_mbps):
    """Send single traffic type paced for TEST_DURATION seconds"""
    print(f"\nSending {traffic_name} for {TEST_DURATION:.0f} seconds...")
    print("-" * 50)

    pkt = packet.create_packet(1500)
    pkt_size = len(pkt)

    stream = PacedStream(traffic_name, pkt, rate_mbps)
    elapsed = paced_send(iface, [stream], TEST_DURATION)

    # Calculate average throughput
    total_packets = stream.frames
    total_bytes = total_packets * pkt_size
    avg_throughput = (total_bytes * 8) / (elapsed * 1_000_000)
    pps = total_packets / elapsed

    # Print results
    print(f"\n  [INPUT STATISTICS]")
    print(f"  Duration:       {elapsed:.2f} seconds")
    print(f"  Packet size:    {pkt_size} bytes")
    print(f"  Packets sent:   {total_packets:,}")
    print(f"  Total bytes:    {total_bytes:,} bytes")
    print(f"  Avg throughput: {avg_throughput:.2f} Mbps ({pps:,.0f} pps)")
    print(f"\n  [CBS VERIFICATION]")
    print(f"  Input:          {avg_throughput:.2f} Mbps")
    print(f"  CBS limit:      {cbs_limit} Mbps ({cbs_limit}% of 100 Mbps link)")
    print(f"  Expected output: <= {cbs_limit} Mbps (when CBS enabled)")

    if avg_throughput > cbs_limit:
        print(f"  Status:         OK - Input ({avg_throughput:.1f} Mbps) > CBS limit ({cbs_limit} Mbps)")
    else:
        print(f"  Status:         WARNING - Input ({avg_throughput:.1f} Mbps) <= CBS limit ({cbs_limit} Mbps)")
        print(f"                  CBS shaping effect may not be visible")

    print("-" * 50 + "\n")


def cbs_multi_test(iface, packet1, packet2):
    """Send both traffic types paced, each on its own rate"""
    print(f"\nSending Traffic A and B for {TEST_DURATION:.0f} seconds...")
    print("-" * 50)

    pkt1 = packet1.create_packet(1500)
    pkt2 = packet2.create_packet(1500)
    pkt1_size = len(pkt1)
    pkt2_size = len(pkt2)

    stream_a = PacedStream("Traffic A", pkt1, PACED_RATE_A_MBPS)
    stream_b = PacedStream("Traffic B", pkt2, PACED_RATE_B_MBPS)
    elapsed = paced_send(iface, [stream_a, stream_b], TEST_DURATION)

    # Calculate average throughput
    total_packets_a = stream_a.frames
    total_packets_b = stream_b.frames
    total_bytes = total_packets_a * pkt1_size + total_packets_b * pkt2_size
    avg_a = (total_packets_a * pkt1_size * 8) / (elapsed * 1_000_000)
    avg_b = (total_packets_b * pkt2_size * 8) / (elapsed * 1_000_000)
    avg_total = (total_bytes * 8) / (elapsed * 1_000_000)

    # Print results
    print(f"\n  [INPUT STATISTICS]")
    print(f"  Duration:       {elapsed:.2f} seconds")
    print(f"  Traffic A:      {total_packets_a:,} packets, {avg_a:.2f} Mbps")
    print(f"  Traffic B:      {total_packets_b:,} packets, {avg_b:.2f} Mbps")
    print(f"  Total:          {total_bytes:,} bytes, {avg_total:.2f} Mbps")
    print(f"\n  [CBS VERIFICATION]")
    print(f"  Traffic A: Input {avg_a:.2f} Mbps -> Expected output <= {CBS_LIMIT_TRAFFIC_A} Mbps")
    print(f"  Traffic B: Input {avg_b:.2f} Mbps -> Expected output <= {CBS_LIMIT_TRAFFIC_B} Mbps")

    status_a = "OK" if avg_a > CBS_LIMIT_TRAFFIC_A else "WARNING"
    status_b = "OK" if avg_b > CBS_LIMIT_TRAFFIC_B else "WARNING"
    print(f"  Status A:       {status_a} - Input {'>' if avg_a > CBS_LIMIT_TRAFFIC_A else '<='} CBS limit")
    print(f"  Status B:       {status_b} - Input {'>' if avg_b > CBS_LIMIT_TRAFFIC_B else '<='} CBS limit")

    print("-" * 50 + "\n")


# ── Main ──────────────────────────────────────────────────────────────────────
if __name__ == "__main__":
    print("=" * 55)
    print("CBS Test Script")
    print("Credit-Based Shaper Verification Tool")
    print("=" * 55)

    iface, mac = select_interface()

    print(f"\nInterface: {iface}")
    print(f"MAC:       {mac}")
    print(f"Rate:      Traffic A {PACED_RATE_A_MBPS} Mbps, Traffic B {PACED_RATE_B_MBPS} Mbps (burst {PACED_BURST_FRAMES} frames)")
    print(f"Duration:  {TEST_DURATION:.0f} seconds\n")

    # Packets with destination MAC per CBS example [1][2]
    # Traffic A: 44:44:44:00:00:0A -> IPV0 -> CBS 10%
    # Traffic B: 44:44:44:00:00:0B -> IPV1 -> CBS 30%
    pkt1 = CBSTestPacket("44444400000A", "70B3D5340000", "03E8", "11")
    pkt2 = CBSTestPacket("44444400000B", "70B3D5340000", "03E8", "11")

    menu  = "\n[MENU]\n"
    menu += "0: Send Traffic A (CBS limit: 10 Mbps)\n"
    menu += "1: Send Traffic B (CBS limit: 30 Mbps)\n"
    menu += "2: Send Traffic A and B together\n"
    menu += "q: Exit\n"
    menu += "Select: "

    while True:
        choice = input(menu).strip().lower()

        if choice == '0':
            cbs_test(iface, pkt1, "Traffic A", CBS_LIMIT_TRAFFIC_A, PACED_RATE_A_MBPS)
        elif choice == '1':
            cbs_test(iface, pkt2, "Traffic B", CBS_LIMIT_TRAFFIC_B, PACED_RATE_B_MBPS)
        elif choice == '2':
            cbs_multi_test(iface, pkt1, pkt2)
        elif choice == 'q':
            print("Exiting...")
            break
        else:
            print("Invalid selection. Please try again.")
