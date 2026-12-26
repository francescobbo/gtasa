#pragma once

// The route that script commands 0x5d6 / 0x5d7 build. It has CPointRoute's layout, but no constructor: the
// original has no startup initializer for it.
struct CPointRouteData {
    int count;
    float points[8][3];
};
extern CPointRouteData gRoute_ca64a0_s0; // 0xca64a0
