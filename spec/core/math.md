# Maths helpers

## Purpose

The game has a small set of its own maths helpers: vector normalisation, headings and angles
between points, angle wrapping, matrix construction and rotation, quaternion conversion and
interpolation, a sine table, and a few packed formats. Many systems call them every frame (AI
steering, physics, animation, the camera), so their exact edge cases and precision decide
whether an implementation behaves like the original. This page describes what each helper
computes, with its edge cases. The axis and heading conventions are in
[conventions.md](conventions.md).

## Concepts

- **Matrix**: four vectors R (right), F (forward), U (up), P (position), as defined in
  [conventions.md](conventions.md). "Applying" a matrix M to a point x gives
  P + x.x·R + x.y·F + x.z·U.
- **Quaternion**: (x, y, z, w) with the usual (Hamilton) meaning: a unit quaternion for a
  rotation by angle θ about unit axis a is (a·sin(θ/2), cos(θ/2)).
- **Heading** and **angle of a vector**: the two angle conventions of
  [conventions.md](conventions.md).

## Data

### Precision model **[V]** (see *x87 precision mode*)

All maths state is **single-precision float** (IEEE 754 binary32). Many helpers write constants
as doubles in the source of the original, but the values of those constants are themselves
single-precision values widened to double (for example π/2 = 1.5707963705062866). See
*x87 precision mode* below for what precision the arithmetic runs at.

### Sine table **[V]**

A table of **256** floats, filled once during game initialisation: entry *i* = sin(*i* × 2π/256),
with the step constant 0.02454369328916073 (2π/256 in double), the product rounded to float and
the sine rounded to float. Users index it with an angle in 1/256 turns:

- sine of an angle *a* (radians): entry `(int)(a × 256 / 2π) AND 255`;
- cosine: the same index plus 64 (a quarter turn), AND 255.

The index is truncated, not rounded. **[D]** (index forms seen in the effects, the 2D sprite
code and the particle emitters; each user page gives its exact form.) Most of the game does not
use the table: matrix and heading code calls the real sin and cos.

## Behaviour

### Vectors

**Normalise (3D)** **[V]**

1. *L²* = (y·y + x·x) + z·z (in this order).
2. If *L²* ≤ 0: set **x = 1** and leave y and z unchanged. Return.
   (For a zero vector the result is (1, 0, 0). A vector so small that *L²* underflows to 0
   becomes (1, y, z) with its tiny y and z kept.)
3. Else *k* = 1 / √*L²*, rounded to float; x, y, z are each multiplied by *k*.

A variant also returns the old length: it does the same steps and returns 1 / *k* (rounded to
float), or **1.0** in the case of step 2. **[V]** (writer-read)

**Normalise (2D)** **[V]**: the same on (x, y): *L²* = x·x + y·y; if *L²* ≤ 0, x = 1 and y is
unchanged; else both are multiplied by 1/√*L²*.

**Dot product** **[V]**: (a.y·b.y + a.x·b.x) + a.z·b.z. (The order matters only in the last bit.)

**Cross product** **[V]**: a × b = (a.y·b.z − a.z·b.y, a.z·b.x − a.x·b.z, a.x·b.y − a.y·b.x).

**Matrix times vector** **[V]**: with translation, P + x·R + y·F + z·U; without translation,
x·R + y·F + z·U. **Vector times matrix** (the inverse rotation for an orthonormal matrix):
(v·R, v·F, v·U).

### Angles

**Heading between two points** **[V]**. Input (x1, y1), (x2, y2). It returns the heading
(conventions: 0 = +Y, counter-clockwise positive) of the direction **from point 2 to point 1**.
Steps, all in float:

1. dx = x2 − x1, dy = y2 − y1.
2. If dy = 0 (either sign of zero): dy = **0.0001** (the float 9.9999997e-05).
3. q = atan(dx / dy) (the quotient rounded to float, the arctangent rounded to float).
4. With h = π/2 (the float value 1.5707963705062866):
   | Case | Result |
   |---|---|
   | dx > 0, dy > 0 | h + (h − q) |
   | dx > 0, dy < 0 | h − (q + h) |
   | dx ≤ 0, dy > 0 | −h − (q + h) |
   | dx ≤ 0, dy < 0 | (h − q) − h |

The result equals atan2(dx, −dy) and lies in **[−π, π)**: a direction with dx = 0 (or −0) and
dy > 0 gives −π, never +π. Because of step 2, two equal points give dx = 0, dy = 0.0001, so the
result is −h − (0 + h) = **−π**.

A second form returns the same angle in **degrees**: the result × 57.2957763671875 (the float
nearest 180/π, as a double). **[V]**

**Angle of a vector** **[V]**. Input (x, y). Returns the angle from **+X**, counter-clockwise,
in **[0, 2π)**:

1. If x = 0 and y = 0: return 0.
2. Let ax = |x|, ay = |y|. The arctangent is always taken of the smaller over the larger
   component (for accuracy). With h = π/2, π, 3π/2 = 4.71238899230957 and 2π, all as the
   float values widened to double:
   | Case | Result |
   |---|---|
   | ax < ay, y > 0, x > 0 | h − atan(x / y) |
   | ax < ay, y > 0, x ≤ 0 | h + atan(−x / y) |
   | ax < ay, y ≤ 0, x > 0 | 3π/2 + atan(x / −y) |
   | ax < ay, y ≤ 0, x ≤ 0 | 3π/2 − atan(x / y) |
   | ax ≥ ay, y > 0, x > 0 | atan(y / x) |
   | ax ≥ ay, y > 0, x ≤ 0 | π − atan(y / −x) |
   | ax ≥ ay, y ≤ 0, x > 0 | 2π − atan(−y / x) |
   | ax ≥ ay, y ≤ 0, x ≤ 0 | π + atan(y / x) |

   Each quotient and arctangent is rounded to float; each sum is rounded to float at the end.

Edge: (x > 0, y = 0) gives 2π − atan(0) = **2π** (rounded to float, 6.2831855), not 0: the
range is closed at 2π for this one input.

**Limit a radian angle** **[V]**:

1. Clamp to [−25, 25].
2. While the angle ≥ π: subtract 2π. While the angle < −π: add 2π. (π and 2π are the float
   values as doubles; the angle is rounded to float after each step.)

Result in [−π, π). The clamp keeps a corrupt value from looping for a long time.

**Limit a degree angle** **[V]**: while ≥ 180, subtract 360; while < −180, add 360. Result in
[−180, 180). No clamp.

**Node heading of a direction** **[V]**. Input (x, y). Returns one of 8 compass sectors 0–7 of
the direction's heading, 0 = north (±22.5°), counting **clockwise** (1 = north-east,
2 = east, …):

1. a = heading of the direction (x, y), computed as "heading between two points" with
   point 1 = (x, y), point 2 = (0, 0); rounded to float.
2. If a < 0: a = a + 2π (rounded to float).
3. a = 2π − a (rounded to float), then a = a + π/8 (π/8 = 0.39269909262657166; rounded to
   float again: two separate roundings).
4. If a ≥ 2π: a = a − 2π (rounded to float).
5. Result = floor(a / 2π × 8), the quotient and product rounded to float once, then floor.

Here 2π is 6.2831854820251465 (the float 2π as a double). The result never reaches 8.

**Quadratic equation** **[V]**: for a·x² + b·x + c = 0: d = b·b − 4·a·c (computed with the
constant 4.0 as double, rounded to float). If d < 0: no solution. Else s = √d,
x₁ = 0.5·(−b − s)/a and x₂ = (s − b)·0.5/a (both rounded to float). No test for a = 0 (division
by zero gives infinities).

### Matrices

All of these keep the matrix as 4 × 3 floats. "Translation cleared" means P = (0, 0, 0);
"kept" means P is not touched.

**Identity, scale, translation** **[V]**: identity rotation with translation cleared or kept;
uniform scale s (R = (s,0,0), F = (0,s,0), U = (0,0,s), translation cleared); scale per axis;
identity rotation plus a given translation; set the translation only.

**Rotation about one axis** **[V]** (c = cos a, s = sin a, each rounded to float):

| Axis | R | F | U |
|---|---|---|---|
| X | (1, 0, 0) | (0, c, s) | (0, −s, c) |
| Y | (c, 0, −s) | (0, 1, 0) | (s, 0, c) |
| Z | (c, s, 0) | (−s, c, 0) | (0, 0, 1) |

Each exists in two forms: translation cleared, and translation kept. Setting an entity's heading
uses the Z form with the translation kept.

**Rotation from three angles (ax, ay, az)** **[V]**: with cx = cos ax, sx = sin ax and so on,
translation cleared:

- R = (cy·cz − sy·(sx·sz), sz·cy + sy·(sx·cz), −cx·sy)
- F = (−sz·cx, cz·cx, sx)
- U = (sy·cz + (sx·sz)·cy, sy·sz − cy·(sx·cz), cx·cy)

This is the rotation "first about Y by ay, then about X by ax, then about Z by az" applied to
column vectors (Z·X·Y order). The products sx·sz and sx·cz are rounded to float before use.

**Rotate an existing matrix** **[V]**. The game has "rotate about X / Y / Z by a" and "rotate by
three angles". They apply the rotation to **all four vectors, P included**: the matrix is
rotated about the **world origin**, not about its own position.

- About X: each vector's (y, z) becomes (c·y − s·z, s·y + c·z).
- About Y: each vector's (x, z) becomes (c·x + s·z, c·z − s·x).
- About Z: each vector's (x, y) becomes (c·x − s·y, s·x + c·y).
- By three angles: build the 3 × 3 rotation of the previous paragraph (same formulas, same float
  rounding of sx·sz and cz·sx) and multiply each of R, F, U, P by it (P without any translation
  term).

All new values are computed before any is stored. cos is evaluated before sin.

**Force the up vector** **[V]**: given a vector v, R = F × v (old F), then F = v × R (new R),
then U = v. Nothing is normalised (the caller passes a unit v; R and F have the length of the
cross products). P is kept.

**Re-orthonormalise** **[V]**: U' = normalise(R × F); R' = normalise(F × U'); F' = U' × R'. P
is kept. Each normalisation is 1/√(sum of squares), multiplied in, with **no zero check**: a
degenerate matrix produces infinities or NaN.

**Inverse** **[V]**: the inverse of a rigid transform: the rotation is transposed and
P' = −(P.x·R' + P.y·F' + P.z·U') where R', F', U' are the transposed rows. It is not a general
inverse: a scaled or sheared matrix gives a wrong result. The negation is a multiplication by
−1.0.

**Product A·B** **[V]**: each of B's R, F, U is rotated by A (no translation), and the
position is A applied to B's P with A's translation. In-place form "A = A·B" exists.

**Sum of matrices** **[V]**: component-wise sum of all 12 values (used for blending in the
replay).

**Matrix from a quaternion** **[V]**: with 2x = x + x etc., and the products rounded to float
individually: A = 2x·x, B = 2y·x, C = 2z·x, D = 2y·y, E = 2z·y, Z = 2z·z, G = 2x·w, H = 2y·w,
I = 2z·w:

- R = (1 − (Z + D), B + I, C − H)
- F = (B − I, 1 − (Z + A), E + G)
- U = (C + H, E − G, 1 − (A + D))

P is kept. This is the standard rotation matrix of the quaternion; R is the image of local +X.
The map loader uses it for instances with a full rotation (see [../formats/ipl.md](../formats/ipl.md):
the file stores the inverse rotation).

**Euler angles** **[V]**: conversion between the rotation part and three angles (x, y, z),
in a rotation order given by a 5-bit code (K. Shoemake's encoding, Graphics Gems IV). The game
uses it only with the code **0x15**, for the twist of a ped's arms (peds page, phase 3); both
directions are described here in general.

Let M[r][c] be component c (0 = x, 1 = y, 2 = z) of row r, with rows 0 = R, 1 = F, 2 = U.
Decode the code: f = bit 0, s = bit 1, n = bit 2, and the axis indices
i = (0, 1, 2, 0)[bits 3–4], j = (1, 2, 0, 1)[i + n], k = (1, 2, 0, 1)[i + 1 − n].
Code 0x15 gives f = 1, s = 0, n = 1, i = 2, j = 1, k = 0.

*Rotation to angles.* The nine values are copied first. ε = 2⁻¹⁹ = 1.9073486e-06.

- If s = 1: e = √(M[i][j]² + M[i][k]²). If e > ε: x = atan2(M[i][j], M[i][k]),
  y = atan2(e, M[i][i]), z = atan2(M[j][i], −M[k][i]). Else x = atan2(−M[j][k], M[j][j]),
  y = atan2(e, M[i][i]), z = 0.
- If s = 0: e = √(M[i][i]² + M[j][i]²). If e > ε: x = atan2(M[k][j], M[k][k]),
  y = atan2(−M[k][i], e), z = atan2(M[j][i], M[i][i]). Else x = atan2(−M[j][k], M[j][j]),
  y = atan2(−M[k][i], e), z = 0.
- Then if n = 1, negate x, y and z. Then if f = 1, swap x and z.

(atan2(a, b) is the C function: the angle of the point (b, a).) e is rounded to float; a NaN e
takes the "else" branch.

*Angles to rotation.* If f = 1 swap x and z; then if n = 1 negate all three. With ci = cos x,
cj = cos y, ch = cos z, si, sj, sh the sines, cc = ci·ch, cs = ci·sh, sc = si·ch, ss = si·sh:

| Entry | s = 1 | s = 0 |
|---|---|---|
| M[i][i] | cj | cj·ch |
| M[i][j] | sj·si | sj·sc − cs |
| M[i][k] | sj·ci | sj·cc + ss |
| M[j][i] | sj·sh | cj·sh |
| M[j][j] | cc − cj·ss | sj·ss + cc |
| M[j][k] | −cj·cs − sc | sj·cs − sc |
| M[k][i] | −sj·ch | −sj |
| M[k][j] | cj·sc + cs | cj·si |
| M[k][k] | cj·cc − ss | cj·ci |

The nine entries are written to R, F, U; P is kept. The cosines are evaluated before the
sines.

### Quaternions

**Normalise** **[V]**: *L²* = (y·y + x·x) + z·z + w·w; if *L²* = 0: **w = 1** and x, y, z are
unchanged; else all four are multiplied by 1/√*L²*.

**Quaternion to rotation** **[V]**: the same formula as *Matrix from a quaternion*, written
into the 3 × 3 part only.

**Quaternion from axis and angle** **[V]**: half = angle × 0.5 (double constant, rounded to
float); (x, y, z) = axis × sin(half); w = cos(half). The axis is not normalised.

**Quaternion from a rotation matrix** **[V]**. With m0 m1 m2 = R, m4 m5 m6 = F,
m8 m9 m10 = U, and t = (m0 + m5) + m10:

| Case (first that applies) | s | Component = s × 0.5 | Others, with k = 0.5 / s |
|---|---|---|---|
| t ≥ 0 | √(t + 1) | w | x = k(m6 − m9), y = k(m8 − m2), z = k(m1 − m4) |
| m0 − m5 − m10 ≥ 0 | √(that + 1) | x | y = k(m4 + m1), z = k(m8 + m2), w = k(m6 − m9) |
| m5 − m0 − m10 ≥ 0 | √(that + 1) | y | **x = k(m4 − m1)**, z = k(m9 + m6), w = k(m8 − m2) |
| otherwise | √(m10 − (m0 + m5) + 1) | z | x = k(m8 + m2), y = k(m9 + m6), w = k(m1 − m4) |

**(original bug)** In the third case the textbook value is x = k(m1 + m4); the game computes
k(m4 − m1). For a rotation, m4 − m1 = −4wz, so x is wrong whenever this case is chosen (a
rotation of more than 90° whose largest diagonal entry is F.y) and the rotation has a z
component. The game uses this conversion for vehicle components and in a script command.
s, k and each component are rounded to float; the differences are not rounded before the
multiplication by k; the "+ 1" and "0.5" are double. A NaN t falls to the later cases.

**Slerp** **[V]**. Inputs: start a, end b, the angle θ between them and 1/sin θ (both
precomputed, see next), and t in [0, 1]:

1. If θ = 0: the result is b.
2. If θ > π/2: θ' = π − θ; wa = sin((1 − t)·θ')·(1/sin θ); wb = **−** sin(t·θ')·(1/sin θ).
   This takes the shorter way round for quaternions more than 90° apart in 4D (it interpolates
   towards −b, the same rotation).
3. Else wa = sin((1 − t)·θ)·(1/sin θ), wb = sin(t·θ)·(1/sin θ).
4. Result = a·wa + b·wb, component by component. The result is not normalised.

The stored 1/sin θ is reused in step 2 because sin(π − θ) = sin θ.

**Slerp set-up** **[V]**: c = ((a.y·b.y + a.x·b.x) + a.z·b.z) + a.w·b.w, rounded to float;
if c is not below 1, c = 1 (no clamp at −1); θ = acos(c), rounded to float; 1/sin θ = 0 if
θ = 0, else 1 / sin θ (rounded to float). The animation system computes θ once per
pair of key frames and calls slerp every frame (see [../formats/ifp.md](../formats/ifp.md) for
the key frames).

### Packed formats

These formats keep orientations or positions small in memory and in some saved data:

| Format | Content | Pack | Unpack |
|---|---|---|---|
| **Compressed matrix** (replay frames, saved objects) **[V]** | P as 3 floats, R and F as 3 signed bytes each | each component × 127.0, truncated toward zero | each byte / 127.0; U = R × F; then *re-orthonormalise* (above) |
| Collision vertex | 3 × int16 | – | value / 128 metres: [../formats/col.md](../formats/col.md) |
| Path node position | 3 × int16 | – | value / 8 metres: [../formats/path-nodes.md](../formats/path-nodes.md) |
| Animation keys | int16 quaternions and translations | – | [../formats/ifp.md](../formats/ifp.md) |

For the compressed matrix: a component of exactly 1.0 packs to 127; −1.0 to −127. The unpacked
R and F are not exactly unit length or perpendicular before the re-orthonormalisation. That
step keeps the direction of F exactly and rebuilds R perpendicular to it (U' = R × F
normalised, R' = F × U' normalised, F' = U' × R'), so the error of the packed R is moved into
R, never into F.

### x87 precision mode **[V]**

The original runs on the x87 floating-point unit (and, for some library functions, SSE2). Its
precision mode decides the last bits of almost every computation, so it is stated here for all
pages.

**Which mode is active**

| Period | x87 precision | SSE flush-to-zero |
|---|---|---|
| Process start, runtime start-up, the first part of the start-up sequence (until the renderer is started, about 1.7 s after launch in a trace) | 53-bit (double), the Windows default | off |
| From the renderer start onwards: **all data-file loading** (IDE, IPL, handling and every other file of [../formats/](../formats/)) and **all of play** | **24-bit (single)** | **on** (when the CPU has SSE) |

- The Direct3D 9 device is created **without** the "preserve FPU" flag, so Direct3D sets
  single precision; the renderer then sets the precision field to single explicitly and masks
  all floating-point exceptions (rounding stays "to nearest"). It also sets the SSE
  flush-to-zero bit.
- The renderer sets single precision again each time a camera begins an update (at least once
  per frame). Nothing in the game code changes the precision field: the many control-word
  changes in game code only switch the **rounding** to "truncate" around a float-to-integer
  conversion and restore it.
- Only stopping the renderer restores the saved control word and clears flush-to-zero.

**What it means for arithmetic**

1. Every x87 add, subtract, multiply and divide rounds its result to a 24-bit
   mantissa. Expressions that the game writes in double ("x × 0.5" with a double 0.5, sums of
   floats kept in registers) are therefore computed at **single precision**, not double.
2. The exponent range stays that of the 80-bit registers: an intermediate result kept in a
   register does not overflow or become denormal where an IEEE float would. When stored to a
   float in memory, it is rounded again (normally exact, since the mantissa already has 24
   bits).
3. A double constant that is not exactly a float value (for example 0.02454369328916073 for
   2π/256) is used at its full value as an **operand**; only the result is rounded to 24
   bits. So x × c gives round₂₄(x × c_double), which can differ in the last bit from
   float(x) × float(c).
4. Integer conversions truncate toward zero (the game switches the rounding to "truncate" for
   each conversion).
5. Library functions:
   - **sin, cos, atan, asin and acos** run their SSE2 double-precision code (the precision
     field does not affect it; the check that selects it ignores flush-to-zero). Their results
     are double values, normally rounded to float by the caller.
   - **sqrt** (the game calls the library function; it has no inline square roots) runs the
     x87 square root at the current precision, i.e. **single**: the result is the correctly
     rounded float square root (IEEE `sqrtf` of the float argument).
   - **atan2** has no SSE2 version: it runs on the x87 with the precision raised to 64 bits
     internally and restored afterwards; the caller rounds the result, normally to float.
   - On a CPU without SSE2 all of them use the x87 instructions (fsin, fcos, fpatan); this
     changes last bits only.

**For an implementer**: compute in IEEE single precision (float) everywhere, including the
expressions the original writes with double constants, but use the double value of such a
constant as the operand when it is not a float value (compute the product in double and round
it to float once). Use single-precision `sqrtf`, and double-precision library functions for sin,
cos, atan, asin, acos and atan2 (on float arguments), rounding their results to float. This
reproduces the original's results except in rare last-bit cases (double rounding, intermediate
exponent range). Values computed in the first start-up steps, before the renderer starts, are
the exception: they ran at double precision.

## Interactions

- [conventions.md](conventions.md): axes, heading and matrix conventions.
- [random.md](random.md): random helpers.
- [hash.md](hash.md): name keys.
- [../formats/ipl.md](../formats/ipl.md), [../formats/ifp.md](../formats/ifp.md): data that
  these helpers turn into matrices and rotations.

## Fidelity notes

- The two "rotate" families differ: *set rotation* builds a fresh matrix; *rotate* turns an
  existing one **about the world origin**, moving its position. To turn an object in place the
  callers clear or restore the position themselves.
- Normalising a zero vector gives (1, 0, 0), not (0, 0, 0) and not NaN.
- "Heading between two points" points from the **second** point to the **first**.
- "Angle of a vector" starts at +X; headings start at +Y.
- "Double" arithmetic in the original is single precision during play (see *x87 precision
  mode*). Porting such code with real double arithmetic changes results in the last bit, which
  can flip comparisons, truncated integers and random seeds made from floats.
- Quaternion from a rotation matrix has an original bug in one of its four cases.

## Open questions

- Whether the C runtime's text-to-number conversion (`atof`, `sscanf` `%f` in the file
  parsers) gives results that depend on the x87 precision mode. The file pages assume the
  standard conversion to double, then to float.
- The exact rounding of each inline copy of the dot product and similar small expressions in
  other functions (the order of the sum can differ per copy; last bit only).
