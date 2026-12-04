#pragma once
// Placeholder for objects that keep a list of the pointer slots referring to them (type unknown).
// 0x568cf0 walks the list at +0x24 ({next, slot} nodes), unlinks the node whose slot matches and
// returns it to a free list at 0xc07778; 0x568e60 takes a node from that free list and
// links the slot in. Names from that behaviour.
class CReferenced {
public:
    void RemoveReference(CReferenced** slot); // 0x568cf0
    void AddReference(CReferenced** slot);    // 0x568e60: links the slot in unless already listed
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x10];
    unsigned char field_10; // +0x10
    char pad_11[0x39b];
    unsigned int field_3ac; // +0x3ac
    char pad_3b0[0x6c];
    char *field_41c;      // +0x41c
};
