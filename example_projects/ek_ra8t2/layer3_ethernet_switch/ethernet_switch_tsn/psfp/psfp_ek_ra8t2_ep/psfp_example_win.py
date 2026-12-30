"""
PSFP Test - Windows High Speed Version
Menu keys match the RA Board PSFP option menu (1-based)

RA Board PSFP option menu:
  Option: 1=MSDU filter, 2=Single-bucket meter, 3=Double-bucket meter
  Mode:   1=Normal, 2=Throttle (board menu only)
"""

import ctypes
import gc
import sys
import time

try:
    from scapy.all import conf, get_if_list, get_if_hwaddr, Ether, Raw
    try:
        from scapy.arch.windows import get_windows_if_list
        HAS_WINDOWS_IF_LIST = True
    except ImportError:
        HAS_WINDOWS_IF_LIST = False
except ImportError as e:
    print("[ERROR] Failed to import Scapy:", e)
    sys.exit(1)

winmm = ctypes.WinDLL("winmm")
kernel32 = ctypes.WinDLL("kernel32")
kernel32.GetCurrentProcess.restype = ctypes.c_void_p
kernel32.GetPriorityClass.argtypes = [ctypes.c_void_p]
kernel32.GetPriorityClass.restype = ctypes.c_uint32
kernel32.SetPriorityClass.argtypes = [ctypes.c_void_p, ctypes.c_uint32]
kernel32.SetPriorityClass.restype = ctypes.c_int

# ── Constants ──────────────────────────────────────────────────────────────────
TEST_DURATION = 10.0
PACKET_OVERHEAD = 56  # Ethernet, VLAN, IPv4, and UDP headers; excludes FCS.
METER_FRAME_SIZE = 1006

# PSFP Filter limits from C code [3]
PSFP_GREEN_LIMIT = 20   # CIR: 20 Mbps
PSFP_YELLOW_LIMIT = 10  # EIR: 10 Mbps

# Paced offered rates in Mbps (frame bits per second, frame length without FCS).
# Each is above the limit it tests so the meter is the bottleneck, and well below
# the 100 Mbps link rate.
PACED_RATE_UNFILTERED_MBPS = 50     # meter modes UNFILTERED (above 30 Mbps total, so no metering)
PACED_RATE_SINGLE_MBPS = 50         # single bucket METERED (expect 20 Mbps green)
PACED_RATE_YELLOW_MBPS = 50         # double bucket METERED PCP=0 (expect 10 Mbps yellow)
PACED_RATE_GREEN_YELLOW_MBPS = 50   # double bucket METERED PCP=5 (expect 30 Mbps total)
PACED_RATE_MSDU_MBPS = 50           # MSDU filter, every frame size
PACED_BURST_FRAMES = 4              # frames per burst (not one sendp per frame)
RESYNC_LIMIT_S = 0.010              # a burst more than 10 ms late restarts from now
SPIN_S = 0.002                      # sleep until 2 ms before the burst time, spin-wait the rest

HIGH_PRIORITY_CLASS = 0x80
TIMER_RESOLUTION_MS = 1

# IP/Port config matching C code [3]
IP_SRC = "C0A80A04"  # 192.168.10.4
IP_DST = "C0A80A01"  # 192.168.10.1
UDP_PORT = 50000


# ── Interface Selection ────────────────────────────────────────────────────────
def read_index(prompt, count):
    """Prompt until the user enters a decimal index in 0 <= idx < count"""
    while True:
        choice = input(prompt).strip()
        if choice.isdecimal() and int(choice) < count:
            return int(choice)
        print(f"Invalid input (enter 0-{count - 1})")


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
                
                skip_keywords = [
                    'wfp', 'npcap', 'qos', 'filter', 'lightweight',
                    'loopback', 'virtual', 'vpn', 'bluetooth', 
                    'vmware', 'virtualbox', 'hyper-v', 'wsl',
                    'teredo', 'isatap', '6to4', 'kernel debug',
                    'wi-fi', 'wifi', 'wireless'
                ]
                
                if any(kw in description for kw in skip_keywords):
                    continue
                if not mac or mac == '00:00:00:00:00:00':
                    continue
                
                ethernet_keywords = ['ethernet', 'realtek', 'intel', 'broadcom', 
                                    'gigabit', 'usb', 'asix', 'ax88']
                
                if any(kw in description for kw in ethernet_keywords):
                    ethernet_ifaces.append({
                        'name': name,
                        'description': iface.get('description', 'N/A'),
                        'mac': mac,
                        'guid': iface.get('guid', '')
                    })
            
            for i, iface in enumerate(ethernet_ifaces):
                print(f"\n  [{i}] {iface['name']}")
                print(f"      MAC: {iface['mac']}")

        except Exception as e:
            print(f"Error: {e}")
            return select_interface_fallback()

        if not ethernet_ifaces:
            print("\n  No Ethernet interfaces found!")
            return select_interface_fallback()

        print("\n" + "=" * 55)
        idx = read_index("\nSelect interface number: ", len(ethernet_ifaces))
        selected = ethernet_ifaces[idx]
        iface_name = f"\\Device\\NPF_{selected['guid']}"
        return iface_name, selected['mac']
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
    
    if not ifaces:
        print("\n  No network interfaces found!")
        sys.exit(1)
    idx = read_index("\nSelect interface number: ", len(ifaces))
    selected = ifaces[idx]
    return selected, get_if_hwaddr(selected)


# ── Packet Builder ─────────────────────────────────────────────────────────────
def ipv4_checksum(header):
    """Return the IPv4 one's-complement header checksum over the 16-bit words of header"""
    total = 0
    for i in range(0, len(header), 2):
        total += (header[i] << 8) | header[i + 1]
    while total >> 16:
        total = (total & 0xFFFF) + (total >> 16)
    return ~total & 0xFFFF


class PSFPPacket:
    """Build packet matching RA board PSFP filter requirements [3]"""
    
    def __init__(self, mac_dst, mac_src, pcp=0):
        self.mac_dst = bytes.fromhex(mac_dst)
        self.mac_src = bytes.fromhex(mac_src)
        self.pcp = pcp
        self.ip_src = bytes.fromhex(IP_SRC)
        self.ip_dst = bytes.fromhex(IP_DST)
    
    def create_packet(self, frame_size):
        """Create Q-in-Q + IPv4 + UDP packet with the requested frame size [2][3]"""
        if frame_size < PACKET_OVERHEAD + 18:
            raise ValueError(f"Frame size must be at least {PACKET_OVERHEAD + 18} bytes")
        udp_payload_size = frame_size - PACKET_OVERHEAD
        
        # VLAN tags (Q-in-Q)
        outer_tci = (self.pcp << 13) | 0x000A
        inner_tci = 0x000A
        
        vlan_data = bytearray()
        vlan_data += outer_tci.to_bytes(2, 'big')
        vlan_data += bytes([0x81, 0x00])
        vlan_data += inner_tci.to_bytes(2, 'big')
        vlan_data += bytes([0xF1, 0xC1, 0x00, 0x00, 0x00, 0x00])
        
        # IPv4 header
        udp_length = udp_payload_size + 8
        ipv4_length = udp_length + 20
        
        ipv4_header = bytearray()
        ipv4_header += bytes([0x45, 0x00])
        ipv4_header += ipv4_length.to_bytes(2, 'big')
        ipv4_header += bytes([0x00, 0x00, 0x00, 0x00, 0xFF, 0x11, 0x00, 0x00])
        ipv4_header += self.ip_src
        ipv4_header += self.ip_dst
        # IPv4 header checksum (bytes 10-11), computed while those bytes are still zero
        ipv4_header[10:12] = ipv4_checksum(ipv4_header).to_bytes(2, 'big')
        
        # UDP header
        udp_header = bytearray()
        udp_header += UDP_PORT.to_bytes(2, 'big')
        udp_header += UDP_PORT.to_bytes(2, 'big')
        udp_header += udp_length.to_bytes(2, 'big')
        udp_header += bytes([0x00, 0x00])
        
        # Payload
        payload = bytes([0x11]) * udp_payload_size
        
        # Combine
        raw_payload = bytes(vlan_data) + bytes([0x08, 0x00]) + bytes(ipv4_header) + bytes(udp_header) + payload
        
        pkt = Ether(
            dst=self._format_mac(self.mac_dst),
            src=self._format_mac(self.mac_src),
            type=0x88A8
        ) / Raw(load=raw_payload)
        
        return bytes(pkt)
    
    def _format_mac(self, mac_bytes):
        return ":".join(f"{b:02x}" for b in mac_bytes)
    
    def get_mac_dst_str(self):
        return self._format_mac(self.mac_dst)


# ── Paced sender ───────────────────────────────────────────────────────────────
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
        self.frame_bits = len(frame) * 8
        self.interval = PACED_BURST_FRAMES * self.frame_bits / (rate_mbps * 1_000_000)
        self.next_t = 0.0
        self.frames = 0
        self.sec_frames = 0


def paced_send(iface, streams, duration, progress=True):
    """Send paced bursts of every stream for duration seconds, return elapsed seconds.
    progress=True prints one line per second per stream (per-second send rate)."""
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
                if s.next_t >= end or time.perf_counter() >= end:
                    break
                wait = s.next_t - time.perf_counter()
                if wait > SPIN_S:
                    time.sleep(wait - SPIN_S)
                while time.perf_counter() < s.next_t:
                    pass
                now = time.perf_counter()
                if now >= end:
                    break
                if now - s.next_t > RESYNC_LIMIT_S:
                    s.next_t = now
                for _ in range(PACED_BURST_FRAMES):
                    sock.send(s.frame)
                s.frames += PACED_BURST_FRAMES
                s.sec_frames += PACED_BURST_FRAMES
                s.next_t += s.interval
                if progress and now >= next_report:
                    sec += 1
                    parts = [f"{x.label}: {x.sec_frames * x.frame_bits / 1e6:.2f} Mbps" for x in streams]
                    print(f"  [t={sec:02d}s] " + " | ".join(parts), flush=True)
                    for x in streams:
                        x.sec_frames = 0
                    next_report += 1.0
            elapsed = time.perf_counter() - t0
    finally:
        sock.close()
    return elapsed


# ── Test Functions ─────────────────────────────────────────────────────────────
def high_speed_test(iface, packet, test_name, offered_mbps, expected_limit=None):
    """Meter test: send one stream paced at offered_mbps for TEST_DURATION [1]"""
    print(f"\n{'='*60}")
    print(f"Test: {test_name}")
    print(f"{'='*60}")
    print(f"  MAC dst:  {packet.get_mac_dst_str()}")
    print(f"  PCP:      {packet.pcp}")
    print(f"  Duration: {TEST_DURATION}s | Offered: {offered_mbps} Mbps | Burst: {PACED_BURST_FRAMES} frames")
    print("-" * 60)

    pkt_bytes = packet.create_packet(METER_FRAME_SIZE)
    stream = PacedStream("Offered", pkt_bytes, offered_mbps)

    print(f"  Sending...")
    elapsed = paced_send(iface, [stream], TEST_DURATION)
    send_mbps = stream.frames * stream.frame_bits / (elapsed * 1_000_000)

    print(f"\n  [RESULT]")
    print(f"  Offered:  {offered_mbps} Mbps")
    print(f"  Input:    {send_mbps:.2f} Mbps (achieved, {stream.frames} frames)")
    if expected_limit is not None:
        print(f"  Expected: {expected_limit} Mbps")
    print("=" * 60 + "\n")

    return send_mbps


def msdu_test(iface, packet, is_filtered=True):
    """MSDU Filter Test - interactive frame size, streamed for TEST_DURATION"""
    filter_status = "FILTERED" if is_filtered else "UNFILTERED"

    print(f"\n{'='*60}")
    print(f"MSDU Filter Test ({filter_status})")
    print(f"{'='*60}")
    print(f"  MAC dst:    {packet.get_mac_dst_str()}")
    print(f"  Duration:   {TEST_DURATION}s per frame size | Offered: {PACED_RATE_MSDU_MBPS} Mbps | Burst: {PACED_BURST_FRAMES} frames")
    print("-" * 60)

    while True:
        try:
            size = int(input("\nFrame size (0=exit): "))
        except ValueError:
            print("Invalid input")
            continue

        if size == 0:
            break
        if size < PACKET_OVERHEAD + 18:
            print(f"Frame size must be >= {PACKET_OVERHEAD + 18}")
            continue
        if size > 1514:
            print("Frame size must be <= 1514")
            continue

        pkt_bytes = packet.create_packet(size)
        frame_size = len(pkt_bytes)  # len(bytes(pkt)), no FCS
        stream = PacedStream("MSDU", pkt_bytes, PACED_RATE_MSDU_MBPS)

        print(f"  Streaming frame size {size} at {PACED_RATE_MSDU_MBPS} Mbps for {TEST_DURATION}s...")
        try:
            elapsed = paced_send(iface, [stream], TEST_DURATION)
        except Exception as e:
            print(f"  [ERROR] Send failed: {e}")
            continue
        send_mbps = stream.frames * stream.frame_bits / (elapsed * 1_000_000)

        print(f"\n  [RESULT]")
        print(f"  Frame size:   {frame_size} bytes (no FCS)")
        print(f"  Offered rate:  {PACED_RATE_MSDU_MBPS} Mbps")
        print(f"  Frames sent:   {stream.frames}")
        print(f"  Send rate:     {send_mbps:.2f} Mbps (achieved)")
        print("-" * 60)


# ── Menu Functions ─────────────────────────────────────────────────────────────
def menu_msdu_filter(iface):
    """Menu for MSDU Filter (main menu key 1)"""
    menu = """
    ┌─────────────────────────────────────┐
    │  MSDU Filter                        │
    ├─────────────────────────────────────┤
    │  1: UNFILTERED (MAC ...0B)          │
    │  2: FILTERED   (MAC ...0A)          │
    │  b: Back                            │
    └─────────────────────────────────────┘
    """
    while True:
        print(menu)
        choice = input("    Select: ").strip().lower()
        
        if choice == '1':
            pkt = PSFPPacket("44444400000B", "222222000000", pcp=0)
            msdu_test(iface, pkt, is_filtered=False)  # UNFILTERED
        elif choice == '2':
            pkt = PSFPPacket("44444400000A", "222222000000", pcp=0)
            msdu_test(iface, pkt, is_filtered=True)   # FILTERED
        elif choice == 'b':
            break
        else:
            print("    Invalid selection")


def menu_single_bucket(iface):
    """Menu for Single-bucket meter (main menu key 2) [3][4]"""
    menu = """
    ┌─────────────────────────────────────┐
    │  Single Bucket                      │
    │  CIR=20Mbps, EIR=0                  │
    ├─────────────────────────────────────┤
    │  1: UNFILTERED (MAC ...0B)          │
    │  2: METERED (green) -> 20 Mbps      │
    │  b: Back                            │
    └─────────────────────────────────────┘
    """
    while True:
        print(menu)
        choice = input("    Select: ").strip().lower()
        
        if choice == '1':
            pkt = PSFPPacket("44444400000B", "22222200000A", pcp=0)
            high_speed_test(iface, pkt, "UNFILTERED", PACED_RATE_UNFILTERED_MBPS)
        elif choice == '2':
            pkt = PSFPPacket("44444400000A", "22222200000B", pcp=0)
            high_speed_test(iface, pkt, "METERED (GREEN)", PACED_RATE_SINGLE_MBPS, PSFP_GREEN_LIMIT)
        elif choice == 'b':
            break
        else:
            print("    Invalid selection")


def menu_double_bucket(iface):
    """Menu for Double-bucket meter (main menu key 3) [3][4]"""
    menu = """
    ┌─────────────────────────────────────┐
    │  Double Bucket                      │
    │  CIR=20Mbps, EIR=10Mbps             │
    ├─────────────────────────────────────┤
    │  1: UNFILTERED (MAC ...0B)          │
    │  2: METERED PCP=0 -> 10 Mbps        │
    │  3: METERED PCP=5 -> 30 Mbps        │
    │  b: Back                            │
    └─────────────────────────────────────┘
    """
    while True:
        print(menu)
        choice = input("    Select: ").strip().lower()
        
        if choice == '1':
            pkt = PSFPPacket("44444400000B", "22222200000A", pcp=0)
            high_speed_test(iface, pkt, "UNFILTERED", PACED_RATE_UNFILTERED_MBPS)
        elif choice == '2':
            pkt = PSFPPacket("44444400000A", "22222200000B", pcp=0)
            high_speed_test(iface, pkt, "METERED PCP=0 (YELLOW)", PACED_RATE_YELLOW_MBPS, PSFP_YELLOW_LIMIT)
        elif choice == '3':
            pkt = PSFPPacket("44444400000A", "22222200000C", pcp=5)
            high_speed_test(iface, pkt, "METERED PCP=5 (GREEN+YELLOW)",
                          PACED_RATE_GREEN_YELLOW_MBPS, PSFP_GREEN_LIMIT + PSFP_YELLOW_LIMIT)
        elif choice == 'b':
            break
        else:
            print("    Invalid selection")


# ── Main ───────────────────────────────────────────────────────────────────────
if __name__ == "__main__":
    print("=" * 60)
    print("PSFP Test Script")
    print("Menu keys match the RA Board PSFP option menu")
    print("=" * 60)
    
    iface, mac = select_interface()
    print(f"\nInterface: {iface}")
    print(f"MAC:       {mac}")
    
    main_menu = """
╔═══════════════════════════════════════════╗
║           PSFP Test Menu                  ║
║     (Keys match the RA Board PSFP menu)     ║
╠═══════════════════════════════════════════╣
║  1: MSDU Filter                           ║
║  2: Single-bucket meter                  ║
║  3: Double-bucket meter                  ║
║  q: Exit                                  ║
╚═══════════════════════════════════════════╝
"""
    
    try:
        while True:
            print(main_menu)
            choice = input("Select Filter Type: ").strip().lower()
            
            if choice == '1':
                menu_msdu_filter(iface)
            elif choice == '2':
                menu_single_bucket(iface)
            elif choice == '3':
                menu_double_bucket(iface)
            elif choice == 'q':
                print("Exiting...")
                break
            else:
                print("Invalid selection")
                
    except KeyboardInterrupt:
        print("\n\nInterrupted")
    
    print("Done.")