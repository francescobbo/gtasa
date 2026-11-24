#pragma once
// Placeholder for objects that keep a list of the pointer slots referring to them (type unknown).
// 0x568cf0 walks the list at +0x24 ({next, slot} nodes), unlinks the node whose slot matches and
// returns it to a free list at 0xc07778; 0x568e60 takes a node from that free list and
// links the slot in. Names from that behaviour.
class CReferenced {
public:
    void RemoveReference(CReferenced** slot); // 0x568cf0
    void AddReference(CReferenced** slot);    // 0x568e60: links the slot in unless already listed
};
