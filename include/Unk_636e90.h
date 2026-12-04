#pragma once
// The object at 0xca3da0 (name unknown): its first dword is the save/load error code (4 open failed,
// 5 read failed, 6 close failed, 7 check failed, 11 write failed; set by 0x5ec730..0x5ecdb0).
class CUnk_636e90 {
public:
    void Func_636e90(int slot, char* path); // 0x636e90 path = "<save prefix><slot + 1>.b" (this unused)
    void Func_636f30();                     // 0x636f30 scans the eight save files (this unused)
    int field_0;                            // +0x0 error code
};
