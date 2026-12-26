#include <string.h>
#include "Maths.h"
#include "NodeNamePlugin.h"
#include "Pool.h"
#include "Vector.h"
#include "Box.h"
#include "EntryInfoNode.h"
#include "EntryInfoList.h"
#include "ColModel.h"
#include "ColData.h"
#include "ColBox.h"
#include "ColTriangle.h"
#include "ColSphere.h"
#include "CompressedVector.h"
#include "tColFileHeader234.h"
#include "tColFileSphere.h"
#include "BaseModelInfo.h"
#include "VehicleModelInfo.h"
#include "CDamageAtomicModelInfo.h"
#include "CarGenerator.h"
#include "FileCarGenerator.h"
#include <stdio.h>
#include "DataGlobalsC.h"
#include "CShortPosRecord.h"
#include "CBoxHolder.h"
#include "rw_api.h"
#include "RpAtomic.h"
#include "ClumpStream.h"
#include "FileIO.h"
#include "VisibilityPlugins.h"
#include "CollisionPlugin.h"
#include "VehicleTextures.h"

// Boundary: CEntryInfoNode pool (ObjectPool<CEntryInfoNode>, 0x546d40-0x546e30) and its operator new/delete (0x546e60-0x546e70); CEntryInfoList::Flush (0x546eb0) is the list's use of the pool (one run of Models/ModelFileLoad.cpp).
// 0x546ce4-0x5479b0: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
// ---- merged from the exe bring-up (build/exe/pending) ----
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies).
// ---- bulk pass

// 0x546dd0 target: ?New@?$ObjectPool@VCEntryInfoNode@@@@QAEPAVCEntryInfoNode@@XZ
ObjectPool<CEntryInfoNode>* gEntryInfoPool_546; // 0xc018a4
// 0x546d00
void CEntryInfoNode::RemoveFromList(CEntryInfoNode** head) {
    if (*head == this)
        *head = next;
    if (prev)
        prev->next = next;
    if (next)
        next->prev = prev;
}

// the pool members, out of line (explicit instantiation of ObjectPool<CEntryInfoNode> below)
// 0x546d40 target: ?IsFreeAt@?$ObjectPool@VCEntryInfoNode@@@@QAE_NH@Z
// 0x546d60 target: ?GetId@?$ObjectPool@VCEntryInfoNode@@@@QAEHH@Z
// 0x546d80 target: ?SetFreeAt@?$ObjectPool@VCEntryInfoNode@@@@QAEXH_N@Z
// 0x546db0 target: ?SetIdAt@?$ObjectPool@VCEntryInfoNode@@@@QAEXHE@Z

// the entry info node pool (0x14-byte slots, pool pointer 0xc018a4)
template struct ObjectPool<CEntryInfoNode>;

// 0x546e30 target: ?Delete@?$ObjectPool@VCEntryInfoNode@@@@QAEXPAVCEntryInfoNode@@@Z

// a vector * 128 as three shorts
// 0x546f20
void CompressVector_546f20(short* out, const CVector* v) {
    out[0] = (short)(v->x * 128.0);
    out[1] = (short)(v->y * 128.0);
    out[2] = (short)(v->z * 128.0);
}

// 0x546e60
CEntryInfoNode* EntryInfoNodeNew(unsigned size) { return gEntryInfoPool_546->New(); } // operator new of the entry info nodes

// the node back to the pool (operator delete)
// 0x546e70
void EntryInfoNodeDelete(CEntryInfoNode* p) { gEntryInfoPool_546->Delete(p); }

// the entry info list (+0x0 first node; node +0xc prev, +0x10 next): every node freed
// 0x546eb0
void CEntryInfoList::Flush() {
    CEntryInfoNode* n = first;
    while (n) {
        CEntryInfoNode* old = n;
        n = n->next;
        old->RemoveFromList(&first);
        delete old;
    }
}
