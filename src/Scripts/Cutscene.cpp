// Boundary: unproven: objmap low confidence. Cutscene splines, camera and object functions by address run (0x5c9ba0-0x5cca20); named by content. The credit-line functions and the COctTreeBase methods were moved out.
#include "Common.h"
#include "Maths.h"
#include "Pad.h"
#include <string.h>
#include "ColModel.h"
#include "StreamingInfo_407.h"
#include "AnimBlendAssocGroup.h"
#include "AnimStaticAssoc.h"
#include "AnimBlendAssoc.h"
#include "KeyFrameTrans.h"
#include "KeyFrameTransCompressed.h"
#include "tasks/TaskSimpleClasses.h"
#include "Fx.h"
#include "FxManager.h"
#include "Directory.h"
#include "Wanted.h"
#include "PlayerInfo.h"
#include "Text.h"
#include "Weapon.h"
#include "AudioEngine.h"
#include "Pad.h"
#include "Camera.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "Object.h"
#include "PlayerPed.h"
#include <new>
#include "ModelInfoClasses.h"
#include "HudMessages.h"
#include "BaseModelInfo.h"
#include "StaticObjects.h"
#include "OctTree.h"
#include "Timer.h"
#include "DataGlobalsC.h"
#include "AEAudioGameState.h"
#include "CutsceneCamState.h"
#include "CutsceneData.h"
#include "ScriptModelList.h"
#include "rw_api.h"
#include "RpAtomic.h"
#include "World.h"
#include "Shadows.h"
#include "AEPedSpeechAudioEntity.h"
#include "AnimBlendAggregate.h"
#include "CarCtrl.h"
#include "FileIO.h"
#include "FindPlayer.h"
#include "FirstAnimAssociation.h"
#include "GameFlags.h"
#include "Hash.h"
#include "IplStore.h"
#include "PedPopulation.h"
#include "RwHelpers.h"
#include "SaveGame.h"
#include "Stats.h"
#include "Streaming.h"
#include "TextFunctions.h"
#include "TimeCycle.h"
#include "Timer.h"
#include "ColourSet.h"
#include "CustomPipelines.h"
#include "Cutscene.h"
char g_c4fd30[8][0x20]; // 0xc4fd30
CVector g_c51090_la; // 0xc51090
class CEntity* gCutsceneObjects[50]; // 0xc50f88
// 0x5c04d8-0x5cca20: trivial functions
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
char gCutsceneWasSkipped; // 0xbd6f40

// ---- the cutscene manager's data (statics at 0xc4ede0-0xc510a0; layout from 0x5cb4b0 / 0x5cc1d0 / 0x5cc740)
// CTaskSimpleCarSetPedOut (include/tasks/TaskSimpleClasses.h; that header clashes with this unit's placeholders)
char gCutsceneName_c50f7c[12]; // 0xc50f7c (12: gap to 0xc50f88)
CCutParticle gCutParticles_c4ede0[8]; // 0xc4ede0 (8: gap to 0xc4f140 = 864 = 8 * 0x6c)
int gNumCutParticles_c5106c; // 0xc5106c
CCutRemove gCutRemoves_c4f140[50]; // 0xc4f140 (50: gap to 0xc4f9d8 = 2200 = 50 * 0x2c)
int gNumCutRemoves_c51068; // 0xc51068
CCutAttach gCutAttach_c4fad8[50]; // 0xc4fad8 (50: gap to 0xc4fd30 = 600 = 50 * 12)
int gNumCutAttach_c4faa0; // 0xc4faa0
char gCutTextKeys_c50030[64][8]; // 0xc50030 (64: gap to 0xc50230 = 512 = 64 * 8; same count as gCutTextStart_c4ff30)
unsigned gCutTextStart_c4ff30[64]; // 0xc4ff30
int gCutTextDur_c4fe30[64]; // 0xc4fe30
int gNumCutText_c5105c; // 0xc5105c
int gNextCutText_c51060; // 0xc51060
int gCutModelIds_c50230[50]; // 0xc50230 (2: needs a model, 3: same as the previous, 1: csplay)
char gCutModelNames_c50938[50][32]; // 0xc50938
char gCutAnimNames_c502f8[50][32]; // 0xc502f8
char gCutAnimNotFirst_c4faa4[52]; // 0xc4faa4
int gNumCutModels_c51058; // 0xc51058
char g_c4ed68; // 0xc4ed68
float g_c4eddc; // 0xc4eddc
float g_c4edd8; // 0xc4edd8
char g_c51074; // 0xc51074
int g_c51070; // 0xc51070
int gCutsceneState; // 0xbd6f38 cutscene state (1 loading, 2 running)
float gCutsceneTime_c50f78; // 0xc50f78 seconds
int gNumExtraCutModels; // 0xbd6f44
char gCutsceneAnimNames[50][32]; // 0xbd68f8 (50 entries: gap to 0xbd6f38 = 50*32, peek)
char gExtraCutAnimNames[50][32]; // 0xbd62b8 (50 entries: gap to 0xbd68f8 = 50*32, peek)
CCutAudioEntry gCutAudio_9436e8[152] = { // 0x9436e8 (cutscene name -> audio track); 152 entries: null name at entry 151 (peek), the loops at lines 4003/4547 stop there
    {"BCESAR2", 626},
    {"BCESAR4", 627},
    {"BCESA4W", 628},
    {"BCESAR5", 629},
    {"BCESA5W", 630},
    {"BCRAS1", 631},
    {"BCRAS2", 632},
    {"BHILL1", 633},
    {"BHILL2", 634},
    {"BHILL3a", 635},
    {"BHILL3b", 636},
    {"BHILL3c", 637},
    {"BHILL5a", 638},
    {"BHILL5b", 639},
    {"CAS_1a", 640},
    {"CAS_1b", 642},
    {"CAS_2", 643},
    {"CAS_3", 644},
    {"CAS_4a", 645},
    {"CAS_4b", 646},
    {"CAS_4c", 647},
    {"CAS_5a", 648},
    {"CAS_6a", 649},
    {"CAS6b_1", 650},
    {"CAS6b_2", 651},
    {"CAS_7b", 652},
    {"CAS_9a1", 653},
    {"CAS_9a2", 654},
    {"CAS_11a", 641},
    {"CAT_1", 655},
    {"CAT_2", 656},
    {"CAT_3", 657},
    {"CAT_4", 658},
    {"CESAR1A", 659},
    {"CESAR2A", 660},
    {"CRASH1A", 661},
    {"CRASH2A", 662},
    {"CRASH3A", 663},
    {"CRASHV1", 664},
    {"CRASv2a", 665},
    {"CRASv2b", 666},
    {"D10_ALT", 667},
    {"D8_ALT", 668},
    {"DESERT1", 671},
    {"DESERT2", 672},
    {"DESERT3", 673},
    {"DESERT4", 674},
    {"DESERT6", 675},
    {"DESERT8", 676},
    {"DESERT9", 677},
    {"DES_10A", 678},
    {"DES_10B", 679},
    {"DOC_2", 680},
    {"EPILOG", 681},
    {"FARL_2A", 682},
    {"FARL_3A", 683},
    {"FARL_3B", 684},
    {"FARL_4A", 685},
    {"FARL_5A", 686},
    {"FINAL1A", 687},
    {"FINAL2A", 688},
    {"FINAL2B", 689},
    {"GARAG1B", 690},
    {"GARAG1C", 691},
    {"GARAG3A", 692},
    {"GROVE1a", 693},
    {"GROVE1b", 694},
    {"GROVE1c", 695},
    {"GROVE2", 696},
    {"HEIST1a", 697},
    {"HEIST2a", 698},
    {"HEIST4a", 699},
    {"HEIST5a", 700},
    {"HEIST6a", 701},
    {"HEIST8a", 702},
    {"INTRO1A", 703},
    {"INTRO1B", 704},
    {"INTRO2A", 705},
    {"PROLOG1", 706},
    {"PROLOG2", 707},
    {"PROLOG3", 708},
    {"RIOT_1a", 709},
    {"RIOT_1b", 710},
    {"RIOT_2", 711},
    {"RIOT_4a", 712},
    {"RIOT_4b", 713},
    {"RIOT_4c", 714},
    {"RIOT_4d", 715},
    {"RIOT4e1", 716},
    {"RIOT4e2", 717},
    {"RYDER1A", 718},
    {"RYDER2A", 719},
    {"RYDER3A", 720},
    {"SCRASH1", 721},
    {"SCRASH2", 722},
    {"SMOKE1A", 723},
    {"SMOKE1B", 724},
    {"SMOKE2A", 725},
    {"SMOKE2B", 726},
    {"SMOKE3A", 727},
    {"SMOKE4A", 728},
    {"STEAL_1", 729},
    {"STEAL_2", 730},
    {"STEAL_4", 731},
    {"STEAL_5", 732},
    {"STRAP1A", 733},
    {"STRAP2A", 734},
    {"STRAP3A", 735},
    {"STRAP4A", 736},
    {"STRP4B1", 737},
    {"STRP4B2", 738},
    {"SWEET1A", 739},
    {"SWEET1B", 740},
    {"SWEET1C", 741},
    {"SWEET2A", 742},
    {"SWEET2B", 743},
    {"SWEET3A", 744},
    {"SWEET3B", 745},
    {"SWEET4A", 746},
    {"SWEET5A", 747},
    {"SWEET6A", 748},
    {"SWEET6B", 749},
    {"SWEET7A", 750},
    {"SYND_2A", 751},
    {"SYND_2B", 752},
    {"SYND_3A", 753},
    {"SYND_4A", 754},
    {"SYND_4B", 755},
    {"SYND_7", 756},
    {"TRUTH_1", 758},
    {"TRUTH_2", 757},
    {"W2_ALT", 759},
    {"WOOZI1A", 761},
    {"WOOZI1B", 762},
    {"WOOZIE2", 760},
    {"WOOZIE4", 763},
    {"ZERO_1", 764},
    {"ZERO_2", 765},
    {"ZERO_4", 766},
    {"DATE1a", 670},
    {"DATE1b", 669},
    {"DATE2a", 670},
    {"DATE2b", 669},
    {"DATE3a", 670},
    {"DATE3b", 669},
    {"DATE4a", 670},
    {"DATE4b", 669},
    {"DATE5a", 670},
    {"DATE5b", 669},
    {"DATE6a", 670},
    {"DATE6b", 669},
    {0, 0},
};
CDirectory* gCutDir; // 0xbd62b4

char gCutAnimsLoaded; // 0xbd6f3c
char gCutCamLoaded; // 0xc51076
struct CCutsceneObject;
int gNumCutObjects_c51054; // 0xc51054

float gSplineGap_9436e0 = 32.0f; // 0x9436e0 (32.0 ms)
// the cutscene camera (cam mode 0x11): position (+0x19c), target and front (+0x190), up from the
// roll spline (+0x1b4), FOV (+0xb4) from the camera's 4 splines (0x5ca030) at the cutscene time (+0x90 ms)
// (the 4 args of 0x5ca180 are unused; types from the caller 0x534e40)
unsigned gCutSplineIdx_c4ed54[4]; // 0xc4ed54 FOV, roll, target, position
float gCutFov_c4ed4c; // 0xc4ed4c
float g_c4ed50; // 0xc4ed50
// loads <name>.IFP (animations) and <name>.DAT (camera splines) from ANIM\CUTS.IMG, state 2
CEntity* gCutRemoved_c4f9d8[50]; // 0xc4f9d8
char gCutsceneUseLodMultiplier; // 0xbd6f3f
char g_91c1f0 = 1; // 0x91c1f0
char gCutsceneLoaded; // 0xc51075 (cutscene loaded from the script)
int gNumSavedWeapons_c4ed6c; // 0xc4ed6c
int gSavedWeaponTypes_c4eda4[13]; // 0xc4eda4
int gSavedWeaponAmmo_c4ed70[13]; // 0xc4ed70
int g_c51050; // 0xc51050
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies).
float gGameAccelerationConst_Cutscene1 = 0.0004f; // 0x94362c
// 0x89b6a0 target: ??__EgGameAccelerationConstX10_Cutscene1@@YAXXZ
float gGameAccelerationConstX10_Cutscene1 = gGameAccelerationConst_Cutscene1 * 10.0; // 0xc4a2a0
float gGameAccelerationConst_Cutscene2 = 0.0004f; // 0x943bb4
// 0x89b780 target: ??__EgGameAccelerationConstX10_Cutscene2@@YAXXZ
float gGameAccelerationConstX10_Cutscene2 = gGameAccelerationConst_Cutscene2 * 10.0; // 0xc51078
// 0x89b750 target: ??__EgPlayerImgDir@@YAXXZ
// 0x89da20 target: ??__FgPlayerImgDir@@YAXXZ
CDirectory gPlayerImgDir; // 0xc4ed14
// 0x89b7a0 target: ??__EgCutsceneAssocGroup@@YAXXZ
// 0x89da90 target: ??__FgCutsceneAssocGroup@@YAXXZ
CAnimBlendAssocGroup gCutsceneAssocGroup; // 0xc5107c (name from its use: the association group of the cutscene's anims)

// 0x5c9ba0
void Func_5c9ba0(float* out, float* spl, float t, unsigned* idx) {
    unsigned i = *idx;
    unsigned n = (unsigned)spl[0];
    float seg = (spl[i] - spl[i - 10]) * 1000.0f;
    float end = spl[n * 10 - 9] * 1000.0f;
    if (t < end) {
        bool notLast = true;
        if ((i - 1) / 10 > n) {
            *idx = n * 10 - 9;
            notLast = false;
        }
        if (!(gSplineGap_9436e0 < seg) && notLast) {
            *idx += 10;
            if ((*idx - 1) / 10 > n)
                *idx = n * 10 - 9;
        }
    }
    i = *idx;
    float u = (t - spl[i - 10] * 1000.0f) / seg;
    if (u > 1.0f)
        u = 1.0f;
    else if (u < 0.0f)
        u = 0.0f;
    if (end < t)
        u = 1.0f;
    float* p0 = &spl[i - 9]; // point
    float* c0 = &spl[i - 3]; // control after p0
    float* p1 = &spl[i + 1]; // next point
    float* c1 = &spl[i + 4]; // control before p1
    if (p0[0] == c0[0] && p0[1] == c0[1] && p0[2] == c0[2]) {
        out[0] = (p1[0] - p0[0]) * u + p0[0];
        out[1] = (p1[1] - p0[1]) * u + p0[1];
        out[2] = p0[2] + (p1[2] - p0[2]) * u;
    } else {
        float u3 = u * u * u, v = 1.0f - u, v3 = v * v * v;
        float a = u * 3.0f * v * v, b = u * u * 3.0f;
        out[0] = u3 * p1[0] + c1[0] * b * v + c0[0] * a + v3 * p0[0];
        out[1] = u3 * p1[1] + c1[1] * b * v + c0[1] * a + v3 * p0[1];
        out[2] = p0[2] * v3 + c0[2] * a + c1[2] * b * v + p1[2] * u3;
    }
    out[0] += gCamera.m_vecCutSceneOffset.x;
    out[1] += gCamera.m_vecCutSceneOffset.y;
    out[2] += gCamera.m_vecCutSceneOffset.z;
}

// the same for a 4-float-per-point spline of one value (time, value, two controls)
// 0x5c9e50
void Func_5c9e50(float* out, float* spl, float t, unsigned* idx) {
    unsigned i = *idx;
    unsigned n = (unsigned)spl[0];
    float seg = (spl[i] - spl[i - 4]) * 1000.0f;
    float end = spl[n * 4 - 3] * 1000.0f;
    if (t < end) {
        bool notLast = true;
        if ((i - 1) >> 2 > n) {
            *idx = n * 4 - 3;
            notLast = false;
        }
        if (!(gSplineGap_9436e0 < seg) && notLast) {
            *idx += 4;
            if ((*idx - 1) >> 2 > n)
                *idx = n * 4 - 3;
        }
    }
    i = *idx;
    float u = (t - spl[i - 4] * 1000.0f) / ((spl[i] - spl[i - 4]) * 1000.0f);
    if (u > 1.0f)
        u = 1.0f;
    else if (u < 0.0f)
        u = 0.0f;
    if (end < t)
        u = 1.0f;
    float v = 1.0f - u;
    if (spl[i - 3] == spl[i - 1]) {
        *out = (spl[i + 1] - spl[i - 3]) * u + spl[i - 3];
        return;
    }
    *out = v * v * v * spl[i - 3] + v * v * u * 3.0f * spl[i - 1] + u * 3.0f * u * spl[i + 2] * v + spl[i + 1] * u * u * u;
}

// 0x5ca000
void CCamera::DeleteCutSceneCamDataMemory() {
    for (int i = 0; i < 4; i++) {
        if (m_arrPathArray[i].m_pArrPathData) {
            operator delete((void*)m_arrPathArray[i].m_pArrPathData);
            m_arrPathArray[i].m_pArrPathData = 0;
        }
    }
}

// reads the cutscene camera splines (.DAT): 4 blocks "count;" then count lines of floats;
// blocks 0 and 1 have 4 floats per point, 2 and 3 have 10; each array starts with the count
// 0x5ca030
void CCamera::LoadCutsceneSplines(FILE* f) {
    for (int i = 0; i < 4; i++)
        if (m_arrPathArray[i].m_pArrPathData) {
            operator delete((void*)m_arrPathArray[i].m_pArrPathData);
            m_arrPathArray[i].m_pArrPathData = 0;
        }
    int block = -1;
    int left = 0;
    bool wantCount = true;
    float* out;
    CCamPathSplines* slot = &m_arrPathArray[-1];
    for (char* line = LoadLine(f); line; line = LoadLine(f)) {
        if (*line == '#' || !*line)
            continue;
        if (left) {
            left--;
            for (char* t = strtok(line, ", \t"); t; t = strtok(0, ", \t"))
                *out++ = (float)atof(t);
        } else if (wantCount) {
            block++;
            slot++;
            if (block > 3)
                return;
            sscanf(line, "%d", &left);
            unsigned n = (block == 0 || block == 1 ? left * 4 : left * 10) + 1;
            float* a = (float*)operator new(n > 0x3fffffff ? 0xffffffff : n * sizeof(float)); // new[]-style saturating size, but the scalar operator new (0x5ca0f7)
            slot->m_pArrPathData = a;
            a[0] = (float)left;
            out = slot->m_pArrPathData + 1;
            wantCount = false;
        } else if (*line == ';')
            wantCount = true;
    }
}

// 0x5ca180
void CCam::Process_FlyBy(CVector*, float, float, float) {
    float roll = 0.0f;
    if (gCamera.m_bCutsceneFinished)
        return;
    CVector* up = &m_vecUp;
    up->x = 0.0f;
    up->y = 0.0f;
    up->z = 1.0f;
    float* fov = gCamera.m_arrPathArray[0].m_pArrPathData;
    float* rol = gCamera.m_arrPathArray[1].m_pArrPathData;
    float* pos = gCamera.m_arrPathArray[2].m_pArrPathData;
    float* tgt = gCamera.m_arrPathArray[3].m_pArrPathData;
    unsigned* ix = gCutSplineIdx_c4ed54;
    if (!gCamera.m_bStartingSpline) {
        this->m_fTimeElapsedFloat = 0.0f;
        this->m_nFinishTime = (unsigned)(pos[(int)pos[0] * 10 - 9] * 1000.0);
        gCamera.m_bStartingSpline = 1;
        ix[3] = 0xb;
        ix[2] = 0xb;
        ix[1] = 5;
        ix[0] = 5;
        g_c4ed50 = gCamera.m_arrPathArray[0].m_pArrPathData[2];
        gCutFov_c4ed4c = g_c4ed50;
    } else
        this->m_fTimeElapsedFloat = (float)(gTimeStepNonClipped / 50.0) * 1000.0f + this->m_fTimeElapsedFloat;
    float t = (float)(unsigned)this->m_fTimeElapsedFloat;
    float total = (float)this->m_nFinishTime;
    CVector* front = &m_vecFront;
    CVector* src = GetSource();
    if (t < total) {
        gCamera.m_fPositionAlongSpline = t / total;
        while ((pos[ix[3]] - pos[1]) * 1000.0f <= t)
            ix[3] += 10;
        Func_5c9ba0(&src->x, pos, t, &ix[3]);
        while ((tgt[ix[2]] - tgt[1]) * 1000.0f <= t)
            ix[2] += 10;
        Func_5c9ba0(&front->x, tgt, t, &ix[2]);
        while ((rol[ix[1]] - rol[1]) * 1000.0f <= t)
            ix[1] += 4;
        Func_5c9e50(&roll, rol, t, &ix[1]);
        roll = (float)(roll * PI / 180.0);
        roll = (roll + HALF_PI);
        up->x = cosf(roll);
        up->z = sinf(roll);
        while ((fov[ix[0]] - fov[1]) * 1000.0f <= t)
            ix[0] += 4;
        Func_5c9e50(&gCutFov_c4ed4c, fov, t, &ix[0]);
        // the frame tail (below) is written out in both branches: the original repeats it (two copies, 2 Normalise + 2 CrossProduct each)
        this->m_vecTargetCoorsForFudgeInter = *front;
        CVector d = CVector(front->x - src->x, front->y - src->y, front->z - src->z);
        *front = d;
        front->Normalise();
        CVector right, t2;
        right = (t2 = CrossProduct(*up, *front));
        *up = (t2 = CrossProduct(*front, right));
        up->Normalise();
        this->m_fFOV = gCutFov_c4ed4c;
    } else if (total <= t) {
        ix[3] = (unsigned)pos[0] * 10 - 9;
        ix[2] = (unsigned)tgt[0] * 10 - 9;
        ix[1] = (unsigned)rol[0] * 4 - 3;
        ix[0] = (unsigned)fov[0] * 4 - 3;
        Func_5c9ba0(&src->x, pos, t, &ix[3]);
        Func_5c9ba0(&front->x, tgt, t, &ix[2]);
        Func_5c9e50(&roll, rol, t, &ix[1]);
        roll = (float)(roll * PI / 180.0);
        roll = (roll + HALF_PI);
        up->x = cosf(roll);
        up->z = sinf(roll);
        Func_5c9e50(&gCutFov_c4ed4c, fov, t, &ix[0]);
        gCamera.m_fPositionAlongSpline = 1.0f;
        ix[3] = 0;
        ix[2] = 0;
        ix[1] = 0;
        ix[0] = 0;
        this->m_vecTargetCoorsForFudgeInter = *front;
        CVector d = CVector(front->x - src->x, front->y - src->y, front->z - src->z);
        *front = d;
        front->Normalise();
        CVector right, t2;
        right = (t2 = CrossProduct(*up, *front));
        *up = (t2 = CrossProduct(*front, right));
        up->Normalise();
        this->m_fFOV = gCutFov_c4ed4c;
    } else {
        this->m_fFOV = gCutFov_c4ed4c;
        return;
    }
}

// 0x5ca7c0
void CCutsceneCamState::Func_5ca7c0(float a0) { field_24 = a0; }

// 0x5ca7d0
void CCutsceneCamState::Func_5ca7d0(CCutsceneCamState* p0) {
    field_0 = p0->field_0;
    field_4 = p0->field_4;
    field_8 = p0->field_8;
}

// 0x5ca7f0
void CCutsceneCamState::Func_5ca7f0(CCutsceneCamState* p0) {
    field_c = p0->field_0;
    field_10 = p0->field_4;
    field_14 = p0->field_8;
}

// 0x5ca820
void CCutsceneCamState::Func_5ca820(int a0) {
    field_180 = 0;
    field_17c = a0;
}

// 0x5ca840
void CCutsceneCamState::Func_5ca840(int a0, int a1) {
    field_180 = a0;
    field_17c = a1;
}

// 0x5ca870
void CCutsceneCamState::Func_5ca870(CCutsceneCamState* p0) {
    field_184 = p0->field_0;
    field_188 = p0->field_4;
    field_18c = p0->field_8;
}

// hides the "remove" entities (model by name within 1.5 of the point) that are visible, keeping a reference

// 0x5ca8f0
// shortcut: original is a tail jmp to 0x8534c8, this draft calls it
int Func_5ca8f0(const char* a, const char* b, size_t n) { return strncmp(a, b, n); }

// 0x5ca990
void Func_5ca990() {
    int n = gNumCutRemoves_c51068;
    gNumCutRemoves_c51068 = 0;
    for (CCutRemove* r = gCutRemoves_c4f140; n; r++, n--) {
        int id;
        if (!GetModelInfoByName(r->name, &id))
            continue;
        CVector pos = CVector(r->x, r->y, r->z);
        short count;
        CEntity* found[32];
        Func_57def0(id, &pos, 1.5f, true, &count, 0x20, found, true, false, false, true, true);
        for (int i = 0; i < count; i++)
            if ((found[i]->m_flags >> 7) & 1) {
                CEntity** slot = &gCutRemoved_c4f9d8[gNumCutRemoves_c51068];
                *slot = found[i];
                found[i]->RegisterReference(slot);
                gCutRemoved_c4f9d8[gNumCutRemoves_c51068]->m_flags &= ~0x80u;
                gNumCutRemoves_c51068++;
            }
    }
}

// 0x5caa90
void Func_5caa90() {
    Func_6cc760(0);
    gPedDensityMultiplier = 0.0f;
    gCarDensityMultiplier = 0.0f;
    gIplLoadingDisabled = 0;
    void* stream = RwStreamOpen((RwStreamType)2, (RwStreamAccessType)1, "ANIM\\CUTS.IMG");
    sprintf(gStatNameBuf, "%s.IFP", gCutsceneName_c50f7c);
    unsigned offset, size;
    if (gCutDir->FindItem(gStatNameBuf, &offset, &size)) {
        MakeSpaceFor(size << 10);
        ImGonnaUseStreamingMemory();
        RwStreamSkip((RwStream *)stream, offset << 11);
        LoadAnimFile(stream, true, g_c4fd30[0]);
        gCutsceneAssocGroup.CreateAssociations_4d8520(gCutsceneName_c50f7c, gCutAnimNames_c502f8[0], gCutModelNames_c50938[0], 0x20);
        IHaveUsedStreamingMemory();
        gCutAnimsLoaded = 1;
    } else
        gCutAnimsLoaded = 0;
    RwStreamClose((RwStream *)stream, 0);
    FILE* f = FileOpen("ANIM\\CUTS.IMG", "rb");
    sprintf(gStatNameBuf, "%s.DAT", gCutsceneName_c50f7c);
    if (gCutDir->FindItem(gStatNameBuf, &offset, &size)) {
        ImGonnaUseStreamingMemory();
        FileSeek(f, offset << 11, 0);
        gCamera.LoadCutsceneSplines(f);
        IHaveUsedStreamingMemory();
        gCutCamLoaded = 1;
    } else
        gCutCamLoaded = 0;
    FileClose(f);
    gCutsceneTime_c50f78 = 0.0f;
    gCutsceneState = 2;
    char* pd = (*(char **)&FindPlayerPed(-1)->m_playerData);
    ((CWanted*)(pd ? *(char**)pd : 0))->ClearQdCrimes();
}

// ends the cutscene: time cycle back, hidden entities back, effects and objects gone, animations
// and camera released, player control back, saved weapons back, models released
// 0x5cac20
void Func_5cac20() {
    if (!gCutsceneState)
        return;
    SuspendCounter();
    gPedDensityMultiplier = g_c4eddc;
    gCarDensityMultiplier = g_c4edd8;
    if (g_c51074)
        Func_5788f0(g_c51070, 0);
    else
        Func_578940(0);
    for (int i = 0; i < gNumCutRemoves_c51068; i++)
        if (gCutRemoved_c4f9d8[i]) {
            gCutRemoved_c4f9d8[i]->CleanUpOldReference(&gCutRemoved_c4f9d8[i]);
            gCutRemoved_c4f9d8[i]->m_flags |= 0x80;
        }
    gNumCutRemoves_c51068 = 0;
    for (int i = 0; i < gNumCutParticles_c5106c; i++) {
        if (gCutParticles_c4ede0[i].fx)
            gFxManager.DestroyFxSystem((CFxSystem*)gCutParticles_c4ede0[i].fx);
        gCutParticles_c4ede0[i].fx = 0;
    }
    gNumCutParticles_c5106c = 0;
    ClearPrints(0);
    Func_746350(1);
    gCutsceneProcessing = 0;
    gCutsceneUseLodMultiplier = 0;
    g_91c1f0 = 1;
    while (gNumCutObjects_c51054) {
        gNumCutObjects_c51054--;
        WorldRemove((CCutsceneObject*)gCutsceneObjects[gNumCutObjects_c51054]);
        ((CCutsceneObject*)gCutsceneObjects[gNumCutObjects_c51054])->DeleteRwObject();
        delete (CCutsceneObject*)gCutsceneObjects[gNumCutObjects_c51054];
        gCutsceneObjects[gNumCutObjects_c51054] = 0;
    }
    gNumCutObjects_c51054 = 0;
    if (gCutAnimsLoaded)
        Func_4de060();
    gCutAnimsLoaded = 0;
    gCutsceneAssocGroup.DestroyAssociations();
    g_c4fd30[0][0] = 0;
    gNumUncompressedAnims = 0;
    if (gCutCamLoaded) {
        gCamera.RestoreWithJumpCut();
        gCamera.SetWideScreenOff();
        gCamera.DeleteCutSceneCamDataMemory();
    }
    ClearIplExtraPos();
    gCutsceneState = 0;
    gCutsceneRunning = 0;
    FindPlayerPed(-1)->m_flags |= 0x80;
    CPad::GetPad(0)->DisablePlayerControls &= 0xff7f;
    gPlayerInfos[gPlayerIndex].MakePlayerSafe(0, 10000.0f);
    if (_stricmp(gCutsceneName_c50f7c, "finale")) {
        AudioEngine.StopCutsceneTrack(1);
        AudioEngine.EnableEffectsLoading();
        EnableAllPedSpeech();
    }
    gIplLoadingDisabled = 0;
    gProcessCutsceneOnly = 0;
    if (gCutCamLoaded)
        Func_54c670(gCamera.GetScreenFadeStatus() == 2);
    CPad::GetPad(0)->Clear(false, false);
    if (gCutsceneLoaded) {
        LoadInitialPeds();
        LoadInitialWeapons();
        LoadInitialVehicles();
        gCutsceneLoaded = 0;
        CPlayerPed* ped = FindPlayerPed(-1);
        for (int i = 0; i < gNumSavedWeapons_c4ed6c; i++) {
            int model = GetWeaponInfo(gSavedWeaponTypes_c4eda4[i], 1)->model;
            unsigned char flags = gStreamingInfo[model].flags;
            RequestModel(model, 2);
            LoadAllRequestedModels(false);
            if (GetWeaponInfo(gSavedWeaponTypes_c4eda4[i], 1)->model2 != -1) {
                RequestModel(GetWeaponInfo(gSavedWeaponTypes_c4eda4[i], 1)->model2, 0);
                LoadAllRequestedModels(false);
            }
            if (!(flags & 2))
                SetModelIsDeletable(model);
            ((CPed*)ped)->GiveWeapon(gSavedWeaponTypes_c4eda4[i], gSavedWeaponAmmo_c4ed70[i], 1);
        }
        gNumSavedWeapons_c4ed6c = 0;
    }
    for (int i = 0; i < gNumCutModels_c51058; i++)
        if (!gScriptModels.Has(gCutModelIds_c50230[i], 2))
            ClearModelFlag4(gCutModelIds_c50230[i]);
    ClearModelFlag4(1);
    CVector p;
    StreamZonePeds(FindPlayerCoors(&p, -1));
    ResumeCounter();
    ForceLayerToRead(1);
    CPad::GetPad(0)->JustOutOfFrontEnd = 1;
    CPad::GetPad(1)->JustOutOfFrontEnd = 1;
}

// atomic callback: grows *data to the atomic's bounding sphere reach (centre in clump space + radius)
// 0x5cb000
RpAtomic* Func_5cb000(RpAtomic* atomic, void* data) {
    if (atomic->flags & 2)
        _rpAtomicResyncInterpolatedSphere(atomic);
    float r = atomic->radius;
    if (atomic->flags & 2)
        _rpAtomicResyncInterpolatedSphere(atomic);
    float c[3] = {atomic->boundingSphereCentre.x, atomic->boundingSphereCentre.y, atomic->boundingSphereCentre.z};
    for (RwFrame* f = atomic->parent; (RwFrame*)f->object[1]; f = (RwFrame*)f->object[1])
        RwV3dTransformPoints((RwV3d *)c, (const RwV3d *)c, 1, &f->modelling);
    float reach = RwV3dLength((const RwV3d *)c) + r;
    if (*(float*)data < reach)
        *(float*)data = reach;
    return atomic;
}

// fits the special model's col model (bounding sphere and box) to the clump, radius at most max(old, 20)
// 0x5cb0b0
void Func_5cb0b0(RwObject* clump, int model) {
    CColModel* cm = &gCutColModels[model - 300];
    float old = cm->m_boundSphere.m_radius;
    float r = old;
    RpClumpForAllAtomics((RpClump *)clump, (RpAtomicCallBack)Func_5cb000, &r);
    if (old < 20.0f)
        old = 20.0f;
    if (old < r)
        r = old;
    cm->m_boundSphere.m_radius = r;
    cm->m_vecMin.x = cm->m_vecMin.y = cm->m_vecMin.z = -r;
    cm->m_vecMax.x = r;
    cm->m_vecMax.y = r;
    cm->m_vecMax.z = r;
}

// creates a cutscene object of the model (special models get their col model fitted first)
// 0x5cb180
CCutsceneObject* Func_5cb180(int model) {
    ImGonnaUseStreamingMemory();
    if ((unsigned)(model - 300) < 0x14) {
        CColModel* cm = &gCutColModels[model - 300];
        gModelInfos[model]->SetColModel(cm, false);
        cm->m_boundSphere.m_radius = 0.0f;
        Func_5cb0b0(gModelInfos[model]->m_pRwObject, model);
    }
    CCutsceneObject* o = new CCutsceneObject; // CObject::operator new (0x5b90b0), 0x19c
    o->SetModelIndex(model);
    gCutsceneObjects[gNumCutObjects_c51054++] = o;
    IHaveUsedStreamingMemory();
    return o;
}

// starts the animation anim on the cutscene object (added to its clump's animation list)
// 0x5cb260
void Func_5cb260(const char* anim, CCutsceneObject* object) {
    RwObject* clump = object->m_rwObject;
    CAnimBlendStaticAssociation* blk = gCutsceneAssocGroup.GetAnimation(anim);
    if (!blk)
        return;
    if (blk->hier->compressed)
        blk->hier->field_b = 1;
    ImGonnaUseStreamingMemory();
    CAnimBlendAssociation* a = gCutsceneAssocGroup.CopyAnimationByName(anim);
    IHaveUsedStreamingMemory();
    a->SetCurrentTime(0.0f);
    a->flags = a->flags & 0xfffe | 0x40;
    void** list = *RWPLUGINOFFSET(void**, clump, gPluginAnim);
    void** l = a->link;
    if (*list)
        ((void**)*list)[1] = l;
    l[0] = *list;
    l[1] = list;
    *list = l;
    if (a->hier->field_b)
        *(unsigned char*)list[4] |= 0x40;
}

// 0x5cb300
void Func_5cb300(const char* a0) { gCutsceneAssocGroup.GetAnimation(a0)->flags |= 2; }

// the cutscene skipped: with the cutscene camera loaded the cutscene time jumps to the camera's end
// (ms / 1000) and the camera is finished (0x521860); the player ped's flag 0x80 (+0x1c) is set and
// the player info's 0x561590 runs with (0, 10000.0)
// 0x5cb390
void ResetCutsceneCamState(CCutsceneCamState* dst, CCutsceneCamState* src) {
    int value = src->field_18->field_4;
    dst->field_180 = 0;
    dst->field_17c = value;
}

// 0x5cb3c0
void Func_5cb3c0() {
    if (gCutCamLoaded) {
        gCutsceneTime_c50f78 = (float)(gCamera.GetCutSceneFinishTime() / 1000.0);
        gCamera.FinishCutscene();
    }
    FindPlayerPed(-1)->m_flags |= 0x80;
    gPlayerInfos[gPlayerIndex].MakePlayerSafe(0, 10000.0f);
}

// gCutsceneTime_c50f78 * 1000, truncated (unsigned: the original inlines the fistp)
// 0x5cb440
unsigned int Func_5cb440() {
    return (unsigned int)(gCutsceneTime_c50f78 * 1000.0);
}

// true unless the cutscene camera (gCutCamLoaded) is still running (0x5176a0 below 1)
// 0x5cb480
bool HasCutsceneFinished() {
    if (gCutCamLoaded)
        return gCamera.GetPositionAlongSpline() == 1.0f;
    return true;
}

// loads <name>.CUT from ANIM\CUTS.IMG: models, animations, texts, attachments, removals, particle
// effects, the extra colours; requests the models (state 1); without a file straight to 0x5caa90
// Finale audio preload, cutscene models reset, density/extra colour saved)
// 0x5cb4b0
void LoadCutsceneData_preload() {
    if (_stricmp(gCutsceneName_c50f7c, "finale")) {
        for (CCutAudioEntry* a = gCutAudio_9436e8; a->name; a++)
            if (!_stricmp(gCutsceneName_c50f7c, a->name)) {
                if (a->track != -1)
                    AudioEngine.PreloadCutsceneTrack(a->track, 1);
                break;
            }
    }
    for (int i = 300; i < 320; i++) {
        if (gModelInfos[i]->m_nRefCount <= 0) {
            if (gStreamingInfo[i].loadState == 1)
                StreamingRemoveModel(i);
            gModelInfos[i]->m_nKey = HashKeyUpper("&*%");
        }
    }
    g_c4eddc = gPedDensityMultiplier;
    g_c4edd8 = gCarDensityMultiplier;
    g_c51074 = gExtraColourOn != 0;
    g_c51070 = gExtraColour;
    g_c51090_la.x = g_c51090_la.y = g_c51090_la.z = 0.0f;
    memset(gCutModelIds_c50230, 0, sizeof(gCutModelIds_c50230));
    gNumCutText_c5105c = 0;
    gNextCutText_c51060 = 0;
    gNumCutModels_c51058 = 0;
    gNumUncompressedAnims = 0;
    gNumCutAttach_c4faa0 = 0;
    gNumCutRemoves_c51068 = 0;
    gNumCutParticles_c5106c = 0;
    g_c4ed68 = 0;
    for (int i = 0; i < 8; i++)
        g_c4fd30[i][0] = 0;
    gCamera.SetNearClipScript(0.1f);
    Func_746350(0);
    CPlayerPed* ped = FindPlayerPed(-1);
    CPlayerInfo* info = gPlayerInfos + gPlayerIndex;
    CPlayerPedData* pd = ped->m_playerData;
    (pd ? pd->m_pWanted : 0)->ClearQdCrimes();
    ped->m_flags &= ~0x80u;
    ped->ResetSprintEnergy();
    CPad::GetPad(0)->DisablePlayerControls |= 0x80;
    info->MakePlayerSafe(1, 10000.0f);
    sprintf(gStatNameBuf, "%s.CUT", gCutsceneName_c50f7c);
    unsigned offset, size;
    if (!gCutDir->FindItem(gStatNameBuf, &offset, &size)) {
        Func_5caa90();
        return;
    }
    size <<= 11;
    offset <<= 11;
    char* buf = new char[size];
    void* stream = RwStreamOpen((RwStreamType)2, (RwStreamAccessType)1, "ANIM\\CUTS.IMG");
    RwStreamSkip((RwStream *)stream, offset);
    RwStreamRead((RwStream *)stream, buf, size);
    RwStreamClose((RwStream *)stream, 0);
    char* p = buf;
    int section = 0;
    char extraColSet = 0;
    char line[0x400];
    for (;;) {
        while (*p == '\n' || *p == '\r')
            p++;
        if (!*p)
            break;
        char* d = line;
        while (*p != '\n' && *p != '\r' && *p)
            *d++ = *p++;
        *d = 0;
        if (!strcmp(line, "end")) {
            section = 0;
            continue;
        }
        switch (section) {
            case 0:
                if (!strcmp(line, "info")) section = 1;
                if (!strcmp(line, "model")) section = 2;
                if (!strcmp(line, "text")) section = 3;
                if (!strcmp(line, "uncompress")) section = 4;
                if (!strcmp(line, "attach")) section = 5;
                if (!strcmp(line, "remove")) section = 6;
                if (!strcmp(line, "peffect")) section = 7;
                if (!strcmp(line, "extracol")) section = 8;
                break;
            case 1:
                if (!strncmp(line, "offset", 6)) {
                    float x, y, z;
                    sscanf(line + 7, "%f %f %f", &x, &y, &z);
                    CPed* pl = (CPed*)FindPlayerPed(-1);
                    if ((pl->m_nPedFlags & 0x100) && pl->m_pVehicle) {
                        CTaskSimpleCarSetPedOut t(pl->m_pVehicle, 0, true);
                        t.field_11 = 1;
                        t.ProcessPed(pl);
                    }
                    g_c51090_la.x = x;
                    g_c51090_la.y = y;
                    g_c51090_la.z = z;
                    SetIplExtraPos(&g_c51090_la);
                    SetPopulationEnabled(0);
                    float v[3] = {x, y, z};
                    StreamingLoadScene(v);
                    SetPopulationEnabled(1);
                }
                break;
            case 2: {
                int id;
                char model[0x20], anim[0x20];
                sscanf(strtok(line, " ,"), "%d", &id);
                strcpy(model, strtok(0, " ,"));
                char* tok = strtok(0, " ,");
                _strlwr(model);
                bool first = true;
                while (tok) {
                    anim[0] = 0;
                    strcpy(anim, tok);
                    _strlwr(anim);
                    int n = gNumCutModels_c51058;
                    strcpy(gCutModelNames_c50938[n], model);
                    strcpy(gCutAnimNames_c502f8[n], anim);
                    if (first) {
                        first = false;
                        gCutModelIds_c50230[n] = 2;
                        gCutAnimNotFirst_c4faa4[n] = 0;
                    } else {
                        gCutAnimNotFirst_c4faa4[n] = 1;
                        gCutModelIds_c50230[n] = 3;
                    }
                    gNumCutModels_c51058 = n + 1;
                    tok = strtok(0, " ,");
                }
                break;
            }
            case 3: {
                unsigned start;
                int dur;
                char key[8];
                sscanf(line, "%d,%d,%s", &start, &dur, key);
                for (unsigned char i = 0; i < strlen(key); i++)
                    if (key[i] >= 'a' && key[i] <= 'z')
                        key[i] -= 0x20;
                strcpy(gCutTextKeys_c50030[gNumCutText_c5105c], key);
                gCutTextStart_c4ff30[gNumCutText_c5105c] = start;
                gCutTextDur_c4fe30[gNumCutText_c5105c] = dur;
                gNumCutText_c5105c++;
                break;
            }
            case 4:
                Func_4dfc30(strtok(line, " ,"));
                break;
            case 5: {
                int a, b, c;
                sscanf(line, "%d,%d,%d", &a, &b, &c);
                CCutAttach* r = &gCutAttach_c4fad8[gNumCutAttach_c4faa0];
                r->object = a;
                r->attachTo = b;
                r->bone = c;
                gNumCutAttach_c4faa0++;
                break;
            }
            case 6: {
                float x, y, z;
                char name[0x100];
                sscanf(line, "%f,%f,%f,%s", &x, &y, &z, name);
                CCutRemove* r = &gCutRemoves_c4f140[gNumCutRemoves_c51068];
                r->x = x;
                r->y = y;
                r->z = z;
                strcpy(r->name, name);
                gNumCutRemoves_c51068++;
                break;
            }
            case 7: {
                char name[0x20] = {0}, bone[0x20] = {0};
                strncpy(name, strtok(line, ","), 0x1f);
                int start = atoi(strtok(0, ","));
                int dur = atoi(strtok(0, ","));
                int obj = atoi(strtok(0, ","));
                strncpy(bone, strtok(0, ","), 0x1f);
                float px = (float)atof(strtok(0, ","));
                float py = (float)atof(strtok(0, ","));
                float pz = (float)atof(strtok(0, ","));
                float dx = (float)atof(strtok(0, ","));
                float dy = (float)atof(strtok(0, ","));
                float dz = (float)atof(strtok(0, ","));
                CCutParticle* r = &gCutParticles_c4ede0[gNumCutParticles_c5106c];
                r->fx = 0;
                r->start = start;
                r->duration = dur;
                r->object = obj;
                strcpy(r->bone, bone);
                r->pos.x = px;
                r->pos.y = py;
                r->pos.z = pz;
                r->dir.x = dx;
                r->dir.y = dy;
                r->dir.z = dz;
                r->started = 0;
                r->stopped = 0;
                strcpy(r->name, name);
                gNumCutParticles_c5106c++;
                break;
            }
            case 8:
                if (!extraColSet) {
                    int v;
                    sscanf(line, "%d", &v);
                    if (v) {
                        Func_5788f0(v - 1, 0);
                        extraColSet = 1;
                    }
                }
                break;
        }
    }
    delete[] buf;
    if (!extraColSet)
        Func_578940(0);
    if (gNumExtraCutModels > 0) {
        int n = gNumCutModels_c51058;
        for (int i = 0; i < gNumExtraCutModels; i++)
            gCutModelIds_c50230[n + i] = 2;
        gNumCutModels_c51058 = n + gNumExtraCutModels;
        for (int i = 0; i < gNumExtraCutModels; i++) {
            strcpy(gCutModelNames_c50938[n + i], gCutsceneAnimNames[i]);
            strcpy(gCutAnimNames_c502f8[n + i], gExtraCutAnimNames[i]);
        }
    }
    gNumExtraCutModels = 0;
    if (!gNumCutModels_c51058) {
        Func_5caa90();
        return;
    }
    int special = 0;
    for (int i = 0; i < gNumCutModels_c51058; i++) {
        char* name = gCutModelNames_c50938[i];
        if (!_stricmp(name, "csplay"))
            gCutModelIds_c50230[i] = 1;
        else if (gCutModelIds_c50230[i] == 2) {
            int id;
            if (GetModelInfoByName(name, &id)) {
                gCutModelIds_c50230[i] = id;
                RequestModel(id, 0x1c);
            } else {
                gCutModelIds_c50230[i] = special + 300;
                RequestSpecialModel(special + 300, name, 0x1c);
                special++;
                while (gStreamingInfo[300 + special].loadState == 1)
                    special++;
            }
        } else if (gCutModelIds_c50230[i] == 3)
            gCutModelIds_c50230[i] = gCutModelIds_c50230[i - 1];
    }
    LoadAllRequestedModels(true);
    gCutsceneState = 1;
}

// once every special cutscene model is loaded: 0x5caa90, the objects and their animations,
// the particle effects (on an object's bone or frame) and the attachments
// 0x5cc1d0
void Func_5cc1d0() {
    for (int i = 0; i < gNumCutModels_c51058; i++) {
        int id = gCutModelIds_c50230[i];
        if (id >= 300 && id <= 0x13f && gStreamingInfo[id].loadState != 1)
            return;
    }
    Func_5caa90();
    CCutsceneObject* obj; // sic: unset when the first model's animation is not its first
    for (int i = 0; i < gNumCutModels_c51058; i++) {
        if (!gCutAnimNotFirst_c4faa4[i])
            obj = Func_5cb180(gCutModelIds_c50230[i]);
        if (gCutAnimNames_c502f8[i][0])
            Func_5cb260(gCutAnimNames_c502f8[i], obj);
    }
    for (int i = 0; i < gNumCutParticles_c5106c; i++) {
        CCutParticle* r = &gCutParticles_c4ede0[i];
        CVector pos = r->pos, dir = r->dir;
        float m[16];
        void* parent = 0;
        gFx.CreateMatFromVec((RwMatrix*)m, &pos, &dir);
        if (r->object > 0 && r->object < gNumCutObjects_c51054 + 1) {
            RwObject* clump = ((CCutsceneObject*)gCutsceneObjects[r->object - 1])->m_rwObject;
            RpAtomic* atomic = (RpAtomic*)GetFirstAtomic(((void*)clump));
            if (atomic && RpSkinGeometryGetSkin(atomic->geometry)) {
                int tag = atoi(r->bone);
                void* hier = GetAnimHierarchyFromSkinClump(((void*)clump));
                int idx = RpHAnimIDGetIndex((RpHAnimHierarchy *)hier, tag);
                parent = RpHAnimHierarchyGetMatrixArray((RpHAnimHierarchy *)hier) + idx;
            } else {
                void* f = GetFrameFromName(((void*)clump), r->bone);
                if (f)
                    parent = RwFrameGetLTM(f);
            }
        }
        r->fx = gFxManager.Func_4b11a0(r->name, (RwMatrix_fx*)m, (RwMatrix_fx*)parent, true);
    }
    for (int i = 0; i < gNumCutAttach_c4faa0; i++) {
        CCutAttach* a = &gCutAttach_c4fad8[i];
        CCutsceneObject* o = (CCutsceneObject*)gCutsceneObjects[a->object];
        CCutsceneObject* to = (CCutsceneObject*)gCutsceneObjects[a->attachTo];
        int bone = a->bone;
        to->m_attachBone = RpHAnimIDGetIndex((RpHAnimHierarchy *)GetAnimHierarchyFromSkinClump(o->m_rwObject), bone);
        to->m_attachTo = (CObject*)o;
    }
}

// starts loading the cutscene name (ANIM\CUTS.IMG directory, then 0x5cb4b0)
// 0x5cc3e0
void Func_5cc3e0(const char* name) {
    SuspendCounter();
    gCutsceneProcessing = 1;
    gCutsceneWasSkipped = 0;
    if (!gCutsceneLoaded)
        RemoveAllPedModels();
    gCutDir->count = 0;
    gCutDir->ReadDirFile("ANIM\\CUTS.IMG");
    UpdateMemoryUsed();
    Func_54c670(1);
    strcpy(gCutsceneName_c50f7c, name);
    LoadCutsceneData_preload();
    ResumeCounter();
}

// 0x5cc460
void Func_5cc460() {
    g_c51050 = 1;
    if (!gCutCamLoaded)
        return;
    gCamera.SetCamCutSceneOffSet(&g_c51090_la);
    gCamera.TakeControlWithSpline(2);
    gCamera.SetWideScreenOn();
    SetHelpMessage(0, 1, 0, 0);
    Func_5f8ea0(gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos());
    StopPadsShaking();
}

// starts the cutscene: every object to the offset (plus its animation's first translation), into the world
// 0x5cc4e0
void Func_5cc4e0() {
    g_c51090_la.z = (float)(g_c51090_la.z + 1.0);
    for (int i = gNumCutObjects_c51054; i;) {
        CAnimBlendAssociation* assoc = (CAnimBlendAssociation*)GetAnimHierarchy(((CCutsceneObject*)gCutsceneObjects[i - 1])->m_rwObject);
        i--;
        CCutsceneObject* o = (CCutsceneObject*)gCutsceneObjects[i];
        if (!assoc) {
            CVector* p = o->m_matrix ? &o->m_matrix->pos : (CVector*)&o->m_placement;
            p->x = g_c51090_la.x;
            p->y = g_c51090_la.y;
            p->z = g_c51090_la.z;
            o->m_offset.x = g_c51090_la.x;
            o->m_offset.y = g_c51090_la.y;
            o->m_offset.z = g_c51090_la.z;
        } else if (o->m_attachBone) {
            assoc->flags &= 0xffbf;
            assoc->flags |= 1;
        } else {
            CAnimBlendHierarchy* hier = assoc->hier;
            CAnimBlendSequence* seq = hier->seqs;
            float tx, ty, tz;
            if (!hier->compressed) {
                KeyFrameTrans* frame = (KeyFrameTrans*)seq->frames;
                tx = frame->trans.x;
                ty = frame->trans.y;
                tz = frame->trans.z;
            } else {
                KeyFrameTransCompressed* cframe = (KeyFrameTransCompressed*)seq->frames;
                tx = (float)(cframe->trans[0] * (1.0 / 1024));
                ty = (float)(cframe->trans[1] * (1.0 / 1024));
                tz = (float)(cframe->trans[2] * (1.0 / 1024));
            }
            CVector* p = o->m_matrix ? &o->m_matrix->pos : (CVector*)&o->m_placement;
            p->x = tx + g_c51090_la.x;
            p->y = ty + g_c51090_la.y;
            p->z = tz + g_c51090_la.z;
            o->m_offset.x = g_c51090_la.x + tx;
            o->m_offset.y = ty + g_c51090_la.y;
            o->m_offset.z = tz + g_c51090_la.z;
            assoc->flags |= 1;
        }
        WorldAdd((CCutsceneObject*)gCutsceneObjects[i]);
        if (((CCutsceneObject*)gCutsceneObjects[i])->m_rwObject->type == 2)
            ((CCutsceneObject*)gCutsceneObjects[i])->UpdateRpHAnim();
    }
    StreamingEnableTimer();
    StreamingEnableTimer();
    gCutsceneTime_c50f78 = 0.0f;
    gCutsceneRunning = 1;
}

// (clears the big title, sets skipped, then FinishCutscene)
// 0x5cc720
void SkipCutscene() {
    gBigMessage[1][0] = 0;
    gCutsceneWasSkipped = 1;
    Func_5cb3c0();
}

// per frame: finish loading (state 1), or run the cutscene (state 2): start-up steps, particle
// effects, subtitles, special model animations, the skip check
// 0x5cc740
void Func_5cc740() {
    SetIplExtraPos(&g_c51090_la);
    if (gCutsceneState == 1) {
        SuspendCounter();
        Func_5cc1d0();
        ResumeCounter();
        return;
    }
    if (gCutsceneState != 2)
        return;
    switch (g_c51050) {
        case 1:
            Func_5cc4e0();
            Func_5ca990();
            if (_stricmp(gCutsceneName_c50f7c, "finale")) {
                AudioEngine.DisableEffectsLoading();
                DisableAllPedSpeech();
                AudioEngine.PlayPreloadedCutsceneTrack();
            }
        case 2:
        case 3:
            g_c51050++;
            break;
        case 4:
            g_c51050 = 0;
            break;
    }
    if (!gCutsceneRunning)
        return;
    gCutsceneTime_c50f78 = (float)(gTimeStepNonClipped / 50.0) + gCutsceneTime_c50f78;
    unsigned ms = (unsigned)(gCutsceneTime_c50f78 * 1000.0);
    for (int i = 0; i < gNumCutParticles_c5106c; i++) {
        CCutParticle* r = &gCutParticles_c4ede0[i];
        if (r->started && r->duration != -1 && r->fx && ms > r->start + r->duration) {
            ((CFxSystem*)r->fx)->Stop();
            r->started = 0;
            r->stopped = 1;
        }
        if (r->fx && !r->started && ms >= r->start && !r->stopped) {
            ((CFxSystem*)r->fx)->Play();
            r->started = 1;
        }
    }
    if (gNextCutText_c51060 < gNumCutText_c5105c && ms > gCutTextStart_c4ff30[gNextCutText_c51060]) {
        char* t = gText.Get(gCutTextKeys_c50030[gNextCutText_c51060]);
        PrintMessage(t, gCutTextDur_c4fe30[gNextCutText_c51060], 1, 1);
        gNextCutText_c51060++;
    }
    for (int i = 0; i < gNumCutObjects_c51054; i++) {
        CCutsceneObject* o = (CCutsceneObject*)gCutsceneObjects[i];
        int mi =o->m_modelIndex;
        if ((unsigned)(mi - 300) <= 0x13)
            Func_5cb0b0(o->m_rwObject, mi);
    }
    if (gCutCamLoaded && _stricmp(gCutsceneName_c50f7c, "finale") && gCamera.m_cams[gCamera.m_nActiveCam].GetMode() == 0x11 && gCutsceneState == 2) {
        if (ms + 1000 > gCamera.GetCutSceneFinishTime() && !g_c4ed68) {
            g_c4ed68 = 1;
            gCamera.Fade(1.0f, 0);
        }
        if (IsSkipPressed()) {
            gBigMessage[1][0] = 0;
            gCutsceneWasSkipped = 1;
            Func_5cb3c0();
        }
    }
}

// 0x5cc9d0
void CCutsceneCamState::Func_5cc9d0(int a0) { field_c = a0; }

// 0x5cc9e0
void CAnimBlendStaticAssociation::Func_5cc9e0(char a0) {
    if (a0) {
        *(char*)&hier->hash |= 16; // sic: byte op on the low byte of the hash (0x5cc9e0 matches)
    } else {
        *(char*)&hier->hash &= 239; // sic: byte op on the low byte of the hash (0x5cc9e0 matches)
    }
}

// 0x5cca00
void CCutsceneCamState::Func_5cca00(unsigned char a0) { field_1c_b27 = a0; }

// 0x5ca8b0
int Func_5ca8b0(unsigned char* param_1, unsigned char* param_2) {
    unsigned char bVar1;
    bool bVar2;

    while (true) {
        bVar1 = *param_1;
        bVar2 = bVar1 < *param_2;
        if (bVar1 != *param_2) break;
        if (bVar1 == 0) {
            return 0;
        }
        bVar1 = param_1[1];
        bVar2 = bVar1 < param_2[1];
        if (bVar1 != param_2[1]) break;
        param_1 = param_1 + 2;
        param_2 = param_2 + 2;
        if (bVar1 == 0) {
            return 0;
        }
    }
    return (1 - (unsigned int)bVar2) - (unsigned int)(bVar2 != 0);
}

// cutscene name -> audio track (gCutAudio_9436e8, table ends at a null name); -1 if not found
// 0x5ca910
short Func_5ca910(const char* name) {
    for (CCutAudioEntry* a = gCutAudio_9436e8; a->name; a++)
        if (!_stricmp(name, a->name))
            return a->track;
    return -1;
}

// 0x5ca950
char* Func_5ca950(char* param_1, char* param_2) {
    char cVar1;

    for (; (*param_1 == '\n' || (*param_1 == '\r')); param_1 = param_1 + 1) {
    }
    cVar1 = *param_1;
    if (cVar1 == '\0') {
        return (char*)0x0;
    }
    while (((cVar1 != '\n' && (cVar1 != '\r')) && (cVar1 != '\0'))) {
        param_1 = param_1 + 1;
        *param_2 = cVar1;
        param_2 = param_2 + 1;
        cVar1 = *param_1;
    }
    *param_2 = '\0';
    return param_1;
}

// 0x5cb360
void AttachCutsceneObjectToFrame(CCutsceneObject* param_1, CCutsceneObject* param_2, const char* param_3) {
    CAnimBlendFrameData* pFrame;

    pFrame = FindFrameFromName(param_2->m_rwObject, param_3);
    param_1->m_attachTo = 0;
    param_1->m_attachFrame = (RwFrame*)pFrame->frame;
    return;
}

// 0x5cb330
void Func_5cb330(CCutsceneObject* param_1, CCutsceneObject* param_2, unsigned int param_3) {
    void* hier;
    unsigned int uVar2;

    hier = GetAnimHierarchyFromSkinClump(param_2->m_rwObject);
    uVar2 = RpHAnimIDGetIndex((RpHAnimHierarchy*)hier, (int)param_3);
    param_1->m_attachTo = param_2;
    param_1->m_attachBone = uVar2;
    return;
}
