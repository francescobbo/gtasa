#pragma once

struct CVec_46a;

// Script stuck-car records, sixteen slots of 0x24 bytes.
struct CStuckCarCheck_46a {
    void Process();                                      // 0x46a790
    bool WarpCar(char* v, CVec_46a* pos, float heading); // 0x468960
    char IsStuck(int handle);                            // 0x468af0
    void AddCarToCheck(int handle, float minDist, unsigned int time, char a5, char a6, char a7, char a8, signed char a9); // 0x46aad0
    void ResetByHandle(int handle);                      // 0x468a80
    void ClearStuckFlag(int handle);                     // 0x468b30
    char HasCar(int handle);                             // 0x468b60
    char b[0x10 * 0x24];
};

extern CStuckCarCheck_46a gList_b08408; // 0xb08408
typedef char CStuckCarCheck_46a_size_check[sizeof(CStuckCarCheck_46a) == 0x240 || sizeof(void*) != 4 ? 1 : -1];
