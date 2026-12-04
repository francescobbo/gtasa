#pragma once
// A growable message buffer (no RTTI, name unknown): the bugstar interface's code (0x5155b0 ..) builds one
// on the stack and appends typed fields {int type, int size, bytes} to it. Methods at the start of src/unit_515120.cpp (the bugstar object).
#include <stddef.h>

class CUnk_514c50 {
public:
    CUnk_514c50() {
        m_data = 0;
        m_size = 0;
    } // inlined in 0x5155b0
    ~CUnk_514c50() {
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
    void Func_515040();                                     // 0x515040 appends a 0 int
    void Func_515090(const void* data, size_t n);           // 0x515090 appends {n, data}
    void Func_514d40();                                     // 0x514d40 frees the data, clears both fields
    void Func_515470();                                     // 0x515470 frees the data
    char* m_data;                                           // +0x0 (operator new / delete)
    size_t m_size;                                          // +0x4
};
typedef char CUnk_514c50_size_check[sizeof(CUnk_514c50) == 8 || sizeof(void*) != 4 ? 1 : -1];
