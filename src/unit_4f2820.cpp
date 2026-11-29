// units.txt row 0x4f2820-0x4f28bf: CAEPoliceScannerAudioEntity's sound callback.
#include "AEAudioEntity.h"
#include "AESound.h"
struct CAESound_4f21;
extern char g_bf1308;               // 0xbf1308 the report is cut
extern CAESound_4f21* g_bf130c;     // 0xbf130c the report's playing sound
extern short g_bf1358;              // 0xbf1358 the report's state
extern float g_938398;              // 0x938398 (the cut sound's fade per frame)
extern short g_938394;              // 0x938394 (40: ms before a sound's end the next one starts)
void Func_4f1eb0();                 // 0x4f1eb0 resets the report
void Func_4f21f0();                 // 0x4f21f0 plays the report's next sound

// a report sound: ended (or near its end, unless sfx bank 0x25) the next one starts; a cut report fades
// 0x4f2820
void CAEPoliceScannerAudioEntity::Vfunc0(int s, int playPos) {
    CAESound_4fb* sound = (CAESound_4fb*)s;
    short pos = (short)playPos;
    if (pos == -1) {
        g_bf130c = 0;
        if (g_bf1308) {
            if (!g_bf1358)
                return;
            g_bf1308 = 1;
            Func_4f1eb0();
            return;
        }
    } else {
        if (g_bf1308) {
            sound->field_14 -= g_938398;
            return;
        }
        if (sound->field_70 <= 0 || pos <= sound->field_70 - g_938394 || sound->field_0 == 0x25)
            return;
        sound->Func_4fb0f0(4, 0);
        g_bf130c = 0;
    }
    Func_4f21f0();
}
