#pragma once
// One entry of the table at 0xbc5328 (gRestoreEntries in gta-reversed, name from gta-reversed): the address
// of a material's colour or texture word that 0x4d2750 overwrote for the vehicle's editable colours, and
// its old value, which 0x4d2780 writes back; the table ends with a null address.
struct tRestoreEntry {
    void* m_pAddress; // +0x0
    union {
        unsigned m_nValue; // +0x4 the word's old value when it was a colour
        float m_fValue;    // +0x4 ... or a surface property (0x4d2550 saves the ambient one)
        void* m_pValue;    // +0x4 ... or a texture pointer (the table keeps one 32-bit word; 0x4d2780 writes it back whole)
    };
};
typedef char tRestoreEntry_size_check[sizeof(tRestoreEntry) == 0x8 || sizeof(void*) != 4 ? 1 : -1];
