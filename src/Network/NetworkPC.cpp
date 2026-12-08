// Boundary: unproven: CBugstarNetwork deleting destructor (0x5b3620), the CNetworkPC constructor and Winsock calls (NetworkPC.h, BugstarInterface.h), and the WSAStartup start-up pair 0x5b3670/0x5b3690 that shares the run; address run 0x5b3620-0x5b3832

// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include <stdio.h>
#include <stdlib.h>
#include "BugstarInterface.h"
#include "NetworkPC.h"
char g_c412f8; // 0xc412f8

extern "C" int __stdcall WSAStartup(int version, void* data); // 0x84c86c (ws2_32 ordinal 115)
extern "C" int __stdcall WSACleanup();                        // 0x84c866 (ws2_32 ordinal 116)
#ifdef GTA_PORT
#undef htons // a macro in the macOS <stdlib.h> (sys/_endian.h)
#endif
extern "C" {
int __stdcall socket(int af, int type, int protocol);
unsigned short __stdcall htons(int hostshort);
unsigned int __stdcall inet_addr(const char* cp);
int __stdcall connect(int s, const void* name, int namelen);
int __stdcall closesocket(int s);
int __stdcall send(int s, const char* buf, int len, int flags);
int __stdcall recv(int s, char* buf, int len, int flags);
}

// 0x5b3670
void Func_5b3670(char a0) { g_c412f8 = a0; }

// 0x5b3690
bool Func_5b3690() {
    unsigned int wsa[100];
    printf("Starting WinSock API...\n");
    if (WSAStartup(0x101, wsa) != 0) {
        printf("No usable WINSOCK.DLL found\n");
        exit(1);
    }
    if ((char)wsa[0] != 1 && (char)(wsa[0] >> 8) != 1) {
        printf("WINSOCK.DLL does not support version 1.1\n");
        WSACleanup();
        exit(1);
    }
    g_c412f8 = 1;
    return true;
}
// units.txt row 0x5b3730-0x5b3832: CNetworkPC (Bugstar transport over Winsock).
// The functions take no `this`; they are CBugstarNetwork slots 1..3 in the original's vtable.
// Winsock is called by name here; the original calls ordinals 23, 9, 11, 4, 3 and 19.

// 0x5b3730
int CNetworkPC::Connect(int port, const char* ip) {
    int s = socket(2, 1, 0);
    SockAddrIn sa;
    sa.sin_family = 2;
    sa.sin_port = htons(port);
    sa.sin_addr = inet_addr(ip);
    return connect(s, &sa, 0x10) != -1 ? s : 0;
}

// 0x5b3780
int CNetworkPC::Disconnect(int s) {
    closesocket(s);
    return 1;
}

// 0x5b37a0
int CNetworkPC::Send(int s, const void* data, int n) {
    int r = send(s, (const char*)data, n, 0);
    return r != -1 ? r : 0;
}

// 0x5b37d0
int CNetworkPC::Receive(int s, void* data, int n) {
    int r = 0;
    while (n > 0) {
        r = recv(s, (char*)data, n, 0);
        if (r < 0) return r;
        if (r) {
            n -= r;
            data = (char*)data + r;
        } else break;
    }
    return r;
}

// 0x5b3620 target: ??_GCBugstarNetwork@@UAEPAXI@Z
// (the base's scalar deleting dtor, from its inline dtor in BugstarInterface.h: this object emits CBugstarNetwork's
// vtable because the ctor below inlines the base ctor; the original has it just before that ctor)

// the ctor lies in the row 0x5b3642 of units.txt; it is here because it emits the class's vtable

// 0x5b3650
CNetworkPC::CNetworkPC() {}

// 0x5b3810 target: ??_GCNetworkPC@@UAEPAXI@Z
// CNetworkPC's slot 0 (vtable 0x8b1c50): the scalar deleting dtor stores only CBugstarNetwork's vtable
// 0x8b1c38 (the base dtor inlined from the header, the own store elided).
CNetworkPC::~CNetworkPC() {}

// Constant-return routines retained by retail; original owning type is unestablished.
// 0x5b3720
char Func_5b3720() { return 1; }
