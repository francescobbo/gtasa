#pragma once

struct CVehicleFlags4a8_70d {
    unsigned char : 5;
    unsigned char field_5 : 2; // bits 5 and 6
    unsigned char : 1;
};
typedef char CVehicleFlags4a8_70d_size_check[sizeof(CVehicleFlags4a8_70d) == 1 || sizeof(void*) != 4 ? 1 : -1];
