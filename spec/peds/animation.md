# Animation playback

## Purpose

This page describes how the game plays skeletal animations on a model: which animations run at
the same time, how they fade in and out, how time advances, how the bones get their pose, and how
the forward motion stored in walk and run animations moves the ped through the world. The data
formats are on [formats/ifp.md](../formats/ifp.md) (animation files) and
[formats/anim-config.md](../formats/anim-config.md) (animation groups and their default flags).
This page settles the meaning of the 16 association flag bits that those pages leave open.

## Concepts

- **Clump**: a model with a frame hierarchy (bones). Each animated clump has a list of
  **associations**.
- **Association**: one animation playing on one clump. It is a copy of a *static association*
  (one slot of an animation group, see [formats/anim-config.md](../formats/anim-config.md)). It
  has its own time, speed, blend amount and flags. Many associations can run on one clump at once;
  the pose is their weighted sum.
- **Node**: the part of an association that drives one bone. It holds the bone's sequence (key
  frames), the current and previous key index, the time left to the next key, and the slerp angle
  of the current key pair.
- **Blend amount** (0 to 1): the weight of the association in the pose. **Blend delta**: the change
  of the blend amount per second. A positive delta fades the animation in, a negative one fades it out.
- **Partial** association: drives a part of the body (upper body, face, a gesture) on top of the
  full-body associations. Partials are added at full weight; the full-body associations share
  what is left.
- **Movement** association: a walk, run or sprint cycle. All movement associations on a clump run
  in step: they have the same relative phase and the same cycle time.
- **Root motion**: the forward translation of the root bone stored in movement animations. The
  game takes it out of the pose and gives it to the ped as movement (see
  [peds/ped.md](ped.md#movement-from-animation-d)).
- **Time step of the update**, *dt*: the frame's time step *t* (in units of 20 ms, see
  [core/timer.md](../core/timer.md)) divided by 50. It is in seconds.

## Data

### Association **[D]**

| Value | Type | Default on creation | Meaning |
|---|---|---|---|
| blend amount | float | 1.0 | Weight in the pose. |
| blend delta | float | 0 | Change of the blend amount per second. |
| current time | float, seconds | 0 | Position in the animation. |
| speed | float | 1.0 | Playback speed multiplier. |
| time step | float, seconds | 0 | Time added at the end of this update (computed each update). |
| animation ID, group ID | 16-bit signed | −1, −1 | The slot this association was copied from. |
| flags | 16 bits | the slot's default flags | See below. |
| callback | type (0 none, 1 finish, 2 delete), function, data | none | Called when the animation ends or is deleted. |
| nodes | one per bone of the clump | | Key indices and interpolation state per bone. |

The total time (length) of an animation is the time of its last key, summed over the key delta
times (see [formats/ifp.md](../formats/ifp.md)).

### Association flags

The flags are a 16-bit set. Each association gets the default flags of its slot
([formats/anim-config.md](../formats/anim-config.md#appendix-built-in-groups-v)); code can then set or clear
bits.

| Bit | Name (by role) | Meaning | Mark |
|---|---|---|---|
| 0x0001 | **Playing** | The time advances. Set when the animation is started; cleared when a non-looped animation has reached its end, and by code that pauses it. | **[V]** |
| 0x0002 | **Looped** | At the end, the time wraps to the start. | **[V]** |
| 0x0004 | **Delete when faded** | When the blend amount reaches 0 while fading out, the association is deleted (its callback is called first). | **[V]** |
| 0x0008 | **Fade out at end** | When a non-looped animation reaches its end, the blend delta becomes −4.0 and *Delete when faded* is set. | **[V]** |
| 0x0010 | **Partial** | Partial (secondary) animation: added on top of the full-body pose. | **[V]** |
| 0x0020 | **Movement** | Movement cycle: synchronised with the other movement associations; shared cycle time. | **[V]** |
| 0x0040 | **Root motion (forward)** | The root bone's translation along the model's y axis (forward) goes to the root-motion output instead of the pose. | **[V]** |
| 0x0080 | **Root motion (sideways)** | Also the root's x translation goes to the root-motion output (with 0x40). | **[V]** |
| 0x0100 | **Walk cycle** | Counts as a walk cycle for footstep sounds and marks. Default on the walk, run and sprint cycles. | **[D]** |
| 0x0200 | **Player idle** | Random player idle animation ("boredom"); faded out when the player touches the controls. | **[D]** |
| 0x0400 | **Upper-body action** | Firing, reloading, phone, facial and similar upper-body animations. Left out of the partial sum of the root bone, and does not stop footsteps. | **[V]** (root) / **[D]** (other uses) |
| 0x0800 | **Ends lying face down** | The animation ends with the ped on its front. Code that chooses the following get-up or floor animation reads it. | **[D]** |
| 0x1000 | **In-vehicle** | A driving or riding animation. Vehicle code finds the in-vehicle animations by this bit. | **[D]** |
| 0x2000 | **Ignore translation for the root** | The animation's root translation is not used, neither for the pose of the root bone nor for root motion. | **[V]** |
| 0x4000 | **Holds its block** | The association holds a reference to its animation block (streaming keeps the block loaded). | **[D]** |
| 0x8000 | **Facial** | Facial animation category. When an animation is blended in, only associations with the same value of this bit (and the same *Partial* bit) are faded out. | **[V]** |

Default flags in the data files use these bits (for example `0x162` = movement, root motion
forward, looped, walk cycle; `0x814` = ends face down, partial, delete when faded).

### Per-bone frame data **[V]** (bits 0x2 to 0x80) / **[?]** (who sets 0x40)

Each bone of an animated clump has its rest position (x, y, z, taken from the model when the
animation data is created) and a flag byte:

| Bit | Meaning |
|---|---|
| 0x02 | Do not write the rotation (the bone keeps a rotation set by other code). |
| 0x04 | Do not write the translation. |
| 0x08 | Root bone: its translation is split into pose and root motion. Set on the first bone of every clump when its animation data is created. |
| 0x10 | Root motion on all three axes (set by cutscene objects). |
| 0x20 | (first bone only) The previous update was off screen. |
| 0x40 | (first bone only) The clump uses the compressed-key update. **[?]** which code sets it. |
| 0x80 | (first bone only) Set at every update. |

A clump also has a pointer to its **root-motion output**: a vector (x, y, and z for bit 0x10)
that receives the root motion of this update. For a ped it points at the ped's *animation shift*
([peds/ped.md](ped.md#movement-from-animation-d)). When it is not set, the root bone is posed like
any other bone.

## Behaviour

### Starting and setting the time **[V]** (set time, synchronise) / **[D]** (key pair search, slerp set-up)

**Start at time *s***: set *Playing*, set the current time to *s*, then set the time.

**Set the current time to *s***:

1. Current time = *s*.
2. If *s* ≥ length: if *Looped*, subtract the length again and again while the length ≤ the
   current time; otherwise current time = length.
3. Make sure the animation's keys are uncompressed (see
   [formats/ifp.md](../formats/ifp.md)).
4. For every node that has a sequence: if the animation is stored compressed, set the node to
   its first key pair (current key 1, previous key 0, time left = the second key's time; a
   one-key sequence gets key 0 and time left 0). Otherwise find the key pair for the current time
   (below).

**Find the key pair for time *s*** (per node):

1. No keys: stop (false).
2. Previous = current = 0. One key: time left = 0, set up the slerp, true.
3. Current = 1. Loop: if the current key's delta time ≥ *s*: time left = delta − *s*, set up the
   slerp, true. Else *s* −= delta; if current + 1 ≥ the key count: a non-looped association sets
   up the slerp, time left = 0, and returns false; a looped one sets current = 0. Then previous =
   current, current = previous + 1.

**Synchronise with another association *o***: own time = *o*'s current time ÷ *o*'s length ×
own length; then set the current time to it.

**Set up the slerp** for a key pair: *d* = dot product of the two rotation quaternions, clamped
to at most 1.0 (no lower clamp); θ = acos(*d*); 1/sin θ, or 0 when θ = 0. Compressed keys: the
quaternion components are 16-bit integers divided by 4096; when *d* < 0 the second key's stored
quaternion is negated in place (each component × −1, written back as a truncated 16-bit integer),
and *d* = −*d*.

### Adding an animation **[V]** (synchronised add) / **[D]** (other forms)

**Add (group, ID)**: copy the static association of the slot. If it has *Movement*: when an
association with *Movement* is already on the clump (the first one in list order), synchronise
with it and set *Playing*; otherwise start at 0. Without *Movement*, start at 0. The new
association goes to the head of the clump's list. Its blend amount stays 1.0.

**Add (group, ID) synchronised to *o***: the same, but synchronise with the given association *o*
(when it is given and the new one has *Movement*); otherwise start at 0.

**Add from an animation (not a slot)** with given flags: a new association with those flags,
started at 0, at the head of the list.

### Blending an animation in **[V]** (by slot) / **[D]** (by animation)

Blend in (group, ID) with rate *r* (blend delta per second):

1. Walk the clump's associations in list order. When the new slot has *Movement*, remember each
   association with *Movement* (the last one in the list wins).
2. An association with the same animation ID and group ID is the **existing** one; it is not faded.
3. Every other association whose *Partial* bit and *Facial* bit equal the new slot's bits is
   faded out:
   - blend amount > 0: *f* = −*r* × blend amount. If its current blend delta > *f*, or the new
     animation is not partial, its blend delta = min(*f*, −0.05). (A partial new animation does
     not slow down a fade that is already faster.)
   - blend amount ≤ 0: blend delta = −1.0.
   - In both cases *Delete when faded* is set, and the call notes that something is fading.
4. If the existing association was found: its blend delta = (1 − blend amount) × *r*; if its
   current time equals its length, it is started again at 0. Make sure its keys are uncompressed.
   Return it.
5. Otherwise add the slot synchronised to the remembered movement association. If nothing is
   fading and the new animation is not partial, its blend amount = 1 (it appears at once). Else
   its blend amount = 0 and its blend delta = *r*.

Blend in an animation (not a slot) with flags and rate *r*: the same, with three differences: the
existing association is the one with the same animation; the *Facial* bit is not compared; and a
fade also uses min(*f*, −0.05) when the other association's animation is from the same non-zero
block as the new one. The new association is started at 0, not synchronised.

**Set blend target**: blend delta = (target − blend amount) × rate.

### Clump update order **[V]**

The world update calls this once per frame for each animated entity, before the entity's control
step ([world/world.md](../world/world.md)). *dt* = *t* ÷ 50 (computed in double precision, stored
as float). An entity whose *off screen* flag ([core/entities.md](../core/entities.md)) is clear
gets the flag set when it is not on screen; the update runs "on screen" when the flag is clear.
Objects of one special object type use another time step and always count as on screen.

1. **Blend pass**, in list order, for each association:
   1. Update the blend (below). A deleted association drops out.
   2. If its animation has sequences: make sure the keys are uncompressed; if fewer than 11
      associations are collected, add it to the update list (associations after the 11th still
      advance their time but do not pose the clump).
   3. If it has *Movement*: total length += length ÷ speed × blend amount; total blend += blend
      amount. Otherwise note that a non-movement association exists.
2. **Time steps**, for each association with *Playing*:
   - total length = 0: time step = (*Movement* ? length : speed) × *dt*.
   - else: time step = (*Movement* ? total blend ÷ total length × length : speed) × *dt*.

   So all movement cycles finish one cycle in the blend-weighted mean of their cycle times
   (length ÷ speed); their speed values matter only through that mean.
3. Mark the first bone with 0x80.
4. **Pose pass**:
   - compressed clump (first bone 0x40): compressed per-bone update;
   - on screen: if the previous update was off screen (first bone 0x20), every non-root bone's
     nodes find their key pair again for their association's current time; then the full
     per-bone update; then clear 0x20;
   - off screen: only the root bone is updated (root motion goes on, so an unseen ped still
     walks); set 0x20 on the first bone.
5. **Time pass**: update the time of every association in list order.
6. Update the clump's frame hierarchy.

### Blend update **[V]**

1. blend amount += blend delta × *dt* (single precision).
2. If blend amount ≤ 0 and blend delta < 0: blend amount = 0, blend delta = 0. If *Delete when
   faded*: if the callback type is 1 or 2, call it (association, data) and replace it with an
   empty callback of the same type; delete the association; it drops out of this update.
3. If blend amount > 1: blend amount = 1; if blend delta > 0, blend delta = 0.

A blend amount ≤ 0 with blend delta ≥ 0 is left as is (an association can sit at 0).

### Time update **[V]**

1. Not *Playing*: nothing.
2. If the current time ≥ length already: clear *Playing*; stop.
3. Current time += time step.
4. If now current time ≥ length:
   - *Looped*: current time −= length (once).
   - otherwise: current time = length. If *Fade out at end*: blend delta = −4.0 and set *Delete
     when faded*. If the callback type is 1 (finish): set the type to 0, call it (association,
     data), then install an empty finish callback.

A non-looped animation therefore stays one more update on its last frame with *Playing* set and
only then stops.

### Node update **[D]**

For one bone of one association, with weight *w* = 1 − (sum of partial blend amounts, below):

1. Output translation and rotation = 0.
2. If *Playing*: time left −= the association's time step; when time left ≤ 0, step to the next
   key pair (below) and remember whether it wrapped.
3. Effective blend *b* = blend amount, × *w* unless the association is *Partial*. If *b* ≤ 0, stop.
4. *u* = (key delta − time left) ÷ key delta (0 when the delta is 0).
5. Translation (if the sequence has translation) = lerp(previous key, current key, *u*) × *b*.
6. Rotation (if it has rotation) = slerp(previous, current, θ, 1/sin θ, *u*) × *b*.

**Next key pair**: one key or none: nothing. Previous = current. While time left ≤ 0: current += 1;
past the last key: non-looped → time left = 0, current −= 1, stop (no wrap); looped → current = 0,
note the wrap. Time left += the new current key's delta. Then previous = current − 1 (the last key
when current = 0) and set up the slerp.

### Posing a bone **[V]** (skinned) / **[D]** (non-skinned rotation sum)

For a bone that is not handled as a root bone:

1. Partial sum *p* = sum of blend amounts of the *Partial* associations whose node has a sequence
   (only when a non-movement association exists; otherwise *p* = 0).
2. Update every node with *w* = 1 − *p*.
3. Rotation: the sum of the node rotations. On skinned models a rotation whose dot product with the
   running sum is negative is subtracted instead of added (same hemisphere); on non-skinned models
   it is always added. Normalise. Write it unless the bone has 0x02.
4. Translation (unless the bone has 0x04): *T* = sum of the **raw** blend amounts of the
   associations whose node has translation. Position = (sum of node translations) + rest position
   × (1 − *T*).

### Root motion **[V]**

For the root bone (0x08) when the clump's root-motion output is set (otherwise it is posed as
above). Two variants: the usual one (x/y), and the all-axes one (bone 0x10).

**x/y variant** (skinned models):

1. Partial sum *p* as above, but leaving out associations with *Upper-body action*.
2. Before updating the nodes: *start* = sum of the current translations (at weight 1 − *p*) of the
   nodes whose association has *Root motion (forward)*, not *Ignore translation for the root*, and
   whose sequence has translation; the y component always, the x component only when the
   association also has *Root motion (sideways)*.
3. Update every node. Sum rotations as in *Posing a bone*. For nodes with translation and without
   *Ignore translation for the root*: add the translation to the total *tr* (all axes); if the
   association has root motion, add y (and x with *sideways*) to *cur*. If such a node wrapped
   its keys in this update, add its last key's translation × effective blend to *end* (same x/y
   rule) and note the wrap.
4. Write the rotation (unless 0x02).
5. Unless the bone has 0x04:
   - root-motion output x, y = *cur* − *start*, plus *end* when any root-motion node wrapped;
   - bone position x, y = *tr* − *cur* + rest position;
   - bone z: *z* = *tr*.z. If *z* < −0.8: position z = *z*. Else if *z* ≥ −0.4: *z* + rest z.
     Else *z* + (2.5 *z* + 2.0) × rest z (double precision). This blends the rest height out as
     the animation lowers the body (crouching and lying animations).

The output is the root's movement in this update in the model's own axes: positive y is forward.
The wrap term keeps a looping cycle's motion continuous across the loop point.

**All-axes variant** (bone 0x10): the same on all three axes, with x needing no *sideways* bit;
position = *tr* − *cur* + rest position on all axes, without the z shaping. **[D]**

**Non-skinned models** (x/y variant): the partial sum does not leave out *Upper-body action*; the
bone matrix is reset and rotated by the summed quaternion; position x, y = *tr* − *cur*, z = *tr*.z,
without the rest position. **[D]**

Off screen, only the root bone is updated: its nodes advance and root motion is produced; the
other bones' nodes stand still until the next on-screen update finds their key pair again.

### Compressed keys **[D]**

The compressed per-bone updates do the same as above. Only the key decoding differs: rotation
components ÷ 4096, translation ÷ 1024, key time ÷ 60 (see [formats/ifp.md](../formats/ifp.md)).

### Main association queries **[D]**

- **Main association**: the non-partial association with the largest blend amount (strictly
  larger than 0), and optionally the second largest and its blend.
- **Main partial association**: the partial association with the largest blend amount.

Many systems read these to learn what the ped is doing.

### Users of the flags **[D]**

- *Walk cycle*: footsteps (see [peds/ped.md](ped.md#footsteps-d)).
- *Player idle*: the player's idle animations (see [peds/player.md](player.md#idle-animations-d)).
- *Upper-body action*: footsteps, root motion, the gun-use task
  ([ai/task-catalogue.md](../ai/task-catalogue.md)), the hold-entity task sets it.
- *Ends lying face down*: after a fall or a hit, code picks the front floor animation
  (`FLOOR_hit_f`, default ID 39) instead of the back one (`FLOOR_hit`, ID 36) when the main
  animation has this bit. Defaults: `KO_shot_front`, `FLOOR_hit_f`, `Getup_front`, `FALL_front`,
  `EV_dive`, roll-outs, bike falls backwards.
- *In-vehicle*: vehicle tasks find and remove the driving animations by this bit.
- *Partial*: when a ped starts to walk, run or sprint, partials without *Fade out at end* and
  without *Upper-body action* are faded out ([peds/ped.md](ped.md#move-animation-d)).

## Interactions

- Animation data and groups: [formats/ifp.md](../formats/ifp.md),
  [formats/anim-config.md](../formats/anim-config.md); streaming of animation blocks:
  [streaming/streaming.md](../streaming/streaming.md).
- Called by the world update for each entity, once per frame:
  [world/world.md](../world/world.md); *off screen* flag: [core/entities.md](../core/entities.md).
- Root motion goes to the ped: [peds/ped.md](ped.md#movement-from-animation-d).
- Tasks blend animations in and read their state and callbacks:
  [ai/tasks.md](../ai/tasks.md), [ai/task-catalogue.md](../ai/task-catalogue.md).
- After the animation pose, ped IK (look-at, aiming, slope) overrides some bones (bone 0x02 keeps
  that rotation): [ai/task-catalogue.md](../ai/task-catalogue.md).

## Fidelity notes

- The time of an association advances **after** the pose is computed, but the nodes advance their
  own key timer by the time step during the pose. A non-looped animation is posed on its last
  frame for one extra update before *Playing* is cleared.
- Movement associations ignore their own speed except through the shared cycle time; to slow a
  walk, change all movement speeds or the blend amounts.
- At most 11 associations pose a clump. The 12th and later are still timed and blended.
- The fade rule in *Blending an animation in* makes a non-partial animation override any slower
  fade; a partial one keeps a faster existing fade.
- Off-screen peds keep their root motion; their other bones freeze. When they come back on screen
  the key pairs are found again from the association time.
- The slerp angle has no lower clamp on the dot product: after the hemisphere flip of compressed
  keys it is never negative; uncompressed keys are trusted to be in the same hemisphere.
- The root z shaping uses double-precision constants (−0.8, −0.4, 2.5, 2.0) on a float value.

## Open questions

- Which code sets bone flag 0x40 (compressed-key update) on the first bone.
- Exact behaviour of the compressed-key and non-skinned root variants (not independently checked).
- Bit 0x4000: where the block reference is taken and released.
