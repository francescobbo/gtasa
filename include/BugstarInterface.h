#pragma once
// CBugstarInterface virtual names from the Android bugstarinterface.h.

// the transport (RTTI; CNetworkPC derives from it, slots 0x5b3810.. )
class CBugstarNetwork { // vtable 0x8b1c38; slot names from the Winsock calls in CNetworkPC's overrides
public:
    virtual ~CBugstarNetwork() {}                                    // slot 0: scalar deleting dtor 0x5b3620
    virtual int Connect(int port, const char* ip) = 0;               // opens a connection: the socket, 0 on failure (called by CBugstarInterface::Func_5154d0)
    virtual int Disconnect(int socket) = 0;                          // closes it
    virtual int Send(int socket, const void* data, int n) = 0;       // sends (implemented by CNetworkPC, ret 0xc)
    virtual int Receive(int socket, void* data, int n) = 0;          // receives (implemented by CNetworkPC, ret 0xc)
};

class CBugstarInterface { // vtable 0x8ad848
public:
    CBugstarInterface(CBugstarNetwork* network); // 0x515120
    virtual ~CBugstarInterface();                // 0x515140; slot 0: scalar deleting dtor 0x5154a0
    virtual void Init();                         // 0x515150
    virtual void Term();                         // 0x515160
    virtual void ReadConfigData() = 0;
    virtual void ParseParameterLine(const char* line);  // 0x515260 a "key: value" line of the settings
    void Func_515170(const void* data, int n);          // 0x515170 sends {n, data, 0}
    void Func_5151d0(void** data, int* n);              // 0x5151d0 receives {n, data, 0} (allocated)
    int Func_5154d0(int type, const void* data, int n); // 0x5154d0 one message to the target ip (returns 0)
    void Func_5155b0(float x, float y, float z, const char* grid, const char* name, const void* image,
                     int imageSize); // 0x5155b0 a bug report: position, grid, screenshot
    void Func_5158e0();              // 0x5158e0 reads the 4 lines of bugstar.cnf (ParseParameterLine)
    CBugstarNetwork* m_network;      // +0x4
    int field_8;                     // +0x8
    int m_socket;                    // +0xc
    char m_method[10];               // +0x10 "method"
    char m_userName[0x40];           // +0x1a "user_name"
    char m_targetName[0x40];         // +0x5a "target_name"
    char m_targetIp[1];              // +0x9a "target_ip" (length unknown)
};
