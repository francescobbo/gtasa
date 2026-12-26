; V3d transforms through a matrix (x87)
; RenderWare 3.6 hand-written assembly, original 0x89f000-0x89f1c2 in the PE section _rwcseg.
; Reconstructed from the machine code; assembles to the same bytes with MASM 6.15.8803 (./ml6).
; Names describe behaviour (no symbols or strings in the exe name these routines). The macro is
; our guess at the source form: the four routines are one body with and without the loop and
; the translation. See GTA.md.
;
; Matrix layout (RwMatrix, 16 floats): right +0, up +10h, at +20h, pos +30h; +0Ch, +1Ch, +2Ch
; and +3Ch are not read.
;
; All four, in C (cdecl; every register is preserved except eax):
;
;   for (i = 0; i < n; i++) {                    // n = 1 for the single forms
;       float x = in[i].x, y = in[i].y, z = in[i].z;
;       out[i].x = x*m->right.x + y*m->up.x + z*m->at.x   [+ m->pos.x];
;       out[i].y = x*m->right.y + y*m->up.y + z*m->at.y   [+ m->pos.y];
;       out[i].z = x*m->right.z + y*m->up.z + z*m->at.z   [+ m->pos.z];
;   }
;   return in;      // sic: eax = the second argument, not `out`
;
; The points forms add m->pos, the vectors forms do not. The count is not tested before the
; first pass: n = 0 runs 2^32 times (sic). out may be the same array as in.
;
; Callers: none direct. The D3D9 driver's system function (0x82a7c0, itself stored at 0x959ddc)
; passes the four addresses to 0x821e00 (at 0x82b1db-0x82b1ef), which stores them as the V3d
; transform functions. It does so only when the SSE flag 0xd23be4 is 0; with SSE it installs
; the routines at 0x8418a0- or 0x841c70- in their place.

        .386
        .model  flat

; st(0..2) = out.x, out.y, out.z accumulators while one input component is on top
V3DBODY MACRO translate
        fld     dword ptr [eax]         ; x
        fld     dword ptr [ebx]
        fmul    st(0), st(1)            ; x * right.x
        fld     dword ptr [ebx+4]
        fmul    st(0), st(2)            ; x * right.y
        fld     dword ptr [ebx+8]
        fmulp   st(3), st(0)            ; x * right.z (takes the place of x)
        fld     dword ptr [eax+4]       ; y
        fld     dword ptr [ebx+10h]
        fmul    st(0), st(1)
        faddp   st(3), st(0)            ; + y * up.x
        fld     dword ptr [ebx+14h]
        fmul    st(0), st(1)
        faddp   st(2), st(0)            ; + y * up.y
        fld     dword ptr [ebx+18h]
        fmulp   st(1), st(0)
        faddp   st(3), st(0)            ; + y * up.z
        fld     dword ptr [eax+8]       ; z
        fld     dword ptr [ebx+20h]
        fmul    st(0), st(1)
        faddp   st(3), st(0)            ; + z * at.x
    IF translate
        fld     dword ptr [ebx+30h]
        faddp   st(3), st(0)            ; + pos.x
    ENDIF
        fld     dword ptr [ebx+24h]
        fmul    st(0), st(1)
        faddp   st(2), st(0)            ; + z * at.y
    IF translate
        fld     dword ptr [ebx+34h]
        faddp   st(2), st(0)            ; + pos.y
    ENDIF
        fld     dword ptr [ebx+28h]
        fmulp   st(1), st(0)
        faddp   st(3), st(0)            ; + z * at.z
    IF translate
        fld     dword ptr [ebx+38h]
        faddp   st(3), st(0)            ; + pos.z
    ENDIF
        fxch    st(1)
        fstp    dword ptr [edx]
        fstp    dword ptr [edx+4]
        fstp    dword ptr [edx+8]
ENDM

; (out, in, count, matrix)
V3DMANY MACRO translate
        LOCAL   next
        push    ebp
        mov     ebp, esp
        push    eax
        push    ebx
        push    ecx
        push    edx
        mov     ebx, dword ptr [ebp+14h]        ; matrix
        mov     ecx, dword ptr [ebp+10h]        ; count
        mov     eax, dword ptr [ebp+0Ch]        ; in
        mov     edx, dword ptr [ebp+8]          ; out
next:
        V3DBODY translate
        add     eax, 0Ch
        add     edx, 0Ch
        dec     ecx
        jnz     next
        pop     edx
        pop     ecx
        pop     ebx
        pop     eax
        pop     ebp
        mov     eax, dword ptr [esp+8]          ; sic: returns `in`
        ret
ENDM

; (out, in, matrix)
V3DONE MACRO translate
        push    ebp
        mov     ebp, esp
        push    edx
        push    ebx
        push    eax
        mov     ebx, dword ptr [ebp+10h]        ; matrix
        mov     eax, dword ptr [ebp+0Ch]        ; in
        mov     edx, dword ptr [ebp+8]          ; out
        V3DBODY translate
        pop     eax
        pop     ebx
        pop     edx
        pop     ebp
        mov     eax, dword ptr [esp+8]          ; sic: returns `in`
        ret
ENDM

_rwcseg SEGMENT DWORD PUBLIC 'CODE'

; RwV3d *(RwV3d *out, const RwV3d *in, int n, const RwMatrix *m): n points, rotation + position
; 0x89f000 target: _rwX87V3dTransformPoints
_rwX87V3dTransformPoints PROC
        V3DMANY 1
_rwX87V3dTransformPoints ENDP

; RwV3d *(RwV3d *out, const RwV3d *in, int n, const RwMatrix *m): n vectors, rotation only
; 0x89f07f target: _rwX87V3dTransformVectors
_rwX87V3dTransformVectors PROC
        V3DMANY 0
_rwX87V3dTransformVectors ENDP

; RwV3d *(RwV3d *out, const RwV3d *in, const RwMatrix *m): one point, rotation + position
; 0x89f0ef target: _rwX87V3dTransformPoint
_rwX87V3dTransformPoint PROC
        V3DONE  1
_rwX87V3dTransformPoint ENDP

; RwV3d *(RwV3d *out, const RwV3d *in, const RwMatrix *m): one vector, rotation only
; 0x89f160 target: _rwX87V3dTransformVector
_rwX87V3dTransformVector PROC
        V3DONE  0
_rwX87V3dTransformVector ENDP

_rwcseg ENDS
        END
