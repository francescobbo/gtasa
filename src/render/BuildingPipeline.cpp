// 0x5f3950-0x5f3b90: one object of its own between the vertex-colour / building pipelines (0x5f1820-) and
// the car env-map pipeline (0x5f3b90-). Evidence: 0x5f39d0 / 0x5f3a10 call 0x5f2940, 0x5f2c90 and 0x5f3910,
// and 0x5f3990 / 0x5f39b0 / 0x5f39c0 call 0x5f3850, 0x5f2bd0, 0x5f2e80, 0x5f1d60 and 0x5f2de0: one-line
// functions a caller in the same object would inline. 0x5f3b50 / 0x5f3b60 repeat 0x5f1bc0 / 0x5f1bd0 (a
// header inline emitted again in this object).
// Boundary: unproven: objmap gives no proof; split by the call pattern above. Named by content (building
// and vertex-colour pipeline setup, day/night balance); no string or RTTI name in the range.
#include "rw_api.h"
#include "RpAtomic.h"
#include "MaterialPipeParam.h"
#include "PipeObjectKind.h"

extern float gfLaRiotsLightMult;            // 0x943ff0 day/night balance
extern unsigned short gClockSeconds; // 0xbfd4c4 clock seconds
extern unsigned char gClockMinutes;  // 0xbfd4c6 clock minutes
extern unsigned char gClockHours;    // 0xbfd4c7 clock hours

int GetPipelineId(RpAtomic* atomic);                    // 0x763d10
void Func_5f1d60();                                     // 0x5f1d60
void Func_5f25b0(int a0);                               // 0x5f25b0
RwRGBA* GetExtraColours_5f2940(RpGeometry* geo);        // 0x5f2940
int CreateBuildingDNPipe();                                      // 0x5f2bd0
RpAtomic* SetVcolPipeline_5f2c90(RpAtomic* atomic);     // 0x5f2c90
int Func_5f2de0();                                      // 0x5f2de0
void DestroyBuildingPipe();                                     // 0x5f2e80
int CreateBuildingPipe();                                      // 0x5f3850
RpAtomic* SetBuildingPipeline_5f3910(RpAtomic* atomic); // 0x5f3910

// 0x5f3950
void Func_5f3950(float a0) { gfLaRiotsLightMult = a0; }

// 0x5f3960
void Func_5f3960(float a0) { gfLaRiotsLightMult = a0; }

// name: Android CCustomBuildingRenderer::Initialise
// 0x5f3990
int InitialiseBuildingRenderer() {
    if (!CreateBuildingPipe())
        return 0;
    return CreateBuildingDNPipe() != 0;
}

// name: Android CCustomBuildingRenderer::Shutdown
// 0x5f39b0
void ShutdownBuildingRenderer() {
    DestroyBuildingPipe();
    Func_5f1d60();
}

// 0x5f39c0
int Func_5f39c0() { return Func_5f2de0() != 0; }

// geometries with extra colours get the vertex-colour pipeline, others the building one
// 0x5f39d0
void SetupBuildingAtomic(RpAtomic* atomic) {
    RpGeometry* geo = atomic->geometry;
    if (GetExtraColours_5f2940(geo) && geo->preLitLum) {
        SetVcolPipeline_5f2c90(atomic);
        return;
    }
    SetBuildingPipeline_5f3910(atomic);
}

// a building atomic: already on a building pipeline, or has extra colours and prelit colours
// 0x5f3a10
int IsBuildingAtomic(RpAtomic* atomic) {
    int id = GetPipelineId(atomic);
    RpGeometry* geo = atomic->geometry;
    if (id == 0x53f2009c || id == 0x53f20098)
        return 1;
    return GetExtraColours_5f2940(geo) && geo->preLitLum;
}

// day/night balance from the clock: 1 before 6:00, fading to 0 by 7:00, 0 until 20:00, back to 1 by 21:00
// an inline helper returning float gives the original's rounding through a stack slot
static __forceinline float DayNightBalance_5f3() {
    float t = gClockMinutes + ((gClockHours << 4) - gClockHours) * 4 + gClockSeconds / 60.0;
    if (!(t < 360.0f)) {
        if (t < 420.0)
            return (420.0 - t) / 60.0;
        if (t < 1200.0f)
            return 0.0f;
        if (t < 1260.0f)
            return 1.0 - (1260.0 - t) / 60.0;
    }
    return 1.0f;
}
// 0x5f3a60
void Func_5f3a60() {
    float r = DayNightBalance_5f3();
    gfLaRiotsLightMult = r;
}

// 0x5f3b40
void Func_5f3b40() {
    Func_5f3a60();
    Func_5f25b0(0);
}

// 0x5f3b50
int Func_5f3b50(CMaterialPipeParam* p0) { return p0->field_10; }

// 0x5f3b60
void Func_5f3b60(CMaterialPipeParam* p0, int a1) { p0->field_10 = a1; }

// 0x5f3b70
bool Func_5f3b70(CPipeObjectKind* p0) { return p0->field_10 == 120; }

// Separate retail leaf entries return incoming ECX without accessing storage.
// The fastcall adapters preserve observed ABI; original class ownership is unestablished.
// 0x5f3970
void* __fastcall Func_5f3970(void* self) { return self; }
