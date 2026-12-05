#pragma once
// CSprite2d: one RenderWare texture pointer (+0x0). The name and the Delete body (destroy the texture, clear
// the pointer) follow gta-reversed's CSprite2d by behaviour only; the address 0x757d70 is also the
// destructor of CStatic_756970 in StaticObjects.h (the same 4-byte sprite type). Copies (not replaced yet):
// CSprite2d_469, CSprite2d_46d (derives CStatic_756970), CSprite2d_59f.
class CSprite2d {
public:
    void* m_pTexture; // +0x0 RwTexture*
    void Delete();    // 0x757d70
    void Func_7569f0(const char* name, const char* mask); // 0x7569f0 (loads the texture + mask by name; unit_5d7270.cpp)
    void DeleteTexture();                                 // 0x756980 destroys the texture and clears the pointer (unit_753ae0.cpp)
    void Func_7569b0(const char* name);                   // 0x7569b0 loads the texture by name (unit_753ae0.cpp)
    void* SetAddressing(int mode);                        // 0x756a60 (unit_753ae0.cpp)
    void* SetAddressingUV(int u, int v);                  // 0x756a20 (unit_753ae0.cpp)
    // drawing (src/Sprite2d.cpp; CRect / CRGBA_72f340 are forward declared, include Rect.h / Rgba_72f340.h to call)
    void Draw(float x, float y, float width, float height, const struct CRGBA_72f340& colour); // 0x757e60
    void Func_757ee0(const struct CRect& rc, const CRGBA_72f340& c);                            // 0x757ee0
    void Func_7580c0(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4,
                     const CRGBA_72f340& c); // 0x7580c0
    void Func_757f40(const CRect& rc, const CRGBA_72f340& c); // 0x757f40
    void Func_758050(const CRect& rc, const CRGBA_72f340& bl, const CRGBA_72f340& br,
                     const CRGBA_72f340& tl, const CRGBA_72f340& tr); // 0x758050
    void Func_757fb0(int p0, CRGBA_72f340 c, float x1, float y1, float x2, float y2,
                     float x3, float y3, float x4, float y4); // 0x757fb0
};
typedef char CSprite2d_size_check[sizeof(CSprite2d) == 0x4 || sizeof(void*) != 4 ? 1 : -1];
