#pragma once
// CNetworkPC (RTTI): Bugstar transport over Winsock (units.txt row 0x5b3730). Its functions take no fields.
// The slot names are from the Winsock calls inside (no other source): Connect = socket + connect,
// Disconnect = closesocket, Send = send, Receive = recv until the buffer is full.
#include "BugstarInterface.h"

struct SockAddrIn { // Winsock sockaddr_in
    short sin_family;
    unsigned short sin_port;
    unsigned int sin_addr; // u_long: 4 bytes on Win32
    char sin_zero[8];
};

class CNetworkPC : public CBugstarNetwork { // vtable 0x8b1c50
public:
    CNetworkPC();                                     // 0x5b3650
    virtual ~CNetworkPC();                            // slot 0: scalar deleting dtor 0x5b3810
    virtual int Connect(int port, const char* ip);    // 0x5b3730 the socket, 0 on failure
    virtual int Disconnect(int s);                    // 0x5b3780
    virtual int Send(int s, const void* data, int n); // 0x5b37a0
    virtual int Receive(int s, void* data, int n);    // 0x5b37d0
};
