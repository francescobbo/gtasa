#include "Entity.h"
#include "FontDetails.h"
#include "ColourSet_577.h"
#include "rw_min.h"
#include "DataGlobals.h"
#include "Placeable.h"
#include "HudColours.h"
#include "Vector.h"
#include "PlaneTrail.h"
#include <windows.h>
#include <mmsystem.h>
#include <ddraw.h>
#include <dsound.h>
#include <d3d9.h>
#include "Pool.h"
#include "TheScriptsData.h"
#include "FontRun.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "RGBA.h"
#include "Sprite2d.h"
#include "Matrix.h"
#include "Object.h"
#include "Escalator.h"
#include "Camera.h"
#include "ObjectPoolSlot.h"
#include "RwGlobals.h"
#include "BaseModelInfo.h"
#include "FallingGlassPane.h"
#include "Timer.h"
#include "MenuMgr.h"
#include "Im3DVertex.h"
#include "DataGlobalsC.h"
#include "AEAudioGameState.h"
#include "Pools.h"
#include "ColModel.h"
#include "Font.h"
// Boundary: unproven: objmap low confidence (run 0x734240-0x738350). The font and GXT string code (GxtStrcpy is inlined into UpperGxtStr, so they stay together).

FILE* FileOpen(const char* name, const char* mode);
int FileClose(FILE* f);
void SetWorkDir(const char* dir);
char* LoadLine(FILE* f);
extern float gAspectRatio;
extern unsigned char gClockHours;
void UpdateCoronaCoors_731010(uintptr_t id, CVector* pos, float farClip, float angle);
extern float gRain;
extern float gWeatherA;
extern float gWeatherB;
void WorldRemove(class CEntity* e);
void RenderPlaneTrails();
extern char gDeletingObjects;
void ClearSomething_73eab0();
extern float gTimeStep;
void WorldAdd(CEntity* e);
void FlushSpriteBuffer_756b20();
void FlushSpriteBatch();
unsigned char FontMapChar(unsigned char c, char mode);
float FontCharWidth(unsigned char c);
float Func_737a70(const char* s, bool full, bool scriptText);
void PrintStringPart_737440(float x, float y, const char* start, const char* end, float spacing);
void RenderFontBuffer();
extern int gScreenH;
int FindTxdSlot(const char* name);
void RemoveTxdSlot(int slot);
extern unsigned char gFontNewLine;
extern unsigned char gFontToken;
extern char* gFontBufferPtr;
void Func_753b70();
extern unsigned short gScriptTextIndex;
int GxtStrlen(const char* s);
void ExpandKeyTokens(char* s);
extern char gStatNameBuf[356];
int ProcessString_737b90(char draw, float x0, float y, const char* s);
void ShutdownEscalators();

float Func_734240();
void Func_7342d0();
void Func_7346d0();
void RenderPlaneTrails();
void ClearPlaneTrails_734540();
void Func_734ac0();
void Func_734b80();
void ShutdownEscalators();
void ShutdownMovingThings();
void InitObjGroups();
static inline void UpdateStep_735(CObject* o);
void Func_735bc0();
void GxtStrcpy(const char* src, char* dst);
char* GxtStrcat_735c70(char* dst, const char* s);
void CopyGxtStringAtOffset(char* dst, const char* src, int offset);
void CopyUppercaseGxtString(unsigned char* dst, const unsigned char* src);
void Func_735da0(unsigned char* s);
int GxtStrlen_735ce0(const char* s);
void StrUpper(char* s);
float GlyphWidth_735dd0(unsigned char c);
bool LoadFontValues();
void PrintChar_736170(float x, float y, unsigned char c);
const char* Func_736660(const char* s);
const char* ParseToken_736690(const char* s, unsigned char* color, char isShadow, char* letter);
void UpperGxtStr(char* s);
unsigned char FontMapChar(unsigned char c, char mode);
unsigned char ToGameChar(unsigned char c);
void FreeFontSprites_54b(bool buttonsOnly);
void FontSetScale(float x, float y);
void Func_736c20(float x, float y);
void Func_736c70(float a, float b);
void Func_736c90(float a);
void FontSetColor(CRGBA c);
void FontSetFontStyle(unsigned char a);
void Font_736d70(float a);
void FontSetCentreSize(float a);
void Font_736d90(float a);
void Func_736da0(float a);
void FontSetDropColor(CRGBA c);
void Func_736e40(unsigned char a);
void FontSetEdge(unsigned char edge);
void FontSetProportional(unsigned char a);
void FontSetBackground(unsigned char a, unsigned char b);
void Func_736eb0(CRGBA c);
void FontSetJustify(unsigned char a);
void FontSetOrientation(unsigned char a);
unsigned char Func_736f30(unsigned char c);
float ScriptTextCharWidth(unsigned char c);
float FontCharWidth(unsigned char c);
void InitFontPerFrame();
void RenderFontBuffer();
void PrintStringPart_737440(float x, float y, const char* start, const char* end, float spacing);
float Func_737a70(const char* s, bool full, bool scriptText);
void FontRender();
int ProcessString_737b90(char draw, float x0, float y, const char* s);
short GetNumberLines_738050(float x, float y, const char* s);
void Func_738080(float x, float y, const char* s);
void GetTextRect_7380b0(CRect* r, float x, float y, const char* s);
void PrintString(float x, float y, const char* s);
void PrintStringFromBottom_738290(float x, float y, const char* s);

extern CPlaneTrail gPlaneTrails_cd1950[3];
extern CFontRun gFontRenderState;
extern unsigned short gModelId_93fefc;
extern unsigned short gModelId_93ff00;
extern char gFontBuffer[0x200];
extern CFontDetails gFontDetails;
extern unsigned char gFontProps[2][0xd2];
extern CEscalator gEscalators[32];
extern short gLineIndices_94cf18[38];
extern char gDeletingObjects;
extern char* gFontBufferPtr;
extern unsigned char gFontToken;
extern unsigned char gFontNewLine;
extern unsigned short gCharRemap_94cf70[0x80];
extern bool gFontsLoaded;
extern float g_94cf64;
extern float g_ccef48;
extern CStaticLifetimeAnchor gStatic_89cae0;
extern CStaticLifetimeAnchor gStatic_89caf0;
extern CSprite2d gFontSprites[2];
extern CSprite2d gButtonSprites[15];


// deactivates the record(s) this entity owns (+0xa4), deleting their objects
// 0x734b90
void CEntity::Func_734b90() {
    for (int i = 0; i < 32; i++) {
        CEscalator* r = &gEscalators[i];
        if (!r->active || r->id != this)
            continue;
        if (r->created) {
            for (int k = 0; k < r->count[2] + r->count[0] + r->count[1]; k++) {
                if (r->objects[k]) {
                    WorldRemove(r->objects[k]);
                    gDeletingObjects = 1;
                    if (r->objects[k])
                        delete (CEntity*)r->objects[k];
                    gDeletingObjects = 0;
                    r->objects[k] = 0;
                }
            }
            r->created = 0;
        }
        r->active = 0;
    }
}
// the same for every group (also clearing +0x78)
// name: Android CEscalators::Shutdown (SwitchOff inlined)
// 0x734c30
void ShutdownEscalators() {
    for (int g = 0; g < 32; g++) {
        CEscalator* r = &gEscalators[g];
        if (!r->created)
            continue;
        for (int i = 0; i < r->count[1] + r->count[2] + r->count[0]; i++) {
            CObject** o = &r->objects[i];
            if (*o) {
                WorldRemove(*o);
                gDeletingObjects = 1;
                if (*o)
                    delete (CEntity*)*o;
                gDeletingObjects = 0;
                *o = 0;
            }
        }
        r->created = 0;
        r->active = 0;
    }
}
void ClearSomething_73eab0();             // 0x73eab0
static inline float Dist_734(const CVector& a, const CVector& b) {
    float x = a.x - b.x, y = a.y - b.y, z = a.z - b.z;
    return sqrt(x * x + y * y + z * z);
}
// four points (lowered by the step model's bounding box top, its col model +0x14), step counts from the
// lengths, heading matrix, bounding sphere; the owner gets a registered reference
// 0x734cb0
void CEscalator::AddThisOne(const CVector& a, const CVector& b, const CVector& c, const CVector& d, char flag_, CEntity* owner) {
    active = 1;
    p[0] = a;
    p[1] = b;
    p[2] = c;
    p[3] = d;
    CColModel* colModel = gModelInfos[gModelId_93fefc]->m_pColModel;
    float h = colModel->m_vecMax.z;
    p[0].z -= h;
    p[1].z -= h;
    p[2].z -= h;
    p[3].z -= h;
    count[0] = (int)(Dist_734(p[1], p[2]) / 0.4f + 1.0);
    count[1] = 1 - (int)(Dist_734(p[0], p[1]) / -3.2f);
    count[2] = 1 - (int)(Dist_734(p[2], p[3]) / -3.2f);
    CVector dir;
    dir.x = a.x - b.x;
    dir.y = a.y - b.y;
    dir.z = a.z - b.z;
    dir.z = 0.0f;
    dir.Normalise();
    matrix.at.x = 0.0f;
    matrix.at.y = 0.0f;
    flag = flag_;
    matrix.at.z = 1.0f;
    matrix.up = dir;
    matrix.right.x = dir.y;
    matrix.right.y = -dir.x;
    matrix.right.z = 0.0f;
    matrix.pos.z = 0.0f;
    matrix.pos.y = 0.0f;
    matrix.pos.x = 0.0f;
    center.x = (p[3].x + p[0].x) * 0.5;
    center.y = (p[3].y + p[0].y) * 0.5;
    center.z = (p[0].z + p[3].z) * 0.5;
    radius = Dist_734(p[0], center);
    id = owner;
    owner->RegisterReference(&id);
}

// name: Android CMovingThings::Shutdown (only calls CEscalators::Shutdown; in CGame::Shutdown after StuntJumps)
// 0x734fa0
void ShutdownMovingThings() { ShutdownEscalators(); }

// a free record set up
// 0x734fe0
void Func_734fe0(CVector* a, CVector* b, CVector* c, CVector* d, bool flag, CEntity* owner) {
    for (int i = 0; i < 32; i++) {
        if (!gEscalators[i].active) {
            gEscalators[i].AddThisOne(*a, *b, *c, *d, flag, owner);
            return;
        }
    }
}

// 0x735310
void InitObjGroups() {
    ClearPlaneTrails_734540();
    ClearSomething_73eab0();
    ShutdownEscalators();
    for (int g = 0; g < 32; g++)
        gEscalators[g].SwitchOff();
}
extern float gTimeStep;                          // 0xc0fd50
void WorldAdd(CEntity* e);                       // 0x57c410
// CEntity::UpdateRW (0x449e50) as the original inlines it, then the frame and the sector lists
static inline void UpdateStep_735(CObject* o) {
    if (o->m_rwObject) {
        RwMatrix* rw = &o->m_rwObject->parent->modelling;
        if (o->m_matrix)
            o->m_matrix->UpdateRwMatrix(rw);
        else
            o->m_placement.UpdateRwMatrix(rw);
    }
    o->UpdateRwFrame();
    o->UpdateSectorEntries();
}
// near the camera: the step objects created (when the object pool has room); then the steps moved
// along the three runs by the phase (+0xa0); far away: removed again
// 0x735340
void CEscalator::Update() {
    if (!created) {
        CVector* cam = (gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos());
        if (Dist_734(*cam, center) < radius + 20.0) {
            int size = gObjectPool->size;
            int used = 0;
            for (int i = 0; i < size; i++)
                if (!gObjectPool->flags[i].free)
                    used++;
            if (size - used > count[0] + count[1] + count[2] + 10) {
                phase = 0.0f;
                created = 1;
                for (int i = 0; i < count[0]; i++) {
                    CObject* o = new CObject(gModelId_93fefc, true);
                    objects[i] = o;
                    if (o) {
                        o->SetPosnV(&p[1]);
                        WorldAdd((CEntity*)objects[i]);
                        objects[i]->m_objectType = 5;
                    }
                }
                for (int i = 0; i < count[1] + count[2]; i++) {
                    objects[count[0] + i] = new CObject(gModelId_93ff00, true);
                    if (objects[count[0] + i]) {
                        CObject* o = objects[count[0] + i];
                        float x = p[1].x, y = p[1].y, z = p[1].z;
                        if (o->m_matrix) {
                            o->m_matrix->pos.x = x;
                            o->m_matrix->pos.y = y;
                            o->m_matrix->pos.z = z;
                        } else {
                            o->m_placement.x = x;
                            o->m_placement.y = y;
                            o->m_placement.z = z;
                        }
                        WorldAdd((CEntity*)objects[count[0] + i]);
                        objects[count[0] + i]->m_objectType = 5;
                    }
                }
            }
        }
        if (!created)
            return;
    }
    float step = gTimeStep * 0.04f;
    if (flag) {
        float v = phase - step + 1.0;
        phase = v - (int)v;
    } else {
        float v = phase + step;
        phase = v - (int)v;
    }
    // the middle run: p[2] back towards p[1]
    for (int i = 0; i < count[0]; i++) {
        CVector dir;
        dir.x = p[2].x - p[1].x;
        dir.y = p[2].y - p[1].y;
        dir.z = p[2].z - p[1].z;
        dir.Normalise();
        float sx = dir.x * 0.016f, sy = dir.y * 0.016f, sz = dir.z * 0.016f;
        if (flag) {
            sx = -sx;
            sy = -sy;
            sz = -sz;
        }
        CObject* o = objects[i];
        if (o) {
            float t = ((i - phase) + 1.0) * 0.4f;
            CVector pos;
            pos.x = p[2].x - t * dir.x;
            pos.y = p[2].y - t * dir.y;
            pos.z = p[2].z - t * dir.z;
            o->m_matrix->CMatrix::operator=(matrix);
            o->m_matrix->pos = pos;
            o->m_vecMoveSpeed.x = sx;
            o->m_vecMoveSpeed.y = sy;
            o->m_vecMoveSpeed.z = sz;
            UpdateStep_735(o);
        }
    }
    // the bottom run: from p[0] along p[0] -> p[1]
    for (int i = 0, k = 4; i < count[1]; i++, k += 8) {
        int n = count[0] + i;
        CVector dir;
        dir.x = p[1].x - p[0].x;
        dir.y = p[1].y - p[0].y;
        dir.z = p[1].z - p[0].z;
        dir.Normalise();
        float sx = dir.x * 0.016f, sy = dir.y * 0.016f, sz = dir.z * 0.016f;
        if (flag) {
            sx = -sx;
            sy = -sy;
            sz = -sz;
        }
        if (objects[n]) {
            float t = k * 0.4f + 0.4f * phase;
            CVector pos;
            pos.x = t * dir.x + p[0].x;
            pos.y = t * dir.y + p[0].y;
            pos.z = t * dir.z + p[0].z;
            CObject* o = objects[n];
            o->m_matrix->CMatrix::operator=(matrix);
            o->m_matrix->pos = pos;
            o->m_vecMoveSpeed.x = sx;
            o->m_vecMoveSpeed.y = sy;
            o->m_vecMoveSpeed.z = sz;
            UpdateStep_735(o);
        }
    }
    // the top run: from p[2] along p[2] -> p[3]
    for (int i = 0, k = 4; i < count[2]; i++, k += 8) {
        int n = count[0] + i + count[1];
        CVector dir;
        dir.x = p[3].x - p[2].x;
        dir.y = p[3].y - p[2].y;
        dir.z = p[3].z - p[2].z;
        dir.Normalise();
        float sx = dir.x * 0.016f, sy = dir.y * 0.016f, sz = dir.z * 0.016f;
        if (flag) {
            sx = -sx;
            sy = -sy;
            sz = -sz;
        }
        if (objects[n]) {
            float t = k * 0.4f + 0.4f * phase;
            CVector pos;
            pos.x = t * dir.x + p[2].x;
            pos.y = t * dir.y + p[2].y;
            pos.z = t * dir.z + p[2].z;
            CObject* o = objects[n];
            o->m_matrix->CMatrix::operator=(matrix);
            o->m_matrix->pos = pos;
            o->m_vecMoveSpeed.x = sx;
            o->m_vecMoveSpeed.y = sy;
            o->m_vecMoveSpeed.z = sz;
            UpdateStep_735(o);
        }
    }
    CVector* cam = (gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos());
    if (Dist_734(*cam, center) > radius + 23.0)
        SwitchOff();
}

// 0x735bc0
void Func_735bc0() {
    Func_7346d0();
    if (gReplayMode == 1)
        return;
    for (int i = 0; i < 32; i++)
        if (gEscalators[i].active)
            gEscalators[i].Update();
}

// Separate retail leaf entries return incoming ECX without accessing storage.
// The fastcall adapters preserve observed ABI; original class ownership is unestablished.
// 0x735c00
void* __fastcall Func_735c00(void* self) { return self; }

// 0x735c20
void* __fastcall Func_735c20(void* self) { return self; }
