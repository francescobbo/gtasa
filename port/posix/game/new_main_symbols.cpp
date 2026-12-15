// Symbols main's newer units reference that the Windows build gets from the original exe's CRT. Globals are
// main's to define (no values copied from the exe here).
#include <cstdarg>
#include <cmath>

// 0x853d40: x87 sqrt; the variadic declaration passes the value as a double
double __CIsqrt(...) {
    va_list ap;
    __builtin_va_start(ap, 0);
    double x = va_arg(ap, double);
    __builtin_va_end(ap);
    return sqrt(x);
}

// 0x8547ea with its operands in st0/st1 (QuadBike.cpp): C++ cannot pass them, stop if it is reached
extern "C" void gta_port_todo(const char* file, int line, const char* what);
float __CIatan2() { gta_port_todo(__FILE__, __LINE__, "__CIatan2 x87 operands (QuadBike.cpp)"); return 0; }

// Second names main's units give a function so MSVC keeps two calls (`<Name>_b`, `...Alias`, `<Name>_<addr>` for a
// member): on x86 `tools/exe/build.py` maps each by address; here they forward to the one real definition.
#include "Entity.h"
#include "AnimManager.h"
#include "EventHandler.h"

#include "Vector.h"
float RwV3dLength(const CVector* v) { return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z); }  // 0x8222d0 (CVector overload)
float CVector::MagnitudeSqrCall() const { return MagnitudeSqr(); }  // 0x406f30
#include "Matrix.h"
CVector* Multiply3x3_MV(CVector* out, CMatrix* m, CVector* v);  // 0x5b3260
// 0x5b3260 by value (Automobile.cpp's name for ProcessSuspension): the same function
CVector Multiply3x3(const CMatrix& m, const CVector& v) {
    CVector r;
    return *Multiply3x3_MV(&r, const_cast<CMatrix*>(&m), const_cast<CVector*>(&v));
}

void PruneReferences_568(CEntity* e) { e->PruneReferences(); }  // 0x568d80

struct RwObject;
CAnimBlendAssociation* BlendAnimation_b_627(RwObject* clump, int group, int id, float delta) { return CAnimManager::BlendAnimation(clump, group, id, delta); }  // 0x4de870

int FindVoiceType(const char* name);
int FindVoiceType_4eeb20(const char* name) { return FindVoiceType(name); }  // 0x4eeb20

void RequestModel_408b00(int id, int flags);
void RequestModel_408b00_b(int id, int flags) { RequestModel_408b00(id, flags); }  // 0x408b00

class CEventHandlerAlias { public: void HandleEvent(CEvent* e, CTask* task); };
void CEventHandlerAlias::HandleEvent(CEvent* e, CTask* task) { ((CEventHandler*)this)->HandleEvent(e, task); }  // 0x4cd450
