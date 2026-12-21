// System link on host Winsock. The game reaches the network only through the XNet winsock thunks, replaced
// here. The title's XNet object stays null, so the XNet calls not replaced (Live QoS and the like) fail with
// WSANOTINITIALISED on their own, and the XOnline calls with XONLINE_E_NOT_INITIALIZED.
// Addresses: an XNADDR's ina is the peer's real IPv4, so secure addresses map to IPs one to one.
// With --instance N the game binds 127.0.0.N and a broadcast goes to the other loopback instances.
// Join IP (a host past the LAN): the system link search's broadcasts also go to that address, and the host's
// broadcasts (a LAN discovery may answer every search with one, to 255.255.255.255) go to the public addresses
// that have reached it. With one peer (co-op) a LAN address in an XNADDR, which only means something on its
// owner's LAN, stands for the peer's public one: the join address on the client, the address its packets come
// from on the host. Ports a NAT rewrote are answered on the port the peer's packets came from.
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <winsock2.h>
#include <ws2tcpip.h>

#include <algorithm>
#include <array>
#include <chrono>
#include <map>
#include <queue>
#include <random>
#include <thread>

#include "app/app.h"
#include "app/linknet.h"
#include "xdk/hle.h"

using kernel::HostPtr;
using kernel::R32;
using kernel::W32;

namespace {

// XNADDR: ina, inaOnline, wPortOnline, abEnet[6], abOnline[20]
constexpr uint32_t kXnAddrSize = 0x24;
constexpr uint32_t kXnAddrEnet = 0x0A;
// WSAOVERLAPPED: Internal, InternalHigh, Offset, OffsetHigh, hEvent
constexpr uint32_t kOvlStatus = 0x00;
constexpr uint32_t kOvlBytes = 0x04;
constexpr uint32_t kOvlEvent = 0x10;
constexpr uint32_t kOvlPending = 0x103;
// XNDNS: iStatus, cina, aina[8]
constexpr uint32_t kXnDnsSize = 0x28;
// fd_set: fd_count, fd_array[64]
constexpr uint32_t kFdSetMax = 64;

constexpr uint32_t kSocketError = 0xFFFFFFFF;
constexpr uint32_t kLinkUp = 0x01 | 0x02 | 0x08;          // active, 100 Mbps, full duplex
constexpr uint32_t kXnAddrEthernet = 0x02 | 0x04;         // ethernet, static address
constexpr DWORD kUdpConnReset = 0x9800000C;  // SIO_UDP_CONNRESET: off, or a send to a closed port fails the next recv
constexpr int kLoopbackInstances = 8;

struct Socket {
    SOCKET s = INVALID_SOCKET;
    bool udp = false;
    bool nonblocking = false;  // the guest's FIONBIO; the host socket is always nonblocking
    uint16_t port = 0;         // bound, network order
    sockaddr_in peer{};        // the connected destination, once connect() lands
    bool has_peer = false;
};

struct Span {
    uint32_t ptr, len;
};

// the byte count and flags pointers are only written when the call completes at once, as in Winsock:
// a title may pass its flags on the stack
struct PendingRecv {
    uint32_t sock, ovl, from, fromlen;
    uint32_t ra = 0;  // the guest caller of the receive (section 378)
    std::vector<Span> spans;  // copied: the title's WSABUF array may live on its stack
};

std::mutex g_lock;
std::unordered_map<uint32_t, Socket> g_sockets;
uint32_t g_next_socket = 0x100;
std::vector<PendingRecv> g_pending;

std::once_flag g_init;
int g_instance = 0;
uint32_t g_local = 0;  // network order
std::array<uint8_t, 8> g_kid{};
std::unordered_map<uint32_t, std::array<uint8_t, kXnAddrSize>> g_peers;

thread_local uint32_t t_error = 0;

std::atomic<uint32_t> g_remote{0};  // the last public address a packet came from
std::mutex g_nat_lock;
std::unordered_map<uint64_t, uint16_t> g_nat;  // (peer address, our port) -> the port its packets come from
std::vector<uint32_t> g_public;                // public addresses packets came from, the latest last
constexpr size_t kMaxPublic = 8;

// ---- link rooms: the game's System Link carried over the server ----
// Members hold virtual LAN addresses 10.250.0.<slot> (in this file's address
// layout the first octet is the low byte, so the slot is the high byte). The
// server is a virtual hub: broadcasts and per-player packets are wrapped and
// forwarded inside the room, and unwrapped packets are served to the guest
// as if they arrived on its own LAN sockets.
constexpr uint32_t kLinkBase = 10u | (250u << 8);
uint32_t LinkIp(uint8_t slot) { return kLinkBase | (uint32_t(slot) << 24); }
bool LinkAddr(uint32_t a) { return (a & 0xFFFFFFu) == kLinkBase && (a >> 24) >= 1 && (a >> 24) <= 8; }

struct LinkDatagram {
    uint32_t src_ip = 0;    // the sender's virtual address
    uint16_t src_port = 0;  // network order
    std::vector<uint8_t> data;
};

std::mutex g_link_lock;
bool g_link_on = false;
bool g_link_host = false;
bool g_link_rejected = false;
uint8_t g_link_slot = 0;
char g_link_code[9] = {};
char g_link_name[25] = {};
uint32_t g_link_mods_hash = 0;
sockaddr_in g_link_server{};
SOCKET g_link_sock = INVALID_SOCKET;
std::thread g_link_thread;
std::atomic<bool> g_link_run{false};
std::map<uint16_t, std::queue<LinkDatagram>> g_link_inbox;  // by destination port, network order
// Session advertisements (293 bytes to the session port) wait
// here instead (section 378): filing them apart from the inbox
// keeps a fresh copy on hand for searches answered from the
// cache. LinkInboxRecv serves this queue first, to whichever
// reader asks - the section 378 reader gate came off in
// section 385 when the device logs showed the real reader is
// the game's session pump itself.
std::queue<LinkDatagram> g_link_ad_queue;
// Drive signals for the room's direct join (section 321): the
// frame pump advances on facts from this layer - a session
// advertisement (the host's 293-byte answer) delivered into the
// inbox, and a game socket connecting to a room peer - instead
// of guessing from the game's menu state.
std::atomic<uint32_t> g_link_ads{0};
// The latest session advertisement the worker has seen in this
// room, kept so a search can be answered from it the moment it
// is sent (see LinkTrySend). Under g_link_lock.
LinkDatagram g_link_last_ad;
std::chrono::steady_clock::time_point g_link_last_ad_at{};
char g_link_last_ad_code[9] = {};
std::atomic<uint32_t> g_link_connects{0};
// The last link destination port each guest socket sent to, and when.
// Session discovery sends its query from a fresh, never-bound socket
// every round and listens on that same socket for the answer, so the
// bound-port rule alone can never serve it: the advertisement sits in
// the inbox while the game polls a socket whose recorded port is 0
// (beta-1.77 device logs: the host's advertisement was delivered
// exactly once all session, in the one round the game happened to
// bind first). LinkInboxRecv falls back to this record.
std::map<uint32_t, std::pair<uint16_t, std::chrono::steady_clock::time_point>> g_link_sentto;
std::queue<std::pair<uint8_t, std::vector<uint8_t>>> g_link_share;  // mod-share payloads, by sender slot
std::vector<sockaddr_in> g_link_servers;  // every anchor the room tries, in order
size_t g_link_server_idx = 0;
std::chrono::steady_clock::time_point g_link_anchor_at{};
bool g_link_lan = false;       // the room's anchor is a phone on this Wi-Fi
bool g_link_lan_host = false;  // that phone is us: we serve the room ourselves
struct LanMember {
    sockaddr_in addr{};
    std::chrono::steady_clock::time_point last{};
    uint32_t id = 0;  // the joiner's client id from its register trailer
};

// One identity per app run, carried in a link joiner's register
// trailer (where a host carries its mod-set hash - the server
// ignores those bytes from a joiner). A member that re-registers
// from a new endpoint - a restarted worker, a NAT rebind - is
// recognised by this id and keeps its slot, instead of taking a
// fresh one and leaving a ghost behind (section 250).
uint32_t LinkClientId() {
    static const uint32_t id = [] {
        std::random_device rd;
        uint32_t v = (uint32_t(rd()) << 16) ^ uint32_t(rd());
        return v ? v : 0x9E3779B9u;
    }();
    return id;
}
std::map<uint8_t, LanMember> g_link_members;  // the LAN host's serve table
std::chrono::steady_clock::time_point g_link_announce_at{};

// The receive wakeup (section 307): a link room's traffic arrives
// on the worker's socket, never on the game's own sockets, so a
// game thread blocked in a receive used to sleep out its whole
// 50 ms wait slice before re-checking the room inbox - every
// session packet landed on a 50 ms grid and the game stuttered.
// The worker pokes this loopback channel whenever it queues a
// datagram for the game, and the receive waits select on it
// beside the game's socket, so a queued packet wakes its reader
// at once and the only delay left is the network's own.
SOCKET g_link_wake_r = INVALID_SOCKET;
SOCKET g_link_wake_w = INVALID_SOCKET;
sockaddr_in g_link_wake_addr{};

void LinkWakeInit() {
    if (g_link_wake_r != INVALID_SOCKET) return;
    SOCKET r = ::socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    SOCKET w = ::socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (r == INVALID_SOCKET || w == INVALID_SOCKET) return;
    sockaddr_in a{};
    a.sin_family = AF_INET;
    a.sin_addr.s_addr = htonl(0x7F000001);
    a.sin_port = 0;
    if (::bind(r, reinterpret_cast<const sockaddr*>(&a), sizeof(a)) != 0) return;
    int alen = sizeof(a);
    if (::getsockname(r, reinterpret_cast<sockaddr*>(&a), &alen) != 0) return;
    u_long on = 1;
    ::ioctlsocket(r, FIONBIO, &on);
    g_link_wake_addr = a;
    g_link_wake_r = r;
    g_link_wake_w = w;
}

void LinkWakeSignal() {
    if (g_link_wake_w == INVALID_SOCKET) return;
    const char b = 'W';
    ::sendto(g_link_wake_w, &b, 1, 0,
             reinterpret_cast<const sockaddr*>(&g_link_wake_addr),
             sizeof(g_link_wake_addr));
}

// The ping meter (section 308): while a room runs, its members
// trade tiny T4PI/T4PO probes through the room channel itself -
// the same road the session traffic takes, so the number is the
// trip the game actually feels, relay hop included. A guest
// probes the host; the host probes every member it has heard
// from lately and shows the slowest answer. The worker
// intercepts the probes before the inbox, so the game never
// sees them.
int g_ping_ms = -1;  // a guest's freshest round trip to the host
std::chrono::steady_clock::time_point g_ping_at{};
int g_ping_by_slot[9] = {-1, -1, -1, -1, -1, -1, -1, -1, -1};
std::chrono::steady_clock::time_point g_ping_by_at[9]{};
std::chrono::steady_clock::time_point g_ping_seen[9]{};

uint32_t PingNowMs() {
    return uint32_t(std::chrono::duration_cast<std::chrono::milliseconds>(
                        std::chrono::steady_clock::now().time_since_epoch())
                        .count());
}

// One wrapped packet out of the worker on the room's own road:
// straight to the member for a LAN host, to the room's anchor
// (the server, or the hosting phone) for everyone else. Takes
// the room state as values, so callers may hold g_link_lock.
void LinkRouteRaw(SOCKET ls, const sockaddr_in& server, const char* code,
                  uint8_t src_slot, bool lan_host,
                  const std::map<uint8_t, LanMember>& members,
                  uint8_t dst_slot, const uint8_t* payload, int len) {
    if (dst_slot == src_slot || dst_slot < 1 || dst_slot > 8) return;
    std::vector<uint8_t> p(18 + size_t(len));
    std::memcpy(p.data(), "T4SL", 4);
    std::memcpy(p.data() + 4, code, 8);
    p[12] = src_slot;
    p[13] = dst_slot;
    const uint16_t port = htons(5150);  // the session port's shape; the
                                        // probes are recognised by their
                                        // payload, never queued for the game
    std::memcpy(p.data() + 14, &port, 2);
    std::memcpy(p.data() + 16, &port, 2);
    if (len) std::memcpy(p.data() + 18, payload, size_t(len));
    if (lan_host) {
        auto it = members.find(dst_slot);
        if (it != members.end())
            ::sendto(ls, reinterpret_cast<const char*>(p.data()), int(p.size()), 0,
                     reinterpret_cast<const sockaddr*>(&it->second.addr),
                     sizeof(it->second.addr));
        return;
    }
    ::sendto(ls, reinterpret_cast<const char*>(p.data()), int(p.size()), 0,
             reinterpret_cast<const sockaddr*>(&server), sizeof(server));
}

void LinkPingProbe(uint8_t dst_slot, const char* magic, uint32_t token) {
    SOCKET ls;
    sockaddr_in server;
    char code[9];
    uint8_t slot;
    bool lan_host;
    std::map<uint8_t, LanMember> members;
    {
        std::lock_guard<std::mutex> lock(g_link_lock);
        if (!g_link_on || !g_link_slot || g_link_sock == INVALID_SOCKET) return;
        ls = g_link_sock;
        server = g_link_server;
        slot = g_link_slot;
        std::memcpy(code, g_link_code, 9);
        lan_host = g_link_lan_host;
        if (lan_host) members = g_link_members;
    }
    uint8_t payload[8];
    std::memcpy(payload, magic, 4);
    std::memcpy(payload + 4, &token, 4);
    LinkRouteRaw(ls, server, code, slot, lan_host, members, dst_slot, payload, 8);
}

// Wait for a receive: the socket itself, or the room worker
// queueing something for it - whichever fires first.
bool WaitRecv(SOCKET s, int ms) {
    fd_set f;
    FD_ZERO(&f);
    FD_SET(s, &f);
    int nfds = int(s);
    if (g_link_wake_r != INVALID_SOCKET) {
        FD_SET(g_link_wake_r, &f);
        if (int(g_link_wake_r) > nfds) nfds = int(g_link_wake_r);
    }
    timeval tv{ms / 1000, (ms % 1000) * 1000};
    if (::select(nfds + 1, &f, nullptr, nullptr, &tv) <= 0) return false;
    if (g_link_wake_r != INVALID_SOCKET && FD_ISSET(g_link_wake_r, &f)) {
        char buf[256];
        while (::recv(g_link_wake_r, buf, sizeof(buf), 0) > 0) {
        }
    }
    return FD_ISSET(s, &f) != 0;
}

// the address the game should believe is ours right now
uint32_t LinkOwnIp() {
    std::lock_guard<std::mutex> lock(g_link_lock);
    return g_link_on && g_link_slot ? LinkIp(g_link_slot) : g_local;
}

bool LinkInboxRecv(uint32_t sock, const std::vector<Span>& spans, uint32_t from, uint32_t fromlen, int& out, uint32_t consumer_ra);
bool LinkTrySend(uint32_t sock, const uint8_t* data, int len, const sockaddr_in& to);

std::string Ip(uint32_t a) {
    char s[32];
    std::snprintf(s, sizeof(s), "%u.%u.%u.%u", a & 0xFF, (a >> 8) & 0xFF, (a >> 16) & 0xFF, a >> 24);
    return s;
}
std::string Addr(const sockaddr_in& a) { return Ip(a.sin_addr.s_addr) + ":" + std::to_string(ntohs(a.sin_port)); }

bool Private(uint32_t a) {
    uint8_t b0 = a & 0xFF, b1 = (a >> 8) & 0xFF;
    return b0 == 10 || b0 == 127 || (b0 == 172 && (b1 & 0xF0) == 16) || (b0 == 192 && b1 == 168) ||
           (b0 == 169 && b1 == 254);
}

uint64_t NatKey(uint32_t address, uint16_t port) { return uint64_t(address) << 16 | port; }

// the F10 join address, resolved when it changes; 0 for none
uint32_t JoinAddress() {
    static std::mutex m;
    static std::string last;
    static uint32_t address = 0;
    std::string text;
    {
        std::lock_guard<std::recursive_mutex> ui(app::UiLock());
        text = app::Get().join_ip;
    }
    text.erase(0, text.find_first_not_of(" \t"));
    text.erase(text.find_last_not_of(" \t") + 1);
    std::lock_guard<std::mutex> lock(m);
    if (text == last) return address;
    last = text;
    address = 0;
    addrinfo hints{};
    hints.ai_family = AF_INET;
    addrinfo* res = nullptr;
    if (!text.empty() && getaddrinfo(text.c_str(), nullptr, &hints, &res) == 0) {
        address = reinterpret_cast<sockaddr_in*>(res->ai_addr)->sin_addr.s_addr;
        freeaddrinfo(res);
    }
    if (!text.empty()) LOGI("xnet: join %s -> %s", text.c_str(), address ? Ip(address).c_str() : "not found");
    return address;
}

uint32_t PrimaryAddress() {
    uint32_t addr = htonl(INADDR_LOOPBACK);
    SOCKET s = ::socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    sockaddr_in to{};
    to.sin_family = AF_INET;
    to.sin_port = htons(53);
    to.sin_addr.s_addr = htonl(0x08080808);  // no packet is sent: connect only picks the route
    sockaddr_in me{};
    int len = sizeof(me);
    if (s != INVALID_SOCKET && ::connect(s, reinterpret_cast<sockaddr*>(&to), sizeof(to)) == 0 &&
        ::getsockname(s, reinterpret_cast<sockaddr*>(&me), &len) == 0 && me.sin_addr.s_addr)
        addr = me.sin_addr.s_addr;
    if (s != INVALID_SOCKET) ::closesocket(s);
    return addr;
}

void Pump();

void Init() {
    std::call_once(g_init, [] {
        WSADATA wsa;
        WSAStartup(MAKEWORD(2, 2), &wsa);
        g_instance = app::Instance();
        g_local = g_instance ? htonl(0x7F000000u | uint32_t(g_instance)) : PrimaryAddress();
        LOGI("xnet: %s address %s", g_instance ? "loopback instance" : "LAN", Ip(g_local).c_str());
        std::thread(Pump).detach();
    });
}

uint32_t Fail(int err) {
    t_error = uint32_t(err);
    return kSocketError;
}
int HostError() {
    int e = WSAGetLastError();
    return e == WSAECONNRESET ? WSAEWOULDBLOCK : e;  // a port unreachable reply from an earlier send
}

Socket Find(uint32_t sock) {
    std::lock_guard<std::mutex> lock(g_lock);
    auto it = g_sockets.find(sock);
    return it == g_sockets.end() ? Socket{} : it->second;
}

sockaddr_in GuestAddr(uint32_t va) {
    sockaddr_in a{};
    std::memcpy(&a, HostPtr(va), sizeof(a));
    return a;
}

void Signal(uint32_t event) {
    if (!event) return;
    if (auto o = kernel::FromHandle(event)) kernel::SetEvent(*o);
}

bool Wait(SOCKET s, bool write, int ms) {
    fd_set f;
    FD_ZERO(&f);
    FD_SET(s, &f);
    timeval tv{ms / 1000, (ms % 1000) * 1000};
    // POSIX select examines only fds below nfds; Winsock ignores the
    // argument, which is how a 0 crept in here and in the two call
    // sites below. With 0 the call is a plain sleep that never reports
    // a ready socket (section 144).
    return ::select(int(s) + 1, write ? nullptr : &f, write ? &f : nullptr, nullptr, &tv) > 0;
}

std::vector<Span> Spans(uint32_t bufs, uint32_t count) {
    std::vector<Span> v;
    for (uint32_t i = 0; i < count; i++) v.push_back({R32(bufs + 8 * i + 4), R32(bufs + 8 * i)});
    return v;
}

// one datagram into guest buffers: bytes, or -1 with err.
// Locking contract: callers hold g_lock (TryComplete states it too);
// nothing in here or below may take g_lock again (section 149).
int Recv(uint32_t sock, SOCKET s, const std::vector<Span>& spans, uint32_t from, uint32_t fromlen, int& err,
         uint32_t consumer_ra = 0) {
    {
        int done = 0;
        if (LinkInboxRecv(sock, spans, from, fromlen, done, consumer_ra)) return done;
    }
    thread_local std::vector<uint8_t> buf(65536);
    sockaddr_in src{};
    int sl = sizeof(src);
    int n = ::recvfrom(s, reinterpret_cast<char*>(buf.data()), int(buf.size()), 0, reinterpret_cast<sockaddr*>(&src), &sl);
    if (n < 0) {
        err = HostError();
        if (err != WSAEWOULDBLOCK) LOG_FIRST(20, "xnet: recv %X failed (%d)", sock, err);
        return -1;
    }
    LOG_FIRST(80, "xnet: recv %X <- %s len %d", sock, Addr(src).c_str(), n);
    int done = 0;
    for (const Span& sp : spans) {
        int c = std::min<int>(n - done, int(sp.len));
        if (c <= 0) break;
        std::memcpy(HostPtr(sp.ptr), buf.data() + done, size_t(c));
        done += c;
    }
    if (done < n) LOG_FIRST(10, "xnet: %d byte datagram cut to %d", n, done);
    uint32_t peer = src.sin_addr.s_addr;
    if (peer != g_local && !Private(peer)) {
        if (g_remote.exchange(peer) != peer) LOGI("xnet: peer %s", Addr(src).c_str());
        auto it = g_sockets.find(sock);
        std::lock_guard<std::mutex> lock(g_nat_lock);
        if (it != g_sockets.end() && it->second.port) g_nat[NatKey(peer, it->second.port)] = src.sin_port;
        std::erase(g_public, peer);
        g_public.push_back(peer);
        if (g_public.size() > kMaxPublic) g_public.erase(g_public.begin());
    }
    if (from) std::memcpy(HostPtr(from), &src, sizeof(src));
    if (fromlen) W32(fromlen, sizeof(src));
    return done;
}

// a broadcast destination: the all-ones address, or a directed subnet
// broadcast (a private address whose last octet is all ones - what a game
// computes from its own address and a netmask). Discovery packets go to
// one of these; the join-target fan-out below must fire for both, or a
// game that uses the directed form never gets its extra unicast copies.
bool BroadcastDest(uint32_t a) {
    return a == INADDR_BROADCAST || (Private(a) && (a >> 24) == 0xFF);
}

int SendOnce(SOCKET s, const uint8_t* data, int len, const sockaddr_in* to) {
    if (!to) return ::send(s, reinterpret_cast<const char*>(data), len, 0);
    sockaddr_in d = *to;
    if (BroadcastDest(d.sin_addr.s_addr)) {
        std::vector<sockaddr_in> also;
        if (uint32_t join = JoinAddress()) {
            also.push_back(d);
            also.back().sin_addr.s_addr = join;
        }
        {
            std::lock_guard<std::mutex> lock(g_nat_lock);
            for (uint32_t peer : g_public) {
                also.push_back(d);
                also.back().sin_addr.s_addr = peer;
                if (auto it = g_nat.find(NatKey(peer, d.sin_port)); it != g_nat.end()) also.back().sin_port = it->second;
            }
        }
        for (const sockaddr_in& a : also)
            ::sendto(s, reinterpret_cast<const char*>(data), len, 0, reinterpret_cast<const sockaddr*>(&a), sizeof(a));
    } else {
        std::lock_guard<std::mutex> lock(g_nat_lock);
        auto it = g_nat.find(NatKey(d.sin_addr.s_addr, d.sin_port));
        if (it != g_nat.end()) d.sin_port = it->second;
    }
    if (g_instance && d.sin_addr.s_addr == INADDR_BROADCAST) {
        for (int i = 1; i <= kLoopbackInstances; i++) {
            if (i == g_instance) continue;
            d.sin_addr.s_addr = htonl(0x7F000000u | uint32_t(i));
            ::sendto(s, reinterpret_cast<const char*>(data), len, 0, reinterpret_cast<sockaddr*>(&d), sizeof(d));
        }
        return len;
    }
    return ::sendto(s, reinterpret_cast<const char*>(data), len, 0, reinterpret_cast<const sockaddr*>(&d), sizeof(d));
}

int Send(uint32_t sock, SOCKET s, const uint8_t* data, int len, const sockaddr_in* to) {
    // session tracing (section 84): bounded, so a multiplayer attempt's log
    // shows the game's whole flow - what it sends where, what comes back
    if (to) LOG_FIRST(80, "xnet: send %X -> %s len %d", sock, Addr(*to).c_str(), len);
    else LOG_FIRST(10, "xnet: send %X (connected) len %d", sock, len);
    if (to && LinkTrySend(sock, data, len, *to)) return len;
    if (!to) {
        // A connected socket's sends carry no destination, but inside a
        // link room its peer is a virtual address the room has to carry
        // (section 303): the game's session socket connects to the host
        // and then talks with plain send/recv, and until this lookup
        // existed those packets went out on the real network towards an
        // address that does not exist there - the join handshake left
        // and nothing ever came back. LinkTrySend records the attempt
        // in g_link_sentto, which is what lets the replies find this
        // unbound socket again on the receive side.
        sockaddr_in peer{};
        bool has = false;
        {
            std::lock_guard<std::mutex> lock(g_lock);
            auto it = g_sockets.find(sock);
            if (it != g_sockets.end() && it->second.has_peer) {
                peer = it->second.peer;
                has = true;
            }
        }
        if (has && LinkTrySend(sock, data, len, peer)) return len;
    }
    int n = SendOnce(s, data, len, to);
    if (n < 0) LOG_FIRST(20, "xnet: send %X failed (%d)", sock, WSAGetLastError());
    return n;
}

// serve one queued link-room datagram for this socket's bound port, if any.
// Called only from Recv, which every caller runs with g_lock held - so the
// socket lookup here must NOT take g_lock again: it is a plain mutex, and
// re-locking it deadlocked the calling thread on the spot. That was the
// System Link freeze (section 149): the first receive after the discovery
// broadcast - direct, overlapped, or via the pump - hung forever holding
// g_lock, which then stalled every other xnet call behind it.
bool LinkInboxRecv(uint32_t sock, const std::vector<Span>& spans, uint32_t from, uint32_t fromlen, int& out,
                   uint32_t consumer_ra) {
    uint16_t port = 0;
    if (auto it = g_sockets.find(sock); it != g_sockets.end()) port = it->second.port;
    LinkDatagram d;
    bool got = false;
    {
        std::lock_guard<std::mutex> lock(g_link_lock);
        auto take = [&](uint16_t p) {
            auto q = g_link_inbox.find(p);
            if (q == g_link_inbox.end() || q->second.empty()) return false;
            d = std::move(q->second.front());
            q->second.pop();
            return true;
        };
        // the advertisements wait in their own queue, apart from
        // the room traffic (section 378) - but they are served to
        // whoever reads for the session port, as the inbox served
        // them before. The browser-pump-only gate that section
        // added starved the one consumer that lists on Wi-Fi: the
        // beta-1.131 session sent a search every three seconds for
        // half a minute, every answer filed here, and not one
        // serve ever left the queue - the LAN drives pressed rows
        // on an empty list and timed out, a working path broken.
        // The browser pump never runs under our screens at all
        // (section 381); the server path is answered by the
        // planted entry, not by delivery, so nothing needs the
        // gate. First reader takes the ad, as it was.
        auto take_ad = [&]() {
            if (g_link_ad_queue.empty()) return false;
            d = g_link_ad_queue.front();
            g_link_ad_queue.pop();
            return true;
        };
        if (port == htons(5150)) got = take_ad();
        if (!got && port) got = take(port);
        if (!got) {
            // the socket never bound (or bound elsewhere) but it
            // asked on the link recently: serve it what was sent to
            // the port it asked on. The window only needs to cover
            // one discovery round - the game re-sends every few
            // seconds while it is looking.
            auto st = g_link_sentto.find(sock);
            if (st != g_link_sentto.end() && st->second.first != port &&
                std::chrono::steady_clock::now() - st->second.second < std::chrono::seconds(15)) {
                if (st->second.first == htons(5150)) got = take_ad();
                if (!got) got = take(st->second.first);
            }
        }
    }
    if (!got) return false;
    int n = int(d.data.size());
    int done = 0;
    for (const Span& sp : spans) {
        int c = std::min<int>(n - done, int(sp.len));
        if (c <= 0) break;
        std::memcpy(HostPtr(sp.ptr), d.data.data() + done, size_t(c));
        done += c;
    }
    LOG_FIRST(80, "xnet: recv %X <- link %s len %d", sock, Ip(d.src_ip).c_str(), n);
    // Ad probe (sections 361+363): a session advertisement is
    // 293 bytes. Over the community server the guest's game
    // receives them on the right socket and still never lists
    // the server, while the same advertisement over Wi-Fi is
    // listed at once. The first 48 bytes look identical in
    // shape on both paths, so log the whole ad, and log what
    // the host sends (in LinkTrySend) the same way: if what
    // arrives differs from what was sent, the pipe between
    // them is mutating the packet. Temporary: this goes away
    // with the fix.
    if (n == 293) {
        static int ads_logged = 0;
        if (ads_logged < 6) {
            ads_logged++;
            char hex[293 * 3 + 1];
            int hp = 0;
            for (int i = 0; i < n; i++)
                hp += std::snprintf(hex + hp, sizeof(hex) - size_t(hp), "%02X ", d.data[size_t(i)]);
            LOGI("xnet: ad probe recv from %s:%u full %s", Ip(d.src_ip).c_str(),
                 unsigned(ntohs(d.src_port)), hex);
        }
    }
    if (from) {
        sockaddr_in src{};
        src.sin_family = AF_INET;
        src.sin_addr.s_addr = d.src_ip;
        src.sin_port = d.src_port;
        std::memcpy(HostPtr(from), &src, sizeof(src));
    }
    if (fromlen) W32(fromlen, sizeof(sockaddr_in));
    out = done;
    return true;
}

// wrap a packet for the server. Broadcasts are also sent on the real LAN by
// the caller (returns false); unicast to a room member is fully handled here.
bool LinkTrySend(uint32_t sock, const uint8_t* data, int len, const sockaddr_in& to) {
    uint32_t dst = to.sin_addr.s_addr;
    bool bcast = BroadcastDest(dst);
    if (!bcast && !LinkAddr(dst)) return false;
    // Ad probe, send side (section 363): the full 293 bytes a
    // host hands to the link layer, to compare against what a
    // guest is served on the other end (LinkInboxRecv's probe).
    if (len == 293) {
        static int ads_logged = 0;
        if (ads_logged < 6) {
            ads_logged++;
            char hex[293 * 3 + 1];
            int hp = 0;
            for (int i = 0; i < len; i++)
                hp += std::snprintf(hex + hp, sizeof(hex) - size_t(hp), "%02X ", data[i]);
            LOGI("xnet: ad probe send full %s", hex);
        }
    }
    SOCKET ls;
    sockaddr_in server;
    uint8_t slot;
    char code[9];
    bool lan_host = false;
    std::map<uint8_t, LanMember> members;
    {
        std::lock_guard<std::mutex> lock(g_link_lock);
        if (!g_link_on || !g_link_slot || g_link_sock == INVALID_SOCKET) return false;
        ls = g_link_sock;
        server = g_link_server;
        slot = g_link_slot;
        std::memcpy(code, g_link_code, 9);
        lan_host = g_link_lan_host;
        if (lan_host) members = g_link_members;
        // remember where this socket asked, so a reply addressed
        // to that port can find it even if it never binds (the
        // discovery pattern in g_link_sentto's comment)
        g_link_sentto[sock] = {to.sin_port, std::chrono::steady_clock::now()};
    }
    uint16_t src_port = 0;
    {
        std::lock_guard<std::mutex> lock(g_lock);
        auto it = g_sockets.find(sock);
        if (it != g_sockets.end()) src_port = it->second.port;
    }
    // Answer a session search from the ad cache (section 366).
    // Over the community server an answer takes most of a second
    // to come back, and by the time it lands the game's net
    // library has closed the round that asked for it - the ad is
    // byte-identical to the one Wi-Fi delivers in milliseconds
    // (proven in section 363's logs) and is still never listed.
    // The host re-sends its ad every few seconds either way, so
    // the latest one the worker saw is served into the inbox the
    // moment a search goes out, while the round that asked is
    // still open. The real answer still arrives behind it; the
    // library tolerates repeated ads (the host sends them
    // unasked the whole session).
    if (len == 17 && ntohs(to.sin_port) == 5150) {
        std::lock_guard<std::mutex> lock(g_link_lock);
        if (g_link_on && g_link_slot > 1 &&
            g_link_last_ad_at.time_since_epoch().count() &&
            std::chrono::steady_clock::now() - g_link_last_ad_at < std::chrono::seconds(10) &&
            std::memcmp(g_link_last_ad_code, g_link_code, 9) == 0) {
            // the cached copy joins the advertisements queue, the
            // one the browser pump is served from (section 378)
            if (g_link_ad_queue.size() >= 512) g_link_ad_queue.pop();
            g_link_ad_queue.push(g_link_last_ad);
            g_link_ads.fetch_add(1);
            long age = long(std::chrono::duration_cast<std::chrono::milliseconds>(
                std::chrono::steady_clock::now() - g_link_last_ad_at).count());
            LOGI("xnet: the search is answered from the ad cache (age %ld ms)", age);
            LinkWakeSignal();
        }
    }
    if (!src_port) src_port = to.sin_port;  // session traffic answers on the port it was addressed on
    std::vector<uint8_t> p(18 + size_t(len));
    std::memcpy(p.data(), "T4SL", 4);
    std::memcpy(p.data() + 4, code, 8);
    p[12] = slot;
    p[13] = bcast ? 0 : uint8_t(dst >> 24);
    std::memcpy(p.data() + 14, &src_port, 2);
    std::memcpy(p.data() + 16, &to.sin_port, 2);
    if (len) std::memcpy(p.data() + 18, data, size_t(len));
    if (lan_host) {
        // we are the room's hub: members get the packet directly,
        // a broadcast goes to every member, our own slot drops it
        if (bcast) {
            for (auto& [s, m] : members)
                ::sendto(ls, reinterpret_cast<const char*>(p.data()), int(p.size()), 0,
                         reinterpret_cast<const sockaddr*>(&m.addr), sizeof(m.addr));
        } else {
            const uint8_t d = uint8_t(dst >> 24);
            if (d != slot) {
                auto it = members.find(d);
                if (it != members.end())
                    ::sendto(ls, reinterpret_cast<const char*>(p.data()), int(p.size()), 0,
                             reinterpret_cast<const sockaddr*>(&it->second.addr),
                             sizeof(it->second.addr));
            }
        }
        return true;
    }
    ::sendto(ls, reinterpret_cast<const char*>(p.data()), int(p.size()), 0,
             reinterpret_cast<const sockaddr*>(&server), sizeof(server));
    // inside a link room the virtual LAN is the only LAN
    // (section 230): a broadcast wrapped for the server must
    // not also leave on the real one, or a local session can
    // be discovered from inside the room
    return true;
}

void LinkSendRegister() {
    uint8_t p[15 + 24 + 4];
    char code[9], name[25];
    bool host;
    uint32_t mods_hash;
    SOCKET ls;
    sockaddr_in server;
    {
        std::lock_guard<std::mutex> lock(g_link_lock);
        host = g_link_host;
        mods_hash = g_link_mods_hash;
        ls = g_link_sock;
        server = g_link_server;
        std::memcpy(code, g_link_code, 9);
        std::memcpy(name, g_link_name, 25);
    }
    if (ls == INVALID_SOCKET) return;
    std::memcpy(p, "T4R1", 4);
    p[4] = host ? 0 : 1;
    std::memcpy(p + 5, code, 8);
    size_t nl = std::strlen(name);
    p[13] = host ? 0x03 : 0x02;  // link bit; the host's room is public too, so it lists
    p[14] = uint8_t(nl);
    std::memcpy(p + 15, name, nl);
    size_t len = 15 + nl;
    {  // four trailer bytes always ride after the name: the host's
       // mod-set hash (section 137), or a joiner's client id - the
       // bytes the server reads as the member's identity, so a
       // re-register from a new endpoint keeps the same slot
       // instead of adding a ghost (section 250)
        const uint32_t tail = host ? mods_hash : LinkClientId();
        p[len + 0] = uint8_t(tail >> 24);
        p[len + 1] = uint8_t(tail >> 16);
        p[len + 2] = uint8_t(tail >> 8);
        p[len + 3] = uint8_t(tail);
        len += 4;
    }
    ::sendto(ls, reinterpret_cast<const char*>(p), int(len), 0,
             reinterpret_cast<const sockaddr*>(&server), sizeof(server));
}

bool SameAddr(const sockaddr_in& a, const sockaddr_in& b) {
    return a.sin_addr.s_addr == b.sin_addr.s_addr && a.sin_port == b.sin_port;
}

// The goodbye (section 307): a register-shaped packet with the
// leave flag (bit 2) set, carrying the same identity bytes as a
// registration, so the room's keeper frees this member's seat the
// moment it arrives instead of waiting out the silence expiry -
// the wait a player who leaves and rejoins used to lose against
// his own ghosts, one fresh seat per attempt until the room read
// full. Sent on the way out of LinkStop, while the room state is
// still whole. A keeper too old to know the flag reads the packet
// as a plain refresh, no worse than silence.
void LinkSendLeave() {
    SOCKET ls;
    sockaddr_in server;
    char code[9], name[25];
    bool host, lan_host;
    uint32_t mods_hash;
    {
        std::lock_guard<std::mutex> lock(g_link_lock);
        if (!g_link_on || !g_link_slot || g_link_sock == INVALID_SOCKET) return;
        ls = g_link_sock;
        server = g_link_server;
        std::memcpy(code, g_link_code, 9);
        std::memcpy(name, g_link_name, 25);
        host = g_link_host;
        lan_host = g_link_lan_host;
        mods_hash = g_link_mods_hash;
    }
    if (lan_host) return;  // our own room dies with us; the roster
                           // learns from the announcements stopping
    uint8_t p[15 + 24 + 4];
    std::memcpy(p, "T4R1", 4);
    p[4] = host ? 0 : 1;
    std::memcpy(p + 5, code, 8);
    size_t nl = std::strlen(name);
    p[13] = uint8_t((host ? 0x03 : 0x02) | 0x04);  // link bit + leave bit
    p[14] = uint8_t(nl);
    std::memcpy(p + 15, name, nl);
    size_t len = 15 + nl;
    const uint32_t tail = host ? mods_hash : LinkClientId();
    p[len + 0] = uint8_t(tail >> 24);
    p[len + 1] = uint8_t(tail >> 16);
    p[len + 2] = uint8_t(tail >> 8);
    p[len + 3] = uint8_t(tail);
    len += 4;
    ::sendto(ls, reinterpret_cast<const char*>(p), int(len), 0,
             reinterpret_cast<const sockaddr*>(&server), sizeof(server));
}

// The LAN host's half of the room (section 239): when no server
// answers, the hosting phone takes the server's own job over - it
// hands out slots, keeps the roster and forwards traffic, with the
// same packet shapes and the same 15 seconds of silence the server
// allows before a member is forgotten.
void LinkLanAnnounce() {
    SOCKET ls;
    char code[9], name[25];
    uint32_t mods;
    int members;
    {
        std::lock_guard<std::mutex> lock(g_link_lock);
        if (!g_link_lan_host || g_link_sock == INVALID_SOCKET) return;
        ls = g_link_sock;
        std::memcpy(code, g_link_code, 9);
        std::memcpy(name, g_link_name, 25);
        mods = g_link_mods_hash;
        members = 1 + int(g_link_members.size());
    }
    uint8_t p[19 + 24];
    std::memcpy(p, "T4LB", 4);
    std::memcpy(p + 4, code, 8);
    p[12] = 1;  // kind: link room
    p[13] = uint8_t(members);
    p[14] = uint8_t(mods >> 24);
    p[15] = uint8_t(mods >> 16);
    p[16] = uint8_t(mods >> 8);
    p[17] = uint8_t(mods);
    const size_t nl = std::strlen(name);
    p[18] = uint8_t(nl);
    std::memcpy(p + 19, name, nl);
    sockaddr_in bcast{};
    bcast.sin_family = AF_INET;
    bcast.sin_port = htons(linknet::kLanPort);
    bcast.sin_addr.s_addr = INADDR_BROADCAST;
    ::sendto(ls, reinterpret_cast<const char*>(p), int(19 + nl), 0,
             reinterpret_cast<const sockaddr*>(&bcast), sizeof(bcast));
}

void LinkLanServeRegister(const uint8_t* buf, int n, const sockaddr_in& src) {
    if (buf[4] != 1) return;  // only joiners register with the host
    // the joiner's client id, when the trailer carries one: it
    // names the member across endpoint changes (section 250)
    uint32_t id = 0;
    const size_t nl = buf[14];
    if (size_t(n) >= 15 + nl + 4)
        id = (uint32_t(buf[15 + nl]) << 24) | (uint32_t(buf[15 + nl + 1]) << 16) |
             (uint32_t(buf[15 + nl + 2]) << 8) | uint32_t(buf[15 + nl + 3]);
    if (buf[13] & 0x04) {
        // the leave flag (section 307): free the seat now instead
        // of waiting out the silence expiry
        std::lock_guard<std::mutex> lock(g_link_lock);
        if (!g_link_lan_host || std::memcmp(buf + 5, g_link_code, 8) != 0) return;
        for (auto it = g_link_members.begin(); it != g_link_members.end(); ++it)
            if ((id && it->second.id == id) || SameAddr(it->second.addr, src)) {
                LOGI("xnet: link room %s, slot %u left over the Wi-Fi",
                     g_link_code, it->first);
                g_link_members.erase(it);
                break;
            }
        return;
    }
    SOCKET ls = INVALID_SOCKET;
    uint8_t slot = 0;
    bool full = false, fresh = false;
    char code[9] = {};
    {
        std::lock_guard<std::mutex> lock(g_link_lock);
        if (!g_link_lan_host || g_link_sock == INVALID_SOCKET) return;
        if (std::memcmp(buf + 5, g_link_code, 8) != 0) return;
        ls = g_link_sock;
        std::memcpy(code, g_link_code, 9);
        const auto now = std::chrono::steady_clock::now();
        for (auto& [s, m] : g_link_members)
            if ((id && m.id == id) || SameAddr(m.addr, src)) {
                slot = s;
                m.addr = src;
                m.last = now;
                if (id) m.id = id;
                break;
            }
        if (!slot) {
            for (uint8_t s = 2; s <= 8 && !slot; s++)
                if (!g_link_members.count(s)) slot = s;
            if (slot) {
                g_link_members[slot] = LanMember{src, now, id};
                fresh = true;
            } else {
                full = true;
            }
        }
    }
    if (full) {
        uint8_t p[12];
        std::memcpy(p, "T4LX", 4);
        std::memcpy(p + 4, code, 8);
        ::sendto(ls, reinterpret_cast<const char*>(p), 12, 0,
                 reinterpret_cast<const sockaddr*>(&src), sizeof(src));
        return;
    }
    if (!slot) return;
    uint8_t p[13];
    std::memcpy(p, "T4LA", 4);
    std::memcpy(p + 4, code, 8);
    p[12] = slot;
    ::sendto(ls, reinterpret_cast<const char*>(p), 13, 0,
             reinterpret_cast<const sockaddr*>(&src), sizeof(src));
    if (fresh) LOGI("xnet: link room %s, slot %u joined over the Wi-Fi", code, slot);
}

void LinkLanServeForward(const uint8_t* buf, int n, const sockaddr_in& src) {
    const uint8_t src_slot = buf[12], dst = buf[13];
    SOCKET ls = INVALID_SOCKET;
    std::vector<sockaddr_in> targets;
    {
        std::lock_guard<std::mutex> lock(g_link_lock);
        if (!g_link_lan_host || g_link_sock == INVALID_SOCKET) return;
        if (std::memcmp(buf + 4, g_link_code, 8) != 0) return;
        auto it = g_link_members.find(src_slot);
        if (it == g_link_members.end() || !SameAddr(it->second.addr, src)) return;
        it->second.last = std::chrono::steady_clock::now();
        ls = g_link_sock;
        if (dst == 0) {
            for (auto& [s, m] : g_link_members)
                if (s != src_slot) targets.push_back(m.addr);
        } else {
            auto d = g_link_members.find(dst);
            if (d != g_link_members.end()) targets.push_back(d->second.addr);
        }
    }
    for (auto& t : targets)
        ::sendto(ls, reinterpret_cast<const char*>(buf), n, 0,
                 reinterpret_cast<const sockaddr*>(&t), sizeof(t));
}

void LinkLanRefresh(const uint8_t* buf, const sockaddr_in& src) {
    std::lock_guard<std::mutex> lock(g_link_lock);
    if (!g_link_lan_host) return;
    if (std::memcmp(buf + 4, g_link_code, 8) != 0) return;
    for (auto& [s, m] : g_link_members)
        if (SameAddr(m.addr, src)) {
            m.last = std::chrono::steady_clock::now();
            return;
        }
}

void LinkLanExpire(std::chrono::steady_clock::time_point now) {
    std::lock_guard<std::mutex> lock(g_link_lock);
    for (auto it = g_link_members.begin(); it != g_link_members.end();) {
        if (now - it->second.last > std::chrono::seconds(15)) {
            LOGI("xnet: link room %s, slot %u went quiet and is out", g_link_code, it->first);
            it = g_link_members.erase(it);
        } else {
            ++it;
        }
    }
}

// The room moves onto this Wi-Fi: a fresh socket bound to the LAN
// port (the old one was a client socket to a server), slot 1 is
// ours by definition, and the announcements start the roster.
void LinkEnterLanHost() {
    SOCKET ns = ::socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (ns == INVALID_SOCKET) return;
    int yes = 1;
    ::setsockopt(ns, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));
    ::setsockopt(ns, SOL_SOCKET, SO_BROADCAST, &yes, sizeof(yes));
    sockaddr_in any{};
    any.sin_family = AF_INET;
    any.sin_addr.s_addr = INADDR_ANY;
    any.sin_port = htons(linknet::kLanPort);
    if (::bind(ns, reinterpret_cast<const sockaddr*>(&any), sizeof(any)) != 0) {
        ::closesocket(ns);
        return;
    }
    {
        std::lock_guard<std::mutex> lock(g_link_lock);
        if (g_link_sock != INVALID_SOCKET) ::closesocket(g_link_sock);
        g_link_sock = ns;
        g_link_lan = true;
        g_link_lan_host = true;
        g_link_slot = 1;
        g_link_members.clear();
        g_link_announce_at = std::chrono::steady_clock::now() - std::chrono::seconds(10);
    }
    LOGI("xnet: link room %s is now hosted on this Wi-Fi", g_link_code);
}

void LinkWorker() {
    auto last_reg = std::chrono::steady_clock::now() - std::chrono::seconds(10);
    auto last_ping = last_reg;
    std::vector<uint8_t> buf(65536);
    while (g_link_run) {
        uint8_t slot;
        SOCKET ls;
        bool lan, lan_host, is_host;
        {
            std::lock_guard<std::mutex> lock(g_link_lock);
            slot = g_link_slot;
            ls = g_link_sock;
            lan = g_link_lan;
            lan_host = g_link_lan_host;
            is_host = g_link_host;
        }
        if (ls == INVALID_SOCKET) break;
        auto now = std::chrono::steady_clock::now();
        if (!slot && !lan) {
            // no assignment yet: walk the server list, three seconds
            // each, and settle on the last. A host that runs out of
            // servers takes the room onto this Wi-Fi instead - the
            // players next to him are never locked out by a dead
            // server (section 239).
            bool rotate = false, go_lan = false;
            {
                std::lock_guard<std::mutex> lock(g_link_lock);
                if (now - g_link_anchor_at >= std::chrono::seconds(3)) {
                    if (g_link_server_idx + 1 < g_link_servers.size()) {
                        g_link_server_idx++;
                        g_link_server = g_link_servers[g_link_server_idx];
                        g_link_anchor_at = now;
                        rotate = true;
                    } else if (is_host) {
                        go_lan = true;
                    } else {
                        g_link_anchor_at = now;  // a joiner keeps waiting on the last server
                    }
                }
            }
            if (rotate) last_reg = now - std::chrono::seconds(10);
            if (go_lan) {
                LinkEnterLanHost();
                continue;
            }
        }
        if (lan_host) {
            bool due = false;
            {
                std::lock_guard<std::mutex> lock(g_link_lock);
                if (now - g_link_announce_at >= std::chrono::seconds(1)) {
                    g_link_announce_at = now;
                    due = true;
                }
            }
            if (due) {
                LinkLanAnnounce();
                LinkLanExpire(now);
            }
        } else if (now - last_reg >= std::chrono::seconds(slot ? 5 : 1)) {
            LinkSendRegister();
            last_reg = now;
        }
        if (slot && now - last_ping >= std::chrono::seconds(1)) {
            // the ping meter's probes (section 308): a guest asks
            // the host, the host asks every member it has heard
            // from lately and shows the slowest answer
            last_ping = now;
            if (slot == 1) {
                uint8_t targets[7];
                int count = 0;
                {
                    std::lock_guard<std::mutex> lock(g_link_lock);
                    for (int s = 2; s <= 8; s++)
                        if (now - g_ping_seen[s] < std::chrono::seconds(10))
                            targets[count++] = uint8_t(s);
                }
                for (int i = 0; i < count; i++)
                    LinkPingProbe(targets[i], "T4PI", PingNowMs());
            } else {
                LinkPingProbe(1, "T4PI", PingNowMs());
            }
        }
        fd_set set;
        FD_ZERO(&set);
        FD_SET(ls, &set);
        timeval tv{0, 200000};
        if (::select(int(ls) + 1, &set, nullptr, nullptr, &tv) <= 0) continue;
        sockaddr_in src{};
        int sl = sizeof(src);
        int n = ::recvfrom(ls, reinterpret_cast<char*>(buf.data()), int(buf.size()), 0,
                           reinterpret_cast<sockaddr*>(&src), &sl);
        if (n < 0) continue;
        if (lan_host) {
            // the LAN host's serve half: joins, keepalives and
            // traffic to forward. Traffic addressed to slot 1 falls
            // through to the normal delivery below, and so does a
            // broadcast after it has been forwarded: a broadcast is
            // for every member's game, the host's included.
            if (n >= 15 && std::memcmp(buf.data(), "T4R1", 4) == 0) {
                LinkLanServeRegister(buf.data(), n, src);
                continue;
            }
            if (n >= 12 && std::memcmp(buf.data(), "T4K1", 4) == 0) {
                LinkLanRefresh(buf.data(), src);
                continue;
            }
            if (n > 18 && std::memcmp(buf.data(), "T4SL", 4) == 0 && buf[13] != 1) {
                LinkLanServeForward(buf.data(), n, src);
                if (buf[13] != 0) continue;
                // section 293: with the continue, a guest's session
                // search in a Wi-Fi-hosted room was forwarded to the
                // other members but never queued for the host's own
                // game, so the host never answered it and the
                // guest's server list stayed empty (beta-1.93
                // two-phone session: not one session advertisement
                // was sent by either phone). Fall through to the
                // delivery below instead.
            }
        }
        if (n >= 13 && std::memcmp(buf.data(), "T4LA", 4) == 0) {
            std::lock_guard<std::mutex> lock(g_link_lock);
            if (std::memcmp(buf.data() + 4, g_link_code, 8) == 0 && buf[12] >= 1 && buf[12] <= 8) {
                if (g_link_slot != buf[12])
                    LOGI("xnet: link room %s, we are slot %u (%s)", g_link_code, buf[12],
                         Ip(LinkIp(buf[12])).c_str());
                g_link_slot = buf[12];
            }
        } else if (n >= 12 && std::memcmp(buf.data(), "T4LX", 4) == 0) {
            std::lock_guard<std::mutex> lock(g_link_lock);
            if (std::memcmp(buf.data() + 4, g_link_code, 8) == 0) {
                LOGW("xnet: link room %s refused (full or gone)", g_link_code);
                g_link_rejected = true;
                g_link_on = false;
                g_link_slot = 0;
                g_link_run = false;
            }
        } else if (n > 18 && std::memcmp(buf.data(), "T4SL", 4) == 0) {
            uint8_t src_slot = buf[12];
            uint16_t sport, dport;
            std::memcpy(&sport, buf.data() + 14, 2);
            std::memcpy(&dport, buf.data() + 16, 2);
            if (src_slot < 1 || src_slot > 8) continue;
            std::lock_guard<std::mutex> lock(g_link_lock);
            if (!g_link_on || std::memcmp(buf.data() + 4, g_link_code, 8) != 0) continue;
            g_ping_seen[src_slot] = std::chrono::steady_clock::now();
            if (n == 18 + 8 && std::memcmp(buf.data() + 18, "T4PI", 4) == 0) {
                // a ping probe: answer it on the same road (section 308)
                uint8_t payload[8];
                std::memcpy(payload, "T4PO", 4);
                std::memcpy(payload + 4, buf.data() + 22, 4);
                LinkRouteRaw(ls, g_link_server, g_link_code, g_link_slot,
                             g_link_lan_host, g_link_members, src_slot, payload, 8);
                continue;
            }
            if (n == 18 + 8 && std::memcmp(buf.data() + 18, "T4PO", 4) == 0) {
                uint32_t token;
                std::memcpy(&token, buf.data() + 22, 4);
                const uint32_t rtt = PingNowMs() - token;
                if (rtt < 5000) {
                    const auto at = std::chrono::steady_clock::now();
                    if (g_link_slot == 1) {
                        g_ping_by_slot[src_slot] = int(rtt);
                        g_ping_by_at[src_slot] = at;
                    } else if (src_slot == 1) {
                        g_ping_ms = int(rtt);
                        g_ping_at = at;
                    }
                }
                continue;
            }
            if (n > 22 && std::memcmp(buf.data() + 18, "T4MS", 4) == 0) {
                // mod share rides the room channel, not the game
                if (g_link_share.size() < 256) {
                    g_link_share.push({src_slot, {buf.begin() + 18, buf.begin() + n}});
                    LinkWakeSignal();
                }
                continue;
            }
            LinkDatagram dg{LinkIp(src_slot), sport, {buf.begin() + 18, buf.begin() + n}};
            const bool is_ad = (n - 18 == 293);
            if (is_ad && dport == htons(5150)) {
                // a session advertisement waits in its own queue,
                // served only to the browser pump (section 378); at
                // the cap the stalest goes, not the new one - a late
                // listener needs the fresh copy
                if (g_link_ad_queue.size() >= 512) g_link_ad_queue.pop();
                g_link_ad_queue.push(dg);
            } else {
                auto& q = g_link_inbox[dport];
                // at the cap, the stalest datagram goes, not the new
                // one: a port nobody drains fills with periodic
                // re-advertisements, and the fresh copy is the one a
                // late listener needs
                if (q.size() >= 512) q.pop();
                q.push(dg);
            }
            if (is_ad) {
                g_link_ads.fetch_add(1);
                g_link_last_ad = dg;
                g_link_last_ad_at = std::chrono::steady_clock::now();
                std::memcpy(g_link_last_ad_code, g_link_code, 9);
            }
            LinkWakeSignal();
        }
    }
}

bool LinkResolve(const char* server, sockaddr_in& out) {
    std::string text = server ? server : "";
    text.erase(0, text.find_first_not_of(" \t"));
    text.erase(text.find_last_not_of(" \t") + 1);
    if (text.empty()) return false;
    std::string host = text;
    uint16_t port = 42425;
    if (size_t c = text.rfind(':'); c != std::string::npos) {
        host = text.substr(0, c);
        int p = std::atoi(text.c_str() + c + 1);
        if (p > 0 && p < 65536) port = uint16_t(p);
    }
    addrinfo hints{};
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_DGRAM;
    addrinfo* res = nullptr;
    if (getaddrinfo(host.c_str(), nullptr, &hints, &res) != 0 || !res) return false;
    out = *reinterpret_cast<sockaddr_in*>(res->ai_addr);
    freeaddrinfo(res);
    out.sin_port = htons(port);
    return true;
}

void LinkStop() {
    LinkSendLeave();
    g_link_run = false;
    if (g_link_thread.joinable()) g_link_thread.join();
    std::lock_guard<std::mutex> lock(g_link_lock);
    // The socket closes with the room (section 316, reversing
    // section 307's keep-it-open): a socket that served a Wi-Fi
    // room stays bound to the LAN port, and carried into the next
    // room as a client it sends that room's registers from the
    // serve port - on a phone whose own address the room list
    // points at, they land back on the phone itself and the real
    // host never hears one (the beta-1.102 log: after the first
    // leave, five fresh joins never received a slot). A member's
    // identity no longer rides its endpoint - the server and the
    // Wi-Fi host both reclaim by client id first (section 250),
    // and the goodbye above frees the seat outright - so a fresh
    // socket for every room costs nothing and carries nothing
    // stale across the boundary.
    if (g_link_sock != INVALID_SOCKET) {
        ::closesocket(g_link_sock);
        g_link_sock = INVALID_SOCKET;
    }
    g_link_on = false;
    g_link_slot = 0;
    g_link_rejected = false;
    g_link_code[0] = 0;
    g_link_last_ad_at = {};
    g_link_last_ad_code[0] = 0;
    g_link_servers.clear();
    g_link_server_idx = 0;
    g_link_lan = false;
    g_link_lan_host = false;
    g_link_members.clear();
    g_link_inbox.clear();
    g_link_ad_queue = {};
    g_link_sentto.clear();
}

bool LinkStart(const char* server, const char* name, const char* code, bool host,
               uint32_t mods_hash = 0, bool lan = false) {
    // the server argument may carry several addresses separated by
    // ';' (section 239): the worker walks them in order and settles
    // on the first that assigns a slot. A host with no address at
    // all goes straight to the Wi-Fi fallback in the worker.
    std::vector<sockaddr_in> addrs;
    if (server) {
        const std::string all(server);
        for (size_t at = 0;;) {
            const size_t semi = all.find(';', at);
            const std::string one =
                all.substr(at, semi == std::string::npos ? semi : semi - at);
            sockaddr_in a{};
            if (LinkResolve(one.c_str(), a)) addrs.push_back(a);
            if (semi == std::string::npos) break;
            at = semi + 1;
        }
    }
    if (addrs.empty() && (!host || lan)) return false;
    LinkStop();
    LinkWakeInit();
    // a fresh socket for every room (section 316): LinkStop closed
    // the last one with its room, binds and all
    SOCKET ls = ::socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (ls == INVALID_SOCKET) return false;
    {
        std::lock_guard<std::mutex> lock(g_link_lock);
        g_link_sock = ls;
        g_link_servers = addrs;
        g_link_server_idx = 0;
        g_link_server = addrs.empty() ? sockaddr_in{} : addrs[0];
        g_link_anchor_at = std::chrono::steady_clock::now();
        g_link_lan = lan;
        g_link_lan_host = false;
        g_link_members.clear();
        g_link_host = host;
        g_link_mods_hash = mods_hash;
        g_link_rejected = false;
        g_link_slot = 0;
        std::snprintf(g_link_name, sizeof(g_link_name), "%s", name ? name : "");
        if (host) {
            static const char kAbc[] = "0123456789ABCDEFGHJKMNPQRSTVWXYZ";
            static std::mt19937 rng{std::random_device{}()};
            for (int i = 0; i < 8; i++) g_link_code[i] = kAbc[rng() % 32];
            g_link_code[8] = 0;
        } else {
            std::snprintf(g_link_code, sizeof(g_link_code), "%s", code ? code : "");
        }
        g_link_on = true;
    }
    g_link_run = true;
    g_link_thread = std::thread(LinkWorker);
    LOGI("xnet: link room %s (%s) via %s", g_link_code, host ? "host" : "join", server ? server : "");
    return true;
}

std::vector<uint8_t> Gather(uint32_t bufs, uint32_t count) {
    std::vector<uint8_t> v;
    for (const Span& sp : Spans(bufs, count)) {
        auto p = static_cast<const uint8_t*>(HostPtr(sp.ptr));
        v.insert(v.end(), p, p + sp.len);
    }
    return v;
}

void Complete(uint32_t ovl, uint32_t status, uint32_t bytes) {
    W32(ovl + kOvlBytes, bytes);
    W32(ovl + kOvlStatus, status);
    Signal(R32(ovl + kOvlEvent));
}

// with g_lock held: false while no datagram is waiting
bool TryComplete(PendingRecv& p) {
    auto it = g_sockets.find(p.sock);
    if (it == g_sockets.end()) {
        Complete(p.ovl, WSAENOTSOCK, 0);
        return true;
    }
    int err = 0;
    int n = Recv(p.sock, it->second.s, p.spans, p.from, p.fromlen, err, p.ra);
    if (n == 293) {
        // Ad consumer trace, overlapped completions (section 375):
        // the plain recvfrom/recv trace cannot see this path.
        static int traced = 0;
        if (traced < 60) {
            traced++;
            LOGI("xnet: ad consumer via overlapped completion sock %X", p.sock);
        }
    }
    if (n < 0 && err == WSAEWOULDBLOCK) return false;
    Complete(p.ovl, n < 0 ? uint32_t(err) : 0, n < 0 ? 0 : uint32_t(n));
    return true;
}

void Pump() {
    for (;;) {
        fd_set set;
        FD_ZERO(&set);
        int nfds = 0;
        {
            std::lock_guard<std::mutex> lock(g_lock);
            for (auto& p : g_pending) {
                auto it = g_sockets.find(p.sock);
                if (it != g_sockets.end() && set.fd_count < FD_SETSIZE) {
                    FD_SET(it->second.s, &set);
                    nfds = std::max(nfds, int(it->second.s) + 1);
                }
            }
        }
        if (!set.fd_count) {
            Sleep(1);
            continue;
        }
        timeval tv{0, 2000};
        if (::select(nfds, &set, nullptr, nullptr, &tv) <= 0) {
            Sleep(1);
            continue;
        }
        std::lock_guard<std::mutex> lock(g_lock);
        for (size_t i = 0; i < g_pending.size();) {
            auto it = g_sockets.find(g_pending[i].sock);
            bool ready = it == g_sockets.end() || FD_ISSET(it->second.s, &set);
            if (ready && TryComplete(g_pending[i]))
                g_pending.erase(g_pending.begin() + ptrdiff_t(i));
            else
                i++;
        }
    }
}

void OwnXnAddr(uint8_t* x) {
    uint32_t me = LinkOwnIp();  // our virtual address while in a link room
    std::memset(x, 0, kXnAddrSize);
    std::memcpy(x, &me, 4);
    // Microsoft's OUI, then the address's last three bytes
    const uint8_t mac[6] = {0x00, 0x50, 0xF2, uint8_t(me >> 8), uint8_t(me >> 16), uint8_t(me >> 24)};
    std::memcpy(x + kXnAddrEnet, mac, 6);
}

void Random(uint32_t va, uint32_t n) {
    static std::mutex m;
    static std::mt19937 rng{std::random_device{}()};
    std::lock_guard<std::mutex> lock(m);
    auto p = static_cast<uint8_t*>(HostPtr(va));
    for (uint32_t i = 0; i < n; i++) p[i] = uint8_t(rng());
}

}  // namespace

namespace linknet {

bool HostRoom(const char* server, const char* name, uint32_t mods_hash) {
    return LinkStart(server, name, nullptr, true, mods_hash);
}

bool HostRoomLan(const char* name, uint32_t mods_hash) {
    // an empty server list is the worker's cue to take the room
    // onto this Wi-Fi itself - section 239's fallback, chosen on
    // purpose here instead of reached by silence
    return LinkStart("", name, nullptr, true, mods_hash);
}
// Joining the room this phone is already in is a no-op (section
// 250): a restart would close the socket and register again from
// a new endpoint, and the server - which keys members by
// endpoint until their silence expires - would hand out a fresh
// slot and keep the old one as a ghost. A few extra presses on a
// room row filled a room with copies of the same two phones
// this way, until the server refused the real join as "full".
bool AlreadyIn(const char* code) {
    return code && Active() && !Rejected() &&
           std::strcmp(RoomCode(), code) == 0;
}
bool JoinRoom(const char* server, const char* code) {
    if (AlreadyIn(code)) return true;
    return LinkStart(server, "PLAYER", code, false);
}
bool JoinRoomLan(const char* host_ip, const char* code) {
    if (AlreadyIn(code)) return true;
    // the anchor is the hosting phone itself, on the LAN port; the
    // worker registers with it exactly as it would with a server
    const std::string server = std::string(host_ip ? host_ip : "") + ":" +
                               std::to_string(kLanPort);
    return LinkStart(server.c_str(), "PLAYER", code, false, 0, true);
}
bool Lan() {
    std::lock_guard<std::mutex> lock(g_link_lock);
    return g_link_on && g_link_lan;
}
bool LanHost() {
    std::lock_guard<std::mutex> lock(g_link_lock);
    return g_link_on && g_link_lan_host;
}
void Leave() { LinkStop(); }
bool Active() {
    std::lock_guard<std::mutex> lock(g_link_lock);
    return g_link_on;
}
uint32_t AdsDelivered() { return g_link_ads.load(); }

bool LastAd(uint8_t out[293], uint32_t* age_ms) {
    std::lock_guard<std::mutex> lock(g_link_lock);
    if (g_link_last_ad.data.size() != 293 ||
        !g_link_last_ad_at.time_since_epoch().count() ||
        std::memcmp(g_link_last_ad_code, g_link_code, 9) != 0)
        return false;
    std::memcpy(out, g_link_last_ad.data.data(), 293);
    if (age_ms)
        *age_ms = (uint32_t)std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now() - g_link_last_ad_at).count();
    return true;
}
uint32_t SessionConnects() { return g_link_connects.load(); }
bool IsHost() {
    std::lock_guard<std::mutex> lock(g_link_lock);
    return g_link_on && g_link_host;
}
int PingMs() {
    // the ping meter's reading (section 308): a guest's round
    // trip to the host, or for the host the slowest member's -
    // -1 while nothing fresh enough is on hand to show
    std::lock_guard<std::mutex> lock(g_link_lock);
    if (!g_link_on || !g_link_slot) return -1;
    const auto now = std::chrono::steady_clock::now();
    if (g_link_slot != 1) {
        if (g_ping_ms < 0 || now - g_ping_at > std::chrono::seconds(3)) return -1;
        return g_ping_ms;
    }
    int worst = -1;
    for (int s = 2; s <= 8; s++)
        if (g_ping_by_slot[s] >= 0 && now - g_ping_by_at[s] <= std::chrono::seconds(3))
            worst = std::max(worst, g_ping_by_slot[s]);
    return worst;
}
bool Rejected() {
    std::lock_guard<std::mutex> lock(g_link_lock);
    return g_link_rejected;
}
uint8_t Slot() {
    std::lock_guard<std::mutex> lock(g_link_lock);
    return g_link_slot;
}
const char* RoomCode() {
    static thread_local char buf[9];
    std::lock_guard<std::mutex> lock(g_link_lock);
    std::memcpy(buf, g_link_code, 9);
    return buf;
}

void SendShare(const uint8_t* data, size_t len, uint8_t dst_slot) {
    SOCKET ls;
    sockaddr_in server;
    uint8_t slot;
    char code[9];
    bool lan_host_share = false;
    std::map<uint8_t, LanMember> share_members;
    {
        std::lock_guard<std::mutex> lock(g_link_lock);
        if (!g_link_on || !g_link_slot || g_link_sock == INVALID_SOCKET) return;
        ls = g_link_sock;
        server = g_link_server;
        slot = g_link_slot;
        std::memcpy(code, g_link_code, 9);
        lan_host_share = g_link_lan_host;
        if (lan_host_share) share_members = g_link_members;
    }
    std::vector<uint8_t> p(18 + len);
    std::memcpy(p.data(), "T4SL", 4);
    std::memcpy(p.data() + 4, code, 8);
    p[12] = slot;
    p[13] = dst_slot;
    const uint16_t port = htons(42426);  // a fixed marker port; the game never sees these
    std::memcpy(p.data() + 14, &port, 2);
    std::memcpy(p.data() + 16, &port, 2);
    if (len) std::memcpy(p.data() + 18, data, len);
    if (lan_host_share) {
        // hosted on this Wi-Fi: the member gets it directly
        if (dst_slot == 0) {
            for (auto& [s, m] : share_members)
                ::sendto(ls, reinterpret_cast<const char*>(p.data()), int(p.size()), 0,
                         reinterpret_cast<const sockaddr*>(&m.addr), sizeof(m.addr));
        } else {
            auto it = share_members.find(dst_slot);
            if (it != share_members.end())
                ::sendto(ls, reinterpret_cast<const char*>(p.data()), int(p.size()), 0,
                         reinterpret_cast<const sockaddr*>(&it->second.addr),
                         sizeof(it->second.addr));
        }
        return;
    }
    ::sendto(ls, reinterpret_cast<const char*>(p.data()), int(p.size()), 0,
             reinterpret_cast<const sockaddr*>(&server), sizeof(server));
}

bool PollShare(uint8_t& src_slot, std::vector<uint8_t>& out) {
    std::lock_guard<std::mutex> lock(g_link_lock);
    if (g_link_share.empty()) return false;
    src_slot = g_link_share.front().first;
    out = std::move(g_link_share.front().second);
    g_link_share.pop();
    return true;
}

}  // namespace linknet

namespace xnet {

void CloseSockets() {
    std::lock_guard<std::mutex> lock(g_lock);
    for (auto& [id, socket] : g_sockets) ::closesocket(socket.s);
    g_sockets.clear();
    g_pending.clear();
}

}  // namespace xnet

HLE_STDCALL(XNetStartup, 1) {
    Init();
    return 0;
}
HLE_STDCALL(WSAStartup, 2) {
    Init();
    if (a[1]) {
        std::memset(HostPtr(a[1]), 0, 400);
        W32(a[1], 0x02020202);  // wVersion, wHighVersion
    }
    return 0;
}
HLE_STDCALL(XNetGetEthernetLinkStatus, 0) { return kLinkUp; }
HLE_STDCALL(XOnlineStartup, 1) { return 0; }
HLE_STDCALL(XOnlineCleanup, 0) { return 0; }
HLE_STDCALL(WSAGetLastError, 0) { return t_error; }

HLE_STDCALL(XNetRandom, 2) {
    Random(a[0], a[1]);
    return 0;
}
HLE_STDCALL(XNetCreateKey, 2) {
    Random(a[0], 8);
    Random(a[1], 16);
    kernel::G<uint8_t>(a[0]) &= 0x0F;
    return 0;
}
HLE_STDCALL(XNetRegisterKey, 2) {
    std::lock_guard<std::mutex> lock(g_lock);
    std::memcpy(g_kid.data(), HostPtr(a[0]), 8);
    LOGI("xnet: session key registered");
    return 0;
}
HLE_STDCALL(XNetUnregisterKey, 1) { return 0; }

HLE_STDCALL(XNetGetTitleXnAddr, 1) {
    Init();
    OwnXnAddr(static_cast<uint8_t*>(HostPtr(a[0])));
    return kXnAddrEthernet;
}
HLE_STDCALL(XNetXnAddrToInAddr, 3) {
    uint32_t ina = R32(a[0]);
    if (!ina) return WSAEINVAL;
    if (ina != g_local && Private(ina) && !g_instance && !LinkAddr(ina)) {
        uint32_t join = JoinAddress(), remote = g_remote;
        if (join && !Private(join)) ina = join;
        else if (remote) ina = remote;
    }
    {
        std::lock_guard<std::mutex> lock(g_lock);
        std::memcpy(g_peers[ina].data(), HostPtr(a[0]), kXnAddrSize);
    }
    W32(a[2], ina);
    return 0;
}
HLE_STDCALL(XNetInAddrToXnAddr, 3) {
    uint32_t ina = a[0];
    uint8_t x[kXnAddrSize];
    std::lock_guard<std::mutex> lock(g_lock);
    auto it = g_peers.find(ina);
    if (!ina || ina == g_local || ina == LinkOwnIp()) {
        OwnXnAddr(x);
    } else if (it != g_peers.end()) {
        std::memcpy(x, it->second.data(), kXnAddrSize);
    } else {
        std::memset(x, 0, kXnAddrSize);
        std::memcpy(x, &ina, 4);
    }
    if (a[1]) std::memcpy(HostPtr(a[1]), x, kXnAddrSize);
    if (a[2]) std::memcpy(HostPtr(a[2]), g_kid.data(), 8);
    return 0;
}

HLE_STDCALL(XNetDnsLookup, 3) {
    std::string name = kernel::ReadCString(a[0], 256);
    uint32_t dns = mem::AllocSystem(kXnDnsSize);
    std::memset(HostPtr(dns), 0, kXnDnsSize);
    addrinfo hints{};
    hints.ai_family = AF_INET;
    addrinfo* res = nullptr;
    uint32_t count = 0;
    if (getaddrinfo(name.c_str(), nullptr, &hints, &res) == 0) {
        for (addrinfo* r = res; r && count < 8; r = r->ai_next)
            W32(dns + 8 + 4 * count++, reinterpret_cast<sockaddr_in*>(r->ai_addr)->sin_addr.s_addr);
        freeaddrinfo(res);
    }
    W32(dns, count ? 0 : WSAHOST_NOT_FOUND);
    W32(dns + 4, count);
    W32(a[2], dns);
    LOGI("xnet: dns %s -> %u addresses", name.c_str(), count);
    Signal(a[1]);
    return 0;
}
HLE_STDCALL(XNetDnsRelease, 1) {
    if (a[0]) mem::FreeSystem(a[0]);
    return 0;
}

static uint32_t AddSocket(SOCKET s, bool udp) {
    u_long on = 1;
    ::ioctlsocket(s, FIONBIO, &on);
    if (udp) {
        BOOL off = FALSE;
        DWORD ret = 0;
        WSAIoctl(s, kUdpConnReset, &off, sizeof(off), nullptr, 0, &ret, nullptr, nullptr);
    }
    std::lock_guard<std::mutex> lock(g_lock);
    uint32_t id = g_next_socket;
    g_next_socket += 4;
    g_sockets[id] = {s, udp, false, 0};
    return id;
}

HLE_STDCALL(socket, 3) {
    Init();
    uint32_t af = a[0], type = a[1];  // the protocol: UDP, or VDP, which is UDP between two copies of this
    if (af != AF_INET) return Fail(WSAEAFNOSUPPORT);
    bool udp = type == SOCK_DGRAM;
    if (!udp && type != SOCK_STREAM) return Fail(WSAESOCKTNOSUPPORT);
    SOCKET s = ::socket(AF_INET, int(type), udp ? IPPROTO_UDP : IPPROTO_TCP);
    if (s == INVALID_SOCKET) return Fail(HostError());
    uint32_t id = AddSocket(s, udp);
    LOGI("xnet: socket %X %s", id, udp ? "udp" : "tcp");
    return id;
}
HLE_STDCALL(closesocket, 1) {
    std::lock_guard<std::mutex> lock(g_lock);
    auto it = g_sockets.find(a[0]);
    if (it == g_sockets.end()) return Fail(WSAENOTSOCK);
    for (size_t i = 0; i < g_pending.size();) {
        if (g_pending[i].sock == a[0])
            g_pending.erase(g_pending.begin() + ptrdiff_t(i));
        else
            i++;
    }
    ::closesocket(it->second.s);
    g_sockets.erase(it);
    {
        std::lock_guard<std::mutex> llock(g_link_lock);
        g_link_sentto.erase(a[0]);
    }
    return 0;
}
HLE_STDCALL(shutdown, 2) {
    Socket k = Find(a[0]);
    if (k.s == INVALID_SOCKET) return Fail(WSAENOTSOCK);
    return ::shutdown(k.s, int(a[1])) == 0 ? 0 : Fail(HostError());
}
HLE_STDCALL(ioctlsocket, 3) {
    std::lock_guard<std::mutex> lock(g_lock);
    auto it = g_sockets.find(a[0]);
    if (it == g_sockets.end()) return Fail(WSAENOTSOCK);
    if (a[1] == uint32_t(FIONBIO)) {
        it->second.nonblocking = R32(a[2]) != 0;
        return 0;
    }
    u_long v = R32(a[2]);
    if (::ioctlsocket(it->second.s, long(a[1]), &v) != 0) return Fail(HostError());
    W32(a[2], uint32_t(v));
    return 0;
}
HLE_STDCALL(setsockopt, 5) {
    Socket k = Find(a[0]);
    if (k.s == INVALID_SOCKET) return Fail(WSAENOTSOCK);
    if (::setsockopt(k.s, int(a[1]), int(a[2]), static_cast<const char*>(HostPtr(a[3])), int(a[4])) == 0) return 0;
    LOG_FIRST(10, "xnet: setsockopt %X level %X option %X ignored (%d)", a[0], a[1], a[2], WSAGetLastError());
    return 0;
}
HLE_STDCALL(getsockopt, 5) {
    Socket k = Find(a[0]);
    if (k.s == INVALID_SOCKET) return Fail(WSAENOTSOCK);
    int len = int(R32(a[4]));
    if (::getsockopt(k.s, int(a[1]), int(a[2]), static_cast<char*>(HostPtr(a[3])), &len) != 0) return Fail(WSAGetLastError());
    W32(a[4], uint32_t(len));
    return 0;
}
HLE_STDCALL(getsockname, 3) {
    Socket k = Find(a[0]);
    if (k.s == INVALID_SOCKET) return Fail(WSAENOTSOCK);
    sockaddr_in me{};
    int len = sizeof(me);
    if (::getsockname(k.s, reinterpret_cast<sockaddr*>(&me), &len) != 0) return Fail(HostError());
    std::memcpy(HostPtr(a[1]), &me, sizeof(me));
    W32(a[2], sizeof(me));
    return 0;
}
HLE_STDCALL(bind, 3) {
    Socket k = Find(a[0]);
    if (k.s == INVALID_SOCKET) return Fail(WSAENOTSOCK);
    sockaddr_in at = GuestAddr(a[1]);
    if (g_instance && at.sin_addr.s_addr == INADDR_ANY) at.sin_addr.s_addr = g_local;
    if (::bind(k.s, reinterpret_cast<sockaddr*>(&at), sizeof(at)) != 0) {
        int e = HostError();
        if (e != WSAEADDRINUSE) {
            LOGW("xnet: bind %X to %s failed (%d)", a[0], Addr(at).c_str(), e);
            return Fail(e);
        }
        // The port is already held on this device - a leftover
        // socket from an earlier round is enough - and the shipped
        // game has no road back from a failed bind: its network
        // startup debug-breaks and the process dies (section 314,
        // a host start at 402 s in the beta-1.101 log). The room
        // layer routes on the socket record's port, not the OS
        // one, so retry once with reuse allowed and then take an
        // ephemeral OS port, keep the guest port on the record,
        // and tell the game it bound.
        int yes = 1;
        ::setsockopt(k.s, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));
        if (::bind(k.s, reinterpret_cast<sockaddr*>(&at), sizeof(at)) != 0) {
            sockaddr_in any = at;
            any.sin_port = 0;
            if (::bind(k.s, reinterpret_cast<sockaddr*>(&any), sizeof(any)) != 0) {
                LOGW("xnet: bind %X to %s failed (%d)", a[0], Addr(at).c_str(), e);
                return Fail(e);
            }
        }
        LOGI("xnet: bind %X to %s was taken; the socket record keeps the port on a fallback OS bind",
             a[0], Addr(at).c_str());
        std::lock_guard<std::mutex> lock(g_lock);
        if (auto it = g_sockets.find(a[0]); it != g_sockets.end())
            it->second.port = at.sin_port;
        return 0;
    }
    LOGI("xnet: bind %X to %s", a[0], Addr(at).c_str());
    sockaddr_in me{};
    int len = sizeof(me);
    ::getsockname(k.s, reinterpret_cast<sockaddr*>(&me), &len);
    std::lock_guard<std::mutex> lock(g_lock);
    if (auto it = g_sockets.find(a[0]); it != g_sockets.end()) it->second.port = me.sin_port;
    return 0;
}
HLE_STDCALL(connect, 3) {
    Socket k = Find(a[0]);
    if (k.s == INVALID_SOCKET) return Fail(WSAENOTSOCK);
    sockaddr_in to = GuestAddr(a[1]);
    LOGI("xnet: connect %X -> %s", a[0], Addr(to).c_str());
    if ((ntohl(to.sin_addr.s_addr) & 0xFFFFFF00u) == 0x0AFA0000u)
        g_link_connects.fetch_add(1);  // a room peer (10.250.0.x)
    // Remember the peer on the socket record (section 303): a later
    // plain send() on this socket names no destination, and the link
    // room layer needs the peer to carry the packet at all.
    auto note_peer = [&] {
        std::lock_guard<std::mutex> lock(g_lock);
        auto it = g_sockets.find(a[0]);
        if (it != g_sockets.end()) {
            it->second.peer = to;
            it->second.has_peer = true;
        }
    };
    if (::connect(k.s, reinterpret_cast<sockaddr*>(&to), sizeof(to)) == 0) {
        note_peer();
        return 0;
    }
    int e = HostError();
    if (e != WSAEWOULDBLOCK || k.nonblocking) return Fail(e);
    if (!Wait(k.s, true, 10000)) return Fail(WSAETIMEDOUT);
    int err = 0, len = sizeof(err);
    ::getsockopt(k.s, SOL_SOCKET, SO_ERROR, reinterpret_cast<char*>(&err), &len);
    if (err) return Fail(err);
    note_peer();
    return 0;
}
HLE_STDCALL(listen, 2) {
    Socket k = Find(a[0]);
    if (k.s == INVALID_SOCKET) return Fail(WSAENOTSOCK);
    return ::listen(k.s, int(a[1])) == 0 ? 0 : Fail(WSAGetLastError());
}
// a blocking call that has waited this long says so once in the
// log (section 189): a guest thread parked inside one of the wait
// loops below is otherwise indistinguishable from a freeze - which
// is exactly what a stock System Link host looked like on device,
// its log ending mid-menu with nothing after
struct WaitNote {
    std::chrono::steady_clock::time_point t0 = std::chrono::steady_clock::now();
    bool noted = false;
    void Tick(const char* what, uint32_t sock) {
        if (noted) return;
        if (std::chrono::steady_clock::now() - t0 < std::chrono::seconds(3)) return;
        noted = true;
        LOGI("xnet: %s %X still waiting after 3 s (blocking socket)", what, sock);
    }
};

HLE_STDCALL(accept, 3) {
    WaitNote note;
    for (;;) {
        Socket k = Find(a[0]);
        if (k.s == INVALID_SOCKET) return Fail(WSAENOTSOCK);
        sockaddr_in from{};
        int len = sizeof(from);
        SOCKET s = ::accept(k.s, reinterpret_cast<sockaddr*>(&from), &len);
        if (s != INVALID_SOCKET) {
            if (a[1]) std::memcpy(HostPtr(a[1]), &from, sizeof(from));
            if (a[2]) W32(a[2], sizeof(from));
            LOGI("xnet: accept %X from %s", a[0], Addr(from).c_str());
            return AddSocket(s, false);
        }
        int e = WSAGetLastError();
        if (e != WSAEWOULDBLOCK || k.nonblocking) return Fail(e);
        WaitRecv(k.s, 50);
        note.Tick("accept", a[0]);
    }
}
// Would a receive on this guest socket be served from the room
// inbox right now? Same two rules as LinkInboxRecv - the bound
// port's queue first, then the port the socket last sent to -
// but peeking, so nothing is consumed.
bool LinkPending(uint32_t sock) {
    uint16_t port = 0;
    if (auto it = g_sockets.find(sock); it != g_sockets.end()) port = it->second.port;
    std::lock_guard<std::mutex> lock(g_link_lock);
    auto has = [&](uint16_t p) {
        auto q = g_link_inbox.find(p);
        return q != g_link_inbox.end() && !q->second.empty();
    };
    if (port && has(port)) return true;
    // a waiting advertisement also makes a session-port socket
    // readable (section 378): the peek has no caller to check, and
    // a spurious wake costs the other pump one empty receive
    if (port == htons(5150) && !g_link_ad_queue.empty()) return true;
    auto st = g_link_sentto.find(sock);
    if (st != g_link_sentto.end() && st->second.first != port &&
        std::chrono::steady_clock::now() - st->second.second < std::chrono::seconds(15)) {
        if (st->second.first == htons(5150) && !g_link_ad_queue.empty()) return true;
        return has(st->second.first);
    }
    return false;
}

HLE_STDCALL(select, 5) {
    uint32_t guest[3] = {a[1], a[2], a[3]};
    fd_set host[3];
    std::vector<std::pair<uint32_t, SOCKET>> used[3];
    int total = 0;
    for (int i = 0; i < 3; i++) {
        FD_ZERO(&host[i]);
        if (!guest[i]) continue;
        uint32_t n = std::min(R32(guest[i]), kFdSetMax);
        for (uint32_t j = 0; j < n; j++) {
            uint32_t id = R32(guest[i] + 4 + 4 * j);
            Socket k = Find(id);
            if (k.s == INVALID_SOCKET) continue;
            FD_SET(k.s, &host[i]);
            used[i].push_back({id, k.s});
            total++;
        }
    }
    timeval tv{};
    timeval* ptv = nullptr;
    if (a[4]) {
        tv.tv_sec = long(R32(a[4]));
        tv.tv_usec = long(R32(a[4] + 4));
        ptv = &tv;
    }
    if (!total) {
        if (ptv) Sleep(DWORD(tv.tv_sec * 1000 + tv.tv_usec / 1000));
    } else {
        // a select with no timeout parks the guest until a socket
        // is ready; on an empty LAN that can be forever (section
        // 189) - leave a marker so the hang names itself
        if (!ptv) LOG_FIRST(10, "xnet: select waits with no timeout on %d socket(s)", total);
        // nfds must cover the highest host fd in the sets; with the
        // Winsock-style 0 this select could never report a ready
        // socket, so a guest waiting on it for a session reply hung
        // forever when nobody answered (section 144).
        int nfds = 0;
        for (int i = 0; i < 3; i++)
            for (auto& [id, s] : used[i]) nfds = std::max(nfds, int(s) + 1);
        if (g_link_wake_r != INVALID_SOCKET) nfds = std::max(nfds, int(g_link_wake_r) + 1);
        // Room traffic lands in the link inbox, not on the real
        // socket, so a wait on the real socket alone sleeps
        // through it until the guest's own timeout runs out. Over
        // the community server that took ~640 ms per discovery
        // round - the game had stopped collecting answers for the
        // round before its pump woke, so a good advertisement
        // never became a server entry. On Wi-Fi the same wait
        // only worked because the broadcast also arrives over the
        // air and wakes the real socket in time. So wait in short
        // slices with the room wake socket in the set, and count
        // a socket readable when the inbox can serve it.
        const auto began = std::chrono::steady_clock::now();
        const auto deadline = ptv ? began + std::chrono::seconds(tv.tv_sec) +
                                        std::chrono::microseconds(tv.tv_usec)
                                  : std::chrono::steady_clock::time_point::max();
        fd_set result[3];
        for (int i = 0; i < 3; i++) FD_ZERO(&result[i]);
        for (;;) {
            std::vector<uint32_t> link_ready;
            if (guest[0])
                for (auto& [id, s] : used[0])
                    if (LinkPending(id)) link_ready.push_back(id);
            long slice_us = 10000;
            if (!link_ready.empty()) slice_us = 0;
            else if (ptv) {
                long left = long(std::chrono::duration_cast<std::chrono::microseconds>(
                                     deadline - std::chrono::steady_clock::now())
                                     .count());
                if (left < slice_us) slice_us = std::max(0L, left);
            }
            fd_set poll[3];
            for (int i = 0; i < 3; i++) poll[i] = host[i];
            if (g_link_wake_r != INVALID_SOCKET) FD_SET(g_link_wake_r, &poll[0]);
            timeval stv{slice_us / 1000000, slice_us % 1000000};
            int pr = ::select(nfds, guest[0] ? &poll[0] : nullptr,
                              guest[1] ? &poll[1] : nullptr,
                              guest[2] ? &poll[2] : nullptr, &stv);
            if (pr < 0) return Fail(HostError());
            bool woke = g_link_wake_r != INVALID_SOCKET && FD_ISSET(g_link_wake_r, &poll[0]);
            if (woke) {
                char buf[256];
                while (::recv(g_link_wake_r, buf, sizeof(buf), 0) > 0) {
                }
            }
            if (pr - (woke ? 1 : 0) > 0 || !link_ready.empty()) {
                for (int i = 0; i < 3; i++) result[i] = poll[i];
                for (uint32_t id : link_ready)
                    for (auto& [uid, s] : used[0])
                        if (uid == id) FD_SET(s, &result[0]);
                if (!link_ready.empty())
                    LOG_FIRST(20, "xnet: select returns for link data on %X after %d ms",
                              link_ready[0],
                              int(std::chrono::duration_cast<std::chrono::milliseconds>(
                                      std::chrono::steady_clock::now() - began)
                                      .count()));
                break;
            }
            if (ptv && std::chrono::steady_clock::now() >= deadline) break;
        }
        for (int i = 0; i < 3; i++) host[i] = result[i];
    }
    uint32_t ready_total = 0;
    for (int i = 0; i < 3; i++) {
        if (!guest[i]) continue;
        uint32_t k = 0;
        for (auto& [id, s] : used[i])
            if (FD_ISSET(s, &host[i])) W32(guest[i] + 4 + 4 * k++, id);
        W32(guest[i], k);
        ready_total += k;
    }
    return ready_total;
}

HLE_STDCALL(recvfrom, 6) {
    std::vector<Span> spans{{a[1], a[2]}};
    const uint32_t ra = *static_cast<const uint32_t*>(HostPtr(ctx.esp));
    WaitNote note;
    for (;;) {
        Socket k = Find(a[0]);
        if (k.s == INVALID_SOCKET) return Fail(WSAENOTSOCK);
        int err = 0;
        int n;
        {
            std::lock_guard<std::mutex> lock(g_lock);
            n = Recv(a[0], k.s, spans, a[4], a[5], err, ra);
        }
        if (n == 293) {
            // Ad consumer trace (section 368): which guest code
            // path takes a session advertisement off the socket,
            // on each transport. The return address on the guest
            // stack names the caller.
            static int traced = 0;
            if (traced < 300) {
                traced++;
                LOGI("xnet: ad consumer ra %08X sock %X via recvfrom", ra, a[0]);
            }
        }
        if (n >= 0) return uint32_t(n);
        if (err != WSAEWOULDBLOCK || k.nonblocking) return Fail(err);
        WaitRecv(k.s, 50);
        note.Tick("recvfrom", a[0]);
    }
}
// A connected socket's plain recv/send pair goes through the same
// Recv/Send as every other shape (section 303): Recv serves the link
// room's inbox before the real socket, and Send offers the packet to
// the room layer under the socket's connected peer. Both used to call
// the OS directly, which bypassed the room in both directions - in a
// link room the peer is a virtual address, so the session handshake
// the game runs over its connected socket never reached the host and
// no reply could ever find its way back.
HLE_STDCALL(recv, 4) {
    WaitNote note;
    for (;;) {
        Socket k = Find(a[0]);
        if (k.s == INVALID_SOCKET) return Fail(WSAENOTSOCK);
        if (!k.udp) {
            // stream sockets keep the direct read: Recv works one
            // datagram at a time and would cut a stream read that
            // returns more than the guest asked for
            int n = ::recv(k.s, static_cast<char*>(HostPtr(a[1])), int(a[2]), int(a[3]));
            if (n >= 0) return uint32_t(n);
            int e = WSAGetLastError();
            if (e != WSAEWOULDBLOCK || k.nonblocking) return Fail(e);
        } else {
            std::vector<Span> spans{{a[1], a[2]}};
            int err = 0;
            int n;
            const uint32_t ra = *static_cast<const uint32_t*>(HostPtr(ctx.esp));
            {
                std::lock_guard<std::mutex> lock(g_lock);
                n = Recv(a[0], k.s, spans, 0, 0, err, ra);
            }
            if (n == 293) {
                static int traced = 0;
                if (traced < 300) {
                    traced++;
                    LOGI("xnet: ad consumer ra %08X sock %X via recv", ra, a[0]);
                }
            }
            if (n >= 0) return uint32_t(n);
            if (err != WSAEWOULDBLOCK || k.nonblocking) return Fail(err);
        }
        WaitRecv(k.s, 50);
        note.Tick("recv", a[0]);
    }
}
HLE_STDCALL(send, 4) {
    for (;;) {
        Socket k = Find(a[0]);
        if (k.s == INVALID_SOCKET) return Fail(WSAENOTSOCK);
        int n = k.udp ? Send(a[0], k.s, static_cast<const uint8_t*>(HostPtr(a[1])), int(a[2]), nullptr)
                      : ::send(k.s, static_cast<const char*>(HostPtr(a[1])), int(a[2]), int(a[3]));
        if (n >= 0) return uint32_t(n);
        int e = HostError();
        if (e != WSAEWOULDBLOCK || k.nonblocking) return Fail(e);
        Wait(k.s, true, 50);
    }
}
HLE_STDCALL(sendto, 6) {
    Socket k = Find(a[0]);
    if (k.s == INVALID_SOCKET) return Fail(WSAENOTSOCK);
    sockaddr_in to{};
    if (a[4]) to = GuestAddr(a[4]);
    if (int(a[2]) == 17) {
        // Ad consumer trace, search side (section 368).
        static int traced = 0;
        if (traced < 30) {
            traced++;
            uint32_t ra = *static_cast<const uint32_t*>(HostPtr(ctx.esp));
            LOGI("xnet: search source ra %08X sock %X", ra, a[0]);
        }
    }
    int n = Send(a[0], k.s, static_cast<const uint8_t*>(HostPtr(a[1])), int(a[2]), a[4] ? &to : nullptr);
    return n < 0 ? Fail(HostError()) : uint32_t(n);
}

namespace {

uint32_t SendOverlapped(uint32_t sock, uint32_t bufs, uint32_t count, uint32_t sent, uint32_t to_va, uint32_t ovl) {
    Socket k = Find(sock);
    if (k.s == INVALID_SOCKET) return Fail(WSAENOTSOCK);
    auto data = Gather(bufs, count);
    sockaddr_in to{};
    if (to_va) to = GuestAddr(to_va);
    int n = Send(sock, k.s, data.data(), int(data.size()), to_va ? &to : nullptr);
    if (n < 0) return Fail(HostError());
    if (sent) W32(sent, uint32_t(n));
    if (ovl) Complete(ovl, 0, uint32_t(n));
    return 0;
}

uint32_t RecvOverlapped(uint32_t sock, uint32_t bufs, uint32_t count, uint32_t received, uint32_t flags, uint32_t from,
                        uint32_t fromlen, uint32_t ovl, uint32_t ra) {
    PendingRecv p{sock, ovl, from, fromlen, ra, Spans(bufs, count)};
    WaitNote note;
    for (;;) {
        Socket k = Find(sock);
        if (k.s == INVALID_SOCKET) return Fail(WSAENOTSOCK);
        std::unique_lock<std::mutex> lock(g_lock);
        int err = 0;
        int n = Recv(sock, k.s, p.spans, from, fromlen, err, ra);
        if (n >= 0) {
            if (received) W32(received, uint32_t(n));
            if (flags) W32(flags, 0);
            if (ovl) Complete(ovl, 0, uint32_t(n));
            return 0;
        }
        if (err != WSAEWOULDBLOCK) return Fail(err);
        if (ovl) {
            W32(ovl + kOvlStatus, kOvlPending);
            if (auto o = kernel::FromHandle(R32(ovl + kOvlEvent))) kernel::ResetEvent(*o);
            g_pending.push_back(std::move(p));
            return Fail(WSA_IO_PENDING);
        }
        if (k.nonblocking) return Fail(err);
        lock.unlock();
        WaitRecv(k.s, 50);
        note.Tick("WSARecv", sock);
    }
}

}  // namespace

// Ad consumer trace for the overlapped receives (section 375):
// name the guest caller when a session advertisement completes at
// once; completions that pend are traced in TryComplete.
static uint32_t AdTraceOverlapped(uint32_t rc, uint32_t sock, uint32_t received, uint32_t ra, const char* via) {
    if (rc == 0 && received && R32(received) == 293) {
        static int traced = 0;
        if (traced < 60) {
            traced++;
            LOGI("xnet: ad consumer ra %08X sock %X via %s", ra, sock, via);
        }
    }
    return rc;
}

HLE_STDCALL(WSARecvFrom, 9) {
    uint32_t ra = *static_cast<const uint32_t*>(HostPtr(ctx.esp));
    return AdTraceOverlapped(RecvOverlapped(a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], ra), a[0], a[3], ra, "wsarecvfrom");
}
HLE_STDCALL(WSARecv, 7) {
    uint32_t ra = *static_cast<const uint32_t*>(HostPtr(ctx.esp));
    return AdTraceOverlapped(RecvOverlapped(a[0], a[1], a[2], a[3], a[4], 0, 0, a[5], ra), a[0], a[3], ra, "wsarecv");
}
HLE_STDCALL(WSASendTo, 9) { return SendOverlapped(a[0], a[1], a[2], a[3], a[5], a[7]); }
HLE_STDCALL(WSASend, 7) { return SendOverlapped(a[0], a[1], a[2], a[3], 0, a[5]); }

HLE_STDCALL(WSAGetOverlappedResult, 5) {
    uint32_t ovl = a[1];
    WaitNote note;
    for (;;) {
        {
            std::lock_guard<std::mutex> lock(g_lock);
            auto it = std::find_if(g_pending.begin(), g_pending.end(), [&](const PendingRecv& p) { return p.ovl == ovl; });
            if (it == g_pending.end() || TryComplete(*it)) {
                if (it != g_pending.end()) g_pending.erase(it);
                uint32_t status = R32(ovl + kOvlStatus);
                if (status == kOvlPending) {
                    t_error = WSA_IO_INCOMPLETE;
                    return 0;
                }
                if (a[2]) W32(a[2], R32(ovl + kOvlBytes));
                if (a[4]) W32(a[4], 0);
                if (status) {
                    t_error = status;
                    return 0;
                }
                return 1;
            }
        }
        if (!a[3]) {
            t_error = WSA_IO_INCOMPLETE;
            return 0;
        }
        Sleep(1);
        note.Tick("WSAGetOverlappedResult", ovl);
    }
}
HLE_STDCALL(WSACancelOverlappedIO, 1) {
    std::lock_guard<std::mutex> lock(g_lock);
    for (size_t i = 0; i < g_pending.size();) {
        if (g_pending[i].sock == a[0]) {
            Complete(g_pending[i].ovl, WSA_OPERATION_ABORTED, 0);
            g_pending.erase(g_pending.begin() + ptrdiff_t(i));
        } else {
            i++;
        }
    }
    return 0;
}
