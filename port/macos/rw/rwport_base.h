// macOS port: the game's RenderWare object types as librw objects (port/macos/README.md, phase 4).
//
// Each RW object struct in include/ (RpAtomic, RwFrame, ...) is, under GTA_PORT, a struct derived from the librw
// class (rw::Atomic, rw::Frame, ...) with no data of its own: a pointer from librw is the game's pointer. The fields
// the game reads keep their RW 3.6 names as __declspec(property) members mapped onto librw's fields; fields librw does
// not have live in a port plugin on the object (PortAtomicExt below). Value types with librw's layout (RwMatrix,
// RwV2d, RwRGBA, RwLLLink, RpMesh, ...) stay the game's own structs, checked against librw here and in each header.
#pragma once
// librw's core only: its platform headers (d3d/, gl/, ps2/) clash with the compat d3d9.h the game includes.
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "src/rwbase.h"
#include "src/rwerror.h"
#include "src/rwplg.h"
#include "src/rwrender.h"
#include "src/rwengine.h"
#include "src/rwpipeline.h"
#include "src/rwobjects.h"
#include "src/rwanim.h"
#include "src/rwplugins.h"
#include "src/rwuserdata.h"
#include "src/rwcharset.h"

#include <cstddef>
#include <cstdint>

// RW SDK value types the game uses but include/ only forward-declares (rwplcore.h)
struct RwRGBAReal {
    float red, green, blue, alpha;
};

// A property `name` of game type `T` over the librw lvalue `expr` (same layout, so the reference is reinterpreted).
#define RWP_FIELD(T, name, expr)                                                         \
    typedef T _t_##name;                                                                 \
    _t_##name& _get_##name() const { return *(_t_##name*)(&(expr)); }                    \
    void _put_##name(const _t_##name& v) { *(_t_##name*)(&(expr)) = v; }                 \
    __declspec(property(get = _get_##name, put = _put_##name)) _t_##name& name

// A property of game type `T` over a librw field of another width or signedness, converted on each access.
#define RWP_VALUE(T, name, expr)                                                         \
    T _get_##name() const { return (T)(expr); }                                          \
    void _put_##name(T v) { (expr) = v; }                                                \
    __declspec(property(get = _get_##name, put = _put_##name)) T name

// Same for an array field (T is the element type, N the count).
// (a reference to the array: a property declared with an array type would be an indexed property)
#define RWP_ARRAY(T, N, name, expr)                                                      \
    typedef T _arr_##name[N];                                                            \
    _arr_##name& _get_##name() const { return *(_arr_##name*)(&(expr)); }                \
    __declspec(property(get = _get_##name)) _arr_##name& name

// rwLLLinkGetData for a link that is a property: the librw member's offset, as `Type::_off_<entry>`.
#define RWP_LINK_OFFSET(entry, librwType, librwMember) \
    static constexpr size_t _off_##entry() { return offsetof(librwType, librwMember); }

// Fields of RW 3.6 objects that librw does not have; registered as plugins by the port's RW start-up (phase 4 step 3).
struct PortAtomicExt {
    uint32_t interpolatorFlags;  // RpAtomic +0x4c: RW 3.6 RpInterpolator flags (librw has no morph interpolation)
    uint16_t field_12;           // RpAtomic +0x12: read by 0x56a9b0, not identified
};
extern "C" int32_t gPortAtomicExtOffset;
#define PORT_ATOMIC_EXT(a) (*(PortAtomicExt*)((uint8_t*)(a) + gPortAtomicExtOffset))
struct PortMaterialExt {
    void* pipelineSlot;  // RpMaterial +0x8: RW's pipeline pointer, which the game's own pipelines use as data (tag colour)
};
extern "C" int32_t gPortMaterialExtOffset;
#define PORT_MATERIAL_EXT(m) (*(PortMaterialExt*)((uint8_t*)(m) + gPortMaterialExtOffset))

// A field the port cannot answer yet: reading it stops the game with the reason.
#define RWP_TODO_FIELD(T, name, why)                                                     \
    T _get_##name() const { GTA_PORT_TODO(why); }                                        \
    void _put_##name(T) { GTA_PORT_TODO(why); }                                          \
    __declspec(property(get = _get_##name, put = _put_##name)) T name

// The value types the game declares itself must have librw's layout (pointers are passed through casts).
#define RWP_SAME_LAYOUT(Game, Librw) \
    static_assert(sizeof(Game) == sizeof(Librw) && alignof(Game) == alignof(Librw), #Game " != " #Librw)
#define RWP_SAME_OFFSET(Game, gf, Librw, lf) \
    static_assert(offsetof(Game, gf) == offsetof(Librw, lf), #Game "::" #gf " != " #Librw "::" #lf)
