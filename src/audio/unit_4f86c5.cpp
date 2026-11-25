// Unit row 0x4f86c5-0x4fcb00 (no RTTI; between audio classes): thread wrappers of an unknown class.
#include <windows.h>
class CUnk_4f86c5_2;
void Func_4e2400(CUnk_4f86c5_2*, int*); // 0x4e2400

class CThreadOwner_4fa5e0 { // placeholder name
public:
    void Resume();
    DWORD Wait();
    HANDLE hThread;    // +0x0, ResumeThread / WaitForSingleObject handle
    char   pad_4[0x805];
    bool   field_809;  // +0x809, set when the thread is resumed
};

class CUnk_4f86c5 { // placeholder: class unknown (row 0x4f86c5)
public:
    void Func_4fa600();
    void Func_4fad70(char a0);
    void Func_4fada0(short a0);
    void Func_4fadc0(short a0);
    void Func_4fadf0(short a0);
    void Func_4fae20(short a0);
    void Func_4fae40(short a0);
    void Func_4fae70(short a0);
    void Func_4fb380(char a0);
    void Func_4fb0f0(short a0, short a1);
    int Func_4f86d0(int, int, int, float, float); // 0x4f86d0
    int Func_4fa4e0(int a0, int a1);
    short field_0; // +0x0
    char pad_2[0x52];
    char field_54; // +0x54
    char pad_55[0x1];
    unsigned short field_56; // +0x56
    short field_58; // +0x58
    short field_5a; // +0x5a
    char pad_5c[0x2];
    short field_5e; // +0x5e
    char pad_60[0x8];
    short field_68; // +0x68
    char pad_6a[0x6];
    short field_70; // +0x70
    char pad_72[0x797];
    char field_809; // +0x809
    char pad_80a[0x84ab];
    char field_8cb5; // +0x8cb5
};

class CUnk_4f86c5_2 { // placeholder: class unknown (row 0x4f86c5)
public:
    CUnk_4f86c5_2* Func_4fa580();
    void Func_4fb190(CUnk_4f86c5_2* p0);
    int field_0; // +0x0
    int field_4; // +0x4
    int field_8; // +0x8
    char pad_c[0x18];
    int field_24; // +0x24
    int field_28; // +0x28
    int field_2c; // +0x2c
    char pad_30[0x26];
    char field_56; // +0x56
    char pad_57[0x7b1];
    int field_808; // +0x808
    short field_80c; // +0x80c
    char pad_80e[0x2];
    int field_810; // +0x810
    char pad_814[0x4];
    int field_818; // +0x818
};

// ResumeThread on the handle at +0, marking +0x809.
// 0x4fa4e0
int CUnk_4f86c5::Func_4fa4e0(int a0, int a1) { return Func_4f86d0(a0, a1, 0, 0.0f, 1.0f); }

// 0x4fa580
CUnk_4f86c5_2* CUnk_4f86c5_2::Func_4fa580() {
    field_0 = 0xffffffff;
    field_4 = 0;
    field_808 = 0;
    field_80c = 0;
    field_810 = 0;
    field_818 = 0;
    return this;
}

// 0x4fa5e0
void CThreadOwner_4fa5e0::Resume() {
    field_809 = true;
    ResumeThread(hThread);
}

// WaitForSingleObject(INFINITE) on the handle at +0.
// 0x4fa600
void CUnk_4f86c5::Func_4fa600() { field_809 = 0; }

// 0x4fa610
DWORD CThreadOwner_4fa5e0::Wait() { return WaitForSingleObject(hThread, INFINITE); }

// 0x4fad70
void CUnk_4f86c5::Func_4fad70(char a0) { field_54 = a0; }

// 0x4fada0
void CUnk_4f86c5::Func_4fada0(short a0) { field_58 = a0; }

// 0x4fadc0
void CUnk_4f86c5::Func_4fadc0(short a0) { field_5a = a0; }

// 0x4fadf0
void CUnk_4f86c5::Func_4fadf0(short a0) { field_5e = a0; }

// 0x4fae20
void CUnk_4f86c5::Func_4fae20(short a0) { field_68 = a0; }

// 0x4fae40
void CUnk_4f86c5::Func_4fae40(short a0) { field_70 = a0; }

// 0x4fae70
void CUnk_4f86c5::Func_4fae70(short a0) { field_0 = a0; }

// 0x4fb0f0
void CUnk_4f86c5::Func_4fb0f0(short a0, short a1) {
    if (a1) {
        field_56 |= a0;
        return;
    }
    field_56 &= ~a0;
}

// 0x4fb190
void CUnk_4f86c5_2::Func_4fb190(CUnk_4f86c5_2* p0) {
    if (!(field_56 & 1)) {
        Func_4e2400(p0, &field_24);
        return;
    }
    p0->field_0 = field_24;
    p0->field_4 = field_28;
    p0->field_8 = field_2c;
}

// 0x4fb380
void CUnk_4f86c5::Func_4fb380(char a0) { field_8cb5 = a0; }
