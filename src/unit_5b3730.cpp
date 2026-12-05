// units.txt row 0x5b3730-0x5b3832: CNetworkPC (Bugstar transport over Winsock).
// The functions take no `this`; they are CBugstarNetwork slots 1..3 in the original's vtable.
// Winsock is called by name here; the original calls ordinals 23, 9, 11, 4, 3 and 19.
#include "BugstarInterface.h"
#include "NetworkPC.h"

extern "C" {
int __stdcall socket(int af, int type, int protocol);
unsigned short __stdcall htons(int hostshort);
unsigned long __stdcall inet_addr(const char* cp);
int __stdcall connect(int s, const void* name, int namelen);
int __stdcall closesocket(int s);
int __stdcall send(int s, const char* buf, int len, int flags);
int __stdcall recv(int s, char* buf, int len, int flags);
}

// 0x5b3730
int CNetworkPC::Vfunc1(int port, const char* ip) {
    int s = socket(2, 1, 0);
    SockAddrIn sa;
    sa.sin_family = 2;
    sa.sin_port = htons(port);
    sa.sin_addr = inet_addr(ip);
    return connect(s, &sa, 0x10) != -1 ? s : 0;
}

// 0x5b3780
int CNetworkPC::Vfunc2(int s) {
    closesocket(s);
    return 1;
}

// 0x5b37a0
int CNetworkPC::Vfunc3(int s, const void* data, int n) {
    int r = send(s, (const char*)data, n, 0);
    return r != -1 ? r : 0;
}

// 0x5b37d0
int CNetworkPC::Vfunc4(int s, void* data, int n) {
    int r = 0;
    while (n > 0) {
        r = recv(s, (char*)data, n, 0);
        if (r < 0) return r;
        if (r == 0) return 0;
        n -= r;
        data = (char*)data + r;
    }
    return r;
}

// 0x5b3810 target: ??_GCBugstarNetwork@@UAEPAXI@Z
// NOTE: this is really CNetworkPC's slot 0 (vtable 0x8b1c50): its dtor stores only CBugstarNetwork's vtable
// 0x8b1c38 (the base dtor inlined, own store elided). Defined here as CBugstarNetwork's because a derived
// dtor here calls the out-of-line base one; vtcheck therefore maps the symbol to this address, not 0x5b3620.
CBugstarNetwork::~CBugstarNetwork() {}
