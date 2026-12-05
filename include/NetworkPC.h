#pragma once
// CNetworkPC (RTTI): Bugstar transport over Winsock (units.txt row 0x5b3730). Its functions take no fields.
struct SockAddrIn { // Winsock sockaddr_in
    short sin_family;
    unsigned short sin_port;
    unsigned long sin_addr;
    char sin_zero[8];
};

class CNetworkPC {
public:
    int Vfunc1(int port, const char* ip);
    int Vfunc2(int s);
    int Vfunc3(int s, const void* data, int n);
    int Vfunc4(int s, void* data, int n);
};
