// units.txt row 0x4b2940-0x4b2a30: CFxPrtMult's ctors and SetUp (include/Fx.h), with the three file wrappers and the
// CFxByteSetter_4b261b member (UnidentifiedObjects.h) that sit at the same addresses.
// Boundary: unproven: objmap low confidence; CFxPrtMult is the dominant class of the run, and the wrappers and the byte
// setter have no other object of their own.
#include <stdio.h>
#include "Fx.h"
#include "UnidentifiedObjects.h"

bool FileReadLine(FILE* f, char* buf, int size);    // 0x548950
FILE* FileOpen(const char* name, const char* mode); // 0x5488a0
int FileClose(FILE* f);                             // 0x548970

// 0x4b2940
FILE* Func_4b2940(const char* name, const char* mode) { return FileOpen(name, mode); }

// 0x4b2950
bool Func_4b2950(FILE* f, char* buf, int size) { return FileReadLine(f, buf, size); }

// 0x4b2960
void Func_4b2960(FILE* f) { FileClose(f); }

// 0x4b2970 target: ??0CFxPrtMult@@QAE@XZ
CFxPrtMult::CFxPrtMult() {
    m_mult[0] = 1.0f;
    m_mult[1] = 1.0f;
    m_mult[2] = 1.0f;
    m_mult[3] = 1.0f;
    m_mult[4] = 1.0f;
    m_mult[5] = 1.0f;
    m_life = 1.0f;
}

// 0x4b2990 target: ??0CFxPrtMult@@QAE@MMMMMMM@Z
CFxPrtMult::CFxPrtMult(float a0, float a1, float a2, float a3, float a4, float a5, float a6) {
    m_mult[0] = a0;
    m_mult[1] = a1;
    m_mult[2] = a2;
    m_mult[3] = a3;
    m_mult[4] = a4;
    m_mult[5] = a5;
    m_life = a6;
}

// 0x4b29d0
void CFxPrtMult::SetUp_4b29d0(float a0, float a1, float a2, float a3, float a4, float a5, float a6) {
    m_mult[0] = a0;
    m_mult[1] = a1;
    m_mult[2] = a2;
    m_mult[3] = a3;
    m_mult[4] = a4;
    m_mult[5] = a5;
    m_life = a6;
}

// 0x4b2a00
void CFxByteSetter_4b261b::Func_4b2a00(char a0) { field_8 = a0; }
