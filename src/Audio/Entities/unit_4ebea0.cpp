// units.txt row 0x4ebea0-0x4ec0a8: CAEPedAudioEntity's sound callback.
#include "AEAudioEntity.h"
#include "AESound.h"
#include "Placeable.h"
extern signed char* gFrontendVolumes; // 0xc5d0fc
extern unsigned gTimeMs;              // 0xc0fd74

// the ped's sounds: the three loops (+0x9c..+0xa4) follow the ped and are forgotten when they end (as is
// +0x150); events 0x3c..0x49 get speed 1 once their start time passed, event 0x4c fades toward its level
// (down 20 dB and stopped once +0x80 is 100 ms old)
// 0x4ebea0
void CAEPedAudioEntity::UpdateParameters(int s, int playPos) {
    CAESound* sound = (CAESound*)s;
    short pos = (short)playPos;
    if (s == field_a0) {
        if (pos == -1) {
            field_a0 = 0;
            return;
        }
    } else if (s == field_9c) {
        if (pos == -1) {
            field_9c = 0;
            return;
        }
    } else if (s == field_a4) {
        if (pos == -1) {
            field_a4 = 0;
            return;
        }
    } else {
        if (s == field_150) {
            if (pos == -1)
                field_150 = 0;
            return;
        }
        if (pos < 0)
            return;
        unsigned start;
        switch (sound->m_Event) {
        case 0x3c: case 0x3d: case 0x3e: case 0x3f: case 0x40: case 0x41: case 0x42: case 0x43: case 0x44:
            start = (unsigned)(__int64)sound->m_ClientVariable;
            break;
        case 0x45: case 0x46: case 0x47: case 0x48: case 0x49:
            start = (unsigned)(__int64)sound->m_ClientVariable;
            break;
        case 0x4c: {
            float level = (float)gFrontendVolumes[0x4c];
            float v;
            if (field_80 + 100 < gTimeMs) {
                level = (float)(level - 20.0);
                if (sound->m_Volume <= level) {
                    sound->StopSoundAndForget();
                    field_80 = 0;
                    return;
                }
                v = (float)(sound->m_Volume - (double)0.6f);
                if (v <= level)
                    v = level;
            } else {
                if (level <= sound->m_Volume)
                    return;
                v = (float)(sound->m_Volume + (double)0.6f);
                if (level <= v)
                    v = level;
            }
            sound->m_Volume = v;
            return;
        }
        default:
            return;
        }
        if (gTimeMs >= start)
            sound->m_Speed = 1.0f;
        return;
    }
    CPlaceable* ped = (CPlaceable*)field_94;
    if (!ped)
        return;
    CVector* p = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    sound->SetPosition(*p);
}
