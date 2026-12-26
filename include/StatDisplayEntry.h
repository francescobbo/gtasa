#pragma once

// One record (0x10 bytes) of DATA\STATDISP.DAT, "<stat> <name> lessthan|morethan <value> <text key>", loaded by
// 0x56f... into the table at 0xc0b428 and shown once each when the stat passes its threshold. Name inferred from the file name.
struct CStatDisplayEntry {
    unsigned short stat; // +0x0
    char shown;          // +0x2
    char moreThan;       // +0x3
    float threshold;     // +0x4
    char key[8];         // +0x8 text key
};
typedef char CStatDisplayEntry_size_check[sizeof(CStatDisplayEntry) == 0x10 || sizeof(void*) != 4 ? 1 : -1];
