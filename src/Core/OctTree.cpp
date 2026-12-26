// Boundary: COctTree and COctTreeBase (RTTI rows 0x8b20ac, 0x8b20b8): the colour octree that the clothes palette uses (g_c4ece4.FillPalette). Objmap medium. The two COctTreeBase methods at 0x5c04e0 and 0x5c05c0 were moved here from the cutscene unit (address-adjacent).
// 0x5bfb00-0x5c04d8: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include <stddef.h> // intptr_t
#include "Pool.h"
#include "OctTree.h"
// 0x89b770 target: ??__EgOctTreePool@@YAXXZ
// 0x89da40 target: ??__FgOctTreePool@@YAXXZ
COctTreePool gOctTreePool; // 0xc4ed38
int gInsertDepth; // 0xc4ed34 the depth of the insertion in progress
int gMergeMinColours; // 0xc4ed28 the smallest colour count of a merge candidate

// the octree node pool is gOctTreePool (OctTree.h; 0x28-byte slots whose objects get the COctTree vtable
// 0x8b20ac, see RemoveChildren); a second Flush instance of another pool type also frees its arrays with the
// scalar operator delete (see Pool.h).
struct PoolSlot_5c0050;

COctTreeBase* gMergeCandidate; // 0xc4ed2c
char g_c4ed30; // 0xc4ed30

// 0x5bfb40
int COctTree::NoOfChildren() {
    if (m_aChildrens[7] >= 0) {
        return (m_aChildrens[6] >= 0   ? (m_aChildrens[5] >= 0   ? (m_aChildrens[4] >= 0   ? (m_aChildrens[3] >= 0   ? (m_aChildrens[2] >= 0   ? (m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1 : m_aChildrens[0] >= 0 ? 1
                                                                                                                                                                                           : 0) +
                                                                                                                            1
                                                                                                    : m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1
                                                                                                    : m_aChildrens[0] >= 0 ? 1
                                                                                                                      : 0) +
                                                                                                       1
                                                                               : m_aChildrens[2] >= 0 ? (m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1 : m_aChildrens[0] >= 0 ? 1
                                                                                                                                                                      : 0) +
                                                                                                       1
                                                                               : m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1
                                                                               : m_aChildrens[0] >= 0 ? 1
                                                                                                 : 0) +
                                                                                  1
                                                          : m_aChildrens[3] >= 0 ? (m_aChildrens[2] >= 0   ? (m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1 : m_aChildrens[0] >= 0 ? 1
                                                                                                                                                                      : 0) +
                                                                                                       1
                                                                               : m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1
                                                                               : m_aChildrens[0] >= 0 ? 1
                                                                                                 : 0) +
                                                                                  1
                                                          : m_aChildrens[2] >= 0 ? (m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1 : m_aChildrens[0] >= 0 ? 1
                                                                                                                                                 : 0) +
                                                                                  1
                                                          : m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1
                                                          : m_aChildrens[0] >= 0 ? 1
                                                                            : 0) +
                                                             1
                                     : m_aChildrens[4] >= 0 ? (m_aChildrens[3] >= 0   ? (m_aChildrens[2] >= 0   ? (m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1 : m_aChildrens[0] >= 0 ? 1
                                                                                                                                                                      : 0) +
                                                                                                       1
                                                                               : m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1
                                                                               : m_aChildrens[0] >= 0 ? 1
                                                                                                 : 0) +
                                                                                  1
                                                          : m_aChildrens[2] >= 0 ? (m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1 : m_aChildrens[0] >= 0 ? 1
                                                                                                                                                 : 0) +
                                                                                  1
                                                          : m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1
                                                          : m_aChildrens[0] >= 0 ? 1
                                                                            : 0) +
                                                             1
                                     : m_aChildrens[3] >= 0 ? (m_aChildrens[2] >= 0   ? (m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1 : m_aChildrens[0] >= 0 ? 1
                                                                                                                                                 : 0) +
                                                                                  1
                                                          : m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1
                                                          : m_aChildrens[0] >= 0 ? 1
                                                                            : 0) +
                                                             1
                                     : m_aChildrens[2] >= 0 ? (m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1 : m_aChildrens[0] >= 0 ? 1
                                                                                                                            : 0) +
                                                             1
                                     : m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1
                                     : m_aChildrens[0] >= 0 ? 1
                                                       : 0) +
                                        1
                : m_aChildrens[5] >= 0 ? (m_aChildrens[4] >= 0   ? (m_aChildrens[3] >= 0   ? (m_aChildrens[2] >= 0   ? (m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1 : m_aChildrens[0] >= 0 ? 1
                                                                                                                                                                      : 0) +
                                                                                                       1
                                                                               : m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1
                                                                               : m_aChildrens[0] >= 0 ? 1
                                                                                                 : 0) +
                                                                                  1
                                                          : m_aChildrens[2] >= 0 ? (m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1 : m_aChildrens[0] >= 0 ? 1
                                                                                                                                                 : 0) +
                                                                                  1
                                                          : m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1
                                                          : m_aChildrens[0] >= 0 ? 1
                                                                            : 0) +
                                                             1
                                     : m_aChildrens[3] >= 0 ? (m_aChildrens[2] >= 0   ? (m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1 : m_aChildrens[0] >= 0 ? 1
                                                                                                                                                 : 0) +
                                                                                  1
                                                          : m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1
                                                          : m_aChildrens[0] >= 0 ? 1
                                                                            : 0) +
                                                             1
                                     : m_aChildrens[2] >= 0 ? (m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1 : m_aChildrens[0] >= 0 ? 1
                                                                                                                            : 0) +
                                                             1
                                     : m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1
                                     : m_aChildrens[0] >= 0 ? 1
                                                       : 0) +
                                        1
                : m_aChildrens[4] >= 0 ? (m_aChildrens[3] >= 0   ? (m_aChildrens[2] >= 0   ? (m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1 : m_aChildrens[0] >= 0 ? 1
                                                                                                                                                 : 0) +
                                                                                  1
                                                          : m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1
                                                          : m_aChildrens[0] >= 0 ? 1
                                                                            : 0) +
                                                             1
                                     : m_aChildrens[2] >= 0 ? (m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1 : m_aChildrens[0] >= 0 ? 1
                                                                                                                            : 0) +
                                                             1
                                     : m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1
                                     : m_aChildrens[0] >= 0 ? 1
                                                       : 0) +
                                        1
                : m_aChildrens[3] >= 0 ? (m_aChildrens[2] >= 0   ? (m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1 : m_aChildrens[0] >= 0 ? 1
                                                                                                                            : 0) +
                                                             1
                                     : m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1
                                     : m_aChildrens[0] >= 0 ? 1
                                                       : 0) +
                                        1
                : m_aChildrens[2] >= 0 ? (m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1 : m_aChildrens[0] >= 0 ? 1
                                                                                                       : 0) +
                                        1
                : m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1
                : m_aChildrens[0] >= 0 ? 1
                                  : 0) +
               1;
    }
    return m_aChildrens[6] >= 0   ? (m_aChildrens[5] >= 0   ? (m_aChildrens[4] >= 0   ? (m_aChildrens[3] >= 0   ? (m_aChildrens[2] >= 0   ? (m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1 : m_aChildrens[0] >= 0 ? 1
                                                                                                                                                                                      : 0) +
                                                                                                                       1
                                                                                               : m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1
                                                                                               : m_aChildrens[0] >= 0 ? 1
                                                                                                                 : 0) +
                                                                                                  1
                                                                          : m_aChildrens[2] >= 0 ? (m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1 : m_aChildrens[0] >= 0 ? 1
                                                                                                                                                                 : 0) +
                                                                                                  1
                                                                          : m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1
                                                                          : m_aChildrens[0] >= 0 ? 1
                                                                                            : 0) +
                                                                             1
                                                     : m_aChildrens[3] >= 0 ? (m_aChildrens[2] >= 0   ? (m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1 : m_aChildrens[0] >= 0 ? 1
                                                                                                                                                                 : 0) +
                                                                                                  1
                                                                          : m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1
                                                                          : m_aChildrens[0] >= 0 ? 1
                                                                                            : 0) +
                                                                             1
                                                     : m_aChildrens[2] >= 0 ? (m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1 : m_aChildrens[0] >= 0 ? 1
                                                                                                                                            : 0) +
                                                                             1
                                                     : m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1
                                                     : m_aChildrens[0] >= 0 ? 1
                                                                       : 0) +
                                                        1
                                : m_aChildrens[4] >= 0 ? (m_aChildrens[3] >= 0   ? (m_aChildrens[2] >= 0   ? (m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1 : m_aChildrens[0] >= 0 ? 1
                                                                                                                                                                 : 0) +
                                                                                                  1
                                                                          : m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1
                                                                          : m_aChildrens[0] >= 0 ? 1
                                                                                            : 0) +
                                                                             1
                                                     : m_aChildrens[2] >= 0 ? (m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1 : m_aChildrens[0] >= 0 ? 1
                                                                                                                                            : 0) +
                                                                             1
                                                     : m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1
                                                     : m_aChildrens[0] >= 0 ? 1
                                                                       : 0) +
                                                        1
                                : m_aChildrens[3] >= 0 ? (m_aChildrens[2] >= 0   ? (m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1 : m_aChildrens[0] >= 0 ? 1
                                                                                                                                            : 0) +
                                                                             1
                                                     : m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1
                                                     : m_aChildrens[0] >= 0 ? 1
                                                                       : 0) +
                                                        1
                                : m_aChildrens[2] >= 0 ? (m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1 : m_aChildrens[0] >= 0 ? 1
                                                                                                                       : 0) +
                                                        1
                                : m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1
                                : m_aChildrens[0] >= 0 ? 1
                                                  : 0) +
                                   1
           : m_aChildrens[5] >= 0 ? (m_aChildrens[4] >= 0   ? (m_aChildrens[3] >= 0   ? (m_aChildrens[2] >= 0   ? (m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1 : m_aChildrens[0] >= 0 ? 1
                                                                                                                                                                 : 0) +
                                                                                                  1
                                                                          : m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1
                                                                          : m_aChildrens[0] >= 0 ? 1
                                                                                            : 0) +
                                                                             1
                                                     : m_aChildrens[2] >= 0 ? (m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1 : m_aChildrens[0] >= 0 ? 1
                                                                                                                                            : 0) +
                                                                             1
                                                     : m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1
                                                     : m_aChildrens[0] >= 0 ? 1
                                                                       : 0) +
                                                        1
                                : m_aChildrens[3] >= 0 ? (m_aChildrens[2] >= 0   ? (m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1 : m_aChildrens[0] >= 0 ? 1
                                                                                                                                            : 0) +
                                                                             1
                                                     : m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1
                                                     : m_aChildrens[0] >= 0 ? 1
                                                                       : 0) +
                                                        1
                                : m_aChildrens[2] >= 0 ? (m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1 : m_aChildrens[0] >= 0 ? 1
                                                                                                                       : 0) +
                                                        1
                                : m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1
                                : m_aChildrens[0] >= 0 ? 1
                                                  : 0) +
                                   1
           : m_aChildrens[4] >= 0 ? (m_aChildrens[3] >= 0   ? (m_aChildrens[2] >= 0   ? (m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1 : m_aChildrens[0] >= 0 ? 1
                                                                                                                                            : 0) +
                                                                             1
                                                     : m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1
                                                     : m_aChildrens[0] >= 0 ? 1
                                                                       : 0) +
                                                        1
                                : m_aChildrens[2] >= 0 ? (m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1 : m_aChildrens[0] >= 0 ? 1
                                                                                                                       : 0) +
                                                        1
                                : m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1
                                : m_aChildrens[0] >= 0 ? 1
                                                  : 0) +
                                   1
           : m_aChildrens[3] >= 0 ? (m_aChildrens[2] >= 0   ? (m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1 : m_aChildrens[0] >= 0 ? 1
                                                                                                                       : 0) +
                                                        1
                                : m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1
                                : m_aChildrens[0] >= 0 ? 1
                                                  : 0) +
                                   1
           : m_aChildrens[2] >= 0 ? (m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1 : m_aChildrens[0] >= 0 ? 1
                                                                                                  : 0) +
                                   1
           : m_aChildrens[1] >= 0 ? (m_aChildrens[0] >= 0 ? 1 : 0) + 1
           : m_aChildrens[0] >= 0 ? 1
                             : 0;
}

// 0x5bfb90 target: ?SetCreating@?$ObjectPool@VCOctTree@@@@QAEX_N@Z
template void ObjectPool<COctTree>::SetCreating(bool v);

// 0x5bfbc0 target: ?Flush@?$ObjectPool@VCOctTree@@@@QAEXXZ
template void ObjectPool<COctTree>::Flush();

// 0x5bfc00 target: ?GetIndex@?$ObjectPool@VCOctTree@@@@QAEHPAVCOctTree@@@Z
template int ObjectPool<COctTree>::GetIndex(COctTree* p);

// 0x5bfc20 target: ?GetAt@?$ObjectPool@VCOctTree@@@@QAEPAVCOctTree@@H@Z
template COctTree* ObjectPool<COctTree>::GetAt(int i);

// 0x5bfc50 target: ?IsFreeAt@?$ObjectPool@VCOctTree@@@@QAE_NH@Z
template bool ObjectPool<COctTree>::IsFreeAt(int i);

// 0x5bfc70 target: ?GetId@?$ObjectPool@VCOctTree@@@@QAEHH@Z
template int ObjectPool<COctTree>::GetId(int i);

// 0x5bfc90 target: ?SetFreeAt@?$ObjectPool@VCOctTree@@@@QAEXH_N@Z
template void ObjectPool<COctTree>::SetFreeAt(int i, bool v);

// 0x5bfcc0 target: ?SetIdAt@?$ObjectPool@VCOctTree@@@@QAEXHE@Z
template void ObjectPool<COctTree>::SetIdAt(int i, unsigned char id);

// 0x5bfce0
void Func_5bfce0() { gOctTreePool.Flush(); }

// 0x5c0000
int COctTreeBase::Func_5c0000(int a0) {
    gInsertDepth = 0;
    m_nNumBranches = a0;
    m_bHasTransparentPixels = 0;
    return Func_5bfd30();
}

// 0x5c0050 target: ?Flush@?$ObjectPool@UPoolSlot_5c0050@@@@QAEXXZ
template void ObjectPool<PoolSlot_5c0050>::Flush();

// 0x5c0280
void COctTree::RemoveChildren() {
    short* psVar5 = m_aChildrens;
    int iVar4 = 8;
    do {
        short sVar2 = *psVar5;
        if (sVar2 >= 0) {
            delete gOctTreePool.GetAt(sVar2);
            *psVar5 = -1;
        }
        psVar5++;
        iVar4--;
    } while (iVar4 != 0);
}

// 0x5bfb00
COctTree::COctTree() {
    m_nLevel = 0;
    m_nRedComponent = 0;
    m_nGreenComponent = 0;
    m_nBlueComponent = 0;
    for (int i = 0; i < 8; i++)
        m_aChildrens[i] = -1;
    m_bLastStep = 0;
}

// 0x5c0300
COctTreeBase::COctTreeBase() {}

// 0x5c0160
COctTreeBase::~COctTreeBase() {}

// 0x5c04a0
bool COctTreeBase::InsertTree(int a0, int a1, int a2) {
    gInsertDepth = 0;
    if (COctTree::InsertTree(a0, a1, a2)) {
        m_nNumBranches--;
        return true;
    }
    return false;
}

// 0x5c0090 target: ?Init@?$ObjectPool@VCOctTree@@@@QAEXHPAVCOctTree@@PATPoolFlags@@@Z
template void ObjectPool<COctTree>::Init(int n, COctTree* objs, PoolFlags* fl);

// 0x5c00d0 target: ?New@?$ObjectPool@VCOctTree@@@@QAEPAVCOctTree@@XZ
template COctTree* ObjectPool<COctTree>::New();

// 0x5c0130 target: ?Delete@?$ObjectPool@VCOctTree@@@@QAEXPAVCOctTree@@@Z
template void ObjectPool<COctTree>::Delete(COctTree* p);

// 0x5c0180 target: ??3COctTree@@SAXPAX@Z
void COctTree::operator delete(void* p) { gOctTreePool.Delete((COctTree*)p); }

// 0x5c0230
COctTree* COctTree::Func_5c0230(unsigned char f) {
    this->~COctTree();
    if (f & 1)
        operator delete(this);
    return this;
}

// 0x5bfdb0
void COctTree::ReduceTree() {
    short sVar1;
    int iVar2;
    COctTree* node;
    short* psVar4;
    int local_c;
    int local_8;

    iVar2 = 0;
    local_8 = 0;
    if (this->m_bLastStep != '\x01') {
        gInsertDepth = gInsertDepth + 1;
        psVar4 = m_aChildrens;
        local_c = 8;
        do {
            sVar1 = *psVar4;
            if (sVar1 >= 0) {
                iVar2 = iVar2 + 1;
                node = gOctTreePool.GetAt(sVar1);
                node->ReduceTree(); // sic: a null node (a free slot) is dereferenced
                local_8 = local_8 + node->m_nLevel;
            }
            psVar4 = psVar4 + 1;
            local_c = local_c + -1;
        } while (local_c != 0);
        if ((iVar2 >= 2) && (local_8 < gMergeMinColours || (gMergeCandidate == 0))) {
            gMergeMinColours = local_8;
            gMergeCandidate = (COctTreeBase*)this;
        }
        gInsertDepth = gInsertDepth + -1;
    }
    return;
}

// 0x5c0020
void COctTreeBase::FillPalette(unsigned char* palette) {
    gInsertDepth = 0;
    if (m_bHasTransparentPixels) {
        palette[0] = 0; // entry 0 (RGBA) cleared for the transparent pixels; four byte stores give the zero register
        palette[1] = 0;
        palette[2] = 0;
        palette[3] = 0;
        gInsertDepth = 1;
    }
    COctTree::FillPalette(palette);
}

// 0x5bfd30
int COctTree::Func_5bfd30() {
    m_nLevel = 0;
    m_nRedComponent = 0;
    m_nGreenComponent = 0;
    m_nBlueComponent = 0;
    short* slot = m_aChildrens;
    for (int n = 8; n != 0; n--, slot++) {
        if (*slot < 0) {
            continue;
        }
        COctTree* child = gOctTreePool.GetAt(*slot);
        if (child == 0) {
            *slot = -1;
            continue;
        }
        child->~COctTree();
        gOctTreePool.Delete(child);
        *slot = -1;
    }
    m_bLastStep = 0;
    return m_aChildrens[0]; // sic: the original returns whatever eax holds here
}

// 0x5bfe60
void COctTree::FillPalette(unsigned char* palette) {
    unsigned char* a0 = palette;
    if (m_bLastStep == 1) {
        float f = (float)m_nRedComponent;
        if (m_nRedComponent < 0) f += 4294967296.0f;
        a0[gInsertDepth * 4] = (unsigned char)(int)(f / (float)m_nLevel);
        f = (float)m_nGreenComponent;
        if (m_nGreenComponent < 0) f += 4294967296.0f;
        a0[gInsertDepth * 4 + 1] = (unsigned char)(int)(f / (float)m_nLevel);
        f = (float)m_nBlueComponent;
        if (m_nBlueComponent < 0) f += 4294967296.0f;
        a0[gInsertDepth * 4 + 2] = (unsigned char)(int)(f / (float)m_nLevel);
        a0[gInsertDepth * 4 + 3] = 0x80;
        m_nLevel = gInsertDepth;
        gInsertDepth++;
        return;
    }
    short* psVar4 = m_aChildrens;
    for (int iVar5 = 8; iVar5 != 0; iVar5--, psVar4++) {
        short sVar1 = *psVar4;
        if (sVar1 >= 0) {
            COctTree* obj = gOctTreePool.GetAt(sVar1);
            obj->FillPalette(palette);
        }
    }
}

// 0x5c0350
bool COctTree::InsertTree(int p0, int p1, int p2) {
    unsigned char a0 = (unsigned char)p0, a1 = (unsigned char)p1, a2 = (unsigned char)p2;
    int cnt = gInsertDepth;
    int idx = (((int)((unsigned int)a2 << (cnt & 0x1f)) >> 7) & 1) + (((int)((unsigned int)a1 << (cnt & 0x1f)) >> 6) & 2) + (((int)((unsigned int)a0 << (cnt & 0x1f)) >> 5) & 4);
    gInsertDepth = cnt + 1;
    m_nRedComponent += a0;
    m_nGreenComponent += a1;
    m_nBlueComponent += a2;
    m_nLevel += 1;
    if (gInsertDepth == 8 || m_bLastStep == 1) {
        gInsertDepth = 0;
        m_bLastStep = 1;
        RemoveChildren();
        return m_nLevel == 1;
    }
    COctTree* obj;
    if (m_aChildrens[idx] < 0) {
        obj = new COctTree;
        if (obj == 0) {
            g_c4ed30 = 1;
            return false;
        }
        m_aChildrens[idx] = (short)gOctTreePool.GetIndex(obj);
    } else {
        obj = gOctTreePool.GetAt(m_aChildrens[idx]);
    }
    bool r = obj->InsertTree(a0, a1, a2);
    if (g_c4ed30 != 0 && obj->m_nLevel < 2) {
        obj->Func_5c0230(1);
        m_aChildrens[idx] = -1;
        return false;
    }
    return r;
}

// 0x5bff90
int COctTree::FindNearestColour(unsigned char a0, unsigned char a1, unsigned char a2) {
    COctTree* node = this;
    while (node->m_bLastStep == 0) {
        int i = ((a0 >> 5) & 4) + ((a1 >> 6) & 2) + (a2 >> 7);
        short child = node->m_aChildrens[i];
        node = gOctTreePool.GetAt(child);
        a0 += a0;
        a1 += a1;
        a2 <<= 1;
    }
    return node->m_nLevel;
}

// 0x5c01c0
void Func_5c01c0(char* p, int n) {
    int count = (unsigned int)n / 41; // 40 bytes of node and one flag byte per slot
    COctTree* nodes = (COctTree*)p;
    gOctTreePool.Init(count, nodes, (PoolFlags*)(nodes + count));
    gOctTreePool.SetCreating(true);
}

// count of the eight shorts (+0xa..+0x18) that are >= 0, less one, is the counter step
static int NonNeg8(const COctTreeBase* e) {
    return (e->m_aChildrens[0] >= 0) + (e->m_aChildrens[1] >= 0) + (e->m_aChildrens[2] >= 0) + (e->m_aChildrens[3] >= 0) + (e->m_aChildrens[4] >= 0) + (e->m_aChildrens[5] >= 0) + (e->m_aChildrens[6] >= 0) + (e->m_aChildrens[7] >= 0);
}

// 0x5c04e0
bool COctTreeBase::Func_5c04e0(int a0, int a1, int a2) {
    for (;;) {
        g_c4ed30 = 0;
        if (InsertTree(a0, a1, a2)) {
            if (m_nNumBranches <= 0) {
                gMergeCandidate = 0;
                ReduceTree();
                m_nNumBranches += gMergeCandidate->NoOfChildren() - 1;
                gMergeCandidate->m_bLastStep = 1;
                gMergeCandidate->RemoveChildren();
            }
            return true;
        }
        if (g_c4ed30 == 0)
            return false;
        gMergeCandidate = 0;
        ReduceTree();
        COctTreeBase* e = gMergeCandidate;
        m_nNumBranches += NonNeg8(e) - 1;
        e->m_bLastStep = 1;
        e->RemoveChildren();
        if (g_c4ed30 == 0)
            return false;
    }
}

// 0x5c05c0
void COctTreeBase::ReduceBranches(int a0) {
    if (m_bHasTransparentPixels != 0)
        a0++;
    while (m_nNumBranches < a0) {
        gMergeCandidate = 0;
        ReduceTree();
        COctTreeBase* e = gMergeCandidate;
        m_nNumBranches += NonNeg8(e) - 1;
        e->m_bLastStep = 1;
        e->RemoveChildren();
    }
}

