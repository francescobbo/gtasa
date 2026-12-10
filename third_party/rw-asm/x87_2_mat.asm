; Matrix multiply (x87), two variants
; RenderWare 3.6 hand-written assembly, original 0x89f1c4-0x89f403 in the PE section _rwcseg.
; Reconstructed from the machine code; assembles to the same bytes with MASM 6.15.8803 (./ml6).
; Names describe behaviour (no symbols or strings in the exe name these routines). The macros
; are our guess at the source form. See GTA.md.
;
; Matrix layout (RwMatrix, 16 floats): right +0, up +10h, at +20h, pos +30h.
;
; Both, in C (cdecl, no return value; every register is preserved):
;
;   // rows of a: r = 0 (right), 1 (up), 2 (at), 3 (pos)
;   for (r = 0; r < 4; r++) {
;       float x = a->row[r].x, y = a->row[r].y, z = a->row[r].z;
;       out->row[r].x = x*b->right.x + y*b->up.x + z*b->at.x;
;       out->row[r].y = x*b->right.y + y*b->up.y + z*b->at.y;
;       out->row[r].z = x*b->right.z + y*b->up.z + z*b->at.z;
;   }
;   out->pos.x += b->pos.x;  out->pos.y += b->pos.y;  out->pos.z += b->pos.z;
;
; i.e. out = a * b for matrices whose fourth column is (0, 0, 0, 1). The fourth float of each
; row of out (+0Ch flags, +1Ch, +2Ch, +3Ch) is not written.
; Both read a whole row of a before they store that row of out, so out may be a. out must not
; be b: the later rows read b after the earlier rows are stored.
;
; Callers: none direct.
; - 0x89f2a0 (unrolled): the D3D9 driver's system function (0x82a7c0) passes its address to
;   0x825ad0 at 0x82b15f, which stores it as the matrix multiply function. On that path it does
;   so with or without SSE.
; - 0x89f1c4 (loop): no call and no stored pointer in the exe. Dead code.

        .386
        .model  flat

; fxch / fadd / fxch: adds b.pos to the product under the top of the stack
ADDPOS  MACRO translate, column
    IF translate
        fxch    st(1)
        fadd    dword ptr [ebx+30h+column]
        fxch    st(1)
    ENDIF
ENDM

; One row of the loop variant: edx = row of a, ebx = b, eax = row of out.
; Leaves out.z on the stack: the caller stores it.
MULROWM MACRO translate
        fld     dword ptr [edx]
        fmul    dword ptr [ebx]                 ; x * right.x
        fld     dword ptr [edx+4]
        ADDPOS  translate, 0
        fmul    dword ptr [ebx+10h]             ; y * up.x
        fld     dword ptr [edx+8]
        fmul    dword ptr [ebx+20h]             ; z * at.x
        fld     dword ptr [edx]
        fxch    st(1)
        faddp   st(2), st(0)
        fmul    dword ptr [ebx+4]               ; x * right.y
        fxch    st(1)
        faddp   st(2), st(0)                    ; out.x complete
        fld     dword ptr [edx+4]
        ADDPOS  translate, 4
        fmul    dword ptr [ebx+14h]             ; y * up.y
        fld     dword ptr [edx+8]
        fmul    dword ptr [ebx+24h]             ; z * at.y
        fld     dword ptr [edx]
        fxch    st(1)
        faddp   st(2), st(0)
        fmul    dword ptr [ebx+8]               ; x * right.z
        fxch    st(1)
        faddp   st(2), st(0)                    ; out.y complete
        fld     dword ptr [edx+4]
        ADDPOS  translate, 8
        fmul    dword ptr [ebx+18h]             ; y * up.z
        fld     dword ptr [edx+8]
        fmul    dword ptr [ebx+28h]             ; z * at.z
        fxch    st(4)
        fstp    dword ptr [eax]                 ; out.x
        faddp   st(3), st(0)
        fxch    st(1)
        fstp    dword ptr [eax+4]               ; out.y
        faddp   st(1), st(0)                    ; out.z complete
ENDM

; One row of the unrolled variant: st(0..2) = x, y, z of the row of a, ebx = b, ecx = out.
; Unless it is the last row, it loads the next row of a before it stores out.z.
MULROW  MACRO row, translate, last
        fld     dword ptr [ebx]
        fmul    st(0), st(1)                    ; x * right.x
        fld     dword ptr [ebx+10h]
        fmul    st(0), st(3)                    ; y * up.x
        faddp   st(1), st(0)
        fld     dword ptr [ebx+20h]
        fmul    st(0), st(4)                    ; z * at.x
        faddp   st(1), st(0)
    IF translate
        fld     dword ptr [ebx+30h]
        faddp   st(1), st(0)                    ; + pos.x
    ENDIF
        fld     dword ptr [ebx+4]
        fmul    st(0), st(2)                    ; x * right.y
        fxch    st(1)
        fstp    dword ptr [ecx+row]             ; out.x
        fld     dword ptr [ebx+14h]
        fmul    st(0), st(3)                    ; y * up.y
        faddp   st(1), st(0)
        fld     dword ptr [ebx+24h]
        fmul    st(0), st(4)                    ; z * at.y
        faddp   st(1), st(0)
    IF translate
        fld     dword ptr [ebx+34h]
        faddp   st(1), st(0)                    ; + pos.y
    ENDIF
        fld     dword ptr [ebx+8]
        fmulp   st(2), st(0)                    ; x * right.z (takes the place of x)
        fstp    dword ptr [ecx+row+4]           ; out.y
        fld     dword ptr [ebx+18h]
        fmulp   st(2), st(0)                    ; y * up.z
        faddp   st(1), st(0)
        fld     dword ptr [ebx+28h]
        fmulp   st(2), st(0)                    ; z * at.z
        faddp   st(1), st(0)
    IF translate
        fld     dword ptr [ebx+38h]
        faddp   st(1), st(0)                    ; + pos.z
    ENDIF
    IF last
        fstp    dword ptr [ecx+row+8]           ; out.z
    ELSE
        fld     dword ptr [eax+row+18h]         ; next row of a: z
        fxch    st(1)
        fld     dword ptr [eax+row+14h]         ; y
        fxch    st(1)
        fld     dword ptr [eax+row+10h]         ; x
        fxch    st(1)
        fstp    dword ptr [ecx+row+8]           ; out.z
    ENDIF
ENDM

_rwcseg SEGMENT DWORD PUBLIC 'CODE'

; void (RwMatrix *out, const RwMatrix *a, const RwMatrix *b): out = a * b; the three rotation
; rows in a loop, then the position row. Not referenced in the exe.
; 0x89f1c4 target: _rwX87MatrixMultiplyLoop
_rwX87MatrixMultiplyLoop PROC
        push    eax
        push    edx
        push    ebx
        mov     eax, dword ptr [esp+10h]        ; out
        mov     edx, dword ptr [esp+14h]        ; a
        mov     ebx, dword ptr [esp+18h]        ; b
        push    ecx
        mov     ecx, 3
nextrow:
        MULROWM 0
        lea     edx, [edx+10h]
        dec     ecx
        fstp    dword ptr [eax+8]               ; out.z
        lea     eax, [eax+10h]
        jnz     nextrow
        MULROWM 1
        fstp    dword ptr [eax+8]
        pop     ecx
        pop     ebx
        pop     edx
        pop     eax
        ret
_rwX87MatrixMultiplyLoop ENDP

; void (RwMatrix *out, const RwMatrix *a, const RwMatrix *b): out = a * b, unrolled
; 0x89f2a0 target: _rwX87MatrixMultiply
_rwX87MatrixMultiply PROC
        push    ebp
        mov     ebp, esp
        push    eax
        push    ebx
        push    ecx
        mov     ebx, dword ptr [ebp+10h]        ; b
        mov     eax, dword ptr [ebp+0Ch]        ; a
        mov     ecx, dword ptr [ebp+8]          ; out
        fld     dword ptr [eax+8]               ; a.right: z, y, x
        fld     dword ptr [eax+4]
        fld     dword ptr [eax]
        MULROW  0, 0, 0
        MULROW  10h, 0, 0
        MULROW  20h, 0, 0
        MULROW  30h, 1, 1
        pop     ecx
        pop     ebx
        pop     eax
        pop     ebp
        ret
_rwX87MatrixMultiply ENDP

_rwcseg ENDS
        END
