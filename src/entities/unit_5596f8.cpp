// units.txt row 0x5596f8-0x5601a0 (exe bring-up). Matrix link list and simple transforms.
// Placeholder names wherever no evidence names them; fields by offset.

// Matrix links (0x54): matrix +0 (0x48 bytes, translation at +0x30), owner +0x48, prev +0x4c,
// next +0x50. The list object (0xc01600): used +0x0/+0x54, keep +0xa8/+0xfc, free +0x150/+0x1a4.
struct CMatrixLink_559 {
    float m[18];
    void* owner;
    CMatrixLink_559* prev;
    CMatrixLink_559* next;
};
struct CMatrixLinkList_559 {
    CMatrixLink_559* AddToList();
    CMatrixLink_559 usedHead, usedTail, keepHead, keepTail, freeHead, freeTail;
    CMatrixLink_559* links;
};

// moves the first free link to the front of the keep list (0 when none is free)
// 0x55f850
CMatrixLink_559* CMatrixLinkList_559::AddToList() {
    CMatrixLink_559* l = freeHead.next;
    if (l == &freeTail)
        return 0;
    l->next->prev = l->prev;
    l->prev->next = l->next;
    l->next = keepHead.next;
    keepHead.next->prev = l;
    l->prev = &keepHead;
    keepHead.next = l;
    return l;
}

struct CMatrix_559 {
    void SetTranslate(float x, float y, float z); // 0x5b1390
    void SetRotateZOnly(float heading);           // 0x5b1f00
};
struct CSimpleTransform_559 {
    void UpdateMatrix(CMatrix_559* m);
    float x, y, z, heading;
};
// 0x5600f0
void CSimpleTransform_559::UpdateMatrix(CMatrix_559* m) {
    m->SetTranslate(x, y, z);
    m->SetRotateZOnly(heading);
}

#include <math.h>
// point v transformed by a simple transform (rotation about z by heading, then translation)
// 0x55fe30
void TransformSimple_55fe30(float* out, const float* t, const float* v) {
    float c = cosf(t[3]), s = sinf(t[3]);
    out[0] = t[0] + (c * v[0] - s * v[1]);
    out[1] = c * v[1] + v[0] * s + t[1];
    out[2] = t[2] + v[2];
}

void RwMatrixUpdate_560(float* m); // 0x8260c0
struct CSimpleTransform2_560 {
    void UpdateRwMatrix(float* rw);
    float x, y, z, heading;
};
// rotation about z by heading plus the position, into the rw matrix
// 0x560070
void CSimpleTransform2_560::UpdateRwMatrix(float* rw) {
    float c = cosf(heading);
    float s = sinf(heading);
    rw[0] = c;
    rw[1] = s;
    rw[2] = 0.0f;
    rw[4] = -s;
    rw[5] = c;
    rw[6] = 0.0f;
    rw[8] = 0.0f;
    rw[9] = 0.0f;
    rw[10] = 1.0f;
    rw[12] = x;
    rw[13] = y;
    rw[14] = z;
    RwMatrixUpdate_560(rw);
}
