# Audio data formats (`gta-sa/audio/`)

Reversed 2026-11-24 from the data plus the read path in the exe. Verified by
decoding real files (valid Ogg; PCM with speech-like statistics). Fields marked
*unknown* were not needed and not checked.

## Layout

| Path | Size | Content |
|---|---|---|
| `streams/` | 1.1 GB, 16 packs | Music/long audio: concatenated Ogg Vorbis tracks, XOR-obfuscated |
| `sfx/` | 2.2 GB, 9 packs | Sound effect banks: raw PCM, not obfuscated |
| `CONFIG/` | 416 KB | Index tables |

Stream packs: `AA ADVERTS AMBIENCE BEATS CH CO CR CUTSCENE DS HC MH MR NJ RE RG TK`.
The two-letter ones are presumably radio stations (+ police scanner); the
code→station mapping is **not verified**.

SFX packs (order = pack index): `FEET GENRL PAIN_A SCRIPT SPC_EA SPC_FA SPC_GA SPC_NA SPC_PA`.
`SPC_*` hold speech (12 kHz mono lines in SPC_GA).

## Stream packs (`streams/*`)

- Whole file XORed with a 16-byte key indexed by **file position**:
  `plain[i] = raw[i] ^ key[i & 15]`, key = `ea3ac4a19aa814f348b0d7239de8fff1`.
  - In the exe: `CAEDataStream::FillBuffer` (`0x4e6be0`) does `ReadFile`, then, if the stream's flag
    at `+0x20` is set, calls `0x4fec80` on the global key object at `0xbf0958`
    (`buf[i] ^= key[(filepos + i) & 15]`). The key is filled in at runtime, it is not in the exe file.
  - Key derived from known plaintext (`Xiph.Org libVorbis I 20030909` in the Vorbis comment header).
- After decoding:
  - `0x0000–0x1f3f` (8000 bytes): table of 1000 × 8-byte entries; in `CH` all are
    `ff ff ff ff 00 00 00 00` (*meaning unknown*; maybe beat/cue data, used by `BEATS`?).
  - Then Ogg Vorbis tracks back to back, each starting with a BOS page (`OggS\x00\x02`).
    Stereo, 32 kHz, libVorbis I 20030909. Track counts: AA 66, ADVERTS 69, AMBIENCE 40, BEATS 10,
    CH 130, CO 155, CR 156, CUTSCENE 141, DS 179, HC 115, MH 152, MR 147, NJ 130, RE 161, RG 170, TK 101.
  - Track offsets are presumably in `CONFIG/TrakLkup.dat` (*not decoded*).
- Extract a track: decode, slice from one `OggS\x00\x02` to the next, save as `.ogg`.

## SFX packs (`sfx/*`)

- `CONFIG/PakFiles.dat`: pack names, 52-byte NUL-padded records (9 records = 468 bytes).
- `CONFIG/BankLkup.dat`: 12-byte records `{u8 pack; u8 pad[3]; u32 offset; u32 size}`, 710 banks.
  `offset` = bank start in the pack file, `size` = PCM bytes after the header.
  Consistency check: next bank offset = offset + 4804 + size.
- Bank = 4804-byte header + PCM:
  - `u16 count; u16 pad;`
  - 400 × `{u32 offset; i32 loopOffset; u16 sampleRate; i16 headroom}` (12 bytes).
    `offset` is relative to the end of the header. Sound *i* runs to sound *i+1*'s offset
    (last one: to `size`). `loopOffset` (0 / -1 seen) and `headroom` semantics *unknown*.
  - PCM: signed 16-bit little-endian, mono, at `sampleRate` (18000 in GENRL, 12000 in SPC_GA).
- `CONFIG/BankSlot.dat`, `EventVol.dat` (per-event volumes): *not decoded*.
- `CONFIG/AudioEventHistory.txt`: readable `EVENT_NAME\n<int>` pairs (`FRONTEND_SELECT -6`…),
  numbers look like volume offsets in dB.
