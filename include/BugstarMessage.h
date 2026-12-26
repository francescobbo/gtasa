#pragma once
// CBugstarMessage: the message buffer that CBugstarInterface::Func_5155b0 builds on the stack for a bug
// report, then sends (Func_5154d0). It appends typed fields {int type, int size, bytes} (strings "XCoord",
// "ZCoord", "grid", "ScreenShot" with "text"/"image" tags, sized bytes, an int 0 terminator). Name from that
// behaviour (no RTTI); the methods are at the start of BugstarInterface.cpp.
#include <stddef.h>

class CBugstarMessage {
public:
    CBugstarMessage() {
        m_data = 0;
        m_size = 0;
    } // inlined in 0x5155b0
    ~CBugstarMessage() {
        if (m_data) operator delete(m_data);
    } // inlined in 0x5155b0
    void Func_514c50(const void* data, size_t n);           // 0x514c50 appends raw bytes
    void Func_514cb0(int type, const void* data, size_t n); // 0x514cb0 appends a field {type, n, data}
    void Func_514d90(const char* s);                        // 0x514d90 field 0: a string
    void Func_514dc0(const char* s);                        // 0x514dc0 field 6: a string
    void Func_514df0(const char* fmt, ...);                 // 0x514df0 field 9: printf'd (2048 bytes)
    void Func_514e40(const char* s);                        // 0x514e40 field 10: a string
    void Func_514e70(int v);                                // 0x514e70 field 11: "%d"
    void Func_514ed0(int v);                                // 0x514ed0 field 12: "%d"
    void Func_514f30(int v);                                // 0x514f30 field 14: "%d"
    void Func_514f90(const char* a, const char* b);         // 0x514f90 field 17: two sized strings
    void AppendZeroInt();                                     // 0x515040 appends a 0 int
    void Func_515090(const void* data, size_t n);           // 0x515090 appends {n, data}
    void Func_514d40();                                     // 0x514d40 frees the data, clears both fields
    void Func_515470();                                     // 0x515470 frees the data
    char* m_data;                                           // +0x0 (operator new / delete)
    size_t m_size;                                          // +0x4
};
typedef char CBugstarMessage_size_check[sizeof(CBugstarMessage) == 8 || sizeof(void*) != 4 ? 1 : -1];
