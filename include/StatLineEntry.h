#pragma once
// One line of the statistics screen tables at 0x940200..0x940768 (eight categories, each ended by id 0xff9d);
// 0x571120 walks a table and builds the STATnnn text id of the line. Name inferred from that behaviour.
struct CStatLineEntry {
    unsigned short id;
    unsigned char type;
    unsigned char alwaysShow;
    unsigned char special;
    unsigned char pad;
};
