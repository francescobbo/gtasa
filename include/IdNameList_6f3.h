#pragma once
// 15 (id, name) pairs and their count (object at 0xca8978; the count is 0xca8a68, cleared by 0x6f45e0).
// Used by the script commands that name a car generator's plate (TheScripts.cpp) and by unit_6f3e47.cpp.
class CIdNameList_6f3 {
public:
    struct Entry {
        int id;
        char name[12];
    };
    int Find(int id, char* out);
    void Add(int id, const char* name); // 0x6f4000
    Entry entries[15];                  // +0x0
    int count;                          // +0xf0
    void Func_6f4040(int param_2);      // 0x6f4040: remove entry param_2 (last entry moves into its slot)
};
extern CIdNameList_6f3 gRecs_ca8978; // 0xca8978
