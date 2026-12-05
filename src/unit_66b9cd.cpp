// Unit 0x66b9cd–0x66ba00: reconstructed game code.

extern float gDraft_8a2478; // 0x8a2478

// 0x66b9d0
void ShuffleAnimFinished(unsigned int param_1, int param_2) {
    if (*(int*)(param_2 + 0xc) != 0) {
        *(unsigned int*)(*(int*)(param_2 + 0xc) + 0x1c) = -1e+03f;
    }
    *(unsigned char*)(param_2 + 8) = 1;
    *(unsigned int*)(param_2 + 0xc) = 0;
    return;
}
