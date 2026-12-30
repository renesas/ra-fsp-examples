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

FRAME_LEN = 1514                # 14 B Ethernet header + 1500 B payload
FRAME_BITS = FRAME_LEN * 8
DEFAULT_LIMIT_A_MBPS = 10
DEFAULT_LIMIT_B_MBPS = 30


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


# ── Maximum-rate sender ───────────────────────────────────────────────────────
class SenderSystemState:
    """Raise process priority and disable GC; restore both on exit."""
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


class Stream:
    def __init__(self, label, frame):
        self.label = label
        self.frame = frame
        self.frames = 0
        self.sec_frames = 0


def max_rate_send(iface, streams, duration):
    """Send prebuilt frames without pacing for duration seconds."""
    sock = conf.L2socket(iface=iface)
    try:
        with SenderSystemState():
            t0 = time.perf_counter()
            end = t0 + duration
            next_report = t0 + 1.0
            sec = 0
            stream_index = 0
            while time.perf_counter() < end:
                stream = streams[stream_index]
                sock.send(stream.frame)
                stream.frames += 1
                stream.sec_frames += 1
                stream_index = (stream_index + 1) % len(streams)

                now = time.perf_counter()
                if now >= next_report:
                    sec += 1
                    parts = [f"{item.label}: {item.sec_frames * FRAME_BITS / 1e6:.2f} Mbps"
                             for item in streams]
                    print(f"  [t={sec:02d}s] " + " | ".join(parts), flush=True)
                    for item in streams:
                        item.sec_frames = 0
                    next_report += 1.0
            elapsed = time.perf_counter() - t0
    finally:
        sock.close()
    return elapsed


# ── Test functions ────────────────────────────────────────────────────────────
def cbs_test(iface, packet, traffic_name, cbs_limit):
    """Send one traffic type at the maximum rate available to this sender."""
    print(f"\nSending {traffic_name} at maximum rate for {TEST_DURATION:.0f} seconds...")
    print("-" * 50)

    pkt = packet.create_packet(1500)
    pkt_size = len(pkt)
    stream = Stream(traffic_name, pkt)
    elapsed = max_rate_send(iface, [stream], TEST_DURATION)

    total_packets = stream.frames
    total_bytes = total_packets * pkt_size
    avg_throughput = (total_bytes * 8) / (elapsed * 1_000_000)
    pps = total_packets / elapsed

    print(f"\n  [INPUT STATISTICS]")
    print(f"  Duration:       {elapsed:.2f} seconds")
    print(f"  Packet size:    {pkt_size} bytes")
    print(f"  Packets sent:   {total_packets:,}")
    print(f"  Total bytes:    {total_bytes:,} bytes")
    print(f"  Avg throughput: {avg_throughput:.2f} Mbps ({pps:,.0f} pps)")
    print(f"\n  [CBS VERIFICATION]")
    print(f"  Input:          {avg_throughput:.2f} Mbps")
    print(f"  CBS limit:      {cbs_limit:g} Mbps")
    print(f"  Expected output: <= {cbs_limit:g} Mbps (when CBS is enabled)")
    if avg_throughput > cbs_limit:
        print(f"  Status:         OK - Input ({avg_throughput:.1f} Mbps) > CBS limit ({cbs_limit:g} Mbps)")
    else:
        print(f"  Status:         WARNING - Input ({avg_throughput:.1f} Mbps) <= CBS limit ({cbs_limit:g} Mbps)")
        print("                  CBS shaping effect may not be visible")
    print("-" * 50 + "\n")


def cbs_multi_test(iface, packet1, packet2, limit_a, limit_b):
    """Send both traffic types interleaved at the maximum combined rate."""
    print(f"\nSending Traffic A and B interleaved at maximum rate for {TEST_DURATION:.0f} seconds...")
    print("-" * 50)
    pkt1 = packet1.create_packet(1500)
    pkt2 = packet2.create_packet(1500)
    stream_a = Stream("Traffic A", pkt1)
    stream_b = Stream("Traffic B", pkt2)
    elapsed = max_rate_send(iface, [stream_a, stream_b], TEST_DURATION)

    total_packets_a = stream_a.frames
    total_packets_b = stream_b.frames
    avg_a = (total_packets_a * len(pkt1) * 8) / (elapsed * 1_000_000)
    avg_b = (total_packets_b * len(pkt2) * 8) / (elapsed * 1_000_000)
    avg_total = avg_a + avg_b
    print(f"\n  [INPUT STATISTICS]")
    print(f"  Duration:       {elapsed:.2f} seconds")
    print(f"  Traffic A:      {total_packets_a:,} packets, {avg_a:.2f} Mbps")
    print(f"  Traffic B:      {total_packets_b:,} packets, {avg_b:.2f} Mbps")
    print(f"  Combined rate:  {avg_total:.2f} Mbps")
    print(f"\n  [CBS VERIFICATION]")
    print(f"  Traffic A: Input {avg_a:.2f} Mbps -> Expected output <= {limit_a:g} Mbps")
    print(f"  Traffic B: Input {avg_b:.2f} Mbps -> Expected output <= {limit_b:g} Mbps")
    status_a = "OK" if avg_a > limit_a else "WARNING"
    status_b = "OK" if avg_b > limit_b else "WARNING"
    print(f"  Status A:       {status_a} - Input {'>' if avg_a > limit_a else '<='} CBS limit")
    print(f"  Status B:       {status_b} - Input {'>' if avg_b > limit_b else '<='} CBS limit")
    print("-" * 50 + "\n")


def read_limit(prompt, default):
    while True:
        value = input(f"{prompt} [{default}]: ").strip()
        if not value:
            return float(default)
        try:
            limit = float(value)
        except ValueError:
            print("Enter a positive number.")
            continue
        if limit > 0:
            return limit
        print("Enter a positive number.")


# ── Main ──────────────────────────────────────────────────────────────────────
if __name__ == "__main__":
    print("=" * 55)
    print("CBS Test Script")
    print("Credit-Based Shaper Verification Tool")
    print("=" * 55)

    limit_a = read_limit("CBS limit A (Mbit/s)", DEFAULT_LIMIT_A_MBPS)
    limit_b = read_limit("CBS limit B (Mbit/s)", DEFAULT_LIMIT_B_MBPS)
    iface, mac = select_interface()

    print(f"\nInterface: {iface}")
    print(f"MAC:       {mac}")
    print("Rate:      Maximum unpaced sender rate (measured during each run)")
    print(f"Limits:    Traffic A {limit_a:g} Mbit/s, Traffic B {limit_b:g} Mbit/s")
    print(f"Duration:  {TEST_DURATION:.0f} seconds\n")

    # Keep destination MACs and EtherType mapping used by the CBS example.
    pkt1 = CBSTestPacket("44444400000A", "70B3D5340000", "03E8", "11")
    pkt2 = CBSTestPacket("44444400000B", "70B3D5340000", "03E8", "11")

    menu  = "\n[MENU]\n"
    menu += f"0: Send Traffic A (configured CBS limit: {limit_a:g} Mbps)\n"
    menu += f"1: Send Traffic B (configured CBS limit: {limit_b:g} Mbps)\n"
    menu += "2: Send Traffic A and B together, interleaved\n"
    menu += "q: Exit\n"
    menu += "Select: "

    while True:
        choice = input(menu).strip().lower()
        if choice == '0':
            cbs_test(iface, pkt1, "Traffic A", limit_a)
        elif choice == '1':
            cbs_test(iface, pkt2, "Traffic B", limit_b)
        elif choice == '2':
            cbs_multi_test(iface, pkt1, pkt2, limit_a, limit_b)
        elif choice == 'q':
            print("Exiting...")
            break
        else:
            print("Invalid selection. Please try again.")


