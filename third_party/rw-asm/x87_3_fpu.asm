; FPU control word: single precision on/off
; RenderWare 3.6 hand-written assembly, original 0x89f404-0x89f451 in the PE section _rwcseg.
; Reconstructed from the machine code; assembles to the same bytes with MASM 6.15.8803 (./ml6).
; Names describe behaviour (no symbols or strings in the exe name these routines). See GTA.md.
;
; Control word bits: 0-5 = exception masks (3Fh: all six masked), 8-9 = precision control
; (00: 24-bit mantissa, single precision). The rounding bits 10-11 are kept.
;
; cdecl, no arguments, no return value; every register is preserved.

        .386
        .model  flat

_rwdseg SEGMENT DWORD PUBLIC 'DATA'
; 0xd3b000: work copy of the control word; 0xd3b004: the word that the first routine saved.
; Both are read and written as 32 bits; fstcw/fldcw use the low 16.
_rwFpuControlWord       dd      0
_rwFpuSavedControlWord  dd      0
_rwdseg ENDS

_rwcseg SEGMENT DWORD PUBLIC 'CODE'

;   _rwFpuControlWord = fstcw();
;   _rwFpuSavedControlWord = _rwFpuControlWord;
;   _rwFpuControlWord = (_rwFpuControlWord & ~0x300) | 0x3f;
;   fldcw(_rwFpuControlWord);
; Caller: 0x82b138, in the D3D9 driver's system function (0x82a7c0), just before it installs the
; maths routines.
; 0x89f404 target: _rwX87SetSinglePrecisionSave
_rwX87SetSinglePrecisionSave PROC
        push    eax
        fstcw   word ptr _rwFpuControlWord
        mov     eax, dword ptr _rwFpuControlWord
        mov     dword ptr _rwFpuSavedControlWord, eax
        and     eax, 0FFFFFCFFh
        or      eax, 3Fh
        mov     dword ptr _rwFpuControlWord, eax
        fldcw   word ptr _rwFpuControlWord
        pop     eax
        ret
_rwX87SetSinglePrecisionSave ENDP

;   fldcw(_rwFpuSavedControlWord);
; Caller: 0x82b97e, in 0x82b950, which the same system function calls at 0x82b0d9.
; 0x89f42b target: _rwX87RestoreControlWord
_rwX87RestoreControlWord PROC
        fldcw   word ptr _rwFpuSavedControlWord
        ret
_rwX87RestoreControlWord ENDP

;   _rwFpuControlWord = fstcw();
;   _rwFpuControlWord = (_rwFpuControlWord & ~0x300) | 0x3f;
;   fldcw(_rwFpuControlWord);
; The same as the first routine, but it does not touch the saved word.
; Caller: 0x82d777, in 0x82d770; that function is not called directly, its address is taken at
; 0x82bb59.
; 0x89f432 target: _rwX87SetSinglePrecision
_rwX87SetSinglePrecision PROC
        fstcw   word ptr _rwFpuControlWord
        and     dword ptr _rwFpuControlWord, 0FFFFFCFFh
        or      dword ptr _rwFpuControlWord, 3Fh
        fldcw   word ptr _rwFpuControlWord
        ret
_rwX87SetSinglePrecision ENDP

_rwcseg ENDS
        END
