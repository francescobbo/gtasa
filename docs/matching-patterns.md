# Matching patterns (MSVC 16.00.40219.01, `/O2 /Oy- /Gy /EHsc /GS-`)

Source shapes that change the generated code. When a function almost matches, walk this list
before touching flags (flags are settled project-wide). Addresses are examples where the
pattern was proven.

## An extra pointer reload before a call

When the caller reloads an argument already in a register, check which
registers the original callee writes. MSVC can use the body of a function
in the same unit even when it emits a call. At 0x4aa348 in
`FxEmitterBP_c::Render`, the original pushes the matrix pointer in edx.
With only a declaration of `RotateAboutAxis`, MSVC reloads the pointer
from the stack and also delays stores to the particle matrix earlier in
the loop. Android's `fxEmitter.cpp` places both functions together.
Compiling the matching helper (0x4a8030, leaves edx untouched) in the
renderer's unit fixes both differences.

## Scheduling a vector copy from two possible sources

At `FindPlayerCoors` (0x560ce0), `schedwant --barriers` showed that the
store of y blocked the load of z. The independent result buffer justified
`__restrict`, which removed that dependency. The load of the output pointer
still followed the first component load. Copying in each branch instead
of selecting a source pointer and copying once fixed the last pair.
MSVC still emitted a single shared copy.

## Repeated transforms and visibility tests

In `CEntity::IsOccluded` (0x73dda0), the jump on an already visible corner
lands on `mov bl,1`. Skipping that redundant assignment changes the branch
displacement by two bytes. Splitting the flag check from the projection
test also changes which pointers MSVC keeps in registers earlier in the loop.

When the matrix argument and the output address of a transform exchange
registers, try binding the matrix before the call. Here a local `CMatrix*`
and `&GetMatrixRef()` both recovered the same 34 instructions across three
calls. This accessor assumes the matrix has already been allocated.

## Register lifetimes across calls to inline functions

- Check the callee's `inline` spelling even if the original and our code both
  contain a call. At `0x770c00` MSVC kept the animation pointer in EDX across
  calls to the two reload sample getters. Marking both getters `inline` as in
  the Android class definition restored the stack reloads in the caller.
  The calls remained and both 43-byte getter bodies still matched. Moving
  the definitions ahead of the caller alone had no effect.

## Byte arguments and register lifetimes in tasks

- Check the width used by each callee before narrowing a move or command.
  At `0x643cd0` the negative move guard tests the entire signed argument.
  Only the stored combo move and animation index need the low byte.
  At `0x63c060` the command is a signed byte. Giving these two parameters
  their respective widths restores the shared attack paths at `0x64ab10`.
- The signedness of the destination of `+=` matters for time conversion.
  At `0x64abb5`, an unsigned short idle counter gives the inline x87
  conversion and DWORD store. Casting the elapsed time to unsigned short
  while retaining a signed short counter still calls `_ftol2_sse`.
- At `0x669290`, Steam stores AL in a local and later pushes the whole
  DWORD from that slot for a virtual call. An `int` formal made MSVC
  zero-extend the byte. Check what the callee actually reads before
  changing the caller. `CVehicle::ProcessDrivingAnims` tests the low byte,
  and Android declares the flag as `bool8`. Using `unsigned char` throughout
  the virtual family reproduces the call.
- At `0x6972c0`, the position reference spans the player animation code.
  Steam saves it on the stack and reuses EBX for the animation group.
  Naming both associations and reading the first hierarchy before the
  second lookup changes the register allocation costs enough to produce
  that split. Keeping the weapon and its type in separate locals also
  restores the scratch register order from the heavy weapon test onward.

## Paired flags and drawing temporaries

- At `0x77bf30`, two consecutive ternary masks make MSVC combine the masks
  before ORing them into the button state. Assigning the second mask to
  an `unsigned short` with an explicit `if/else` keeps both ORs on EDI.
  An `unsigned int` temporary still changes the scratch register rotation.
- At `0x59f980`, replacing an early return with an explicit `else` around
  the arrow drawing lets two earlier float arguments share the later
  colour's stack slot. `slots --explain-target` identified that conflict.
  `x87round --why-unpaired` confirmed all 28 rounding points already paired.
- At `0x72b600`, the centre and half-size locals keep the x87 subtraction
  and addition that literal coordinates lose. Declaring the centre first
  selects the original `faddp st(2),st`. Keeping the two byte arrays in the
  same object preserves a single loop clearing both flags per index.

## Register order at the end of a loop

At `0x46a790`, incrementing the node index in both failure branches
keeps it in BL. Each path lookup returns the address of its output
temporary. A local `__restrict` pointer to that temporary lets MSVC
load all three coordinates before storing the first one in the separate
warp position. Verify that the two vectors cannot overlap before using this.

The last five differences were at `0x46aa18`. c2scope's `realize why-scratch`
showed that visiting the no-driver block before the loop test could
rotate the scratch registers into place. A positive entry guard and a
`do` loop with the success check at the top recovered the exact order.

## Argument types and evaluation order in car steering

At `0x434e70`, the fourth argument of `JoinCarWithRoadSystemGotoCoors`
is a `bool`. Passing the vehicle type comparison directly gives the
`setcc` and zero extension in the caller. Keep the calls in their
individual mission branches and pass `FindPlayerCoors` directly in the
player branch so MSVC schedules the flag calculation around that call.

At `0x435500`, copying the speed vector and nesting `GetATanOfXY` in
`FindSpeedMultiplier` recovered the original stack layout and x87 order.

## Shared zero tests and x87 loads in soft contact

At `0x5547c0`, returning immediately after storing zero moved the entire
non-wheel branch ahead of the force calculation. Letting that store reach
the common zero test restored the original block order and the early
return shared with the upward-normal test.

Two multiplies still loaded their operands in reverse order. At `0x554b3c`,
`c2.py 5547c0 fields` showed that the depth local sorted below the global
scale. Moving the clamp and impulse into an inline helper gave the local
a later symbol. Passing the contact point by reference preserved the
clamp's loads. That change fixed the earlier multiply at `0x5548af` too,
but disturbed the wheel-normal calculation. Using `GetMatrixRef()` for
the centre-of-mass transform restored the wheel branch.

## Recovering an inlined task factory

When a caller appears to have lost constructor calls, compare the exception state
stored at `[ebp-4]` before each allocation with the states in the out-of-line
`CreateSubTask`. MSVC can reserve a full set of states for each inline expansion
even when the constant task type leaves only one case. At `0x666370` the two
pause allocations use states 16 and 33. The factory at `0x665650` has 17
exception states, with pause last. At `0x666580` the set-ped-out allocation
uses state 10 even though it is the caller's only allocation.

Restore the switch in allocation order, assign a local task pointer, then return
it after the switch. Call that factory with constant task types. Check both the
factory and its callers. At `0x65a070` the compiler expands three calls to the
four-state factory at `0x651fd0` and keeps the fourth call out of line.

## Scratch registers in an inlined vector copy

At `0x696a80`, the target vector copy starts in EAX, but a whole-vector
initializer starts it in ECX. `c2.py 696a80 realize why-scratch` shows EAX
busy at the first load. The IL trace shows why. A temporary LEA holds
the source address in EAX during register allocation, then folds into
the loads. Separate four-byte copies of x, y and z avoid the temporary
and preserve the float bit patterns. Check the inlined caller as well
as the out-of-line constructor when changing a copy like this.

## Sharing a boolean result across branches

At `0x6b2430`, MSVC keeps `canAbort` in BL when the priority branches assign
one flag, the flag guards targeting cleanup, and the function returns it once.
Explicit jumps to a success label duplicated a `mov bl,1`. The spelling
`canAbort == true` matters here too. A plain truth test emits `test bl,bl`
where Steam compares BL with 1.

## Reusing parameter slots after a branch

When only the store of a `new` result differs, check parameter types and
the order of parameter slots in `c2.py <addr> slots`. At `0x65fb50`, changing
the third argument from `int` to `bool` (as in Android's `TaskCar.cpp`) kept
the same byte load but moved that argument ahead of the vehicle pointer
in the packer's order. The allocation temporary then reused `[ebp+0x10]`
instead of `[ebp+8]`.

At `0x60f140`, `c2.py 60f140 slots` showed that the address-taken ground-query
flag conflicted with the earlier length calculation. Putting the flag and query
inside the successful line-of-sight branch let them share the dead first
parameter's slot. Keeping the endpoint temporary local to the line test also
let MSVC reuse its 12 bytes for the next vector expression.

For aligned code with operand swaps, start with the [c2scope diagnostic table](c2.md#choosing-a-diagnostic).
Use `realize try-x87 --combine` for interacting x87 swaps and `realize try-scratch`
for supported scratch-register differences before scripting a search.

At `0x73c2d0` the screen points reuse the matrix product and interpolation
temporaries. Start each output's block after the calculations that use its
slot. The already-projected path can jump into that block because `RwV3d`
has trivial default initialization and both paths write the whole point.
Jumping over the `CVector` constructor instead triggers C4533. Also check
relocations for widened floats. Here the x87 double operand is
`(double)1.1f`, and spelling it `1.1` passes the masked byte comparison.

## Startup loops and inlined resets

- At 0x464ef0 an unsigned short index and one loop per restart list reproduce
  the interleaved position and radius clears. Assign a whole CVector. Separate
  component stores also change unrolling in the mission audio slots at 0x5d49b0.
- At 0x4e1900 cases 4 and 6 both stop the track and advance to state 7.
  Keep both endings in the source. Fallthrough changes the dispatch layout.
- At 0x46dbb0 the compiler keeps track of ECX across CRunningScript::Init.
  Keep its definition visible to the script starters at 0x469cb0 and 0x469d10
  too. Moving just the definition breaks both callers.
- At 0x5d40f0 the individual radio mission flags in the Android source explain
  a series of byte stores. An array view lets MSVC combine the stores, and
  volatile array writes delay the load of ECX for the next call.

## Pool lookups and register allocation

When a scan has the right instructions but swaps the registers for the pool and
its flags or size, try saving the result of `GetAt(i)` in a local before testing
it and reading a field. In both TXD searches (0x765ea0 and 0x765f30), MSVC keeps
the pool in edi and the flags or size in esi with that form. Expanding the flag
test and object access by hand reverses the pair.

## Initialisation order and loop counters

- At 0x5daeb0, initialise the two flag accumulators immediately after the first
  `strtok`. Moving them above the call spills one accumulator and changes which
  locals get registers throughout the parser. Chaining the assignments reverses
  the two `xor` instructions. Separate assignments in argument order match.
- At 0x5d8f70, the outer weather counter is a `short`. MSVC tracks separate byte
  and word offsets and counts down from 23. An `int` instead gives one counter
  and a doubled index, shrinking the frame by eight bytes. Changing the inner
  counter between `short` and `int` has no effect.
- At 0x5d95f0, reuse the same sum before and after scaling the 18 group weights.
  A second local changes the loop registers and the order of the stack slots for
  the 24 `sscanf` outputs. Resetting the sum before initialising the maximum and
  its index also fixes the order of three register clears.

## Switches that fold to null

At `CTaskComplexOnFire::CreateNextSubTask` (0x65c320), MSVC keeps a four-byte
stack slot around the virtual `GetTaskType()` call even though the function
returns null for every type. Two separate cases assigning zero to a result
pointer initialized to zero reproduce all 22 bytes. A single case or
two labels sharing one body lose the frame (15 bytes). The case values
themselves disappear, so infer them from the tasks the factory creates.

## Script operand readers

An inline reader taking `char*&`, loading a typed value, advancing the cursor and
returning the value reproduces the register moves and cursor reloads in 0x468bf0
and 0x468fa0. In 0x469150, initialize the fallback result before saving the cursor.
In 0x468c50, continuing a byte counter in a padding loop produces the original
memset, and a loop advancing the cursor over unused bytes produces the original
single addition. Spelling out the bulk operations changed register allocation.

At 0x4696d0, returning each GetLocalArrayElement call directly swapped esi and edi.
Assigning all three calls to one local and returning it once fixed the swap.
`c2.py 4696d0 regs --why value` shows why. The result adds one register candidate
in each call block, increasing the base offset's priority by 2 per block, from
16 to 22. It then wins the tie with the index variable and gets esi.

At 0x469e60, keep the single destination vector in a block starting after the
ground-height check. At function scope its address is visible to an earlier
call and the virtual dispatch loads move later. Separate address-taken vectors
in the two branches cost an extra slot. `c2.py 469e60 lod-why` on that variant
shows the volatile vehicle-type read makes both live together. See also
`pas-why` for the enclosing scopes and c2scope's `schedwant.py` for issue order.

## Float to integer conversions (checked with cl, 2026-11-28)

- `(int)f`, `(short)f`, `(char)f`, `(__int64)f` call `_ftol2`/`_ftol2_sse` (`call 0x853e30`).
- `(unsigned int)f` is inlined: `fnstcw; or 0xc00; fldcw; fistp QWORD PTR; fldcw` (64-bit store,
  low dword used). `(unsigned char)f` / `(unsigned short)f` give the same sequence with
  `fistp DWORD PTR`. So an inline `fnstcw`/`fistp` in the original means an unsigned target type.

## Fixes that worked repeatedly in the 60–79% pass (2026-11-28)

- **Find wrong/inlined calls first**: `python3 -I tools/calldiff.py <addr>` lists call targets that
  differ from the original (MISSING = the original calls it, ours not; EXTRA = ours calls it, the
  original inlines it or calls something else; `[unit]` = defined in the same file, so it's an
  inline decision). Fix those before touching anything else.
- **Constructors the original always inlines**: when a ctor's own address is never called in the
  original (e.g. `CTaskSimpleNone` 0x468440: callers call the base ctor 0x639a10 and store the
  vtable), define it inline in the header and annotate the out-of-line copy with `target:`.
  That one change raised ~25 functions (3 to MATCH).
- **Inline member destructors can need out-of-line EH copies**: empty inline bodies for
  `CAEPedAudioEntity` and `CAEPedWeaponAudioEntity` naturally make Ped.cpp emit the 91-byte
  0x5fa920 and 14-byte 0x5fa9e0 copies. The constructor/destructor unwind funclets reference
  them even though normal CPed teardown inlines the member destruction. Put `target:`
  annotations in the emitting unit; a separate helper `.cpp` or forced call is unnecessary.
- **Float-widened double constants**: a QWORD constant whose bytes end like `000000a09999c93f` is a
  float value widened to double: write `(double)0.2f`, not `0.2` (`0x501a40`, `0x70be30`).
  relocs.py reports these as `constant ... differ`.
- **`do { } while` loops**: a loop whose test is at the bottom (no initial jump to the test) is a
  do-while in the source (`0x446850`, `0x475e10`, `0x4ffcb0` single return).
- **Stack frame size**: a frame a few bytes off usually means the original had CVector/struct
  locals for temporaries (`CVector a, r, u;` gave 0x5b1920's 0x28 frame; `0x441c00`, `0x61cf20`,
  `0x447220`), or reused a dead parameter slot for a local (write that local as the parameter).
- **Separate switch-case bodies** give the original's `sub eax,1; je` compare chain; merged cases
  give a range check (`0x5014f0`, `0x501570`).
- **`a <= x && x < b` in an if/else chain becomes `lea; cmp; ja`** (one unsigned range check). When
  the original has two signed compares (`cmp x,a; jl next; cmp x,b; jge next`), nest the test:
  `else if (x >= a) { if (x < b) A; else if (C) B; } else if (C) B;`. MSVC merges the two copies
  of the `C` test, which gives the original's CFG (`0x408cd0`).
- **Inline `CStreamingInfo` helpers** (`ClearFlag`, `SetStatus`, defined earlier in Streaming.cpp)
  give the original's read-modify-write on memory (`test byte [m],0x10; and byte [m],0xef`).
  Writing `flags &= ~0x10` directly loads the byte into `al` once (`0x408cd0`).
- **A pointer into a stack array that only moves** (`lea eax,[ebp-0x58]; mov [ebp-0x18],eax` before a
  loop, `add [ebp-0x18],4` in it, never dereferenced): a local array written through a pointer that
  is never read, `int a[16]; int* p = a; ... *p++ = x;`. MSVC drops the store and keeps the increment
  and the frame. `a[i] = x` drops all of it (`0x40dd60`, probably PS2 hard-disk copy code).
- **`x = x;` as a scheduling barrier**: found by `permute.py` (`self_assign`) when the scheduler moved a
  `test` above a store and `c2.py schedwant` found no dependency that explains the original order.
  It may stand in for a member function the original inlined and ours does not
  (`0x40dd60`, `CStreamingInfo::RemoveFromList`). Comment it as match-only.
- **Runs of zero stores** may be `memset(p, 0, n)` (`0x5f27a0`); per-field zeroing instead of
  int/short casts (`0x5526e0`).
- **Re-read globals/fields at each use** instead of caching them in a local when the original
  reloads them (`0x59dbf0`, `0x620a50`).
- **`(unsigned)` conversion** where the original has an inline `fistp` (see the section below;
  `0x573db0`).

## Aligning large functions between calls

- When a local has the right number of assembly references but the wrong stack
  offset, check how many branches read it before flow optimization. In
  `CBike::ProcessControl`, both paths past the optional `ProcessControlCollisionCheck` test the
  same flag. MSVC counts 11 uses when packing the frame and emits 10 after
  merging the tests. This puts `flags` at the original `-0x88`.
- If a duplicated arithmetic tail survives despite identical instructions
  after the last store in each path, try changing which path falls through.
  At `0x6ea4cf`, putting the attached-bike case first leaves the two velocity
  differences adjacent. MSVC emits one shared spill and dot product while
  still counting both branches during frame packing.
- Read the permuter log's parent score when attributing a gain. A single
  `member_local` in the bike's stoppie path copied the matrix right vector
  before its dot product. Its parent scored 2,892 differing instructions
  and the child scored 2,841. The immediately preceding best, 2,885,
  belonged to another variant.
- Check the unbraced branches in a permuter result before keeping its score.
  At `0x6e7b10`, `dup_assign` copied a conditional brake reset onto the
  following line. That second store ran unconditionally. Another candidate
  moved the air-resistance snapshot past the physics call, so the restore
  read back the modified value. Both passed compilation and scored better.
- Check operator precedence in the first improving candidate before taking
  its descendants. In an exact-size bike run, `swap_operands` changed the
  fire timer from `gTimeStep / 50.0 * 1000.0` to
  `gTimeStep / 1000.0 * 50.0`. A later rewrite turned `!(bikeFlags & 8)`
  into `!8 & (bikeFlags)`, disabling the entire rest check. Replaying
  individual rewrites on the saved body shows which gains survive with
  the original arithmetic and branches.
- To isolate a `member_local` gain, remove just that local from the
  retained combination and recompile. In the bike's contact loop,
  `float normalX = normal.x; groundNormal.x += normalX;` brought the
  transmission-to-wheel-rotation interval to the original 788 bytes.
  Restoring `groundNormal.x += normal.x;` alone produced 782 bytes.
  The 788-byte version still has 233 instructions against the original
  228.
- Verify a member's element count against the next known field. The four
  bike suspension contacts run from `+0x660` to `+0x710`, exactly four
  `CColPoint` objects. Their position, normal and two surface bytes agree
  with the shared type. The pointer arithmetic in the draft can then be
  expressed as array indexing and ordinary member access.
- Count how many times a zero vector is constructed. In the bike physics
  reset at `0x6eaabe`, x87 keeps zero on the stack while four groups of
  three float stores write to the same temporary. Each group feeds a
  different destination vector. Giving each assignment its own zero vector
  reproduces the repeated work that a shared zero local folds away. The
  two-vector reset at `0x6e850d` shows the same pattern. In the exact-size
  bike build, an inline function returns each zero vector by value. The
  four-vector reset's surrounding call interval is 263 bytes against 265
  in the original, up from 201 bytes with the shared local.
- Count call sites by resolved target before tuning expressions. At `0x6e7b10`
  the three `ProcessBikeWheel` sites recovered the front/rear phase ordering.
  A single wheel loop hid the late front pass and its different airborne spin
  integration. Include repeated calls in the count and use their order as
  alignment anchors.
- Compare the instruction blocks between anchors. Compilers can move cold
  branches across a call and hoist calculations across unrelated calls, so a
  byte deficit between anchors is only a lead. At `0x6e7b10`, the second
  wheel-point setup starts after the first rotation in the original. Our
  compiled draft puts much of that setup before the first rotation.
- Trace vector copies as well as their arithmetic. In the bike suspension
  block at `0x6e8c7c–0x6e8ef0`, the original branches to copy one of two
  complete contact normals, tests the copied Z component and applies
  component-wise negation. Selecting the normal by reference and scaling by
  `-1.0f` emitted much shorter code. Copying by value and using unary
  negation recovered 100 bytes and improved mnemonic alignment from 71.8%
  to 73.8%.
- Check the instructions between repeated floating-point calls before
  looking for aliasing. The first repeated square root in the wheelie path
  (`0x6eae75`, `0x6eaeb4`) is separated by a float spill, reload and limit
  check. The second pair (`0x6eb01f`, `0x6eb04f`) has a float spill and a
  matrix-pointer read between the evaluations. Neither pair has a store
  through an alias of the source velocity. At this site, widening one
  squared term to double and narrowing the sum to float kept both
  `__CIsqrt` calls. The compiler still shares an earlier sum, so the
  original's repeated component loads and multiplies remain to be matched.
  A volatile temporary also kept both calls but inflated the whole function's
  stack frame from `0x1a0` to `0x358`. A later test read the velocity
  fields directly and widened the first squared product to double before
  adding. That reproduced all 18 instructions between the adjacent
  square-root calls by count, including the fresh component loads.
  It also grew the otherwise exact frame from `0x198` to `0x1a0`.
  Assigning that sum to either of two dead float locals or passing it
  directly to `sqrtf` produced the same frame growth even with an
  entirely float expression. Inspect the emitted spills before inferring
  the type of a local from the frame-size delta.
- Stage vector scaling at the points where the original stores intermediate
  components. At `0x6e7ee0–0x6e8047`, the original scales the angular damping
  vector first by the angular delta and then by turn mass. Multiplying those
  scalars up front removes the intermediate vector and changes where
  rounding takes place. In the same function, delaying rear wheel-point
  construction until after the front rotation restored the separation
  between the two setups.
- Read the actual prologue before inferring a missing local. The bike frame
  started this pass at `sub esp,0x1a0` against `sub esp,0x198` in the original.
  Restoring both square-root calls through explicit precision boundaries
  brought the draft to `0x19c`, four bytes larger than the original despite
  the body still being shorter. Deferring the front-contact test into the
  steering condition and reading steering from the field at each use
  recovered `0x198`. This also brought the block at `0x6e9434` from 80 to
  93 instructions against the original's 94 in the isolated steering test.
- Disambiguate repeated call anchors by their consumers. At `0x6e7d1b`,
  the original's next instruction multiplies the front-wheel stat by
  `0.2f`, whereas the draft's first call feeds the rear-wheel limit.
  Pairing those by target alone showed a spurious 209-byte gap. Repeating
  the absolute-value expressions in the clamp arms recovered code, but
  the call order still differed. Negating the front-compression condition
  and swapping the two source bodies emitted identical bytes here.
- A shared call can appear before a cold branch in the binary even when both
  branches compute its arguments first. At `0x6ea9ff`, the rough-road
  conversion sits after the pad call and jumps backward to it. Moving the
  conversion after the call in source with labels and a backward jump did
  not reproduce that layout under MSVC. Sharing the conversion through
  three locals for rate, limit, and duration also put it before the call
  and removed one conversion sequence present in the original.
- Match the branch that contains a call before comparing its neighboring
  instructions. Testing spring compression first, taking the collision
  branch on a sufficiently steep normal, and computing the axle index
  before the surface query restored the call order at
  `0x6e8a60–0x6e8b3e`. The two intervening force-to-surface intervals came
  within seven and three bytes of the original.
- Confirm the function boundary in disassembly before measuring a size
  gap. The function map ends `0x6e7b10` at `0x6eb39e`, six bytes before
  the actual end at `0x6eb3a4`. The final `ret` is at `0x6eb3a3`.

## Callers depend on their callees' bodies

- **Canonical vector APIs** (2026-12-09): Magnitude/Magnitude2D/MagnitudeSqr are
  const, DotProduct is inline, and the old MagnitudeSqrInline/DotProductInline
  spellings are removed. CrossProductTo takes the explicit output pointer at
  0x5b3220; CrossProduct returns by value through one inline wrapper. CrossProductV
  is removed. Changing names/const signatures preserves all 3,420 prior MATCHes
  in 124 affected units; field arithmetic and operand order remain unchanged.
  Cross/Scale replace the old Cross_OG/Func_60d090 member names; reference inputs
  preserve their pointer-width thiscall ABI. Checks: build/vector-cleanup/.
- **Real CVector constructors with MSVC 16** (2026-12-09): use CVector(x,y,z),
  not aggregate braces; the empty constructor does not zero the components.
  Preserve old zero-value initialization explicitly, including omitted local array
  elements. Argument evaluation can reverse the component initialization order:
  five formerly matching callers need separate x/y/z assignments to retain their
  code. IdleCamVector's local float[3] + memcpy preserves the original initializer's
  one temporary; direct constructor initialization folds it into static data and
  loses the 95-byte MATCH at 0x89a900. Scope vector declarations in switch cases
  (or hoist them before the switch): jumping past a nontrivial default constructor
  is rejected even when its body is empty. Constructor migration gains MATCHes
  at 0x413fc0 and 0x66a500 with no prior matched caller lost in the checked units.
- **Header moves need both caller and emitted-body checks** (2026-12-09): ordinary
  inline definitions of CVector subtraction, addition and `float * CVector` in
  Vector.h still emit matching 38-byte bodies in CollisionTests.obj. Addition
  removes nine unwanted caller/target findings; `float * CVector` removes seven.
  ProcessCarWheelPair still needs the original's retained calls. The reversed
  `CVector * float` overload is header-defined too. It does not emit its addressed
  body there after the move: the owner explicitly accepts this loss of the former
  38-byte MATCH at 0x4102b0, pending evidence for the original's emitted copy.
  DotProduct is header-defined too: the 38 affected units lose no existing MATCH,
  including its emitted 37-byte body. Seven functions gain the original's call count
  (22 excess calls removed); nine previously correct counts change in already
  nonmatching functions. Total dot-product findings go from 13 to 15. Owner's rule:
  preserve matched callers; missing emitted bodies are explicitly accepted for these
  header moves. Required calls in nonmatching functions are follow-up source-shape
  work, not a reason to revert.
  Check missing emitted symbols as regressions, not only functions that extract.
- **CVector member header trials** (2026-12-09): `operator*=`, `operator-=`,
  `operator/=` and MagnitudeSqr now have their bodies in Vector.h. Focused checks
  lose only their emitted copies at 0x41ab70, 0x406f00, 0x410410 and 0x406f30;
  no matched caller regresses and no new full MATCH is gained. These emitted-body
  losses are accepted by the owner. `operator*=` fixes one extra call;
  `operator-=` changes ProcessCarWheelPair from one call to zero (original: two);
  `operator/=` retains its original caller's one call. MagnitudeSqr fixes four excess
  calls across three functions, but ten previously correct counts change in already
  nonmatching functions: its findings go from 10 to 17. Per-function counts and
  before/after match snapshots: build/vector-header-audit/.
- Sum and Difference are also header-defined after a focused trial. Neither has a
  source caller; the move loses their emitted 37-byte MATCHes at 0x41ab10/0x41ab40,
  with no other match-status, code-size or score changes in ColModel.cpp. The
  owner accepts missing emitted bodies; no matching improvement was observed.
- **Remaining CVector members** (2026-12-09): constructor-view helpers, the three
  setters (now one behaviour-named Set), scaling, Cross_OG, Magnitude, Magnitude2D,
  NormaliseAndMag and FromMultiply3x3 are header-defined. Set's consolidation
  changes no generated code in its three original units. The small-member trial
  changes no call findings. Magnitude findings go 18 -> 21 (one excess call fixed,
  four new discrepancies); Magnitude2D 4 -> 6; NormaliseAndMag 1 -> 1;
  FromMultiply3x3 0 -> 1. No new full MATCH is gained and no matched caller is lost
  in the retained changes. Missing emitted bodies are accepted by the owner.
  Normalise and FromMultiply were restored after losing matched callers; see
  docs/binary-facts.md. Focused snapshots: build/vector-header-audit/remaining/.
- MSVC tracks which registers a function defined earlier in the same file clobbers, and its
  callers keep values (e.g. `this` in `ecx`) across the call when the callee leaves them alone.
  Rewriting a callee can therefore break matching callers (`0x53d8d0` rewrite broke `0x53eaf0`,
  `0x53ff90`, `0x541470`): after any edit, re-check the whole file (`./match --file <src>`).

## Comparisons and zero

- `return x == 0;` ≠ `if (x) return false; return true;` (`0x44ac20`): the first gives
  `xor reg,reg; cmp mem,reg`, the second `cmp mem,0`.
- **Constant on the left** changes code: `noErr == err`, `IID_IUnknown == riid` (argument order,
  zero kept in a register) vs `err == noErr` (`test ax,ax`). `0x4f2d40`, `0x4f2e40`, `0x4e6e70`.
- **Zero in a register** (`xor ebx,ebx` up front, `push ebx`, `cmp [..],bl`, `mov al,bl`; or
  `xor edx,edx` just before a store): try constant-on-left first. A zero-initialised local
  aggregate used for the zeros (`struct { T v; } zero = {};`) produces it and has now matched twice
  (`0x50e130`, `0x4e6da0` – there a one-member aggregate; a scalar zero gave an immediate, a full
  struct added a stack store). Unidiomatic, so the real source is likely some other construct with
  the same effect (macro? helper?) – keep the comment, and record any natural form found.
- **Constant shared in eax across a store and a compare** (`mov eax,1; mov [g],eax; cmp esi,eax; je`):
  put the store in both arms of the `if` (`if (r == 1) g = 1; else { ...; g = 1; }`); MSVC hoists it
  into the shared `eax`. One store before or after the `if` gives immediates, and there the extra
  constant use also kept `xor edi,edi` as a zero register for the whole function (`0x406c40`).
- **Callee-saved pushes only around a middle block** (`test eax; jne take; push ebx/esi/edi; ...loops...;
  pop; test eax,eax; je exit; take`): read the global into a local before the last test
  (`CReference* r = gFree; if (r) {...}`). With `if (gFree) { r = gFree; ...}` MSVC sends the loop exits
  straight to the take block and saves the registers for the whole tail (`0x568e60`).

## Register allocation (which variable gets esi/edi/ebx)

- Priority is cumulative **use weight inside loops**; uses outside loops count for much less
  (see below), and a parameter reloaded from its stack slot in the loop doesn't count as a register
  candidate at all. When two variables swap registers, it's a contest between their loop weights.
- **Measure it with a probe:** add N external calls `sink(var)` inside the loop and see at which N the
  registers flip; that tells you how many loop uses the original's source had in excess
  (`0x5123d0`: the gap was between one and two uses of `left`).
- Levers that add weight without adding code: a definition of a variable inside the loop (half a
  use), and a min/clamp written through a copy (`n = left; if (length < n) n = length;`) instead of a
  ternary. Plain copies or extra mentions of a variable that the optimizer folds do **not** count.
- **Priority isn't just a sum of uses.** Block layout and instruction count matter too. On `0x5123d0`,
  starting from the `n = length` min below, one `sink(left)` flips the registers, but one sink plus
  one `if (g) sink(left)` doesn't.
  One memory-only instruction (`g++`, `g = 0`) between `left`'s definition and its first use
  also flips them. The same instruction elsewhere in the loop, or one that needs a temp register
  (`g = h`), doesn't. So probe at several places, and only compare probes placed at the same spot.
- Uses outside loops do count when the gap is small (`0x77c230`: one `sink(msg)` inside the loop
  flips the registers; outside loops it takes two).
- **Measured lever table** (`0x5123d0`, `this` against `left`; "inert" = same code and same registers):

  | Lever | Effect |
  |---|---|
  | `n = left; if (length < n) n = length;` | about +2–3 uses, but lays the min out copy-first |
  | `n = length; if (length >= left) n = left;` | same code as the ternary, a fraction of a use more (one sink then flips it) |
  | `sink(left)` unconditional / under an `if` | 1 / about ½ use (the `if` also adds a block, see above) |
  | `T x = NULL;` moved into the loop | flips, but adds a store |
  | for/while/do/goto loop spellings, `continue` against nested `if`, `&&` | inert |
  | `do { } while (0)` around statements, inline `Min()` helpers | inert |
  | operand order, `<` against `>`, `size - done` written out instead of `left` | inert |
  | type of `left`/`done`/`n` (`unsigned`/`DWORD`/`int`/`long`/`size_t`) | inert |
  | `(void)x;`, `__noop(x)`, `__assume(..)`, `if (0) ..`, `x = x;` | inert |
  | where a local is declared, and whether it's initialised | inert (or changes zero-store order) |

- **A later clamp can fix the registers of an earlier one.** In `FillBuffer` (`0x5123d0`),
  keep the length-first copy above. At the final byte-count update, write
  `if (left > length) left = length <= left ? length : left;`, then `done += left;`.
  c2scope's `regs --why this,left` showed the extra check raising `left` from 10 references
  and priority 168 to 12 and 188. It passes `this` at 177 and gets `esi`. MSVC folds the
  two checks into one machine comparison. Both clamps and all 378 bytes match.

- **A local `__restrict` pointer can delay a load.** In `SpawnFlyingComponent`
  (`0x6d6670`), `lift.Scale(m_matrix->at, speed)` restored the multiply order.
  MSVC still loaded the component matrix one instruction before the final
  speed store. Reading it through a block-local `CObject* __restrict` let
  MSVC schedule the load independently of the stores to the stack vector.
  The new component and that vector are distinct. Qualifying the pointer
  at allocation changed code elsewhere in the function.

- **A register swap can come from aliasing across a call.** In `UpdateBullets`
  (`0x768e40`), the line test takes the address of `hit`. With plain reads,
  c2scope's `regs --why hit` showed ECX available for `hit` and ESI going to
  the bullet. Forcing ESI for `hit` and EDI for the bullet in a diagnostic
  build left only the object info loads around the first static-state test.
  The callee (`0x468240`) only reads the entity flags. Declaring it
  `__declspec(noalias)` and using a local `CEntity* __restrict` for that
  call let stock MSVC keep `hit` in ESI across it. Neither change alone
  worked. Check the callee's memory accesses before using these qualifiers.

- **A loop label can change x87 scheduling without emitting bytes.** At `0x77ce70`,
  replacing the outer `for (;;)` with `restart:` and `goto restart` put the flag store
  between `fmul` and `fstp` and matched WinMain. Even adding the label alone to the
  loop body worked. In `python3 -I tools/c2.py 77ce70 sched`, region 22 grows from 32
  to 33 nodes. The extra node takes the integer issue slot in cycle 3. In cycle 4
  the width conversion is ready, so the higher-priority multiply issues first,
  followed by the store in the same cycle. `schedwant` found no solution with the
  original 32 nodes in 3,303 dependency changes.
  Inert here were statement order within the block (all orders, comma and
  in-expression placement), casts and constant spellings (`(float)`, `(double)`, `0.5f`, `/ 2.0`,
  double temps), a vector ctor or `Set()` against member stores, the store's type (`int`, `unsigned`,
  `long`), and making the store target or the loaded ints members of a struct. `volatile` and
  `__declspec(noalias)` on the callee both change code.
  Making `gSubsystemEventSent` file-static in a scratch copy left the same order. Keep the shared
  definition. The writes at 0x77a49c and 0x77a4ef in Win32Platform.cpp also target 0xd1dc48.

## Control flow

- **Loop rotation:** plain `while (i < n)` gets its test duplicated. An un-rotated original
  (single test at the top) comes from e.g. `HRESULT hr = S_OK; while (SUCCEEDED(hr) && i < n)`
  (`0x5123d0`).
- **Branch layout:** `if (ok) {...} else {...}` vs early return changes block order; nested
  success-ifs merge all failure returns into one block (`0x512720`, `0x512870`).
- Equivalent `if`/ternary/early-return spellings can each give different layouts – script variants.
- **Two identical cold return blocks with their register pairs swapped = a scratch-cursor rotation.**
  `GetReverbEnvironmentAndDepth` (`0x4e2320`) had the pause tails at `edx/eax` and `ecx/edx` exchanged:
  `c2.py regmap` named it (`swap: t173 <-> t175`, both `scratch pick 10..13`) and `c2scope scratch --phase`
  showed block 14 at phase -1 and block 15 at +1 with block order fully aligned. The goto-based
  `else goto none;` with an unset `audioZone` and `if (audioZone != -1) goto found;` was the cause.
  Writing it gotoless with `short audioZone = -1;`, a plain `if (audioZone == -1)`, and one table tail
  (`0x4e2320`: MATCH) put the scratch picks back in phase. Shape/block order can match while this is wrong.
  At `0x426990` MSVC merged two remove-and-delete paths when both virtual calls
  used the same register pair. Restoring Android's inline `GetRwObject` for the
  clump alpha test just before the first deletion gave it the original eax/edx
  pair and kept the second path separate. Inlining the entire alpha test
  instead left the blocks merged.
- **Write the guard in the direction that makes the short `return` the fall-through.** `GetDirectionalMikeAttenuation`
  (`0x4e2280`): `if (rearLimit < forward) { compute; return x; } return max;` put the compute block in the
  fall-through and jumped to `max` (`test ah,5; jp`). `if (rearLimit >= forward) return max; <compute>;`
  emits `test ah,1; jne compute` with `max` fall-through, as the original. The compute path also rounds its
  ratio through a named `float` (`float ratio = (a-b)/(a-c); return ratio * scale;`), giving the original's
  `fstp [var]; fld [var]` between the divide and the multiply; inline division keeps x87 precision.
- **A ternary materialises a clamped value on both paths; an `if` keeps it in `st(0)`.**
  `GetDopplerRelativeFrequency` (`0x4e2110`) was 99.2% (only the two branch-displacement bytes differed):
  the no-clamp arm of `if (35.0 < rs) rs = 35.0f; return 340.0/(rs+340.0);` jumped past the
  `fstp [var]; fld [var]` store/reload that the clamp arm used, because `rs` stayed live in `st(0)`.
  Writing it as `float clamped = 35.0 < rs ? 35.0f : rs; return 340.0/(clamped+340.0);` forces the value
  through memory on both paths, so both arms merge at the store. Same for the negative arm. When the two
  arms' code is identical and only a `jcc` target differs by 5–6 bytes, suspect a value kept in x87 on one
  arm and stored on the other.
- **A jump table that lands inside another case's code is the compiler sharing identical tails, not a
  shared source block.** `CVehicle::ProcessOpenDoor` (`0x70fa00`, 14% -> MATCH): each case was written out
  in full (load the two timings, test, compute, call), and cases that end in the same instructions jump
  into one copy. A draft that factors the cases into one block after the switch gets the wrong shape.
  Which copy survives is layout: `return` instead of `break` at the end of one case moved the shared
  block into the later case, as in the original.
- **A local that one path never sets reads whatever stack slot the compiler gave it.** `mov edi,[ebp+8]`
  on the default path of `switch (component)` was not `door = (int)ped`: it was `int door;` with no default,
  stored in the dead slot of the first argument. The same holds for floats set only for some groups of an
  inner switch (`float start, end;`). Write the uninitialised local and mark it `// sic`.
- **Cases that store their values in different slots use different locals.** The opening cases kept
  start / end in `[ebp+0x10]` / `[ebp+0xc]`, the closing ones in `[ebp+0x14]` / `[ebp-0x4]`: two pairs of
  locals (`start, end` and `closeStart, closeEnd`), shared across cases, took the slot score to 100%.
- **`fstp [mem]; fdiv [mem]` is a float divisor:** `float duration = end - start; x / duration;`.
  The divisor written inline divides at full precision (`fdivp`).

## Statement order and locals

- **Nested call arguments:** loading them into separate locals in the original's order reproduces its
  register assignment (two frame-name callbacks).
- **Float fields copied with integer moves** come from a fixed-size `memcpy` (or struct copy), not
  float assignments: it keeps the raw bits (`StoreColBounds`).
- **A global store lands between a load and its store in the original:** make the stored variable
  file-static (`static bool gIplExtraPosPending_95bb14; // 0x95bb14`). An internal-linkage store
  is proven not to alias the reads through a pointer parameter, so the scheduler is free to move
  it; an extern one is ordered conservatively around them (`SetIplExtraPos` `0x4045f0`: static
  flag + `g = *pos` matches; the extern flag lands the store at the top or after the copy).
  build.py's `pin_data` still places the static at the comment's address in the exe. If the
  variable is shared across units, split the copy and load the last value into an `int` temp
  first (a float temp compiles to `fld/fstp`).
- **`strcpy` into a member:** read the destination back from the object field (`strcpy(this->name, s)` after
  storing it) to get the original's pointer-register setup (model-info SetAnimFile overrides `0x4cf260`, `0x4d18f0`).
- **Record walks:** a base pointer starting 4 bytes into each record, with the stores spelled out in the
  original's order, reproduces its addressing and scheduling (`0x5d4ad0`).
- **A constant global vs a literal:** reading `16.0f` from an extern instead of the literal changes
  scheduling; relocs.py tells which one the original used (`0x4d3ca0`).
- **Check the caller's other inline candidates before splitting a unit.** At 0x6cdba0, spelling out
  the chunk header loop made MSVC inline CData::Load. Calling ReadChunkHeader instead lets MSVC
  inline the header reader and keep both table loader calls. The other caller at 0x6cd370 also
  needs both table loader bodies visible. With only declarations MSVC increments the file offset
  in memory. With the bodies visible it keeps the offset in EBX and shares a reload at 0x6cd439.
- **Same-TU callee inlined or merged even with `__declspec(noinline)`:** call it through a separate alias
  declaration (extern with the same address comment) so the compiler can't see the body (`0x7771e0`).
- **A call the original keeps but ours inlines:** the callee is defined earlier in the same file;
  call it through an external declaration instead (`0x54b9e0`).

- **Member store order** mostly follows the source. When only store order differs, brute-force the
  permutations with a script against `./match` (ctor `0x50e300`). Ctors often match with a
  member-initialiser list in declaration order (`0x4e7030`, `0x4e7100`).
- **Local sizes shift the frame:** unused locals must have their original size (a struct padded to
  0x44 for `ExtendedSoundComponentData`, `0x4f2ff0`).
- **Calling an inline helper ≠ writing its body:** `Seek(0, SEEK_SET)` matched, the equivalent
  direct `SetFilePointer` didn't (`0x4e6cc0`). Prefer calling the helper.

- **Stack slot sharing:** locals and temps with disjoint lifetimes share frame slots, but a local
  whose address is passed to a call and that is read afterwards never shares (scope blocks don't
  help). `__declspec(noalias)` on the callee lifts that (`0x77ce70`, `argc` from `0x77a520`).
  Locals declared outside a loop can land differently from ones declared inside.
- **Parameters reused as variables:** a local whose address is taken only lands in the parameter's
  stack slot if the source reuses the parameter itself (`Func(0x20, &pad)`, `GetState(10, &lParam)`);
  a fresh local gets its own frame slot (`0x77c950`, `0x77c230`).
- **Adjacent member stores merge:** `o.a = 0; o.b = 0;` on adjacent byte members becomes one
  `mov WORD PTR` (using the zero register if there is one). Separate globals are never merged, so a
  word store over two byte flags means they are members of one object (`0x77ce70`, 0xc33995).

## Types and floating point

- **Unsigned → x87:** `fild` + `jns` + `fadd 2^32`. Constant width gives the target type:
  `fadd DWORD` = `(float)u`, `fadd QWORD` = `(double)u` (`0x50e870`). x87 temporaries are not
  rounded to float in between.
- At `0x4270bd`, `(x) < 0.0f ? -(x) : x` in a macro with the argument
  `p.z - roadZ` preserves the compare and conditional `fchs`. Putting
  parentheses around the final `x` alone lets MSVC fold it to `fabs`
  and shortens the function by 11 bytes.
- C++ `<math.h>` float overloads (`fabs`, `sin`, `cos` on a float) round through a float temp
  (`fstp DWORD [tmp]; fld DWORD [tmp]`) after the call/`fabs` (`0x77c950`).
- **`fadd QWORD` with a double whose bytes are a widened float** (`000000606666d63f` = 0.35f) comes from
  a float literal (`x += 0.35f`), not `0.35`: ./match masks the constant, `tools/relocs.py` catches it (`0x4b9770`).
- `bool` returns are `mov al,..`; Ghidra shows them as `CONCAT31(...)`.

## Functions the compiler generates

- Virtual dtor → `??1X` (real dtor) + `??_GX` (scalar deleting dtor, the vtable slot). `??_G` also
  appears for non-virtual dtors. Annotate with `// 0x... target: ??_GX@@...` and no body.
- **Out-of-line copies of inlines** are emitted even when every call is inlined: Windows SDK inlines
  (`IsEqualGUID`, `HRESULT_FROM_WIN32`), implicit ctors of COM interfaces (`mov eax,ecx; ret`),
  inline ctor/dtor of a file-scope global, inline functions called from an inline virtual. These are
  the "unreferenced trivial functions" inside units. Recreate them by defining the right inline.
- An inline virtual from a base-class header is emitted in the **first** object that needs it
  (`CAEStreamingDecoder` slot 8 lives in the QT decoder's range, `0x4f2a70`).
- **Static functions get custom conventions** even without /GL: a `static` callee in the same file
  can take arguments in registers (`0x77ce10` gets `hInstance` in esi from WinMain). If a callee reads
  a register it was never given, define it `static` in the same file.
- Functions with no stack args and no locals get no `push ebp` even under `/Oy-` – not a flag.
- `/EHsc`: dtors with base dtors to unwind set up `fs:0` frames.

- **Trivial virtual overrides match in bulk:** `mov eax,N; ret`, `xor al,al; ret 4`, `fld [const]; ret`,
  `mov eax,[ecx+K]; ret` compile 1:1 from one-line bodies once the base declares the slot with the right
  signature (`ret imm` = arg bytes; `al` = bool, `eax` = int/pointer, `fld` = float). 156 CEvent slots
  matched first try from a generator (`0x4b3370–0x4b9905`), and 312 CTask-family
  slots across 82 rows.
- **A derived dtor that is only `mov [ecx],<base vtable>; ret`** (e.g. `0x4b3c80`) means the base dtor
  is inline and empty (`virtual ~CEvent() {}`); the derived vtable store is dead and dropped. Proven on
  the CEvent row: 43 dtors + their `??_G`. The inline base dtor's own out-of-line copy (`0x4b3770`)
  is emitted by any TU that emits a derived vtable; annotate it with `target:`.
- **Pool `New` goes through the pool's own accessors** (`IsFree(i)`, `SetFree(i,0)`, `SetId(i, GetId(i)+1)`
  as separate inline member functions), not direct bitfield writes: inlining them gives the original's
  extra register copies and the in-memory id increment (`0x403fd0`, 60% → MATCH). `GetId` must return `int`.
  Likely also fixes `0x639b80`/`0x405aa0` (Pool.h).
- **Class-specific `operator delete` into a pool:** `??_G` that ends in `sub ptr,[pool]; imul magic`
  (or `sar 7`) / `or byte [flags+i],0x80` / `cmp firstFree` is an inline
  `static void operator delete(void* p) { pool->Delete((Slot*)p); }` with `Slot` the slot size
  (`include/Pool.h`; events `0x4c0bb0`, 0x44 slots). If `??_G` instead does `push esi; call X; add esp,4`,
  operator delete is out of line (tasks, `0x639c10`).
- **For virtual destructors, look for `??_G` where the vtable is emitted**, i.e. in a TU that defines a ctor (or a dtor that
  keeps the vtable store). A dtor-only file gets no `??_G`, and an inline dtor's copy is not emitted
  without it either. `??_G` may sit outside the row of its ctors (events: `0x4bd420+`).
- **Non-virtual scalar deleting destructors** (`??_GX@@QAEPAXI@Z`) can come from an ordinary
  `delete p` on an `X*` even when MSVC inlines every delete. A class-specific pool deallocator
  alone produced no copy for a trivially destructible record. With an empty inline destructor,
  the deleting task's unit emitted the copy (CPointRoute 0x660870, CNodeRoute 0x692d60).
  An out-of-line destructor leaves a call in the copy (CDriveTarget 0x65db20).
- **A virtual `??_GX` placed in a unit that has no inlined ctor of X** (no vtable store outside the
  `??_G`): the unit still compiled a ctor body. Either a function there inlines it (move that function,
  e.g. `Clone`, into the unit with an `inline` ctor definition), or it saw an `inline` ctor definition
  and called it anyway (Clone `call`s the copy). Both emit the vtable and the `??_G` (CTaskComplexFallAndStayDown
  0x6a8880, CTaskComplexFallToDeath 0x6a9230).
- **Implicit vs user-declared inline dtor:** with an out-of-line base dtor, `??_GX` of a class with an
  *implicit* dtor skips the `mov [esi],<X vtable>`; the original's store means `~X() {}` was declared
  (tasks, `0x65a560`). An out-of-line `X::~X() {}` would be called from `??_G` instead of inlined.
- **Template members emitted in declaration order, unused ones included** = explicit instantiation
  (`template struct ObjectPool<CTaskPoolSlot>;`, `0x639ae0-0x639be0`).
- **Unreferenced ctor/dtor pairs next to a function that inlines the same bodies** = inline members of a class
  template; `template X<T>::X(...);` reproduces each copy (`GamePool<T>`, 0x565380-0x565fa0, inlined by
  0x566000). `delete p` through the template's own type also emits its `??_G` (0x566ef0-0x5674f0).
- **`mul; seto cl; neg ecx; or ecx,eax; push ecx; call ??_U`** = `new S[n]` of a type without a constructor and
  sizeof > 1 (with `<new>` included). For raw slots of T: `new PoolSlotBytes<T>[n]`, a `char[sizeof(T)]` struct
  (include/PoolClasses.h); `operator new(n * sizeof(T))` has no overflow check.
- **Switch with a preset result:** `xor al,al` before the jump table and every case storing the result
  then `break` (not `return`) gave the original's 4-entry table (`0x500470`).
- **Task `CreateSubTask` with a preset result** (`xor eax,eax` before the compare chain, one type
  returning its own `xor eax,eax`): `CTask* result = 0;`, each case `result = new ...; break;`, the
  finished type (1302) as `case 1302: return 0;`, `return result;`. The case order is the order of the
  EH states the `new`s use (`0x6798c0`, `0x67bc60`, `0x679e50`, `0x67b300`).
- **Same code, different EH table:** a function whose code is one case of a same-TU `CreateSubTask`
  but whose `__ehfuncinfo` has all of that function's states is `return CreateSubTask(type);`, inlined
  (`0x679a30`, `0x67bde0`). `./match` passes either way; `relocs.py` shows the EH difference.
- **Extra EH states with a null action** (`__ehfuncinfo` with N entries where ours has 1; `relocs.py`
  MISMATCH, code identical): entry 0 is the live `new`'s delete funclet, every other entry is `(-1,
  action 0)`. They are the `new`s of a **`CreateSubTask(type)` inlined with a constant** (the other
  cases fold away but keep their unwind entries, so N = the number of `new`s in that function) and the
  live case is the *first* `new` in source order. `return CreateSubTask(0x1a7, ped);` (`0x681ae0`,
  `0x682ab0`, `0x6c74d0`, `0x6c7aa0`: the case order of the unwritten/unmatched CreateSubTask is
  free to reorder: Pause first) or a file-static helper with the right news (`0x653c10`, `0x697d80`,
  `0x666b40`, `0x6be9c0`: two inlined copies = 8 states). The helper must take `this` (read fields
  through it): by-value float parameters change the arg temps. Count the original's entries first
  (dump `__ehfuncinfo`: magic, count, map ptr; entry = {toState, action}).
- **An unwind entry that no store uses** (`CCamera::CCamera` 0x527ae0: 10 entries, the last member's
  entry exists but the state is never written): a call after the last member that may throw but was
  folded away (`if (field_ca0 == 0) Extern();` with a callee from another TU). A nothrow-inferred
  callee (defined earlier in the same TU) does not count: the entry is dropped.
- **`delete[]` vs `delete`**: without `<new>` (declares `operator delete[]`), MSVC 2010 compiles even
  `delete[] p` / `operator delete[](p)` to `??3` (0x8534bd); the original's `delete[]` calls the
  `??_V` thunk 0x8533b5. Pool.h includes `<new>` for this; a few pools use scalar delete
  (`PoolFreesScalar<T>`).
- **Generated COMDAT copies can differ in relocation targets despite identical bytes**:
  CAESoundChannelSlot's 81-byte vector deleting destructor uses scalar delete in
  AESoundManager.cpp but array delete in AudioInitialise.cpp, depending on `<new>`
  visibility. Verify the final map's selected object as well as the annotated
  owner's MATCH/relocs. Strong duplicate localization does not cover select-any
  copies; the executable builder now explicitly selects uniquely annotated owners
  and verifies their linked bodies and map ownership.
- **A call result spilled to a temp before the other arguments** (`fstp [ebp-x]`, constant loads, then
  `fld [ebp-x]`): pass it through an inline pass-through function (`AngleArg_679`, `0x679a30`).
- **Switch return-block order:** In `0x70e070`, listing the cases in the order of their original
  return blocks reproduced the table targets and floating-point operands. `./match` reported
  MATCH with swapped blocks because it masks both sets of relocated addresses. Check them with
  `relocs.py`.

## Seen in bulk lifting

- **Argument width shows in the compare:** `cmp BYTE PTR [ebp+0xc],0x0` = a `char`/`bool` parameter; an
  `int` one gives `cmp DWORD PTR` (`0x403f80`). Same for word args (`short`).
- **1-bit bitfield reads** `mov al,[..]; shr al,0x7` (or `shr eax,9; and al,1`) only come from bitfields;
  `(unsigned char)x >> 7` gives `movzx eax; shr eax,7` (pool flags `0x403f40`, `0x5b6200`).
- **Mask before shift for a flag argument** (`0x63af90`, `0x696e50`). For `and cl,4; shr cl,2`,
  compare a one-bit `signed char` field with zero. A set bit reads as -1, so the comparison
  matters. An unsigned bitfield gives `shr cl,2; and cl,1`. Even `((unsigned char)x & 4) >> 2`
  becomes shift first by `dop2_PreLowerGlobalOpts` in the c2scope IL trace. See `AnimCloneFlags.h`.
- **`||` chains:** several `jcc` to one target, then `xor al,al; ret` / target `mov al,1; ret` is
  `if (a != x && a != y ...) return false; return true;` (`0x5b5f10`); `return a == x || ...` style also
  works when the layout matches. A shared epilogue with different `al` per path = one `return` per path.
- **Same-TU tail calls get inlined:** `X::f() { Base::f(); }` compiled with `Base::f` defined in the same
  file jumps straight to Base's callee; the original's `jmp` to `Base::f` (0x4cf530 -> 0x4ce3d0) means the
  two were not in one TU or not inlinable. `./match` masks it; relocs.py catches it.
- **Operand order of commutative x87 ops** with two memory operands (`fld A; fmul B`) is invisible to
  `./match` (both relocated); relocs.py flags `A * B` vs `B * A` (`0x578d80`).
- **`delete[]` on POD compiles to `??3` (operator delete)** in MSVC 10, but the original calls
  `0x8533b5` (`mov edi,edi; ... jmp 0x8534bd`, i.e. `??_V` forwarding to `??3`) at those sites: the bytes
  match, the call target does not (relocs.py consistency MISMATCH). **Fix:** declare it – `#include <new>`
  (or `void __cdecl operator delete[](void*);`): without a declaration MSVC 10 maps `delete[]` and even an
  explicit `operator delete[](p)` to `??3`; with one, both call `??_V` (2026-11 harvest3, `0x4d1950`).

- **Task Clone slots are `return new X(field_a, field_b);`** with X's ctor visible in the TU: MSVC inlines
  it, loads the fields before the base ctor call (right-to-left argument order) and adds the EH frame
  for `new` (`0x4986e0`). The class must declare every pure slot it overrides or `new` won't compile.

- **Counted loop with a separate down-counter** (`mov eax,offset arr; mov ecx,N; ... add eax,S; dec ecx; jne`) came from a
  pointer walk `T* p = arr; for (int i = 0; i < N; i++, p++)`; `arr[i]` indexing gives `[eax+arr]` with `cmp eax,N*S`
  instead (`0x46f800`). Small constant loops written as `arr[i]` get fully unrolled by this compiler where the original
  kept the loop (`0x479fe0`, unresolved).
- **Loop guard `je` instead of `jle`** before a down-counted loop = unsigned counter/bound (`0x44bb30`).
- **Shared terminator after two copy paths** (`GxtStrncpy`, `0x6cb690`): keep the null-source fill and the copy in an if/else with one terminator store afterward. Read the source byte into a local and break on zero inside the copy loop. Together these shapes reproduce the original's register allocation and branch layout.
- **Text lookup call order** (`0x6cd9d0`, `0x6cda20`): compute the hash in its own statement before passing it to the table search. This makes MSVC call the hash function before loading the search bounds. In `0x6cda20`, scope `#pragma function(memcpy)` to the lookup to reproduce the out-of-line CRT call.
- **x87 normalization guard** (`0x5b3380`, `0x5b33f0`): use an early `lenSq <= 0.0f` fallback. Negating a greater-than comparison changes the branch and the behavior for unordered comparisons.
- **Inline a search that returns the first hit** (`GetSimplestActiveTask`, `0x6adb90`): return the selected pointer directly from an inline helper. Breaking out of the loop with an index and then selecting the pointer emitted an extra bounds check.
- **Separate range comparisons** (`WorldRemove`, `0x57c480`, and `UpdateCompareFlag`, `0x48af00`): split the lower and upper guards, then put an `__assume` of the already-proven value range between them. MSVC preserves both comparisons. Use a bound guaranteed by the value's type or mask.

- **x87 intermediates are rounded only at casts/assignments:** `fstp DWORD [tmp]; fld DWORD [tmp]` between
  float ops means a float temporary or a `(float)(a - b)` cast in the source; a plain float expression stays on
  the x87 stack (checked with test compiles; `fsubrp st(i),st` in objdump is Intel `st(i) = st0 - st(i)`). The `<math.h>` calls (`sqrt`, `sin`, `atan2`, ...) are `call __CI*` with the
  arguments on the FPU stack.
- **STL pointer copy:** `sub; sar 2; lea esi,[eax*4]; ... call memmove; add eax,esi` is
  `int n = last - first; return (T*)((char*)memmove(dest, first, n * sizeof(T)) + n * sizeof(T));` – without the
  local `n` (or with a signed `* 4`) the multiply becomes `add esi,esi` twice (`0x4ff9d0`).
- **Dtors with a body and an out-of-line base dtor** (`fs:0` frame, own vtable store, body in state 0, state -1,
  `call ??1Base`) are a plain `X::~X() { body }`; the frame, vtable store and base call are implicit
  (92 CTask-family dtors, `0x686550`). Clone slots that call the class's ctor out of line are
  `return new X(field_a, &field_b);` with the ctor only declared (`0x6c0bf0`).

- **x87 compares** (`fcom/fcomp/fcompp/fucompp; fnstsw ax; test ah,N; jcc`): MSVC loads the **left** operand first, so
  `a OP b` compares st0 = b against a (fcompp: st1 = a; `fcomp mem`: mem = a). The mask + jcc give the exact (NaN-correct)
  relation of st0 to the operand, so `a >= b` and `!(a < b)` compile differently: 0x41 je = `st0 > src`, jne = `!(st0 > src)`,
  jp = `!(st0 <= src)`, jnp = `st0 <= src`; 0x05 jnp/jp = `st0 < src` / `!(..)`; 0x01 je/jne = `st0 >= src` / `!(..)`; 0x44 jnp/jp =
  `==` / `!=` (fucompp). Checked with test compiles (2026-11 harvest4).
- **`(float)u` of an unsigned** is `fild; test r,r; jns L; fadd DWORD [2^32]; L:` (a QWORD constant: `(double)u`); `0x47a110`.
- **Clone slots whose inlined ctor calls a base ctor with arguments** (`push ..; mov ecx,esi; call <base ctor>; mov [esi],vt`):
  `X() : CTaskSimpleRunAnim(0, 143, 4.0f, 412, "Cower", 0) {}` inline in X, the base ctor only declared with a `// 0x` comment;
  pushed zeros come from the null-test register, string pushes are literals (`0x4936b0`, 24 such, `clone4.py`).

- **`mov eax,1` / `xor eax,eax` for a bool function** (callers `test al,al`) comes from `return a < b;`,
  not from `if (a < b) return true; return false;` (that gives `mov al,1`). CEntity `0x544060`, `0x5429a0`,
  `0x543f10`.
- **Inlined `new` of a node with a 1-member ctor** (`call alloc; test; je; mov [eax],x; jmp; xor eax,eax`):
  `T* p = (T*)Alloc(n); T* q; if (p) { p->item = x; q = p; } else q = 0;`. Plain `if (p) p->item = x;`
  falls through instead (`0x542ec0`, `0x542f60`, CreateRwObject `0x543600`).
- **Entity position read twice** (`lea ecx,[m+0x30]` / `lea eax,[this+4]` on both paths) is two separate
  `(m_matrix ? m_matrix->pos : placement)` expressions, one per coordinate (GetPosition inlined,
  `0x544d30`); a single `p = &m_matrix->pos; if (!m_matrix) p = &placement;` gives the
  `lea ecx,[eax+0x30]; test eax,eax; jne` form (`0x544b50`).

## Idioms seen in this codebase

- COM release: `if (p) p->Release(); p = NULL;` (NULL store outside the if).
- Original bugs are reproduced and marked `// sic` (uninitialised handle `0x4f2d40`, wrapping clamp
  `0x4e6be0`).

## Imports and third-party calls

- DLL imports via import-lib thunks (`call rel32` → `jmp [iat]`, e.g. vorbisfile at ~`0x84c83c`):
  declare plain `extern "C"`, not `dllimport`.
- Windows API: real SDK headers (`dllimport` → `call [iat]`), as the original.
- QuickTime: cdecl glue stubs (`mov eax,selector; jmp [dispatcher]`), declared in `include/qtml_min.h`.
- **Early-out guards as separate `if`s; bool returns as `x ? true : false`.** Pad button readers
  (0x5508a0, 0x551040, 0x551bf0: `cmp; je; xor al,al; ret; cmp; ...`) match only with one
  `if (cond) return false;` per guard (not `a || b`), and `return w ? true : false;` gives the
  `cmp word,0; setne al` form, where `return w != 0;` gives `xor eax,eax; cmp ax; setne`.
- **Nothrow inference needs the callees in the same TU.** A static initializer (or ctor) whose callees
  are defined earlier in the same file gets no EH frame / fewer unwind states (0x89ab30 matched only
  with the global next to the record ctor/dtor and `Init`; an empty out-of-line dtor in the same TU
  also drops the atexit registration, 0x899e40 needed the global in another file).

## Seen in CPhysical (2026-11, match-physical)

- **`mov eax,[flags]; shr eax,N; test al,1`** for a single flag bit came from a bool conversion:
  `if (!(bool)((m_physicalFlags >> 28) & 1))` (also `(char)`/`(unsigned char)` casts); a plain
  `(x >> 28) & 1` or a 1-bit bitfield gives `test DWORD PTR [..],0x10000000` (`0x554450`, `0x5543a0`).
- **Argument registers swapped** (`mov eax,[esi+0x14]; lea ecx,[..]` in the original, ecx/eax in ours)
  before a call to an out-of-line matrix helper: the original called it through an inline wrapper.
  `RotateVector(m, v)` / `m * v` (Matrix.h, inline around the by-value `MulRotation_5b3260` /
  `MulPoint_5b3320`) fixed it (`0x557ce0`, `0x554080`, `0x553a40`).
- **Result temporaries sharing a slot with a later local** = the callee returned by value; a named
  out-pointer local never shares. Hence the by-value declarations next to the pointer ones in Matrix.h /
  Camera.h (`MatrixMul_5b2590` returns `CCamMatrix`, whose dtor gives the original's EH state for it).
- **A function defined later in the same file gets inlined** where the original calls it: wrap its
  definition in `#pragma auto_inline(off)` / `(on)` (bytes of the function itself unchanged; `0x5600f0`).
- **EH states in a ctor/dtor without visible members** = a member with an inline ctor/dtor: CPhysical's
  `CEntryInfoList` at +0xb0 (`first = 0` / `Flush()`) made `0x553420` and `??_G` `0x5558a0` match.
- **`float` param stores to the caller's dead argument slots** then copied to a local vector come from
  separate float temporaries: `float hx = v.x * 0.5, ...; CVector half = { hx, hy, hz };` (`0x555210`).
- **A result temporary sharing the slot of a later local** (the pointer form `*Multiply3x3_MV(&tmp, ..)` in an
  `if` branch): pass that later local itself as the out pointer, through an inline wrapper
  (`com = *RotateVectorTo(&r, *m_matrix, centre)`, Matrix.h); `r` is then overwritten. With
  `unsigned flags = m_physicalFlags; if (flags & 0x10) return;` this matched 0x553a40 / 0x554080
  (permute.py found the flags local).
- **A member re-read after float stores** (`mov eax,[esi+0x40]` again) = the stores went through a pointer
  (`CVector* ms = (CVector*)m_moveSpeed; ms->x += ..`): the compiler then assumes they may alias
  (`0x553b20`, `0x555210`). Loop `while (n) { void* s = n->sector; ..; n = n->next; }` fixed a register
  choice in `0x55e910`.
- **`fldz; fcomp st(N); fnstsw; test 0x41; jne; fchs`** on a value not stored first = an ABS macro over the
  whole expression: `float g = f / (m * vn) < 0.0f ? -(f / (m * vn)) : f / (m * vn);` (CSE'd; `0x554ff0`).
  A `float x = expr; if (x < 0) x = -x;` stores x first.
- **min written as a ternary** `float step = gTimeStep < 3.0f ? gTimeStep : 3.0f;` gives `fld 3; fld ts;
  fcom; jp; fstp st(1)`; the `step = 3; if (ts < step) step = ts;` form stores 3 first (`0x554ba0`).
- **A pool node's `new` + ctor + list insertion inline** (`if (p) p->item = this; else p = 0;` around
  `call new`, an EH state around the outer `new`): class `operator new` / ctor / `InsertItem` inline in
  the shared headers (PtrNodeDouble.h, PtrListDouble.h, EntryInfoNode.h, EntryInfoList.h; `0x555980`).
- **Two adjacent byte members zeroed with one `mov WORD`** made the ctor pick ebx (byte-capable) for its
  zero register: +0xb8 / +0xb9 of CPhysical are two bytes, not a short (`0x5531f0`).

## Fixes that worked repeatedly in the small-function pass (2026-11-28)

- **Float constants are literals, not externs.** An `extern float g_8a....; // 0x8a....` for a value in
  .rdata (0x8a0000–0x913cde) makes MSVC emit `fld g; fcompp`, where the original has `fcomp [mem]`.
  Write the literal (`150.0f` for a dword, `0.5` for a qword). A double that holds a widened float
  is `(double)40.743664f`. A one-off script did this automatically for 122 functions.
  Constant-first compares (`if (0.5 > g)`) gave `fld g; fcomp qword [c]`.
- **`shr al,N; test al,1` flag tests:** copy the field into a local, then `unsigned char b = f >> N; if (b & 1)`.
  A plain `f & (1<<N)` folds to `test byte,mask`.
- **Pool slots:** type the flags as `PoolFlags*` and use PoolIsFree/PoolSetFree/PoolSetId (include/Pool.h).
- **16-bit constant stores** that MSVC hoists into a register (`mov edx,0x1ff`): write them as two byte stores.
- **Hidden struct return:** a 12-byte result returned in the eax hidden pointer is a by-value struct return,
  not an out parameter.
- **Float→byte conversion:** `(unsigned char)(x * 255.0)` stored through an `unsigned char*` gives an inline
  fistp; an `int : 8` bitfield store calls `_ftol2`.
- Solved later (see "Small-function retry round 3"): `mov eax,1 / xor eax,eax` tails with three epilogues
  (a `bool` function ending in `return a && b;`), and u16 decrements (`add word,0xffff` = `--` on an `unsigned short`).
  Still open: plain register swaps; vptr stores in the middle of a ctor (probably an inlined base ctor).

## Register swaps: what flipped which register (from git history, 2026-11-29)

Same instructions, two registers exchanged. Levers that **worked**, most reliable first (n = functions
in history; the measured inert/active tables in "Register allocation" above still apply):

- **A loaded pointer reuses the dead base's register only through a named local** (`0x67afe0`):
  `CMatrixLink* m = e->m_matrix; F(m, ...)` gives `mov edi,[edi+0x14]; push edi` like the original;
  `F(e->m_matrix, ...)` loads into a fresh `edx`. Reassigning the base variable works the same.
- **Read the value into a local inside the branch that uses it** (n=2): `if (a && !f) { void* c = m_rw; Use(c); }`
  instead of `Use(m_rw)` gave the original's esi/ecx reuse for the reloaded field (`UpdateRpHAnim`, 7c83c39;
  the same function went 62% -> 97% earlier from `bool r = false; if (a) r = ...;`, cd00213).
- **Min/clamp through a copy** (`n = left; if (length < n) n = length;`, n=1): `left` gets esi, `this` edi
  (`0x5123d0`, 9a9b120). That version reversed the first min's arms. The later-clamp rewrite above
  preserves the original order and matches.
- **Re-read the destination from the object** (n=3): `*(char**)(this+0x20) = (char*)new char[n]; strcpy(*(char**)(this+0x20), s);`
  instead of a `char* s` local swaps the pointer registers (`0x4cf260`, `0x4d18f0`, 9b928b5).
- **Zero in a register / byte-capable register:** two adjacent byte members zeroed by one `mov WORD` make a ctor
  pick ebx for the zero (`0x5531f0`); `struct { T v; } zero = {};` gives the `xor ebx,ebx` hoist (`0x50e130`).
- **Operand order and constant side** swap which operand sits in eax/ecx (n=6, see the next section):
  `sides == blocked`, `r->right > right`, `0.1 < speed`, `x-first` dot product.
- **Declare/define a local inside the loop** instead of before it moves a register contest (`0x67ed50`: `CPed* ped = (CPed*)p;`
  moved into the loop, 2decf0d).
- **Bias the base pointer** of a record loop (see below): changes which register holds the cursor vs the index.
- Still don't flip anything (confirmed again): variable type, loop spelling, `(void)x`, where a local is declared when the
  contest is outside loops.

## Seen in the matching history (2026-11-29, ~45 commits read, ~20 diffs)

Counts are functions/commits where the change was shown to matter.

- **Compare direction / operand order** (n=9): `if (r->right > right)` for `if (right < r->right)` (`CRect::Include`, 9b928b5);
  `if (hash <= k) hi = mid - 1; else lo = mid + 1;` for `if (hash > k) lo = ...` (`0x6ccf30`); `sides == blocked`,
  `lateral > right * c` for `right * c < lateral`, `above > g` (`0x67d290`, `0x67ed50`); `0.1 < speed` (`0x55e970`);
  `if (imp < m) imp = m;` after `m = -m` instead of `-m` in the test. A `>` against `<` flip changes `jbe/jae` arms and
  which operand is loaded first; try both before anything else. `cmp` direction also tells you the signedness
  (`unsigned size = FileGetSize(f)` gave `jbe` where `int` gave `jle`, `0x4ff2d9`).
- **Early returns vs one condition** (n=3): `if (p != -1 && Reg(..) < 0) p = -1; return p != -1;` for the three-return version (`0x5b3be0`);
  one return at the end with the value assigned per branch (the original keeps it in a register, `GetCollisionSubSteps`).
- **Pointer-biased loop over records** (n=4, the most reusable idiom): when the original's stores are at odd negative
  offsets (`mov [eax-4],..`; `[eax+0xd]`), start the cursor at the 2nd field: `char* e = base + 4; for (i..; e += stride) { *(int*)(e-4)=0; ...}`,
  and keep the stores in the original's order (`0x5d4ad0`, `0x46f930`, `0x479fe0`, `0x476180`). Counting down (`for (i = 8; i; --i)`) also appeared.
- **Statement order of two stores** (n=3): `g_pfn = f; counter = x;` against the reverse (`0x57a5b0`); ctor field order `loadState, next, prev`
  (`0x407630`); brute-force with permute.py when more than two (`0x5531f0`).
- **Post-increment as index and `x - 1` as the result** (n=2): `arr[n].a = ..; arr[n++].b = 0; return n - 1;` for a cached index local
  (`0x45e5b0`, `0x404810`); the cached-local version loads/stores differently.
- **Class-specific `operator new[]`** declared on a tiny struct binds `new T[n]` to the CRT entry the original calls (`0x404810`, `0x852ef2`).
- **Component-wise statements, not aggregate init** (n=5): `a.x *= s; a.y *= s; a.z *= s;` or `lateral.x = ahead.x + lateral.x;` for
  `CVector v = {..}` initialisers, and a float local between steps (`float k = rand() / 32767.0; k = k * 0.4 - 0.2;`) for one expression
  give the original's rounding points and temp reuse (`0x67ed50` 14.9 -> 99.4%, `0x55e970`, `0x67d290`).
- **Float literals, not extern constants** (n=3, now 250+ functions by script): `* 2.0f`, `0.35f`, `32767.0`, `16.0f` for `g_8a....`
  externs (`0x67ed50`, `0x4d3c7e`). Single rounding: `(float)fabs((double)x)`; the float `fabs` overload rounds twice (`0x67d290`).
- **Branch-local temps and per-branch recomputation** (n=4): compute the value in each arm (`top = origin->z + height` in the three
  roof-height cases), re-read `vehicle->m_matrix->right` at each use, instead of hoisting; the frame size (0xc4) tells which.
- **Case order = source order** (n=3): `ObjectDamage` 15 -> 39% by moving `case 200/202` first; `Process2dEffects` cases laid out 3, 1, 7, 6, 10, 0.
  A `switch` the original compiles to a down-counting `do { switch (--pass) {..} } while (pass)` is that source (`0x55de60`).
- **Clamp spelling** (n=2): `cx = x <= 0 ? 0 : x; cx = cx < 0x77 ? cx : 0x77;` for two `if`s.
- **Vector divided by a scalar, read through the call's return pointer**: when the original calls a vector function (`CrossProduct`) and then computes `1.0f / d`, then reads the result with `fld [eax]`, write an inline `Div(const CVector& v, float d) { float inv = 1.0f / d; return CVector(v.x * inv, ...); }` and pass the call straight in (`CPhysical::ApplyForce` 0x553b20). A `const CVector&` local copies the result to the stack; `* inv` computed first moves the division before the call.
- **Index helper with separate masks**: `x &= 15; y &= 15; return arr[x + y * 16];` (Android `CWorld::GetRepeatSector`) instead of `arr[(y & 15) * 16 + (x & 15)]` fixed the loop's register choices (`CPhysical::Add` 0x555980).
- **Running min/max through a spilled float temp** (`fld g; fld v; fcom; test ah,0x41; ... fst [ebp+0xc]; fld [ebp+0xc]`,
  one global store per pair): Android's `CMaths::Min/Max` as inline `if (a < b) return a; return b;` called as
  `g = Min(g, v1); g = Min(g, v2);`. A ternary, a named temp or a nested call gives other compare
  directions or extra global stores (`COccluder::AddEdge` 0x73c2d0: 59% -> 87%).
- **A `MAX(a, b)` macro whose second operand the original evaluates twice** (compare, then recompute in
  the taken arm): read the matrix through the member each time (`m_matrix->right`, as Android's
  `GetMatrix()`), not through a `CMatrix* m` local. With the local, cl evaluates the operand once
  (0x70ad60: 28% -> 98.9%). Write the macro as Android's `((a) > (b) ? (a) : (b))`.
- **`id -= base; ... f(id + base)`**: an index the original subtracts in place and adds back for a later
  call (`sub esi,0x4e20` ... `add esi,0x4e20; push esi`) is source that reuses the variable. A separate
  `int txd = id - base` keeps both registers (RemoveLeastUsedModel 0x40e1a0: 59.7% -> 96.4%).
- **Zero registers of an inline `Clear()` swapped** (`xor edi` / `xor ebx` exchanged): a chained
  `a = b = c = d = 0;` for the first fields changes the order in which cl creates the zero temps
  (ReconcileTwoControllersInput 0x550010).
- **`fld st(1); fmul [y]` against `fld [y]; fmul st,st(2)` in a component-wise `*= b`**: scale through a
  `CVector&` with `operator*=` (`CVector& tr = *(CVector*)out; tr = ...; tr *= b;`) instead of three
  `out[i] *= b` (UpdateCompressed 0x4dae90).
- **Inline helper returns a pointer, not a reference** (`PosOf(e)` = `m ? &m->pos : (CVector*)&placement`; `0x5b8ae0` MATCH, 9f311a4):
  a reference form re-materialises the null test per use.
- **`bool` return type on callers' `test al,al`** (n=1, many callers): `IsStaticOrWaitingForCollision` 0x468240 `int` -> `bool` fixed the tests in `ObjectDamage` (4f91f65).
  Same for member widths: a byte field (`+0x144`) read/stored as a word merges two stores (58f0524), `unsigned char value` in a list entry (`0x4a3090`).
- **Real ctor/dtor instead of a hand-written call** (n=4): `~CMatrix`, `CMatrix(const CMatrix&)`, `CEventDamage` with a `bool` last argument (`movzx`),
  zero `CVector` temporaries in scope (5b5447a, f6fe743, 8d80d0a).
- **Object pool `New()` via the Pool.h accessors** (n=6, 0x41a920, 0x4d3810, 0x567d20, 0x567da0, 0x568750, 0x405aa0): `PoolIsFree/SetFree/SetId` in a
  `do { } while (!PoolIsFree(..))`, not hand-written flag bit twiddling.

## Big hand-written function bring-up: `CCamera::CamControl` (0x536010, 14 KB; 2026-11-29)

15.4% -> 13.7% bytes but size gap 5794 -> 848, instruction alignment 0.52 -> 0.82, calldiff 14 lines -> 1: the byte % is
meaningless until the structure lines up; track mnemonic alignment (difflib over mnemonics) and the call sequence instead.

- **Previously unwritten branches were 5.9 KB of the gap**: the two garage / cull-zone camera setups (`0x5363cc`
  vehicle, `0x537271` ped, plus the ped's second "between the two doors" part at `0x537959`). Callees there:
  `CGarage::Func_44d210(&door1, &door2)`, zone `0x75fea0(&out)` (centre), `0x406ec0` (Magnitude2D), `0x410120` (GetMatrix,
  `->right`), `0x582a50` (GroundZ), `0x583820` x2 (line of sight, args `1,0,0,0,0,0,1`), `0x5b3380` (Normalise).
- **Invented helpers must be `__forceinline`** (`Approach_536`, `ApplyMode_536` were calls): the original inlines them and
  that also restores the `0x568cf0`/`0x568e60` counts. A clamp helper that takes the target by `const float&` (not by value)
  reloads `[esi+0xd8]` at each use like the original; keep the step in the FPU (`double v = gTimeStep * (double)0.12f + *cur`),
  no `float step` local; `if (*cur < target) { increase } else { decrease }` gives the original's fall-through order.
- **`if (a != 1) { A; goto done; } B; C; done:` vs `if (a == 1) { B; C } else { A }`**: the original lays out the `== 1`
  arm first (the `!=` arm is the forward jump target). Alignment 0.756 -> 0.795 from that alone (`0x538719`/`0x5392ab`).
- **Small vectors returned by value** (`VecAdd/VecSub/VecScale` as `__forceinline` returning `CVector`) reproduce the
  original's temporaries and stack moves for `V = q + W * r` / `V = q - W * r` (0x536542..0x5366f5): +100 bytes, closer shape.
- **`switch (zoom) { case 1: ..; case 3: ..; default: .. }` with one `char* ac = AC(0)` base** gives `dec eax; je; sub eax,2; je`
  and a single `imul` for the base; a nested `?:` re-derives the base per arm (0x537000).
- **Two `call; jmp done` tails with the same argument are merged by cl** (`0x539293`/`0x5392a1`, `0x53939f`/`0x5393d4`:
  the original keeps four `StartTransition` call sites, ours merges to two). Not solved; try a different argument expression per site.
- Constants: `qword` operands holding widened floats are `(double)0.7f`, `(double)2.1f`, `(double)3.1f`, `(double)0.2f`;
  exact doubles `3.75`, `13.0`, `0.5` stay plain.
- **Round 2 (0x536010)**: an abs of fields re-read at each use (`#define ZABS(i) (((short*)zone)[i] < 0 ? -((short*)zone)[i] : ((short*)zone)[i])`,
  terms in the order `2,4 > 3,5`) reproduced the original's reload of the stored `zone` slot AND fixed the frame (0xc4 -> 0xc0), gap 848 -> 566.
  A scalar `V.y`/`V.z` via float temps, `V.x` straight into the vector, matches `V = q + W*r`. `if (LOS1) A = V; else { recompute; if (LOS2) A = V }`
  written as `bool clear = LOS1; if (!clear) {...; clear = LOS2;} if (clear) A = V;` shares one copy like the original (alignment +0.01).
  Not tried to fixpoint: moving `bool found` to function scope (+4 frame), `C = tmp` via a fresh `CVector` (+0x10 frame; reusing `W` as the temp +4).

- **Android pass (2026-12-14)**. The two garage paths share the door centres, front, garage centre, player
  and camera positions and door index in Android's `Core/Camera.cpp`. Sharing those locals gained 63 exact
  instructions and lost 10 against the same code with separate locals. The scripted cut assigns the active
  mode directly. Moving the mode and reset stores out of `ApplyMode_536` let each cut keep its own order.
  The first pass gained 469 and lost 91 against the previous Steam source (2,806/4,019 exact).
- **Follow-up**. In the fixed-mode branch put `if (!m_bTransitionState) StartTransition(...)` first.
  The opposite order merges the normal call at 0x539293 with 0x539238. This restores all six sites.
  An explicit false flag and conditional true store for the jetpack test recovers the use of BL at
  0x5387c6. The active camera index survives the heading call at 0x53885b. Writing out all three
  jump cuts as in Android gained 12 exact instructions over the helper with the same logic.
  With the garage and vector changes the pass gained 215 and lost 76 (2,945/4,019 exact).
- **Call sites and heading precision**. Guarding `SetCameraDirectlyBehindForFollowPed` with
  `if (restarted)` immediately after setting the flag keeps the call at 0x539716. MSVC removes the
  test after deciding whether to inline. Copying the forward vector by value in the callee also
  keeps the call but breaks the standalone match at 0x518480. Giving the requested mode internal
  linkage as suggested by Android's static `ReqMode` recovers the reloads around the scripted cuts.
  At 0x537af4 load the door distance into a float before scaling the direction. At 0x53887f and
  0x538b70 use `cur + (double)PI` and likewise for subtraction to avoid an extra float round trip.
  This pass gained 302 and lost 78 exact instructions. Size 14,256, all 169 direct calls accounted
  for, aligned relocation differences zero. Shape still differs by 41 missing and 36 extra.
  The frame grew from 0xc4 to 0xc8 against 0xc0. The remaining differences include the mode in DI
  around 0x537c1a–0x538262 and the branch layout for the fixed camera around 0x537eb3.
- **A visible callee can still be called out of line.** Android defines GetWeaponFirstPersonOn
  in Camera.cpp. Moving the matching 0x516350 body there preserves both calls and keeps DI live
  across 0x537c95. In isolation this gained 103 exact instructions. The effect of making
  0x516050 visible also depends on how the caller reads the car zoom (see below).
- **Garage locals.** The pedestrian path consumes the first pair of door pointers entirely inside
  the garage branch. Declaring them there lets the stack packer reuse their slots at -0x8 and
  -0x2c. The vehicle path needs both pointers after the branch. Stage the scaled exit vector
  before selecting the entity position in both paths. With Android's vector differences for
  aiming and the shared two-player cut store at 0x5389bf, this pass gained 637 and lost 124
  (3,682/4,019 exact). Frame 0xc0, 72.1% slots, shape 13 missing / 15 extra, zero aligned
  relocation differences. Of the 337 remaining instructions, 208 differ only by slot. Start
  with the vehicle door pointer at -0x44 and the cluster through -0x74. The original rounds
  the converted zone dimension through memory at 0x5365e4 and 0x537468 before doubling it.
  The active-camera bases stored at 0x537c92 and 0x5387f7 both belong at -0x44. Ours use
  -0x8 and -0x2c. In the c2slots replay, preventing those two spills from sharing with
  vehTarget and pedTarget moves both to -0x44, doorIndex to -0x48, zone to -0x4c,
  cameraBase to -0x58 and garageCenter to -0x64.
- **Share the index across the two aiming paths.** Each path still assigns the active index
  independently. Giving the assignments one local lets MSVC combine the two scaled camera
  bases into a four-use spill, putting it at -0x44 and recovering the other slots predicted
  above. This gained 133 and lost three exact instructions. Slot agreement rose to 89.2%.
  The remaining 78 slot differences include the zone calculations at -0x68 and the door
  vector at -0x74. Our stack packer puts the 12-byte vector first (50 uses vs 14 for the
  four-byte slot). Scaling the vector into a temporary changes which variables share it.
- **Retest visible callees after changing locals.** With 0x516050 (Android WellBufferMe)
  visible, taking a copy of the car zoom for the first comparisons and testing m_nCarZoom
  directly against 4 recovered the DI reload at 0x536b43. This gained another 11 net.
  Negating the timeout test recovered the branch at 0x536f6c. Together these changes reached
  3,824/4,019 exact with the original 14,256 bytes and 0xc0 frame.
- **Check the first few stores and the register choices together.** Initializing modeChange
  and cullZone before reading the active index and saving the previous target before clearing
  0xbfc070 restored the order at 0x536054–0x536062 and three vehicle zoom instructions.
  At 0x53604b the compiler now emits a load and test where Steam compares memory directly.
  The extra byte offsets the byte saved by naming the pad pointer at 0x53935a. Direct
  m_TaskMgr access recovered 0x536e81 and 0x5381d5. This pass gained ten and lost one,
  reaching 3,833/4,019 exact (36.83% bytes). The two-player cut still loads BX twice
  before 0x5389a5 where Steam compares memory and loads CX at 0x5389c3.
- **Overlapping garage vectors.** Both Android DWARF files distinguish `PlayerPosition`
  (Camera.cpp:8973) from the aiming block's `PlayerPos` (10016). Giving those two
  locals separate lifetimes and moving the pedestrian door direction out one
  scope lets MSVC pack the garage vectors. Use sibling scopes for the zone
  center return buffer and the exit test so both can occupy ebp-0x14. Naming
  the active index before setting the door number also restores the scratch
  registers through the pedestrian exit test. Stack agreement went from 89.2%
  to 98.7% with the frame unchanged at 0xc0.
  In the vehicle test, compute `maxZoneDim + maxZoneDim` once and reuse the
  scalar for both vector multiplications. This keeps the float round trip
  at 0x5365e4 and the scale at ebp-0x2c. The combined changes gained 136
  instructions and lost five (3,969/4,019 exact, 75.22% bytes). The remaining
  11 bytes come from two BX loads, shorter register comparisons and an extra
  jump after 0x5389ad.
- **Internal linkage also affects instruction scheduling.** Android's
  `ThePickedArrestMode` (Camera.cpp:8965) is a static local. Giving the
  corresponding file-scope integer at 0xbfd4ac internal linkage lets the
  active-camera load and multiply at 0x53810c precede the mode assignment
  to EDI and the store at 0x53811b.
  Changing the source order of the stores alone did not reproduce that sequence.
  Evaluating the aiming distance as x² + y² also restores the loads at 0x537dac.
  Together these gained four instructions without losing any (3,973/4,019).
  For the two-player cut, compare c2scope IL at `dop2_PreLowerGlobalOpts` and
  the first `FgDoEarlyLateFlowOptsOnce`. On the path with current mode 0x30
  and requested mode 0x31, the latter already jumps to the mode mismatch test
  at 0x538e20. Steam falls through to the next comparison at 0x5389af.
- **Check what the compiler knows about earlier calls before tuning registers.**
  Android defines `GetHeading` in Placeable.h. With only a declaration visible,
  the MSVC register allocator's IL has an `OPENTERLOAD` of the requested mode
  right after the heading calculation at 0x538866. Sharing the definition in
  Placeable.h keeps the actual call to 0x444b40, removes the two BX loads and
  restores the memory comparisons and CX load. This fixes 28 instructions and
  allows the Android control flow without a special jump out of the aiming block.
  Using `GetMode()` at each comparison until the follow-ped block also removes
  the five-byte jump at 0x5389af. Caching the mode earlier in the four-way
  test reintroduces the jump or an extra register copy. The result is 14,256
  bytes, frame 0xc0, shape 0/0, 3,999/4,019 exact (99.80% bytes). The remaining
  differences are eight x87 operand pairs and the two LEA/push pairs at 0x537287.
  Check branch targets separately even when the shape and instruction counts
  match. At 0x536af4 the cached zoom let MSVC skip ahead to 0x536b43 on the
  garage path. Reading `m_nCarZoom` for the zero test and using the cached
  value for the later comparisons restores the branch to 0x536b0c. Only the
  displacement byte changed in the code, leaving 28 differing bytes.
- **Check folded x87 loads as well as the sorts paired by c2scope.**
  At 3,999 exact, `c2.py 536010 solve sorts` paired 65 operations and
  reported five reversed adds. Three more differences were multiplies
  where one operand became a memory operand in the final x87 code.
  At 0x5365fe and 0x536688 Steam duplicates ST(0) and multiplies by
  the Y component in memory. Reading `exitDir.y` before `exitDistance`
  and expanding the first scale into a vector constructor fixes both,
  even though the second scale still uses the vector operator. Using
  `CamPos_536` for the first addition and `Set` for the two door positions
  keeps the later scale at 0x537af4 in order. The X addition at 0x53662a
  now has reversed operands. Net result is 4,001/4,019 exact and 24
  differing bytes, with seven x87 pairs and the door pointer registers left.
  On that build, `c2.py 536010 solve x87` pairs 72 operations, 65 already
  correct. The seven swaps account for 20 bytes in the compiled object,
  including the folded multiply at 0x537b05. The two vehicle multiplies
  are now included among the correct pairs.
- At 4,001 exact, `c2.py 536010 scratch --steps 3 --beam 6 --keep-known`
  suggests `ins:398` for the door pointers. The last word of the position
  passed to the garage test uses EAX at 0x537229 (pick 397). The next
  candidate is ECX, already holding the garage, so the two address loads
  take EDX then EAX. In this build, forcing just `scratch:t11362=eax`
  for diagnosis also restores the second load and both pushes. The next
  vector copy starts with EAX busy, so it still takes ECX. This isolates
  the four bytes at 0x537288, 0x53728a, 0x53728c and 0x53728e. The forced
  object is only a diagnostic. Naming the door addresses, changing their
  declaration order and introducing a named position before the garage
  test all left the same register order with stock MSVC.
- **A later local can change operand order earlier in the function.**
  On the same build, `c2.py 536010 solve x87 --n 1,2,3,4,5,6,7,8`
  predicted that eight extra frame symbols before `inGarage` would fix
  0x53662a and 0x5374ae. MSVC assigns keys to the caller's symbols before
  expanding the earlier vector operations. Spell out the three component
  stores for each zero vector around the sniper camera line-of-sight
  test and bind the active camera's front vector by reference at both
  heading calculations. The separate stores matter. Chaining them
  loses four exact instructions. Stock MSVC gained all eight predicted
  bytes, reaching 4,005/4,019 exact with 16 bytes left. The remaining
  x87 pairs start at 0x536a21, 0x537899, 0x537b02, 0x537b1c and 0x537b31.
  Refresh the scratch trace after changing symbols. Pick 398 now uses
  `t11371`. Forcing it to EAX still affects only the four door bytes.
- **Control which component the compiler sees first.** On the 4,005
  build the eight-symbol search found no improvement. In the ped garage
  path, computing the X product separately and using a reference for Y
  and Z fixes the multiply at 0x537b05. Naming the offset vector and
  writing the additions component by component fixes the two later
  adds. Put the offset first for X and the base first for Y and Z.
  At 0x537899, expanding the second door sum alone reverses the earlier
  sum at 0x5377d8. Expand both, binding the scaled vectors by const
  reference. These changes also allow the ordinary zero vector
  constructors and direct front reads again. The combined build gains
  eight instructions without losing any. At 4,013/4,019 only the Y
  addition at 0x536a21 (two displacements) and the four door pointer
  register bytes remain.
* For that last Y pair, `c2.py 536010 fields --at 536a21` traced the
  field of `cameraPos` to a post-inline allocation two keys after the
  scaled direction's Y. Reading Y explicitly with `cameraPos.Set` moves
  it earlier. The replay also flagged two multiplies at 0x53747b and
  0x537505, and the stock compile reversed both. Removing all four
  intermediate door direction copies and naming the adjusted height
  before `Set` preserves the multiply orders and the earlier X addition
  at 0x53662a. That leaves only four register bytes at 4,015/4,019.
* On the four-byte near miss, `c2.py 536010 realize why-scratch --pick 398` traced those registers
  back to the last word of the by-value position at 0x537229. A diagnostic
  run keeping EAX at pick 397 without advancing the cursor reproduced all
  14,256 bytes under the matcher's relocation mask. Stock cl rotated
  to ECX there, so the two door addresses get EDX then EAX. A useful trap
  when trying to insert a hidden pick is to store the garage test result
  in a short and use that value to clear both flags on the false path.
  The resulting `movzx` into EDX disappears after allocation and the door
  registers match, but the preceding vector copy swaps EAX and ECX. Check
  the whole interval from 0x537215 through 0x53728e and re-read pick IDs
  after each change.
* **MATCH, 14,256 bytes.** Reduce the two calls and intervening guards
  to a small function that reproduces the same vector copy and reversed
  door addresses. Compile hundreds of variants as separate functions in
  each unit and compare the entire interval. The successful edit was in
  the second argument, `m_pToGarageWeAreIn ? &d2 : &d1`. The outer test
  of the cached garage pointer already guarantees the true arm. Repeating
  the field read lets MSVC eliminate the branch but changes how it assigns
  the address register. The final trace has no scratch pick for `&d2`
  (EAX), leaving pick 398 to put `&d1` in EDX. Testing the cached local
  in the ternary instead failed. Stock cl changed only the four intended
  bytes of code across the unit.

### Resolve repeated call targets by their return values

At `0x6e7d16`, the bike damping code makes three calls to the same stat getter. Identify each by the multiplier applied to its return value. The apparent 209-byte gap between calls came from pairing the wrong occurrences. Decoding the x87 status test showed the first path requires both front suspension ratios to be at least one. Correcting the predicate brought the interval within eight bytes.

At `0x6ea9ff`, the second vibration calculation jumps backward to a shared pad call. Writing the call at the end of each source branch let MSVC merge the identical tails into one machine-code call. Keeping the rate in double precision through the clamp reproduced the original 175 bytes and 53 instructions before `GetPad` in length and count.

### Distinguish vector initialization from assignment after a by-value call

At the bike's three wheel-speed sites, the original copies three dwords from the address returned in `eax` before checking the contact entity. With `CVector wheelSpeed = GetSpeedAtPointV(...)`, MSVC can construct the result directly in the destination. Declaring the vector first and assigning the call result in a second statement restored the copies. In an isolated comparison the three call intervals went from 17 instructions each to 23 each, matching the original count.

At `0x6eae95` and `0x6eb030`, all three velocity components are loaded again between square roots. After staging the vector arithmetic, spelling out the second sum from the bike's float members at both sites reproduced the reloads and recovered the original `0x198` frame. An explicit double multiply in those sums had kept the square-root calls distinct while concealing the missing loads.

The bike's contact-normal block at `0x6e8c11` also illustrates how to distinguish scalar staging from an ordinary vector copy. Each of four negations stores x, y and z to separate stack slots, then reloads them into a contiguous vector. Naming the three float results in evaluation order and passing them by const reference to an inline vector-construction helper reproduced all 31 `fld` and 35 `fstp` instructions by count. Direct aggregate initialization was 81 bytes short across the block. The staged version was five bytes short.

### Check the counter width when a short loop gets unrolled

In `CBike::ProcessControl`, the original four-contact loop ends with `inc ecx`, `cmp cx,4`, and an unsigned backward branch. An `int` index made MSVC emit four copies of the contact-count increment. An `unsigned short` index restored one copy and brought the interval between the surrounding calls from 352 instructions to 225, against 228 in the original. The whole function had been exactly the right size before this change. Compare intervals between corresponding calls to spot size errors that cancel.

## `CBike::ProcessControl` (0x6e7b10), hand pass (2026-11-29)

- **Wrong constants hide in non-matching functions:** `relocs.py` only checks matched ones, so
  `* 2.0` / `+ 1.0` stood where the original has `(double)0.075f` / `(double)0.9f` (a behaviour bug).
  Compare the FP constants a big function loads against the original's, in order, before polishing layout.
  `tools/constcheck.py` does this for the whole tree in bulk, without alignment: `value` = the original
  never loads that value at all, `PRECISION` = a true double it never loads though it loads the same
  float (the literal needs an `f`, e.g. `0.1` for `0.1f`).
- **`fstp [t]; fld [t]` around a square** (`v*ts` and `(v*ts)^2` both rounded): an inline
  `float Sq(float x) { return x * x; }` reproduces both roundings.
- **Sum built in place** (`fld; fstp` straight into the call's temporary, no int copy): return a
  `struct : CVector` with a real constructor from the inline helper; an aggregate `CVector` gets
  an extra return copy.
- **`mov reg,[e+0x14]; lea ecx,[reg+0x30]; test; ... lea ecx/eax,[esi+4]` twice:** an inline
  position getter called once per argument (`f(Pos(this)->x, Pos(this)->y)`).
- **`fldz; fcom [x]; test ah,1; jne`** is `x <= 0.0f`; `!(x > 0.0f || ...)` gives `test ah,5`.
- **`fld [member]; fstp [t]; fld [t]` before a compare** (anim blend/time, gas pedal, moved distance):
  the original read the float through an inline getter, whose return is rounded through memory. An
  identity `inline float f(float x) { return x; }` around the read reproduced it (+1.1% alignment at once).
- **Look for wrong member offsets too:** a turn force applied at `centre + right` where the original
  uses `centre + up` (`[eax+0x10]`). Listing aligned instructions whose `[reg+disp]` differ finds these.
- **References to array elements** (`CColPoint& hit = m_wheelColPoints[i]`) make MSVC keep a base register;
  the original indexes each access (`m_wheelColPoints[i].normal.x`), folding the offset into the displacement.
- **`xor ebx,ebx` kept as a zero register** (`cmp eax,ebx`, `cmp byte,bl`): four `= 0` stores to an array
  caused it; `memset(a, 0, sizeof(a))` (inlined, no call) gives the original's `xor eax,eax` / `test`.
- **A misplaced call can originate in an earlier floating-point comparison.** The bike tests
  `m_previousCompression[3]` against `1.0f` four times. Putting the literal on the left in three
  comparisons, or in the first two, kept `fld1` out of the earlier damping branch at `0x6e7c71` and put the call to
  `0x4258f0` back after the damping power calculation. All four suspension reads survive.
- **A visible inline body can improve the caller even when MSVC emits a call.** In the bike
  push at `0x6e873a`, the declaration of `DotProduct` alone makes a second read of
  `m_matrix` reload the field after the call. The existing `DotProductInline` body lets MSVC
  keep the matrix in EDI and use `[edi+0x10]` for the force at `0x6e8774`. Check both
  the caller's relocation and the emitted helper. Here all 37 helper bytes match `0x410150`.
- **Test the lifetime of a whole vector when a frame is one float too large.** Using one
  `CVector wheelSpeed` across the three wheel passes recovered the original `0x198` frame from
  `0x19c`. Each pass assigns the vector before using it. For another body's contact speed,
  passing the returned vector directly to an inline subtraction or binding it to a local value
  keeps it alive through all three component reads.
- **Look for a vector copy on just one side of a dot product.** Between the turn-force and
  cross-product calls at `0x6eb2af–0x6eb30e`, the original reads the right axis from the
  matrix. Passing `m_matrix->right` directly removed six instructions and 18 bytes. The
  interval then matched the original's 27 instructions and 95 bytes.
- **Parallel regions:** splitting one big function into 4, then 8 address windows (one Sonnet agent each,
  own file copy, scored on its window + whole function) and 3-way merging kept ~90% of the summed gains.

## Big functions: fix shape before allocation (CBike::ProcessControl, 2026-11-30)

Byte, mnemonic and slot scores mix every compiler stage. In a big function an allocation tweak gets
undone by the next shape change, because frame keys and register priorities come from function-wide
use counts. Work in stages and score each stage on its own:

1. **Shape** (`tools/shape.py`; `--where` lists the places): compare the original and our instructions as order-free multisets after renaming
   registers, stack offsets, x87 stack positions, folds (`fop [m]` = `fld [m]; fop`), `fxch`,
   unconditional jumps and branch direction. Relocated operands compare as addresses (use the
   `masked` set from `match.extract`: those bytes are copied from the original by position and
   are garbage once code has shifted). Fix what remains at source level until it is ~0; write candidate spellings with `tools/variants.py` and score them all at once. Downstream
   scores drop meanwhile (exact 3494 -> 2858 here). That is expected.
2. **Allocation:** frame size, then colours: `tools/c2.py <addr> slotscore FILE...` (variants), `tools/c2.py <addr> want`, `c2trace.py slots`
   (per-element ours/original offset table at the end), `c2solve.py slots`, and
   `c2slots.py what SNAP EDIT` to see what one model edit moves before turning it into source.
3. **x87 / layout last.**

Compare the same original extent for every variant. A candidate 18 bytes short at
`0x6e7b10` cut the original's last call into three bogus instructions when the
comparison used the candidate's size. `shape.py` and `score.py` now both include
the return at `0x6eb3a3`. Check a net shape gain in the surrounding call interval
as well. Moving a block or a spill can cancel a difference elsewhere in the function.

For an extra `fld1`, use `tools/c2.py <addr> regs --all-classes --why _real@3f800000`
to see how the allocator costed the float constant. The double has the separate
name `_real@3ff0000000000000` even though both emit `fld1`. If the float has
two uses and zero benefit, inspect the blocks and `OPENTERLOAD` instructions with
`tools/c2.py <addr> il --at '@Spillcosts@12'`. The bike's rest-lean clamp paid
for one load on each outgoing edge of its first comparison. Both commands accept
`--src FILE` for tracing a variant with the same function name and build flags.

For a stack-colour conflict, use the order in which the compiler tried the
colours. The final frame sort can put a newly created colour before an older
one. In the bike's `_rearGrip` visit, `_forwardSpeed` already held a colour and
`_wheelSpeed` had yet to open one. `c2.py colours --elem _rearGrip` reads the
allocator's trials and reports the members present then.

Shape patterns found on the way (each verified on the original's code):
- **A flag read once and tested twice** (`mov cl,[m]; shr cl,4; and cl,1` ... `test cl,cl`):
  `bool tilt = (flags >> 4) & 1; other &= 0xde;` gets threaded into one test by
  `dop2_PreLowerGlobalOpts`. Reading `unsigned char tilt = flags >> 4;` before the unrelated store
  and testing `(tilt & 1)` in both `if`s prevents threading while CSE still shares the masked bit
  in `cl`, matching `0x6e8467` (+6/-0 exact, shape diff 25 -> 23).
- **`pow(float, float)`** (the `<math.h>` C++ overload) rounds the result through a temporary
  (`fstp t; fld t; fstp var`). `(float)pow((double)a, (double)b)` does not.
  The overload can also affect later x87 operand order. In `CHeli::ProcessControlInputs`
  (`0x6f9160`), using `fabs` and explicitly promoting the arguments of `pow` fixed both
  hover dot products. Keep the rounded float value when promoting a constant.
  `(double)0.98f` and `0.98` have different bits.
- **Two pointers stepped by the same stride** in one loop are merged by MSVC into base + invariant
  difference (`sub ecx,eax` ... `[eax+ecx]`, c2scope loopopt.md `lp_two`), whatever the pointer
  spelling. When the original steps both, the source had **one explicit pointer plus an index** for
  the other (`const int* src = g; int i = 0; do { dst[i] = *src++; ++i; } while (--n);`). A fully
  indexed 2-trip loop gets unrolled instead.
- **A value joining a multiply on the x87 stack from another branch** (`fld [m]; jmp` into the
  middle of an expression) is a `?:` operand, not a duplicated or goto-shared block. When the
  condition is tested once in memory, it was a flag assigned a constant in each branch
  (`locked = true; goto burn;` / `locked = false;` then `(locked ? a : b) * k`): constant
  propagation removes the retest.
- **Products stored, then scaled in place, then staged into a by-value argument**
  (`fstp [x]` x3, `fld [x]; fmul ts; fstp [x]` x3, `fld [x]; fstp [t]; mov r,[t]`) are a
  `CVector v = {..}` with `v.x *= s` ... and the argument built as `CBikeVectorC(v.x, v.y, v.z)`.
  Separate floats fold `x = a*b; x *= s` into one rounded product and add frame slots.
- **A single call after branches that only compute its arguments** (`jmp` to shared pushes): write
  the call once after the `if`/`else`. An `int` holding an `unsigned short` conversion avoids
  re-extending at the join.

Allocation, found on the way:
- **A missing 4-byte colour shifts every colour after it.** The original's top colours had 106 / 85
  / 55 references, ours 114 / 104 / 95 / 61: our extra colour was the intruder. Restoring one
  float local for the steering limit (`float target = adhesion / (fs*fs);`) brought the frame
  back to 0x198 and the elements at the original's offset from 62 to 134 of 196. Later, inspecting
  `[ebp-0x9c]` (`0x6e9061: lea ecx,[ebp-0x9c]`) showed the real 16th 4-byte colour is a single
  address-taken `float forwardSpeed` passed directly to `CalcDriveAcceleration` (rather than a
  short-lived `transmissionSpeed` copied into `forwardSpeed`). Combined with `CVector axles[2]`
  (so `_event` 24B joins `axles[2]` and `_springForce` 16B sits alone at `-376`, matching `-360`/
  `-376`/`-420`), inlining `gSurfaceInfos.GetAdhesiveLimit(&trialPoint)` into `adhesion` (`0x6e9611..
  0x6e9643`), and scaling burnout `imp` into `CBikeVectorC(imp.x * gTimeStep, ...)`, this reached
  **74.8% slots (`167/197`), `3572` exact, exact `0x198` frame (`33 colours T=413`)**, and
  eliminated the `+36`-byte disp32 drift at `0x6e7f72..0x6e809b` (`d5c73ab`).
- **Sharing a local across mutually exclusive branches breaks a density tie.** On `0x6e7b10`,
  `-84` (`_rearFirst`) and `-88` (`_brake`/`_impact`/`_alignment`/`_bias`) tied at 23 uses
  (`key=5750`). In the original, all three post-wheel `pow()` branches (`0x6ea35e`, `0x6ea3b5`,
  `0x6ea5ba`) store into `[ebp-0x54]`. Sharing one `float weight` across all three raised the
  colour to 29 uses (+54 net exact, `67.7% -> 71.1%` slots, `4235437`). Similarly, reusing one
  `float speed` for both `MagnitudeSqrInline()` and `sqrtf()` in the pad-rumble block (`0x6ea924..
  0x6eaa11`, `[ebp-0x4c]`) swapped `-76/-80` (+50/-0 exact, `63.3% -> 67.7%` slots, `40cf5e3`).
- `c2solve slots` edits are model knobs (`uses:#i=N`, `pos:`). "N more uses" usually means
  "visited earlier/later than element Q". `c2slots.py what` tells which single edit carries the gain.

## Stack slots (MSVC 2010 /O2), from `tools/stackmap.py` and small lab functions (2026-11-29)

- **An out-of-line call can still benefit from a visible body.** At `0x699d60`,
  both `d.MagnitudeSqrCall()` and `d.MagnitudeSqr()` call `0x406f30`. With
  only the declaration, c2 keeps the 12-byte vector separate from the two
  chat events. With the inline definition visible it reuses the vector's
  storage for the second event, reducing the frame from 0x40 to 0x34.
  Check `slots --explain-target` for a conflict before changing the types.
- **Output scope can change which temporary an event overlaps.** At `0x43d720`,
  the two GetForward buffers and the FindPlayerCoors buffer belong at function
  scope. Declaring them inside the scan loop lets a reply event reuse the last
  buffer. The frame stays 0x7c either way, but the wrong reuse moves the last
  vector out of disp32 range and shifts the rest of the function.

- The VS2010 SP1 back-end trace replays all 347 frame elements and 32 colours in the bike at
  `a0694d6`. A colour is one stack allocation shared by elements with compatible lifetimes.
  The packer visits elements by increasing size, then decreasing static use count, with ties
  broken by the first to reach that count in block layout order. It tries the newest compatible
  colour first. It can join when its size is at most twice the colour's size and no member conflicts.
  For a frame over 128 bytes it orders the resulting colours by decreasing integer
  `1000 * uses / size`. Equal keys can change order in the unstable sort. Declaration order
  and symbol number are absent from these sort keys.
- Hoisting a local's declaration far up the function changes the frame in coarse steps (bike arrays
  before ~line 1008: frame 0x198 -> 0x184).
- Recover an indexed array's base from its call arguments. In the bike, `edi` advances by 12 per
  contact. At `0x6e8f15`, the first pointer pushed for `ApplySpringDamping` is
  `[ebp+edi-0x138]`, or `&speed[i]`. The next two pointers identify `points` at `-0x108` and
  `axis` at `-0x168`. The scalar spring-force array starts at `-0x178`. At commit `81a309e`
  the corresponding bases were `-0xf4`, `-0x124`, `-0x160` and `-0x170`. The slot percentage
  in `stackmap.py` counts plain EBP operands, so it omits these indexed uses.
- A call written separately in two branches can leave just one argument copy in the final assembly
  while both copies count toward stack packing. In a bike burnout variant, each branch passed
  `points[2]` by value to `ApplyTurnForce`. MSVC counted three component loads per branch and
  merged the call tails later. `c2.py 6e7b10 use-audit --off -0x108,-0x138` on that variant
  reported 21 counted uses and 18 listing references for `points`, and 19 of each for `speed`.
  This reproduces the original order of the two arrays. Check the rest of the frame before
  adopting such a variant, since duplicated arithmetic also changes other locals' use counts.
- Aggregate slot-map rows by **offset** before interpreting the per-symbol counts. For this build,
  114 of 127 aligned uses of the original `-0x1c` mapped to our `-0x24`. A store of the rear
  brake factor at `0x6e910e` and much later x87 conversion spills belong to that same group.
- Verify the original end address in the executable before tuning a small size difference. The bike's
  `functions.tsv` entry gives 14,478 bytes. Its final `ret` is at `0x6eb3a3`, making the function
  14,484 bytes through the return.
- When a vector rotation returns by value, try giving its input and result separate lifetimes.
  In the bike's rear-wheel calculation, the offset dies at the rotation call and the result lives
  through the wheel passes. Combined with binding each contact speed by reference and walking the
  damping arrays by pointer, this raised exact stack operands from 184/1128 to 255/1133 at the
  original size and frame. Of those gains, 95 accesses were at four offsets from `-0x4c` to
  `-0x3c`. Of 126 aligned accesses to the original `-0x1c`, 113 now map to `-0x18`.
  A separate trial used one normal for all four suspension checks and reused the right vector
  across wheel passes. It reached 39.0% exact slots and 14,484 bytes, but grew the frame by four
  bytes and lowered mnemonic alignment to 94.14%.
- A counted copy can establish the extent of a global array. At `0x6ea5ed` the bike loads
  `0xca82fc`, then copies two consecutive four-byte wheel states. Declaring one `int[2]` lets
  both wheel passes and the copy use the same object. This produced the same masked instructions
  as the version that advanced a pointer from one declared scalar into the next.
- Check how a constant vector reaches an out-of-line helper before changing its storage. At
  `0x6eb2f3` the original writes `(0, 0, 1)` to three stack slots immediately before the cross
  product call. Making the automatic vector `const` produced identical code in the baseline.
  Making it `static const` moved it to data and shrank the frame to `0x18c`.
- Read the pointer arguments at every wheel pass before sharing a vector. At `0x6e99ed`,
  `0x6e9e92`, and `0x6ea222`, all three calls to `0x711490` take forward at `ebp-0x64` and
  wheel speed at `ebp-0x80`. Their right-vector arguments are `-0x38`, `-0x38`, and `-0x44`.
  The two front passes also exchange the roles of `-0x38` and `-0x44` between the steering-axis
  input and the cross-product result. These addresses establish storage reuse. The compiler
  can assign distinct source variables to the same address when their lifetimes permit it.
- Test the scope boundary as a separate step. On the 39.0% trial, sharing forward across all
  wheel passes gave 42.3% slot agreement and 95.59% mnemonic alignment. Ending the wheel
  locals' scope after the last pass gave 39.3% and 96.26%. A short-lived float passed by
  address to `CalcDriveAcceleration`, followed by a copy of its post-call value for steering,
  recovered the four remaining frame bytes in the version with a separate final right vector.
- Find the colour's base before computing its density. In the 47.8% build, 121 of 128
  aligned accesses to the original `-0x1c` used that offset. It is the third word of the
  12-byte colour at `-0x24`. The packer counted 171 uses across that colour (key 14,250).
  The four-byte neighbour at `-0x18` had 63 uses (15,750). Counting listing operands
  separately at each displacement had made these appear out of order.
- In the same build the 12-byte colour at `-0x34` had 155 packer uses (12,916).
  Computing normal components at the subtraction in the first front and rear passes moved
  the colour to its original `-0x38` and raised slot agreement to 54.5%. Sharing the
  diameter scalar between those passes then gave 61.5% slots at a `0x198` frame, two bytes
  short and 94.39% mnemonic alignment. The trace of that version shows 143 vector-colour
  uses (11,916). The model-pointer colour at `-0x28` and the scalar at `-0x2c` have 54
  and 53 uses respectively. A single packer use accounts for the ordering.
- Test a predicted edit on both sides of compilation. Use c2scope's `c2slots.py what` on a
  snapshot, compile the source variant with `stackmap.py --try`, then trace the variant to
  see which elements changed. Giving rear-wheel side grip a default assignment on each
  path raised its packer uses from four to five. The what-if and the compiler both placed
  four more elements at their inferred original offsets (127 to 131 of 211). Aligned stack
  operands rose from 47.8% to 49.4%, at a cost of 11 bytes. Reducing `rest` from five uses
  to three also predicted four more elements. The source rewrite introduced a second live
  flag and slot agreement fell to 46.0%. The original stores the default side grip at
  `0x6e9d22`, before the surface test. That instruction also distinguishes the two source forms.
- When two variables should share storage, inspect every member of the candidate colour.
  The post-wheel horizontal-force `right` and the early damping `angular` both have votes
  for `-0x44`. Two vector return temporaries in the damping-force expressions conflict with
  `angular`. Removing both conflicts in the model puts the vectors together at `-0x34`.
  Matching their inferred original offset requires a further change to the colour order.
- Check the rounding points when replacing a temporary vector with scalars. On the first
  front-wheel pass the original stores the projected X, Y and Z products at `-0x28`,
  `-0x50` and `-0x74` before subtracting them. On the rear pass it uses `-0x28`,
  `-0x14` and `-0x68`. Both passes round each product to float. A direct
  `forward.x -= projection * normal.x` can keep the product at x87 precision through the
  subtraction. Check for a four-byte store between multiply and subtract in the listing.
- Trace again after a change moves a whole colour. On the exact-size 60.4% bike trial,
  the trace ranked the steering `target` above the earlier `rest` lead. The compiler
  counted four uses for an in-place clamp and two when the upper-bound selection went
  directly into `asin`. The model predicted eleven additional elements at their original
  offsets. The compiled variant moved from 156/217 to 166/216 and from 60.4% to 64.1%
  aligned stack operands. At this point it was eight bytes over the original size.
- Follow all the users of an adjacent pair of stack vectors. On the bike the front axle
  point starts at `[ebp-0xb4]` and the rear at `[ebp-0xa8]`. The fire-event constructor
  at `0x6ea704` later gets the address of the first point. A trial with `CVector axles[2]`
  made c2 place both points and the 24-byte event in one slot, four bytes below the
  original. It also shrank the frame by eight bytes and dropped slot agreement from
  64.1% to 17.7%. The disassembly establishes which bytes overlap. The source
  declaration is still open.
- Distinguish the two by-value arguments to `ApplyTurnForce` by following the stores to
  the outgoing argument area. At `0x6e7fe5` the force comes from `[ebp-0x64]`. The
  lever arm comes from `[ebp-0x38]`, the same slot passed to the preceding matrix rotation.
  Ending `angular`'s scope after the two deltas and giving each rotation its own
  centre local raised slot agreement to 64.4% with just two extra bytes. Either lifetime
  change alone landed farther from the original size. In the retained 14,484-byte
  variant, c2scope places `angular` at its original `-0x44`. The post-wheel `right`
  still sits at `-0x38`, and the rear axle point still shares `angular`'s slot.
- Give `slotwant` both the sharing relation and the required offset. On the bike,
  reducing the burnout impulse from 12 uses to 10 made `angular` and the post-wheel
  `right` share storage and separated both from `rearLocal`, as predicted. In two
  real compiles their shared offset was `-0x20` instead of the original `-0x44`.
  For the fire event, the trace shows that the newer spring-force slot accepts the
  event before either axle slot is tried.
- In the rest/lean branch, declaring the reference to `m_leanTarget` just before
  the one to `m_leanInput` gives the original `fld [esi+0x64c]` before the weight
  load and `fmulp st(2)`. This changed the operand order without changing the
  expression. Recompile and compare the full function: the local sequence grew by
  two bytes, although alignment padding kept the total size at 14,484.
- In the steering block, moving the `m_leanInput` reference one line above the grip
  calculation fixed the two multiplies at `0x6e95b2` and `0x6e972a`. Each now
  loads the bike field first and multiplies by the stack local. Those were the
  only two instruction pairs that changed. When testing a commutative vector
  helper, check all three components. Swapping the addition arguments at
  `0x6e804e` fixed X but reversed the already matching Y and Z.
- Recheck earlier inline expansions after removing a late reference. Passing
  `m_groundNormal` directly to the dot product at `0x6eac0c` also fixed the push
  multiply at `0x6e8774` and reversed a multiply at `0x6e7ff5`. Across the
  function, c2scope read 107 matching operand orders, up from 106. Leaving the
  unused reference declaration in the trial produced different code.
- At `0x6e8228`, binding the second average vector immediately after the first
  division puts `lea ebx,[esi+0x80]` after the first component addition, where the
  original computes the address. This improved full alignment from 90.72% to
  90.86% while every operand-order verdict stayed the same. Address scheduling
  and the order of the operands in the addition can be checked independently.
- At `0x6ea3be`, taking the lean-target reference before the animation adjustment
  fixed the decay multiply. Using the field directly in the adjacent 0.97 branch
  isolated the change to one load/multiply pair and kept the function size.
  The original also copies the result of `pow` from `-0x1c` to `-0x54`. A scratch
  compile reproduced that copy with `pow(0.95f, gTimeStep)` and one weight local
  shared by the three post-wheel branches. It moved other stack locals, reducing
  slot agreement to 63.1%.
- For the burnout multiply at `0x6e9c21`, moving the uninitialized `grip`
  declaration ahead of the wheel loop left the compiled bytes identical. Giving
  it the neutral value just before computing the front and rear grip factors, and
  using it in both, changed its first reference and fixed the multiply. The
  steering multiply at `0x6e95b2` then reversed. Both traces had 108 of 127 readable
  orders correct. Compare the original instruction addresses as well as the totals.
- Track the byte position of corresponding instructions. In the bike prologue,
  the two offsets at `0x6e7b4c` both fit disp8. The first boundary split at
  `0x6e7ca8` comes from an absolute load into EAX (five bytes) or ECX (six),
  and cancels at `0x6e7cbd`. The first differently sized aligned stack access
  is the `rightDelta` store at `0x6e7ef6`, disp32 in the original and disp8 in
  ours. An offset of exactly `-0x80` still fits disp8.
- The last bike turn-force call negates its point with three `fchs` instructions.
  The earlier force at `0x6e7f0b` multiplies by a constant. Using the negate
  helper at the last call let the earlier 0.97 lean update use its original load
  order at the exact function size. Accounting for two bytes in that update
  brought the wheelie code at `0x6ead5f` through `0x6eb080` back to the original
  instruction positions.
- Reusing the handling pointer in the preceding branch selects the five-byte
  EAX load at `0x6e7ca8`. The next instruction-length difference then comes at
  `0x6e7db7`. Check the COFF relocation addends when comparing such copies:
  the three damping-vector loads have the original widths, but load x, y, z
  where the original loads z, x, y. The positional byte score masks those addends.
- Check a mixed register vote against the base address of each operand. At
  `0x6e8249` the bike already holds `averagedTurn` in EBX on both sides.
  Reordering the two inputs to an x87 add makes the original's ESI-based
  `this` field show up as a vote for the vector pointer. In the axle block,
  by contrast, the load of `[edi+0x10]` directly identifies `collisionData`.
  Reading the compression array through the bike can end the competing pointer's
  live range early enough for MSVC to select EDI.
- At `0x6e7db4` the original stores the result of `fabs` as a float, then
  multiplies from that stack slot. Selecting the clamped loss into a named
  `double` and subtracting it once emits that `fmul [ebp-0x10]` with both
  float round trips intact. A named `float` for the loss also produces the
  multiply, but adds stores to the subtraction paths and moves them out of sync.
- Score a successful local fold together with the next source change at full
  function size. Inlining the following clamp's pitch difference and using
  the existing vector for the sum passed to `DivideVectorV_4102e0` recovered
  the three averaged-turn operand orders at `0x6e8228`, `0x6e8249`, and
  `0x6e8252`. The three edits together kept the 807-byte wheelie stretch
  beginning at `0x6ead5f` at its original instruction positions.
- In the second damping clamp, using a reference to the handling field for
  the unclamped arm makes MSVC pop the pitch difference at `0x6e7e2f` and
  reload both operands at `0x6e7e64`. Otherwise it retains the difference
  on the x87 stack and needs an extra pop on the clamped arm. Staging the
  averaged-turn sum in three floats before constructing the vector recovered
  the 16 bytes this trial had added overall. Both clamps then stay in sync
  up to the short stack displacement on the `rightDelta` store at `0x6e7ef6`.
- Check both the instruction that changes length and the stretch it moves.
  In the suspension-normal block, reading compression through the existing
  `ratio` pointer makes the comparison at `0x6e8c6b` three bytes shorter
  than the original member access. This absorbs a three-byte displacement
  error from the return slot at `0x6e8bbf`. Using the pointer for both axle
  guards gained 332 positional bytes overall in this trial; the address-based
  comparison gained 35 exact instructions and lost 19. The return slot is
  still a separate discrepancy to fix.
- In the second contact-speed pass, save the bike's point speed to the wheel
  array, then reuse that result vector for the contacted object's point speed.
  Both calls resolve to `0x553ca0`. This trial was four bytes short. Writing
  the stoppie test as `error > 0.15f` reproduced the original x87 threshold
  sequence at `0x6eb163` and recovered the four bytes. The mnemonic-aligned
  instructions stayed at the original addresses from `0x6ead5f` until the
  next reported drift at `0x6eb26e`.
- In both balance branches, multiply the existing `error` by the stat
  modifier. Bind the capped speed in the wheelie branch and the square-root
  result in the stoppie branch to a `const float&`. Each branch recovers two
  stack operands independently. The pair recovers all four with the same
  function size and frame. Value locals in place of both references lost the
  gain in a separate compile.
- Where two blocks call the same function, check an apparent large drift
  against the call opcodes in the disassembly. At `0x6eb26e` the sequence
  aligner paired similar force calculations 228 bytes apart. The corresponding
  `ApplyTurnForce` call at `0x6eb2aa` was only four bytes early. Check the
  opcode itself because the byte scorer masks the relocated call operand.
- At the two stoppie forces, binding the inline scale factor as a
  `const float&` changes which operand c2 pushes last. The c2fpp diff shows
  the first x multiply going from `fmulp ST(1)` to `fmulp ST(2); fxch`
  (original `0x6eb268` sequence). The last x multiply goes the other way
  and LoFinalLower folds the load into `fmul [eax]` as at `0x6eb356`.
  Symkeys marked both multiplies unpaired. Verify these sites in the
  disassembly as well as comparing the whole-function operand-order totals.
- Test repeated wheel passes together when moving a member reference. In
  `ProcessControl`, taking the normal from the contact point in each dot
  product, while keeping the local reference for the component subtractions,
  fixed five operand orders and reversed two others. After combining this
  with the lean-target binding and named wheel-adhesion products, compare
  verdicts by original address. The final trial and its starting point had
  the same 129 readable sites: 13 changed to `same`, five to `swap`.
- A vector-first scaling overload that forwards to the scalar-first inline
  changes the compiler's symbol allocation at each expansion, even when the
  multiply expressions stay the same. Using it in the two damping forces
  corrected the add at `0x6e7f91` and the multiply at `0x6e8020`, preserving
  all 113 previously correct orders. Compare source variants against the
  original addresses: symkeys can also lose sight of a previously paired
  instruction when a helper changes.
- For nested vector scales, compare the inner and outer x87 products separately.
  In `CBike::ProcessControl`, the inner x product at `0x6e7ff5` uses
  `fmul [edi+0x20]`. The outer mass product at `0x6e8020` uses
  `fld st(0)`, `fmulp st(2)`, and `fxch st(1)`. An incorrect fold in the
  outer product had hidden four extra bytes in the inner one. Binding
  `matrix->at` by reference recovered the inner fold. Comparing symkeys by
  original address exposed three later operand-order regressions. Reading the
  two average x components through their fields and binding `groundNormal`
  before `contactTime` recovered all three.

## Instruction order = aliasing the compiler assumed (CBike::ProcessControl, 2026-12-02)

When aligned code differs only in where an independent store or load sits (`fstp [esi+0xa8]` before or
after `mov eax,[esi+0x63c]`), the scheduler saw a memory dependence in one build and not in the other. The
final operands look the same; the dependence comes from how the address was written in the source. Ask
c2scope: `uv run tools/schedwant.py --c2 16.00 SRC --func '?F@@…' --asm-vs build/c2/<addr>/orig.s -- <flags>`
lists each region whose order differs and the DAG change (`unalias:X`, `cut:X>Y`) that gives the original's.
Every `unalias` verdict on this function was a source fact:

- **A reference local aliases everything.** `float*& bikeHandling = m_bikeHandling;` then
  `field_a8 = h[6]; h = bikeHandling;` pins the pointer load after the float store; reading `m_bikeHandling`
  directly lets it move up (`0x6e7c8e`). Same for `CFxSystem*& fire = field_57c` against the store to
  `m_fireTimer` (`0x6ea7a9`), and for a `CVector&` to `m_moveSpeed` against `m_turnSpeed[2] = 0` (`0x6eabd5`).
- **An `extern` global aliases pointer stores; a file-static does not.** `gBikeWheelDrive_6e = drive;` before
  `m_wheelColPoints[rearLine].surfaceA = 0x3c;` only sinks below the argument push when the global is
  `static float …; // 0xca830c` (`0x6e9d03`). A static with an address annotation is pinned like an extern.
- **Equal priority = lexical order.** `mov eax,[esi+0x14]; push edi; add eax,0x10; push eax` for
  `Cross(&right, &m->up, &m_groundNormal)`: the matrix load is lexically first, so the original bound
  `CMatrix* m = m_matrix;` in a statement of its own (`0x6ea2c6`, `0x6ea3c6`). `const CVector& up = m_matrix->up`
  puts the `add` first too.
- `--func` is a substring match on names cut to 79 characters: a local struct inside the function carries the
  function's name and hides it. Keep helper structs at file scope.

Related shapes found the same day: a two-armed clamp whose second arm recomputes the tested expression is a
`min`-style ternary, not an `if`/`else` (`0x6e7e62`: `(limit < e ? limit : e) + 0.9`, with the reference local
for the second evaluation kept); a two-element copy loop that the compiler did not unroll is
`do { dst[i] = *src++; ++i; } while (i < 2);` (`0x6ea5ed`).

**Scoring such fixes.** Each of them changes symbol and temporary counts, and on a 14 KB function that flips
20–100 unrelated commutative operand orders and scratch registers (the `$o` optimiser temporaries come off
LIFO free lists, so dead-local padding does not cancel the shift). Score a candidate on its own address
window (non-exact originals plus our extra instructions), keep what zeroes its window, and combine the kept
candidates by a compiled search (process pool: `score.run` is Python-bound, 12 variants in ~2 s).

## A late multiply through a member reference (CCam::Process_FollowCar_SA, 0x5321c0)

At 0x5336df the original loads the time step before multiplying by the heading speed.
The direct member expression shared a compiler temporary with the earlier speed blend.
Changing that temporary's key disturbed the blend. Binding a local `const float&` to
the member before the mouse flag gives just the last multiply its own operand key.
The reference observes the speed writes in between. A value copy would be stale.
The winning frame key was divisible by eight. Moving the reference past the flag
reverses the two loads. Check the actual key and weight with c2scope before choosing
the declaration position.

## CCam::Process_FollowPed_SA (0x530790)

- For an ESI/EDI swap across calls, start with `reg-blame this` and
  `rasim need` on the two competing values. In FollowPed, the first GP
  pass gave `this` priority 373 and the source pointer 362. Binding
  `m_vecFront` by reference for the calculations after the history reset
  lowered the former to 349 in the trial build. That fixed 222 instructions.
- For an extra `fld1`, check both `regs --all-classes --why _real@3f800000`
  and `il --at '@Spillcosts@12'`. The two OPENTERLOADs on the arms of
  the timestep clamp became a single load at 0x531321 when the earlier
  swim multiplier and slope clamp used a named `static const float` equal
  to 1.0f. An ordinary local constant folded back into the shared literal.
  The double form changed the slope calculation.
- For the IK look-at point, `colours` showed a third 12-byte slot and
  `lod-why` traced the overlap to the call to GetForward. Reusing the
  player forward vector for the point restored the 0x6c frame. The
  restricted pointer preserves the order of the three matrix loads.

## Operand order: parentheses and early keys (CBike::ProcessControl, 2026-12-03)

In `CCamera::TryToStartNewCamMode` (0x52bac0), the final four differing bytes were a reversed
`fld` / `fadd` for `TempSource.x` at 0x52c8c3. With the three additions written componentwise,
restoring Android's unused `CVector TempFront` and `float Angle = 0.0f` in case 8 fixed the order.
Either declaration alone still left four differing bytes. Check the original local declarations
in the affected scope before searching for extra temporaries.

When two float operands are evaluated in the wrong order, read the sort with c2scope's
`symkeys.py sites SRC --func F --line L --pass 2` (line = offset from the function's first line). It prints both
operands with weight `SU / n / hash`; the larger is evaluated first, a tie keeps pass 1's order.

- A memory operand through a compiler temporary (`[$o.. key K+0]`) hashes as `(K & 3) << 14 | 0x25`. Redundant
  parentheses around a float expression earlier in the function (`float a = (b + c);`) add one to K each and change
  no code. Parentheses totalling four between two sites leave the later site as it was.
- A memory operand through a named pointer or reference hashes as `(key & 7) << 13 | disp + 0x25`.
- A named scalar hashes as `32 * key + 0x1d`; `x + const` adds 0x51; `const - x` doubles x's hash and adds 0x52
  (mod 0x10000). So `(a + c) * (1.0 - w)` evaluates `a + c` first only when `w`'s key is small (or just past a
  multiple of 1024).
- A key is taken at the first reference. `float w; w = 0.0f;` at the top of the function gives `w` an early key;
  put a dead reference where it used to be declared so the keys after it stay.
- Fields of a struct local get one key each, in first-reference order. A dot product evaluated y-term first
  where the original does x first: dead stores `v.y = 0.0f; v.z = 0.0f;` before the real assignment give y and z
  earlier keys without changing code. Moving the real statements reorders the code instead (0x54ac90).
  A swap that no source spelling of the expression changes (`a * b` vs `b * a`) is a key problem: run
  `c2.py <addr> solve sorts`; it named the dead `float f = 0.0f;` at the top that fixed five `g * f` sites.
- Loop preheader order: source assignments (`float* p = a;`) come first, then the pointers the optimiser makes for
  `b[i]`, in creation order. Two source pointers with the same stride are merged into one plus a difference
  (`[ecx+ebx]`); if the original keeps two registers, one is source-level and the other is an index. The one
  initialised first in the preheader is the source-level one.

- **Check when the compiler creates each component of a vector temporary.** In
  `CCamera::Process` (0x5397c0), `solve x87` reached 68/69 sorts. At 0x53a1ce
  the scaled vector's Z field first appeared in `ComputeAddressTaken` after
  inlining. Its weight exceeded even the highest possible weight of the
  indirect source load. Swapping the addition in C++ left the order unchanged.
  An early `delta.z = 0.0f` and three component stores for the scale let
  `RdrExtract` create Z while reading the function. Assigning the whole vector
  instead let the compiler substitute the late temporary again. The final
  addition still uses `operator+`. At 0x53aba5 a reference to the Y component
  before the squared distance also restored the x87 order without a dead store.

### Named data-member tables instead of raw this offsets

For single-inheritance MSVC classes, a table such as `CAESound* C::* const slots[] =
{ &C::surfaceSound, &C::hornSound }` can retain the same four-byte field displacements
as an `int` offset table. Use `this->*slots[i]` for the access. Vehicle audio's callback
keeps its previous code and all seven table values with this form. Verify the actual
COFF data; do not assume the same representation with multiple/virtual inheritance.

## Relocation targets that `./match` cannot see (`tools/relocs.py`)

- **A double constant with float precision** (`00 00 00 e0 4d 62 60 3f`, low 29 bits zero) is a float literal
  widened: write `(double)0.002f`, not `0.002`. Same code bytes, another value.
- **`new T[n]` calls `operator new[]` (`??_U`, 0x852ef2) only when `<new>` is included.** Without it MSVC 2010
  calls plain `operator new` (`??2`). A `malloc` in our source where the original calls 0x852ef2 is `new char[n]`.
- **Two stores of constants to two globals** can be emitted in the other order: the bytes match with the two
  addresses swapped. Swap the statements.
- **An unwind funclet calls the destructor out of line** even when the normal path inlines it: the function the
  funclet jumps to IS the class's destructor (0x4ffeb0 for the user-track vector).
- **A function returning a class by value with no EH frame** where ours has one (the returned object must be
  destroyed if a later dtor throws): the later dtor's callee is C code. `extern "C"` on that RenderWare
  declaration makes it nothrow under /EHsc: `CMatrix Func_5b2530(CMatrix* m) { CMatrix t; return *InvertMatrix(m, &t); }`
  matches only with `extern "C" RwMatrixDestroy` in its unit.
- **Adjacent 16-bit constant stores merge into one dword store** (`mov dword ptr [0xc0f6ca], 0xff00ff` from
  two `unsigned short` fields set to 0xff): write the fields, not `*(int*)&field = ...`.
- **CMatrix's default ctor clears the attached rw matrix (+0x40, +0x44).** A local `CMatrix m;` the original
  does not clear is a by-value return written as an out-pointer call: `CMatrix inv = Func_5b2530(m)` /
  `x = Func_5b2530(m)`, not `CMatrix inv; Func_5b2530(&inv, m)`.

## `delete[]` / `new[]`: ??3 / ??2 or ??_V / ??_U is chosen by `<new>`

MSVC 2010 compiles `delete[] p`, `operator delete[](p)`, the vector deleting dtors (`??_E`) and `new T[n]` to the
scalar `??3` (0x8534bd) / `??2` (0x8535ae) unless a declaration of `operator delete[]` / `operator new[]` is in
scope, which `<new>` brings: then `??_V` (0x8533b5) / `??_U` (0x852ef2). `./match` masks the call target, only
`relocs.py` sees it. So a shared header must not include `<new>` or declare them: the unit does, when its
original calls `??_V` / `??_U`. A unit that needs placement new but calls `??3` includes `PlacementNew.h`.

### Value-return matrix helpers and explicit output buffers (2026-12-09)

A three-float CVector value return uses a hidden output pointer under our MSVC
x86 ABI. Direct value-return definitions of 0x5b3260 / 0x5b32c0 / 0x5b3320 all
match the explicit-buffer forms exactly. This does not prove which declaration
was present in the original source. At callers, assigning a value into an
existing output object can introduce a temporary/copy where an explicit-buffer
call forwards storage directly. In the matrix-helper trial this lost 15 matched
callers for the MV/translated helpers; VM's 23 migrated calls preserve matches.
Investigate the enclosing caller's own return/output signature before forcing
one source-level API from callee bytes alone. Reports: build/matrix-vector-api/.

### Header-defined derived constructors can restore base calls (2026-12-09)

Moving a tiny derived constructor to a header need not inline its base. The
low/high anger event constructors are empty bodies over the out-of-line
CEventEditableResponse constructor. Exposing them in CMentalState::Process
(0x61cbc0) eliminates three unwanted derived-constructor call instructions and
restores its base-constructor count from six to the original's nine. Both
standalone derived constructor bodies still MATCH (18 bytes). Check the base
call target/count as well as removal of the derived call. Exposing plain default
initialization can also eliminate dead stores before full assignment (PointInfo
in patrol-route reversal; CAcquaintance in CPed construction). Focused results:
build/constructor-header-trials/.

### A missing helper call can explain dozens of EXTRA targets (2026-12-09)

Before moving each extra constructor/matrix method to a header, look for a
MISSING same-unit helper shared by the affected callers. Interior_c's furniture
callers retained Func_5a82c0 in the original, but our compiler inlined its body.
Moving only that helper to InteriorFurniture.cpp removed 54 calldiff findings
(46 EXTRA, five COUNT, three MISSING) with no new findings or matched regressions.
Its raw object bytes and all 52 relocations stayed identical. The unwanted
constructors, destructors, list/world operations belonged inside that call;
header moves for those individual targets would have treated the symptom.

### Restore internal blocks before inferring call boundaries (2026-12-09)

An extracted source-only helper can distort both the caller's call multiset and
its compiler inlining budget. Restoring PlayerInfo's enter/exit block inside
0x5626e0 removes the unresolved EnterExitButton_562 call and restores required
calls to 0x5608f0 / 0x5619e0 / 0x5622f0 without splitting their unit. Its early
exits rejoin at 0x563a17, rather than returning from the player update.

Address-only comments are function metadata even when indented: an internal
`// 0x5637ff` marker was included in match._starts(), truncating the original
caller and producing false EXTRA targets and external jumps. Describe internal
blocks as `// Internal block at 0x5637ff.` instead. Record reporting corrections
separately from source-code improvements. Reports: build/playerinfo-callee-trial/.

### Header-defined leaf task destructors can retain base calls (2026-12-09)

Moving the WaitUntilLeaderAreaCodesMatch constructor/destructor pair to its
header makes 0x615490 MATCH by exposing the leaf setup/vtable writes while
retaining calls to the base at 0x657a50 / 0x657af0. Moving GoToPointAiming's
destructor makes the derived GoToPointShooting deleting destructor 0x697be0
MATCH: reference cleanup and the CTaskComplex destructor are now called directly
as in the original. All moved standalone bodies still MATCH. Test both direct
and deleting-destructor callers, then verify their relocations. This evidence
supports the leaf moves; tiny base constructors still have many required direct
calls, and some header-defined members still exceed the inliner's caller budget.
Reports: build/task-header-trials/.

### A later getter can change an earlier register copy (2026-12-20)

In `CTaskComplexKillCriminal::ControlSubTask` (0x6bc1c0), the first missing instruction
was `mov edx,edi` at 0x6bc394, before the second test of the partner's vehicle flag.
The partner and vehicle pointers both use EDI in different branches. Check both
in `c2.py 6bc1c0 regmap`. Using the Android inline vehicle-type getter at the later
stopping-distance check restored the copy. With the ternary still in place, the
test build dropped from 79.1% to 56.5% by byte position but reached 100% stack
slot agreement. Initializing the distance to 16.0f and assigning 5.0f for bikes
then matched the original load before the branch at 0x6bca91 and the whole function.

### Boolean getters versus direct bit tests (2026-12-09)

CEmergencyPed::ProcessControl (0x5fa3c0) uses a dword load, shift, then `test al,1`
for the postponed flag. A direct unsigned-bitfield/mask condition collapses to
`test byte ptr [this+1c],40`. A normal inline bool getter returning that bitfield
reproduces the original extraction. The full 120-byte function MATCHes with
separate GetActiveWeapon calls: binding one reference across Update retains the
pointer instead of the original's slot reload. Its redundant medic/fireman guard
also retains different instructions as a switch versus an equivalent && test.

## Near misses from return width, allocation form and comparison types (2026-12-09)

- `CPedGroupIntelligence::AddEvent` (0x612ef0) returns a bool in AL. Declaring
  it as int makes the otherwise matching caller 0x613820 test EAX instead of AL.
- Typed `new CIplDef[n]` emits the original unsigned multiplication overflow
  guard in the IPL pool constructor (0x405a00). An explicit call to
  `operator new[](n * sizeof(CIplDef))` omits that guard.
- Check inherited fields before adding storage. A duplicate derived ownsArrays
  increased CIplPool from 0x14 to 0x18 and moved the flag from +0x10 to +0x14.
  Removing it recovered the allocation-size instruction at 0x405f90.
- Mixing intptr_t and uintptr_t in the bone-record scan (0x635130) changes
  the original signed JL to unsigned JB. Both sides use intptr_t for JL.
- Floating comparisons must preserve unordered behavior. The camera height
  selection at 0x5197b0 uses `s2 > 1e-6f`; `!(s2 <= 1e-6f)` selects the other
  result for NaN and emits a different branch.

### Vector temporaries and float rounding (2026-12-10)

In the driver's drive-by shot builder (0x772010), retail stores a vector
product to float before adding it to the muzzle position. `position += speed *
timeStep` preserves that step; scalar `position.x += speed.x * timeStep` can
retain the product in extended x87 precision. Dispersion also passes through a
float vector before addition. Scaling the muzzle offset precedes the separate
Z adjustment. These differences changed shot-coordinate bits in isolated
retail/compiled execution, even when the values agreed within 2e-5.

The drive-by bullet dispatcher (0x76fb50) takes two by-value CVector arguments.
Using those arguments directly, and keeping the event's boolean expression at
its construction site, recovers its 0x70 frame and MATCH. In 0x648750, a
temporary unsigned short clip-size load followed by `(short)clip` reproduces
MOVZX then CWDE; a direct signed load produces MOVSX instead.

### Vector subtraction, narrow constructor arguments, and EH ordering (2026-12-10)

For a squared distance, reconstruct `CVector d = a - b; d.MagnitudeSqr()` before
adjusting commutative operand order. Separate scalar component assignments can
produce the same math but reverse two x87 loads. The vector expression recovered
the exact instruction order in four FX distance gates, the entry/exit search
0x442170, fire-event eligibility 0x4bcc90, and the shell effect 0x76e050.
Check relocations afterwards: three splash drafts used 624 instead of retail's
625, which the byte matcher masked.

A field's storage width does not establish a constructor argument's width.
Collision-event clones sign-extend stored char/short movement states to int
arguments. Narrow constructor parameters let MSVC pass zero-extended values
instead. Widening the arguments recovers the clones without changing the
already-matching base constructors. Propagate the int parameters to derived
forwarding constructors too: otherwise they introduce MOVSX instructions where
retail forwards full dwords. Both player/ped collision-event units then MATCH
in full (0x61aec0..0x61b0e7).

The two anger-response switches at 0x4c3c00/0x4c3d40 differed only in EH-state
numbers. Putting the kill-task case before the duck-task case in source gives
the original cleanup numbering while preserving branch behavior and code order.

### PREFIX can identify a missing next function (2026-12-10)

When every byte matches through RET but the matcher says PREFIX, inspect the
next address before changing the implementation. Fifteen GamePool dtors end
immediately at occupancy counters that Ghidra omitted. Reconstructing those
counters at their actual addresses confirms both functions without weakening
the guard. The counters share a 30-byte body; explicit template instances keep
their real public pool types. More missed getters/resetters were found beside
other PREFIX cases. Record boundary confirmations separately from changed code.

Float storage and integer storage are not interchangeable just because both
occupy four bytes. Gang-war save fields +0x34/+0x50/+0x54 were int placeholders
despite retail's FLD/FSTP float copies. Retyping them removes numeric conversions
in both Construct and Extract, recovering both matches and the saved values.

### Float comparison placement and inherited storage (2026-12-10)

MSVC can select different constant operand widths for equivalent float
comparisons: `1.4f < d.MagnitudeSqr()` used FCOMP QWORD, while
`d.MagnitudeSqr() > 1.4f` recovers retail's FCOMP DWORD at 0x6c3760.
Check the relocated constant's value and width after changing the spelling.

The redundant inherited-field pattern also affected CTxdPool: a derived
`ownsMemory` byte enlarged ObjectPool's 0x14 layout to 0x18. Using the inherited
`ownsArrays` restores the allocation at 0x766560 and keeps the ownership flag at
the offset read by the base destructor. Check all allocation callers after
changing a shared pool layout.

For a bool getter of an unsigned word's top bit, MSVC 2010 emits an extra
`and al,1` for `return flags >> 31;`. At CSurfaceInfos::MakesCarDirty (0x577070),
`return (flags & 0x80000000u) != 0;` emits just the original `shr eax,31`.
This keeps the bool ABI and the exact getter bytes without a caller-side cast.

An intermediate cast can change float-to-byte instruction selection. In the
surface loader, `(signed char)(value * 10.0)` calls _ftol2_sse then stores AL,
as retail does. `(unsigned char)(int)(value * 10.0)` inlines a control-word
change and FISTP instead. Check the original conversion sequence before adding
an integer cast to a byte assignment. These surface bytes are signed (MOVSX in
both getters), and the wet-grip column includes negative values.

MSVC treats bitfields declared with an ordinary enum as signed. A 3-bit
`AdhesionGroup` whose constants are 0..5 therefore reads 4 and 5 as -4 and -3;
GetAdhesionGroup emits SHL/SAR instead of AND, and GetAdhesiveLimit indexes
before the adhesion table. Use `enum AdhesionGroup : unsigned int` (and the same
for the skidmark, friction and bullet-effect categories) before using these enums
as bitfield types. Returning these unsigned enum types directly from the four
surface getters preserves all retail instructions (52/52 unit matches).

### Audio entity source shape (2026-12-11)

- **Constructor initializer lists and body stores are not interchangeable for matching.**
  The speech constructor at `0x4efed0` and its inlined copy in the pedless
  constructor at `0x4f1230` match with only `m_PedAudioType(0)` in the base
  constructor's initializer list and the remaining stores in its body.
  Initializing every field in the list removes retail's redundant short-constant
  ORs. Search plausible initializer/body groupings before introducing storage puns.
- **A cached field across callbacks can change the whole function's register allocation.**
  Frontend `AddAudioEvent` (`0x4e8030`) rereads its loading-tune seed after hardware
  and sound-manager calls. Caching that byte in a local kept EBX live across the
  calls and introduced zero-hoisting in unrelated event cases. Restoring the
  repeated member reads, and narrowing the doubled sound IDs to unsigned short,
  recovers all 6242 bytes. Establish the native reloads before tuning registers
  or stack slots elsewhere in a large dispatcher.

### Distinguish x87 rounding from instruction folding

For `CPlayerPed::ProcessControl` (0x62c1a0), c2scope's `tools/x87round.py`
with `--c2 16.00 --image EXE --va 62c1a0 --no-trace` identified five
unpaired float stores and reloads in the animation tests. At 0x62c352,
`tools/c2fpp.py --orig 0x62c1a0 --at-orig 0x62c352` showed that the stores
were already absent on entry to FPPeeps. LoFinalLower then folded the step
load into the subtraction. Separate volatile float locals reproduce the
original stores at 0x62c340 and 0x62c3da.

The marker colour at 0x62c868 needs the opposite treatment. Naming
`1.0f - health` as a float rounds the complement before the multiply.
Repeating the expression in the three channels lets MSVC share it on the
x87 stack. Verify the output after fixing block order, since repeated loads
in different branches can pair incorrectly in the rounding report.

### A shared store can depend on scratch registers

In `CPlayerPed::ProcessControl`, both dry paths set the water cover to zero.
An explicit `goto` to a shared store put two x87 pops on the wrong edge.
Writing the store on each path initially left two copies. c2scope's
`c2scratch.py` showed that saving `m_playerData` in the existing pointer
local before `GetWaterLevel` changed a rotating register pick to a preferred
one. The partial-cover conversion then used AL, and the two dry paths both
used ECX. MSVC shared the zero store at 0x62cf99 and left the pops at
0x62cf4d. Reload the player data after the calls as in the original.

For the follower loop, `schedwant.py` reported equal priority for the
membership address addition and the index push. Binding the membership
reference before calling `GetMember(i)` put the addition first.

### Locate a shared call when a long run shifts by a fixed offset

In `CTaskSimplePlayerOnFoot::ProcessPlayerWeapon` (0x6b2610), MSVC put the
shared `SetTaskSecondary` path at 0x6b2d55 in the fight branch. The original
puts it after the throw constructor at 0x6b3119. This moved the intervening
code by 31 bytes even though the direct call counts agreed. Assigning the
fight and throw results to one local and jumping to a common label before
the reload logic restored the layout. Leave the other calls separate in
source and check which ones MSVC merges on its own.

### Replay scratch register choices in compiler order

`python3 -I tools/c2.py 6b2610 scratch --brief --steps 6` aligns the
compiler's scratch register picks to the original by IL block. The optional
`--steps` loop defaults to greedy search. It uses c2scope's `rasim` to try
one more insertion or removal
on top of the previous picks, stopping when the best single edit no longer
improves the count of exact blocks or breaks a tie on individual picks.
The offsets are relative to the compiled function. Picks can be out of
address order, including ones whose instructions disappear later.

To search the last trace without compiling again, run
`python3 -I tools/c2.py 6b2610 scratch --replay --steps 8 --beam 12 --anneal 2000 --seed 2 --keep-known`.
The trace belongs to the last source compiled by `scratch`, including a
possible `--src` variant. Omit `--replay` to refresh it. The beam keeps up
to 12 distinct combinations at each depth. Annealing then tries 2000 changes
within the eight-edit budget, occasionally accepting a worse score to escape
a local optimum. The report keeps the best result seen across both searches.

`rasim` counts a dropped pick as a hit, even in the group score.
`--keep-known` prevents dropping picks with known target registers.
Repeated `ins:N` entries mean multiple rotations before the same pick.

These are simulated edits. Recompile each source change and refresh the
trace before trusting a later pick number. In `ProcessPlayerWeapon`, naming
the player data read in the chosen-weapon test separately from the flags
read after `Using1stPersonWeaponMode` recovered the original register
rotation through the aiming checks. Keep the two reads on their respective
sides of the call.

### Check pointer registers when a conditional address calculation shrinks

At 0x6b3db2 the original tests the matrix pointer in ECX, adds 0x30 to
that register on the non-null path, and jumps over the fallback. With
the matrix in EAX and the position in ECX, MSVC computed the address
early with `lea` and saved two bytes. Alignment moved the following jump
table four bytes earlier even though every case destination agreed.

In `LookPos_6b26`, a local union lets the matrix and position pointers
share storage. Each member is read only after it has been assigned.
Using this helper for both positions in the subtraction restored the
registers and table offset. The camera vector addition also uses the helper
to preserve the x87 operand order for the x component.

### A shifted flag in AL can recover a long stretch of bytes

At 0x6b2b45, naming the shifted flags before testing bit zero puts the
result in EAX. MSVC emits the two-byte `test al, 1` in place of the
three-byte `test dl, 1`. The old one-byte offset disappeared later when
the compiler used the short absolute load into EAX for the timer.
Check both ends of a drift like this together. In `ProcessPlayerWeapon`,
binding the active weapon and its type before constructing the damage
calculator also recovered the length of the following event setup.

For a remaining rotation miss, compare the target register in
`scratch_target.json` with that pick's `cand` and `busy` in `scratch.json`.
At 0x6b3059 the original scales the slot index in ECX and loads the player
data after the comparison. Hoisting the player data into a local occupied
ECX, leaving only EDX for the scale. Calling `GetPlayerData()` in both
arms let MSVC merge the loads after the comparison, freeing ECX.

The Android reconstruction in `src/Code/Task/TaskPlayer.cpp` uses inline
getters for the target, player data, animation group and weapon properties.
These can affect scratch allocation even when the field reads look identical.
In the Steam function, repeating the two weapon type reads and using
`GetWeaponState()` also recovered the register choices at 0x6b308f.
Check the Steam branches independently. For example, Steam resets the
look pitch to zero in the other arm, which Android omits.

The last two index calculations that differ are at 0x6b2b26 and 0x6b2bc5.
At 99.91%, `rasim scratch` with `ins:29 ins:32` gives 124/124 known picks
without dropping any. Moving the heavy flag check into a separate
`if (mode == 0xc)` after the button chain, as in Android, recovered both
registers in a compiled trial. It also changed the earlier allocation of
EBX from `this` to `pad`. Check the prologue when trying that shape.

The scratch trace explains why those two choices move together.
In the six-byte build, picks 29 and 31 (blocks 87 and 92) are the
LEAs at +0x516 and +0x5b5. Both can take ECX or EDX. Pick 30 takes
its preferred EAX without advancing the rotation. The first LEA
therefore gets ECX and the second gets EDX. With the separate check
and a named previous frame, the trace visits +0x5b5 before +0x516
even though the final listing still puts +0x516 first. Replaying
block 92 ahead of 87 changes just these two integer picks. Look for
the `Check IL order` hint from `tools/c2.py 6b2610 scratch --steps 2
--beam 100 --keep-known`. It flags opposite register requests across
blocks. Verify the order in a fresh trace after changing the source.

The split ranges explain the change. In the 99.91% build the early
`this` and `pad` ranges both have priority 3. The later definition
(`this`, order 29 vs 25) wins EBX. With the separate check, `this` has
priority 2 in pass 4 and `pad` gets rescored to 5 in pass 5. Compare
`passes[].grs[].terms` in the two register snapshots, including the
live-through costs. The two ranges can be scored in different passes.

Binding both sides of the frame comparison to unsigned locals inside
the short-circuit test restored EBX but changed the register for the
previous frame. Binding the comparison result to a bool instead also
restored EBX and the index registers, but emitted `setb; test; jne`
instead of `jb` at 0x6b2738.

The Android line table survives in the matching repo even without the
shared library. From that repo, recover the original ARMv7 lines with

```sh
tar -xOf orig/armv7/pieces.tar.zst obj/ARM-Android-NVIDIA/OSWFinalRelease/TaskPlayer.o > /tmp/TaskPlayer-arm.o
llvm-dwarfdump --debug-line /tmp/TaskPlayer-arm.o
```

In this table file 10 is TaskPlayer.cpp. The button chain has entries at
339, 343 and 345. At 0x537c9a–0x537cb2 the entries alternate between
Ped.h:932, TaskPlayer.cpp:350, Weapon.h:96, TaskPlayer.cpp:350,
WeaponInfo.h:313 and TaskPlayer.cpp:350. This supports a separate heavy
check with nested inline getters. See Android commits 9413cd0e and
89badd9c for the reconstruction and final ARM match. Steam compares the
returned byte with 4 and 3 at 0x6b2b16 and 0x6b2ba7 where Android uses
2 and a GetBlock call. Keep the Steam tests when trying that structure.

**Resolution (0x6b2610 matches).** The separate `if (mode == 0xc)` check after the
button chain is the right shape. The EBX contest it disturbed (`this` against `pad`)
was decided by block pressure, not by the check. Spillcosts scores a reference as
`2 * P_b` and a live-through block as `-P_b`, where `P_b` counts every register
candidate the block references, constants included (`~/Projects/c2scope/docs/c2/regalloc_cost.md`
section 4.3, `immcand.md`). The block that stores the weapon accuracy and calls
`pad->WeaponJustDown(ped)` had `P = 5`: `info`, `pad`, `ped` and the constants `1` and `-5`.
`-5` was a candidate only because it had two uses: the `and al, 0xfb` of `? 95 : 100`
and the `and dword, ~4` of the player flags. With `m_nWeaponAccuracy` as `char`, both
are the word 0xfffffffb. As `unsigned char` the first is 0xfb, the two no longer share,
`-5` is not a candidate, and `P = 4`. That takes 2 from `pad` and gives 1 to `this`:
a tie at 3, which the later definition (`this`) wins.

General rule: **the signedness of a byte field can change register allocation without
changing an instruction**, through the candidate status of a narrowed constant. When
two ranges are within 3 priority points, list the block's candidates
(`passes[].blocks[].P` and the `terms` with a cost in `rsnap.json`) and look for a
constant that should not be shared. A named call result (`bool b = f()`) adds a
candidate to a block for free; a named load compared with a constant does not.

## Small loops and inlined helpers (2026-12-13)

- The storage declaration can determine the loop shape. At 0x7324c0 the
  three plate textures form one array. Indexing it gives MSVC the cursor
  and end address. At 0x5f76c0 the plant manager uses four independent
  arrays per resource type. Passing the four slots at index i by reference
  keeps one byte offset and four base relocations.
- In the pool shutdowns at 0x406060 and 0x4437b0 MSVC keeps the incoming
  pointer in eax until the first free and a copy in esi across the calls.
  DestroyPool preserves both uses. Check the final zero stores with
  relocs.py because swapping the globals leaves the masked bytes unchanged.
- At 0x637b20 MSVC inlines RsEventHandler for constant event IDs. Separate
  failure checks for device selection and engine startup produce one shared
  cleanup before the success path. Combining them with `||` moves the
  cleanup after the success path and reverses the last branch.
- In nested array loops, try passing the current element by reference to
  a small helper. At 0x655130 and 0x6551a0 MSVC inlines the per-sequence
  reset and uses the repeat field as the outer pointer base. Repeating
  `gSequences[r]` in the loop picks the current task index as the base.
- When a buffer pointer survives a call and a scan, initialize it before
  the call and index through it for the scan. At 0x547000 this keeps the
  return cursor in esi and gives the scan its own pointer in eax.
- When a loop clears two fields per entry, check which field the original
  uses as the pointer base. An indexed loop with an `unsigned short` counter
  gives MSVC the second field as its base in the mission cleanup initializer
  (0x899620) and the message loops (0x6cb810, 0x6cb870, 0x6cc7a0, 0x6cc7e0).
  The compiler still emits a pointer and a countdown. A source pointer loop
  based on the first field changes the displacements.
- In CDecision (0x61c830 and 0x6205d0), clearing each small array with
  `memset` makes MSVC share a zero register at the right point in the loop.
  This also avoids casting the byte arrays to wider, potentially aliased types.
- If an inlined switch with several allocations differs only in the exception
  state stored at `[ebp-4]`, check both the order of the calls in the caller
  and the order of cases in the helper. At 0x664fb0 the finished path comes
  first and the steering wheel allocation is the second case in CreateSubTask.
- MSVC can choose argument registers for a static function based on its
  body. In RasterRender_4d4ee0 a common result returned after the switch
  recovered all three callback wrappers at 0x4d4fa0, 0x4d4fc0 and 0x4d4fe0.

## Small-function retry round 3 (2026-12-13, 186 of 201 matched)

Check these before variants. Each one fixed several functions that two earlier rounds had left.

**Read past the listed size.** `./match` compares the size in `build/functions.tsv`. A branch to an address after
the listed end means the function is longer: 0x4a3130 (87 -> 92), 0x68cf60 (93 -> 189), 0x4b9910 (82 -> 181),
0x732560 (95 -> 1039), 0x732ff0 (69 -> 2232). An "exception handling differs" note was often an inlined callee.

**Return type and signature**
- `mov eax,1` / `xor eax,eax` tails plus one `xor al,al` tail: the function returns `bool` and ends in
  `return a && b;`; an early `return false;` gives the `al` tail (0x4a3130, 0x4b9f80).
- `test; setne al`: `if (a & b) return true; return false;`. `return (a & b) != 0;` gives `neg/sbb/neg` (0x4b3510).
- `mov eax,[m]; lea edx,[eax+1]; mov [m],edx` in a "void" function: it returns the old value (`return count++;`) (0x4b0300).
- By-value `CVector` return, not an out pointer: the loads of the source come before the first store (the return
  slot does not alias). Same ABI. `return CVector(a * k, b * k, c * k);` (0x458d50, 0x705640, 0x421bd0, 0x693180).
  Check matched callers first: a by-value call changes symbol order in the caller. `CPlaceable::GetForward`
  (0x41dbf0) matches by value, but then 0x6b2610 loses one x87 operand order, so it stays an out pointer.
  In a caller, the result used through `eax` is a temporary bound to an inline function's reference parameter or a
  `const CVector&` local; a named `CVector` copy reads the frame slot.
- By-value `CVector` parameter passed to an inline `const CVector&` setter: `fld; fst [local]` copies before the
  branch; the caller fills the argument slots with integer moves (0x707480, 0x7074e0).
- A `static` function can take an argument in a register (`movzx eax,al` at entry, or `esi`): declare it `static`
  (0x732560, 0x732ff0, 0x4d55a0). A PREFIX result afterwards can mean a missed next function (0x4d55f0).
- An unset local returned on one path sits in a dead argument slot: `int id;` with no initialiser, `// sic`
  (0x4a09d0, 0x5ae050). Next to `cmp byte [ebp+N],0` it also shows the parameter is `bool` (0x6ccf90).

**Inline helpers (the Android source usually has them)**
- `setbe al; test al,al` after a timer compare: inline `bool CTaskTimer::IsOutOfTime()` (include/tasks/TaskTimer.h).
  The open-coded compare folds to one `jcc` (0x494140, 0x422240, 0x65a620, 0x6937d0, 0x6cab20).
- `sub eax,[start]; sub [length],eax` with the flag store first: `reset = true; const unsigned& e = now - start;
  length -= e;`. A plain local becomes `add [length], start - now` (0x65e840, 0x691e70, 0x692d80, 0x691e10).
- `push arg; lea ecx,[ecx+4]` before a member call: an inline accessor on the owner
  (`GetIntelligence()->GetTaskManager()->...`). Direct member access gives `add ecx,4` (0x6848f0, 0x63f5d0).
- `mov ecx,[flags]; shr ecx,9; test cl,1`: an inline `bool` getter with `(flags >> 9) & 1`. In place it folds to
  `test dword,0x200` (0x6758b0, 0x675900). For a byte: `bool b = (f >> 3) & 1;` (0x63a180, 0x4db7a0).
- Pool loops: `T* d = pool->GetAt(i); if (d && ...)` on the global, no pool local. The inlined `GetAt` ternary gives
  the unused `push ecx` slot and the reload of the pool pointer (0x404ba0, 0x405210, 0x405810, 0x41bbb0, 0x41bc10).
  `delete pool` with an inline dtor that calls `Flush` gives the unused `push edi` (0x766640, 0x4a3000).
- List flush: `old = n; n = n->next; old->Remove(list); delete old;` with the unlink inlined (0x546eb0, 0x567ec0, 0x567f20).
- List walk: no named object local; repeat the link-to-object conversion, `while ((l = l->next) != 0)` (0x4e08b0).
- Position per component: `Pos(e)->x, Pos(e)->y` (two `lea` after one null test), not one pointer local (0x680500, 0x424ea0).
- Float `Min(a, b)` as an inline helper is not the ternary in place (0x5fb600).

**Switches and block order**
- Null-folding switch: `T* next = 0; switch (..) { case A: next = ..; break; } return next;`, one assignment per
  case, keeps `xor edi,edi` (0x668aa0, 0x669050, 0x682a50, 0x684510, 0x65a490, 0x6178d0, 0x4d6190).
- EH state at `[ebp-4]` = allocations per inlined factory call * call index + case index: it gives the call order (0x664ed0).
- A jump table whose cases load two constants then store through out pointers: `col = K; row = K2; break;` per case
  and the stores after the switch (0x732560).
- `test p; jne; push p; jmp; push 0` for an argument: `if (!p) F(0); else F(p->x);`, not a ternary
  (0x757ee0, 0x5f48a0, 0x757690).
- Separate `if (!F()) return false;` statements, not one `&&` chain (0x5d7580). Nine `if (x[n]) return true;` lines,
  not a loop (0x5bb710). Two written blocks, not a 2-iteration loop (0x763e50).
- Tail recursion is a source shape: a loop that jumps to the top with `this` or the arguments replaced is
  `return F(...);` as the last statement (0x57c160, 0x4cebb0, 0x568440).
- Top-tested search loop with a `jmp` back: `while (!found && i < N) { if (hit) found = true; else i++; }` (0x476130).
- Single-entry loop: `do { if (hit) { ..; return; } i++; t++; } while (i < 1);` (0x4505c0).

**Loops and counters**

- At 0x620600 the Android source's unused array of six candidate indices
  explains eight bytes of stack space after alignment. Storing the input
  index alongside each accepted candidate keeps the ascending loop counter
  even though MSVC removes the stores. Padding the task array instead
  produces a countdown and changes the register allocation.
- At 0x6240a0 reuse one index across the collection and targeting loops.
  Separate declarations let the second index reuse the list parameter's slot.
  Naming the ped type before calling GetPedTypeBit also restores the scratch
  register order for the remaining calls.
- An `unsigned short` / `short` / `unsigned char` counter stops unrolling and gives pointer + countdown
  (0x479fe0, 0x5d7ce0, 0x468a80, 0x45f4a0, 0x46f930). `unsigned int` against `int` swaps two init instructions (0x617520).
- `mov eax,0xffff; add word [g],ax` = `--g` on an `unsigned short` (0x4990c0).
- `arr[i].field` at each use against a pointer/reference local: both directions occur. Repeated indexing keeps
  separate byte stores (0x5d4ad0, 0x74ed20); a pointer local taken inside the loop gives the cursor
  (0x625070, 0x5475b0, 0x5fa550, 0x450d00).
- Read a field twice (`if (t[n] != -1) F(t[n] + K)`) when the original has `cmp [mem]` then a load (0x5a1e70, 0x5b3880).
- A bare counting loop with a dead pointer increment is a search loop whose effect folded away (0x4d2e50, `// sic`).

**Globals**
- `mov al,[g]; test al,al` on every read of a bool global: it is `volatile` (0x59cba0, 0x59cbf0, 0x779220).
- A global load that the original does before a store through a pointer, or a global store scheduled late: the
  global is file-`static` (0x5f9030, 0x4d5560, 0x6d0b50, 0x4e04c0).

**Constructors**
- Init list in member declaration order; a member with its own ctor keeps its place only with a typed member
  (`CTaskTimer`, `CNodeAddress`) (0x63a250, 0x5a7770, 0x4d92f0).
- Stores of an inlined member helper go through a pointer to the member (`void** l = link; l[0] = 0;`,
  `CTaskTimer* t = (CTaskTimer*)&field;`); direct member stores get rescheduled (0x4d8f40, 0x695430, 0x6c0290).
- Do not repeat in a derived inline ctor what a member ctor already stores (0x69d180).
- Adjacent 1-bit initialisers must be real bitfield stores (0x639d60 and the three ctors that inline it).
- A `Clone` that calls a same-file ctor the original inlines: match the ctor first (0x640ef0 -> 0x6434c0).
- Unused `push edi` in a ctor with an unrolled clear: the loop bound covers the next field too (0x617db0).

**Still open** (same difference in each): `cmp [this+K],0; je; mov eax,[this+K]` where ours loads once
(0x421d10, 0x4259e0, 0x54ec70, 0x7685a0); a callee kept out of line in the caller's own file (0x75cbf0 / 0x75cb80).

### Switch results and register allocation

At 0x637a10, direct returns from each case swapped ESI and EDI throughout the dispatcher.
Assigning the result in each case and returning it after the switch fixed the register order.
Keep the explicit default assignment too. Letting the incoming result fall through unchanged
shortened the function by 12 bytes.

### Check later uses of a vector after changing its scaling

In `CObject::ProcessControl` (0x5b9320), spelling out the three angular
components in the inline water damping helper recovered the multiplies
at 0x5b97ac, 0x5b97b4 and 0x5b97c4. It also reversed the order of the
Y operands at 0x5b98b5 and 0x5b9924. Passing the velocity by reference
to the inline force calculation and updating it through that reference
fixed both when the squared speed still came from the member directly.

### Keep the narrow operand for a repeated integer multiply

In `CPed::ProcessControl` (0x605200), the fade comparison uses the full
unsigned elapsed time, but the subtraction stores only 16 bits. Saving a
`short` copy of the time before loading the rate gives `imul ecx,eax` at
0x605531 and 0x60556d. Casting the product or swapping the factors in the
source gave `imul eax,ecx` instead. Keep the wide time for the comparison.

### Preserve a repeated sum when matching ADD versus LEA

In `CHeli::ProcessControl` (0x6fb920), two comparisons use the same timer
plus a delay. Naming the sum recovered `add eax,ebx` at 0x6fbedb but changed
the scratch registers for the following calls. Binding the timer member by
reference before the guard and saving the matrix pointer locally inside it
let MSVC reuse the sum and keep the original scratch registers. The extra
byte of the previous LEA had shifted the code up to the aligned loop at 0x6fc120.

### Check both stores when matching a clamp

In `CTrain::ProcessControl` (0x708a20), the six clamps starting at 0x709b92
each store the lower-bounded component before checking its upper bound.
An inline maximum taking floats by value produces the first rounding
step. A direct ternary on the stored component lets MSVC keep the value
on the x87 stack for the upper bound. Calling a second by-value helper
added a store and reload at each upper bound.

### Recover switch order from jump targets

In `KeyboardDown` (0x7773a0) and `KeyboardUp` (0x7779e0), most cases
store the same value at different addresses. Relocation masking hides
which store is which. Group key codes by jump-table target, check each
target's destination word, then order the groups by target address.
Both handlers put the shared F1–F12 block last, just before the default.

### Space duplicate switch arms by the scratch register rotation

In `CCam::Process` (0x534e40), the first wrong scratch register was ECX
instead of EDX for `&target` at 0x535a57. Giving mode 0x2e a separate
`Process_M16_1stPerson` call after both `Process_Rocket` calls restored
the rotation. The first call uses ECX, the two intervening calls use EDX
and EAX, and the duplicate uses ECX again. MSVC merges the identical
blocks after register allocation, leaving the next call with EDX.
Adjacent duplicates used different registers and emitted an extra call.
Check the jump table and relocations since several label arrangements
can give the same instruction sequence.

### Share a vector reference from its first use

In `CCam::Process` (0x534e40), the Y and Z additions at 0x53541d and
0x535429 loaded a temporary before the global position estimate. Swapping
the operands in the source had no effect. Naming the estimate with a
`const CVector&` before the distance check and using it throughout the
smoothing branches recovered both load orders. Introducing the reference
only at the addition was too late.

### Check the first field access in consecutive vector scales

In `CAutomobile::ProcessControl` (0x6dfe40), the two X multiplies at
0x6e18af and 0x6e18d1 had opposite load-order errors. The extra x87
instructions in one cancelled the size difference in the other.
Reading `axis.x` before computing the scalar and assigning Y and Z
afterwards put the scalar's symbol key between the field keys.
Writing the first scale component by component and using `Scale` for
the second recovered both instruction sequences. Check Y as well.
Copying all three components before the scalar reversed the Y loads.

### Endpoint references around a projection switch

In `ProcessLineTriangle` (0x412b10), using `line.start` and `line.end`
through one local line reference left a 0x44 frame. Binding separate
`const CVector&` references to the endpoints restored the 0x48 frame
and reuse of the X difference when recomputing the contact point.
Binding them before unpacking the plane swapped the argument slots
used for spills throughout the six cases. Binding them immediately
after unpacking the plane matched.

### A separate Z product in a plane distance

In `TestLineTriangle` (0x412580), the start point's Y load came before
the normal's Y load in two multiplies and one add. Naming the Z product
as a `double` before summing X, Y and Z fixed all three pairs. Keep the
`float` cast on the sum before subtracting the plane offset, as in the
inlined `DotProduct`. A separate Z product also works for the centre in
`ProcessSphereTriangle` (0x415290).

### x87 cleanup on an early return

In `TestSphereSweepTriangle` (0x4143c0), only the register in the
`fstp st(1)` at 0x4145c5 differed. The order of the dying movement
components affected the pop sequence. Mentioning X before the ratio
and Z after it matched both the cleanup and the scaling on the other
branch. Mentioning both before the ratio added an `fxch` at 0x4145e7.

### Equal x87 weights in short-circuit tests

In `TestSphereBox` (0x4109f0), `fields` reported equal second-pass weights
for the Z addition. A volatile read to put the radius first for Y also
reversed the Z loads. Splitting the rejection tests by axis, naming the
radius by value for the Y addition and binding Z by reference just before
its two tests matched all three axes without volatile reads.

### Opposite x87 operand orders in one vector scale

In `TestSphereTriangle` (0x414c50), `fields --all` showed that MSVC created
the X field during inlining and Y after inlining. The reciprocal needed to
sort between them. A direct `(void)vecAxisA.y;` makes MSVC create Y while
reading the function. Placing it next to the division fixed the multiply
at 0x414e04 but reversed the loads at 0x414db2 in the preceding length
calculation. Moving it past the edge tests matched both. Check earlier
uses of the same field when moving its first explicit mention.

In `CCam::Process_AimWeapon` (0x52ed00) the final blend loads the scalar first for X
(0x5304ca) and the component first for Y (0x5304d9). Check both with
`python3 -I tools/c2.py 52ed00 fields --all`. The scalar's sort weight must fall
between the two component weights. Swapping the vector and scalar in C++ can leave
both sorts unchanged.

Try [`realize try-x87 --pools --top 1`](c2.md#replaying-x87-symbol-pools)
before manually grouping constants. It replays the allocation stream and checks
the proposed order against the other x87 sorts.

The static vector's X field was created during inlining. Y came later, when MSVC
scanned address-taken objects. Naming the stick threshold, idle angle and heading
limit as local `static const float` values filled the remaining slots in a group
of 32 global symbol keys. Y started a new group at key 3808. The resulting weights
were 172957 for X, 173310 for the scalar and 187422 for Y. One more named constant
moved the allocation boundary again and lost the match. Check the actual keys and
the new weights when applying this elsewhere.

Also check `score.py 52ed00 --relocs`. Two multiplies involving the time step
looked exact with addresses masked, but the globals were reversed. Reading the
time step through an inline accessor delayed creation of its symbol and fixed both.

### One reversed multiply in an unrolled loop

At `0x519e30`, MSVC emits six copies of the sphere test per iteration. Only the
first Z multiply was reversed. `fields` found no paired sort. Loading the radius
into a local before the dot product and naming the dot result separately fixed it.
Try the two declarations together when either one alone leaves a swap.
At `0x523a30`, binding the center and dot result by const reference preserved
the other sphere tests. Check relocated operands too. Reversing the source order
of the initial clip product fixed the globals at `0x523a96` and `0x523aa2` while
leaving the masked bytes unchanged.

- **x87 operand order of a commutative op is a symbol-key sort** (`HydraulicControl`, `0x6ce1a0`): MSVC
  orders `a * b` by the operands' symbol keys (higher key first); source order does not matter. A global's key
  is made at its first mention in the function. To put the time step first in `ts * k`, read it through an
  inline getter (`return gTimeStep;`): its symbol is made later, after the constants'. Find the keys with
  `c2.py <addr> symkeys keys` and the sorted IL with `c2.py <addr> fpp --at-orig VA`.
- **Two `fldz`/`fld1` loads where ours shares one** (`0x6ce1a0`): a `static const float fZero = 0.0f;` for one
  use (an init, not the clamp compares) gives MSVC a separate constant symbol. Use this when
  `realize try-constants` cannot read the listing.
- **Port from `../gtasa-android-matching` first** for functions it has: its DWARF-based shape and locals took
  `0x6ce1a0` (3.5 KB) from 11% to 99.5% instructions before any tuning. The PC build inlines `CMaths::Max`, reads
  wheel scale through `GetWheelSize`, and uses float tweak values widened to double (`0.4f`, not `0.4`).
- **Inline accessor calls set x87 operand orders** (`ProcessSuspension`, `0x6de250`): each inline expansion
  makes frame symbols (`this`, parameters), which shift the symbol keys of later operands. Where Android reads
  `GetMatrix().GetForward()`, a direct `m_matrix->up` sorted two multiplies the wrong way; small
  `__forceinline` accessors fixed both. `c2.py <addr> symkeys levers` names the wrong sorts and the edit kind
  (`add:frame@...` = more symbols before that point). When every solver answer flips other sorts, the source
  shape is still wrong: compare with Android first.
- **A by-value declaration of an out-pointer helper** (`Multiply3x3`, 0x5b3260, same ABI) fixed the scratch
  registers of the copy-out after the call where `*Multiply3x3_MV(&tmp, m, &v)` did not (`0x6de250`).

- **Balance x87 changes between two uses of the same field** (`CPed::ProcessBuoyancy`, `0x5fdc70`).
  Both swim timer increments need the time step loaded first. Giving the mass-scaled buoyancy its own
  local moved the first timer's optimizer key from 1009 to 1008, fixing that addition but reversing
  later operations. Initializing the vertical probe's `endZ` from `pos.z` and subtracting the distance
  in a second assignment restored the later operand orders. Check both sites with `c2.py 5fdc70 fields --all`.

## Seen in the small ProcessControl overrides (2026-12-16)

All seven were ported from `../gtasa-android-matching` first, then tuned. What the PC build needed on top:

- **`mov eax,[x+0x18]; push eax` where ours picks ecx** (scratch pick prefers eax, `c2.py <addr> realize
  why-scratch` says "pref eax"): the argument is a named local, `RwObject* clump = m_ped->m_rwObject;
  F(clump);` (`CHandObject`, 0x5b5b20, 0x5b5bb0, 0x5b5d60).
- **A matrix copy that uses `lea edx,[tmp]; push edx`** (not the constructor's returned `eax`) and destroys
  the temporary at once is a block-scoped named local: `{ CMatrix m(src, false); *dst = m; }`. An
  explicit `m.~CMatrix()` adds a second destructor call at scope end (0x5b5b20).
- **Loop increments ahead of an `if` that skips the loop** (`inc eax; add esi,0x40` before the test of
  0x5b5bb0): the source has `index = n + 1; ++p;` before the `if` and increments at the loop's end.
- **`cmp; je; push A; jmp; push B` then one shared call** is `if (c) x = F(h, A); else x = F(h, B);`.
  A ternary argument gives `neg/sbb/and/add` (0x5b5d60).
- **A return placed in the cold tail with `or eax,-1`** while the next test jumps short to the shared
  `mov eax,ebx` tail: `if (!(health <= 0.0f)) { search } else { return -1; }`, not an early
  `if (...) return -1;` (which stays inline) and not the fall-through form (which returns the variable)
  (`CCopPed::AddCriminalToKill`, 0x5f9e80).
- **Switch cases with the same tail**: write each case's statements out in full (as Android does); the
  compiler merges the tails. `goto`s to a shared label and a `sight` temporary give another layout (0x5f9c50).
- **`fcom QWORD PTR const` where ours has `fcom st(1)`** in an inlined clamp: the constant is the first
  operand of the comparison, `Max(a, b) { return b > a ? b : a; }` called as `Max(value, 0.0f)` (or
  `a > b ? a : b` called as `Max(0.0f, value)`). `a > b ? a : b` with the value first reuses the `fldz`
  on the stack (`CTrailer`, 0x703db0).
- **A flag byte read once before a loop** (`mov cl,[g]` at the top, `test cl,cl` in each unrolled
  iteration): the global is `static bool` (a function-local static in Android). A plain `unsigned char`
  global is reloaded each iteration, and a local copy gives another order (`CMonsterTruck`, 0x6fcd50).
- **One x87 add with swapped operands after everything else matches** (`m_offset.x + m_moved.x`,
  0x5ccbf0): `fields` showed an `$o` temporary against the inlined `operator+` parameter. Reading the
  matrix through the inline accessor in the two earlier assignments (`GetMatrixRef() = bone;`) fixed it;
  128 spellings of flags and stores did not move it.
- **`mov eax,[esi+0x14]` ... `mov edi,eax`, the matrix in two registers around a call** (0x702bf0): the
  matrix comes from the inline accessor (`GetMatrixRef().right + Multiply3x3(GetMatrixRef(), com)`) and the
  helper is declared by value (`CVector Multiply3x3(const CMatrix&, const CVector&); // 0x5b3260`). A
  `CMatrix*` local or `m_matrix->` gives one register and a 4-byte shorter function.
- **`(unsigned)(gTimeStep / 50.0f * 1000.0f)` inline** (`fnstcw ... fistp QWORD`) in 0x6fdf40 is the
  inlined `CTimer::GetTimeElapsedInMilliseconds` (out-of-line copy 0x41cbe0), subtracted from an `int`.

### Script command switches

- Check the scope argument even when GetPointerToScriptVariable ignores it.
  Steam passes 1 for locals and 2 for globals. The first three dispatchers
  need the variable readers in their unit for ECX reuse (0x46b04a, 0x46b053).
- Identical jump targets can come from independent cases. In 0x46e2f0,
  keeping separate 2D and 3D LocateChar calls increases the use count of
  the command argument. MSVC assigns it EAX and the switch index ECX, then
  merges the duplicate calls. Stacking the labels swaps the registers.
- Look for a shared byte result when the compiler stores a comparison into
  a stack slot then pushes the entire word. Explicit true and false arms
  recover this pattern in 0x46e2f0 even for a single integer comparison.
- A case ending in `break` can put a local after the switch in compiler
  visit order without moving the emitted case. In 0x46bcf0 this places the
  drive destination at EBP-0x48 and the sphere centre at EBP-0x3c.
- In 0x48ee20, commands 1024 and 1031 assign the vector constructor
  result to a shared offset, bind the matrix pointer to a local, and
  call the by-value Multiply3x3. Passing the matrix field directly
  changes the scratch register for the return buffer. The two cases
  then lose their shared tail, changing epilogues across the switch.
- In command 733 at 0x484e70 the nested roof check lets the compiler
  reuse the command slot for the pedestrian height and then the output
  flag. Early continues made those locals interfere and shifted the
  coordinate slots in other cases. Copying the pedestrian type into
  an integer with memcpy makes MSVC pick EAX for that argument.
- In ProcessCommands1200To1299, moving the two node addresses to
  function scope restores the two initial stores of 0xffff and the
  ECX reloads across the switch. In 1209, keeping the zeroing loop
  in both failure arms lets MSVC fold them. Check the relocations
  even on MATCH. Reversing the stores can leave every unmasked byte
  identical while writing the script parameters in the wrong order.
- In ProcessCommands1500To1599 the lifetime of the event in 1585
  depends on how the free-seat loop exits. Returning early at several
  points creates extra destructor references before folding. Nesting the
  tests and breaking at the first free seat lets MSVC share its slot
  with the second direction in 1565. A 12-byte vector is at the high
  end of the 24-byte slot, so the two EBP offsets differ by 12.
- In commands 2161 and 2162 MSVC compares the switch count in memory,
  then loads it once for the loop. Compiling AddPair_475b80 in the same
  unit lets the optimizer see that the call preserves the count, even
  though it still emits the call. A local snapshot taken before the
  loop instead reuses the load from the preceding comparison.

## Swim and sprint control (2026-12-16)

- At 0x6b7190, MSVC emits a call to Min but knows it cannot modify the water
  level passed by address to GetWaterLevel. With an ordinary external declaration,
  `c2.py 6b7190 regs --all-classes --why surface` showed four references and
  zero benefit. A local `__declspec(noalias)` declaration restored the x87
  load before the state test and the reload after Min. Check the callee first.
  Min at 0x404350 only compares two by-value floats.
- At 0x6272f0, a single float local for the clamped sprint counter lets the tap
  and hold branches share the store at 0x6273ef. Assigning the result of each
  inline clamp directly to the member duplicated the store and its jump.
  At 0x6b6900, testing for a valid animation first in four branches made
  MSVC merge the missing-animation resets into two shared blocks.

## Four near-misses closed with Android shapes and sort weights (2026-12-17)

- **Named `MagnitudeSqr()` results before the test** (`PlantMgrScanTriangles`, `0x5f86e0`): seven
  `DotProduct(d, d) < r` terms in one condition left one x/y pair reversed. The optimizer temporaries of that
  pair had keys 1781 / 1783; no small key edit helps (`symkeys levers`: 0 of 782). Android's shape
  (`const float s = d.MagnitudeSqr();` locals, the three midpoints declared after the first four) matched.
  Port the Android statement order before reading keys.
- **The 32nd frame symbol starts a new key block** (`CalculateWavesForCoordinate`, `0x721500`): frame keys
  0..31 fill first, the next frame symbol gets key 640 (`symkeys keys`). `*pNormal += CVector(c, 0, 0)` loaded
  `[pNormal]` first because the temporary's x view had key 27 (hash below `[p+0]`, 0x2025). Android's inline
  `SinTabel` / `CosTabel` helpers add frame symbols; the view moved to the second block and sorted first.
  The `+=` with a temporary vector (not three component statements) also gives the temporary its own slot.
- **Check the second sort when two fields share a base** (`CEntity::Process2dEffects`, `0x5430a0`).
  In `b + (c << 8)`, pass 2 of `symkeys sites` shows the earlier test of `c` left its address in a
  compiler temporary. The shift and the load of `b` tie on SU and count, but only the latter still hashes
  directly from `fx`. With `fx` at key 5 the load loses (0x14a vs 0x258). Naming six effect types and
  three other constants before the loop moves `fx` to key 14 and puts the load first. Both reads stay
  byte-sized in C++ and the result matches. The old masked dword read risked misalignment and aliasing.
- **Indexed loop, not a walking pointer** (`FxPrimBP_c` load, `0x5d6ba0`): `dst[i] = src[i] * k` matched where
  `float* p = src; ... *p++` stored the pointer one instruction early. The compiler makes the stack pointer
  temporary itself.
- **An earlier compare controls an x87 edge pop** (`ProcessDummyTrainEngine`, `0x50c2b0`): `fstp st(0); fstp st(2)`
  against ours `fstp st(3); fstp st(2)`. Two webs die on the edge and are popped in GF order
  (c2scope `docs/c2/x87.md` rule 11). Ours: double 0.0 = GF3 (pop 11), double 1.0 = GF4 (deferred at pop 10,
  its piece pops last: the web reaches `tilt + 1.0` after the calls). The original has them the other way.
  Inert: if/else for the ratio and the speed, `up` declared first, `1.0f` at the tail, `0.0` in the pedal tests.
  MATCH with `lower < 0.3` in the earlier tilt clamp instead of `0.3 > lower`. The clamp emits the same
  bytes, but c2scope `regs --all-classes` shows 0.3 moving from GF1 to GF3. That forces the overlapping
  double 0.0 into GF4, leaving GF3 free for double 1.0 after the clamp. Only the pop at 0x50c577 changes.

## HUD and effects (2026-12-17)

- **A scheduling difference can start in register allocation.** In
  [DrawSpriteRotated](c2.md#checking-scheduler-dependencies), the packed
  color is shared by four vertices. Computing it once before the loop let
  MSVC reuse one register across channels. Packing inside the loop and
  casting red to a byte at the pack let all three products stay live together.
  Check `schedwant --barriers` before searching for priority changes.

- **A repeated inline helper can become a real call.** At 0x595890 the seven
  stat bars shared a helper that MSVC kept out of line. Expanding the draws
  at each site restored the missing instructions. With five stack offsets
  left, `tools/c2.py 595890 slots` showed that the level shared the weapon's
  slot. Normalizing the stat value in place gave that slot to the value and
  moved the level to EBP-4. The resulting 3203 bytes and 244 relocations match.
- **Check linkage before rewriting a loop.** In RenderRainStreaks (0x75d610)
  the four pointers to the streak arrays are private to the function's unit.
  Giving them internal linkage lets MSVC keep the base addresses and their
  differences across the initialization loop. The original also indexes
  both vertices directly and rounds each random offset before adding it.
- **Look at which side of a call computes the packed color.** At 0x747b60
  the pack belongs inside the vertex loop. Moving it before the loop extended
  its lifetime across buffer management and changed register allocation.
- **Check which comparisons consume rounded values.** In DrawRadar (0x5966f0)
  both builds had 27 x87 rounding points. A shared float limit chained two
  stores together. Converting the full height separately for each clamp
  restored the comparisons at 0x596ae4 and 0x596b01 and recovered six exact
  instructions. Use [x87round --why-unpaired](c2.md#explaining-immediates-stack-slots-and-rounding)
  to see the producers and consumers.
- **Check earlier matrix loads when a later scratch register differs.**
  In DrawRadar, using `GetMatrixRef()` for the two vehicle matrix reads
  restored EDX at 0x5967c4 and ECX for the model check at 0x59696d.
  Keep both vehicle lookups in their original order. The Android armv7
  debug info for `CHud::DrawRadar` in `hud.o` also identifies the four
  corners as `CVector2D verts[4]`. That substitution kept the same bytes.
- **Combine changes to scalar lifetimes before judging the byte score.**
  In DrawRadar (0x5966f0), updating the base angle through a reference
  keeps both round trips on one four-use element at EBP-4. Making the
  corner angle a field separates it from the index. Together these changes
  improved the exact instruction count from 516 to 533 while moving the
  index store later. Sharing the screen-height local across two blocks,
  with a fresh assignment in each, then put both reads at EBP-8 and
  restored the store order. All 538 instructions match. See the
  [slot replay](c2.md#solving-several-drawradar-slots-together).
- **A reference can change the cost of a repeated immediate.** In
  DrawCrossHairs (0x59a7f0), binding the second weapon lookup to a
  `const int&` drops the allocator's benefit for 43 from one to zero.
  Both comparisons still compile to `cmp [base+index*4+0x5a0],0x2b`.
  Naming the texture key also fixes the scratch registers in the later
  render-state calls. For the last two stack slots, binding the scale
  reference before computing Y changes the x87 reload order without moving
  the call. See the [immediate and slot replay](c2.md#explaining-immediates-stack-slots-and-rounding).

## Switch with local events: default branch, inline AddEvent, unit-local forceinline (2026-12-18)

- **A missing `default:` let MSVC shrink-wrap the callee-saved pushes.** At
  0x623150 the original has `push ebx; push esi; xor ebx; push edi` in the
  entry block and one shared epilogue. Adding `default: added = false; break;`
  (the same value as the initializer) stopped the lazy saves, restored the
  single epilogue and let the shared case tails merge. The `default:` assignment
  is compiled away, but it changes the CFG seen by save placement and tail merge.
- **`CPedIntelligence::AddEvent` returns `CEvent*` and is inline in the header.**
  The original mangling has `QAEPAVCEvent`, and 0x623150 inlines the wrapper to
  `GetEventGroup()->Add`. Keep 0x41cda0's out-of-line body in SimpleBikeAI.cpp
  behind a `CEVENT_ADD_EVENT_OUT_OF_LINE` declaration guard.
- **Mix of `AddEvent` and direct `GetEventGroup()->Add` gives the two case tails.**
  Cases 0-3 and the normal hate / BadlyLit paths use AddEvent; the group-less
  riot hate path uses `GetEventGroup()->Add` directly.
- **Inline a constructor the 16.00 cost model rejects only in the caller that
  needs it.** CEventAcquaintancePedHateBadlyLit's ctor is inline in the original
  (0x61b440 is its out-of-line copy called by CloneEditable 0x61b4d0). The
  16.00 inliner rejects it at 0x623150; a macro in
  AcquaintancePedHateBadlyLitInline.h keeps the natural out-of-line copy and
  forces the inline only in PedAcquaintanceScanner.cpp.

- **Name just the first pointer in a chain before a call.** At 0x68ff70,
  `c2.py 68ff70 scratch --steps 2` predicted that removing pick 62 would
  fix both loads of `client` around the line-of-sight call. A local
  `CPed* punter = client` for reading and clearing the collision flag
  gave EAX before the call and EDX after it. Naming the vehicle instead
  left both wrong. Reload the client and vehicle after the call to
  restore the flag as the original does.

- **A call can survive even when MSVC sees the inline definition.**
  At 0x646b90, `c2.py 646b90 loadcse` showed that the call to
  `CVector2D::Magnitude` invalidated the target's vehicle pointer.
  Steam keeps the pointer across that call. Making the body from
  0x4219e0 visible in the caller's unit preserved the call, removed
  the reloads and let the last speed vector share space with the
  later area-code event. A noalias declaration alone left eight
  extra bytes in the frame.
- **Check exception state numbers for a specialized factory call.**
  At 0x646b90 direct allocations of StandStill and None gave states
  0 and 1. Calling `CreateSubTask` with the constant task IDs restored
  states 4 and 23, even though only the selected allocations survive.
- **Compare template instances before tuning them separately.** The four
  SeekEntity ControlSubTask bodies (0x474f90, 0x49c560, 0x68eae0 and
  0x69e480) have the same size, call order and exception states. Even the
  null result uses the factory's finished case. Sharing the factory and
  controller preserved the state numbers across calculator sizes.
  Binding the player group's membership to a reference before IsMember
  kept the ped argument push after FindPlayerPed in all four copies.
- **A later address escape can block scheduling earlier in the function.**
  At 0x64e600, `schedwant --barriers` showed two memory dependencies
  forcing the target's water test after the stores that initialize the
  local movement vector. Only ControlGunMove takes its address, and it
  reads the vector during the call. A block-local `CVector2D* __restrict`
  at that call freed the test to move ahead of both stores at 0x64e8b5.
  Check for other aliases and retained pointers before using this pattern.
- **Check the source type of a two-component constructor.** The x and y
  loads at 0x404390 fit either a copy or a conversion from CVector.
  Android's Vector2D.h declares the conversion. That leaves the implicit
  copy trivial, so passing a CVector2D to ControlDuckMove at 0x64e9b7
  uses integer pushes without a constructor call or x87 loads.
- **Check the body of a same-unit callee when a local gets reloaded across its call.**
  At 0x66ff50 and 0x670068, Steam keeps the door position's x and y in EDI
  and EBX across IsNearVehicle, then reloads them after passing the vector
  to the collision query. IsNearVehicle itself still compiles to a call.
  Expanding its two position reads with PLACEABLE_POS lets MSVC see that
  the helper only reads memory. This fixes both callers' register choices
  without adding alias annotations to the door queries.
- **A later callee can change the scheduling of an earlier copy.** At
  0x76c39f, UpdateProjectiles interleaves each load and store of the forward
  vector. Its address goes to EvaluateTargetForHeatSeekingMissile twice.
  Adding the matching evaluator body later in the same unit lets MSVC
  move two loads ahead of the stores. Compiling it separately restores
  the order. Compare the whole unit against a copy with just the callee
  definition removed when a shortened test case matches unexpectedly.
- **Look for a vector temporary when both coordinates round through stack slots.**
  In CGangFollowerOffsets (0x6c2f30), assigning the 32 floats directly
  lets MSVC fold the spacing loads. An inline pair setter taking two floats
  recovers most loads but rounds only one coordinate. Passing a constructed
  CVector2D by const reference reproduces both slots and all 413 bytes.
- **A preserved ECX can identify a setter in the caller's unit.** At
  0x68c305 the caller passes a CVector by value and writes the move ratio
  through ECX after the call. Giving MSVC the body of SetTargetPos in the
  same unit preserves ECX even though the call stays out of line.
- **Look for a separate output buffer when a matrix transform leaves two vector copies.**
  In CPhysical::ProcessCollision (0x55ee80), copying each suspension endpoint
  from the vector returned by MultiplyMatrixWithVector with its own output
  buffer recovers 24 bytes of stack space missing with the matrix operator.
- **A cached field in a late loop can change earlier stack slots.** In
  CPed::ProcessEntityCollision (0x5fe210), testing the contact piece directly
  in each arm instead of saving it in a byte local fixes both the loop's
  register choices and the frame offsets of the ground offset and camera Y.
