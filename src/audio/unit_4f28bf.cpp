// units.txt row 0x4f28bf-0x4f2a20 (follows CAEPoliceScannerAudioEntity; its static state at 0xbf1300..).
// Placeholder names (Func_<addr>, g_<addr>) wherever no evidence names them.
struct CAudioEngine_4f28 { void Func_512f80(int ev, float a, float b); }; // 0x512f80
extern CAudioEngine_4f28 gAudioEngine_4f28; // 0x93c998
extern char g_bfc485;          // 0xbfc485
extern short g_bf1358;         // 0xbf1358 the scanner state
extern char g_bf1308;          // 0xbf1308 abort request
extern unsigned g_bf1314;      // 0xbf1314
extern unsigned g_bf1318;      // 0xbf1318
extern int g_bf1354;           // 0xbf1354
extern float g_bf1304;         // 0xbf1304
extern float g_bf1360;         // 0xbf1360
extern int g_bfaf50;           // 0xbfaf50
extern unsigned gTimeInMs_4f28; // 0xc0fd74
extern unsigned g_93839c;      // 0x93839c (300)
void Func_4f1eb0();            // 0x4f1eb0 reset
void Func_4f1f50();            // 0x4f1f50
void Func_4f21f0();            // 0x4f21f0

// the police scanner's per-frame service: state 2 waits (0x4f1f50) until its time, 4 plays the
// intro events (0x31, 0x2f) then 5 waits 300 ms for the report (0x4f21f0, state 7); an abort
// (0xbf1308, forced by 0xbfc485) resets it
// 0x4f28c0
void Func_4f28c0() {
    if (g_bfc485 && g_bf1358)
        g_bf1308 = 1;
    switch (g_bf1358) {
    case 2:
        if (gTimeInMs_4f28 <= g_bf1314 && !g_bf1308) {
            Func_4f1f50();
            return;
        }
        Func_4f1eb0();
        return;
    case 4:
        if (g_bf1308) {
            Func_4f1eb0();
            return;
        }
        if (g_bf1318 <= gTimeInMs_4f28) {
            g_bf1304 = g_bfaf50 ? 0.0f : -8.0f;
            gAudioEngine_4f28.Func_512f80(0x31, g_bf1360 + g_bf1304, 1.0f);
            gAudioEngine_4f28.Func_512f80(0x2f, -6.0f + g_bf1304, 1.0f);
            g_bf1318 = gTimeInMs_4f28 + g_93839c;
            g_bf1358 = 5;
        }
        return;
    case 5:
        if (g_bf1308) {
            Func_4f1eb0();
            return;
        }
        if (g_bf1318 <= gTimeInMs_4f28 && g_bf1354) {
            g_bf1358 = 7;
            Func_4f21f0();
        }
        return;
    }
}
