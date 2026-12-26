# Aladdin HASP API (`0x401000–0x403d5f` + PE section `_TEXT_HA`)

The first code of the exe is the client library of the Aladdin HASP dongle (hardware copy protection).
Nothing in the game calls it: no call, jump or pointer from outside the block goes into it, and only the
block refers to `_TEXT_HA`. It is linked and dead. We have no source and no original object. `md5.c` is
the recovered C of the MD5 part (4 functions); `hasp.asm` is the rest, reconstructed from the machine code.
Both give the original bytes (`./match 0x401000` … `0x403d07`, 79 routines; `tools/relocs.py` checks the
relocations; `tools/masmgen.py` also compared the 68,226 bytes of `_TEXT_HA`).

## What it is: the evidence

- Strings in `_TEXT_HA`: `ALADDIN` (semaphore name), `HASPUT16.DLL`, `HASPDOSDRV`, the parallel port
  addresses `3BCh/378h/278h`, `UTRegister`/`UTUnRegister` (Win32s thunks), `wtsapi32.dll`/`wfapi.dll`
  (terminal sessions), `NETAPI32.DLL`/`Netbios` and `wsock32.dll` (network dongles).
- `0x403d07` has the public prototype of the HASP API:
  `void hasp(int service, int seed, int lptnum, int pass1, int pass2, int *p1, int *p2, int *p3, int *p4)`.
- The section name `_TEXT_HA` is a longer segment name cut to 8 characters by the linker.

## Layout

| Original | What | Code style |
|---|---|---|
| `0x401000–0x401fba` | MD5 (`MD5Init`, `MD5Update`, `MD5Final`, static `Transform`): **`md5.c`** | Visual C++ 2.0 `/Od`, through a listing |
| `0x401fbb–0x403601` | API tables (GetProcAddress), OS wrappers, driver access, first-call setup, `_HaspCall` | hand-written |
| `0x403602–0x403637` | 54 data bytes in the code segment (purpose unknown: no code refers to them by address) | data |
| `0x403638–0x403b02` | cipher (12 rounds, RC5-shaped), CBC encode / decode: **`cipher.c`** | VC5/VC6 `/O2`, through a listing |
| `0x403b03–0x403d5e` | service checks, `_HaspCoreBlock`, `hasp` | hand-written |
| `0xd2a000–0xd2a9ce` | variables, strings, the pointer tables | data |
| `0xd2a9cf–0xd3aa81` | `_HaspCore`: the part that talks to the dongle, entered at its first byte (`jmp`) | **not examined** |

There is no linker pad from `0x401000` to `0x403d5e` (the first `int3` is at `0x403d5f`), the routine at
`0x403b03` starts on an odd address right after compiler code, the compiled functions are not aligned, and
MD5's `PADDING` table sits inside the assembly's data. So the compiler output reached the build as
**assembly listings** (`cl /Fa`), most likely included in one assembly source. That it is one object is
likely, not proven: here it is two (`md5.c`, `hasp.asm`). The exe's Rich header has 2 objects without a
tool id; the HASP code is in those (the 6 MASM 6.14 objects are D3DX's, the 3 MASM 6.15 objects are
RenderWare's).

## The C parts and their compilers

`tools/match.py` (`THIRD_PARTY_LISTING`) builds a `.c` of this folder the way the original was built:
the compiler writes a listing (`/Fa`; `./cl2 /Od` for `md5.c` and `empty.c`, `./cl6 /O2` for `cipher.c`),
`./ml6` assembles it. Where C left `hasp.asm`, a `_HaspGap_<addr>` block of filler bytes keeps its place:
the assembly's routines call each other with relative calls that the assembler resolves. The compiler's own `.obj` does not
match: the assembler picks the short jumps and the operand encodings.

| Part | Compiler | Proof |
|---|---|---|
| MD5, the empty callback `0x4032a4` | Visual C++ 2.0, cl 9.00 (1994), `/Od` | all 4 functions MATCH from `md5.c`, the callback from `empty.c`. VC 4.0 / 4.1 / 4.2 / 5 / 6 do not: they widen a byte with `xor`+`mov dl` or `movzx`, the original has `mov al` + `and eax, 0FFh`. |
| cipher, encode, decode | Visual C++ 5 or 6, `/O2` (same code from both) | `_HaspCipherDecrypt` (`0x4036c1`) MATCHes from C through a listing; VC 2.0 / 4.x are far (102 bytes against 137). The other three are not matched yet. |

`md5.c` is RSA's first reference `md5.c` (the names `mdContext`, `mdi`, `ii`, `padLen` are RSA's and they
matter: cl 9.00 places locals by name) with two changes: a fast path in `MD5Update` for whole aligned
blocks, and `return;` at the end of every function. cl 9.00 orders the operands of `|` and `&` by a hash
that depends on the number of symbols declared so far (period 17), so the file needs 12 pad declarations
at the top and 1 before `Transform` in place of the headers we do not have (`HaspPad_<n>`).

## What is known and what is a guess

- **Bytes:** known, code and data.
- **Assembler:** unknown (an object without a tool id: older than MASM 6.14, or another make). MASM
  6.15 (`./ml6 /nologo /c /coff /Cp`) gives the same bytes for every instruction; no instruction needed `db`.
- **Names:** ours, by behaviour, except `hasp` and the MD5 names. `_HaspApi_<Name>` is the slot that
  `GetProcAddress(…, "<Name>")` fills (read from the loader code, not guessed from the string order).
  `_HaspAsm_<addr>` and `_HaspData_<addr>` are placeholders.
- **`_HaspCore` (66 KB)** is raw bytes from the original executable and is not included in this repository.
  `hasp.asm` includes it as `core.bin.inc`, which `tools/match.py` writes from `core.bin` (extracted by `tools/extract_libs.py`) before it
  assembles (MASM has no INCBIN). After a `tools/masmgen.py` run, put the `INCLUDE` line back in place of
  the `db` dump. It starts with a `jmp`, a table of
  (start, length) pairs and port tables. Its code is position-independent (`call`/`pop ebp`, base `0xd2a9cf`)
  and mostly encrypted: the routine at `0xd2f2be` decodes 5 regions in place (6-byte groups, rolling 16-bit
  key; keys `3Dh 2Eh 91h 9Eh 23h`). Emulated once: 34 KB of code becomes readable, with strings of the NetHASP
  client (`AladinHaspV01.20`, `nethasp.ini`). About 6 KB at `0xd2c63a` has a second layer, not decoded.
  Not reconstructed further: the block is dead code in the game. The section is data,
  not executable, in the PE header.
- **Service numbers** (`3Ch`/`58h` encode, `3Dh`/`59h` decode, `28h` status): from the compares in the code.
  Their official names are not in the exe.

## Next steps

1. Read `_HaspAsm_402b5c`, `_HaspAsm_402c1f` (requests to the driver) and name them.
2. Finish `cipher.c`: `_HaspCipherEncrypt` (`0x403638`), `_HaspEncodeData` (`0x40374c`) and
   `_HaspDecodeData` (`0x403902`) are drafts, not byte-identical yet. Known about encrypt: the rotate macro
   shifts right first; the loop counter of the original sits in the stack slot of the first argument.
3. `_HaspCore`: find the decode step, then disassemble it into the same file.
