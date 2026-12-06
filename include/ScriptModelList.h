#pragma once
struct CRunningScript;
// The models the running scripts keep loaded, object gScriptModels at 0xabff18: 75 entries of 0xc bytes
// (model, owner, id; id 0 = free slot, model -1 when emptied). Name inferred from behaviour (no RTTI, no string);
// the owner field takes the address of the CRunningScript that asked for the model.
class CScriptModelList {
public:
    struct Entry {
        int model; // +0x0
        int a;     // +0x4 the owner: (intptr_t) of the script
        short id;  // +0x8
        char pad_a[0x2];
    };
    void Init();                           // 0x475c80 empty list: every entry model -1, id 0
    void Add(int model, int id, CRunningScript* a);    // 0x475cb0
    bool Remove(int model, int id, CRunningScript* a); // 0x475d10 clears the entry; true when no other owner holds (model, id)
    bool Has(int model, int id);           // 0x475e10

    Entry entries[75]; // +0x0
};
typedef char CScriptModelList_size_check[sizeof(CScriptModelList) == 0x384 || sizeof(void*) != 4 ? 1 : -1];

extern CScriptModelList gScriptModels; // 0xabff18
