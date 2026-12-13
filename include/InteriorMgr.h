#pragma once
#include "List_4b0300.h"
#include "Rect.h"
#include "Vector.h"
#include "Interior.h"
#include "InteriorInfo.h"
#include "C2dEffectInterior.h"
class CEntity;
class CEntryExit;
class CPed;
// Names from gta-reversed (Interior/InteriorManager_c.h, InteriorGroup_c.h, InteriorEffectInfo_t.h).

// a candidate entity with up to 8 interior effects, sorted and culled by 0x5ae9d0 (0x50 bytes, arrays of 0x20 on the stack)
struct InteriorEffectInfo_t {
    CEntity* entity;          // +0x0 (gta-reversed Entity)
    int count;                // +0x4 NumFx
    C2dEffectInterior* points[8]; // +0x8 Effects
    int vals[8];              // +0x28 FxIds
    float minDist;            // +0x48 DistSq: nearest effect's squared 2d distance to the camera
    bool skip;                // +0x4c IsCulled
};
typedef char InteriorEffectInfo_t_size_check[sizeof(InteriorEffectInfo_t) == 0x50 || sizeof(void*) != 4 ? 1 : -1];

// one stealable object of InteriorManager_c (0x1c bytes, 32 at +0x43ac); name and fields from gta-reversed (InteriorObject),
// the offsets proved by the compares of 0x5ae260 and the store of 0x5ae330
struct InteriorObject {
    CEntity* entity;    // +0x0 compared by 0x5ae2f0 / 0x5ae330
    int modelId;        // +0x4 (0x5ae260's third argument)
    int interiorId;     // +0x8 (0x5ae260's second argument)
    CVector pos;        // +0xc compared with the three floats of 0x5ae260
    unsigned char wasStolen; // +0x18 stored by 0x5ae330 (the flag argument)
    char pad_19[3];
};
typedef char InteriorObject_size_check[sizeof(InteriorObject) == 0x1c || sizeof(void*) != 4 ? 1 : -1];

// The interiors of one entity (the building with the interior effects): nodes of m_InteriorGroupList (free ones in
// m_InteriorGroupPool), 0xbc bytes, 8 per manager. Proved against gta-reversed's layout: +0xd is the group id that
// 0x5aef60 compares with the effect's, +0xe selects the anim block "int_house" / "int_shop" / "int_office" (0x5aacd0), +0x10 the
// interiors, +0x38 the peds.
struct InteriorGroup_c {
    void Init(CEntity* entity, int id);                                                                                // 0x5aa1a0 id = the group id of the interior effect (see Update)
    void AddInterior(Interior_c* r);                                                                                  // 0x5aa200
    bool RemoveInterior(Interior_c* a0);                                                                                 // 0x5aa230
    Interior_c* GetRandomInterior();                                                                                        // 0x5aa280
    bool FindInteriorInfo(int id, InteriorInfo_t** outEntry, Interior_c** outObj);                                                           // 0x5aa340
    bool FindClosestInteriorInfo(int kind, float x, float y, float z, float radius, InteriorInfo_t** outEntry, Interior_c** outObj, float* outDist); // 0x5aa430
    CPed* GetPed(int i);                                                                                         // 0x5aa7c0 ids[i]
    CEntity* GetEntity();                                                                                            // 0x5aa800 entity
    CEntryExit* GetEntryExit();                                                                                      // 0x5aa810
    void Func_5aa7d0(CPed* a0);                                                                                        // 0x5aa7d0
    void Exit();                                                                                                // 0x5aae60
    void CalcIsVisible();                                                                                                // 0x5aadd0
    void Setup();                                                                                                // 0x5aaf50
    void Update();                                                                                                // 0x5ac5b0
    InteriorGroup_c();  // 0x5adf40 (builds m_pair; was CRec_5adf40)
    ~InteriorGroup_c(); // 0x5adf50
    int GetNumInteriorInfos(int kind);        // 0x5aa2f0 counts the table entries of the given type over the node's records
    void RemovePed(CPed* id);       // 0x5aaa50 drops id from ids
    __declspec(noinline) void ReferenceAnims();               // 0x5aacd0 requests the anim block of the node's kind
    bool ContainsInteriorType(unsigned int a); // 0x5aae20 a record whose first byte of the box is a
    void SetupOfficePeds();               // 0x5aa820
    void SetupShopPeds();               // 0x5aa840
    __declspec(noinline) void SetupPeds();               // 0x5ac560
    __declspec(noinline) void UpdatePeds();               // 0x5ac500
    void UpdateOfficePeds();               // 0x5aaab0
    void DereferenceAnims();               // 0x5aad60 releases the anim block (sic: the block index is uninitialised for other groups)
    bool ArePathsLoaded();                 // 0x5aafe0 the world box of the entity's collision, moved by its matrix, handed to CPathFind::ArePathsLoaded
    __declspec(noinline) void SetupPaths(); // 0x5ab1a0 (noinline: the original calls it from Update)
    void SetupHousePeds();                 // 0x5ac290
    // +0x0..0xb: the list node {prev, next, entity} (the 0x4b02c0 pair): Next() / Entity() read it
    InteriorGroup_c* Next() { return (InteriorGroup_c*)m_pair.next; }
    CEntity* Entity() { return m_pEntity; }
    CFxListItem m_pair;
    CEntity* m_pEntity;     // +0x8 the entity
    char m_id;            // +0xc (given to CPathFind by 0x5ab1a0 / 0x5aae60)
    char m_groupId;       // +0xd
    char m_groupType;     // +0xe 0 house, 1 shop, 2 office (gta-reversed eInteriorGroupType)
    char m_numInteriors;  // +0xf count of the interiors in m_interiors
    Interior_c* m_interiors[8]; // +0x10 (0 = free slot); AddInterior fills, RemoveInterior clears
    CEntryExit* m_EnEx;   // +0x30
    bool m_isVisible;     // +0x34
    bool m_lastIsVisible; // +0x35
    char m_numPeds;       // +0x36
    char pad_37;
    CPed* m_peds[16];           // +0x38 (Init clears 16 words from +0x38 ...) CPed*
    CPed* m_pedsToRemove[16];   // +0x78 (... and 16 from +0x78) CPed*
    unsigned char m_pathSetupComplete;  // +0xb8
    unsigned char m_updatePeds;  // +0xb9
    unsigned char m_animBlockReferenced;  // +0xba
    char pad_bb;
};
typedef char InteriorGroup_c_size_check[sizeof(InteriorGroup_c) == 0xbc || sizeof(void*) != 4 ? 1 : -1]; // 0x5ae470 allocates 0xbc-byte nodes

class CPed;
// InteriorManager_c (gta-reversed name and layout; field and method names from there where the behaviour agrees):
// the one object at 0xc3c788 (g_interiorMan there). Its parts are listed at the member offsets below; the static
// destructor 0x5ae530 and constructor 0x5ae470 build the lists.
class InteriorManager_c {
public:
    bool Init();                                                                     // 0x5de7d0  (from GameStartup.cpp)
    bool GetBoundingBox(CEntity* e, CVector* corners);                                         // 0x5adff0  (from Entity/Ped/PedObstacleRouting.cpp)
    bool AreAnimsLoaded(int a);                                                                // 0x5ae050
    InteriorManager_c();                                                                    // 0x5ae470
    ~InteriorManager_c();                                                                   // 0x5ae530
    void Func_5adfc0(char v);                                                               // 0x5adfc0 sets +0x4750
    void Func_5adfd0(char v);                                                               // 0x5adfd0 sets +0x4751
    void ActivatePeds(char v);                                                               // 0x5adfe0 sets +0x4752
    void Exit();                                                                     // 0x5adf70
    void SetEntryExitPtr(CEntryExit* exit);                                                     // 0x5ae0e0
    InteriorGroup_c* GetPedsInteriorGroup(CPed* id);                                                      // 0x5ae1b0
    bool IsGroupActive(int id);                                                               // 0x5ae1f0
    bool HasInteriorHadStealDataSetup(Interior_c* p);                                                              // 0x5ae220
    int FindStealableObjectIdAt(int param_2, int param_3, float param_4, float param_5, float param_6); // 0x5ae260
    int FindStealableObjectId(CEntity* param_2);                                                           // 0x5ae2f0
    void SetStealableObjectStolen(CEntity* param_2, unsigned char param_3);                                   // 0x5ae330
    // 0x5ae380 ret 4: the argument is a pointer (passed on to 0x5a6860 as the point), the result an entry pointer (pointer-sized: eax from [node+0x10+i*4])
    Interior_c* GetVectorsInterior(CVector* p);      // 0x5ae380
    // 0x5ae3e0 stdcall, the second argument is unused (the original takes it, gta-reversed's declaration has it too)
    static void __stdcall AddSameGroupEffectInfos(InteriorEffectInfo_t* e, int);
    // 0x5ae680 ret 8, this unused: is a point of the effect's entity (its collision box moved by its matrix) inside the camera's or a player's box
    bool IsInteriorEffectVisible(C2dEffectInterior* effect, CEntity* entity);
    void ReturnInteriorToPool(CListLink* node); // 0x5ae460
    // 0x5ae5d0 ret 4: the argument is an object (ped) with 0x404b30 (its position) called on it; compared against the node's ids
    Interior_c* GetPedsInterior(CPed* ped);                            // 0x5ae5d0
    void PruneVisibleEffects(InteriorEffectInfo_t* e, int n, int max, float radius); // 0x5ae9d0
    int GetVisibleEffects(InteriorEffectInfo_t* e, int max);                       // 0x5aedc0
    bool Update();                                               // 0x5aef60
    // layout from the accesses of its methods and the constructor 0x5ae470 (size 0x4758)
    Interior_c m_Interiors[8];    // +0x0
    CList m_InteriorPool; // +0x3ca0
    InteriorGroup_c m_InteriorGroups[8]; // +0x3cac (the pool of the nodes; was CRec_5adf40, the same 0xbc-byte record)
    CList m_InteriorGroupList; // +0x428c
    CList m_InteriorGroupPool; // +0x4298
    int m_InteriorCount;          // +0x42a4
    int field_42a8[0x40]; // +0x42a8 the ids (m_InteriorCount of them are read by 0x5ae220)
    int m_ObjectCount; // +0x43a8
    InteriorObject m_Objects[32]; // +0x43ac the stealable objects (m_ObjectCount of them; 0x5ae260 / 0x5ae2f0 / 0x5ae330)
    // +0x472c..+0x473b: 16 flag bytes (the former global gPedFlags: 0x5aae60 clears them, 0x5ac290 tests them);
    // the four 0x1010101 stores (InteriorManager.cpp Update, FurnitureMgr.cpp init) are words of the same bytes
    union {
        char m_PedFlags[16];
        struct {
            int field_472c; // +0x472c
            int field_4730; // +0x4730
            int field_4734; // +0x4734
            int field_4738; // +0x4738
        };
    };
    CEntryExit* m_EnEx; // +0x473c
    CRect m_EnExRect;   // +0x4740 starts empty (1e6, 1e6, -1e6, -1e6)
    // +0x4750: two flag bytes (0x5adfc0, 0x5adfd0 store chars); 0x5de7d0 stores both at once as 0x100
    union {
        short field_4750; // +0x4750
        struct {
            char m_IsFrozen; // +0x4750
            char m_IsActive; // +0x4751
        };
    };
    char m_ArePedsEnabled; // +0x4752 (0x5adfe0)
    char pad_4753[0x1];
    int m_TimeLastPickupsGenerated; // +0x4754 time of the last update (0xc0fd74)
};
typedef char InteriorManager_c_size_check[sizeof(InteriorManager_c) == 0x4758 || sizeof(void*) != 4 ? 1 : -1];
extern InteriorManager_c g_interiorMan; // 0xc3c788 (name from gta-reversed)
