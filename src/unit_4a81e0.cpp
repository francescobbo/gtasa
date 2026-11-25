// units.txt row 0x4a81e0-0x4ab0fb: FxEmitterBP_c / FxEmitter_c (RTTI), the emitter prim (include/Fx.h).
// Placeholder names (Func_<addr>, field_<off>) wherever no evidence names them.
#include "Fx.h"
extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);

// 0x4a81e0
FxEmitterBP_c::FxEmitterBP_c() { m_type = 0; }

// 0x4a8210 target: ??2FxEmitterBP_c@@SAPAXI@Z
void* FxEmitterBP_c::operator new(unsigned int size) { return gFxManager.m_pool.GetMem(size, 4); }

// 0x4a8230 target: ??0FxEmitter_c@@QAE@XZ

// 0x4a8db0
bool FxPrimBP_c::HasInfo(int type) {
    for (int i = 0; i < m_infos.m_num; i++)
        if (*(unsigned short*)((char*)m_infos.m_infos[i] + 4) == type)
            return true;
    return false;
}

// 0x4a8e30
bool FxEmitter_c::Init(FxPrimBP_c* bp, CFxSystem* sys) {
    m_bp = bp;
    m_system = sys;
    m_emitted = 0.0f;
    return true;
}

// 0x4a8e50
void FxEmitter_c::Reset() { m_emitted = 0.0f; }

// 0x4a9590 target: ??_GFxEmitterBP_c@@UAEPAXI@Z

// 0x4a95c0
FxPrim_c* FxEmitterBP_c::CreateInstance() { return new FxEmitter_c; }

// 0x4a9610 target: ??_GFxEmitter_c@@UAEPAXI@Z

// moves the live particles by the infos and kills the expired ones
// 0x4a9640
void FxEmitterBP_c::Update(float dt) {
    if (m_particles.count == 0)
        return;
    // shortcut: the per-particle update is not written; particles are only emitted from 0x4ab0d0 on (first hit ~180 s)
    gta_missing_at(0x4a966b, "FxEmitterBP_c::Update particles");
}

// 0x4a99f0
void FxEmitterBP_c::Render(RwCamera_fx* cam, int a1, float brightness, bool heatHazePass) {
    bool heatHaze = HasInfo(0x4008);
    if (heatHazePass) {
        if (field_3d)
            RenderHeatHaze(cam, a1, brightness);
        return;
    }
    if (heatHaze) {
        if (m_particles.count > 0)
            gFxManager.field_b8 = 1; // a heat haze pass is needed
        return;
    }
    if (m_particles.count == 0)
        return;
    // shortcut: the particle drawing is not written (no particles before ~180 s, see 0x4a9640)
    gta_missing_at(0x4a9a8b, "FxEmitterBP_c::Render particles");
}
