#pragma once
// Speed blur step (0x742390 reads the table at 0x94d2b8: a speed, then passes, shift and jitter).
struct CSpeedFxStep {
    float speed;
    int passes;
    int shift;
    int jitter;
};
