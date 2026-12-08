// units.txt row 0x840ca0-0x841eb0 (exe bring-up): SSE maths routines between the libraries (RW's
// SSE transform variants, installed as function pointers at engine start). Hand-written SSE in the
// original; these are behavioural C versions (same operation order per component).

// points: out[i] = m * in[i] (right +0, up +0x10, at +0x20, pos +0x30)
// 0x841c70
float* SseTransformPoints_841c70(float* out, const float* in, int n, const float* m) {
    float* o = out;
    do {
        float x = in[0], y = in[1], z = in[2];
        in += 3;
        o[0] = (x * m[0] + m[12]) + (z * m[8] + y * m[4]);
        o[1] = (x * m[1] + m[13]) + (z * m[9] + y * m[5]);
        o[2] = (x * m[2] + m[14]) + (z * m[10] + y * m[6]);
        o += 3;
    } while (--n);
    return out;
}

// vectors, rotation only: out[i] = m * in[i]
// 0x841d10
float* SseTransformVectors_841d10(float* out, const float* in, int n, const float* m) {
    float* o = out;
    do {
        float x = in[0], y = in[1], z = in[2];
        in += 3;
        o[0] = z * m[8] + (y * m[4] + x * m[0]);
        o[1] = z * m[9] + (y * m[5] + x * m[1]);
        o[2] = z * m[10] + (y * m[6] + x * m[2]);
        o += 3;
    } while (--n);
    return out;
}

// one point: out = m * in
// 0x841da0
float* SseTransformPoint_841da0(float* out, const float* in, const float* m) {
    float x = in[0], y = in[1], z = in[2];
    out[0] = (z * m[8] + y * m[4]) + (x * m[0] + m[12]);
    out[1] = (z * m[9] + y * m[5]) + (x * m[1] + m[13]);
    out[2] = (z * m[10] + y * m[6]) + (x * m[2] + m[14]);
    return out;
}

// one vector, rotation only: out = m * in (V3dTransformVector variant)
// 0x841e30
float* SseTransformVector_841e30(float* out, const float* in, const float* m) {
    float x = in[0], y = in[1], z = in[2];
    out[0] = z * m[8] + (y * m[4] + x * m[0]);
    out[1] = z * m[9] + (y * m[5] + x * m[1]);
    out[2] = z * m[10] + (y * m[6] + x * m[2]);
    return out;
}
