#pragma once
// One 0x190-byte record of the per-player array at 0xc10210 (DataGlobals.h g_c10210, g_c10218 = its +8 word).
// The stride is proved by the asm of 0x4c23f0: movzx of the player index (0xc100bc), imul 0x190, then the
// record's int at +0 and float at +8. Name from behaviour: the kill handler 0x4c23f0 updates it for the player.
// Only +0 and +8 are declared; the rest of the record is not used by any matched code yet.
struct CPlayerStatRecord {
    int field_0;      // +0x0 += 10 when the player kills (0x4c23f0)
    char pad_4[4];    // +0x4
    float field_8;    // +0x8 += g_8a1f28 when the player kills (0x4c23f0)
    char pad_c[0x184]; // +0xc..+0x190
};
typedef char CPlayerStatRecord_size_check[sizeof(CPlayerStatRecord) == 0x190 || sizeof(void*) != 4 ? 1 : -1];
