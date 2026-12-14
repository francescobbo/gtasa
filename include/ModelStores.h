#pragma once
// The nine model info stores (count, then the array of the model infos of one class); the static
// initializers and the ForAll bodies are in Models/ModelInfoClasses.cpp. Include after the element classes' headers.
#define MODEL_STORE(Name, Slot, n)                 \
    struct Name {                                  \
        Name() { count = 0; }                      \
        int count;                                 \
        Slot items[n];                             \
        void ForAll(void (CBaseModelInfo::*fn)()); \
        void Init();                               \
        Slot* GetNextItem();                       \
        void SetItemsUsed(int num);                \
    };
MODEL_STORE(CAtomicStore_b260c8, CAtomicModelInfo, 14000)
MODEL_STORE(CDamageAtomicStore_b936d0, CDamageAtomicModelInfo, 70)
MODEL_STORE(CLodAtomicStore_b940ac, CLodAtomicModelInfo, 1)
MODEL_STORE(CTimeStore_b940d8, CTimeModelInfo, 169)
MODEL_STORE(CLodTimeStore_b2609c, CLodTimeModelInfo, 1)
MODEL_STORE(CWeaponStore_b958a0, CWeaponModelInfo, 51)
MODEL_STORE(CClumpStore_b960a0, CClumpModelInfo, 92)
MODEL_STORE(CVehicleStore_b96d98, CVehicleModelInfo, 212)
MODEL_STORE(CPedStore_bbf040, CPedModelInfo, 278)
#undef MODEL_STORE
