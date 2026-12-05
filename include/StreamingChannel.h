#pragma once
// Streaming channels (2 x 0x98 at 0x95c650): model ids, buffer offsets (sectors), state (0 idle,
// 1 reading, 2 large file second half pending, 3 read error), a counter, read sector / size, retries
// and the error status. (name from the streaming code's own use: "channel")
struct CStreamingChannel {
    int modelIds[16]; // +0x0
    int offsets[16];  // +0x40
    int state;        // +0x80
    int counter;      // +0x84
    int sector;       // +0x88
    int size;         // +0x8c
    int retries;      // +0x90
    int status;       // +0x94
};
typedef char CStreamingChannel_size_check[sizeof(CStreamingChannel) == 0x98 || sizeof(void*) != 4 ? 1 : -1];
extern CStreamingChannel gChannels[2]; // 0x95c650
