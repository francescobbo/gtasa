// units.txt row 0x4e9a90 (class CAEGlobalWeaponAudioEntity, RTTI; vtable 0x8ad824): its sound callback.
extern void* gGateSound;     // 0xbf0978
extern void* gPlaneSounds[3];  // 0xbf096c
struct CGlobalWeaponEntity_4e9a { void UpdateParameters(void* sound, short pos); };
// a finished sound (pos -1) is dropped from the four tracked sounds
// 0x4e9a90
void CGlobalWeaponEntity_4e9a::UpdateParameters(void* sound, short pos) {
    if (pos != -1)
        return;
    if (sound == gGateSound) {
        gGateSound = 0;
        return;
    }
    for (int i = 0; i < 3; i++)
        if (sound == gPlaneSounds[i]) {
            gPlaneSounds[i] = 0;
            return;
        }
}
