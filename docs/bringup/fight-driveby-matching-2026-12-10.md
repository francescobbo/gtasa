# Fight control and drive-by reconstruction, 2026-12-10

This batch follows the retail x86, including its rounding and animation gates.
It does not establish that the in-game symptoms are completely resolved: no
game session has been run for this batch.

## Fight movement, 0x6b4150

The draft zeroed ordinary unlocked stick input. It also used the wrong task
field and representation for the elapsed timer (+0x14 float rather than +0x10
unsigned integer), compared the last command with 0x11 rather than 0x0b, and
selected incorrect directional commands. The repaired mapping is negative Y=3,
positive Y=5, positive X=6, negative X=4. Co-op projection retains magnitudes
above one, as retail does. Heading uses the saved raw pad inputs; targeted
projection uses the vector dot-product reduction and float return staging.

The final source is still unmatched: 1,963 bytes versus retail's 1,965, frame
0x30, 603 exact aligned instructions, 92.20% mnemonic alignment, and 91.6%
stack-slot agreement. Its order-independent shape has three missing instructions
and one extra.
Continue with source structure/register allocation rather than positional byte
percentage: a small early displacement makes that percentage misleading.

## Passenger drive-by

- 0x648750 now MATCHes. Retail accepts a fully blended animation whose
  blendDelta is zero; the previous `> 0` test rejected it. Preserve the member
  reloads and the distinction between replacing and starting an animation.
  The random burst bound loads the unsigned clip size, then converts it to a
  signed short for RandomRange.
- 0x648900 reads bone slot 6 (+0x4a0), not slot 24 (+0x4e8). The latter is
  outside the ped's 19-entry bone array and selects unrelated data.
- 0x64eca0 uses the original animation thresholds at 0x946750 (0.2667f),
  0x946754 (0.4333f), and 0x946758 (0.3f). Rounded fraction substitutes cross
  the firing windows at different times.

An isolated regression starts with blendAmount=1, blendDelta=0, currentTime=.31,
timeStep=.02, animation playing, and last command=2. Retail and repaired code
call fire then aim. The previous code calls aim alone.

## Driver drive-by and bullet dispatch

0x76fb50 now MATCHes, with zero differing relocation targets. Its two positions
are by-value CVector arguments. Expressing the original boolean expression at
the gunshot-event construction site also recovers the original frame/layout.

0x772010 materializes the vehicle-velocity product, random dispersion vector,
and scaled muzzle offset before addition/subtraction. Combining those operations
in scalar expressions kept extra x87 precision and changed shot coordinates.
The driverless branch and both copies of the driver bone path remain present.

## Evidence and limits

Scratch scripts, input seeds, source variants, original disassembly, object
snapshots, and JSON results are under `build/behavior-matching-2026-12-10/`.
Run the differential scripts with `uv run --with unicorn python SCRIPT`.
The harness maps retail and compiled x86 at the same address, resolves COFF
relocations and constants, and executes each against identical inputs.
External dependencies are mocked consistently; this is not a whole-game test.

- Fight controller: 2,014 cases, zero final differences in commands, timer,
  movement bits and heading bits; the starting object differs in 980 cases.
- Passenger readiness: 30 cases, zero final differences; starting object 4.
- Passenger process plus readiness: 501 cases, zero final differences;
  starting objects 24.
- Passenger shot arguments: 301 cases, zero final differences with float
  tolerance 2e-5; starting object 301 (the invalid bone slot is controlled).
- Driver firing controller 0x775260: 501 cases, zero differences; no edit.
- Driver shot geometry 0x772010: 1,000 cases, zero bit differences after the
  repair. The initial candidate differed in 311 cases, all within 2e-5.

Counts describe test inputs, not independent bugs. Matching instructions plus
relocation checks provide stronger evidence for the two MATCHed functions.

## Integration checks

The complete match pass gives 9,591/14,401, nine gains and no losses against
`build/global-ownership/batch03/match-all.log`. Seven gains belong to the preceding
near-match batch (0x405a00, 0x405f90, 0x5197b0, 0x5731f0, 0x613820, 0x635130,
0x6cff90); this behavioral batch adds 0x648750 and 0x76fb50.

Relocation checking caught and corrected two masked constants in the camera
gain, 0x5197b0: threshold bits 0x358637be and the double representation of
0.1f, 0.10000000149011612. Final relocations: 38,587 verified, zero mismatch,
1,856 unknown. Declcheck: zero dangerous differences. Abicheck: zero FATAL
(746 existing warnings). Sizecheck: zero TOO SMALL/member/new findings.

After the full pass, final fight refinements and camera constants were checked
by complete per-file match passes; neither lost a MATCH. The four behavioral
units contain 270 annotations, with six changed functions, two gains, no losses,
and one function unextractable on both sides (0x643b70).
