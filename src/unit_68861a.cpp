// units.txt row 0x68861a-0x688710: unit_68861a (class not identified; nothing here proves it). Placeholders for all names.

float LimitAngle(float a);                                                        // 0x54ca40
float GetRadianAngleBetweenPoints_54cae0(float x1, float y1, float x2, float y2); // 0x54cae0

struct Unk_688620_Vec {
    float x, y, z;
};
struct Unk_688620_Q {
    Unk_688620_Vec field_0;
    char pad_c[4];
    Unk_688620_Vec field_10;
};
struct Unk_688620_P {
    char pad_0[0x14];
    Unk_688620_Q* field_14;
};
struct Unk_688620_Self {
    char pad_0[0x10];
    Unk_688620_P* field_10;
    int field_14; // mode 0..5 selects the sign and source of the vector below
    float Func_688620(int);
};

// 0x688620
float Unk_688620_Self::Func_688620(int) {
    Unk_688620_Q* q = field_10->field_14;
    Unk_688620_Vec l = q->field_10;
    Unk_688620_Vec a = q->field_0;
    if (field_14 == 0 || field_14 == 2) {
        l = a;
    } else if (field_14 == 1 || field_14 == 3) {
        l.x = -a.x;
        l.y = -a.y;
        l.z = -a.z;
    } else if (field_14 == 4) {
        l = q->field_10;
    } else if (field_14 == 5) {
        l.x = -l.x;
        l.y = -l.y;
        l.z = -l.z;
    }
    float angle = GetRadianAngleBetweenPoints_54cae0(l.x, l.y, 0.0f, 0.0f);
    return LimitAngle(angle);
}
