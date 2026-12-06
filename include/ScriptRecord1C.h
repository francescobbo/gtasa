#pragma once
// One 0x1c-byte record of the script record table at 0xabc4f8 (gRecs_abc4f8_a3a in TheScripts.cpp, g_abc4f8 in
// unit_4756df.cpp), reached backwards from the table's end by a negative script parameter (record = base - n * 0x1c).
// Only the int at +0 is read (condition 0xa3a of TheScripts.cpp, 0x47f470; and unit_4756df.cpp). The record's
// role is not known, so the name is from its size.
struct CScriptRecord1C {
    int field_0;      // +0x0
    char pad_4[0x18]; // +0x4..+0x1c
};
typedef char CScriptRecord1C_size_check[sizeof(CScriptRecord1C) == 0x1c || sizeof(void*) != 4 ? 1 : -1];
