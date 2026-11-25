#include <windows.h>
#include <string.h>
#include <stdio.h>
#include "Placeable.h"
#include <new>

// Unit 0x638000-0x6399c0 (split from unit_627771.cpp; start: medium objmap boundary; objmap's object
// runs on to 0x63d6f0).
struct CPtrListDouble_638 {
    void Flush(); // 0x567f20
};
extern int g_ca3df4_638;                     // 0xca3df4
extern CPtrListDouble_638 gList_ca3e04_638;  // 0xca3e04
struct CRec_ca3e08 { char used; char pad[0x1b]; };
extern CRec_ca3e08 gRecs_ca3e08[100];         // 0xca3e08
// 0x638000
void Func_638000() {
    g_ca3df4_638 = 0;
    gList_ca3e04_638.Flush();
    for (int i = 0; i < 100; i++)
        gRecs_ca3e08[i].used = 0;
}
