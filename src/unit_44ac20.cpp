// Unit around 0x44ac20. is byte +0x4d of entry i (216-byte records at 0x9e3ac0) zero?
// Note: `return f == 0;` does NOT match (MSVC emits xor/cmp reg); if/return does.
struct CEntry216 {
    char pad[0x4d];
    unsigned char field4d;
    char pad2[0xd8 - 0x4e];
};
extern CEntry216 g_entries216[];
// 0x44ac20
bool IsField4dZero(short i) {
    if (g_entries216[i].field4d)
        return false;
    return true;
}
