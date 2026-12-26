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
// member): on x86 the linker joins them (`tools/exe/second_names.txt`); here they forward to the one real definition.
#include "Entity.h"
#include "AnimManager.h"

#include "Vector.h"
float RwV3dLength(const CVector* v) { return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z); }  // 0x8222d0 (CVector overload)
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

void RequestModel(int id, int flags);
void RequestModelUnmerged(int id, int flags) { RequestModel(id, flags); }  // 0x408b00 (second name in PathFind.cpp)

float DotProductCall(const CVector& a, const CVector& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }  // 0x410150

CVector* MultiplyMatrixWithVector(CVector* out, CMatrix* m, CVector* v);  // 0x5b3320
CVector MultiplyMatrixVec(const CMatrix& m, const CVector& v) {
    CVector r;
    return *MultiplyMatrixWithVector(&r, const_cast<CMatrix*>(&m), const_cast<CVector*>(&v));
}

// 0x454110 by its script name (TheScripts.cpp): the same function as CPathFind::NodeCoors_454110
#include "PathFind.h"
CVector CPathFind::FindNodeCoorsForScript(int node, bool* ok) {
    CVector r;
    NodeCoors_454110(&r, node, ok);
    return r;
}
