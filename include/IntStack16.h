#pragma once
// CIntStack16: name from behaviour (Push 0x778890 stores the int at items[count] and counts it; 16 entries,
// the count at +0x40). No caller in the tree; the class is only what 0x778890 shows.
class CIntStack16 {
public:
    int items[16]; // +0x0
    int count;     // +0x40
    void Push_778890(int* val); // 0x778890
};
typedef char CIntStack16_size_check[sizeof(CIntStack16) == 0x44 || sizeof(void*) != 4 ? 1 : -1];
