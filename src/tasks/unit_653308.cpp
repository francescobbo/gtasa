// units.txt row 0x653308-0x6533a0: CTaskSimpleSitIdle's anim start (see TaskSimpleSitIdle.cpp).
// Placeholder names (Func_<addr>, CUnk_<row>, field_<off>, g_<addr>) wherever no evidence names them.
#include <stdlib.h>
#include "tasks/TaskPlaceholders.h"
extern int g_c0fd74_653; // 0xc0fd74
struct CTaskSimpleSitIdleRaw_6533 { void Func_653310(char* ped); }; // 0x653310
// the timer started for the task's time; the seat idle anim (0x35/0x136 with the flag, else
// 0/0x96) blended in at 256, its speed 0.9..1.5 at random
// 0x653310
void CTaskSimpleSitIdleRaw_6533::Func_653310(char* ped) {
    char* b = (char*)this;
    *(int*)(b + 0x14) = g_c0fd74_653;
    *(int*)(b + 0x18) = *(int*)(b + 0xc);
    b[0x1c] = 1;
    CUnk_4d8050* anim = b[8] ? Func_4de870(*(void**)(ped + 0x18), 0x35, 0x136, 256.0f)
                             : Func_4de870(*(void**)(ped + 0x18), 0, 0x96, 256.0f);
    *(CUnk_4d8050**)(b + 0x10) = anim;
    if (anim)
        anim->field_24 = (float)((float)(rand() / 32767.0) * 0.6000000238418579 + 0.8999999761581421);
}
