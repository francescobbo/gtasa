#pragma once
// One 16-byte cell of the 40 x 40 grid of the grid path search in unit_44a000.cpp (its local grid[0x28 * 0x28 * 0x10]): the row stride is
// 0x280 = 40 * 16, the cell's two coordinate bytes (+1, +2) run 0..0x26. Cells are chained into cost buckets
// (16 bytes each, indexed by cost: 0x456e00 moves a cell to a cheaper bucket's list).
// name from behaviour: a cell of a search grid.
struct SearchGridCell {
    char kind;   // +0 0 = open (0x456e00 does nothing for any other value)
    unsigned char x; // +1 0x457a40 path point x: origin[0] + x * step
    unsigned char y; // +2 0x457a40 path point y: origin[1] + y * step
    char pad3;
    short index; // +4 the bucket the cell sits in (0x7fff = in none)
    short pad6;
    SearchGridCell* next; // +8
    SearchGridCell* prev; // +0xc
};
typedef char SearchGridCell_size_check[sizeof(SearchGridCell) == 0x10 || sizeof(void*) != 4 ? 1 : -1];
