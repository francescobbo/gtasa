#pragma once
// One chunk header of a .GXT text file (TEXT\<language>.GXT): a 4-character tag (TABL, TKEY, TDAT), then the
// size of the chunk's data. On disk, so integers and characters only; read one byte at a time (CText::Load).
union GxtChunkHeader {
    char bytes[8];
    struct {
        char tag[4];
        unsigned size;
    };
};
typedef char GxtChunkHeader_size_check[sizeof(GxtChunkHeader) == 8 ? 1 : -1];
