# Guber recovery and coordination

Updated 2026-12-26. Claude owns the game root.

## December 26 - grapple and swing exits

active3936 then active3943 recovered four linked Transitions words.
ts3940 #8 reuses the speed read in $f3 and restores the third grind
state read. tv3942 found no call changes. Six grind indices move
one word earlier. Private rebuild reproduced trial3941 at 26432
bytes, 12 spare. 3671/6611 words match. ts3946 slope/ledge variants
tied at best. ts3948 glove attack variants gaining a word ran over
the slot by four bytes. Neither scan was applied.

399 compiled, zero INCLUDE_ASM, 388 exact and four more pass D29.
Strict comparison remains NONMATCH with 16465 code bytes different
and 128 table bytes across 18 tables. No gameplay validation.

## December 26 - downward rays and SKID entry

rv3908 both retail downward rays use the same reduction. rh3909..12
registers and helper changes tied or lost. Direct expansion shrinks
the frame to 416 and moves later rotations. tv3923/24 show MAGNE_ATTACK
loads a2=1 at +0x2cec where retail calls LookmodeTransition. The
three extra words accumulated by +0x2dac cancel when the final idle
branch jumps to +0x6614. CROUCH starts aligned. ts3925/27 sharing
skidIdle moved the call to +0x2ce8 or +0x2cf4. ts3928 #4 recovered
total size but displaced grind code. No promotion. Keep active3922.
Next inspect SWING at +0x3290 for a local fix independent of the
common virtual call tail.

## December 26 - active3922 resurrection radar check

rh3909..12 first ray variants tied or lost. Inlining shortened the
frame to 416 and shifted both later rotations. tv3913 identified
DEATH, SKID, SWING and SLOPESLIDE as one word late. tv3914/15 show
beginWalk branches to a different shared virtual call sequence.
ts3916 #13 keeps the local-player snapshot for the radar check, as
retail does. tv3918/19/21 verified no intervening calls, unchanged
394 call sites and dispatch table vs active3895. Only +0x1088..10ec
changed. ts3920 removing the check shifted later states. active3922
reproduced trial3917. Transitions 3667/6611, 2944 differing, 26432
bytes in 26444. Strict NONMATCH 16481 code bytes and 128 table bytes,
399 compiled, 392 passing, zero retained. No runtime test.
Next check SKID entry and the branch immediately before +0x2cec.

## December 26 - ResetHero final ray pointer audit

rv3897/98: retail reloads top/bottom from sp+256/260 for the last
CollLine_Fix. Current sp+292 holds top, s8 holds bottom and sp+296
holds square. Retail loads hero position directly at +0xbac. Current
code reloads the pointer at +0xb98/+0xba0 and reads twice through it.
rh3899/3900 sharing the origin tied on words and rh3907 lost bytes.
rh3901..04 a separate direction reference needed 4112 bytes. rh3905
inlining shifted the last rotation two words early. rh3906 a helper
local fit but lost 43 object words. No promotion. active3895 stays
current. Next compare the first downward ray's vf4/vf3 copy to the
second, especially the +0x45c..+0x480 argument setup.

## December 26 - active3895 ResetHero first snapshot

rv3883/84 showed the gravity and input copies already match. rh3885..89
tested the first loop together with the second snapshot. rh3892 #1
applied a countdown and removed the second idAddr pin. rv3894 checked
both copies start at hero+8984 and advance 80 bytes per ID, six IDs
in ascending order. Only +0x44/4c/54/5c changed. All calls unchanged.
active3895 reproduced trial3893, 708/1026 words, frame 432 and 4104
bytes. D29 gained one word although raw byte matches dropped by one.
Strict NONMATCH 16489 code bytes and 128 table bytes. 399 compiled,
zero retained, 392 passing. rh3896 explicit pointer variants lost.
No runtime test. Next inspect the pointer lifetimes across the
virtual reset at +0xb0 and the final ray before changing the loop again.

## December 26 - ResetHero camera scheduling

rv3873 shows the player slot and targeting stores reversed at +0xe78
and +0xe80. rh3874 reversing the source order perturbed the first
rotation too. rh3875/77 and rh3881 distance and offset loads tied
or lost. rh3880 shows GCC sharing the final X add across branches
with the generic transfer, moving the extension store to +0xee8.
rh3882 #3/7 change only +0xed0..+0xedb and tie. rh3879 shadow plane
and timer variants tied. No source change. Keep active3872.
Next check the initial spherical gravity setup and position pointer
spills together, independent of camera scheduling.

## December 26 - active3872 ResetHero idle stores

rh3861 separate collision calls exceeded the slot by 32 bytes.
rh3862 shared origin lost at least one word. rh3866 #64 applied
the idle frequency and repeat-time assignment order. rv3871 verified
the same 15 store words as retail at +0xf98..+0xfd0, identical
surrounding instructions to active3853 and all calls unchanged.
rh3869/70 did not improve further. active3872 reproduced trial3867,
707/1026 equal, 319 differing, 4104 bytes and frame 432.
Strict NONMATCH 16488 code bytes, 128 table bytes, 399 compiled,
zero retained, 392 passing. No runtime test. Next compare the camera
slot and special_target_func stores near +0xe74 in rv3863.

## December 26 - active3853 second spawn ray

rh3850 #9 split the upward axis sum around the vector store. rv3852
verified the vf2 reduction, qmfc2, Q wait, branch to +0x928 and
paired spills at sp+288/292. All calls unchanged. active3853 reproduced
trial3851. ResetHero 703/1026 words equal, 323 differing, 4104 bytes
and frame 432. Strict NONMATCH 16492 code bytes and 128 table bytes,
399 compiled, zero retained, 392 passing. No runtime test.
rh3856 on the first ray lost one word at best. rv3857 and rh3858/59
show the last ray's low endpoint stores and additional axis copy
lost matches. Next examine the shared CollLine_Fix argument setup
between +0x930 and +0x970, including the first ray's jump to that call.

## December 26 - active3843 partner position loads

rh3840 #1 separates the object array read and position load from
the vertical scale. rv3842 checked the same XYZ add and store in
both paths. Only +0x290..29c and +0x6bc..6c8 changed. active3843
reproduced trial3841, 697/1026 words equal, 4104 bytes, frame 432.
Strict NONMATCH 16522 code bytes, 128 table bytes, 399 compiled,
zero retained, 392 passing. No runtime test. rv3844/45 show s3 holds
HeroSave rather than the object displacement. rh3846..48 pins,
byte iteration and lateral loads did not improve. Next compare
the second ray's vector reduction and zero branch at +0x8e4.

## December 26 - active3838 ResetHero partner collision

rv3827/28 identify retail sp+144 as the second partner position
(current sp+192). rh3829..31 position parameters and later ray pointer
assignments lost matches. rh3832 #8 applied without a pin. rv3834
checked both loops, delay loads, four corrections and vertical offset
removal. rv3837 confirmed identical load segments with and without the
vf2 pin and unchanged calls. active3838 reproduced trial3836. ResetHero
692/1026, 334 differing, 4104 bytes, frame 432. Strict NONMATCH 16549
code bytes and 128 table bytes, 399 compiled, zero retained, 392 D29.
No runtime test. Next check the ordering of the vertical axis and
position loads at +0x6bc before the second collision loop.

## December 26 - smart spawn and ResetHero snapshots

sv3817 shows the t8 copy at +0x650 instead of +0x640. sp3818/19
settings, ranking cursors and preceding clear loop changes tied.
rv3820/21 localized weak ResetHero blocks at +0x400..+0x600,
+0x900 and +0xb00. rh3823 copying the second gadget loop into the
first lost seven words. rh3824 indexed variants and rh3826 vector
declaration order tied. rv3825 stack counts show retail uses sp+144
seven times and the current build uses sp+192 seven times. Next
trace these references to the second spawn ray and final rotation.
No candidate promoted. active3791 remains current.

## December 26 - draw setup and resurrection table audit

eg3803/ev3804 confirm the volatile controller variant puts the nop
at +0xe44 instead of +0xe04. The loop matches from +0xe48. ev3805
and eg3806 checked incoming branches and compiler output. eg3807/08
destination references and register choices tied or lost. Leave
the hero loop alone. sp3811 first hero memcpy and roster pointers
tied. sp3814 unsized 64-halfword mine rows lost at least one byte.
sp3816 vector-one and rotation coefficient changes tied at best.
No candidate promoted. active3791 remains current. Next inspect
the +0x638 controller high-half reuse across the smart spawn branch.

## December 26 - EndGame switch and count audit

active3791 remains current. eg3793 using both header-relative stores
loses one word. eg3794..97 count aliases, reloads and header pinning
regressed. ev3798 confirmed the base for both winner loads is s8.
eg3802 probe 1 (volatile GameData *controller, plain field accesses)
matches +0xdec through +0xe00 but starts the local hero lookup at
+0xe04, one word early. Explicit default and fallthrough did not help.
Keep the current code. Do not fill the gap with padding. Next check
the local hero lookup and following loop together for an alternate
source of the one-word size change before revisiting the switch.

## December 26 - active3791 EndGame roster

eg3778 local/team pointer lifetimes tied. eg3780/81 both stores
shortened the loop. eg3782 #17 changed only the active player store.
eg3790 computes the displacement from the header layout. active3791
reproduced trial3790. ev3792 checked all 100 team/slot addresses
against active3753. Only +0x340, +0x358 and +0x35c changed in EndGame.
The sw now matches. 25/949 words differ, seven more needed for D29.
Next try reversing the address operands at +0x358 and keeping the
header in s7 instead of the count. eg3785 direct count increment
shortened the loop. Strict NONMATCH 16582 code bytes, 128 table bytes,
399 compiled, zero retained, 392 passing. No runtime test.

## December 26 - shared turn and end-game layout

bv3764 confirmed all five incoming Turn branches. bs3767 duplicated
calls and bs3769 bolt-crank coefficient pins tied at best. No changes
to active3753. ev3770 shows 26 linked EndGame differences, 20 before
+0x384 and six at +0xdec..+0xe04. eg3771 winner pair memcpy grew the
best alternative to 953 words. ev3773/74 confirm s6=100, count offset
120 and index offset 40. eg3775/76 separate count aliases and indexed
header bases lost matches. No aliases added. Next look at lifetime of
resultLocal and resultTeams pointers near +0x2ac/+0x310 independently
of teamStats. The object scanner masks four differing relocations.

## December 26 - active3753 timer and grapple audit

bv3754 confirms +0x418 through +0x4a8 inclusive match. The buoyancy
load shares the quicksand Z write at +0x44a8 rather than +0x44b0.
bs3757 combining bit transfers and deathSink zero stores lost alignment.
bv3758/59 show grapple shoot starts one word early and realigns at
ApplyTaper. Pull starts four early but realigns by Delt at +0x3110.
bs3760 gain/accel/damping and zero store variants tied at best.
bs3763 early speed and target position variants lost alignment.
No source changes. Next compare shared turn +0x45cc with retail
+0x45d4 across all incoming branches before splitting any paths.

## December 26 - active3753 bubble velocity

bs3746 gained two words. bs3749 #9 gained five and was applied.
bv3751/52 checked the linked transform, zero path, XYZ add preserving
actual W, rise, and particle arguments. The earlier two changed words
at +0x340 and +0x348 are the transformed vector destination and use.
No changes outside +0x340..+0x417. active3753 reproduced trial3750.
DoBehavior 2962/4501, 18004 bytes, same calls and dispatch groups.
Strict NONMATCH 16583 code bytes and 128 table bytes, 392/399 D29.
Next inspect the timer branches and buoyancy clamp after +0x418.

## December 26 - active3742 drowning movement

bs3737 #0 expands the taper calculation at the drowning call site.
bv3741 checked the vector divide and zero path. active3742 reproduced
trial3741, 2957/4501 DoBehavior words equal, 221 calls and the same
43 dispatch groups. 399 compiled, zero INCLUDE_ASM, 388 exact, four
more passing D29, seven below. Strict NONMATCH 16599 code bytes and
128 table bytes across 18 tables. No gameplay test.

bs3743 and bs3745 lost alignment with alternate bubble offset packing.
Next compare bv3744 with the earlier joint bubble path around line 1791.
Check the zero vector W lane and velocity stores before adopting changes.

## December 26 - active3735 water hit movement

bv3719/20/21 traced the glove shift to two nops before teleport
division and a shared ZeroVec store. bs3722 direct looking check
removed six words. bs3723/24 teleport variants did not improve.
bs3726..31 length/drag order tied or lost. bs3732 #0 applied in
flattenAndMeasure loads motion before the zero transfer. bv3734
checked both Z clears and stores. active3735 reproduced trial3733,
2954/4501 words, 1547 different, +3 words and 15 bytes. Frame 624,
18004 bytes, 221 calls, same dispatch. Private check_guber NONMATCH
16605 code bytes, 128 table bytes, 399 compiled, zero retained,
392 D29. Next inspect the drowning taper and joint offset at +0x23c.

## December 26 - active3718 grapple shoot taper

bv3705/07/09/10 traced the five applyTurn branches. Retail branches
to +0x45d4, current code shares three entries at +0x45c0/8/c.
Both projectile FastArcTan setups already match. bs3706/08/11/13
explicit arguments, pins and vecStoreZero did not improve alignment.
bs3714 #8 keeps the acceleration read after the movement clear.
bv3717 confirmed the store and ApplyTaper argument. active3718
reproduced trial3716, 2951/4501 (1550 different), +2 words and
11 bytes. 18004 bytes, 624 frame, 221 calls and dispatch unchanged.
Private check_guber NONMATCH 16620 code bytes and 128 table bytes,
399 compiled, zero retained, 392 D29. Next inspect the glove attack
state checks leading to +0x990 and the two ideal vector assignments.

## December 26 - active3697 jump bounce

bs3691 #4 keeps the spherical bounce result in vf4. bv3694 checked
the zero fallback, scaled direction, store and ground-distance branch.
bs3692/95/96 helper variants tied or lost. active3697 reproduced
trial3693 at 2949/4501, 1552 different, 18004 bytes, 624 frame,
same 221 calls and dispatch targets. Gain four words and five bytes.
Private check_guber NONMATCH 16631 code bytes and 128 table bytes,
399 compiled, zero retained, 392 D29. bs3699 direct planar Z store
shortened the function by two words. bs3701 shared Turn register
variants did not restore alignment. bs3703/04 fall-rate loads did
not improve. FastAddRots at +0x3e68 is still two words late. Check
the other applyTurn entries at +0x9d8, +0x2ed4 and +0x3034 together.

## December 26 - active3689 vehicle grapple and ledge movement

bs3677 #20 (sel3678) folded the single-use behaviorCable into
GRAPPLE_PULL_VEHICLE. bv3680/81 checked 0.9 drag, gravity, distance
store, zero-length fallback and final movement store. active3682
gained seven words. bv3685 found 211 consecutive exact words at
+0x35e8 through +0x3930 including the throw cases. bs3686 #73
computed ledge delta before travel, retaining the intermediate
store (bv3688). active3689 reproduced trial3687, 2945/4501 words,
1556 different, 18004 bytes, 624 frame, 221 calls and unchanged
dispatch table. Net +9 words and +37 code bytes. Private check_guber
NONMATCH 16636 code bytes and 128 table bytes, 399 compiled, zero
retained, 392 D29. Next check both jump bounce paths after +0x3cbc.

## December 26 - active3670 stack audit and grapple

bv3646/47/3651 trace the animation spill at 436 vs 420, unit vector
at 96 vs 512, impact 176 vs 432, grapple target 400 vs 480 and ledge
probe 416 vs 400. bs3648..55 found 688-byte frames but lost hundreds
of words. Keeping the target in a GPR moved the probe into place
but shifted the grapple code. bs3658/60/63/64 tied or lost. bs3665
behaviorScaleTaper lost six. bs3666 #2 removed the grapple valid pin.
bv3669 checked identical 18004 bytes. active3670 reproduced trial3668,
2936/4501, 624 frame, same calls and table. Private check_guber
NONMATCH 16673 code bytes, 128 table bytes, zero retained, 392 D29.
Next check the cable length and grapple vehicle branch after +0x3470.

## December 26 - active3643 vehicle and bolt entries

bs3633 #61 removed the sinkMotion, gain and adjust pins. bv3635
confirmed both sinks clear behavior before CancelGravity, lava alone
spawns parts, s1 holds the pointer and the extra copy is gone. Entries
49 and 55 restored to retail +0x4510 and +0x4550. bs3639 #8 plus
bs3637 #1 reordered the quicksand reads and inlined the gain constant.
bv3642 shows four reordered instructions at +0x43f0. bs3644 moving
the pointer computation tied. active3643 reproduced trial3641,
2936/4501 words (1565 different), 624 frame, 221 calls, 16 differing
dispatch entries. Net +21 words, +88 code bytes and +2 table bytes
vs active3630. Private check_guber NONMATCH 16673 code bytes and
128 table bytes, 399 compiled, zero retained, 392 D29. Next inspect
the animation sequence spill at +0x4608 and the 64-byte frame gap.

## December 26 - active3630 glide and sinking states

bs3614/15 explicit V0 transfer disrupted earlier cases. bs3621 #60
combined the u8 glide check, velocity load, shared sink pointer and
bolt turn. bv3623/25 checked quicksand, SpawnLavaDeathParts, shared
clear, gravity calls and Turn. Delt and four quicksand gravity calls
are now aligned. Entry 104 matches +0x43dc. Entries 49/55 moved to
+0x4514/+0x4554, 122/123 to +0x44bc/+0x44c4. All reach the
intended cases but this costs one net table byte. bs3624 tied.
bs3627 #21 gained five more words on the depth test (bv3629).
active3630 reproduces trial3628, 2915/4501, 1586 different, 624
frame, 221 calls, 18 dispatch differences. Net +16 words and +53
code bytes vs active3612. Private check_guber NONMATCH 16761 code
bytes and 130 table bytes. 399 compiled, zero retained, 392 D29.
Next investigate the extra move s1,s0 after SpawnLavaDeathParts
and the delayed vehicle and bolt entries.

## December 26 - active3612 shared camera height

bs3598 #1 and bs3602 #47 share heightRate and heightZ between ledge
and glide. Removed DeltAng volatile cast and direct traverse vector
transfers. bv3605 checked both paths into +0x43c4, X/Y for FastArcTan,
and entries 25/26 now at retail +0x3a9c. bs3608 #1 removed the glide
current pin. bv3611 checked all 18004 bytes identical to active3606.
active3612 reproduced trial3610, 2899/4501, 1602 different, frame
624, 221 calls, 17 differing dispatch entries. Gain from active3591
is 23 words, 89 code bytes and two table bytes. Private check_guber
NONMATCH 16814 code bytes and 129 table bytes, 399 compiled, zero
retained, 392 D29. bs3607 adjust pins gained no words. Delt is still
one word late with a nop at +0x43c4. Next try combining a shorter
height block with the quicksand transfer at +0x44a8.

## December 26 - active3591 ledge angles

bv3579 confirmed the first two gravity branches share +0x394c before
+0x44f8 while retail branches three times to +0x4500. bs3580/81
explicit arguments and factor variants lost matches. bs3585 #8 and
bs3588 #0 kept both ledge directions in a GPR, with the traverse
wall load first. bv3590 confirms grab minus wall, X/Y arguments and
the idealVec store in each FastArcTan delay slot. Entries 25 and 26
moved from +0x3a94 to +0x3a98, the traverse wall load. Call counts
and 19 mismatched dispatch entries unchanged. active3591 reproduced
trial3589, 2876/4501 words, 1625 different, +12 words and +35 bytes,
624-byte frame, 18004 bytes. Private check_guber NONMATCH 16903 code
bytes, 131 table bytes, 399 compiled, zero retained, 392 D29.
Next check the ledge height branch +0x43bc vs retail +0x43c4 and
the glide path into that same Delt call.

## December 26 - active3578 centering height

bs3573 #10 removed the below register pin and stored pos before
the rail test. bv3576 confirms the store and both comparisons, with
the branch and state load at +0x21bc and +0x21c0 now exact. Other
register differences offset those gains. active3578 reproduced
trial3575, three more matching bytes, still 2864/4501 words, frame
624, same calls and case targets. Private check_guber NONMATCH
16938 code bytes and 131 table bytes. 399 compiled, zero retained.
bs3565/66 normalization and bs3577 explicit flags tied or lost.
bs3571 #1 using 0x3f19999a directly for the attack height shortened
the function by six words. Follow the shared gravity tail at +0x394c
before changing the SLOPESLIDE and FALL case boundaries.

## December 26 - rail clamp and centering audit

bv3540/42 confirm the rail clamp uses the incremented timer (48 to
49 skips the clamp), with motion computed before the rise adjustment.
bs3541 local position shortened the function. bs3543/44 restored
size but trial3545 lost two linked words. bs3548 and bs3550..52
combined with the non-switch branch did no better. bs3555/56 splitting
the slope height calculation tied at best. bs3558 and bs3562 centering
argument order did not improve. bs3559/61 sharing vecOne across the
grind branches added two words. bs3560 pairing that with a shorter
clamp restored size but shifted hundreds of words. Keep active3531.
Next inspect the correction normalization after AccelDelt at +0x20c0.

## December 26 - active3531 rail switch

bs3528 #8 kept finish in f0. bv3530 verified the increment, both
divisions by 48 and the f0 transfer through t0 to the second scale.
active3531 reproduced trial3529. DoBehavior 2864/4501, 1637 different,
18004 bytes, frame 624. Four more matching words and 17 more bytes.
Calls and table targets unchanged. Private check_guber NONMATCH
16941 bytes, 131 table bytes, 399 compiled, zero retained, 392 D29.
bs3526 ramp loads and bs3532 staged switch time did not improve.
bs3537/39 glide descending and shared height variants did not recover
the one-word shift at +0x43cc. Next investigate the rail clamp at
+0x1b54, where retail keeps switchTime in a1 for the second test.

## December 26 - active3522 grind path length

bs3518 #0 prepared vecOne before subtracting the next path point.
The default argument preserves the other behaviorLen3 callers.
active3522 reproduced trial3519, gaining six words and 18 bytes in
DoBehavior (2860/4501, 18004 bytes). bv3521 checked all saves and
restores in the 624-byte frame. Calls and dispatch targets unchanged.
Use frame 624 for subsequent scans. bs3510 forced node offsets and
bs3513 delayed Z extraction both lost matches. eg3507 explicit roster
bases lost matches in EndGame. No new scalar assembly.

Private check_guber remains NONMATCH with 16958 differing bytes,
131 table bytes across the 18 checked tables, 399 compiled, zero
retained, 392 passing D29. Only Transitions is short by 12 bytes.

## December 26 - active3497 grind particle velocity

bs3481..84 trig and velocity variants failed to improve linked
words. bs3487 #17 kept the raised vector through the W write.
Direct 128-bit shift unsupported. bs3492 #2 removed the unnecessary
gBits pin. bs3495 removing upBits or gravity pins lost words.
bv3496 checked random Z and negative gravity W before SpawnPart_025.
Trial3494 gained one word, eight bytes. active3497 reproduced
2854/4501, 1647 different, frame 608, 18004 bytes. Calls and
dispatch unchanged. Strict NONMATCH 16976 code bytes plus 131
table bytes. 392/399 D29, zero retained. No gameplay test.
Next inspect the nearest point calls and airborne test at +0x1190.

## December 26 - active3476 charge collision and lean

Reject trial3461. Pinning n to v1 lost the loop bound across calls.
bs3469 #9 uses vecStore for center and vecLoad for the damage
position, with ordered tweaker 3 writes and game type read.
bv3472 confirmed s2 preserves the count, one decrement per path,
empty list skips to the fps load. active3473 gained 54 words.
bs3474 #4 ordered tweaker 2 stores gained five more. active3476
reproduced 2853/4501, 1648 different, 18004 bytes, frame 608.
bv3477 verified +0xda4 through +0xf17 exact, LOAD changes confined
to 0x528150..0x528353 vs active3450. Calls and dispatch unchanged.
Strict NONMATCH 16984 code bytes plus 131 table bytes. 392/399 D29,
zero retained. No gameplay test. ab3457/58 tied at 59. Next check
the grind particle setup after +0xf94.

## December 26 - active3450 charge lean

bv3432 confirmed the teleport destination at retail sp+368 and
grapple target at sp+400 vs retail +480. bs3434 changing ones,
impact and dest storage did not improve. bs3438 removing the
charge center copy shifted the tail. bs3441 #35 moves accel3
before the target writes, gaining seven words. bs3445 #24 keeps
damp3 and gain3 in f6 and f9 for one more. bs3447 checked both
pins separately. bv3449 checked the multiplication operands.
active3450 reproduced trial3448, 2794/4501, 1707 different,
18004 bytes, 608-byte frame. Calls and dispatch unchanged.
Strict NONMATCH 17194 code bytes plus 131 table bytes. 392/399
D29, no gameplay test. Next inspect charge collision iteration
at +0xcf4, in particular the exit to the fps test at +0xda8.

## December 26 - active3430 DoBehavior scratch stores

bv3409 and stack3412 traced the early offsets. bs3411 #7 sharing
the volatile vector store restores the grind through teleport
locals but adds an address calculation after UpdateLedge. bs3424
#7 names the magnitude in behaviorScaleTaper and uses the same
store helper there. No new pins. Trial3429 gained four linked
words and 16 bytes. active3430 reproduced 2786/4501, 1715 different,
18004 bytes. Frame now 608 vs retail 688. bv3431 checked all 14
register saves/restores agree, LOAD changes within DoBehavior only.
HeroLedge at sp+0, work at +64, probe at +416. Calls and dispatch
unchanged. Strict NONMATCH 17233 code bytes plus 131 table bytes.
392/399 D29, no gameplay test. Next inspect stack temporaries at
+0x2c80 and +0x304c. Use 608 as current frame in scanner checks.

## December 26 - deathSink dispatch audit

bv3398 checked table entries 122 and 123. Retail deathsand branches
from +0x44c0 to +0x44d4, lava enters +0x44c8. active3397 deathsand
enters the clear at +0x44c8, lava calls SpawnLavaDeathParts at
+0x44c0 then falls through. Both reach CancelGravity and AddGravity.
bs3399..3401 explicit motion pointers were one word over at best
among aligned variants. bs3403/04 vendor clear lost 179 object
words. bs3405..06 paired bolt turn and sink lost at least eight
words. bs3408 sequence comparison tied. No source promotion.
Next investigate the early stack layout, especially the 96-byte
gap in the saved animation sequence (516 vs retail 420).

## December 26 - active3397 quicksand

bs3387 #49 uses vecStoreZero and reads the speed adjustment after
AddGravity on each path. bv3396 confirms the quarter speed and
full speed paths join before the negative Z write. Trial3391 gained
one linked byte, no whole words. bs3393/94 camera height and bs3395
depth ordering did no better. eg3389 roster offsets lost alignment.
active3397 reproduced 2782/4501, 1719 different, 18004 bytes,
unchanged call counts and dispatch. Strict NONMATCH 17249 code
bytes plus 131 table bytes. 392/399 D29. No gameplay test. Next
inspect the deathSink entry and shared gravity branch at +0x44c0.

## December 26 - active3382 jump bounce

bv3371 confirmed +0x3600 through +0x38ff already exact. bs3374/75
ledge and gravity combinations tied or lost. bs3377 #2 reads ground
distance before packing the bounce vector. bs3378/79 expanding the
trig helper did no better. Trial3381 gained one linked word, unchanged
bytes, call counts and dispatch. active3382 reproduced 2782/4501,
1719 different, 18004 bytes. Strict NONMATCH 17250 code bytes and
131 table bytes. 392/399 D29. No gameplay test. bs3384 descending
and zero stores tied or lost. Inspect quicksand Z at +0x4488 next.

## December 26 - active3369 grapple pull

bs3352/54/56/57 direct grapple access and paired turn variants
tied or shifted later calls. bs3359 #4 recovered three gravity
transfer words in active3362. bs3363 #36 expanded behaviorScaleTaper
locally to keep the result in vf3. bs3364 wrapping the helper tied.
bs3367 removed the unnecessary unit pin. Trial3368 gained six more
words. bv3366 checked the zero path and Z-only subtraction.
active3369 reproduced 2781/4501, 1720 different, 18004 bytes.
Calls and dispatch unchanged. Strict NONMATCH 17250 code bytes
plus 131 table bytes, 392/399 D29. No gameplay test. Next check
the grapple trig packing at +0x33ac or spherical turn at +0x36cc.

## December 26 - active3346 teleport retries

bs3341 #40 and bs3344 #0 recover nine words using a named lift
and vecAdd3Free for the destination and step. No register pin
needed. bv3343 shows the initial test and up to eight retries
with early exit on zero. Trial3345 and active3346 reproduce
2772/4501 words, 1729 different, 18004 bytes, unchanged call
counts and dispatch targets. Strict NONMATCH 17263 code bytes
plus 131 table bytes. 392/399 D29. No gameplay test.
bs3349 shared turn registers and bs3350 pull-shot changes tied
or lost. Next check the grappling target calculation at +0x304c.

## December 26 - active3339 teleport setup

bs3320/22 speed selection and fall combinations tied or lost.
Trial3327 moving ZeroVec inside the collision loop lost one linked
word. bs3329..32 skid stores and gravity sharing shifted the tail.
bs3334 pins tied. bs3335 #96 uses vecOneFree and vecFromFloatStrict
for the teleport step, preserving the float scale clears. Trial3337
gained seven bytes, unchanged 2763/4501 whole words, call counts
and dispatch targets. active3339 reproduced it, 18004 bytes.
Strict NONMATCH 17305 code bytes plus 131 table bytes. 392/399
pass D29, zero retained. No gameplay test. Next inspect the teleport
collision loop after +0x2c80.

## December 26 - active3313 death fall

bs3309 #25 uses fallMotion for VecLimitLen2, loads the vector
separately for behaviorLen2 and reads gravity at the call. Trial3310
gained five linked words with unchanged call counts and dispatch.
bv3311/12/14 confirm s0 points to motion and both fall paths load
50 into f2 after RelativeZComponent. active3313 reproduced it,
2763/4501 words, 1738 different, 18004 bytes. Strict NONMATCH
17312 code bytes plus 131 table bytes. 392/399 D29, zero retained.
No gameplay test. bs3316 electric motion and bs3318 walk direction
tied. Inspect the second walk angle at +0x27bc next.

## December 26 - fall cap safety check

Do not promote trial3301. It restores the retail RelativeZComponent
call at +0x24a0 and gains five words, but assigning maxFallSpeed
before the call loses the f2 initialization on the path to +0x4188.
bv3304/05 confirm the multiply reads f2. Keep the assignment after
the call. bs3306 unpinning the cap lost, bs3307 tied. active3290
still shares the call at +0x2590 and loads 50 afterward.
bs3293/95 removing trig stores and combining with rail unit reuse
lost alignment. bs3296/98 trig and collision position variants
did not improve. Next look at death fall VecLimitLen2 before +0x2570.

## December 26 - active3290 DoBehavior rail clamp

bs3284 centering pins tied. bs3286 sharing the ahead length unit
across later calls exceeded the slot. bs3288 #10 uses $3 for
below and the existing FLOAT_BITS_ORDERED and vecFromBitsV0Free
path for the clamp height in $5. Only the low float lane feeds
vmaxx.z. Trial3289 gained six linked words with unchanged call
counts and dispatch targets. active3290 reproduced 2758/4501,
1743 different, 18004 bytes. Strict NONMATCH 17325 code bytes
plus 131 table bytes. Zero retained, 392/399 pass D29.
No gameplay test. Inspect the following grind attack block next.

## December 26 - active3282 DoBehavior height comparison

Retail uses lui/lw at +0x177c for GrindPathCnt (0x00221358),
current output uses gp-relative lw at +0x1778. Left declaration
alone. bs3280 #8 reads heroZ in f1 before the distance check.
Trial3281 gained three linked words with unchanged call counts
and dispatch targets. active3282 reproduced it, 2752/4501 words,
1749 different, 18004 bytes. Strict NONMATCH 17338 code bytes
plus 131 table bytes. Zero retained, 392/399 pass D29. No gameplay
test. Next investigate vector reuse across the correction calls.

## December 26 - active3277 DoBehavior grind path

bs3270 cable variants tied. bs3274 sharing the rail unit across
length and scaling calls exceeded the slot. bs3275 #20 pins the
link flag to $9 and uses vecLoadFree for the path endpoint.
Trial3276 gained six words, reproduced by active3277, 2749/4501
matched, 1752 different. Same 18004 bytes, frame, call counts
and dispatch table as active3262. Strict NONMATCH 17341 code
bytes plus 131 table bytes. Zero retained, 392/399 pass D29.
No gameplay test. Check GrindPathCnt addressing at +0x177c
before trying more loop rewrites.

## December 26 - active3262 DoBehavior rail speed and lengths

bs3244 #6 keeps the zero for the minimum speed in f5 and uses
vecSub3Free for next minus closestPoint. Trial3245 recovered nine
linked words. bs3247 argument pins tied. bs3250/51 moving the speed
limit earlier lost alignment. The compiler already spills correction
around AccelDelt. bs3256 #2 vf1 for qWaitRead in behaviorLen3 gained
two words. bs3260 #9 applied the same to behaviorLen2 and
behaviorStoredLength for three more. bs3268 vehicle grapple tied.
ab3264/65 final rotation stores and pin removal did not beat 59.

active3262 reproduced trial3261. DoBehavior 2743/4501, 1758 different,
18004 bytes, 688-byte frame. bv3266 verified only DoBehavior changed
from active3241 in LOADs, call words and offsets unchanged. Strict
NONMATCH 17354 code bytes plus 131 table bytes across 18 tables.
All 399 fit, 392 pass D29, zero retained. No gameplay test. Next
inspect the length helper inside behaviorCable at +0x35a0 and the
stack copy of the ones vector at +0x2044 before changing call sites.

## December 26 - active3241 DoBehavior swim and state read

bs3201 electric motion and bs3203 teleport variants tied or lost.
Trial3208 with just two fastZeroOrdered calls shifted the state table.
bs3214..19 separated swim speed and trig setup. bs3219 #5 kept only
the cosine pin. trial3221 recovered three words. bv3222/23 checked
the vmove.xyz retains W and the reset branch clears the whole vector.
bs3228..33 buoyancy transfer variants using the typed helpers tied
or lost. Skipped the pointer pun. bs3236 #4 volatile subState read
matched the switch branch, with no further word gain from bs3239/40.

active3241 reproduced trial3237. DoBehavior 2729/4501, 1772 different,
size 18004 and frame 688. bv3242 compared active3196 with active3241.
Only +0x54..786 changed in LOADs and all call words and offsets stayed
identical. Strict NONMATCH 17394 code bytes and 131 table bytes across
18 tables. All 399 fit, 392 pass D29, zero retained. No gameplay test.
Next inspect +0x15a0 argument order and +0x1fe4 rail speed clamping.

## December 26 - active3196 grapple and grind

Transitions ts3157/58 quicksand and PredictLand arguments tied.
ts3160 #2 fixed +0x3700 reading heroAngOfs via hero. Keep the write
via grind. ts3163/65 direct rail Z reads and landing flag changes
lost alignment. active3162 3666/6611 words, 2945 different.

DoBehavior bs3172 #4 recovered the two PlayLoopSound arguments.
bs3176 #10 reuses f8 for 0.52 and 0.017 sequentially, matching all
seven swapped f8/f9 instructions. bs3180/81/85 fall cap and motion
pointer changes tied or lost. bv3188 shows retail initializes grapple
time to 60 before the positive-speed division. bs3189 #7 recovered
seven words with that flow. bs3193 #2 matched the division source
with timeout in f1. bs3199 changing g references lost matches.

active3196 reproduced trial3194. DoBehavior 2725/4501, 1776 different.
bv3197 checked active3155 vs active3196. Only the two functions changed
in LOADs, identical call sequences and tables. Same 688 and 592 byte
frames. Strict NONMATCH 17410 code bytes and 131 table bytes across
18 tables. All 399 fit, zero retained, 392 pass D29. No gameplay test.
Next inspect DoBehavior +0x2644..2650 argument register reuse and
+0x2bf8..2bfc before returning to larger blocks.

## December 26 - active3155 Transitions HUD and grind

ts3125 moving the rotation zero outside the loop lost five words at
best. ts3128 wind variants tied. ts3131 #38 removes the HUD looking
pin and casts the logical result to u8 at use, recovering +0x288 and
+0x290. ts3137/38/40 idle slot and camera scratch variants lost or
tied. Direct hero->grind accesses separately recovered four words
for switching/ang (trial3145), one for curNode/curSegLen (trial3150)
and one for turnDir (trial3154). Keep the other reference accesses.

active3155 reproduced trial3154. Transitions 3665/6611 words, 2946
different. Size 0x6740 in 0x674c, frame 592. All case targets unchanged
and direct call counts verified. Strict NONMATCH 17443 code bytes plus
131 table bytes across 18 tables, 399 fit, 392 pass D29, zero retained.
No gameplay test. Next inspect +0x29b8..29dc float comparison and flag
assignment, and +0x3da4..3db0 argument order separately.

## December 26 - active3123 Transitions stuck-player loop

tv3094/97 locate retail's vector constants at +0x4b80. Moving one
there shifted the earlier calls, so it stays at entry. Hoisting the
zero vector alone grew the frame to 608 (trial3105, superseded).
ts3109 #3 reuses magnitude for the zero and waits before scaling.
Trial3111 / active3112 recovered six linked words and restored 592.
ts3115 heading and step reuse tied or lost. ts3117 #116 with the
test.v read in ts3121 keeps the collision probe in retail vf3.
Trial3122 / active3123 recovered ten more bytes, same word count.

Transitions 3657/6611 words, 2954 different, size 0x6740 in 0x674c.
tv3124 verified all changed LOAD bytes vs active3033 are confined to
+0x4b88..0x4d90. Same call targets and jump table. Strict NONMATCH
17472 code bytes plus 131 table bytes across 18 tables. All 399 fit,
zero retained, 392 pass D29. No gameplay testing. Next inspect
transitionRotate's full zero at +0x4c74 vs retail's pre-loop
vsub.xyzw at +0x4b84 and the later collision argument scheduling.

## December 26 - controller and Transitions probes

ev3065 confirms s4 is shared by the dropped flag store and roster
write, while s7 handles the active roster. eg3066/68/69 independent
header bases, count expressions and player/slot pins tied or lost.
sv3071 shows the mine table high half is copied at +0x3c8. sp3072/73
table and trig variants never improved 34 words or 80 object bytes.

Transitions ts3076..78 shortening timer and firing conditions changed
the shared tail. ts3080/83/85 jump, idle rate and bounce variants tied
or lost. tv3086 retail shares JUMP at +0x6674, current shares IDLE
at +0x6610. Moving attackJump and ordinaryJump to GLOVE_ATTACK in
ts3088 shortened code by over 60 words and broke alignment throughout.
tv3091 retail saves f20..22 and s1/s2 as quadwords, current saves
f20..25 and only s2 as a quadword. ts3092/93 health and connection
tests shifted GadgetTransitions. Next trace the first actual use of
the one vector and test shortening its lifetime there, preserving the
aligned call at +0x194. No trial promoted. active3033 remains current.

## December 26 - first ray and EndGame roster experiments

rv3050 shows +0x45c..47c computing first ray reference arguments.
rh3051 expanding the helper into ResetHero dropped the frame from 432
to 416 and size to 4072..4088. rh3052 earlier top/bot assignments
shifted the first rotation four words. rh3053 vector stores tied at
best. Keep the helper. No new linked candidate after active3033.

ev3054/57 confirm EndGame has branches to +0xe0c and +0xe08, none
to +0xe04. eg3056 shows no alignment directive before the draw setup.
eg3058/59 source and destination field pointer variants tied or lost.
ev3063 shows s4 at +0x290 and s7 at +0x358 are separate header bases.
eg3062/64 sharing one byte base across both roster writes perturbed
allocation before +0x16c. Next try independent bases for the two
branches and check whether s4 is shared with the dropped flag store.

## December 26 - ResetHero follow-up after 3d584d7

active3033 remains the linked baseline. rv3036/38/39 show the second
spawn ray uses sp+208 for up and sp+160 for bottom versus retail
sp+160 and sp+192. Retail also sets s3 to sp+160 before the rotation.
rh3037 changing the upper length and zero path lost alignment. All 72
rh3040 declaration permutations emitted the same score. rh3041/42/44
grouping the vectors lost matches or exceeded 4104 bytes. rh3045 ray
and hit pointer pins tied at best. rh3047/48 idle store qualifiers
and rh3049 camera assignment permutations failed to beat the 684
object score. No candidate promoted. Next investigate the first
spawn ray helper's early address use at +0x460, before the second
path, to recover the different stack allocation and shared call.

## December 26 - active3033 ResetHero

Trial3025 / active3027 recovered 12 words with the spawn row 2
pextlw zero register and retry increment inside the partner loop.
Both loops still call CollSphere_Fix before testing the retry limit.
Trial3032 / active3033 recovered seven more by reading the placed
moby before the vector subtraction, relaxing the first down vector
load and pinning the second rotation target to $9. ResetHero now
differs in 343/1026 words. Size 4104 and 27 calls unchanged.

Private link reproduced the trial. All 399 fit, zero INCLUDE_ASM,
388 exact and four more pass D29. Strict NONMATCH remains at
17518 code bytes plus 131 table bytes across 18 tables. Seven below
threshold. No gameplay testing. Next inspect the two rotation paths
at +0x388 and +0x7b0.

## December 26 - active3018 mission spawn vector

rh3006..09 moving ray pointers shifted the second rotation or lost
matches elsewhere. rh3012 #4 used the existing fastZero for retail's
addiu at +0x60c. active3014 reproduced trial3013. rh3015 #21 split
the packed coordinates from the vector transfer and loaded the old
position first. active3018 reproduced trial3016. Only +0x628/62c/630/638
changed in that second link. ResetHero 664/1026 words, 4104 bytes,
all 27 calls in order and no outside LOAD changes. Strict NONMATCH
17580 code bytes plus 131 table bytes across 18 tables, zero retained,
392/399 pass D29. No gameplay test. Next compare the setup before
the first rotation (+0x328) and its second counterpart (+0x750).

## December 26 - active3002 partner position

rh2992 isolated the second offset transfer. rh2997 uses floatBits
and keeps t2 only for the converted spawn. rh3001 unpinning both
shortened the function by eight bytes. Trial2998 changed only
+0x694..0x6e4, retaining the first path, slot and all 27 call targets.
live3002 reproduced the linked load segments. ResetHero 661/1026 words
(365 different), 4104 bytes. Strict NONMATCH 17592 code and 131 table
bytes, 18 tables, zero retained, 392/399 pass D29. No gameplay test.

rh3003/04 retry count variants tied or lost. Next inspect whether
the two mission-specific ray assignments at +0x690/698 can be moved
to the retail position just after the second vertical offset store.

## December 26 - active2975 armor reads

rh2971 #6 and rh2972 #18 place both primary spawn mask reads after
the moby assignment. rv2974 confirmed both still read u16 at 0x220c10.
live2975 reproduced trial2973. ResetHero 656/1026 words, 370 differing,
4104 bytes, all 27 calls in order. Only +0x1a8..1bc and +0x564..56c
changed. Strict NONMATCH 17615 code and 131 table bytes, 18 tables,
399 compiled, zero retained, 392 pass D29. No gameplay test.

rh2979 shared push and ip pointers tied or lost. rv2981 shows retail
increments the retry count in the body. rh2982 loop(8) moved all
three rotations one word early. rh2985 setup(91) recovered the first
and rh2986 fix(10) recovered the last. rh2987..89 spawn and mission
variants could not align the middle. Next inspect the second partner
offset transfer at +0x694 (a2 vs t2), separately from the retry loop.

## December 26 - active2963 gadget snapshot and gravity

rh2955/56 isolated the second snapshot declaration order. active2958
reproduced trial2957, changing only +0xc4/c8. rh2959 first loop variants
lost matches. rh2961 #16 set spherical gravity in retail a0 before
the branch. active2963 reproduced trial2962, changing only +0xf4/f8.
ResetHero now 652/1026 words (374 different), 4104 bytes, 27 calls
in order. No other LOAD changes. Strict NONMATCH 17631 code bytes
and 131 table bytes, 18 tables, 399 compiled, zero retained, 392
pass D29. No gameplay test.

rv2965 confirms all four mask reads use 0x220c10, retail gp 0x22597f
minus 19823. rh2966..68 found assembler HI16/LO16 for the four lhu
in reorder mode despite .extern size 2. The g_gameType reads in this
object use GPREL16 only in noreorder regions. Next compare branch
delay scheduling around the armor calls. Leave assembler flags alone.

## December 26 - ResetHero final ray and camera

rv2940 compared the final ray against active2934. rh2941 copying
the axis before squaring grew the function by eight bytes alone.
rh2952 combining that change with down-vector transfers and shared
origin loads tied or lost. rh2944/45 idle assignments and rh2947/48
camera transfers did not improve the 649-word object baseline.
rh2949 showed that pinning the final SphericalCenter pointer to v1
moves its lui into the branch delay at +0xf24, shifting the following
code. rh2950 alternate conditions did not fix this. Keep active2934.
Next compare the early hero field address spills at +0x8c..0xb4
with the setup of the gadget ID snapshots.

## December 26 - active2934 final rotation

ResetHero now matches 648/1026 linked words (378 different, 27 recovered).
HeroResetRotation.inl shares the arithmetic and selects retail register
bindings and matrix row store order for the two spawn sites versus
the final site. Include this new file with Hero.cpp when committing.
rh2931/32 tested the final layout and dropping groups of pins. lr2933
verified 4104 bytes, 27 calls in order and no LOAD changes outside
ResetHero. live2934 reproduced trial2933 using the working sources.
Strict NONMATCH 17645 code bytes and 131 table bytes across 18 tables,
399 compiled, zero retained, 392 meet D29. No gameplay test.

Use the expanded rotation setup from rh2937.py for future scratch scans.
rv2935 shows +0xa54 through +0xaf8 exact. rh2937 down vector and
rh2939 trig reordering tied or lost. Next inspect the final ray starting
at +0xb00, especially the copy of the vertical axis before squaring.

## December 26 - home lookup and ResetHero ray storage

sp2915/16 controller, team and offset locals and sp2917 shared
selectedPoint exits tied at 34 differences. rv2921/22/26 confirmed
the three retail ray groups at sp+0x60/0xa0/0xd0 and partner positions
at +0x50/0x90. rh2920 stores, rh2924 declaration order and rh2925
grouped rays did not improve active2891. rh2927 passing both partner
positions by reference grew the function by eight bytes in the best
alternative. rh2928 using a local for the first and passing only the
second position by reference produced the same overrun. Next inspect
the rotation code at +0xa80 separately from the ray layout.

## December 26 - roster and resurrection matrix checks

Prototype dltypes.txt confirms tGameOverData.teamStats +0x28,
tTeamStats stride 0x64, numPlayers +0x50. eg2907/08 member pointers,
local header bases and separate count reads tied or lost. sv2909
against active2891 still shows 34 words. sp2910/12 trig ordering
and float pins tied at best. sp2913 vecOneFree lost at least 11.
Keep the ordered vecOne. Next inspect +0xbb8..0xbfc, where controller
loads compete with team and node indexing, separately from afterSelect.

## December 26 - EndGame draw call alignment

ev2895/2900 and eg2899 variant 100 (i=99) isolate the winner issue.
A volatile GameData pointer in v0 inside cases 2..9 matches the loads
and stores through +0xe00. eg2903/04 show GCC puts the alignment nop
at +0xe44 before the final loop instead of +0xe04 before the draw
setup. This shifts 16 words and changes three earlier branch offsets.
eg2897 and eg2901/02/06 pointer scope, switch exits and store variants
did not improve the full function. No padding added. Keep active2891.
Next target the roster count base at +0x140 and +0x27c.

## December 26 - active2891 grind damage and ramp

ts2886/87 additional probe stores shifted later cases. ts2888 #73
used direct Hero fields for the damage check and queued ramp jump.
select2889 kept the helper intact. active2891 reproduced trial2890,
three more matching bytes, 3651/6611 words, no changed switch targets.
Strict NONMATCH 17690 code bytes and 131 table bytes, 18 tables,
399 compiled, zero retained, 392 pass D29.

ev2892 confirmed the EndGame roster and winner blocks still differ
by 20 and 6 words. eg2893/94 base pointer and combined byte index
variants lost one word in size or tied. Next inspect winner access
through the existing game controller instance rather than field aliases.

## December 26 - active2884 grind probe

ts2871-73 jump bailout, landing and bounce variants tied or lost.
tv2880 verified retail vf5 for the Y basis and vf2 for the offset.
ts2882 #5 retained just those two pins. active2884 reproduced trial2883,
3651/6611 words, 0x6740 bytes, 592-byte frame, unchanged case targets.
Strict NONMATCH 17693 code and 131 table bytes across 18 tables.
399 compiled, zero retained, 392 pass D29. Next inspect the probe
stores at +0x34e8..0x3520 in combination with GRIND_HIT alignment.

## December 26 - active2867 grind attack

ts2857 skid and ts2859 crouch tied or lost. Both blocks branch to
the shared transition exit discussed below. ts2862 register packing
of ramp velocity shrank the frame to 576 and disrupted later cases.
ts2863 #65 (attack(64), explicitly selected by select2865) named
the grounded test. active2867 reproduced trial2866 with three more
matching bytes, unchanged 3650/6611 words and unchanged case targets.
Strict NONMATCH 17697 code bytes, 131 table bytes, 18 tables checked.
399 compiled, zero retained, 392 pass D29. Next inspect +0x5380.

## December 26 - active2835 checkpoint

399 compiled, zero INCLUDE_ASM, 388 exact and 392 passing D29.
Remaining differing words / total in the isolated link

- GB_GameControllerEndGame 26/949
- GB_GetResurrectionSpot 34/993
- GB_UpdateGameController 48/1048
- RelativeZAngle 59/416
- ResetHero 405/1026
- DoBehavior 1793/4501
- Transitions 2961/6611

ts2838 local player reuse improved a resurrection block but shifted
later code. ts2839 taunt exit and camera variants gave no net gain.
Keep active2835. tv2840 traced the lead to both preceding ledge
probes. ts2841 traversal alone tied at best. ts2842 #15 and ts2843
#2 swapped the offset helpers between idle and traverse, gaining
29 words at +0x44cc..0x45df but losing 158 overall. Slope checks
and ledge jump exits did not restore alignment.

tv2845/2850 traced +0x3260 to the common transition call. Retail
branches to +0x6680 before loading a2=1. Our Walloper path passes
a2=0 and shares the call at +0x6620 after argument setup. ts2848/49
vehicle and grind edits lost alignment. ts2851 shared idle exits tied.
ts2853 #33 (Glove maps button 8 then jumps to ordinaryJump) gained
one object word but overflowed by four bytes. ts2854 adjacent checks
did not preserve the gain inside the slot. Next inspect +0x2ce0.
This is an isolated link, with no in-game tests.

## December 26 - walk and idle checks

active2829 reproduced trial2828 (ts2827 #17). Naming slide and
reordering independent shallow-water checks gained 49 words. active2835
reproduced trial2834 (ts2831 #36) for another word in idle. Transitions
3650/6611, 0x6740 bytes, 592-byte frame, no case offsets changed.
Strict NONMATCH 17700 code and 131 table bytes. ts2833 shared taunt
exits lost matches. tv2821 found other shifted windows near +0xfe0
(one late), +0xe40 and +0xbc0 (two late).

## December 26 - UpdateGameController loop checks

gv2812 against active2794 still shows 48 differing words, six at the
first pad loop, 22 around juggernaut scoring and 20 in elimination.
gc2813/19/20 dropped state, client and grouped death comparisons tied
or lost. Pinning dropped to s8 also changes the earlier loops. gc2815
options and team pointer variants lost matches. gc2817 direct positive
count do-while removes two words, shifting the rest. No source change.

## December 26 - resurrection spot addressing

sv2802 reconfirmed 34/993 differing words against active2794.
sp2804 roster pointer and first hero reads, sp2806/07 home base and
node selection, sp2809 rotation bindings and sp2811 typed 64-halfword
mine rows tied or lost. Keep the live source. The four rotation words
are scheduling swaps. The remaining 30 involve address construction,
register choices and nearby scheduling. Retail uses the same high half
at +0xc3c for both the roster pointer and the first player load.

## December 26 - RelativeZAngle scheduling

av2795 reconfirmed 59 differing words in active2794. ab2796-2801 tested
row packing, matrix product ordering, the final rotation and shared
transfer helpers. Best remained 59. ab2801 #1 vecFromBitsFree(rzBits)
tied, vecSinCos(sc) lost matches. The seven-word ang21 archive uses
grouped transfers and scalar assembly outside D28. No source promotion.

## December 26 - direct grind movement

active2794 reproduced trial2792 (bs2791 #0). The vec4 reference overload
avoids copying the hero pointer on the non-switch path. Both paths share
the same XY update. bv2793 verified s3 loads and stores, finish via t0
and delta Z via a1. DoBehavior 2708/4501 (+3), unchanged table, 221 calls,
688-byte frame. Strict NONMATCH 17898 code and 131 table bytes.
Passing self directly in bs2786 disrupts register allocation throughout.

## December 26 - grind switch probes

active2776 remains current. bv2778 shows retail stores the adjusted
position once before clamping, at +0x1b50. The live intermediate
position store at +0x1aec disappears with a local, but bs2779/2782
then shorten the function by two or four words. bs2781 restores the
length with retail float transfers but loses seven matches or more.
bs2784 length/scale and bs2785 switch timer variants tied or lost.
Next examine the register copy at +0x1b8c and use of h across
behaviorGrindMotion, where live code copies s3 to a0.

## December 26 - DoBehavior grind hit

active2776 reproduced trial2775 (bs2774 #2). Removed two vector copies,
used retail vf1 for movement and v1 for the existing float bits helper,
and restored the speed adjuster reload in grind aiming. Compared with
active2764, 38 more words and 139 more bytes match. DoBehavior 2705/4501,
unchanged table, 221 calls, 688-byte frame. Strict NONMATCH 17904 code
and 131 table bytes. Next inspect the earlier grind switch at +0x1a20.

## December 26 - DoBehavior descent check

active2764 reproduced trial2763. bs2761 #16 uses retail $f12 for the
position Z comparison. DoBehavior 2667/4501, unchanged table, 221 calls,
688-byte frame. Strict NONMATCH 18043 code and 131 table bytes.
bs2758 impact iteration and bs2762 carrying Z through trackHeight lost
matches. bv2755 also found a two-word shift in the +0x1c00 window.

## December 26 - ResetHero idle and shadow constants

active2754 reproduced trial2753 (rh2752 #52). Naming damp, slope and
range in retail registers restored +0xda0, +0xdc0, +0xde0 and +0xdf0.
No other LOAD bytes changed. ResetHero 621/1026, 4104 bytes, all 27
call targets in order. Strict NONMATCH 18044 code and 131 table bytes.
rh2743/44 partner registers, rh2747 collision counter and rh2748 final
depth variants tied or lost. The pre-incremented body shifts the
first two rotation blocks by one word. Keep the current loop.

## December 26 - ResetHero second spawn

active2741 reproduced trial2740 (rh2739 #6). Pin team to $2 and yaw to
$f0 in the second spawn path. ResetHero 617/1026, 4104 bytes, all 27
call targets in order. Only +0x560 through +0x644 changed. Strict
NONMATCH 18048 code and 131 table bytes. rh2735/36 confirmed the
compiler emits lhu and .extern D_220C10, 2 but the assembler generates
HI16/LO16 instead of GPREL16. Next compare resetPartnerPosition offset
bits around +0x694 in both inlined copies.

## December 26 - ResetHero final ray

active2733 reproduced trial2731 (rh2729 #12). The final ray uses vf4
for the downward axis and vf1 for the squared length, then reuses vf1
for the upward axis. Checked both generated Q waits and zero paths.
ResetHero 611/1026, 4104 bytes, 432-byte frame, all 27 call targets in
order. No other LOAD bytes changed. Strict NONMATCH 18069 code and
131 table bytes. rh2730 variations tied or lost. Next inspect the
second spawn path around +0x500 to +0x714.

## December 26 - EndGame roster address tests

ev2719/20 against active2714 confirm 26 linked differences, split into
20 roster and 6 winner words. eg2721 explicit byte offsets and count
pointers shortened the 949-word function to 948 in the best alternative.
eg2722 active-player only kept size but scored 72 object differences
versus 22. eg2724/25 winner reads, stores and case labels tied or lost.
No source promotion. Look for a way to preserve the loop-invariant header
base separately from s4 without changing the team count accesses.

## December 26 - stuck recovery

active2714 reproduced trial2713 (ts2711 variant 34). Materialize minus
one and calculate wind before setting hadWind. Transitions 3600/6611,
size 0x6740, no case offsets changed. Strict NONMATCH 18071 code and
131 table bytes. ts2716-18 direct glide timer tests lost matches.
Removing canDrop shortens the code by one word, also inlining grabLedge
leaves it two words longer. Retail needs a shorter shared transition tail
before the glide check at +0x4e24.

## December 26 - landing

active2705 reproduced trial2704 from ts2703 variant 25. Use the direct
fall transition on slope exit, keep the timer inside the subState guard,
and compute both clamped vectors before storing them. FALL and SWING_FALL
now start at +0x475c (retail +0x4760). Case checks passed, 42 exact
entries. Transitions gained 12 words to 3597/6611, size 0x6740.
Strict NONMATCH is 18083 code and 131 table bytes. ts2708 tied.
Next inspect +0x4b64 through +0x4de8 around the RNG and collision check.

## December 26 - electric hit recovery

active2694 reproduced trial2693. ts2692 names the electric-hit expiry
and restores the direct flattening test. GET_HIT and GET_FLATTENED are
back at retail offsets, ELECTRIC_GET_HIT still starts one word late.
Case checks passed, 42 exact entries. Transitions gained 18 words to
3585/6611 at unchanged size. Strict NONMATCH remains at 18125 code and
131 table bytes, 392/399 pass D29. ts2689-90 exit sharing lost matches.

## December 26 - double jump and flattening

active2686 reproduced trial2685. ts2684 pins the double-jump threshold
to retail $f1 inside the short-circuited distance test and names the
60-frame expiry test after TransAnim. Transitions gained 52 words to
3567/6611 and uses 0x6740/0x674c bytes. GET_HIT, ELECTRIC_GET_HIT and
GET_FLATTENED moved back one word. Case checks passed but exact table
entries dropped from 42 to 40. Strict NONMATCH remains at 18207 code
and 133 table bytes. 392/399 pass D29, zero retained. Respawn countdown,
water-jump and attack tail variants through ts2679 lost matches.

## December 26 - idle taunts

active2654 reproduced trial2653. ts2651 clean(1) uses the existing
startTransitionTaunt helper for the three idle taunts and routes
idle grind through the jump state's enterGrind label. +21 words.
Transitions 3515/6611, size 0x6740, frame 592, unchanged case targets.
Strict NONMATCH with 18362 code and 131 table bytes different.
392/399 meet D29. No gameplay test.

ts2637-40 network checks tied or lost. ts2657/59 walk and magnetic
jump variants lost matches. tv2655 shows the middle taunt aligned,
first one word early, last one late. Next examine the camera checks
in walkCameraAllowsMovement and taunt exit around +0xcd8..0xf00.

## December 26 - health checks

active2619 and active2632 reproduced trials 2618 and 2631. ts2616 #17
names the health test and checks pad bits directly (+50 words).
ts2629 #0 uses retail a0 in separate scopes for looking and the
death-height flag (+41). tv2633 verified 3494/6611 matching words
and identical 154-entry table to active2605. Size 0x6740, frame 592.
Strict NONMATCH, 18448 code and 131 table bytes differ. 392/399
meet D29. No gameplay test.

ts2609/2611 alternate fatal fall branches lost matches. ts2634 #1
improved raw bytes but lost one word. Next examine the opening
network player condition before GadgetTransitions. Keep +0x194 aligned.

## December 26 - run jump, glide and recovery

active2588, active2594 and active2605 reproduced trials 2587, 2593
and 2604. Shared runJump exit, then replaced temporary glide pin
with a doubleJump condition and separate timer assignments. Recovery
and offGround checks now use the shared leaveGround path. +98 linked
words combined. tv2606 confirmed table indices 1, 29 and 142 match
retail at +0x62cc, +0x62cc and +0x6268. 42/154 table entries exact.
Transitions 3403/6611, size 0x6740 in 0x674c, frame 592. Strict
NONMATCH, 18755 code and 131 table bytes differ. 392/399 meet D29.
No gameplay test.

ts2596 splitting the fabsf check did not gain words. Next compare
active2605 near +0x61a4, and the targeting exit at +0x6324.

## December 26 - jump landing and skid

active2561/2566/2571 reproduced trials 2560/2565/2570. ts2559 pins
the bounce flag to retail a0 (+4). ts2564 computes the landing start
frame before testing mayaFrm (+20). ts2568 separates taper load and
scale setup (+2). tv2572 saw no differences from +0x5670 through
+0x5a90 inclusive. Transitions 3305/6611, size 0x6740, unchanged
case targets. Strict NONMATCH with 19133 code and 134 table bytes
different. 392/399 meet D29. No gameplay test.

ts2553/54 changing scratch lifetimes failed to preserve the retail
frame with better matching. ts2573/75/76 glide and walk branch
combinations lost words. Next inspect the two shared jump branches
around +0x5c24 and +0x5cb0 together with the final attack cases.

## December 26 - jump bounce

active2548 reproduced trial2546 after removing unused transitionLength3.
ts2545 #48 reuses leaveGround for both jump falls and transitionLength
for all three bounce checks. +15 linked words. Transitions 3279/6611
in 0x6740, no changed case targets. Strict NONMATCH with 19220 code
and 134 table bytes different. 392/399 meet D29. No gameplay test.

Respawn sp2527-31 tried moving the hero array base to t2. sp2529 #8
matched the first-player load but displaced surrounding instructions.
sp2533-38 mine row base variants gave no word gain. Next compare
active2548 at +0x5400..0x5528, especially the three VU sqrt sums.

## December 26 - respawn probe

active2525 reproduced trial2524. sp2523 #148 removed the fixed t1
assignment for bottom and moved the start pointer before height.
Only +0xe74 and +0xe78 changed, both now retail. All 16 calls
unchanged. GB_GetResurrectionSpot 959/993, 15 more words needed.
Strict NONMATCH, 19264 code and 134 table bytes differ, 392/399
meet D29. No gameplay test.

eg2510-14 and eg2516 lost matches. EndGame s7 is unused after
+0x358 until repurposed at +0x684. The following player stats loop
does not use it. sp2519/20 could not reorder +0x8fc and +0x918.
Next inspect g_Hero base generation near +0xc3c in the respawn loop.

## December 26 - idle animation arguments

active2503 reproduced trial2501. ts2500 variant 12 passes the full
CoreIdle result to TransAnim using retail argument registers a1 and
a0. Removed s16 narrowing. +8 words, unchanged case offsets, size
0x6740. Transitions matches 3264/6611. Strict NONMATCH, 19272 code
and 134 table bytes different. 392/399 meet D29, no gameplay test.

ev2504/2507 reconfirmed EndGame 26 linked differences. eg2506 forcing
the results base into s7 disturbed earlier register allocation. eg2508
active roster pointer and index variants tied or lost. No promotion.
Next inspect the player stats loop after +0x3a4 for what keeps the
wrong count address live across the loop.

## December 26 - snap jump

active2492 reproduced trial2491. ts2490 variant 2 clears snap on
failed input. +8 linked words, unchanged case offsets. Transitions
3256/6611, size 0x6740. Strict NONMATCH with 19296 code and 134
table bytes different. 392/399 meet D29.

ts2469 ledge probe changes lost alignment. ts2474 moving attackJump
to glove exceeded the slot. Retail saves f20-f22, current f20-f25.
tv2482 locates f23 in both stuck recovery and grind, f24/f25 only
in grind. ts2484/2485 tested angle bits, 48.f and zero in grind.
Next combine the s32 idle fix (-1 word, ts2490 bit 0) with a
one-word gain near +0x5188. Retail passes CoreIdle directly.

## December 26 - grind path switch

active2459 reproduced trial2458 (ts2457). Direct hero->grind accesses
on path switch and end-of-path checks recovered 19 linked words without
moving any case targets. Transitions matches 3248/6611, size 0x6740.
Strict NONMATCH, 19313 code and 134 table bytes differ. D29 still 392/399.
Scalar closestPoint.z and landing flag variants ts2463/2464 shortened
the landing path too much. Combining with earlier grind changes in
ts2466 lost matches. Next inspect ledge transitions from +0x430c.

## December 26 - grapple and swing release

active2452 reproduced trial2451 (ts2450). Direct vehicle ground test
and separate speed and acceleration reads recovered 20 linked words.
Retail shares speed across both products. The compiler still reloads
speed in the shared tail. Revisit that when aligning GRIND at +0x3318.
Single speed local and explicit shared tail trials ts2445/2447 lost
alignment. Delaying the grind reference alone did not help (ts2449).

Transitions matches 3229/6611 words, size 0x6740 in 0x674c. Linked
check still NONMATCH with 19370 code and 134 table bytes different.
399 C++ entries, zero retained, 388 exact and 392 meet D29. No gameplay
test. Next inspect grind probe basis stores and GRIND_HIT call sharing.

## December 26 - sinking states and crouch

active2426 reproduced trial2425. ts2421 uses the retail scalar Z
read for quicksand, vector Z for deathsand/lava, and byte tests on
the three sink conditions. Removed unused transitionSunk. +50 words,
DEATHSAND_SINK now starts at retail +0x2a48 (previously +0x2a4c).
active2435 reproduced trial2434. ts2433 direct crouch slide and
timeout checks, timer first on the fall path, +23 words with no
further target changes. Transitions 3209/6611 match, 3402 differ.
Both links verified all 154 targets in bounds, 48 groups, direct
calls and paths5 per-case checks, 592-byte frame, 26432 bytes.
report2435: 399 compiled, zero retained, 392 pass D29, 19450 code
and 135 table bytes differ. Strict NONMATCH. No gameplay test.
Next inspect grapple release through the collision check at +0x351c.

## December 26 - charge bounce and spherical walk distance

active2410 reproduced trial2409. Both transitionResetFps calls copy
the up vector for squaring inside the helper. The spherical distance
check uses the target directly. Net +2 linked words, 3136/6611 match,
3475 differ. lt2409 preserved 154 targets, 48 groups, direct calls,
paths5 per-case keys and counts, 592-byte frame, 26432 bytes.
report2410: 399 compiled, zero retained, 392 pass D29, 19707 code
and 136 table bytes differ. Strict NONMATCH, no gameplay test.
ts2398 interleaved velocity lengths lost matches. ts2412/13 arrival
flag plus direct flat target lost 95 words. Keep the second teleport
check after changing state. Next inspect +0x2948 onward.

## December 26 - wading and charge

active2383 and active2396 reproduced trials 2382 and 2394. ts2381
materializes the wade speed test and uses retail max.s, +33 words.
ts2393 variant 5 combines the charge-stop conditions and copies the
up vector for squaring only on that path, +16 words. tv2395 checked
the second change leaves all words from +0x252c onward identical.
Both links preserved 154 targets, 48 groups, direct calls and paths5
per-case keys/counts, 592-byte frame, 26432 bytes in 26444.
Transitions 3134/6611, 3477 differ. report2396: 399 compiled, zero
retained, 392 pass D29, 19711 code and 136 table bytes differ.
Strict NONMATCH, no gameplay test. ts2377/79 floor and grind exits
lost alignment. Next inspect charge bounce +0x252c onward before
walk-to-position. Keep Claude's root files separate.

## December 26 - jump attack landing animation

active2365 and active2371 reproduced trials 2364 and 2370. ts2363
restored the second descent comparison seen in retail and OpenRAC
00534D70.c. ts2369 reads offGood before converting PredictLand to
integer frames in retail v1. tv2372 asserted 107 consecutive words
exact from +0x18d8 to +0x1a84 exclusive. Net +51 words, 3085/6611,
3526 differ. Both links preserved all 154 targets, 48 groups, direct
calls, paths5 per-case keys and counts, 592-byte frame, 26432 bytes.
report2371: 399 compiled, zero retained, 392 pass D29, 19884 code
and 136 table bytes differ. Strict NONMATCH. No gameplay test.

ts2368 interpolation variants lost alignment. ts2375 moving ordinaryJump
ahead of grind cost 74 matches. Retail shares attackJump at +0x666c,
our +0x1e14 path absorbs a seven-word shift from the combo exit.
Next inspect +0x1f04..0x208c and CheckFloorOkAhead before moving exits.

## December 26 - mission players and IDLESURF

active2357 reproduced trial2355 from source. Bounded do/while over
g_Hero uses retail s1/v1. tv2356 verified the final bnel skips the
next player load at the end. IDLESURF tests the timer before stick
strength for SWIMSURF. Water-jump checks unchanged. 3034/6611 words
now match (+42), 3577 differ. lt2355: 26432 bytes, 592-byte frame,
only IDLESURF moved (+0x1664 to +0x1668, retail +0x166c), all 154
targets in bounds, 48 groups, direct calls preserved, no paths5
per-case differences. report2357: 399 compiled, 0 retained, 392 pass
D29, 20041 code and 136 table bytes differ. Strict NONMATCH.
No gameplay test. ts2358 loop pins and ts2360 swim condition variants
did not improve. Next examine JUMP_ATTACK starting at +0x18d8.

## December 26 - Transitions respawn readiness

active2346 reproduced trial2345 from live source. ts2344 made the
respawn button bit explicit after the GUI check and tests the wait
timer first, as at retail +0x14e4 and +0x1510. Seven more words
match, 2992/6611, 3619 different. lt2345 verified 26432 bytes,
592-byte frame, all 154 targets unchanged from active2329, 48 groups
in bounds, same direct calls and no paths5 per-case differences.
report2346: 399 compiled, zero retained, 392 pass D29, 20193 code
and 136 table bytes differ. Strict NONMATCH. No gameplay test.

ts2333..35 taunt button and shared exits lost alignment. ts2338..41
localPlayer changes tied on words. ts2347 bounded countdown variants
1..4 add two words. tv2348 shows IDLESURF starts two words early,
then one early after WATER_JUMP, aligned at SWIMSURF. Try combining
the mission player loop and water jump changes. Keep all ten player
reads in bounds and preserve the timer check unique to IDLESURF.

## December 26 - Transitions camera input order

active2329 reproduces trial2328 from live source. ts2326/27 camera,
unit, position order in walkCameraAllowsMovement recovered four
linked words without pins. Retail +0xa8c..0xab0 now matches.
lt2328: 2985/6611 words, 3626 differences, 26432 bytes in 26444,
592-byte frame, 154 targets unchanged from active2319, 48 groups
in bounds, same direct calls, no paths5 per-case differences.
report2329: 399 compiled, zero retained, 392 pass D29, 20224 code
and 136 table bytes differ. Strict NONMATCH. No gameplay test.

ts2323 duplicating the last attack jump changed shared exits across
the switch and shortened the function by 54 words. ts2325/2331
camera stores alone lost alignment. Next investigate the first taunt
input at +0xd78 (-1 word), third at +0xe38 (+1) and second camera
check at +0xec0 (+2). Preserve the check after JumpOrSnapJumpCheck.

## December 26 - Transitions idle jump

active2319 reproduced trial2318 from live source. ts2317 variant 4
folds jumpOk into the magnetic, previous-state and timer checks.
Retail reloads magnetic at +0x9a8 after JumpOrSnapJumpCheck fails.
Keep that reload. ts2315 variant 42 scored better but omitted it.
ts2313 separate taunt exits alone shifted later cases. Retail groups
the exits differently at +0x878, +0x8dc and +0x940. Next inspect
the taunt walk check around +0xb74..0xcd8.

lt2318: 2981/6611 matching words, 3630 differences, 26432 bytes,
592-byte frame. All 154 targets unchanged from active2308, 48 groups
in bounds, direct calls preserved, paths5 no per-case differences.
report2319: 399 compiled, zero retained, 392 pass D29, 20229 code
and 136 table bytes differ. Strict NONMATCH. No gameplay test.

## December 26 - Transitions opening

active2308 rebuilt from live HeroTransitions.cpp reproduces trial2307.
Moving the pMoby read before vecOne recovered four linked words and
seven bytes. Transitions 3635 -> 3631 differing words, 26432/26444
bytes, 592-byte frame. lt2307 verified changes confined to the slot,
all 154 table targets unchanged from active2248, 48 groups in bounds,
direct call counts preserved and no paths5 per-case key/count reports.
report2308: 399 compiled, 0 retained, 388 exact, 392 pass D29,
20232 differing code bytes, 136 table bytes, 18 tables. Strict NONMATCH.
No gameplay test. az2298 pz2 reorder tied. ts2302..05 connection/HUD
variants either shifted the switch or lost matches. ts2306 promoted
variant 1, ts2309 opening pins tied. Next compare +0x800..0xc00
in Transitions for local shifts. Keep the live vector initialization.

## December 26 - linked baseline audit

outside2266 identified 385 of the 391 game-root differences inside
20 functions. Six are at 0x4790a8..0x4790af just past MB_MayaFrameTrigger.
baseline2269 verified those eight bytes and 0x1579f0..0x157d54
(726 differences) unchanged across active2057, active2246 and active2248.
This compares private builds, not a fresh verification of Claude's tree.

EndGame still 923/949 linked. eg2260..2264, eg2268, eg2271 and eg2272
tested slot pointers, winner and roster helpers, register constraints,
header fields instead of array aliases, increments and controller pointer
scope. None improved the object score. Keep live source. Retail uses
s7 = &mpGameOverData at +0x140 and index stores at 40(v0), while the
compiler hoists the first count address and stores at 0(v0). The six
winner differences alone cannot recover the eight words needed.

Follow-up probes in build/guber-work: eg2273 direct nested roster access
lost three words, eg2276 byte indexing tied, eg2277 count-pointer
increment lost five, eg2278/79 count alias lost two to five. No changes
promoted. spot2280 shows 36 different words for GB_GetResurrectionSpot.
sp2281/83 rotation scheduling and sp2284 hero cursor changes tied or
lost. Retail +0x8fc negates sy in f3, +0x904 negates cz in f8.
Next investigate the controller loads at +0xbb8..0xc34 instead of
permuting the trig expressions again.

December 26 follow-up: spot2285 and sp2286..89 isolated both home
selection branches. Repeated net-player indexing, controller pointer,
team and shifted offset locals did not recover the high address loads.
spot2290/sp2291..93: typed mine rows and a separate alias did not
recover the copy of the high half at +0x3c8. RelativeZAngle ang2294
shows the first matrix schedule diverges at +0xe0. ang2295..96 tested
1024 transfer-helper combinations and 1024 store/packing variants.
ang2297 checked 155 individual register constraints. No single removal
preserved object words. Best remains 59 differences. No live changes
from these trials. Investigate the earlier pz2 multiply lifetime next.

## December 25 - all 399 functions compiled

Checkpoint 6133567 pushed to master at Troy's request. Read 99930f6
and D29/D30 after push. D29 supersedes the older byte-percentage
notes below. Use same-offset matching instruction words per retail
slot. Simple functions require exact. All 11 strict nonmatches are
larger than 0x100. Updated checker and added the 11 strict markers.
active2248 reproduced all active2246 LOADs. report2248: 388 exact,
four more meet 98%, seven below. Words to recover: GB_GameControllerEndGame
8, GB_GetResurrectionSpot 17, GB_UpdateGameController 28, RelativeZAngle
51, ResetHero 398, DoBehavior 1745, Transitions 3503. No gameplay test.
chk2256/2258: raw private LOAD diff 21492 (20239 Guber code, 136 table,
726 at 0x15xxxx, 391 at 0x43xxxx..0x4fxxxx). Both outside ranges
identical since active2057. Do not claim the full 726 checkpoint passed.
Confirmed all seven via DOCS/symbols/OPENRAC_FUNCTION_MAP.tsv. EndGame
maps to src/game/gameplay/match_finish.c. eg2250 nested indices shortened
the player loop, eg2252 winner pointers and eg2255 roster bases tied
or lost to live. Next target +0x310..380. Claude owns game root.

Troy requested a checkpoint commit before continuing. active2246
reproduced trial2245 from live HeroTransitions.cpp. Shared camera and
footstep helpers, direct failure exit on second walk check. Transitions
12272 -> 12260 differing bytes, 3640 -> 3635 words. Death group now
+0xfe0 and wait +0x1088. All table targets in bounds, same case groups,
paths5 reported no per-case missing or extra call keys. 592-byte frame,
26432 bytes in 26444. report2246: 399 compiled, zero retained, six
below 98%, 20239 code bytes and 136 table bytes differ. No runtime test.

active2230 reproduced trial2229 from live GameController.cpp, identical
LOADs to active2222. GB_GetResurrectionSpot home node now checks
BASE_DATA directly without a volatile team cast. sp2223 typed mine
arrays shifted the preceding loop. sp2225/2226 offset and team load
permutations lost at least one masked byte. sp2227 only node team cast
removal tied. Still 94 differing bytes / 3972, 15 more needed.
report2230: 399 compiled, zero retained, six below 98%, 20251 differing
code and 137 table bytes. No gameplay test. Hold commit until all pass.

active2222 reproduced trial2217 from live HeroBehavior.cpp. bp2216
removed seven register pins. DoBehavior 6160 -> 6155 differing bytes
of 18004, still 1835 words. Same table, call counts and 688-byte frame.
report2222: 20251 differing code bytes, 137 differing table bytes,
399 compiled, none retained, six below 98%. No gameplay test.
Reject trial2213 (grind lift + slope gravity), two bytes worse after
link and slot 120 moved. bs2208/2210 direct bits with local gravity
overshot by two words or shifted later cases. No commit until all pass.

active2206 reproduced trial2205 from live HeroBehavior.cpp. bs2204
variant 104 uses the scaled vector directly for the charge collision
center. DoBehavior 6172 -> 6160 differing bytes / 18004, 1837 -> 1835
words. Same call target counts, unchanged switch table and 688-byte
frame. report2206 has 20256 differing code bytes, 137 table bytes,
399 compiled, none retained, six below 98%. No gameplay test.
ts2196/2198/2200 HUD and network variants did not beat Transitions.
bh2202 maps the call offsets before this change. Inspect +0x22c8 next.

active2187 still current. Isolated af2188 showed no RelativeZAngle
change with vf0-vf6 or -fno-gcse. tf2189 Transitions baseline 14638
matching object bytes, vf0-vf6 11531, fast math 4373, both 4345.
No project flag changes. ts2190 idle, ts2193 respawn loop and ts2195
network presence variants did not improve. The explicit connection
test costs at least four words, shifting the switch. Before retrying,
look for compensating reductions in the health HUD checks before it.

active2187 reproduced trial2182 from live Hero.cpp. rp2181 removes 13
register pins. rv2186 confirms only 17 stack offsets changed, matching
stores and loads under the same six-slot permutation at sp+288..308.
ResetHero 1268 -> 1267 differing bytes / 4104, 417 -> 418 differing
words. rh2185 final ray variants did not improve. report2187 has 20268
differing code bytes and 137 table bytes, six below 98%, 399 compiled,
zero retained. No gameplay test. No commit until all pass.

active2172 reproduced trial2169 from live Hero.cpp. rh2167 variant 7
uses an indexed six-gadget snapshot before the virtual reset. Changes
confined to +0x08..0x84. ResetHero 1300 -> 1268 differing bytes / 4104,
423 -> 417 words. rh2171 applying the same loop to the second snapshot
lost five matching bytes. rh2174 scratch declaration reorder did not
improve. report2172: 20269 differing code bytes, 137 differing table
bytes, 399 compiled, zero retained, six below 98%. No gameplay test.

active2163 reproduced trial2162 from live GameController.cpp. gc2159-61
removed nine register pins. Only +0x67c and +0x680 changed, both now
retail. GB_UpdateGameController 114 -> 112 differing bytes / 4192
(97.328%, 29 more needed), 50 -> 48 words. All 44 calls unchanged.
report2163: 20301 code bytes differing, 137 table bytes across 18,
399 compiled, zero retained, six below 98%. gc2148-57 score pointers,
presence helpers, elimination constants and split tests did not improve.
No gameplay test. Hold commit until all pass.

active2146 reproduced trial2145 from live GameController.cpp. gc2144
variant 33 separates the empty client test and checks the loaded hero
in the score condition. GB_UpdateGameController 130 -> 114 differing
bytes / 4192 (97.281%, 31 more needed), 55 -> 50 words. Same 44 calls,
all other loaded bytes unchanged. report2146: 20303 differing code
bytes, 137 table bytes, six below 98%, zero retained. No gameplay test.
sp2138-2142 direct mine table, hero cursor and home point scans did
not beat live. OpenRAC identifies Paths + 0x3f8 as ten 64-short mine
lists at 0x26fa38. Direct symbol hoisted the load to +0x2a8, shifting
the player loop. No symbol changes.

active2137 reproduced trial2136 from live GameController.cpp. gc2133
variant 67 reloads the team flag for each score check. The player test
only runs when team is -1. Unpinned version identical to trial2135.
GB_UpdateGameController 142 -> 130 differing bytes / 4192 (96.899%,
47 more needed), 58 -> 55 words. All 44 calls unchanged vs active2127,
all other loaded bytes unchanged. report2137 has 20319 code and 137
table bytes differing, 399 compiled, zero retained, six below 98%.
gc2130 elimination constants alone did not improve. No gameplay test.

active2127.elf reproduced trial2126 from live GameController.cpp. gc2125
variant 25: direct assignments in the lobby branches, ordinary second
pad loop. GB_UpdateGameController 267 -> 142 differing bytes / 4192
(96.613%, needs 59), 96 -> 58 words. 44 retail call targets in order,
all LOADs outside slot unchanged. report2127: 20331 code bytes differ,
137 table bytes across 18 tables, 399 compiled, zero retained, six below
98%. No gameplay test. gc2128 teams flag variants did not improve.

Read-only reference OpenRAC/rac4-decomp edeadfc0 (see Claude's
AGENT_NOTES.md beside clone). Under src/game, gameplay/match_update.c
helped identify direct screen assignments. Skip its artificial loop
alignment and dead loads. Other mappings: gameplay/hero_get_spawn_point.c
(GB_GetResurrectionSpot), hero/hero_get_heading.c (RelativeZAngle),
00511608.c (ResetHero), hero/hero_move_by_state.c (DoBehavior),
00534D70.c (Transitions). Check their file-specific flags before assuming
these C layouts match project C++ codegen. Do not run external scripts.

active2122 reproduced trial2120 from live GameController.cpp. gc2118
variant 38 with a per-slot stopPadWave helper. Both loops reread the
local hero count. The first compares against the last slot, the second
advances the local index at lookup. GB_UpdateGameController still 4192
bytes, 348 -> 267 differing bytes (93.631%, 184 more needed), 119 -> 96
words. All 44 calls keep retail targets in order, offsets changed.
Outside slot PT_LOAD identical to active2082. report2122: 20456 differing
code bytes, 137 table bytes across 18, 399 compiled, zero retained,
six below 98%. Next focus +0x1a8 lobby selection through +0x240.
No gameplay test. No commit until all meet target.

check2097 ran live TESTS/check_guber.py against active2082. New JSON
fields byte_match_percent and bytes_needed_for_98 cover compiled slots,
functions_below_98_percent lists six. Verified independent integer
thresholds and all old report fields unchanged. Exact NONMATCH retained.
Use the live checker path for these fields in private builds.
RelativeZAngle ab2087-2096 archived, ordered transfer, prologue, store
and float binding scans did not improve 216 object bytes (207 linked).

active2082.elf / report2082: live GameController.cpp reproduced trial2081,
all PT_LOAD data identical to active2057, including the 18 checked tables.
GB_GetResurrectionSpot simplified resurrectionPts and DM_DATA access
(removed pins $21 and $2). Keep the absent pin at +194 source lines,
removing it with $21 changes code. sp2077 global pointer variants and
sp2083 final probe setup tied or lost. Still 94/3972 differing bytes.
No runtime test. No commit until all functions meet the revised target.

Troy replaced the five-word limit with per-function retail byte matching.
Use the whole original slot, compare without rounding, require >=98% for
difficult functions and aim for exact on simple functions. Keep logic,
slot and table checks. Commit and push Guber only once accepted, then stop.
Goal tool stores the older wording and only allows status changes.

active2057 / report2057, pct2066: 388 exact, 5 more >=98%, 6 below.
Remaining differing bytes / slot and minimum bytes to recover:
GB_GetResurrectionSpot 94/3972 (15), GB_UpdateGameController 348/4192 (265),
RelativeZAngle 207/1664 (174), ResetHero 1300/4104 (1218),
DoBehavior 6172/18004 (5812), Transitions 12272/26444 (11744).
ts2060 jump conditions and ts2064 moving attackJump did not improve
Transitions. sp2068 rescored compatible saved spot candidates by byte,
none beat live (88 masked vs 94 linked). No source change or gameplay test.

sp2069 compared active2057 to retail. sp2070 home team loads, sp2071
fallback hero pointers, sp2073 Paths + 0x3f8 address expressions, sp2074
trig ordering and sp2075 smart-spawn cursors all tied or lost to 88 masked
bytes. No candidate promoted. Next investigate how the compiler splits
global addresses across the blocks at +0x19c, +0x1f8 and +0x298.

active2057.elf reproduces trial2056 from live HeroTransitions.cpp.
Transitions 3642 -> 3640. ts2054 uses a local slide exit for idle
and a single taunt state change after the ordered button checks.
Same loaded bytes as trial2050 and trial2053. Same 592-byte frame,
26432 bytes, direct call counts and all 154 table entries unchanged
from active2019. paths5 ran. report2057 has 399 compiled, zero retained,
20537 differing code bytes and 137 table bytes across 18 tables.
Nine above five. No gameplay test. Use fixed2042 scan settings.

Transitions scan correction. Use the header before the main guard in
build/guber-work/ts2046.py for new experiments. cmp2038 isolated the
16-byte frame discrepancy to include paths for scratch sources. Use
only the private dl/code/include and dl/code/game/guber directories.
Mask all 26 address bits in R_MIPS_26. ts2046 verifies two baseline
copies against the private object outside relocation bits. Baseline
2972 masked matches, 592-byte frame, 2969 actual linked matches.
ts2042 now correctly scores trial2029 three words worse. ts2043/2045
collision and path loop reruns tied. active2019 still current.

restore2031 verified all LOADs against active2019. ts2020/2023
collision vector scheduling and direction reuse did not improve
alignment. stack2027 found nine aligned saves/restores at sp+464
instead of sp+496. ts2028 #9 isolated the first jump magnitude
and gained seven masked matches, but trial2029 lost three linked
words and grew the frame from 592 to 608. ts2030 scratch reuse
did not preserve those gains. No candidate promoted.

active2019.elf reproduces trial2016 from live HeroTransitions.cpp.
Transitions 3643 -> 3642. ts2015 #6 uses vecAdd3Free and vecLoadFree
for the collision test. tr2018 confirms only +0x4d64..0x4d70 changed.
Same 26432 bytes, direct call counts and switch table. Trial2017
tied but required a pin. report2019 has 399 compiled, zero retained,
20543 differing code bytes, 137 table bytes across 18 tables. Nine
above five. No gameplay test.

active2013.elf reproduces trial2012 from live Hero.cpp. Removed the
first high0 register pin in RelativeZAngle. All LOADs identical to
active2002. ang2009 tested 155 individual bindings, only high0 could
be removed unchanged. ang2011 found no further single removal.
ang2003-2008 tested ordered trig transfers, row stores, accumulator
helpers, cy timing and prologue scheduling. Best 59 differing words.
report2013 still has nine over five, 20545 differing code bytes and
137 table bytes. No gameplay test.

active2002.elf reproduces trial2001 from live Hero.cpp. RelativeZAngle
63 -> 61 -> 60 -> 59. trial1989 removed the sz cast at +0x590/594.
trial1997 simplified angles to a plain array (+0x10c/114). trial2001
limits volatile row writes to rows 3, 1 and 2 in the first block.
Only the three independent stores at +0x1a8/1b0/1b8 moved in that
step. All three trials kept the instruction multiset, 1664 bytes,
all three calls at retail offsets and all other loaded bytes.
report2002 checks 399 functions, zero retained, 20545 differing code
bytes, 137 table bytes across 18 tables. Nine above five. No gameplay
test. Hold commit and push until the threshold is met.

Controller active1966 unchanged. gc1979 shows two alignment gaps at
+0xbc and +0x11c. Code realigns by +0x1c4. gc1986 combining early
lobby selection with timer load and counter variants did not improve
the first 66 differences. gc1977 elimination constants tied, gc1981
and gc1983 Juggernaut loop exits usually shortened by two or four
words and lost alignment. No trial beat 118 masked object differences
(119 linked). No candidate promoted.

restore1974 re-linked live GameController.cpp and verified every LOAD
against active1966. eg1968 count pointers tied. eg1969/1970 using
header byte offsets got the +40 index store but removed a base load
at +0x274, shifting calls and leaving s7 on the count field. eg1972
and eg1973 combining count pointers or a count alias with offsets
did not recover alignment. Keep the typed array accesses. No promotion.

active1966.elf reproduces trial1964 from live GameController.cpp.
GB_GameControllerEndGame 28 -> 26. Removed the a2 index pin, retained
the halfword byte offset and used typed playerDeaths indexing. Only
+0x994 and +0x99c changed in LOADs, both now exact. Same 3796 bytes,
all 15 calls match at retail offsets. Direct i indexing lost both
matches and a separate deathIndex local overflowed by four bytes.
eg1956 team base variants tied. report1966 has 399 compiled, zero
retained, 20559 differing code bytes and 137 differing table bytes
across 18 tables. Nine above five. No gameplay test.

active1953.elf reproduces trial1952 from live GameController.cpp.
GB_GameControllerEndGame 42 -> 28 words. eg1948 #20 reads winningPlayer
and winningTeam before storing them in retail order for cases 2..9.
eg1951 without the v1 pin lost one object match. eg1950 checked loads
at 0x354644 and -4 from that address, stores at +32 and +28. Calls
at +0xe0c and +0xe24 now align. All 15 call words and offsets match
retail. Same 3796 bytes and no outside LOAD changes. report1953 shows
399 compiled, zero retained, 20561 differing code bytes, 137 differing
table bytes across 18 tables. Nine above five. No gameplay test.
Swing sw1944 narrowing trig stores and sw1945 cable speed pins tied.

active1941.elf reproduces trial1940 from live GameController.cpp.
GB_GetResurrectionSpot 38 -> 36. sp1939 variant 3 limits volatile
rotation writes to x and y. Only +0x94c and +0x950 changed in LOADs,
both now retail. Same 3972 bytes, 16 calls at identical offsets.
sp1942/1943 narrowing trig stores and moving the negation tied.
report1941 checks 399 functions, zero retained, 20604 differing code
bytes and 137 table bytes across 18 tables. Nine above five.
No gameplay test. Hold commit and push until all meet the threshold.

active1926 unchanged. bh1927 shows retail sets a0/a1 separately in
both BOLT_CRANK paths and shares the final speed multiply. SN GCC
does the reverse. bs1928-1934 tested argument registers, constants,
duplicate calls, speed products and the adjacent NPC zero store.
Separate calls overflow by at least eight words. Moving the multiply
into each caller disrupts earlier cases even at the same total size.
Keep the shared call. No trial improved on 2489 object matches.

active1926.elf reproduces trial1925 from live HeroBehavior.cpp.
DoBehavior 1838 -> 1837 differing words. bs1924 #1 compares saved
subState first at +0x45fc. Same 18004 bytes, calls and switch table.
report1926 checks 399 functions, zero retained, 20612 differing code
bytes and 137 table bytes across 18 tables. Nine above five. No
gameplay test. bs1915/1917/1922 skydive constants, bs1919 shared
height and bs1921 quicksand vector stores did not improve. Next
inspect the BOLT_CRANK turn arguments at +0x456c through +0x45e8.

ResetHero active1890. rv1903 found only +0x5c0 and +0x680 windows
gain more than three matches per 24 words by shifting. The +0x5b4
D_220C10 load still expands to two instructions. rh1906/1910 idle
timing store qualifiers and shared constants tied, rh1911 position
store helpers lost four or more. rh1908/1909 camera and physics
registers and assignment ordering did not improve the tail. Keep
the plain initialPos copy. No live source changes.

active1890 still current. gad1896 rechecked HandleGadgetSwitching's
18 words. gNew1898 varying zero-index gadget accesses tied. gNew1899
carrying slotOffset through the hacker checks changed at least 453
words. gNew1901 mode, attack and destination registers tied. gNew1902
separate pointers for the two zero stores gave at least 19. Keep
the direct stores. No candidate promoted.

active1890 unchanged. Swing sw1891 tested nonvolatile vector arithmetic
and stores with earlier speed addresses. Best still seven. sw1892
moving nz after cy gave 20 or more differences, sw1893 grouping the
row sums gave at least 13 and sw1894 freeing the normal load gave at
least 12. The sched2 dump shows normal load 806 waits on all six trig
stores while yy add 769 is already ready. Avoid repeating these scans.

active1890.elf reproduces trial1889 from live HeroTransitions.cpp.
Transitions 3644 -> 3643 words. ts1887 variant 29 puts the first
four angles first, copies the zero vector directly and reloads the
stored direction and probe. Same 26432 bytes. paths5 ran, direct call
counts match retail, all 154 table entries unchanged from active1862.
report1890 has 20614 differing code bytes, 137 table bytes, nine over
five. ts1884 loop pins alone disrupted alignment. ts1885 variant 1
needed a compensating reload in the rotation loop. No gameplay test.

Transitions active1862. tr1876 bounce flag and length spills lost
alignment. tr1879 local glove jump changed the whole allocation.
tr1880 variant 1 (Pad_MappedPad then goto ordinaryJump) gained one
object match but exceeded the slot by one word. No promotion.
tr1882 isolates three extra saved FP registers. Only +0x3b74..3c78
uses f24/f25 and f23 also appears at +0x4b94/4bf8. Inspect the
path loop and random rotation constants together before retrying
the tail. Retail saves f20..22 only.

active1862 remains the verified build. Swing sw1867, sw1870 and sw1871
varied the speed pointer, radial loads and vector stores. Moving gain
past the store displaced the next pair. sw1873 moved the normal load,
max and yy sum independently. Best remained seven. No candidate promoted.

active1862 still current. Swing sw1865 tried 512 separate sum,
normal load and register variants. Best tied seven. sw1866 moved
cy before nz, varying multiplication and trig store order. It fixed
+0x288 but missed +0x28c and lost at least 18 other matches overall.
Next examine radial speed address and damp load order at +0x990/994
using the sw1864 variants that already align +0x988/98c.

active1862.elf reproduces trial1861. Swing 9 -> 7 words via sw1860
variant 257, using a separate cx * cy local after the row store.
Only +0x2cc and +0x2dc changed in all LOADs, both now exact. Same
3056-byte slot. report1862.json shows 20627 code bytes and 137 table
bytes differ, nine over five. sw1864 moves the last pair from
+0x988/98c to +0x990/994 at best. Next target +0x288/28c or
+0x2b8/2c0/2c4. ls1861 is the isolated link template.

active1842 remains current. bh1843/44 found seven skydive twist
register differences and four reordered cap loads. bs1845/46 tied.
bh1847 shows glide through +0x438c differs only in three stack
offsets. bs1851/53/54 sink and crank variants lost matches. trial1855
camera temporary gained three bytes but no words, rejected. restore1856
verified the private ELF against active1842. End of DoBehavior pass.
Next revisit DoBehavior_Swing, nine words, see sw1196.

active1842.elf reproduces trial1838. bs1837 #33 scales spherical
bounce with behaviorScaleTaper and retains horizontal motion across
the ground test. bh1839 confirms both vertical stores. DoBehavior
1842 -> 1838 words, same slot, frame, calls and table. report1842.json
shows 20633 code bytes and 137 table bytes differ, nine over five.
trial1840 tied on words but lost 17 bytes. FastAddRots still two
words late. Next inspect skydive from +0x3ee0.

active1832.elf reproduces trial1830. bs1828 #82 saves unit for both
ledge scales and reuses delta for travel. bh1831 confirms cross
product order and both UpdateLedge calls at +0x3bdc and +0x3bf4.
DoBehavior 1846 -> 1842 words, same slot, frame, calls and table.
report1832.json shows 20663 code bytes and 137 table bytes differ,
nine over five. bs1829 pins did worse. Next inspect jump bounce
from +0x3c98 onward.

active1825.elf reproduces trial1823. bs1822 #2 loads position first
and orders the ledge speed adjuster read. bh1824 shows five differing
words from +0x3a4c through +0x3a7c. DoBehavior 1853 -> 1846 words,
same frame, slot, calls and table. report1825.json shows 20664 code
bytes and 137 table bytes differ, nine over five. Next inspect ledge
traversal +0x3b20 through UpdateLedge.

active1816.elf reproduces trial1813. bs1812 #80 adds behaviorCable
for vehicle pull. bh1814 confirms the zero branch copies radial then
clears XYZ, retaining W as in retail bh1810. DoBehavior 1855 -> 1853
words, same slot, frame, call counts and table. report1816.json shows
20679 code bytes and 137 table bytes differ, nine over five. bs1815
distance variants tied. Next inspect throw attack after +0x375c.

active1808.elf reproduces trial1805. bs1804 #83 uses behaviorGrindVector
for the grapple offset and behaviorScaleTaper for pull with speed in
vf2. bh1806 confirms the zero and nonzero paths join at +0x3478.
DoBehavior 1859 -> 1855 words, same frame, slot, call counts and table.
report1808.json shows 20680 code bytes and 137 table bytes differ,
nine over five. bs1807 register variants tied. Next check grapple
gravity and vehicle pull from +0x3490.

active1800.elf reproduces trial1798. bs1797 #18 accesses straightenOut
and timeToTarget through h->grapple and names the FastAddRots result
before DeltAng. bh1799 confirms both DeltAng calls align and only nine
words differ from +0x32a0 through +0x33a4. DoBehavior 1892 -> 1859
words, same frame, slot, call counts and table. report1800.json shows
20699 code bytes and 137 table bytes differ, nine over five. bs1801
angle variants tied. Next inspect grapple motion starting at +0x33a8.

active1793.elf reproduces trial1791. bs1790 #18 pins grapple pull
gain to f12 and orders the speed adjuster read. bh1792 confirms
+0x3158 through +0x3204 exact. DoBehavior 1914 -> 1892 words, same
frame, slot, call counts and table. report1793.json shows 20819 code
bytes and 137 table bytes differ, nine over five. bs1788 grapple
setup and bs1795 timer variants did not improve. Next inspect the
straightenOut paths around +0x32bc through +0x3390.

active1785.elf reproduces trial1783. bs1782 #63 uses vecStoreZero for
pullshot motion and reads turnSpeed before setting turnLimit. bh1784
confirms aligned calls from ThrustModeAccel through FastArcTan and
the shared turn arguments. DoBehavior 1961 -> 1914 words, same frame,
slot, call counts and table. report1785.json shows 20905 code bytes
and 137 table bytes differ, nine over five. bs1786 paired grapple
zero store overflowed or regressed. Next inspect +0x3000 grapple pull.

active1779.elf reproduces trial1777. bs1776 #0 scales the flat
teleport step with behaviorScaleTaper, stores the translated offset
and adds 0.2f via its bits. bh1778 confirms step spill on both paths,
both collision calls and Warp aligned. DoBehavior 1964 -> 1961 words,
same frame, slot, call counts and table. report1779.json shows 21087
code bytes and 137 table bytes differ, nine over five. Next inspect
pullshot ApplyTaper at +0x2de8, one word late.

active1771.elf reproduces trial1769. bs1768 #8 uses s2 for ZeroVec
in the walk collision loop and loads skid vectors in retail order
with dot in vf3 and zero in f1. DoBehavior 1970 -> 1964 words, same
frame, slot, calls and table. report1771.json shows 21105 code bytes
and 137 table bytes differ, nine over five. bh1770 shows the zero
load and multiply swapped and dot store early. Next check teleport
at +0x2b14, where the calls realign after the skid gravity branch.

active1737 still current. bh1751 shows the hit block matches from
+0x25bc to +0x2640. bs1752 sharing motion in ScaleRelativeXY and
AddGravity cut three words. bh1755 confirms separate walk speed
table addresses before and after FastArcTan. bs1756 branch-local
speed pointers and selection by value cut two words. bs1757/1758
restored size but lost matches. Next inspect +0x28e0 onward.

active1737 remains current. Reject trial1746 despite nine more matches.
bh1747 shows the normal fall branch reaches +0x4188 without loading
50.f in f2. Never move the pinned cap before RelativeZComponent.
bs1748 using ordinary speed locals tied, bs1749 unpinning cap lost
alignment. bs1740/1742 direct 0.6f bits cut four words before the
shared gravity tail, but later cases shifted. bh1744 confirms calls
realign at +0x25b4. Next inspect hit reaction +0x25a8 through +0x26a0.
restore1750 rebuilt private HeroBehavior.cpp and verified active1737.

active1737.elf reproduces trial1735. bs1734 #3 delays storing corrected
position until the rail test and copies grind attack XYZ into zeroed
momentum. bh1736 confirms full-width zero and vmove.xyz before a3.
Avoid trial1732 which only guarantees low bits zero and trial1728
which references discarded rodata. DoBehavior 1996 -> 1970 words,
same slot, frame, call counts and table. report1737.json shows 21112
code bytes and 137 table bytes differ, nine over five. Next inspect
the 0.6f collision origin calculation and slope slide at +0x229c.

active1720.elf reproduces trial1718. bs1712 #44 orders gain, limit
and damping before AccelDelt (active1715). bs1717 #1 reuses
behaviorScaleTaper for rail correction with source vf4 at +0x2118.
DoBehavior 2001 -> 1999 -> 1996 words, unchanged slot, frame, call
counts and table. report1720.json shows 21207 code bytes and 137
table bytes differ, nine over five. bh1719 shows an extra transfer
to vf3 after scaling. Next inspect +0x216c through +0x22c8.

active1700 remains current. bs1701 transfer order and helper variants
tied. bh1702 maps 128-word windows. bh1703 finds Turn one word early
at +0x1a20 and JumpThrustGrav one late at +0x1cd8. bs1705 compensating
for a volatile turn store with fewer copies lost five matches. bs1706
timer variants tied. trial1707 (bs1704 #84 simplified) gained two
bytes but zero words and inserted a branch delay nop, so was rejected.
Next inspect +0x2000 through +0x2200 where bh1702 shows a two-word
shift. Rebuild private HeroBehavior.cpp from live before other files.

active1700.elf reproduces trial1697. bs1696 variant 12 introduces
behaviorScaleTaper with vector magnitude, vf1 squared length and v0
validity test. DoBehavior 2004 -> 2001 words, same frame, slot, call
counts and table. report1700.json shows 21224 code bytes and 137 table
bytes differ, nine over five. bh1698 shows qmtc2 still late at +0x294.
bs1699 passing integer bits regressed. Next check vecFromFloatStrict
and vecFromFloatFree with the vector magnitude argument.

active1694.elf reproduces trial1693. DoBehavior 2006 -> 2004 words.
bs1691 variant 33 with a shared behaviorScale copyInput option loads
taper into vf5 at +0x270 and copies it for the square. Frame, slot,
call counts and table unchanged. report1694.json shows 21235 code
bytes and 137 table bytes differ, nine over five. bs1684 ledge, skid
and teleport helpers overflowed. Grind hit helper shrank frame to 640.
Next compare the scalar speed to VU transfer at +0x27c through +0x2ac.

bh1678 maps stack references for active1677. The first bubble position
is at 160 vs retail 112, charge center at 224 vs 160 and grind position
at 272 vs 192. The 80-byte gap persists through +0x327c. bs1679 grind
velocity variants, bs1680 moving local declarations to function scope
and bs1682 speed threshold variants tied at best. bs1683 expanding
planarLengthFromSquares at the call site shrank the frame to 656 vs
688 and lost hundreds of matches. Keep the helper. Check whether
moving late locals into inline helpers shifts the early stack offsets.

active1677.elf reproduces trial1676. bs1675 variant 0 reverses the
grind sound owner equality operands at +0xf44. DoBehavior 2007 -> 2006
words, unchanged size, frame, call counts and table. report1677.json
shows 21243 code bytes and 137 table bytes differ, nine over five.
bs1668 lean register and ordering variants tied. Next investigate
grind vector setup at +0x101c and stack offsets 272 vs 192.

active1666.elf reproduces trial1664. bs1663 variant 0 assigns and
passes impact.v directly. bh1665 confirms the scaled vector reaches
CollDamageMobyDirect via t0. DoBehavior 2009 -> 2007 words, same
frame, slot, call counts and table. report1666.json shows 21245 code
bytes and 137 table bytes differ, nine over five. bs1662 loop counter
and bs1663 lean ordering did not improve further. Next inspect the
lean constants and stores from +0xdc4.

active1659.elf reproduces trial1657. bs1652 variant 13 shares a
50-frame duration between the comparison and float division and
orders turn.ideal with volatile. bh1658 shows only two stack offsets
differ from +0x9e0 through +0xc2c. DoBehavior 2020 -> 2009 words,
same frame, slot, call counts and table. report1659.json shows 21261
code bytes and 137 table bytes differ, nine over five. bs1655 used
variant(18), which lost five words vs variant(21). Next check charge
collision +0xca4 with current live source.

active1650.elf reproduces trial1648. bs1647 variant 1 orders charge
thrust.ideal store with volatile. bh1649 confirms +0x9e0 through +0xae0
exact. DoBehavior 2030 -> 2020 words, same frame, slot, call counts and
table. report1650.json shows 21305 code bytes and 137 table bytes
differ, nine over five. bs1638-40 shared Z and bs1643/45 teleport
and glove tests lost matches or tied. Continue at charge +0xae4.

active1637.elf reproduces trial1635. bs1634 variant 4 orders the
buoyancy clamp store with volatile. bh1636 shows +0x418 through
+0x4a8 exact. DoBehavior 2049 -> 2030 words, same frame, slot,
call counts and table. report1637.json shows 21345 code bytes and 137
table bytes differ, nine over five. bs1628-32 bubble transforms lost
matches. Coordinate +0x4ac with shared Z transfer at +0x44b0.

active1626.elf reproduces trial1624. bs1623 variant 17 puts underwater
scaled motion in retail vf4. bh1625 verifies both stores and zero path.
DoBehavior 2051 -> 2049, same frame, slot, call counts and table.
report1626.json shows 21410 code bytes and 137 table bytes differ,
nine over five. bs1614-19 deathSink variants lost alignment or tied.
bh1620 scans 128-word windows, no large uniform shift. Next inspect
the bubble transform at +0x2f8.

active1612.elf reproduces trial1610. bs1609 variant 8 calculates the
quicksand depth threshold first and uses vecLoad for the Z update.
DoBehavior 2054 -> 2051 words, same frame, slot, calls and table.
report1612.json shows 21416 code bytes and 137 table bytes differ,
nine over five. bs1605 caching Z shifted earlier code. Continue with
deathSink at +0x44c0 and shared gravity.

active1602.elf reproduces trial1600. bs1599 variant 0 orders the
skydive ideal writes with volatile and reverses chained gain and
damp assignments. bh1601 shows only seven f8/f9 differences from
+0x3ee0 to +0x4174. DoBehavior 2090 -> 2054 words, same frame, slot,
call counts and table. report1602.json shows 21432 code bytes and 137
table bytes differ, nine over five. Continue at GLIDE +0x41bc.

active1594.elf reproduces trial1591. bs1590 variant 56 loads the
negative unit as bits for spherical bounce and adjusts the flat
bounce angle and Z transfers. bh1592 shows AddGravity and ScaleRelativeZ
aligned, FastAddRots still two words late. DoBehavior 2102 -> 2090,
same frame, slot, call counts and table. report1594.json shows 21552
code bytes and 137 table bytes differ, nine over five. Continue at
SKYDIVE +0x3ee0.

active1586.elf reproduces trial1584. bs1583 variant 8 copies facing
before the branch, keeps side in retail vf4 and calculates travel
before storing motion. bh1585 checks the two cross products, both
UpdateLedge calls still one word late. DoBehavior 2109 -> 2102 words,
same frame, slot, calls and table. report1586.json shows 21585 code
bytes and 137 table bytes differ, nine over five. Next JUMP_BOUNCE
at +0x3c98.

active1579.elf reproduces trial1577. bs1573 variant 72 uses vecFromBits
and vecStoreZero in ledge traversal. DoBehavior 2116 -> 2109 words,
same frame, slot, call counts and table. bh1578 confirms throw still
exact, ledge Turn calls now +1 and -1 word. report1579.json shows
21618 code bytes and 137 table bytes differ, nine over five. bs1575/76
tied on words. Next inspect traversal cross product at +0x3b24.

active1572.elf reproduces trial1570. bs1566 variant 1 pins canAim to
retail $3. bh1571 shows +0x3600 through +0x3930 exact. DoBehavior
2123 -> 2116 words, same frame, slot, calls and table. report1572.json
shows 21652 code bytes and 137 table bytes differ, nine over five.
bs1569 ledge changes alone tied. Check gravity at +0x3934 and ledge
at +0x3988 together to align the Turn call at +0x3a08.

active1564.elf reproduces trial1562. bs1561 variant 20 reads position
and vehicle pointer before storing grapple motion. DoBehavior 2124
-> 2123 words, same frame, slot, calls and table. report1564.json shows
21659 code bytes and 137 table bytes differ, nine over five. bh1563
shows only +0x36b0 differs from +0x3600 to +0x375c. Continue at +0x3760.

active1556.elf reproduces trial1552. bs1551 variant 0 keeps the
grapple offset in dest.v and uses s64 gravityBits. bh1553 checks
the zero and nonzero pull branches. Variant 2 gained only one more
word for two extra pins, so kept native C++. DoBehavior 2144 -> 2124,
same frame, slot, calls and table. report1556.json shows 21661 code
bytes and 137 table bytes differ, nine over five. Next check the
vehicle grapple at +0x34d0.

active1544.elf reproduces trial1543. bs1542 variant 12 addresses
grapple fields directly for SolveQuad and its result. DoBehavior
2147 -> 2144 linked words, same frame, slot, calls and table.
report1544.json shows 21746 code bytes and 137 table bytes differ,
nine over five. bs1535/36 shared turn changes and bs1540 paired
zero store lost matches. Next inspect grapple offset after +0x33a4.

active1532.elf reproduces trial1530. bs1527 variant 64 passes (s64)0
to vecFromBits for teleport Z. bh1531 confirms both collision calls and
Warp at retail offsets. DoBehavior 2154 -> 2147 linked words, same
frame, slot, calls and table. report1532.json shows 21755 code bytes
and 137 table bytes differ, nine over five. bs1529 pullshot zero
store alone shifted later code. Inspect shared turn paths at +0x2e8c.

active1525.elf reproduces trial1521. bs1520 variant 49 uses vecStoreZero
on skid taper and f12/f0 for shared gravity. bh1522/23 check the four
paths to AddGravity. DoBehavior 2156 -> 2154 linked words, same frame,
slot, calls and table. report1525.json shows 21781 code bytes and 137
table bytes differ, nine over five. bs1515 duplicating stickStrength
lost words. Next inspect IDLE_TO_POS from +0x2b10.

active1513.elf reproduces trial1512. bs1511 variant 0 loads pos first
in WALK_TO_POS. DoBehavior 2158 -> 2156 words, same frame, slot, call
counts and table. report1513.json shows 21782 code bytes and 137 table
bytes differ, nine over five. bs1508 explicit hit motion pointer
shifted later calls. bs1510 splitting the speed selection into two
identical branches lost ten words. Continue at +0x2818.

active1506.elf reproduces trial1502. bs1500 variant 32 pins fallMotion
to retail s0. bh1503/1504 verify s0 points to Hero+304 on all three
paths to limitFallSpeed. GCC still shares the RelativeZComponent call
at +0x2590. DoBehavior 2161 -> 2158 words, same frame, slot, call counts
and table. report1506.json shows 21788 code bytes and 137 table bytes
differ, nine over five. Continue at +0x25a8 (get hit).

active1497.elf reproduces trial1494. bs1493 variant 0 computes swing
fall target before copying rot and pins speed to retail f22. bh1496
confirms +0x23c0 through +0x243c exact including rotation copy and both
AccelDeltAng calls. DoBehavior 2172 -> 2161 words, same frame, slot,
call counts and table. report1497.json shows 21792 code bytes and 137
table bytes differ, nine over five. Next inspect +0x2494 AddGravity.

active1490.elf reproduces trial1487. bs1485 variant 2 removes the $3
pin on below and uses the s64 conversion for the rail height. One
byte closer, DoBehavior still 2172 words. Same frame, slot, calls and
table. report1490.json shows 21819 code bytes and 137 table bytes
differ, nine over five. bs1483 direct 0.6f bits shortened the attack
too much. bs1489 slide variants tied. Next inspect swing fall +0x2348.

active1479.elf reproduces trial1478. bs1477 variant 0 reads userSpeed
before clamping, stores motion before speed and uses behaviorStoredLength
for the rail correction distance. DoBehavior 2177 -> 2172 words, same
frame, slot, call counts and table. report1479.json shows 21820 code
bytes and 137 table bytes differ, nine over five. Continue after
AccelDelt at +0x20c0.

active1473.elf reproduces trial1471. DoBehavior 2227 -> 2177 words.
bs1470 variant 4 groups the speed multipliers before applying slope
on both paths and pins the comparison zero to retail f12. bh1472
confirms +0x1e54 through +0x1f64 exact. Same frame, slot, call counts
and table. report1473.json shows 21837 code bytes and 137 table bytes
differ, nine over five. bs1463-67 retained existing motion helper
to avoid duplicating assembly. Continue at +0x1f68.

active1461.elf reproduces trial1460. bs1458 variant 32 copies the
rail offset before scaling. DoBehavior 2229 -> 2227 words, same
frame, slot, call counts and table. report1461.json shows 22016 code
bytes and 137 table bytes differ, nine over five. bs1459 did not
improve word count further. Next inspect the clamp near +0x1b30.

active1456.elf reproduces trial1455. bs1454 variant 0 captures the
direction bits before behaviorLen2 without pinning. DoBehavior 2234
-> 2229 words, same frame, slot, call counts and table. report1456.json
shows 22019 code bytes and 137 table bytes differ, nine over five.
bh1452 shows the ramp Turn at +0x1a20 one word early. Inspect switch
interpolation at +0x1a28 next.

active1450.elf reproduces trial1449. bs1448 variant 16 loads the grind
endpoint before subtracting it. DoBehavior 2235 -> 2234 words, same
frame, size, call counts and table. report1450.json shows 22037 code
bytes and 137 table bytes differ, nine over five. bs1447 forcing
GrindPathCnt into .data shifted later code. Next inspect +0x184c.

active1444.elf reproduces trial1443. bs1442 variant 6 assigns gain
before damp for grind tweakers 1 and 2. DoBehavior 2242 -> 2235 words,
same frame, slot, call counts and jump table. report1444.json records
22044 differing code bytes, 137 table bytes, nine functions over five.
bh1440 maps local stack addresses. Continue at +0x1710 (StepPathNode).

active1438.elf reproduces trial1435 across all load segments. DoBehavior
2247 -> 2242 words via bs1431 variant 20 (slow grind motion load,
zero lanes and gravity bits). Same 18004-byte slot and 221 calls.
report1438.json counts 399 compiled, zero assembly entries, 388 exact,
two within five and nine over five. 22051 code bytes differ and 137
table bytes differ across the 18 tables checked. No gameplay test.
Hold commit and push until all functions are within five words.

active1424.elf reproduces trial1422. DoBehavior 2263 -> 2251 -> 2247
words. bs1411 variant 6 delays the particle velocity initialization
until after MB_randRange and uses vecStoreZero. bh1413 confirms the
store and both MB_randRange calls at retail offsets, with changes
confined to the grind particle code. Avoid bs1407 variant 56 which
requires a discarded rodata section. bs1421 factors the planar length
calculation out of flattenAndMeasure. bh1423 shows only +0x12dc
through +0x130c changed. Both links kept the 688-byte frame, 18004
bytes, all 221 calls by target and the switch table. report1424 has
399 compiled, zero retained, 22079 differing bytes, 137 differing
table bytes across 18 tables. Nine above five. No gameplay test.
Hold commit and push until all pass.

active1401.elf reproduces trial1400 and has identical load segments
to trial1396. DoBehavior 2283 -> 2273 -> 2263 words. bs1390 variant
8 and bs1399 variant 11 move grind particle velocity initialization
after the angle and separate the ID 14 exclusion from the hand flag.
bh1402 verifies +0x1114 through +0x1144 exact. MB_randRange2,
FastAddRots, SpawnPart_025, GetGadgetDef and both NearestPointOnPath
calls align. MB_randRange at +0x1010 and +0x10a0 are 3 and 1 words
late. The wordsJoinLow alternative in bs1390 lost the later alignment.
Both links retained the 688-byte frame, 18004 bytes of code, call
target counts and switch table. report1401 has 399 compiled, zero
retained, 22134 differing bytes, 137 differing bytes in 18 tables.
Nine above five. No gameplay test. Hold commit and push until all pass.

active1383.elf reproduces trial1381. DoBehavior 2304 -> 2283 words.
trial1361 replaced the grind collision origin store helper with C++
for eight bytes at equal word count. bs1379 variant 1 uses a typed
zero and one D28 pcpyld for the SpawnPart_025 gravity W component.
Retail +0x1100 uses pcpyld with zero after dsll32. Wide native shifts
failed in SN GCC (bs1372/73), union and wordsJoinLow combinations
overflowed (bs1380). This avoids keeping a 128-bit zero in s1 across
calls. Register saves match, frame 688, size 18004. Both links kept
all 221 calls by target and unchanged switch tables. report1383 has
399 compiled, zero retained, 22218 differing bytes, 137 differing
table bytes across 18 tables. Nine above five. No gameplay test.
Hold commit and push until all pass.

bh1349/1350 list stack offsets. Explicitly sharing HeroLedge and
collDamIn_t in a local union overflowed by 27 words. Moving just the
collision code into a helper (bs1355) kept the frame and word count.

active1348.elf reproduces trial1346 from live HeroBehavior.cpp.
DoBehavior 2316 -> 2304 words. bs1345 variant 3 uses behaviorStoredLength
to store the VU length bits without a float register round trip and
initializes bubble velocity from actual motion. bh1347 checked changes
confined to +0x210 through +0x417. Delt, FastDecTimer, GetMobyJointWorld
and SpawnPart_034 now align. All 221 call sites counted, target counts
and table unchanged, 18004 bytes, frame 688. report1348 shows 399
compiled, zero retained, 22248 differing bytes, 137 differing table
bytes across 18 tables. Nine above five. No gameplay test. Hold commit
and push until all pass. Combining the length helpers via a boolean
parameter in bs1344 overflowed the slot by one word.

active1335.elf reproduces trial1333 from live HeroBehavior.cpp.
DoBehavior 2351 -> 2316 words. bs1332 variant 20 without a pin.
flattenAndMeasure clears Z and computes the 2D length in both hit
states. The shared ones vector survives the drowning calls and is
reinitialized on the grapple path. Both VecLimitLen2 calls now align.
bh1334 shows Delt, FastDecTimer and GetMobyJointWorld one word late
before SpawnPart_034 realigns. Size 18004 and frame 688 match retail.
All 221 call sites counted, target counts unchanged, switch grouping
and bounds checked. Three more table entries match (19 still differ).
report1335 has 399 compiled, zero retained, 22310 differing bytes,
137 differing table bytes over 18 tables. Nine above five. No gameplay
test. Hold commit and push until all pass.

Transitions trial1313 aligned the two GLIDE pad calls but lost five
words overall and two switch entries. ts1316 sharing grind did worse.

active1310.elf reproduces trial1308. Transitions 3670 -> 3660 -> 3644.
trial1300 uses separate direction storage, reloads it after CollLine_Fix,
and uses a direct GLIDE landing test. trial1308 shares the ledge-grab
exit, names canDrop and branches to MB_randRot only for i >= 4.
tr1309 shows Death aligned, Pad_MappedPad twice +2 words and
GetIdealThrustFromPad aligned. The linked frame remains 592 and the
code size 0x6740 within 0x674c. Both links retained direct call counts,
switch targets in range and no per-case paths5 differences. Exact
Transitions switch targets 34 -> 37 of 154. report1310 has 399
compiled, zero retained, 22437 differing bytes and 140 differing
table bytes across 18 tables. Nine above five. No gameplay test.
Hold commit and push until all pass.

active1289.elf reproduces trial1288. Transitions 3671 -> 3670 words.
Linked frame restored to retail 592 (verified first word 0x27bdfdb0).
ts1283 variant 18 reuses sumScratch for direction after the axis reload.
MB_randRot still runs only for i >= 4. Reordered grind angle/trig locals
and used direct ramp fields from ts1287 variant 1. Size 0x6740 within
0x674c. All switch targets in range, direct call counts unchanged,
no per-state paths5 differences. report1289 has 399 compiled, zero
retained, 22527 differing bytes, 18 tables with 143 differing bytes.
Nine above five. No gameplay test. Hold commit and push until all pass.

Use the linked frame for comparisons. The standalone compiler test
reported 624 for active1267 and 608 for trial1288, both 16 above
the linked frames. tr1278 shows the lost GetJumpPeak output offset
at +0x55c4 and +0x55c8. tr1281 shows the wind loop needs more work
to align with retail before the GLIDE landing check.

active1267.elf reproduces trial1266 from live HeroTransitions.cpp.
Transitions 3748 -> 3677 -> 3671 words. ts1253 variant 22 (trial1257)
uses angle and trig locals for the grind probe, shares the grind jump
exit and initializes ramp velocity via its z component. Seven rotation
calls now align. ts1265 variant 11 uses direct grind field accesses.
Code size 0x6740 in 0x674c. Linked stack frame 608 vs retail 592. ts1259
variant 6 got back to 592 but lost 15 matches before ts1265. ts1262
register velocity shifted later blocks. Try balancing that with the
shared tail for GRIND_JUMP_TURN near +0x371c.

Both links kept direct call counts, switch targets in range and no
per-case paths5 differences (393/394 distinct sites). report1267
has 399 compiled, zero retained, 22531 differing bytes, 18 tables
with 143 differing bytes. Nine still above five. No gameplay test.
Hold commit and push until all pass.

active1247.elf reproduces trial1246 from live HeroTransitions.cpp.
Transitions 3792 -> 3748 differing words. ts1245 variant 20 inlines
the GET_HIT falling predicate and names playingFiringAnim in LOOK.
Both preserve short-circuit order. Size 0x6740 in 0x674c. Direct
call counts match, switch targets in range, paths5 reports no per-case
call differences (393/394 unique sites). No edits outside the function
and its table in the linked image. report1247 has 399 compiled, zero
retained, 22826 differing bytes, 18 tables with 143 differing bytes.
Nine still exceed five. No gameplay test. Hold commit/push.

ts1240-1242 could not remove the nop after the jump speed threshold
load at +0x5f80. ts1249 sharing ledge paths did not improve the result.
Do not reuse returnToIdle for GET_HIT as its first flag differs.
The next large shift is around +0x3400 (CollSphere_Fix 11 words
early, FastAddRots 10 early). Use tr1248 against active1247.

active1236.elf reproduces trial1234 from live Hero.cpp. ResetHero
424 -> 423 words, still 4104 bytes. rh1233 uses a plain vector
assignment in resetSpawnRay. Both branches initialize up before the
copy and the linked code reloads top before adding the origin. Report
1236 has 399 compiled, zero retained, 22995 differing bytes, 18 tables
with 143 differing bytes. Only Transitions changes size. Nine above
five. No gameplay test. Leave commit and push until all pass.

Trial1226 stayed private for D28. It took three pins and three raw VU
operations for three words in the second ray and changed its stack
store to sq. rh1231 sharing trig and length left an unused scratch
member. Avoid that layout. rh1233 tested direct firstTop/firstBot
and moving both pointer initializations past the ray computation.

active1217.elf reproduces trial1215 from live Hero.cpp. ResetHero
425 -> 424 words, 4104 bytes. rh1214 variant 32 separates qWait and
qScale3 on secondUp so the load follows vwaitq (+0x910). Only +0x910
and +0x918 changed. report1217.json shows 399 compiled, zero retained,
22999 differing bytes, 18 tables with 143 differing bytes, Transitions
the sole size change. Nine functions still exceed five. No gameplay test.

rh1199 aligned vec4f substitutions and rh1203/1204 partner position
lifetimes did not improve the score. rh1208/1210 shared length scratch
reduced the frame to 400/416. Retail reuses sp+32 for trig and length,
sp+48 for a zero vector on the upward zero-length paths at +0x508,
+0x930 and +0xba0. See rv1212 and rv1213 for store order.

Against active1171, gNew1190/1191 tested the hacker switch index,
guard grouping and HUD desired-slot pointers. Best remained 18 words.
sw1194/1196 tested radial gain, damping, speed pointer and behavior
store ordering. Fixing +0x988/+0x98c displaced +0x990/+0x994. Best
remained nine words. No source changes from these probes.

Controller follow-up against active1171. gc1172/1174/1176/1186/1188
tested the elimination client, death-state grouping, comparison order
and local widths. Forcing DROPPED into s8 shifted earlier register
assignments. gc1177/1182/1184 tested the team flag reload, player
arrays and exit conditions in Juggernaut scoring. gc1180 varied the
hero array cursor at +0x67c. No trial beat 118 masked differences
(119 linked). Keep the live controller. No new gameplay test.

Private active1171 reproduced trial1170 from GameController.cpp.
GB_UpdateGameController now differs by 119 words. gc1166 variant 4
moved next after the team kill tally (+0x98c and +0x990 only).
gc1169 variant 16 names the empty client sentinel before computing
next in the player path (+0xa24..+0xa2c only). Both linked trials
kept all 44 calls and all loaded bytes outside this 4192-byte slot.
gc1159 shows .p2align 3 at the frag loop. gc1161 and gc1163 lobby
and first pad loop changes did not recover the missing +0xbc nop.
report1171.json checks 399 compiled, zero retained, 74 debris and
18 tables. 23003 code and 143 table bytes differ. Nine still over
five words. No gameplay test. Hold commit and push until all pass.

Private active1153 reproduced trial1151 from GameController.cpp.
GB_UpdateGameController improved from 145 to 124 differing words.
gc1146's deleted-name mask changed only +0xb9c to retail lbu.
gc1150 variant 15 tests the first qualifying player before ties
for both hill timers. The linked +0xb00..+0xdab range matches.
Same 4192 bytes, 44 calls at unchanged offsets and no outside LOAD
changes in either link. gc1155 death-state groups and gc1157
Juggernaut loop variants did not improve. EndGame eg1136 and eg1140
tested the display join and team base calculations without a gain.
report1153.json checks 399 compiled, zero retained, 74 debris and
18 tables. 23020 code and 143 table bytes differ. Nine still over
five words. No gameplay test. Hold commit and push until all pass.

GB_GetResurrectionSpot sp1115 confirmed 38 differing words in
active1114, reproduced by standalone sp1116. sp1117 and sp1130
varied the trig stores, vector one and product timing at +0x8fc,
+0x918 and +0x94c. sp1120 and sp1121 tested hero array and controller
bases and team loads at +0xbb8..+0xc7c. sp1124 tested the probe
depth and start pointer at +0xe74. sp1128 varied Paths + 0x3f8
expressions and row bases at +0x3c8..+0x400. None beat 38.
Keep GameController.cpp unchanged. The repeated high-half register
allocation described in sp951 remains the main issue.

Private active1114 reproduced trial1108 from HeroTransitions.cpp.
Transitions now differs by 3792 words. ts1107 variant 4 keeps the
4.5 grind probe limit in f22 from +0x3b54 to +0x3c7c. ts1110 lost
one match without the pin. Twelve words changed in +0x3b50..+0x3b94
only. All 394 call sites and the 154 table entries unchanged versus
active1098. The paths5 audit passed. Size 26432, still 12 bytes short.
tr1102 confirmed retail shares attackJump at the glove case. ts1113
explicit remote player validity tests shifted the leading cases and
did not improve on the baseline. report1114.json checks 399 compiled,
zero retained, 74 debris and 18 tables. 23084 code and 143 table
bytes differ. Nine still above five. No gameplay test. Hold commit
and push until all pass.

Private active1098 reproduced trial1097 from HeroBehavior.cpp.
DoBehavior now fills exactly 18004 bytes, 2150/4501 words exact.
bh1093 variant 9 loads turn speed independently in both BOLT_CRANK
branches and keeps the animation 27 acceleration in f13. bh1096
variant 4 removes the second volatile read with identical loaded bytes.
All 221 call instructions remain in order versus active1083. The 57
changes before +0x4550 are branch displacements only, each +3 words.
Table offsets +0x45e4 and +0x45ec moved to +0x45f0 and +0x45f8.
All 154 targets in bounds with 43 groups preserved, 132 addresses exact.
report1098.json checks 399 compiled, zero retained, 74 debris, 18 tables.
23099 code and 143 table bytes differ. Only Transitions is short.
Nine functions above five. No gameplay test. Hold commit and push.

Private active1083 reproduced trial1081 from Hero.cpp. RelativeZAngle
now differs by 63 words and 221 bytes. ang1078 variant 128 uses
wordsMergeLowNewFree for low0 and a single qmtc2 for row0. Keeping
the accumulator token off vf2 lets the three columns use retail vf2.
ang1079 and ang1080 tested the shared transfer helper and removing
each pin without retaining the gain. a1082 checked all three products
and stores. Eight words changed in +0x15c..+0x1ac only, same 1664
bytes and three calls at retail offsets. No gameplay test.
report1083.json checks 399 compiled, zero retained, 74 debris and
18 tables. 23190 code and 209 table bytes differ. Nine still over five.
Hold commit and push until all pass.

Private active1063 reproduced trial1061 across all loaded segments.
HandleDamage (FUN_005185d0) went from 38 to five differing words.
Stop tuning this function. dm1038 restored the packed negative X
direction and matrix operations. dm1046 and dm1049 matched both
movement limit paths. dm1061 uses a vec4f result temporary, allowing
the compiler to reuse sp+0 after the earlier effect and event locals.
d1062 verified the result stores at sp+64 and sp+0 in a 192-byte frame.
The four words at +0xb88..+0xb94 reorder the marker and W loads.
At +0xc00 s1+48 equals a0+16 because a0 is s1+32. Same 4840 bytes,
all 65 calls at retail offsets. No gameplay test.

report1063.json checks 399 compiled, 0 retained, 74 debris and 18 tables.
23193 code and 209 table bytes differ. 388 exact and two within five.
Nine above five remain. Swing 9, HandleGadgetSwitching 18,
GB_GetResurrectionSpot 38, FUN_00544548 42, RelativeZAngle 64,
FUN_00542168 145, ResetHero 425, DoBehavior 2397, Transitions 3794.
Hold commit and push until all pass.

Swing sw1019 confirmed the nine reordered instructions in active1017.
swNew1021 and 1023 varied normalZ and the scalar sums with trig pins.
The best alternate schedule trades +0x2cc for +0x2ec. swNew1024 and
1025 varied the cable loads, stores and radialSpeed pointer. The best
cases exchange +0x988/+0x98c for +0x98c/+0x990 or +0x990/+0x994.
new805.sched2 cycle 11 pairs radialGain with the speed address.
swNew1027 tried direct and volatile C++ movement stores in 1536
variants, best ten differences. Keep vecStore. No live Swing change.

Private active1017 reproduced trial1015 from Hero.cpp. ResetHero now
differs by 425 words. rs1014 variant 18 uses fastZero and unsigned
flags, then computes the mask and vector before either store. Only
+0xef0, +0xef4, +0xf04 and +0xf08 changed across loaded segments.
All four now match retail. Same 4104 bytes and 27 calls in order.
rs1016 lost matches removing either pin. rs1018 did not improve the
SphericalCenter load. Include fastfunc.h in standalone ResetHero probes.
report1017.json checks 399 compiled, 0 retained, 74 debris and 18 tables.
23301 code and 209 table bytes differ. Ten functions above five words.
No gameplay test. Hold commit and push until all pass.

Previous active1008 reproduced trial1005 from Hero.cpp. ResetHero then
differs by 429 words. rs1003 pinned the distance and zero transfers
to vf3 and vf5 at qmtc2. rs1004 moved the Level 1 extension before
the transfer. rs1007 tested shared helpers without retaining both
registers. r1006 checked both branches and the common Z clear.
Ten words changed at +0xeb0..+0xf08, none outside. Same 4104 bytes
and 27 calls in order. report1008.json shows 399 compiled, 0 retained,
74 debris, 18 tables, 23317 code and 209 table bytes differing.
Ten above five words. No gameplay test. Hold commit and push until all pass.

Previous active1000 reproduced trial997 from Hero.cpp. ResetHero then
differs by 433 words. rs996 variant 2 reads the plane before the scalar
initializers and binds gain and height to the retail registers. Only
+0xda0, +0xdac, +0xde0 and +0xde4 changed in all loaded segments.
The slope transfer and store now match. Same 4104 bytes and 27 calls
in order. rs999 could not improve the damp and gravity swap. rs991
scratch reuse and ordering did not improve the original baseline.
report1000.json checks 399 compiled functions, 0 retained, 74 debris
and 18 tables. 23325 code bytes and 209 table bytes differ. Ten still
above five words. No gameplay test. Hold commit and push until all pass.

Previous active974. gNew976-977 varied throw-attack conditions,
gNew979 reordered HUD and restore setup, and gNew980 moved slotOffset
earlier with and without an s2 pin. None improved 18 words. swNew981
tested 480 order and register variants with cy before nz. The best
alternative differed by 23 words, so keep the nine-word Swing baseline.

DoBehavior trials 452-463. Reject trial452 despite 48 more matching
words. WALK_TO_POS writes vf1 but reads uninitialized vf3 after FastArcTan.
Keep the goal reload. Trial460 gained three words at the cost of another
16 stack bytes and redundant spills. Trial461 restored the retail 0x2b0
frame with an unpinned delta alone but shifted later cases. Revisit that
form with the preceding GET_HIT layout. Restored live source in the
private build and reproduced active444 across all loaded segments.
Report463 confirms 399 compiled, zero retained, 27143 differing code
bytes and 212 differing table bytes.

Zero INCLUDE_ASM entries. Active423 split and ELF reproduced trial421
across all loaded segments after removing the Transitions guard and
registering its function and table. GLIDE shares beginWalk for ice and
shallow water on both landing paths. Active444 reproduced trial443
after moving the GRIND_HIT check to its retail branch, making landing
explicit and reusing sumScratch for the wind axis. Retail 0x250 frame.
Transitions matches 13578 of 26444 bytes (51.3%) and 2817 of 6611
words. Size 0x6740, 12 bytes short.
All 154 destinations preserve 48 groups, 34 addresses exact. All 328
direct calls match by target counts. Reachability checks passed. One
extra virtual call site due to tail sharing. No gameplay validation.

DoBehavior active467 reproduced trial466 from live source. Unpinned
WALK_TO_POS delta spills across FastArcTan and survives both lengths.
The speed row alias and DEATH_FALL motion pointer restore the 0x2b0
frame and improve 62 words. Separate AddGravity sites share the
RelativeZComponent call. All 154 table targets inside 0x4648 bytes,
43 groups preserved, 65 addresses exact. 2044/4501 words match.
No loaded changes outside DoBehavior and its table versus active444.

User stop condition: when all 399 functions are within five differing
words each, verify the linked functions and tables, commit and push
the Guber changes and stop. Leave residual differences within the limit.
Claude owns the game root.

Private active974 report974.json checks 399 compiled functions, 74 debris
entries and 18 tables. Strict NONMATCH with 23327 differing module bytes
and 209 table bytes. DoBehavior and Transitions are shorter than retail.
388 functions exact. mpFPSCam_NetTargeting differs by two words.
Ten above five words, in ascending order, are DoBehavior_Swing (9),
FUN_00516c30 (18), GB_GetResurrectionSpot (38), FUN_005185d0 (38),
FUN_00544548 (42), RelativeZAngle (64), FUN_00542168 (145),
ResetHero (435), DoBehavior (2397) and Transitions (3794).
Use active974 for further tuning. Hero.cpp reproduced trial972.
HandleGadgetSwitching matches 923/941 words and 3716/3764 bytes.
gNew971 variant 6 clears the desired slot through hero directly.
viewNew972 verified the two zero stores use hero + slotOffset + 9868
and +9392. Only +0x9c0, +0x9c4, +0x9c8 and +0x9d0 changed. Same
56 calls as retail at identical offsets, no outside LOAD differences.
gNew968 tested hacker predicates and gNew973 tested pointer forms.
No gameplay test. Previous active965 reproduced trial963.
Removed three fixed FPR assignments (sz, cross2 and cross3) from
resetMobyRotation. All loaded bytes identical to active955, including
both player index conversions. rsNew964 dropping any fourth pin from
this set lost matches. rsNew957/958 varying the down scale transfers
and trig stores did not improve the first two rotations. No runtime test.
Previous active955 reproduced trial954.
ResetHero matches 591/1026 words and 2770 bytes. rsNew953 simple(15)
removed the zero pin and kept one rotation helper. viewNew952/954
verified t3 carries -3.f into vf4 for qRsqrt, t2 supplies zero for the
two upper row halves, both zero-length branches and the exchanged
sp+288/292 spills. Same 4104 bytes, 432-byte frame, 27 calls and no
outside LOAD changes. No gameplay test.
Previous active945 reproduced trial943.
ResetHero matches 577/1026 words and 2667 bytes. rsNew942 variant 1
uses FLOAT_BITS_REG for minusSy. Only the order of the two multiplies
and two transfers at +0x3a4, +0x7cc and +0xa44 changed. Same slot,
frame and 27 calls. No other LOAD differences. rsNew939 sharing ray
scratch and rsNew944 explicit zArg did not improve it. No gameplay test.
Previous active938 reproduced trial937.
ResetHero matches 576/1026 words and 2667 bytes. rsNew936 variant 1
shares trig across three rotations and separates the two squared lengths
in the second spawn ray. viewNew937 confirmed sp+32, sp+48 and sp+64
for the three fields. Only 14 stack stores changed in all LOADs, leaving
both s4 conversions intact. Same 4104 bytes, 432-byte frame, 27 calls.
No gameplay test. Previous active931 reproduced trial929.
ResetHero matches 569/1026 words and 2659 bytes. Input pointers use
s0/s2/s3. Leave mpIndex unpinned. viewNew929 verified both conversions
at +0x220 and +0x648 read s4 before rayTop takes it at +0x45c and
+0x694 respectively. Recheck these on every register change. rsNew930
tried dropping pins and moving the index assignment. Same 4104 bytes,
432-byte frame, 27 calls, no outside LOAD changes. No gameplay test.
Previous active926 reproduced trial925.
ResetHero matches 563/1026 words and 2651 bytes. Never use trial922.
It overwrote mpIndex in s4 with the ray pointer before mtc1. Trial925
removes the mpIndex pin. viewNew925 and viewNew925b verify s2 holds
the index through +0x220 or +0x648 before reuse as the retry counter.
Both sphere paths allow four pushes. The final line miss skips only
the collision point assignment. Same frame, slot and 27 calls in order.
No outside LOAD changes. No gameplay test.
Previous active915 reproduced trial914.
ResetHero spawn collision correction. Retail +0x978 branches on miss
to +0x98c with the moby pointer loaded in the delay slot. The old
+0x970 branch skipped the hero position copy entirely. viewNew915
confirms a miss now branches to +0x988 to reload the pointer, then
both paths copy moby position to hero. Only hits read CollOutput.ip.
Only five words changed, all in +0x970..984. One more matching word
but one fewer matching byte (553/1026 words, 2596/4104 bytes). Same
frame, slot and 27 calls. rsNew906/907 did not improve the other rays.
No gameplay test. Previous active905 reproduced trial904.
ResetHero matches 552/1026 words and 2597 bytes. rsNew899 narrowing
the first ray helper tied at best. rsNew901 variant 35 and rsNew903
variant 2 improved the second ray by 18 words. viewNew902/904 checked
the zero-length branches, the vf4 axis copy, vf3 lower endpoint and
the s4/s5 top and bottom arguments. sp+288 and sp+292 spill locations
swapped with their reloads. Same 4104 bytes, 432-byte frame and 27
calls in order. No outside LOAD changes. No gameplay test.
Previous active888 reproduced trial887.
Ray probes rsNew890-894 tested a separate up vector, sharing trig,
splitting lengths, axis registers and origin reuse. Best fit tied
active888. viewNew895 shows the first spawn ray is six words late
by +0x468. rsNew896 inlining it directly shrinks the frame to 384-416
and moves the first rotation six words early. rsNew897 pointer arguments
and rsNew898 vector load/store changes did not improve it. Next check
whether narrowing the helper to the axis and returning the endpoints
eliminates the argument moves. No source changes from these tests.
ResetHero matches 534/1026 words and 2521 bytes. rsNew884 variant 1
declares the override Y coordinate before X. Only +0x600 and +0x604
changed in all LOADs and both now match. Same slot, frame and 27 calls.
rsNew885/886 replacing pextlw with wordsMergeLow lost matches in
the spawn and rotation blocks. No gameplay test.
Previous active882 reproduced trial881.
ResetHero matches 532/1026 words and 2513 bytes. rsNew879 variant 4
holds the first bangle mask in v1. rsNew880 without the pin lost both
words. Only +0x19c..1c4 changed. Same frame, 4104 bytes and 27 calls
in order. No gameplay test. asmNew875 isolated the GP load discrepancy.
Ps2EeAs -G8 uses GP-relative lhu only with the size declaration before
the load. GCC puts it last. Moving it earlier in scratch rsNew876 shrank
the function by 16 bytes. rsNew877/878 did not recover alignment of the
first two rotations. No assembly or build system changes applied.
Previous active869 reproduced trial868.
ResetHero matches 530/1026 words and 2511 bytes. rsNew867 variant 3
removed the first gadget register pin and nested its nonzero check.
viewNew868 confirmed the entire +0xc80..0xcfb range matches retail.
Only other changes were the paired sp+288 and sp+292 spills and loads.
Same 4104-byte slot, 432-byte frame and 27 calls in order. No LOAD
changes outside ResetHero. No gameplay test.
Previous active864 reproduced trial862.
ResetHero matches 522/1026 words and 2498 bytes. rsNew859 variant 97
and rsNew861 clear(68) keep the extension in f0 for Level != 1 and
load the camera offset before clearing bit zero. viewNew862 verified
the exchanged sp+288 and sp+292 pointer stores and all three reloads.
The signed halfword load is masked by 0xfffe before the halfword store.
Same 4104 bytes, 432-byte frame, 27 calls and no outside LOAD changes.
rsNew860 and rsNew863 did not improve this. No gameplay test.
Previous active857 reproduced trial856.
ResetHero matches 516/1026 words and 2477 bytes. rsNew854 variant 7
restored the branch-likely at +0xe54. Both paths reload mpIndex into
a0. The callback store precedes reuse of v0 for 1. viewNew856 shows
four words left in +0xe30..e98 from the settings base register and
the exchanged cam_slot and callback stores. Earlier changes at +0x8c
and +0xbac are pointer scheduling. Same 4104 bytes, 432-byte frame,
27 calls, no LOAD changes outside ResetHero. No gameplay test.
Previous active850 reproduced trial848.
ResetHero matches 508/1026 words and 2436 bytes. Moving the jump height
assignment after headIdle.damp changed ten words at +0xd80 through
+0xde0 only. Same 4104-byte slot, frame and 27 calls. rsNew843/844
camera offset pins and rsNew849 timer and filter placement did not
improve it. rsNew847 variant 16 uses plain assignments. No runtime test.
Previous active841 reproduced trial839.
ResetHero matches 503/1026 words and 2422 bytes after holding the
initial position in v1 and assigning idle animation IDs from retail
registers. Ordered the two timing stores for idle 0. Only +0xf64
through +0xfb8 changed in LOADs from active830. Same slot, frame and
27 calls. viewNew839 shows 13 reordered stores after +0xf94. Trial837
matched two more bytes but one fewer word. rsNew840 timing locals did
not improve. rsNew832 explicit partner buffers exceeded the slot and
rsNew833 retry and ray pointer variants did not help. No runtime test.
Previous active830 reproduced trial828.
Removing the final down register pin in ResetHero changed only vf1/vf2
allocation in 14 instructions. Verified in viewNew828. 494/1026 words
match, 2411 bytes, same 27 calls and 4104-byte slot. No other LOAD
changes. rsNew829 splitting the two lengths did not improve this.
rsNew822 found a distinct final rotation register layout but duplicated
the entire helper. Avoid variant 48 which leaves finalTrig unused.
rsNew823-826 sharing trig, separate ray squares and moving down into
the rotation helper did not improve the match with the retail frame.
Previous active819 reproduced trial818.
ResetHero now walks the six gadget IDs from &hero->gadgets[0].id
with a 32-bit EE address and sizeof(Gadget) stride in both snapshots.
Only +0x2c, +0x70, +0xc4 and +0xd0 changed in all LOADs vs active792.
493/1026 words match. Same frame, slot and 27 calls in order. No
gameplay test. rsNew817 also tested 24 local group permutations.
Swing swNew812-814 did not improve nine. new805.sched2 shows the
cy transfer depends directly on multiply 728. Reversing them in C++
puts cy at +0x288 but pushes nz to cycle 32 in new813.sched2.
GameController.cpp reproduced trial790.
Swing swNew799 and swNew801 tested 1280 variants across two
scans, including the baseline in each. No improvement on nine words.
The normal load, row stores, column pins and late rotation assignments
were varied together, then all six ordered vs ordinary vecLowFloat
transfers with yc rotation and nz pinning. swnew798 shows active792
still swaps the cy transfer and nz product at +0x288. Focus next on
the dependencies feeding the row packing after +0x2ec. No live edit.
Follow-up swNew803 ruled out packing as the cause. All 512 variants
kept the same seven offsets before +0x2e0. See new805.sched2 in
swingDec24. At cycle 29 only insn 728 is ready and the cy transfer
735 issues at 30. At cycle 36 normal load 806 still depends on store
802. swNew807-811 moved neg += nz before the stores and cx *= cy
after them. bestNew808 fixes +0x2cc but loses +0x2ec. bestNew810
fixes +0x2dc as well but rotates the next three words. Neither beats
nine. Investigate the latency of the trig stores before more packing
tests. Keep the original source.
EndGame probes egNew794/795/797 against active792 tried 512 combinations
of team-entry byte offsets, separate count bases, switch cases, explicit
joins and local hero lookup. None beat 39 masked object differences
(42 linked). egNew796 shows GCC emits the argument move at L41 and the
call at L191. Retail branches at +0x5f0/+0x60c skip the move, +0xde4
targets it. Preserve both destinations. No source changes from these probes.
GB_UpdateGameController occupies 4192 bytes. Calls unchanged versus
active780 and all five switch entries match retail. Signed byte tests
on the three 0/1 connection locals recovered six masks. Store the hill
winner team before player. No loaded differences outside the slot.
gc784 and gc787 pad loop variants did not recover the nop at +0xbc.
gc791 death-state pins did not improve 145. No gameplay test.

Earlier active780 reproduced trial779.
GB_UpdateGameController fills 4192 bytes. All 44 calls unchanged versus
active772 and all five switch targets exact. No loaded changes outside
the slot. Both scoring paths calculate next in t5 before advancing a3.
The kill count is unpinned. Use direct game options reads for the signed
threshold. Testing the first team winner before ties restored the retail
branches at +0xa0c..+0xa20. No gameplay test.

Earlier active772 reproduced trial770.
GB_UpdateGameController fills 4192 bytes. All 44 calls unchanged versus
active762, 39 at retail offsets. The five switch targets match retail.
No loaded changes outside the slot. Separate ticket and flag locals and
test for the first winner before handling ties. Node parity uses an
explicit equality. Removed the ticket team pin. Kill scoring uses a3
for i and t2 for kills. gc771 tested removing those pins and varying
the options pointer. Best still trial770. The kill threshold is signed
even though the initial nonzero check is unsigned. No gameplay test.

Earlier active762 reproduced trial760.
GB_UpdateGameController fills 4192 bytes. All 44 calls unchanged versus
active753 and all five switch entries match retail. No loaded differences
outside its slot. Direct indexing of dropped messages, settings local,
unsigned flag reads and timeStart before gameState matched +0x260..+0x49f.
Removed both valid pins. The non-team disconnect loop uses count in a3
and advances the hero pointer in a2. Use gc755 header with live source.
Next inspect node scoring around +0x8a0 and kill scoring around +0x930.
No gameplay test.

Earlier active753 reproduced trial751.
GB_UpdateGameController fills 4192 bytes, with 44 call targets in retail
order and 39 at retail offsets. All five switch entries exact. No loaded
changes outside the slot. Vehicle death call now aligns at +0xe8c.
Test the client before loading the hero and reload after the connection
check. Keep the s32 valid local and s64 connected, both unpinned. The
alive predicate is now in the loop. Refresh the probe header to remove
the obsolete alive and onTeam helpers. gc742 and gc743 tried pad and
lobby branching without improving the five early calls. No gameplay test.

Earlier active739 reproduced trial737.
GB_UpdateGameController fills 4192 bytes. All 44 calls in retail order,
38 at retail offsets including +0xae8, +0xc58 and +0xd64. Five switch
targets exact, no loaded changes outside the slot versus active722.
Keep the signed kill threshold and the exact -1 team sentinel. The
unsigned increment checks that sentinel even for negative mpTeam values.
Inlined the only onTeam use. Between +0xb80 and +0xc30 only the name
byte load differs, lb instead of lbu for a zero test. Trial738 changed
it to unsigned but regressed to 351 differences. No gameplay test.

Earlier active722 reproduced trial720.
GB_UpdateGameController fills 4192 bytes. All 44 call targets in order,
37 at retail offsets, all five switch targets exact and no loaded changes
outside the slot. Split hill winner locals and use an explicit kill-score
back edge. Both hill calls align. Kill-limit call +0xae8 is one word early.
gc721 checked all 64 subsets of the six new register pins with both loop
forms. Removing any pin lost at least three words. The do-while grew
past the slot. Use live710 header with current source. No gameplay test.

Earlier active709 reproduced trial707.
GB_UpdateGameController fills 4192 bytes. All 44 calls remain at their
active680 offsets in retail order. All five switch targets match retail.
No loaded changes outside the function. Keep the countdown with a forward
index and named timer references in tickFragMessages. The single ascending
counter in trial708 failed the private link. Refresh the live696 probe
header before further tests. The kill-limit and hill calls at +0xae8
and +0xc58 are five and six words late. No gameplay test.

Earlier active680 reproduced trial679.
HandleGadgetSwitching recheck rt690 confirmed all 56 call instructions
at the retail offsets and all 14 entries at 0x3d3d90. The 20 differences
split into setup (3), hacker checks (6) and HUD selection (11). At
+0x398 the branch excludes nonzero s3 before the zero copies in the
following checks. gs683..686 and gs689 tested request and mode locals,
slot expressions, explicit zero indices and removing pins. None improved
20. gs688 moved slotOffset ahead of HasGadget and regressed to at least
490 differences. No live gadget changes. gs691 and gs692 varied HUD
request lifetime and the merge at +0xa1c without improving 20.

HandleDamage matched 4713 of 4840 bytes with no loaded changes elsewhere.
Local signed damage flags and a shift followed by a mask matched all
four flag instructions without a pin. Remaining groups are the marker,
fallback vector and final limit scheduling. Swing sw675, sw677 and sw678
tested cosine timing, separate product locals and cable gain/store order.
Best still nine, no Swing edit. No gameplay test.

Earlier active673 reproduced trial670.
HandleDamage occupies 4840 bytes with 4707 matching. Moving the campaign
speed read after both stores saved two words with no other loaded changes.
Trials 666 and 668 used fastZeroOrdered and vecLoad for the fallback
direction. An explicit result temporary landed at sp+80 instead of sp+0,
shifting flatten and transition spills. Omission shortened the block.
Trial 671 saved three more words with two pins, left out for D28.

Earlier active664 reproduced trial663.
HandleDamage occupies 4840 bytes with 4702 matching. All 65 call words
match at retail offsets. No loaded differences outside this slot versus
active657. Reuse one u8 within queueMorphEvent and capture speed and
adjuster in each path before the first VecLimitLen3. Remaining groups
are flags (4), momentum marker and fallback vector (25), and final
limit scheduling (15). d662 saved two with a flags pin, not applied.
No gameplay test.

Earlier active657 reproduced trial651 with
4832/4840 bytes occupied, 4502 matching. No loaded changes outside the
slot. Retail +0x104 initializes s8 to -1, +0x54c loads prevState into
s8 and +0x1288 passes it in a3. Keep rocketIndex in that call, not
newMomentum (s6). This also restores the flatten spill at sp+84.
Both limit calls now use scale. The campaign path lacks two loads
before the shared multiplication, leaving the final calls two words
early. d652..656 tested split limit expressions and input ordering.
No gameplay test.

Earlier active646 reproduced trial645.
HandleDamage matches 4375 of 4840 bytes. No changes to loaded data
outside its slot. Moving both small-data definitions ahead of the
function preserved 0x220bb0 and 0x220bb8 and fixed the second GP load
at +0x448. Keep the definitions in this order in the probe header.
Convert damage before the index check and check pWhoHitMe first in
the rocket test. d637 register pins alone did not improve active635.

Earlier active635 reproduced trial633 with
HandleDamage at 4840 bytes, 4189 matching. No loaded changes outside
the slot. Both reductions now require strictly greater damage, matching
the retail c.lt.s even for NaN. The flail check uses retail c.le.s.
Branch-local behavior and scale assignments align the final calls.
Sharing scale with the second limit regressed the fit in d634.
Next inspect the s7/s8 allocation and flatten spill at sp+84.

Earlier active626 reproduced
trial624 with 4812 of 4840 bytes occupied. Surf, swim and ground state
changes now precede minor-hit branches. All 60 direct call target counts
and five indirect call sites by count match retail. No loaded changes
outside the slot. The momentum limit calls are seven words early.
Trials d625 and d627 with explicit behavior temporaries did little.
No gameplay test.
HandleDamage active610 reproduced trial609. Parent walk with a first
parent check, explicit remote gun flag and s6 damage-reduction flag
bring the match to 752/1210 words and 3398 bytes. All calls from
+0x318 through +0x3ec align. Same call sequence as active599, all 60
direct targets retain retail counts. No loaded differences elsewhere.
The next large drift is the state dispatch near +0xe40..+0x1140.
Active599 reproduced trial598. HandleGadgetSwitching matches 921/941
words and 3714 bytes. All 56 calls and 14 table entries match retail.
No loaded changes outside the function. The outer HUD request test
already excludes zero. Keep the mode check separate from the wrench
ID check. Removing the requested local raised the mismatch to 30.
Active583 reproduced trial578. resetMobyRotation uses wordsMergeLowNew
for both upper halves and keeps row0 through the store. 491/1026 words,
2406 bytes match. Only 14 register assignments in the three rotations
changed. No changes to frame, slot or calls. Retail uses sp+0x20 for
trig in all three paths. r572 shared it but lost 32 frame bytes.
Do not use r571 with unused locals. r574-575 tried separate squared
lengths without recovering the frame and fitting the slot together.
ResetHero active568 reproduced trial565. All three rotation sequences
start at +0x348, +0x770 and +0x9e8. Matches 485/1026 words and 2398
bytes. Retail 0x1b0 frame and 0x1008 slot. Same 26 direct calls and
one virtual call in order. Only the second spawn path changed. Checked
all three paths setting rayTop and rayBot, the collision retry count
and both zero-length branches. No runtime test. Keep second ray setup
in the 0x23f7 case only. The 0x171c case has a similar team texture call.
Transitions active557 reproduced trial555. The resurrection loop keeps
WAIT_FOR_RESURRECT in s4 and the reset flag in s2 as in retail. Checked
the ten pointer loads and both reset stores by disassembly. Only the
loop changed, table identical to active539, reachability audit passed.
ts556 countdown versions lost matches. ts547 moving attackJump into
the glove case changed scheduling across most of the function.
RelativeZAngle active539 reproduced trial537. Removed seven register
pins after ang535-537. 352/416 words match, 224 differing bytes.
Changes confined to +0x13c..+0x1a8. Verified matrix row packing and
stores, all three call positions and all other loaded bytes. Trial538
matched the same words with one more differing byte.
RelativeZAngle active531 reproduced trial529. Reordered independent
products in the final matrix, preserving trig stores. Changes confined
to +0x564..+0x594. Same instruction multiset, three calls at retail
offsets and 351/416 matching words. No loaded differences elsewhere.
All 13 words unmatched ignoring order are in the first matrix at
+0x164..+0x1b4. ang525 and ang527 tested row0 and y1 pins, explicit
VU transfers and ordered accumulator helpers without improvement.
inv522 compared linked instruction multisets against retail. All nine
Swing mismatches are reordered words in three clusters. sw517-520
tried normal loads, arithmetic ordering, product expressions and cable
gain/damp loads without improving nine. RelativeZAngle has 13 unmatched
words ignoring order, with 39 of the 68 differences in locally reordered
clusters. ang523 found no gain from removing individual register pins.
Keep using the D28 body in Hero.cpp. These probes made no live edits.
Swing active515 reproduced trial514. Unpinning cz and using axVal for
cy * cz improved the linked match to 755/764. All 17 calls at retail
offsets, size 0xbf0, no loaded changes outside Swing. Remaining offsets
0x288, 0x28c, 0x2b8, 0x2c0, 0x2c4, 0x2cc, 0x2dc, 0x988 and 0x98c.
swingDec24/best514.cpp is the standalone body. sw516 split the other
matrix components into locals without further improvement.
Active508 reproduced trial507. Removed two unnecessary motion register
pins and the GRAPPLE_SHOOT volatile cast. Thrust still clears before
ThrustModeAccel. 2104/4501 words and 9935 bytes match. Same call counts
and table grouping. vecStoreZero on both motion stores shifts later
cases two words early. Try compensating in the shared turn tail.
Grapple active497 reproduced trial496. The expired destination holds
anchor then squared length. Vehicle scale uses 0.9f bits and keeps the
target in vf7. Checked its load and uses, the zero-length branch and
the +0x34f0 Delt alignment. Frame 0x2b0, size 0x4648, 2102/4501 words
and 9928 bytes match. Same call counts, 154 in-range table entries in
43 groups, 66 addresses exact. No loaded changes outside DoBehavior
and its table versus active484. Trial495 gained one additional word
but needed two extra register-specific conversion helpers.
Ledge probes 470-476 tested 432 variants covering the throw gravity
branch, grab direction, wall motion and camera height. Trial472 using
vecFromBitsFree and vecToGpr matched the delay-slot store but gained
only one byte and zero words. Keep active467, reproduced by report477.
The first ledge angle is one word late and the second two words early.
Grapple active484 reproduced trial483. vecFromBits transfers the saved
destination into the vector subtraction. The speed comparison and
substate 1 Delt share zero in f12 with no intervening write or call.
All seven calls at +0x3110 through +0x3270 now align. Gained 45 words
to 2089/4501. Same size and call counts, 154 in-range targets in 43
groups, no loaded changes outside function and table versus active467.
Development audit424 passed all enabled checks except the expected
exact NONMATCH. Boot-host tests skipped. sw426 tried 256 matrix
expression and register variants from the live Swing body. Best still
11 words. swingDec24/live426.cpp is the probe with the live body.
The next isolated probes matched the same baselines. sw428 varied
cable gain, speed and length references (11 words). fps430 varied the
candidate slot and increment timing (2 words at +0x5b0 and +0x5b4).
ga433 tested 384 HUD request variants (21 words). d431 identifies
the other gadget clusters at +0x174 and +0x3a8. ga435 and ga436
tested slot offset lifetime and main hand indices with no gain.
GB_UpdateGameController (FUN_00542168) fills 0x1060, 486 differing words,
44 calls in order and five exact switch targets. HandleDamage (FUN_005185d0)
fills 0x12e8, 458 differing words, all 60 direct targets with matching counts.
The compiler separates the surf and swim state dispatch calls that retail
shares via 0x519658. Keep the original secondary hit lookup assumption.
Paired private links changed no loaded bytes outside either slot. No runtime
test. Place HandleDamage before the first Hero definition for code generation.
The target after clearing fallbacks is at most five differing words each.

### December 25 earlier private links before Transitions activation

DoBehavior is active in HeroBehavior.cpp under the relaxed byte standard.
In the 0x4654 inventory it matches 9473 of 18004 bytes (52.6%) and 1982
of 4501 words (44.0%). It is 12 bytes shorter. Paired split/elf links
baseline61 and active61 changed only DoBehavior and its 154-entry table.
43 groups and per-group reachable call counts agree. 91 table entries
differ in address. No runtime validation. The active build has 398 C++
functions, 74 debris entries, 388 exact functions and 17 tables. Strict
check_guber reports NONMATCH, 14272 module bytes and 91 table bytes.

ResetHero is active. Private link active88 matches 2103 of 4104 bytes (51.2%)
with 618 differing words. The linked symbol fills 0x511608..0x512610 with the retail
432-byte frame. All 26 direct calls and one virtual call remain in order.
No loaded bytes changed outside its slot compared with active61. The first
and last rotations start at retail offsets 0x348 and 0x9e8. The second
starts four words early. Checked both partner paths, collision iterations
and gadget selection statically. No runtime test. Avoid scratch variants
r80 through r82 which also transferred the height in the outer loop.
Development verification audit88 passed with exact matching NONMATCH
and boot host tests skipped. No gameplay test was run.

| Function | Code size / inventory | Equal words | Direct calls |
| --- | --- | --- | --- |
| ResetHero | 0x1008 / 0x1008 | 408 / 1026 | 26 in order |
| DoBehavior | 0x4648 / 0x4654 | 1982 / 4501 | 218, shared tail |
| Transitions | 0x6740 / 0x674c | 2645 / 6611 | 328 same counts |

The active manifest lists Transitions at 0x00534d70 in the existing slot.
Under rodata asm/build/data.data retain HeroBehavior .game_DoBehavior.rodata
at [0x003d3f90,0x003d41f8) and HeroTransitions .game_Transitions.rodata
at [0x003d4520,0x003d4788). Run split then elf. Never use the old jump destinations.
Private trial409 links the guarded draft on top of active88. Rebuilding
the working tree with the guard enabled (live417) reproduced all loaded
segments. Shared vector temporaries restore the 0x250 retail frame.
The remote health test now uses retail's c.le.s and false branch.
The final grind check reads behavior Z directly. The ledge probes use
transitionOffset for idle and offsetLedgeProbe for traversal. The fall
camera uses separate assignments like retail. No loaded bytes changed
outside the function and table. The private manifest still enables
the draft. All 154 entries preserve the 48 retail groups, with 120 changed
addresses. Trial409 matched 12899 / 26444 bytes and was superseded by trial421.
Trial409 gained 24 linked words and one exact table address via
explicit GET_HIT death branches and shared idle and fall exits.
Scans413–416 separated the glide timer assignments to align +0x5fa8
but lost the earlier run through RelativeZComponent. Left out.
No gameplay test.
Trial398 gained 91 linked words by retaining the local player flag and
checking isLocal before radar cancellation. All calls from +0x13f0
through +0x15ac align. Trial403 gained 15 more via the shared slide
exit in CROUCH and a grounded flag in GRAPPLE_PULL_VEHICLE. This
aligns the grapple pull sequence at +0x3070. No runtime test.
Trial389 gained 40 linked words. SLOPESLIDE shares the leaveGround
and returnToIdle exits. FALL loads health after PlayJumpLandSound,
shares one Z limit across both vectors and writes desiredCam once.
The input timer starts at 7, becomes 10 after SWING_FALL and still
becomes 18 on solid ground after 51 frames. No gameplay test.
Trial378 restores the retail JUMP_ATTACK check at +0x18d8 before
PredictLand and the interpolation exit at +0x1aa4. offGood is signed
16-bit in Hero.h. All four calls from +0x1910 to +0x1ac4 align, gaining
43 linked words. Scan380 did not improve the word count. No runtime test.
Trial360 moves the IDLE walk transition into prepareTransitionWalk.
Taunts still use the shared beginWalk exit. This gained 34 linked words.
Scans364–366 found a four-word delay into DEATH after the final taunt
walk check. Duplicating the walk helper for five estimated words in
scan365 was left out. No gameplay test.
Trial340 uses animSeqId directly in LOOK, restoring the copy at +0x6550
and gaining 45 linked words. Trial349 gained 21 more in GLIDE with
airborne and frames locals and a direct facing test. The s16 animation
locals cover CoreIdle(hero, 0) returns (0, 64, 66, 68, 78, 101) and the
other landing's sequence 14 and start frame 23. No runtime test.
Trial335 checks ready before the timer, puts GUI_PrintTimer first and
walks ten g_Hero entries by pointer. Gained four words and 27 bytes.
Scan327 retained the nop before the double-jump comparison at +0x5f80.
Trial319 combines grapple release into a boolean as at +0x30d4 and
branches directly on the grind lateral test. Gained 20 words and 60
bytes over trial304 at the cost of one more relocated table entry.
Trial315 trig scratch gained three words but lost ten bytes. Explicit
matrix stores in scan314 increased the frame past retail's 0x250.
Jump attack checks the animation frame first. Combo shares the walk exit
after taunt preparation. These changes gained 35 matching words. Case
reachability checks still pass. WALK now shares the fall exit. WADE
uses an explicit lower speed clamp (retail max.s, draft compare and
branch), gaining 69 words overall in trial297. Short-circuit network
health and separate HUD input and eligibility flags gained eight more.
Trial305 gained another three words but added an extra HUD null check
absent at retail +0x25c. No gameplay validation.
IDLE sets allowSpecial before CoreIdle and checks cycling before clearing
firing. The slide and leaveGround exits share transitions to states 120
and 6. The first 19 IDLE calls align through +0x734. The taunt sequence
that follows is still up to five words early.
CHARGE uses a local bounce test. Both camera resets and the walk target
rotation check align. IDLE_TO_POS shares the returnToIdle exit with
PULLSHOT. The ledge trial274 gained one word but lost a byte overall
and was not applied. Use trial285 for comparisons.
GRIND now checks the rising animation window before descent as retail
does. The relative Z, peak, landing prediction and both ScaleAnim calls
from +0x3ca0 to +0x3dec align. GetPathPoint and CheckGrindAtPos remain
three words late. Keep the 0x250 frame. Trial256 grew it by 16 bytes.
JUMP computes the landing start before the speed test. The conditional
for animation IDs 12 and 13 preserves both retail comparisons. The fall
test uses strict distance > 1.25f. Charge jump shares the bailout exit.
glideTime matches the signed 16-bit minTimeToGlide field. Calls from
+0x58ec to +0x5be0, +0x5e9c, +0x5eb0 and +0x5f68 align with retail.
GLIDE uses retail's strict distance < 0.4f when off ground. The walking
dust call precedes the idle call. FALL reloads direction for scaling and
keeps a separate step for the probe.
WAIT_FOR_RESURRECT computes seconds and hundredths before msg_string.
This gives hero retail's s3 across the function. The initial remote
return already excludes nonlocal players at the first radar check.
No calls intervene. Keep later local checks after calls. Trials 215,
217 and 218 did not improve the grapple or idle paths.
QUICKSAND and DEATHSAND use local timeout checks. LAVA_DEATH uses
transitionSunk. Using that helper for all three lost alignment. Both
Warp calls and the teleport PlaySound call are at retail offsets. SKID
pad calls are one word late. PULLSHOT shares the idle exit at the timeout.
SWIMSURF shares a zero vector for both Z updates. JUMP_ATTACK uses
integer landFrame and max.s. WALK tests stickStrength > 0.85f as in
retail. WADE stores both length intermediates in shared scratch.
GET_HIT selects lava (123), skydive death (118) or ordinary death (57)
before one transition. LOOK uses an integer animation rate like retail.
The linker leaves four zero words between the return delay slot and
the next function. The extra virtual site is the grind turn. Retail
branches to the shared call at +0x668c, while the draft calls locally.
All three walk checks now use retail's strict 0.22f < stickStrength.
Idle taunt exits go directly to finish. The separate death-height state
calls and direct taunt exits reduced the call-site difference by two.
The double-jump branch now compares mayaFrm < 37 before Delt. The two
taunt walk checks share a state change. The fall escape probe uses qInvSqrt
and reloads the rotated vector. Linked paths5 analysis now agrees on call
counts and tracked state arguments for each group and the prelude. There
is one extra virtual site overall. This does not check all predicates
or side effects. No runtime test.
IDLE starts 11 words early, GRIND 3 early, DEATH_FALL 8 early and
ELECTRIC_GET_HIT 3 late. SWIMSURF, CHARGE, QUICKSAND_SINK, GRAPPLE_PULL,
FALL and JUMP now start at retail offsets. The radar paths precede co-op
respawn. WALK shares the ordinary jump destination and both charge camera
resets use transitionResetFps. The taunt case preserves both walk probes.
The ledge probes snapshot the position before FastAddRots. Shared jump
dispatch, retail min/max operations and the length scratch vector align
the calls from GetJumpPeak at +0x55c0 through ScaleAnim at +0x5890.
The stack is 768 bytes vs 592. Sharing the two scratch vectors in all
three length helpers gave a 592-byte frame but overflowed the function
by 11 words, including with s128 references or pointers (s123-s125).
The grind search retains six saved floats
vs three. Moving the angle into a GPR and using vecFromBits for 48.f
cut two saves but hurt overall alignment. Moving attackJump into the glove
case saved 77 words but shifted most cases. Try pairing the shorter taunt
paths with the retail prelude. Avoid pinning hero across the entire function.

DoBehavior now uses the grind direction helper for particle emission and
low-speed recovery. The four GetPathPoint calls and both angle calls through
+0x1534 align. The explicit lean branches now keep the virtual attachment call
in order. The previous draft matched all 222 static calls in order.
Sharing the speed cap across fall, death fall and skydive now lets GCC
merge AddGravity and RelativeZComponent sites. All 43 case groups retain
the retail reachable call counts by target, including virtual calls.
WALK_TO_POS now stores distance to ideal thrust before choosing speed,
and keeps the goal vector across FastArcTan. SKID_TO_POS uses the shared gravity tail and stores the dot product.
Restored both missing motion clears in PULLSHOT_ATTACH/PULLSHOT_PULL
and GRAPPLE_SHOOT. Linked stores at +0x2de8 and +0x2f50 use zeroed
registers at Hero+0x130 between ThrustModeAccel and ApplyTaper.
All 43 case groups still agree on reachable calls. GRAPPLE_PULL now keeps the vector of ones across the intervening calls
as retail does. GRAPPLE_PULL_VEHICLE was missing distToTarget at 0x1eb0.
The draft now computes the distance before constraining movement, verified
swc1 at +0x3584 vs retail sw at +0x35b0. No change outside function/table.
Combined the retail throw flags and separate Turn paths with grapple,
ledge and bounce vector changes. Linked swing, jump attack, throw attack,
jump bounce and skydive now start at retail offsets. Checked 154 entries,
43 groups and reachable call counts. 91 entries still differ in address.
The draft is 12 bytes shorter than the function. Keeping fall speed in
$f0 and the sound owner in $16 brings glide within one word. Restoring
the camera condition as a byte reduced overall matches. The f22 fall/hit trials did not improve global alignment. Surface
swimming now uses a signed bubble count and sin/cos scratch stores.
Idle surf clears thrust in the retail branch-likely delay slot at +0x670.
The sw24 changes gain 105 matching words. The gd28 trial restores grind length scratch stores, the proximity
dot product scratch store and a vector copy in the ledge probe. Net gain
38 words. The glide35 trial gained another 110. Carrying fallMotion into
the shared cap eliminates the extra register copy. Skydive and glide
start at retail offsets. The byte camera condition now helps with the
revised quicksand calculation. Glide matches 120 of 136 retail words.
Quicksand starts one word late. The wat40 trial removed two volatile reads and restored both
drowning vector copies (+9 words). The pp36 thrust stores gained four
more in the combined link. The shared Turn trials pp37-39 shifted later
states. Charge ch47 now rereads CollMobyList[i] after crate and morph
checks. Verified the scaled velocity is stored with sqc2 and reloaded
with lq into $8 for damage. Avoid ch46, which kept a 128-bit vector in
$s0 across calls. Rail centering preserves the delta across AccelDelt in $16 with
a separate VU spill. The rail50/51 direct gravity variants merged
GET_FLATTENED (index 142) into another case, only 42 groups. Reject
those even if calls match. update53 preserves 43 groups and gains two
words by keeping the slope turn and thrust stores in retail order.
The ch54 center reload trials did not improve the total. Grind gd56 initializes particle velocity before the XYZ merge.
The linked code zeroes sp+0x100 before loading it and writes Z and W
before SpawnPart_025. The hand gadget test excludes ID 14 as in retail.
The apparent missing glove field read at 0x2ed0 is through a copy of
the Hero pointer. gv59/60 inlining trials did not improve the match.
DoBehavior differs in 8531 bytes, 2519 complete words. Next check
the grind ramp and path linking branches for remaining logic differences.
The separate acceleration reads mirror retail. The ramp angles use scalar X/Y deltas. Retail moves the X
and Y lanes separately and updates position in XY only on centering.
The new helper follows those stores. Restored the rail height clamp with vecMaxZ and the
grind-attack origin store. Next review the movement past the falling states.
Swing-fall must copy Hero::rot into the local before both AccelDeltAng
calls. Verified lq from 0xb0 and sq at sp+0 in the linked draft. This fixes
an uninitialized local with no change to word count. The active version
still differs by 2519 words.
Both 154-entry switches preserve the retail grouping (43 and 48 destinations).
Linked reachable calls agree per state. Transitions has five additional
virtual call sites with the same reachable state-change arguments.
The enabled link changes no loaded bytes outside the three functions and
two tables relative to the disabled link. The strict checker reports
NONMATCH for both builds and records table bytes and differing words.
Private artifacts in build/guber-work are ignored. See pending25/private.yaml,
reset25/s18/best.block, rootbeh/update56.cpp, trans25/trial5.cpp and
trans25/cfg3.py. The latest links use the refreshed game root without the old
private declaration edits. The live draw.cpp at that snapshot needed
a private manifest entry for game/draw BuildOcclVisibility, section
.game_BuildOcclVisibility.rodata [0x003cffd0,0x003cffe4). The 20 bytes
match retail. No change made to Claude's draw registration in the repo.
The isolated audit61b with CPLUS_INCLUDE_PATH set to code/include and code/game passed the development checks (exact matching
NONMATCH, boot host tests skipped). The formatted opt-in rebuild reports
399 compiled, 0 retained, 18 tables, 37719 module bytes and 267 table
bytes differing. Only DoBehavior has a shorter compiled size.
These are static checks only, with no gameplay validation.

## December 25 — five active fallbacks

Troy authorized logic-equivalent C++ within the original slots for this
Guber pass. Byte differences are permitted. All other rules still apply.
Earlier instructions to keep these six drafts disabled are historical.
The default sources now have 394 compiled functions of 399, 74 debris
entries and five active INCLUDE_ASM entries. Remaining work is ResetHero,
FUN_005185d0 (HandleDamage), DoBehavior, Transitions and FUN_00542168
(GB_UpdateGameController). The last one still has a disabled draft.

| Compiled function | Entry | Size / slot (bytes) | Differing bytes | Calls |
| --- | --- | ---: | ---: | ---: |
| HandleGadgetSwitching (FUN_00516c30) | 0x00516c30 | 3764 / 3768 | 58 | 56 |
| RelativeZAngle | 0x00523b40 | 1664 / 1664 | 241 | 3 |
| mpFPSCam_NetTargeting | 0x00526520 | 2068 / 2072 | 8 | 10 |
| DoBehavior_Swing | 0x0052d598 | 3056 / 3056 | 40 | 17 |
| GB_GameControllerEndGame (FUN_00544548) | 0x00544548 | 3796 / 3800 | 87 | 15 |
| GB_GetResurrectionSpot | 0x005459b8 | 3972 / 3976 | 102 | 16 |

The 8 bytes at 0x00526518 are an orphaned epilogue. ResetHero references
0x00526520. Split the inventory and linker slot at that address, keeping
the prefix exact with JUNK_ASM. No slot grew. Registered the 14-entry
gadget table at 0x003d3d90. All 15 compiled Guber tables match retail.

The paired private links changed no loaded bytes outside the six functions.
All 117 call targets match in order. The camera and swing differences are
instruction order. In the gadget paths gadgetType is already zero at the
changed hacker checks and request is nonzero when converted to true.
EndGame uses different team-stat base offsets and moves a nop across the
display registration block. Resurrection changes address formation and
instruction order. The angle384 version replaces the old scalar assembly
draft. An instruction expression trace of the first rotation block found
the same six stores and accumulator with different temporary registers.
These are static checks. No emulator or multiplayer session was run.

Private build in projectryno-svo75 under /tmp/guber25-vx7uf4nw. Scripts
and comparisons are under ignored build/guber-work (root25, audit25b.py,
check25b.py, trace25.py). Run TESTS/check_guber.py with --report to see
per-entry differences. It still exits NONMATCH for any differing bytes,
after checking the inventory, sizes, retained bytes, padding and tables.
536 differing bytes across 238404 Guber bytes. check_guber_layouts.py
passed 674 layout checks and 18 bitfield vectors. tools/verify.py dl
--no-build passed the development checks including layout and progress
with CPLUS_INCLUDE_PATH set to the private code/include and code/game.
Strict global result NONMATCH, 1590 changed bytes in registered slots.

Root build caveat. The isolated baseline and candidate used the same
private declaration fixes for FastSin, FXU_SetupRingStripVerts and the
five new mobyutil MB_* registrations. A retry with the unmodified root
snapshot still failed to link FXU_SetupRingStripVerts. The audited ELF
was restored byte-for-byte. Claude's live root files were not edited.
Repeat the full build once the root registrations are settled.

## December 24 targeting, gadgets and resurrection

Eleven active fallbacks (388/399). Claude owns game root. All four
changes are guarded. Leave switches off for normal builds. No shared
manifest, symbol or build changes. Scratch paths under build/guber-work.

Private resurrection builds, December 24

* The live GB_GetResurrectionSpot draft is still p236-0, 472 words
  different. The first linker check of spotDec24/p675-0.cpp
  with the header substitutions in link676.py. It matches 612 of 993
  words (381 different), with all 16 calls in order and no LOAD changes
  outside the slot. The private default link restored the baseline.
  Automatic review rejected writing an earlier nonmatching version to
  GameController.cpp. Keep the live fallback. No private link from
  link666 onward writes the candidate to the live file.
* p664-0 with link666 reached 403 differences. Use the three shared
  vecSinCos calls and preserve the zero float through all three rows.
  The earlier p658 experiment used raw paired VU operations. Avoid it.
  The two sphere branches need distinct load/add forms to prevent GCC
  merging their calls. p668 recovers the radius transfer with the bits
  in $7, a C++ copy to $3 and a single qmtc2. p670 uses the same-file
  GAME_GP_DATA definition from game_section.h for D_220E50. The
  extern form emits an extra lui. p674 and p675 restore the branch
  delay slot and final rotation copy. Only +0xee8 and +0xef0 differ
  from +0xec4 to the end. p677's direct vmove made that region worse.
* Camera language comparison c977.py compiled a reduced candidate loop
  with EE GCC -x c and -x c++ using the same flags. Both .text sections
  were 224 bytes and identical. The reduced loop puts the blend store
  in the branch delay slot, so it cannot establish full-function parity.
  fps978 tested C-style declarations in the complete C++ draft, still
  two words off. No language or default build changes.
* Swing s981 reproduced the 11 differences of s536. s982 variant 32
  loaded radialGain before vecStore, fixing +0x988/+0x98c but swapping
  +0x990/+0x994. s984 and s986 varied the damping and speed reference
  without a net win. Keep s536. radialSpeed is passed by reference.
  sw987 and sw988 varied the matrix register assignments. sw990 tested
  2,000 combinations of statement order and pins. Best still 11 words
  off. The live guarded draft already frees my and nz from s536.
* Best linked scratch result is spotDec24/p969-0.cpp with link971.py.
  955/993 words match, 38 differ. All 16 calls match in order.
  No outside LOAD changes. Private baseline restored. Keep private.
  p968 variant 48 computes entry before saving idx and uses candidate
  for the test and cuboid lookup. That fixes +0xc54. p969 cleans it up.
  sp951.py -da dumps show the repeated controller high half as pseudo
  904 in lreg. greg reloads it using $2 through $4. p961 variant 8
  passes zero and sx directly into wordsMergeLow, making GCC reload
  through $6 at +0x19c but losing more words in the matrix setup.
  p963 tested subsets up to three direct float inputs without a net win.
* Earlier linked scratch result is spotDec24/p949-0.cpp with link950.py.
  954/993 words match, 39 differ. All 16 calls match in order.
  No outside LOAD changes. Private baseline restored. Keep private.
  p942 variant 44 pins the settings pointer then n in $2 and tests n
  while counting down left in $5. This matches +0x758 through +0x790
  (link943, 40 differences). p944 uses a controller pointer in $2
  before the ranking loop, removing one more difference and a volatile
  read. p949 frees top and cleans up the ranking block. The remaining
  four differences in +0x638..+0x654 involve the controller high half.
* Earlier linked scratch result is spotDec24/p931-0.cpp with link932.py.
  950/993 words match, 43 differ. All 16 calls match in order.
  No bytes changed outside the slot and the private baseline was restored.
  p929 separated the ranking cursors from their bases. p931 pinned
  friendlyNodeCount and the node iterator to restore the earlier loops.
  This fixes +0x684 and +0x690 compared with p915-0 (link916).
  Keep private until exact.
  p908 showed that freeing whichPt restores the -1 at +0xc48.
  p914 variant 75 removes 41 pins in combination (150 down to 109).
  p915 cleans the nested home node selection and uses sizeof(s32)
  for both offsets. See p917.diff. p904, p905 and p907 did not
  improve the base and node address calculations.
* Earlier linked scratch result is spotDec24/p901-0.cpp with link902.py.
  947/993 words match, 46 differ. All 16 calls match in order.
  No outside LOAD changes. Private baseline restored. Keep private.
  The GCC dump in fps891/dir identifies GCSE insn 5228 moving the
  Paths high half into the player loop in p886-3. p897 shares the
  address across the mine count and index reads. p901 uses a u8
  pointer to Paths, adds 0x3f8 at both sites and restores the normal
  signed halfword load. No base or count pins. See p903.diff for
  +0x3c8/cc/d0 and +0x400. Retail keeps the high half in $19 while
  p901 keeps the full Paths address there. p899 did not improve the
  ranking setup.
* Earlier linked scratch result is spotDec24/p889-0.cpp with link890.py.
  937/993 words match, 56 differ. All 16 calls match in order.
  No outside LOAD changes. Private baseline restored. Keep private.
  p879 pins j and row, initializes k and stride before checking
  the mine count and uses a volatile signed halfword read. The
  compiler uses lhu and sll in place of lh. p889 formats this loop
  and removes the nextPlayer, stride and boxes pins (p888 variant 84).
  See p880.diff. Alternative p886-3 matches the loop branch through
  exit but hoists the Paths high half into the preceding player loop.
  It shifts that loop and is worse overall. Don't promote either.
* Earlier linked scratch result is spotDec24/p869-0.cpp with link873.py.
  932/993 words match, 61 differ. All 16 calls match in order.
  No outside LOAD changes. Private baseline restored. Keep private.
  p865 declares bestScores then bestPicks immediately before self.
  p867 reuses bestPicks for pick and bestScores for scoreBase.
  p869 reads the outer settings pointer through a volatile reference.
  p872.diff shows seven remaining ranking setup differences. The
  moving pick and fixed pickBase use the opposite sources at +0x684
  and +0x690. p871's controller pointer did not improve this.
  Camera fps861 reproduced two differences. fps860, fps862 and
  fps863 tested nextCount, loop increment and a volatile comparison
  result without improving the schedule. Keep fps497.
* Earlier linked scratch result is spotDec24/p857-0.cpp with link858.py.
  921/993 words match, 72 differ. All 16 calls match in order.
  No outside LOAD changes. Private baseline restored. Keep private.
  p849 tests the shared low merges. p850 matches +0x838..844 using
  the D25 adjacent constant loads with one pextlw. p851's separate
  unit constant did worse. p852 removes all four pins in that group.
  p853 and p854 did not improve +0x8fc/900, +0x918/91c or +0x94c/950.
  p857 uses p856 variant 54, vecFromBitsFree for height and five
  fewer pins for the collision ray. +0xe74/78 remain reversed.
* Earlier linked scratch result is spotDec24/p846-0.cpp with link847.py.
  917/993 words match, 76 differ. All 16 calls match in order.
  No outside LOAD changes. Private baseline restored. Keep private.
  p838 saves after in $13 before remaining takes over $5. p840
  reads the first hero before center. p842 uses an unpinned heroes
  pointer. p844 keeps the point byte offset in $2 and saves an
  unpinned copy for the post-loop selection. p846 formats that loop.
  Eight fallback search differences remain at +0xc28/34/3c/44/48,
  +0xc54/70/7c. The exit through +0xd0c matches. See p845.diff.
* Earlier linked scratch result is spotDec24/p830-0.cpp with link831.py.
  909/993 words match, 84 differ. All 16 calls match in order.
  No outside LOAD changes. Private baseline restored. Keep private.
  p819 caches settings in $20 and computes nextIndex before reusing
  $5. p821 initializes j before nextIndex. p826 uses offset in $2
  and declares pt before score. p830 keeps the inner dm pointer
  unpinned and removes the volatile read. The insertion loop through
  +0x740 matches from +0x694. Remaining setup includes the high half
  in $23 instead of $24 and copies of the moving top/pick pointers
  instead of the original array bases. p825 pins the originals but
  disrupts the earlier loops. p828 and p829 do not improve the score.
* Earlier linked scratch result is spotDec24/p816-0.cpp with link817.py.
  902/993 words match, 91 differ. All 16 calls match in order.
  No outside LOAD changes. The private baseline was restored.
  p807 orders the inner mine locals i, absent, cubeBase, unit, sp, pt.
  p808 uses an unpinned j and a separate nextPlayer in $14. Start
  rows inside the outer loop and pin the inner base to $9. p810-3
  improves the loop head but adds two words at the exit, see p811.diff.
  p814 orders team, j, curPt, data, curScore. p816 declares last
  immediately after pt for the team spawn loop. +0x500..0x5ff match.
  Use the private draft only. Clean up the nested mine loops before
  promotion.
* Earlier linked scratch result is spotDec24/p804-0.cpp with link805.py.
  889/993 words match, 104 differ. All 16 calls match in order.
  No outside LOAD changes. Default baseline restored. Keep private.
  p793 pins the radius transfer output to vf3. p797's shared helper
  loses the transfer from $3 and shortens the slot. p794 delays the
  end pointer until after both stores, caches the cuboid pointer
  between stores and uses vecLoad for the first probe. p796 puts
  the byte offset before the base. link798 verified 112 differences.
  Only the +0xe74/78 swap remains from +0xd80 through return.
  p799 names the 40.0f range just before reading distance. p804
  orders the unpinned locals absent, current, unit, sp, pt, end.
  +0x2a8 through +0x3bf now match. Keep unit and absent unpinned.
* Earlier linked scratch result is spotDec24/p790-0.cpp with link791.py.
  869/993 words match, 124 differ. All 16 calls match in order.
  No outside LOAD differences. The private baseline was restored.
  p789 puts both sphere transfers after candidate and before extra.
  p790 uses vecFromBitsFree for vf2. The second path needs the
  single qmtc2 output pinned directly to vf4. Both shared variants
  lose that register. +0xd80 through +0xe13 match. Keep private.
* Earlier linked scratch result is spotDec24/p776-0.cpp with link777.py.
  864/993 words match, 129 differ. All 16 calls match in order.
  No other LOAD bytes changed and the default baseline was restored.
  p775 uses index * 4 plus the EE base address for both selectedPoint
  expressions. p776 pins the data pointer in $3 and reads the team
  and base pointer through volatile references. Clean up the nested
  node condition before promotion. p774's explicit next index in $13
  made the fallback search worse. Keep this draft private.
* Earlier linked scratch result is spotDec24/p766-0.cpp with link768.py.
  861/993 words match, 132 differ. All 16 calls match in order.
  No other LOAD bytes changed and the default baseline was restored.
  p759 and p761 shifted the Paths load into the previous loop.
  p762 uses separate single VU operations for the normal copy to vf4
  and square to vf1. p763 assigns position in each sphere path and
  owner before the elevated store. p765 reads the scaled radius early.
  p766 caches Cuboids in $2 before the collision ray and uses vecCopy
  for start. See p767.diff for remaining differences. Keep private.
* Earlier linked scratch result is spotDec24/p756-0.cpp with link757.py.
  845/993 words match, 148 differ. All 16 calls match in order.
  No other LOAD bytes changed and the private baseline was restored.
  p743 follows the prototype's descending score/pick pointers.
  p744 saves the source pointers and the inner loop's DM_DATA.
  p745 keeps the two array bases apart from the insertion cursors.
  p746 reverses the declarations of dstPick and dstScore, and p749
  uses sizeof for the EE byte addresses. This matches +0x694..0x730.
  The outer count load still needs to use $20 and the index $5.
  link750 confirmed 152 differences. p751 adjusts the countdown
  after MB_rand and p756 moves the negated cosine product earlier.
  Keep the scratch candidate separate until the slot matches.
* Earlier linked scratch result is spotDec24/p740-0.cpp with link742.py.
  807/993 words match, 186 differ. All 16 calls match in order.
  No other LOAD bytes changed and the private baseline was restored.
  Direct qmtc2 operands improved the vertical collision probe.
* Earlier linked scratch result is spotDec24/p735-0.cpp with link739.py.
  801/993 words match, 192 differ. All 16 calls match in order.
  No other LOAD bytes changed and the private default baseline was
  restored. link739 refreshes the isolated mathfunc_inline.h from
  the workspace because the private tree lacked vecFromBitsV0Free.
  p730 repeats the team destination offset calculation for local
  respawns. p731-735 restore the direction store, trig inputs and
  vector normalization. +0x9dc through +0xbb7 now match. The main
  remaining region is the ranking loop, +0x654 through +0x744.
  p741 did not improve the probe further.
  fps728 and fps729 tested aggregate copies and a volatile counter
  in the camera function without improving on fps497.
* Earlier linked scratch result is spotDec24/p723-2.cpp with link724.py.
  762/993 words match, 231 differ. All 16 calls match in order.
  No other LOAD bytes changed and the private baseline was restored.
  Use p721's unpinned outer player counter. In p720 the inner pt
  clobbers the outer j in $6. p721 keeps j in $3 and saves the next
  player in $14. The mine row in $13 survives the score loop. p722
  caches the first team comparison and retains subsequent reads. p723
  uses a countdown to initialize the top score and pick arrays.
  p716, p718 and p726 failed to improve the insertion loop. Its
  retail shift uses two descending pointers while GCC generates a
  third address for the previous entries. Keep the fallback active.
* Earlier linked scratch result is spotDec24/p711-0.cpp with link712.py.
  721/993 words match, 272 differ. All 16 calls matched in order.
  No other LOAD bytes changed. The private default baseline was restored.
  p704 uses an EE integer cursor and memcpy for the same final load
  as the end-game loop at +0xe8c. Here the preload at +0xcd8 reads
  ObjectList on the last iteration. Never dereference the discarded
  word. The whichPt pin in $20 also repairs the prologue. p705-707
  adjust the cuboid and hero registers. p708, p710, p711 recover
  +0xb30..0xb93 by splitting the heading inputs and the lift vector.
  Shared wordsYzx and vecFromBitsFree lost the fixed registers there.
  p714-0 saves one more word at the node lookup in object tests only.
* Earlier linked scratch result is spotDec24/p700-0.cpp with link701.py.
  663/993 words match, 330 differ. All 16 calls match in order.
  No other LOAD bytes changed. The private default baseline was restored.
  The raw retail word at +0x340 and +0x494 is 0x4b000060, vaddq.x.
  The old spotDistance comment about all lanes is incorrect. Use
  qWait() and qRead() and remove that helper as link701 does.
  p691 uses an ascending i in the mine loop. Read the scalar before
  storing temp[1] so the store can fill the branch delay slot.
  p698 scopes the score end pointer inside the non-null hero branch.
  p700 puts current and end between pt and sp. Remaining work includes
  mine setup at +0x3c4, ranking at +0x654 and the fallback search.
* Earlier scratch result is spotDec24/p682-0.cpp with link686.py.
  615/993 words match, 378 differ. All 16 calls matched in order.
  No other LOAD bytes changed and the default baseline was restored.
  p678-0.cpp has 379 object differences, unlinked. Moving pt and score
  inside the j loop gets the outer test at +0x654. The ranking shuffle
  still needs two descending pointers and the j+1 bound. p679 did
  not improve this. p680 and p681 tried explicit descending pointers
  and base aliases. p684-0 gets the unsigned gameRules test and the
  64-point loop closer but regresses the mine lookup. For another
  private check start from link686.py.
* Camera fps640 and end-game eg642 through eg648 did not improve the
  linked drafts. The prototype's if/goto dispatch scored two words
  worse than the switch. Keep the switch.

Follow-up object tests (no promotions or new linked results)

* fps625-627 and fps632 tested pin lifetimes, separate candidate array
  pointers, split exits and do/while loops. Keep fps497. The slti and
  swc1 at +0x5b0/+0x5b4 are still reversed.
* gadgetDec24/g628-631 tested request booleans, desired slot pointers
  and hacker conditions. g630's constant true drops a word at +0x9a4.
  No improvement on g621's 21 differences. Use linked g621 below.
* swingDec24/s633-636 tested radialGain before the behavior store,
  explicit speed pointers and radialDamp loads. s634 variant 96 fixes
  +0x988 but swaps +0x990/+0x994 (speed address and damping load).
  Still 11 differences. Keep s536.
  sw770 and sw771 tested volatile radial gain, move stores and the
  speed pointer in $5. sw772 and sw773 tested normal load scheduling
  and trig register transfers. None improved on s536.

int211 integrated gadgetDec24/draft3.txt and spotDec24/candidate.txt
(final37.cpp). The private default build reproduced all baseline LOADs.
audit212 compared the full nonmatching spans of all 11 active assembly
functions against retail. They match with the switches off. This does
not count any draft as a completed decompilation. Gadget padding and
all 14 table entries match separately. git diff --check passed.

* GB_GameControllerEndGame now matches 907/949 words. link560 verified
  all 0xed4 bytes at 0x544548. There are 42 differing words (87 bytes).
  All 15 call targets agree in order. Calls at +0xe0c and +0xe24 are
  four bytes early. The entire +0xe08..e44 sequence matches at -4.
  The nop is at +0xe44 instead of +0xe04. Keep the safe EE cursor
  and do not insert padding. No table. No differences outside the
  slot. The private default LOADs were restored before updating source.
  eg785 and eg786 tested separate base and count aliases and pinned
  result pointers. eg787 varied the suicide and death loads. eg788
  varied local and active player pointers. None improved on end556.
  Use end556/linked.cpp, with four extern arrays at header offsets
  0x410, 0x810, 0x500 and 0x4b0. The EE assembler rejects the .extern
  for a sized array at a symbol offset, so omit the first dimension.
  These are addresses inside mpGameOverData, with no new storage.
  Pinning settings is unnecessary. Keep the checked source pointer
  for strcpy, never clobber it with the destination. eg548 recovered
  the first name copy. link551 had 49 differences. eg556 variant 57
  also removes the temporary arrays and pins the local flag base.
  Use end556/FUN_00544548Best.diff for instruction order only. It
  masks three differing relocations at +0x140, +0x27c and +0x368.
  The compiler hoists the numPlayers base into $23 instead of the
  report base. Remaining clusters are the team index stores, local
  flag and hero addresses, the +0x994 pair and the switch exit.
  The earlier link394 had 82 differences. Keep the g_Hero[i] read
  immediately after GetJuggSafeTeam and before the playerTeams store.
  eg566/567, eg578 and eg581 tested count aliases and explicit bases.
  eg578 variant 224 gains one masked word but loses the typed index
  access. Check relocations before relying on this candidate.

* RelativeZAngle has two distinct results. The guarded Hero.cpp draft
  differs in seven words but still uses grouped assembly and scalar
  arithmetic/stores. Do not promote that version. For the cleanup use
  angle384/RelativeZAngleBest.cpp and its .diff. link385 verified
  348/416 words in the 0x680-byte slot (68 differences, 241 bytes).
  All three calls agree, no outside differences, default LOADs restored.
  No table. angle384/linked.cpp is the exact tested function body.
  a372 split the mfc1 pair. a375 and a376 separated the first matrix
  groups including the hidden scalar add. a378 restored the early
  comparison with nonvolatile helpers. a379 bound high0 to $6.
  link381 checked 73 differences before a383/384 improved two matrix
  schedules. The prologue and first matrix account for 44 differences.
  The other three clusters have 6, 6 and 12. Keep the older guarded
  source for reference until the cleaner candidate improves on it.

* Hero.cpp func_00526518 is the prototype mpFPSCam_NetTargeting.
  ResetHero references 0x526520, eight bytes after the slot begins.
  The previous return and its delay end at 0x526518. No incoming
  references to the orphaned stack restore and nop. Keep the prefix
  in the same section. DynamicNetBogeysList resolves to CollMobyList
  plus 0x240. Retain the retail 0x10c2 exclusion and both wait loops.
  Current camera source is fps497/linked.cpp. link498 checked 515/517
  body words against retail (2 words or 8 bytes differ). Prefix and
  all ten calls including offsets exact. No outside changes. Default
  LOADs restored. No table. Diff in fps497/view.txt is body-relative.
  The earlier checkpoints link439, link445 and link453 were 82, 61
  and 52 words off. fps440 uses a signed 64-bit transfer of the scale
  bits. fps447 uses vecSum3SelfFree and vecToGpr for the retry.
  fps450 matches the opening allegiance test. fps459 moved candidates
  after CollLine_Fix, freeing the saved register. fps460 reads from
  cam.pos before computing pointOffset. fps461/462 removed extra pins.
  Keep the reverse unit unpinned across the collision call. A fixed
  vf4 can lose the spill and shrink the frame by 16. The EE integer
  cursor was replaced with direct indexing in both loops. fps493
  uses a quadword access to points[count]. fps494 indexes points[i].
  fps496 makes only the targetOne read volatile. link489 was 11 off.
  Only slti and swc1 remain reversed at +0x5b0/5b4. fps503/dir holds
  the -da dump. Store 1803 precedes compare 1814 in both sched passes.
  The prototype at Hero.cpp:23027-23044 confirms three arrays and
  a limit of 16. fps521 directly binding SQ, fps525 inlined factor
  updates, fps532 moving best and fps534 using s128[] all failed to
  improve the ordering. Keep the indexed vec4 arrays. fps571 variant
  160 and fp574 show that even when the compare precedes the blend
  store at combine, the first scheduling pass reverses them.
  fps474 pinned the points base and mask for CollLine_Fix.
  fps476 loaded the current position via its GPR.
  fps481 used a byte cursor for the blend offset. link463 was 17 off.
  fps464 split stack locals and fps465 tried wide points bases.
  Reusing a named points base across loops hoists it across calls.
  Earlier fps425/func_00526518Best.cpp and view.txt. link426 verified
  382/517 body words exact, 135 differing words (446 bytes), ten calls
  in order, two prefix words exact and no differences outside the slot.
  The default LOADs reproduced the baseline. No table. link420 had 154.
  fps417 moved the first close flag to $3 and made the retry scratch
  store nonvolatile. fps418 delayed the hero pointer until after the
  target square. fps424 splits accSum2 and accAddZ around the blend
  reset. fps425 places the hero distance read before the scratch store.
  +0x078 through +0x220 now match including the call at +0x1d4.
  The call at +0x680 remains one word late. There are 62 differences in
  +0x600..6ff and 22 in +0x700..7ff. Retail decrements the candidate
  byte offset in $16, index in $17 and point address in $19 separately.
  link416 supersedes fps210. The guarded camera body now matches
  320/517 words. Exactly 197 words differ (635 bytes). All ten calls
  agree in order, both prefix words match, no outside changes and
  default LOADs restored. fps415/func_00526518Best.cpp and view.txt
  correspond to this draft. Offsets in view.txt start at 0x526520.
  fps408 changed only the first wait to != -1. Keep the second >= 0.
  fps410-413 reuse work.one, use the mtx3 pointer for the second and
  third rows, and split distance and scale. fps415 removed redundant
  register bindings. accAddW changed the destination vector and
  vecMul4 overwrote its first operand so the two single VU operations
  remain. fps402-403 explicit reverse cursors made scheduling worse.
  fps207 and fps210test reached 242 different words out of
  517 after the prefix. Exact size and ten call encodings in order.
  Calls at +0x1d4 and +0x680 are one word late. No differences outside
  the slot against the private baseline. For an opt-in link register
  func_00526518 in the private manifest only and split. restore108
  restored private config and checked all default LOAD segments.
* Hero.cpp HandleGadgetSwitching now matches 919/941 words. link620
  verified 22 differing words. All 56 call offsets and targets match,
  as do the padding word and 14 entries at 0x3d3d90. No changes outside
  the slot. Default LOADs restored. Current source is gadgetDec24/
  g621/linked.cpp. Use g621/r2.cpp for scans. link783 verified
  920/941 words, all 56 call destinations and offsets, padding and all
  14 jump-table entries. No outside LOAD differences. Baseline restored.
  The guarded Hero.cpp text matches the linked candidate. g778-782 and
  g784 tried request constants, the zero-index test, alternative slot
  pointers and separate store expressions without further improvement.
  g585 separated oldAssGadget, doWrench and hudSlots from switchTemps_t.
  Keep these three nonvolatile locals in that order. g594/595 removed
  ten unnecessary register pins. link597 verified 33 differences.
  g602/604 keep the desired ID and XOR in $2 after FastDecTimer,
  fixing all five words at +0xad4..ae4. link610 verified 28 left.
  g611 and g615 use switchZero for the hacker and grind tests. Keep
  the five adjacent grind and swing conditions together. g617 captures
  the pending request before reloading the ID and reads g_gameType
  before testing for 20. Remaining groups are +0x174/178/180, six
  words at +0x3a8..450 and thirteen words at +0x9a4..a1c. g621 variant
  8 improves operand order at +0x9ac with a byte offset instead of an
  array index. This is the one change from g617 in the current draft.
  See gadgetDec24/NOTES.txt for the isolated MF_CheckSpawnPoint fallback.
  Earlier draft gadgetDec24/g363/r2.cpp had 891/941
  words exact. link326 verified 101 differences using the typed
  bootSettings.FirstPersonModeOn and HeroSave.lastEquippedGadget
  fields. link330 verified 94 after reusing gadgetForSwitch for
  equippedTime and the hacker ID. link337 verified 86, all 56 calls,
  padding, all 14 jump-table entries and no changes outside the slot.
  The private default build reproduced the baseline after each test.
  link345 verified 56 differing words, all calls, table and padding,
  no changes outside the slot and identical default LOADs. Separate
  HUD and restore owner locals in $16 avoid extra saved pointers.
  link364 verified 50 differing words after binding switchZero to $0.
  The table, padding and 56 calls match. No outside changes and the
  default LOADs match the private baseline. g365 tried splitting the
  source, clear and set pointer updates without improvement.
  The volatile HUD clear
  keeps the branch at +0x9a0. The desired pointer in $6 gives the
  retail comparison. Keep the mode check in the else block so its
  load fits the +0x9bc delay slot. g338 did not improve this block.
  link305 verified 120 after matching the save comparison and address.
  link312 verified 109 and link320 verified 106 (835 matching words).
  All 56 call encodings, table and padding exact. No changes outside
  the slot. The default LOADs reproduced the baseline after each link.
  g322.cpp and g322.diff under gadgetDec24 reflect the 106-word draft.
  Standalone reports 105 differences due to relocation masking. A
  pinned sizeof(Gadget) gives the original multiply register for
  restoring, detaching, starting the second animation and setting
  state. g308, g310 and g319 tested the stride and helper placement.
  Using the helper for the restore too changes the inlining decision.
  Only +0xd7c..0xd88 and +0xe78 still differ after +0xd70.
  gint112 confirmed default LOADs identical to the private baseline.
  g219 and g220 reduced five differences at +0xaac through +0xac4.
  Use the typed Gadget pointer pinned to $4 for FastDecTimer. That
  gave the same result as computing the byte offset. link222 verified
  122 words different, 56 calls exact, no changes outside the slot,
  all padding and table words exact, private default LOADs unchanged.
  g214 shows the old comparison. g220/FUN_00516c30Best.diff has 121
  standalone differences because of the relocation mask. g215..218,
  g221 and g224 did not improve other blocks. The two copies at
  +0x174 and +0x178 keep the lock-on pointers live across calls.
* GameController.cpp GB_GetResurrectionSpot differs in 472/993 words.
  All 15 direct calls and one indirect call match in order. No changes outside the slot.
  See spotDec24/p236-0.cpp and link239.py. Pinning the destination and
  rotation pointers separately recovers +0x814..82c. The default link
  reproduced the baseline. Check direction and loop bounds when
  experimenting with the fallback search.
  Preserve the bounds check before advancing the hero pointer. The
  remaining gaps include rotation and friendly nodes at +0x810..a4c.
* HeroBehavior.cpp DoBehavior_Swing now matches 753/764 words.
  link539 checked 11 differences (40 bytes), all 17 calls and their
  positions, no outside changes, and restored the baseline LOADs.
  No table. The draft uses swingDec24/s536.cpp with the my and nz
  pins removed (s537 variant 36). sw530 searched matrix orderings.
  The volatile normal read after storing cz and binding cxsy to f4
  now place below at +0x2f0. s536.diff has nine matrix differences
  at +0x288/28c, +0x2b4..2c4, +0x2cc/2dc and two cable differences
  at +0x988/98c. sw538 and sw540 moved pairs without improving it.
  The earlier DoBehavior_Swing draft improved from 529 to 12 differing
  words (44 bytes). 752/764 match. All 17 direct calls agree in order.
  No table. swingDec24/s258.cpp and s258.diff supersede s250. sw163,
  sw167 and sw171 verified 37, 30 and 27 differences in the private
  linked slot at 0x52d598. No outside changes. Restoring the fallback
  reproduced the complete private baseline ELF. No gameplay test.
  mat157 reordered independent matrix products. s160 and s161 use
  vecStoreGpr for selected rows so fastSqrt follows both stores.
  Keep vecLoad before copying the cable delta. s165 split accSum2
  from accAddZSelf around the new length load and s168 separated the
  swing speed read from its store. Position needs vf3 and -1.0 needs
  vf6. Retain rate multiplication after qRead.
  Remaining pair at +0x988 plus ten matrix words from
  +0x288. link249 verified 16 differences and link253 verified 14.
  link260 verified 12 and restored the baseline. Pin the second accel
  read to f13 and assign the scaled damping inside the call. sw259
  confirmed that unpinning accel increases the differences to 23.
  sw278 and sw279 isolated three removable bindings (cy, alo, length).
  link280 compared all LOADs before and after removal, with the draft
  enabled. They were identical. The default baseline also reproduced.
  The old scan used swingDec24/s279.cpp. sw281 did not improve it.
  sw348 through sw359 tested cable argument order and register pins.
  Reading radialGain before vecStore moves the two mismatches from
  +0x988 to +0x990 (radialSpeed address and radialDamp load swap).
  sw352 tested below and nz placement without improving the matrix.
  The vf5 copy keeps the reverse direction live. Keep FLOAT_BITS_ORDERED
  and vrsqrt on one source line. SN emits qmtc2 automatically. A debug
  label splitting the sequence makes EE as insert a nop (as244, sw247).
  The damp pin is redundant now. s250 also resolves the boost pair at
  +0xb3c by computing dx before dy and pinning y instead of dx.
  sw252 and sw254 did not improve the cable and matrix respectively.
  Standalone harness common.py strips the final macro undefs. Restore
  them before verifying the full translation unit and keep guard off.
  sw183 and sw185 linked s182 and s184 with identical LOADs, 26
  differing words and 17 exact calls. The default ELF matched the
  full baseline. vecClear3Free preserves W and restores the +0x76c
  delay slot. The old vf2 binding was needed before s247. s178 and
  s172 did not solve the cable store swap. a174 through a177 made
  no change to RelativeZAngle. Removing all eight scalar statements
  individually or together increased the seven-word gap.
  sw194 linked s192. Using s64 for 0.23f bits in $3 keeps the
  constant load together after the zero store at +0x1fc. 24 words
  differ, all 17 calls match, no outside delta and full default ELF
  restored. s187..190 and s193 did not improve other clusters.
  a197 tested s64 transfers in RelativeZAngle without improvement.
  eg195 shows alignment before the end-game loop. eg196 replacing
  the gameEndReason switch by conditionals worsened the result.
  s199 tied 24 differences. s205 did not improve the boost stores.
  a200..204 tested native xx and splitting the first grouped matrix
  instructions. No improvement over seven in RelativeZAngle.
* Targeting history. pin121 and test122 removed four redundant pins.
  The new targetOne binding in fps210test matches four more words
  than the unpinned version (242 versus 246). Full slot length and
  prefix exact. No changes outside that slot and ten call encodings
  agree in order. The first comparison still branches one word late.
* End-game experiments end116 through end120 did not improve 89.
  Tested switch exits, aliased player name and account arrays and
  tie-breaking death count pointers. The +0xe04 nop is still missing.
  eg265..267 and eg269..276 did not beat 89. Avoid end274/best3.cpp.
  Its apparent prefix improvement aliases the two strcpy arguments
  at +0x1ac because the pinned names pointer clobbers settings in $3.
  Retain the fresh global read unless the actual call operands match.
* RelativeZAngle stays at seven differences. angle109 got eight with
  native zero. a110 and a111 tried native m20 and permutations of the
  adjacent matrix products and stores. Best eight. No new exceptions.
  link296 switched three individual VU operations to shared accMaddY
  and accMulX helpers. The enabled draft's LOAD segments were identical
  to the previous draft (25 differing bytes, 7 words, 3 matching calls).
  Restored the default baseline. The grouped and scalar assembly still
  needs replacement before promotion under D28. a282 isolated the
  scalar changes. a289..290 found splitting the row1 transfer swaps
  +0x18c and +0x190. a297 native zero and a299..300 native m20 each
  reached eight differences. No new assembly permissions assumed.

## December 24 end-game loop

The guarded GB_GameControllerEndGame in GameController.cpp now uses
the same EE address traversal as Vehicle.cpp. The previous comma
expression indexed g_Hero[10] before testing the bound. The retail
branch at +0xe8c loads the next word in its delay slot even on exit.
ObjectList starts at 0x003367e0, immediately after the ten hero
pointers at 0x003367b8. The exit load is discarded.

cursor77.py and safe78.py tested traversal styles. link81.py matched
the prior draft's loadable bytes and all 15 calls. save81.py restored
the identical default ELF with 726 differing bytes outside Guber.
No gameplay test. No shared config edits. ptr76.py, tie79.py,
idx80.py, slot82.py, wide83.py and local84.py did not improve the
89-word gap. Keep the fallback. Eleven remain.

## December 23 end-game draft after Vehicle

Latest pass supersedes the 92-word result below. The guarded
GB_GameControllerEndGame draft matches 860/949 instructions. Letting
GCC allocate the deleted player's roster index and putting the dropped
flag in $6 corrected three words. clean72.py variant 0 and flags73.py
checked this without increasing the pin count. link74.py confirmed
89 differing words with all 15 direct calls still matching. save74.py
restored the identical default ELF (726 differing bytes from retail).
The private candidate is end67's successor end74/clean.cpp.

player70.py variant 128 and account75.py variant 0 reused settings
for the name copy. They put strcpy at the right address but exchanged
$16 and $18, with no net improvement. Next compare the source and
destination address lifetimes across both strcpy calls. No fallback
removed. The 11 remaining entries are still active.

GB_GameControllerEndGame (FUN_00544548) in GameController.cpp now
matches 857/949 words, up from 856. The isolated link preserved all
15 JAL targets in order. Keep the fallback. The live team update
separates GetJuggSafeTeam from the roster append. local68.py variant
32 removes the stats pin. The playerTeams pointer still needs $6
for this result. clean68.py verified 92 word differences and save68.py
restored the identical default ELF with the 726-byte retail delta.

Prototype game_dl/guber/GameController.cpp lines 2356 and 2916-2939
confirm the signature and final hero loop. names61.py reusing the
checked name changed saved registers. deleted62.py and deaths65.py
did not improve the match. Next check why the deleted account ID store
at +0x22c folds the 0x810 offset into sw instead of forming the base
address. The other alignment issue is the join at +0xe08. No new
instruction helpers. Guber still has 11 INCLUDE_ASM entries.

## December 23 RelativeZAngle after Vehicle

Hero.cpp still uses the RelativeZAngle fallback. The guarded draft
matches 409/416 words. helpers56.py found two shared replacements,
vecLowFloat(zCos) and FLOAT_BITS_REG(y1, cx). verify58.py compared
the old and cleaned drafts in the private Vehicle build. Both ELFs
were identical. Rebuilding with the fallback restored the default
ELF exactly. The seven mismatches are at +0x04/08/0c (entry),
+0x140/144 (cy and z2) and +0x45c/46c (sxsy and m20).

clean53.py replacing eight standalone scalar asm statements at once
gave 62 differences. arg59.py did not improve the entry. late60.py
got nine differences with native m20. No new assembly or exceptions.
Before promotion also split the grouped asm in the first matrix
calculation. Scratch is in build/guber-work/angle53 through angle60.

## December 23 vehicle promotion

GB_VehicleHandleDamage is active C++ at 0x0053e160. Advancing hit
after CollDamageMobyDirect fixed the final instruction swap. Keep
that increment separate from the target load. No D25 exception used.
The prefix pointer relies on dam following the 0x30-byte prefix on EE.
Vehicle.cpp has zero INCLUDE_ASM entries. Guber has 11 left.

pass52/prod.cpp and prod52.py verified the unguarded source with
the original symbols file. Only the function and its jump table
needed registration in decompiled_functions.yaml. Do not replay
link25.py's tentative symbol additions. The isolated link on 00a01a8
matched all 907 words, all 34 calls, the entire 0xe30-byte slot,
and all seven table entries at 0x003d4810. compare_elf.py reported
identical runtime headers and zero changed bytes in both loads versus
the fallback build. Retail delta remains 726 bytes. No gameplay test.
game_test.py reported 31/32 for Vehicle.cpp because it compared the
8-byte func_0053E118 with 0x40 bytes. Its declared 8-byte slot matches
retail directly. See verify52.py. Claude's root edits were not included
in this isolated comparison.

## Earlier December 23 vehicle draft on 00a01a8

GB_VehicleHandleDamage at 0x0053e160 improved from 86 through 70,
58, 33, 21, 19, 18, 13 and 4 to 2 differing words (905/907 match).
Keep the draft disabled. All 34 direct calls
match in order, and the seven jump table entries match. The draft
changes 8 bytes in the function and none elsewhere. Restoring the
fallback produced an identical ELF to the isolated default baseline
(726 bytes different from retail). No gameplay test. Still 12 fallbacks.

Latest pass (pass47/Vehicle.cpp, vehicle2.elf) uses a countdown and
groups knockback, len2 and len into a checked 0x30-byte prefix.
Advancing the prefix pointer keeps the address calculation in the loop
on SN GCC. This relies on dam immediately following the prefix on EE.
Pinning cdo to $19 frees the list cursor and fixes +0xb8c and +0xb94.
Only +0xc50 and +0xc54 differ. Retail computes $5 = sp + 0xe0 before
decrementing $16. SN GCC reverses them. order48.py tested moving the
two statements around the MMI and vector operations. No new asm helper.

Earlier pass (pass30/new.cpp, vehicle13.elf) removed 14 register pins
and replaced ten direct VU statements with shared helpers. The cleanup
alone reproduced vehicle18.elf exactly. Keep the vf3 pin on unit. Its
removal changes two register numbers even though the count stays the
same. Declaring dt after vel and separating loss and factor fixed the
five words at +0x460. See fmt30.py, pressure30.py and newlink30.py.
The remaining differences are all in the collision block. The sweep
in more30.py and argument variants in mask30.py did not improve them.

Follow-up for the 900-word target. pass31/count.cpp gets the hit
count in $5, the counter in $16 and the list address in $18 via $2.
The compiler hoists &work.dam into $20 at +0xbac and grows the frame
to 0x240. Keep this test isolated. gate31.py, first31.py, arm31.py,
pass31.py and store31.py did not beat 894. Disabling global common
subexpression elimination in a diagnostic changed the size to 0xe20
and left 887 differences. Keep the standard flags.

pass36/Vehicle.cpp (vehicle13ref.elf) corrects CollDamageMobyDirect's
second parameter to COLL_DAM_IN & per game/mobyutil.cpp and the
prototype. The private link still matches 894/907 with all 34 calls
and the jump table intact. idx34.py, copy35.py, go36.py and entry38.py
tested index comparisons, separate result variables and explicit loop
edges. None reduced the 13 differences. No scalar helper added.

The prior pass (pass29/Vehicle.cpp, vehicle18.elf) advances the loop
index before preparing the damage pointer. Both counter29.py and
link29.py verified the improvement. The countdown experiment in
dump29.py shows why it regresses. In the -dG dump GCC PRE hoists
the address of work.dam (expression 165 in that experiment) before
loop optimization. This consumes another saved register. Neither
splitting the stack aggregate nor a reference parameter fixed it.

The previous pass (pass28/Vehicle.cpp, vehicle19.elf) uses float Z bounds
of -10.0f / 60.0f and 1.0f / 60.0f. That fixed +0x50c and +0x510.
Tested with z28.py, helper28.py, link28.py and save28.py. Both pins
and direct transfers were required in the tested variants. Splitting
the damage record out of the work struct and trying alternate loop
conditions still left a 0x240 frame or an extra count test.

The prior pass (pass27/final.cpp, vehicle21.elf) matches the ten-hero
loop. The final branch delay slot reads 0x003367e0 (ObjectList) after
g_Hero at 0x003367b8. Use a target-width address and a word copy for
that discarded read. Do not index g_Hero[10]. Separate scalar terms
and vecSquare also match the velocity clamp and the radius additions.
See copy27.py, radius27.py, push27.py, minpush27.py and final27.py.

Remaining byte offsets within GB_VehicleHandleDamage, all hex:
0xb54/5c/64 (collision arguments), 0xb7c-94 and 0xba0 (loop entry),
0xc50-54 (counter decrement and damage pointer). The isolated link used the manifest and
symbol additions in link25.py. Avoid replaying earlier source edits
from those scripts on the new draft.

Prototype game_dl/update/moby5025.cpp identifies the effect arguments.
Prototype game_dl/guber/Vehicle.cpp lines 2014 and 2032-2036 show the
spawn call and positive-count test before walking CollMobyList. The
draft uses those names and a pointer for the hit loop. Register pins
were tested separately. No new instruction helpers or barriers.

The second pass loads the collision target before scaling momentum,
copies the vector in C++ and separates the W lane packing from the
constant load. The only remaining differences in the +0xc00 range
are +0xc54, +0xc58 and +0xc5c. A direct countdown loop hoists the
damage pointer into a saved register and grows the frame from 0x230
to 0x240. Preserve the smaller frame. Native high-lane shifts in
native25.py did not match. See wh25.py, pack25.py, w25.py, clean25.py
and link25.py. The isolated tree retains vehicle58.elf for comparison.

The third pass matches the explosion call setup. Keep the declaration
order before SpawnMoby_5025. Naming the color inputs, light radius and
molten rock count lets GCC allocate the position and vehicle pointer
without pins. The remaining 33 words are in the hero loop (6), velocity
response (11), collision radius and loop setup (13), and momentum
packing (3). Tests in exp26.py, arg26.py, min26.py and swap26.py gave
pass26/v33.cpp. The isolated link is vehicle33.elf. Use check24.py
with that image for the comparison. The older link scripts expect the
previous source revision. Mask, limit and velocity variants in mask26.py,
lim26.py and vel26.py did not improve this result.

Local scripts under build/guber-work include v24c.py, v24min.py,
loop24.py, link24.py, relink24.py and check24.py. The isolated tree
/tmp/guber-check24-r9y8kdxh in projectryno-svo75 is back on the
default configuration. Use link24.py's scratch symbol and table setup
with the checked-in switch for future runs. Do not copy the shared
manifest from that tree. Next inspect +0xb7c through +0xba0, where
GCC emits a redundant count test, and +0xc38 through +0xc7c, where
the packed momentum W component and collision call are scheduled.
The native shift variants in pack24c.py did not improve the count.
RelativeZAngle still has seven differences after checking SN GCC's
second scheduling pass (-dR) and testing alternative argument types.

## December 23 verification against 3af5778

Still 387/399. RelativeZAngle uses an unpinned yPair and wordsYzxFree
for the ground normal. The old and cleaned drafts linked to identical
ELFs. Both differ from retail by the same seven words (25 bytes).
The default full link retains the 726-byte baseline outside Guber.
No gameplay test ran.

Local verification used build/guber-work/verify23.py in projectryno-svo75
and /tmp/guber-dec23-077lyop4. Line breaks (lin23.py), incoming pointer
and zero transfers (pro23.py), and arithmetic scheduling (mid23.py and
late23.py) did not reduce the count. Next inspect scheduler dependencies
for the incoming pointer copy and the two arithmetic pairs.

Ghidra DL_Retail_BootELF_974.65.elf confirmed the ResetHero reference
from 0x00512480 to 0x00526520. No references were recorded to 0x00526518
or 0x0052651c. Prototype game_dl/guber/Hero.cpp line 22635 identifies
mpFPSCam_NetTargeting. Keep the two preceding words in the slot until
their ownership is clear.

## Read first, December 19 checkpoint

Deadlocked US SCUS-974.65, based on dd328be. This checkpoint includes
Claude's inline assembly cleanup, the matched functions, their symbol
and manifest updates, and seven disabled drafts. Follow D28 and
GAME_VU0.md. Use the checked-in files over older scratch copies.

387 of 399 functions are byte-exact C++ (96.99%). The default build
uses 12 retail fallbacks. Five have no in-source draft yet. These are
ResetHero, FUN_005185d0, func_00526518, DoBehavior and Transitions.
Start with RelativeZAngle in Hero.cpp at 0x00523b40. Enable only its
switch, rebuild build/code/game/guber/Hero.o and compare the seven
words listed below. Keep the fallback until full linked verification.

Final default verification ran make split and make -B -j8 elf in
projectryno-svo75 at /tmp/game-review.Yhxu9M/dl (split.log and elf.log).
The ELF is identical to the pre-draft build in /tmp/game-review.1hmAkD.
All Guber module and table bytes match retail. Across the entire image
726 loadable bytes still differ from retail outside Guber. No gameplay,
emulator or ISO tests ran. Verification covered builds and bytes only.

* Retail ELF SHA-256 `ffbdb083ed3682c20dede63219a5d228c3b0fd9c9d236f0864b2faee334f05c7`
* Default ELF SHA-256 `329ba63eaca11315e84beeea108ba6c4f6b8aa70aada5e4d6222012a7f7418e0`

Build directories, scripts under build/guber-work and backup archives
are local only. The seven guarded drafts are tracked in the sources.

## December 19, opt-in C++ drafts for Claude

Seven drafts are now in the source files. Uncomment one of the
GUBER_DRAFT_ defines near the top of its file, before any includes.
Rebuild that object, then comment the define again to restore retail.
Keep the matching #else comment beside each INCLUDE_ASM. The DL
Makefile passes compiler output to tools/game_asm_parts.py so it
omits only guarded fallback sections emitted by that compilation.

* Hero.cpp has RELATIVE_Z_ANGLE and HANDLE_GADGET_SWITCHING.
* HeroBehavior.cpp has DO_BEHAVIOR_SWING.
* GameController.cpp has UPDATE_GAME_CONTROLLER, GAME_CONTROLLER_END_GAME
  and GET_RESURRECTION_SPOT.
* Vehicle.cpp has VEHICLE_HANDLE_DAMAGE.

Each switch was compiled alone and all seven together at object level.
Default full link matched the previous build in every loadable byte.
All 12 fallbacks remain. No draft is promoted or registered. For
experimental links check symbol ownership and rodata slots separately.
See build/guber-work/trio20.py for the temporary controller and vehicle
symbols and jump tables. Do not ship the drafts. Some retain grouped
assembly, provisional types and pins that still need D28 cleanup.

RelativeZAngle (ang21/seven.cpp) improved to 409/416 words. split21.py
variant 177 split the Y cosine and sine transfers and used a C++ Z load.
Isolated link found 25 changed bytes in seven words at +0x04, +0x08,
+0x0c, +0x140, +0x144, +0x45c and +0x46c. No additional scalar helper
exceptions were granted. The other five slots have no draft here.

## December 19, three drafts linked together

Still 12 INCLUDE_ASM entries. Scratch files under build/guber-work are
backed up in ProjectRYNO/Guber-Controller-Dec19.zip. trio20.py builds
an isolated copy. compare3x20.py compares it to the fresh baseline and
retail. Last isolated link was /tmp/guber-dec19-lr88zebh/dl. No new
differences outside the three functions and controller jump table.

* v20/v86.cpp, GB_VehicleHandleDamage, 86 differing words (was 94).
  All 34 direct calls are in order after resolving MB_ProcessDamage_2___dupe2
  at 0x00481298. The seven jump table entries match. Start at +0x38c
  in the hero loop. See v20 notes for the last iteration constraint.
* sw20/e529.cpp, DoBehavior_Swing, 529 differing words (was 544).
  All 17 direct calls in order. First mismatch at +0x19c.
* ang20/ctrl942.cpp, GB_UpdateGameController (FUN_00542168), new
  draft with 44 direct calls in order and 0x80 frame. Linked comparison
  gives 950 differing words and five changed table entries at 0x003d4cb0.
  First call offset drift at call five. Check dropped player traversal.
  Prototype GameController.cpp lines 174 and 1154-1160 support
  sDroppedPlayerFrames at 0x00354e78 following the message array and
  gNumLocalHeroesInLastGame at 0x0021ddac. Symbols only in isolated link.
* RelativeZAngle remains at 10 differing words after z20.py and p20.py.

## December 19, C++ drafts for four remaining INCLUDE_ASM entries

The December 16 guidance above remains current. All 12 entries are still
in production. The following experiments use the current tree and the
retail DL_Retail_BootELF_974.65.elf. See build/guber-work and the
Guber-Dec19-drafts.zip recovery archive beside the repository.

* dec19/angle9ops.cpp at 0x00523b40 is RelativeZAngle. All 416 words
  fit. Ten differ at +4, +8, +c, +c0, +cc, +d0, +140, +144, +45c and
  +46c (hex). Each group is an instruction ordering issue. Compared
  with ra10.cpp the new draft uses 21 more native transfers and 60
  more mathfunc_inline.h calls, with 74 fewer register pins.
  Review accumulator data flow and replace remaining scalar asm and
  grouped instructions before integration. dec19/native.cpp tests
  native scalar replacements but loses matching instructions.
* dec19/swLoads.cpp is the new DoBehavior_Swing draft at 0x0052d598.
  Size 0xbf0, frame 0x190. swproof19.py verifies all 17 direct call
  symbols and their order. First difference at +0x19c is vf2 vs vf3.
  Continue at the matrix construction at +0x1fc. Check row ordering,
  preserved W lanes of the three xyz copies and cable correction.
  The prototype lists the locals at HeroBehavior.cpp line 5124.
  Move FastAddRots and AccelDeltAng declarations above this function
  when testing it in the module. sw544.cpp is an earlier variant.
* v19/v94clean.cpp improves GB_VehicleHandleDamage from 110 to 94
  differing words of 907. end19/endState.cpp removes one pin from
  GB_GameControllerEndGame (FUN_00544548), still 93 differences.
  Both are standalone checks only. Their NOTES files cover the blockers.

The isolated linked draft /tmp/guber-dec19-tox3u4d8 has 36 differing
bytes in RelativeZAngle and 1861 in DoBehavior_Swing (544 words).
compare19.py verified no other changes from /tmp/game-review.1hmAkD.
The original 726 game/boot differences remain. No gameplay tests.
Do not copy whole modules back from temporary builds.

## December 16, register pins removed

Guber went from 3007 register pins (register T x __asm__("$3")) to
1463, from 571 VU0/MMI asm statements to 510, and from 329 transfer and
HERO_ macro uses to 273. The root files went from 227 pins to 120 and
from 93 statements to 87. The linked image is byte-identical.

Draft without pins and add one only when the register choice is wrong.
Each pin left was tried alone and in groups with its neighbours, and
removing it changes the function. Converting whole functions at once
gave one more exact function, UpdateReactionEffects.

Tools in build/guber-work/_cl, run in the container with GD set to
/code/game or /code/game/guber:

* pins.py drops single pins and pins2.py drops groups.
* DEEP=1 inl.py also unpins operands and moves the call a few lines.
* whole.py converts whole functions and lists the near misses.
* flt.py folds a float, its GPR temporary and the transfer into
  vecFromFloat.
* checks.sh runs the full build and every check.

The sources before this round are in orig5.

## December 16, inline helpers in mathfunc_inline.h

The guber sources now have 571 VU0/MMI asm statements, down from 1779.
About 1200 became calls to inline functions in the new
code/game/mathfunc_inline.h, which holds 133 helpers of one to four
instructions and is shared with the root files. The linked image is byte-identical to the previous build.

The retail mathfunc_inline.h is lost. The names here follow the vec4
methods in the prototype's dltypes.txt (Sum3, SetZ, AddZ, MinX, ...)
and are not recovered names.

* Plain helpers keep source order. Free helpers may be rescheduled.
* New helpers never share the result register with an input. Use one
  when retail has a separate register and the plain form reuses it.
* Fence helpers also keep memory accesses on their side of the call.
* The acc helpers work on the VU0 accumulator and the q helpers on Q.
  Those with an extra acc argument order only the calls that share it.

Use these in new drafts before writing asm. The asm statements left
were tried with every matching helper form. They changed the function,
mostly through register choice, or have no helper because they mix
several instructions or appear once or twice.

inl.py in build/guber-work/_cl does the replacement. MERGE=1 joins
neighbouring calls into vecSum3. The sources before this round are in
orig3. prune.py drops helpers that no source uses, so run it only when
no draft needs them.

## December 15, second asm reduction

Another 141 VU0/MMI asm statements in Hero, HeroBehavior,
HeroInitBodyState and Vehicle became plain C++. The count fell from
1920 to 1779 across the guber sources. The linked image is
byte-identical to the previous build.

What worked:

* vmove.xyzw between two vf registers is the plain assignment a = b.
* qmtc2.ni from an s32 fails as an assignment because the compiler
  sign extends it. Declare the source register s128 and assign it.
* lqc2 with an offset is a field read such as mat->m_v1.v. Some need
  a volatile read to keep the load in place.
* A store of vf0 works through a local register s128 in vf0.

What did not: a union of s32, float and s128 in place of the transfer
helpers, and converting two to six neighbouring transfers together
(one exact group, in Vehicle). The transfers left over were tried as
assignments, with a retyped source, and moved up to five statements.

auto2.py in build/guber-work/_cl runs these searches. PAIR=1 tries
neighbouring groups. The sources before this round are in orig2.

## December 15, inline asm reduced

The guber sources have 94 fewer VU0/MMI asm statements. Warp,
PredictLand, UpdateLedge, SpawnWaterWake, SpawnLavaAssParticles and
ForwardThrust now set up their constants outside the asm. No function was added or lost, and every
section still matches its previous object, including relocations.
The full image keeps 726 changed bytes.

Most of these were whole-register transfers that the compiler emits
itself: vf = raw (qmtc2.ni), raw = vf (qmfc2.ni), and s128 or vec4
assignments (lqc2 and sqc2). Try the plain assignment first in new
drafts. Of the 432 single transfers tried this way, 93 stayed exact.
The others change the function or do not compile as an assignment. The HeroMath.h
helpers that remain also failed as plain C++ (HERO_FRAME_TO_WORD and
HERO_WORD_TO_FRAME were not tried), except that only some
HERO_READ_COSINE uses could be replaced.

build/guber-work/_cl holds the tools. gcmp.py tests edits to a single
function, auto.py converts transfers, and cmpall.py compares all
files with the copies in orig.

## December 14, JumpOrSnapJumpCheck compiled

Hero.cpp now supplies JumpOrSnapJumpCheck at 0x00521720. All 62 words
match after linking. Snapshot Qe2VbS was split from jIU6Vv with only
this function and the manifest entry updated. The slot audit passed.
All 238404 Guber bytes match retail and the loaded image matches the
previous baseline. Keep the shared root-game build and reports separate.

The earlier stack blocker below is resolved. The prototype records
hitFrame at entry sp-0x30, or sp+0x20 after the 0x50 frame allocation.
At +0xa4, .mdebug records 614363 through 614384 preserve an inlined
vector math expression. Its nested mathfunc_inline.h and mathfunc.h
line sequence through 0x420 also appears at GetIdealThrustFromPad
0x51b790. That live sequence spills the dot product and length at
sp+0 and sp+0x10. The two vec4 slots in lengthWork represent these
inferred temporaries. The original names and input are unknown.
The jump variant has no surviving math instructions or runtime reads.
Run python build/guber-work/sfinal/line_records.py from dl to compare
the prototype records. See sfinal/NOTES.txt for the line sequence.

## December 14, JumpTurnTrans compiled

Hero.cpp now supplies JumpTurnTrans at 0x0051e1b8, all 799 instructions
(0xc7c bytes). This supersedes the earlier tied-register experiments.
The qmtc2 input shares $16 with the preserved register image. Only x
reads the 3.0f bits supplied by C++. The farDown assignment fills the
delay slot. Keep the length assignment with its adjacent VU operation
on one source line to avoid an extra nop at +0x94c.

dlfuncs.txt near 67716 puts top at sp-0xb0 in the 0xe0 frame. The
three scratch slots span up to that endpoint at sp+0x30. Only offsets
0 and 0x10 show accesses. The last slot's purpose remains unknown.
Private checkpoint jIU6Vv based on piw8dz matched baseline.elf, including
all 238404 Guber bytes and 13 tables against retail. The 726 unrelated
image differences remain. The shared credits section blocked a fresh link.

### Open C++ drafts after JumpTurnTrans

Guber-JumpTurnTrans-20261214.zip in ProjectRYNO preserves the drafts
from build/guber-work. None of the following count as compiled.

* RelativeZAngle ra10.cpp matches 406/416 words in game_test.py.
  Scheduling remains at +0x04, +0xc0, +0x140 and +0x45c. ra11scan.py
  variant 3 produced ra10.cpp. ra12.py did worse. Review the inherited
  ACC dependencies and instruction helpers before considering integration.
* FUN_00544548 (GB_GameControllerEndGame) endnew/endTyped.cpp has
  93 differences. endnew/fix.py corrected ten relocation sites for
  eight symbols and checked all fifteen calls. See endnew/NOTES.txt.
* FUN_00516c30 (HandleGadgetSwitching in the prototype) switch3.cpp
  and swopt2.py variant 70 give a first draft with a 0xb0 frame.
  FUN_00516c30Best.cpp is 0xe20 versus 0xeb4 with 815 differences.
  Check call targets and PadRingBitsOn target clearing against
  switch-retail.txt before further tuning.
* JumpOrSnapJumpCheck was subsequently resolved above.

## December 14, UpdateLedge compiled

UpdateLedge now uses C++ in Hero.cpp at 0x00514aa0. All 604 words
match retail. Grouping qmfc2 and mtc1 in the wall-facing dot product
exposes both outputs to SN GCC and eliminates the two comparison
unions. All branches and the facing comparison remain in C++.
The earlier one-byte mismatch notes are historical.

PWGzBw failed to link on the unrelated .game__credits_update.rodata
section. realledge.sh rebuilt production Hero.cpp in the isolated
piw8dz split. The slot audit and baseline comparison passed, as did
the Guber, layout and InitBodyState checks. No root-game edits.

## December 14, JumpTurnTrans transfer and stack

newjump/tied.cpp has 799 instructions. The first qmtc2 preserves its
GPR source and ties the input to its full-width register view. Only
the initialized x lane is consumed. This lets SN GCC place the native
farDown assignment in the conditional delay slot. The remaining 36
word differences all refer to a 0xd0 rather than 0xe0 frame.

newjump/oneextra.cpp gives the expected 0xe0 frame, but adds a store at
+0x494 and shifts seven branches. newjump/align.py compares the words.
Neither draft uses a lui helper. tj1 to tj3 also tested scalar casts,
trigonometric temporaries and constant aggregate initialization.
Do not promote either version until the frame and size agree together.

## December 14, remaining INCLUDE_ASM call-site evidence

Read-only queries on DL_Retail_BootELF_974.65.elf and the prototype
game_dl/guber sources give these candidates. Keep existing assembly
symbols until the corresponding replacements are verified.

| Retail symbol | Prototype source | Supporting retail calls |
| --- | --- | --- |
| FUN_00516c30 | Hero.cpp line 7103, HandleGadgetSwitching(int) | GUI_SwapMainGadget, GUI_UnequipGadget, GUI_UpdateAvailableGadgets |
| FUN_005185d0 | Hero.cpp line 8318, HandleDamage(int) | Transitions calls it. It calls ScaleGetHitMomentum, DecHitPoints and ResetWhoHitMe. |
| FUN_00542168 | GameController.cpp line 995, GB_UpdateGameController() | GB_UpdateNodeLockDown, GB_UpdateMPHud, GB_CheckForCheaters |
| FUN_00544548 | GameController.cpp line 2356, GB_GameControllerEndGame(int, int) | GB_GameControllerSessionMasterEndGame calls it. It calls GB_EndGameStatsAdjust. |

Ghidra reports no references to 0x00526518 or 0x0052651c, and a data
reference at 0x00512480 in ResetHero to 0x00526520. Neither address
has a defined function in this Ghidra database. Do not infer an extra
completed function from the eight bytes preceding the callback.
Retail bytes at 0x005150e8 are b7 00 40 12 2d 10 00 00. The lz22
bitfield comparison variant recovers beqz but spills the Boolean and
increases the frame. Keep lzclean.cpp as the comparison baseline.

For FUN_00544548 keep g95/eg39b.cpp (93 words off). egnew through
egnew9 tried checked name pointers, split field addresses, explicit
offset registers and a pinned result pointer. eg170.cpp restores size
but the player-name base displaces the result base, causing 170 word
differences. jfinal/q14 tested a shared conversion slot without removing
the two extra memory operations. No new production registrations.

## December 14, UpdateLedge native assignments

Prefer lzclean.cpp and HeroLedgeClean.cpp over la1.cpp and HeroLedge.cpp.
The C++ assignments v = ip, wallNormal.v = normal and raw = one replace
three explicit vector transfers. lzlink.sh verified the piw8dz link again.
Only 0x005150eb differs from baseline. No production replacement yet.

lz6 to lz8 and lz12 are diagnostic reductions only. The branch at +0x648
becomes beqz with a direct floating comparison in the following block,
but retail also materializes the Boolean and masks it to a byte.
lz9 and lz14 to lz16 tested the comparison and return forms. Preserve
both parts of the facing test. jfinal/q7 to q12 and jq1 to jq4 test
native transfers and predicted position lifetimes. q4eight.cpp remains
the closest structural JumpTurnTrans draft. Guber-LedgeClean-20261214.zip
in ProjectRYNO contains the drafts and experiments.

## December 14, UpdateLedge 603/604 and jump checks

Still 384 compiled functions. Keep UpdateLedge in assembly. Private
piw8dz split and link using build/guber-work/ledrun.sh compared against
baseline.elf with one differing byte at 0x005150eb, 0x12 vs 0x52.
la1.cpp and the integrated HeroLedge.cpp have the right 0x970 size.
At +0x648 SN GCC annuls the zero return assignment on fallthrough
(beqzl rather than beqz). All other words and relocations match.
la101 through la108 recovered the contact pointer, normal pointer,
zero scale and vector order. la109 through la120 explored the branch,
including return placement, loop shape and hard register lifetimes.
la1.dbr shows jump 1279 borrowing insn 1889 from the return block.
Keep the normal C++ condition. No branch assembly or emitted-byte edits.

jfinal/q4eight.cpp matches JumpTurnTrans frame offsets and the native
delay transfer, with an extra sw and lq from the lane conversion.
Keep J10.cpp too. See jfinal/NOTES.txt. snapfinal found no evidence
for the unidentified local space in JumpOrSnapJumpCheck.
The recovery archive Guber-Ledge603-20261214.zip is in ProjectRYNO.
Rebase the isolated integrated draft on current Hero.cpp before use.

## December 14, three functions verified in HxwYAu

GetGroundInfo, Warp and Vehicle HandleEvent___dupe2 now compile from
source. This supersedes their scratch notes below. The user authorized
the remaining scheduling fixes. GetGroundInfo keeps sub.s, addiu and
daddu together for each surface trace. Warp orders one sub.s and add.s
pair. Vehicle uses lui for the upper half of the fall constant and
retains the lower half in C++. The 16-entry event table is registered at
0x003d4790. No new empty barriers.

The clean isolated split, link, slot audit and baseline comparison passed.
All 238,404 Guber module bytes and 13 tables match retail. The 726
existing differing bytes outside Guber remain. The layout checks and
InitBodyState trace passed. Earlier draft counts below are historical.

## December 14, callback boundary and scheduling checks

In baseline.elf the preceding return at 0x00526510 has its own delay
slot at 0x00526514 (move $2,$6). The stack adjustment at 0x00526518
and nop at 0x0052651c therefore fall after that return. bounds90.py
found no direct branch, jump or aligned pointer to those words in
allocated PROGBITS sections. The only matching low immediate among
addiu, daddiu and ori in executable sections is at 0x00512478, forming
0x00526520 in ResetHero. This scan cannot rule out indirect entry.
Keep the original bytes and lowercase symbol until the split is resolved.

In build/guber-work, gs87.py and gs88.py tested inline call wrappers
and zero register conversions without improving fmt0.cpp. ld90.py to
ld93.py and ld95.py tested UpdateLedge returns, normal pointer types,
scale arguments and loop loads. Retain l18.cpp at 586/604. Warp w90
still has the two ordering differences.

## December 14, GetGroundInfo 808/814

fmt0.cpp replaces g8.cpp as the standalone comparison draft. The
private kZnoCM link used HeroGround.cpp from the current Hero.cpp
with only the GetGroundInfo assembly entry replaced by gbody.cpp.
The separate TkJVhx link with other drafts agrees. Retail frame 0x160,
body 0xcb8 and 25 calls all verified. The clean build differs from
baseline.elf by 22 bytes in just six words. Still 381/399 in production.

At +424/428/42c and +48c/490/494, both groups need sub.s before
li $6,4 and move $8,$0. The compiler issues both arguments while the
second collision height load waits for the FPU. gs75.py pins the first
height to $f0, fixing two more words. fmt0.cpp also removes the mask
and flag bitcasts and matches the existing s32 declaration for forceUpdate.
Keep both argument setups in C++ under D25. The union transfer in
gs83.py changed the function size. gs86.py tested 512 combinations
of argument register bindings, order, placement and skip pointer pinning.
None improved on six words.

Run bash clsync.sh and python3 claudit.py in build/guber-work for
the current clean snapshot. The standalone comparison needs GASM set to
/tmp/guber-checkpoint.kZnoCM/dl and game_test.py fmt0.cpp --show GetGroundInfo.
Guber-Ground6-20261214.zip contains this checkpoint. Never overwrite
the live Hero.cpp or manifest from an archived overlay.

## December 14, linked GetGroundInfo and Vehicle checkpoints

Production remains at 381/399. Keep both assembly entries enabled.
Guber-Ground8-Vehicle2-20261214.zip in the workspace root contains
the drafts and comparison scripts. Recompile g8.cpp and early56/v2off.cpp
with game_test.py from build/guber-work and a private GASM snapshot.
HeroGD.cpp and Vehicle2.cpp are reference overlays only. They also
contain unrelated drafts and must never replace production files.

- GetGroundInfo g8.cpp is 806/814 in private TkJVhx with the retail
  0xcb8 size and 0x160 frame. All 25 calls match at their addresses.
  Run bash gsync.sh then python3 gaudit.py for this snapshot. Compared
  with g24.cpp, early56/g20.cpp solved the counters and underwater test.
  reset56/namespacefirst.cpp binds a namespace-scoped s128 variable to
  the EE zero register. This lets SN GCC put qmtc2 in the reset branch
  delay slot. tail56/g18.cpp solved all remaining foot-loop differences.
  merge67.py combined those drafts. gs69.py variant 2 against sl0.cpp
  uses ordinary C++ for the two pre-Slope copies and an MMI_OP or
  MMI_ASM load for the argument after Slope (MMI_ASM in g8.cpp).
- Only +418/41c/424/42c and +480/484/48c/494 remain (hex). Target
  moves the flags zero to the end of each argument group. The draft
  issues it alongside the height store, then both pointer moves issue
  together and the height reload/subtraction move late. See gg56.sched2
  locally. gs53 through gs72 cover many argument type, register and
  volatile combinations. Review scratch formatting and remove obsolete
  declarations before registration. Check all Hero slots after linking.
- HandleEvent___dupe2 in early56/v2off.cpp is 563/565 in the DvGSVQ
  private link, including correct dispatch table. bash vsync2.sh checks
  Vehicle2.cpp. Only +220 and +224 are reversed. See early56/NOTES.txt.
  The volatile ordered reads and integer-one bit reinterpretation worked
  for both the Vehicle and Hero height tests without scalar load helpers.

## December 14, GetGroundInfo at 790/814

g24.cpp supersedes g44.cpp. Production still uses assembly, 381/399.
The private TkJVhx link has 24 differing words at the correct 0xcb8
size and 0x160 frame. All 25 jal sites and targets match. Run
python3 gaudit.py after bash gsync.sh from build/guber-work in the
same private snapshot. HeroGD.cpp is an overlay only. The archive
Guber-GetGroundInfo-24-20261214.zip contains the standalone drafts,
scans and a reference overlay. See the prior checkpoint for setup.

- From g44 use gs39 variant 14 (FLOAT_BITS_REG and VU0_OP for
  qmtc2/vaddx), gs42 variant 1 (VU0_OP for the distance result),
  gs45 variant 128 (roll pointer), gs46 variant 4 (signed hotspot
  via two shifts), gs48 deduplicated variant 6 (last angle call),
  gs50 variant 12 (normal load/store), gs51 variant 0 (saved hero
  address), gs53 variant 5 (mask/flags bits pinned to GPRs).
- Linked differences in hex are 21c/220, 384/394, 418/41c/424/42c,
  480/484/48c/494, 64c/650, 7cc/7d0/7d8/7dc, a70/a74/a8c/a9c/ab0/ab4.
  The 418 group repeats at 480. flags is early and the height subtraction
  is late. gs54 and gs55 varied placement and pointer pinning. g26.cpp
  avoids the mask and flags bitcasts for two more differences. Review
  those bitcasts and clean draft formatting before final integration.
  No additional assembly permissions were used.

## December 14, GetGroundInfo linked update

g44.cpp supersedes the initial drafts. Private TkJVhx link verified
770/814 instructions, size 0xcb8, frame 0x160 and all 25 jal offsets
and targets. Still assembly in production, 381/399. The standalone
draft uses the prototype bool. HeroGD.cpp uses s32 to agree with the
existing Hero.cpp declaration. Do not copy the overlay into production.
The other experiments in the overlay also remain incomplete.

Run python3 /ProjectRYNO/tools/game_test.py g44.cpp --show GetGroundInfo
in build/guber-work with GASM=/tmp/guber-checkpoint.TkJVhx/dl.
For the existing private snapshot only, bash gsync.sh links HeroGD.cpp
and python3 gaudit.py compares the function and calls. gdev.yml and
the overlay are reference inputs. Fresh private builds need their own
snapshot path in groot.txt. Guber-GetGroundInfo-44-20261214.zip is at
the workspace root. Keep the earlier zip for historical scans.

- gs11 through gs16 recovered the signed counters, stack work area,
  collision probes and surface paths. gs18 corrected the offGood
  update after collisions. Do not use earlier drafts for this counter.
- gs19 and gs20 recovered the vector normal, slope and water checks.
  gs21 through gs24 cover gravity and foot calculations. gs28 index 2
  reuses the collision normal pointer to read pMoby via COLLOUTPUT,
  with a volatile quicksand reset. Verify the alias when integrating.
  gs29 index 0, gs31 index 18, gs32 index 12, gs33 index 8, gs34 index 1
  and gs37 index 1 lead to g44. Each scan overwrites GetGroundInfoBest.cpp.
- Biggest remaining pair is +0x410..42c and +0x478..494. Retail interleaves
  the collision arguments with the height load/subtract, ours emits the
  argument copies early. gs30, gs36 and gs38 failed to improve both.
  Other offsets are +58/64, +21c/220, +364/368, +384/394, +3ac/3b0,
  +5d8/5dc, +64c..654, +7cc/7d0/7d8/7dc, +a70/a74/a8c/a9c/ab0,
  +bf8/c00/c6c/c78. All offsets hexadecimal.
- Before promotion, reconcile prototype declarations and field types,
  remove unused externs, clean scratch formatting, move vector helpers
  to their owning headers and rerun the isolated full link and slot audit.
  No additional assembly exceptions were used.

## December 14, GetGroundInfo draft

Production remains at 381/399. No manifest or slot changes. Scratch in
build/guber-work. The separate Guber-GetGroundInfo-20261214.zip at
the workspace root includes the drafts and scans. Run in the container
from that folder with GASM set to /tmp/guber-checkpoint.XtpSkW/dl
or another private split tree. Use python3 /ProjectRYNO/tools/game_test.py
g600.cpp --show GetGroundInfo. Quick comparisons mask relocation fields.

- g600.cpp covers both update gates, collision and surface handling,
  gravity, and both foot probes. The frame matches 0x160. The body is
  0xcf8 vs 0xcb8 with 600 differing words including extra length.
  The 25 call sites need a linked target check. Verify all scratch
  declarations and move helpers into the owner header before integration.
- gs9.py variant 21 uses actual pitchSlopes, rollSlopes and feetHeights
  indexing. Prefer this over g674.cpp and g645.cpp, which are historical
  compiler experiments using out-of-array pointer arithmetic. The latter
  two are inputs or references only. fHpzJV map has CollOutput at
  0x239740 and CollOutputPush at 0x239770, so CollOutputPush[1]
  aliases CollOutput.normal and the word 0x28 before it is pMoby.
- gs10.py variant 64 (g675.cpp) has the shorter 0xcd0 body. Passing
  the angle arrays in $6 then reading the union directly prevents
  extra saved-register pressure. Keep both signed modulo expressions.
  In g600.cpp the $2 short yields lhu plus shifts at +0x1ec where
  retail uses lh. Look at the offGood conversion and underwater counter
  next. Check GP vs absolute loads of worldUpdateTime, SphericalWorld
  and g_gameType in the linked file. The scalar height adjustments in
  the hotspot 13 and 3 paths still need the retail vector operations.
  Review gravity sign and scratch ordering before treating as equivalent.

## Scope and coordination

Troy assigned the entire `code/game/guber/` folder, requiring byte-exact
replacements. Root `code/game/*.cpp` work belongs to the separate Claude Code
conversation; preserve that work. No shared builds, harvest, or `/tmp/ckroot`
changes are permitted from this task. The lead integrates shared manifests,
Makefile changes and performs isolated snapshot builds.

Assignments used in this session (all workers are now finished):
- Lead: GuberMoby.cpp, Team.cpp, LocalHero.cpp, MessageHandlers.cpp and GameController.cpp; shared integration and verification.
- guber_core: Guber.cpp, Master.cpp and Hero.cpp.
- guber_event: GuberEvent.cpp, LevelBox.cpp and GadgetBox.cpp with owner headers.
- guber_func: GuberFunc.cpp and Vehicle.cpp with owner headers.

Existing headers are shared: coordinate extensions and preserve known layouts.
Scratch and inventory: `build/guber-work/` (ignored). This document is the durable
handoff. Ghidra reconnected after Troy opened the program. The local TCP bridge at 8089
resolves `/Ratchet 4/PS2/NTSC-U/Retail_scus_974.65.elf` to
`DL_Retail_BootELF_974.65.elf`, r5900:LE:32:default. Dynamic tools were not exposed
by the client; read-only HTTP endpoints from `/mcp/schema` were used. No database
edits were made. Retail split assembly/ELF remains authoritative.

## Verified checkpoint, 2026-12-14

**InitBodyState is complete and enabled in the default build.** Snapshot
/tmp/guber-checkpoint.Qe2VbS compiled 387/399 functions (96.99%) with
156,644/236,184 body bytes (66.32%). All 238,404 module bytes and all 13
compiled tables (2,104 bytes) match retail. The loaded image matches the
previous baseline with 726 existing differing bytes outside Guber.
The split, link and slot audit passed. No gameplay test was performed.

The user approved empty compiler barriers specifically for InitBodyState.
The barriers emit no machine instructions. The jump reset barrier reads
the position and descend fields and reserves $2 through $5 across the
boundary, keeping the immediate loads after the reset. File-local inline
helpers avoid two extra out-of-line copies of the splash calculation.
The standard SN flags are unchanged. The linker resolves PlayerAttackDefs
to 0x003d3a28. Both functions in HeroInitBodyState.cpp now match.

Run the following in the isolated dl build directory after linking.

~~~sh
python3 TESTS/trace_init_body_state.py /ProjectRYNO/assets/dl/boot.elf --linked build/boot_elf.elf --details
python3 TESTS/check_guber.py /ProjectRYNO/assets/dl/boot.elf build/boot_elf.elf build/code
~~~

The first check reports zero of 4,615 differing words and zero of 154
differing table entries. The second verifies the 0x481c-byte compiled
symbol and all linked Guber bytes. Prior experiments below are historical.
The old opt-in switch and private link definition are no longer needed.

`DOCS/progress/GUBER.json` records the final verified source state. `TESTS/guber_inventory.json` preserves retail entry sizes and
module bounds; `TESTS/check_guber.py` proves each replacement is an actual compiled
function with its original entry, size, section, and linked bytes. It checks all
module bytes, not relocation-masked comparisons alone. `TESTS/check_guber_layouts.py`
checks recovered layouts with the real SN compiler/assembler.

The isolated build script/logs/artifacts are in `build/guber-work/`. The snapshot
excludes generated `code/asm` while copying, then regenerates it with split. It
retains the established snapshot-only DnsCache.h case alias and unrelated Medius
D_168BAC linker alias. No shared build or Claude checkpoint was changed.

## Evidence and continuation

- GuberFunc's damager walk follows at most eight parent links in retail; the
  prototype's unbounded loop is not equivalent. The recovered bounded expression
  preserves retail behavior and instruction output.
- SN bool storage is four bytes. Retail byte fields use explicit u8; callback
  data, pointer widths, signed loads, and bitfields are checked against retail.
- Event allocation and payload copies preserve retail ordering and wrapping.
- GuberMoby initialization and migration stores need the documented source order
  to reproduce scheduled retail stores. Event scalar writes use inline helpers
  to reproduce stack-slot reuse.
- LevelBox unlock tests preserve signed shift semantics through inline helpers.
- GadgetBox clamping uses a fixed-limit reference helper; its identical switch
  branches preserve observed retail control flow. Do not simplify without checks.
- Shared `dead_reckon.cpp` received a coordinated owner-header merge required by
  Vehicle: complete tDR_Vars in dead_reckon.h, replacing three unknown stores with
  the verified position-history fields. DR_InitVars remains byte-exact. This is
  the sole necessary root-source exception; unrelated root work is preserved.

The C++ replacements use the documented VU0, MMI and scalar helpers.
No slots were widened. Original recovered function and variable names are
retained per Troy's correction (`PlayJumpLandSound`, not a new module prefix).
Flat existing linkage labels such as `GetTeam___dupe4` remain unchanged; original
source names use overloads where necessary. Global names include `LocalHostId`,
`sFreeEventList`, `sUsedEventList`, `pNetMobyClassEventHandler`, and
`s_juggernautIndex`.

12 split entries remain explicit assembly. They include additional suspected
remnants, so do not describe that number as a confirmed real-function count.
No worker, probe, or build from this task remains active. No commits were made.
The separate root-game progress CSV/summary was preserved; this report is scoped.

## Inventory

| Module | Compiled | Retained assembly entries | Classified debris |
| --- | ---: | ---: | ---: |
| GadgetBox | 77 | 0 | 7 |
| GameController | 28 | 3 | 2 |
| Guber | 11 | 0 | 0 |
| GuberEvent | 7 | 0 | 4 |
| GuberFunc | 14 | 0 | 5 |
| GuberMoby | 18 | 0 | 4 |
| Hero | 170 | 5 | 35 |
| HeroBehavior | 8 | 2 | 0 |
| HeroInitBodyState | 2 | 0 | 0 |
| HeroTransitions | 5 | 1 | 1 |
| LevelBox | 17 | 0 | 3 |
| LocalHero | 1 | 0 | 0 |
| Master | 3 | 0 | 2 |
| MessageHandlers | 1 | 0 | 0 |
| Targeting | 1 | 0 | 1 |
| Team | 2 | 0 | 0 |
| Vehicle | 22 | 1 | 9 |

## December 14, final 18 in progress

The verified production checkpoint is still AQ5hLD. These trials are isolated
in build/guber-work and do not change compiled totals. The local archive
Guber-381-drafts-20261214.zip at the ProjectRYNO root preserves seven
standalone comparison inputs. Run recheck.py there after extraction with
GASM pointing to a private split. This only checks masked instructions.
Use game_test.py --show to inspect the differences and link before promotion.

- Warp reached 574/576 in W2.cpp. HeroDev.cpp linked in WbyIYm with
  exactly six differing bytes from the baseline. Only sub.s at +0x40c
  and add.s at +0x410 exchange places. Reversing the two float assignments
  swaps mfc1 at +0x420 and +0x424 instead (xp16.cpp). See warp_end/NOTES.txt,
  w564.sched2 and wa574.py. The approved 0.866 and 1.15 immediate loads
  and matrix copy are used. The first-person mode constant 1 stays C++.
  D23 uses the small bootSettings address view through float then pointer
  in $2 to keep the addition operands in retail order. Before integration,
  move inline helpers into HeroMath.h and keep the real reference ABI of
  DeleteMotionBlur. devsync.sh is specific to the isolated WbyIYm snapshot.
- JumpTurnTrans in jump_end/clean.cpp reached 789/799. HeroJD.cpp
  linked both this and Warp in gRQnyW. Running python3 jdiff.py in
  build/guber-work confirms the ten and two remaining mismatches.
  s58/s59 split the D_220CA8 address around the grouped dot product.
  Offsets +0x2ac, +0x458, +0x50c and +0x940 store 16 bytes too high.
  The other six differences span +0x4cc to +0x4e8. See jump_end/NOTES.md.
  dlfuncs.txt 67716-67727 puts predictedPos in vf3 and the two top/bot
  pairs at 0x30/40 and 0x50/60. Do not invent a stack slot for predictedPos.
  Keep the 3.0f immediate in C++ per Troy.
- Vehicle HandleEvent___dupe2 reached 560/565. VehicleDev.cpp with
  evdev.yml linked in DvGSVQ. Running python3 vdiff.py confirms all 16
  jump table entries at 0x003d4790 and exactly five mismatched words.
  Keep the initialized GAME_GP_DATA definitions for D_220DB0/D_220DB4
  per game_section.h. Extern declarations add an instruction. Use the
  same link placement in the manifest when promoting the function.
  relative_end/v5off.cpp has vmaxw and move reversed at +0x220/224.
  At +0x440..448 the compiler prioritizes the final use of the position
  pointer over HeroDeathHeight. Both reads volatile give the right order
  but change the delay slot. Keep both loads in C++ per Troy.
- UpdateLedge in l18.cpp is 586/604 after linking in private snapshot
  fHpzJV. Recheck with bash lsync.sh from build/guber-work, using the
  HeroLD.cpp overlay and ldev.yml. No production changes. Remaining
  linked offsets in hex are 210 214 298 29c 394 39c 3a4 3b4 3b8 3bc
  3c0 508 50c 538 53c 540 544 648. From l23.cpp use ld649.py
  variant 10 (s64 collision mask in $5), ld657.py variant 11
  (group ground position store and transfer, then load and both
  vector additions), ld659.py variant 0 (scratch zero before
  wallNormal zero). Preserve escaped newline in l18.cpp. Start with
  ledge_end/l49.cpp, then ld628.py variant 23, ld629.py, ld630.py,
  ld633.py variant 2, then ld643.py variant 59 on l27.cpp. Pin testHigh
  and testLow pointers to $20 and $18 between ordered vector stores
  to match +0x78c..798. Branch-local wall constants and VU0_OP for
  forward fixed +0x1b4..1f4. Load gravity in both normalization paths
  before negating zOfsOnWall. Keep the ordered near load before ++step.
- RelativeZAngle reached 351/416 in relative_end/RelativeZAngleBest.cpp.
  Explicit accumulator dependencies and nonvolatile VU0_OPs let the
  comparison at +0x9c issue early. See relative_end/NOTES.txt for the
  remaining matrix and FUN_00544548 scheduling work.

## December 14, PredictLand and remaining work

AQ5hLD verified all 303 PredictLand instructions after linking. Hero.cpp
passed 200/200. Troy approved two position argument copies in addition
to the two frame copies and mask. HERO_LAND_ARGS keeps the pair
together in each nonvertical path. Preserve the shared source line for
vmove and vrsqrt in case 1. Splitting it inserts a nop at +0x1d8.
The projection, scalar arithmetic, branches and root selection stay in C++.

- Warp improved to 556/576 in warp_end/WarpBest.cpp. Keep the ordered
  camera flags store, grouped network stores and first matrix stores.
  wa536.py and wa537.py tested pointer types, mode loads and second
  matrix products without further improvement. See warp_end/NOTES.txt.
- JumpOrSnapJumpCheck still has 11 stack differences. Prototype line
  17475 and dlfuncs.txt 68809 identify only hitFrame on the stack.
  No speculative padding. jump_end/jt.cpp starts JumpTurnTrans with
  two states. Continue at 0x0051e2e0 per jump_end/NOTES.md.
- Investigate the split at func_00526518. ResetHero at 0x00512474
  references 0x00526520 for fps.fVars.special_target_func. Prototype
  mpFPSCam_NetTargeting(FpsCamVars &) matches the locals. The first
  eight bytes appear to precede the callback. Keep one pending function
  and leave lowercase symbols unchanged. See relative_end/NOTES.txt.
- Prefer h87/RelativeZAngleBest.cpp over relative_end/r1.py despite
  the lower difference count in the latter. Check the early compare
  and register lifetime. For FUN_00544548 keep g95/eg39b.cpp. Reusing
  the checked source name pointer in eg534.py changes register allocation
  and shortens the code. None of these drafts were enabled.

## 95% checkpoint (historical)

December 14 snapshot e1oyN6 supersedes the earlier scratch notes below.
Hero.cpp passed 199/199 and GameController.cpp passed 30/30.
SpawnLavaDeathParts matched all 141 words with the approved f14/f12
argument copies after loading &MU. The color uses C++.
GB_FindValidResurrectionSpot matched all 168 words. Keep the ground
query center load, axis store, radius transfer and approved radius copy
together with the two VU inputs. Splitting that sequence moves the
4.0f load. The second spot check uses the SN quadword calling convention
for both vectors through a target-specific function pointer cast.

Troy also approved two frame-bit copies in PredictLand. The isolated
pl526.py trial still swaps the position argument copy with mul.s at
0x234/0x238 and 0x3b8/0x3bc. Keep the retail assembly until resolved.
The five approved copies apply only to these three functions.
No additional barriers or arithmetic helpers were introduced.

Targeting func_0054AF48 meets D21. The preceding jr at 0x0054af40
returns after its delay slot. The next 112 bytes contain only register
adjustments and nops, including the last four bytes of slot alignment.
debris465.py checked the retail load segments for pointers, direct jumps
and relative branches and scanned split assembly for references. Only
the local labels matched. JUNK_ASM preserves the slot. This removes 108
body bytes from the denominator without adding a compiled function.

### December 14, CheckGrindAtPos

JGClS9 passed all 192 words. Keep PlaySound immediately before
CheckGrindAtPos with GRIND_PRECISION on both so the incoming stack
arguments use the quadword save area. The volatile input position store
belongs after work[2] in the stack layout. Passing the downward offset
through a float then s64 in $3 keeps the transfer order.

### December 14, VU immediate loads

uKJO6s verified SpawnWaterBubbles and ToggleFPSMode. Troy allowed the
two immediate VU transfer sources, the collision mask in PredictLand
and the color in SpawnLavaDeathParts. Additional scalar load/store
cases are CheckGrindAtPos, GB_FindValidResurrectionSpot and Warp.
The VU transfers in the two new matches use native register assignment
to keep qmtc2 in the branch delay slot.

### December 14, three further matches

TMpl4Q passed with Turn3D_XYZ, ThrowWrench and SwimSurfTransition.
The second set of user-approved scalar load/store cases covers those
three functions, PredictLand and SpawnLavaDeathParts. HERO_STORE_TRIG
handles the rotation stores. SwimSurfTransition pairs the ray start
with the hit height and uses a separate local for the adjusted height.
The linked totals are 375/399, five functions from 95%.

### December 14, six additional linked functions

Five user-approved D25 load/store cases passed together in KxcuMQ.
The exceptions are limited to these sites. UnderwaterTransitions loads
position Z with lwc1. SpawnWaterSplash uses swc1 for the first trig
component. DoBehavior_Swim reads previousState with lw after qmfc2.
DoBehavior_Jump uses lwc1 for behavior.z. GB_CheckForCheaters stores
the disconnect and help flags with sw and sb. All branches and scalar
arithmetic remain C++. The jump loop retains the retail final preload
of the adjacent ObjectList word, which is never used.

QueueGadgetEvent___dupe2 (0x00548620, 1,004 bytes) passed in tRP9eH.
Its source name is QueueGadgetEvent. SN calculates incoming stack
offsets using the previous function's register precision. Keep
GetGadgetSpeed immediately before the overload with both instances of
GADGET_EVENT_PRECISION. The repeated first register is intentional.
This checkpoint has 372/399 functions. Eight more reach 95%.

### Historical trials before the six matches

Scratch nine.py runs game_test.py for the nine candidates and saves
nine-<symbol>.log. All nine have retail sizes. The December 14 check
found 23 differing words before relocation checks.

| Symbol | Differing byte offsets |
| --- | --- |
| UnderwaterTransitions | 0x20, 0x24 |
| DoBehavior_Swim | 0x9c4, 0x9c8 |
| SpawnWaterSplash | 0x190, 0x194 |
| GB_CheckForCheaters | 0x10c, 0x110 |
| SpawnWaterBubbles | 0x1a0, 0x1a8 |
| ToggleFPSMode | 0x1a4, 0x1a8, 0x1ac |
| FUN_0052cba8 | 0x96c, 0x970, 0x974 |
| GB_FindValidResurrectionSpot | 0xf8, 0xfc, 0x100 |
| Turn3D_XYZ | 0x1b8, 0x1bc, 0x1ec, 0x1f0 |

For GB_FindValidResurrectionSpot prefer rs464.cpp. It uses the prototype
GetGroundZ(vec4, int, float, moby *, float) by value. In rs461.sched2,
cycle 9 issues the store and transfer group before the center load.
rs458.cpp corrects that order but issues 4.0f too early at cycle 11.
The separate th9, la9 and su9 NOTES.txt files cover ThrowWrench,
SpawnLavaDeathParts and SwimSurfTransition. Keep their prior drafts.

The linked count remains 366. Keep these trials under build/guber-work
out of the manifest until the instruction and relocation checks pass.

- Prefer j375/proto.cpp for FUN_0052cba8. WaterTile and collDamIn
  pointers and the CollDamageMobyDirect___dupe2 call at +0x944 were
  checked. The last three words at +0x96c through +0x974 still differ.
- t375/NOTES.txt covers the two Turn3D_XYZ scheduling conflicts.
  The latter store aliases the hero rotation load at insn 643.
- r375/NOTES.txt covers GB_FindValidResurrectionSpot (165/168).
  Grouping the loads with conversion allows a constant to issue early.
- For GB_CheckForCheaters compare ck443.sched2 block 8 with
  ck444.sched2 block 6. Only the latter groups the first timer reset
  with setting the disconnect flag. That fixes the body but changes
  the prologue. ck442 and ck446 through ck450 did not beat g85/ck.cpp.
- u451.py tests scalar casts for UnderwaterTransitions, still 46/48.
  bu454.py tests narrowing the scale before a native vector transfer.
  Keep bu416.cpp. No new assembly exceptions used.

HandleEvent passed at 0x350 bytes. Passing individual byte references
through readByte preserves the three addiu stack addresses. spawnCritter
keeps the common spawn, owner and hit point operations in each event arm.
The return event uses update3709_t::death at 0x2b0. The typed version
in Hero.cpp checks the prototype size (0x2e0) and death offset at compile
time. The isolated link and baseline comparison passed again.

December 14 follow-up under build/guber-work (no new matches):
- snew/try1.py through try3.py tested state aliases and local layout in
  DoBehavior_Swim. Keep the 770/772 candidates below.
- wnew/NOTES.txt records SpawnWaterSplash at 166/168. The multiply
  feeding MB_randRange still issues before the second trig store.
- cnew/NOTES.txt records the failed pointer binding and threshold tests
  for GB_CheckForCheaters. Keep g85/ck.cpp.
- u433.py and u435.py tried pinning the 0.4f constant and volatile
  registers. Keep u217.cpp. j434.py changed earlier code in the jump.
- bu437.py tested union bitfields for the bubble scale. The compiler
  rejects both s32 and s64 bindings to vf2 (bu438.py, bu439.py).
  Keep bu416.cpp and fp416.cpp as scratch candidates only.

ForwardThrust now matches at 0x240 bytes. For the initial and Y rotations
combine prot3w with the sine mtc1, then extract cosine with vecLowFloat.
Only the first trig scratch store in each pair needs volatile ordering.
The W lane of vf1 survives the subsequent xyz move as it does in retail.

GetJumpPeak passed the full link at 0xfc bytes. Troy approved using
VEC_LOW_ORDERED on the float held in $1 for this function only. The transfer
keeps the half-step constant ahead of both loads. Use unsigned address
registers for velocity and outTicks to preserve their saved registers.

The earlier December 14 links added 5,536 bytes across five functions.

- GetHeroRelativePolarVector in Hero.cpp (184 bytes). Binding the radius
  to $f12 and the scaled cosine to $10 as a float puts the stack adjustment
  after both multiplies. HERO_READ_COSINE transfers the rotated low word
  with mtc1 after the destination load. No empty barrier is needed.
- GadgetTransitions in HeroTransitions.cpp (3,676 bytes). Read ground.dist
  again in each second descent test to schedule the floating-point copy.
  Passing the state timer through an unsigned register before its signed
  comparison preserves the branch delay slots.

Scratch under build/guber-work is excluded from the count. h95/w45.cpp
matches 548/576 words of Warp at the retail size. h95/x11.cpp and
h95/x21.cpp are both four words off for Turn3D_XYZ. See h95/NOTES.txt
for the remaining offsets. For DoBehavior_Swim, b95/ds36.cpp matches
770/772 with the store and immediate reversed at 0x9cc and 0x9d0.
b95/ds54.cpp moves that discrepancy to the load and transfer at
0x9c4 and 0x9c8. ds396.sched2 shows why the compiler chooses the load
first. ds36proto.cpp and ds54proto.cpp correct SpawnPart_034 to the
dlfuncs.txt signature (two vec4 references, two floats, packed color)
without changing those scores. The prototype lists float len at sp-0x50.
ds430.py combines the VU store and transfer, leaving the 0x9cc pair.
Changing the comparison width in ds431.py did not improve it. Wider
transfer outputs in ds432.py made the match worse. g95/eg39b.cpp reduces the end-game routine to 93
word mismatches plus an incorrect relocation. Do not promote it yet.
g95/NOTES.md tracks GB_CheckForCheaters (two differences) and
GB_FindValidResurrectionSpot (three). b95/NOTES.txt covers the jump
and swim transitions.

PlayFootStep, ScaleMotion, ScaleRelativeZ and MulScalarRelativeZ passed
the full link in Hero.cpp. Each uses an explicit binding to the EE's
hardwired zero register. PlayFootStep selects zero when the ground is
not magnetic. The three motion routines use the register in a 64-bit
C++ addition so SN GCC emits the retail register copy. There is no inline
daddu instruction, new helper or empty barrier. In the two relative-Z
routines the paired vector loads keep the copy after the matrix load.
These matches supersede the scratch notes below.

RotateAroundPoint passed the full link after placing the rotation load
after the pivot transfer. The real qmtc2 operation uses the memory
clobber described in GAME_VU0.md. No empty barriers were added.

Current candidates under build/guber-work (ignored, not counted):

- u217.cpp, UnderwaterTransitions, 46/48. The two volatile loads at
  0x20/24 are reversed. Returning zero through a shared label fixed
  the branch delay slot. Reversing the loads in C++ schedules 0.4f
  too early (u219.cpp). SwimSurfTransition in b95/sw8.cpp has eight differences
  including reversed loads at 0x78 and 0x1f4 and argument setup at 0x2e0.
- t87/ca3.cpp, DoBehavior_Jump (FUN_0052cba8), 633/636. The first
  water cluster is solved with vmove/vmul/vaddy together. Behavior.z
  loads before the branch at 0x96c instead of after the delay slot.
  Before integration bind CollDamageMobyDirect___dupe2 and reconcile
  CollMobysSphere_Fix with the existing collision record declaration.
- h87/ThrowWrenchBest.cpp differs by ten words in the second rotation.
  h87/xbest7.cpp for Turn3D_XYZ still differs by seven. Keep the existing D25 limits.

- g87/eg7b.cpp is an unverified reconstruction of GameControllerEndGame.
  Keep its uppercase placeholder until it matches and is registered.
- For the particle functions, water90base.cpp is six words off and
  lv10.cpp is ten off. w238.py tested memory clobbers and point binding.
  lv239.py through lv243.py tested the utility pointer and grouped trig
  transfers. None improved the original scores. t86/b2m.cpp loads a
  vector constant from memory rather than building 1.15f in a GPR.
  b224.cpp gets the constant but misses the qmtc2 delay slot.

The 356/400 checkpoint adds UpdateReactionEffects and
_GameControllerHandleReceivedKillMessage. Both match at full link.
D_220BB8 uses GAME_GP_DATA like D_220BB0. The GameController game-over
record now includes team and player statistics through 0x730, using
the tTeamStats and tGameOverData layouts in dltypes.txt.

## Toward 90%

Six more linked matches are needed for 90%. The following scratch paths
are relative to build/guber-work and are excluded from the build.

- g87/jh33b.cpp has 627/636 matching words for the proposed DoBehavior_Jump
  (FUN_0052cba8). At 0x65c..0x668 the vector store and scalar multiply must
  precede the vector move and multiply. At 0x974..0x984 load behavior.z
  before 1.5f. Reordering the four declarations and combining the two VU
  operations did not resolve these. Leave the assembly symbol unchanged.
- h87/Turn3D_XYZBest.cpp is seven words off. h86/GetJumpPeakBest.cpp
  has four differences at 0x4c and 0xc0..0xc8.
- u185.cpp retains the six-word UnderwaterTransitions attempt. The union
  variant in u185.py gets bc1t but still moves the position load too late.
- g87/ev5b.cpp has eight differences in HandleEvent, including three stack
  addresses formed with ori instead of addiu. Pointer casts in ev186.py
  did not improve this. See h87/notes.txt, g87/NOTES.md and t87/NOTES.txt
  for the workers' experiments. Only the linked inventory counts as progress.

Turn3D passed the full link with the fffi argument order in dlfuncs.txt.
Keep the matrix transform together and extract both scalar components in
the same MMI expression. RotateAroundPoint remains two words off in
build/guber-work/r2g.cpp (0x0c and 0x10) and rot2.cpp (0x1c and 0x20).
GB_FindValidResurrectionSpot still schedules the 4.0f constant early
in g86/r22b.cpp. Moving radiusScale around the vector operations did
not change the result.

SetBankTwistSway and DoBehavior_JumpAttack passed the full link. Keep
armScale in f12 across all three branches. The jump attack uses a 0x30-byte
collision damage record at offset 0x20 in the local workspace.

FPS_SetCamera matches all 255 instructions. The resetHeight and reset
paths differ by the VU0 vector reload. Preserve the source line with
the gain and division for the final camera pitch adjustment.

DoBehavior_NonMoving and DoBehavior_Walk passed together. Preserve the
rate and speed division on one source line in DoBehavior_NonMoving
because the SN assembler interlock changes with debug line boundaries.

JumpThrustGrav and RelativeXYComponent are linked. Hero.h now defines
the prototype's HeroNPJumpThrustStage. The inverse rotation in
RelativeXYComponent follows GetHeroRelativeGroundAngs with a different
stack layout and returns the local XY length.

mp_PlayHelp now matches. The message tag table at 0x003d3e48 is const.
This lets SN issue both address calculations before the two loads. Keep
the help queue layout consistent with the file-local type in help.cpp.

Death, UpdateWalkAnim, JumpTranslation, DoBehavior_ComboAttack and
DoBehavior_FlailAttack passed the full link. Death uses playerStateMessageId[4]
at 0x00212108 and ST_PlayerStatistics at 0x0020b480. TheGame.m_ResetWorld
is at 0x003392a8. Its field offset and the 0x2a0 player statistics stride
come from dltypes.txt. The retail DeathsPerLevel modulus is 20.

The const walk speed table view and the small-data declaration for
PlayerWalkTransDelta reproduce the retail instruction order. UpdateWalkAnim
replaces FUN_00521818 in the symbol map and inventory.

## 2026-12-13 Guber batch

Reached 340 verified functions (85%). The seven latest matches are
all in Hero.cpp. SendGetHitMessage at 0x005198b8 uses tNW_GetHitMessage
and the three arguments read by retail. The prototype also names two
trailing parameters that retail never reads. The MMI load and paired
pextuw and mtc1 reproduce the momentum extraction. The uppercase symbol,
inventory and manifest now use the recovered name.

For the next session, rot2.cpp has two swapped instructions at 0x1c
and 0x20 in RotateAroundPoint. UnderwaterTransitionsBest.cpp reached six
differences in u129.py (variant 2090). t87/predict.cpp has eight
differences in PredictLand. g87/wa10b.cpp has ten differences
in UpdateWalkAnim. These candidates remain outside production.
No additional D25 exceptions were used.

KneeBumpMotion matches all 320 words. Use CollOutput.normal directly
at offset 0x40. Preserve the destination address across ScaleRelativeZ
with a bitwise union so SN keeps $18 separate from the argument.

Resurrect matches at 0x0051a110. The mission spawn point and multiplayer
respawn paths share one function. Verified the renamed callees in the
full linked image, including GB_GetCOOPRespawnHoverBike and MakeAvailable.

CreditKill matches at 0x0051a998. The prototype identifies the function
and its tNW_KillDeathMessage argument. Updated the uppercase placeholder
in symbols_text.txt, the manifest and the Guber inventory.

GetIdealThrustFromPad matches in Hero.cpp. Preserve 128-bit register
precision for $16 and the packed input built with pextlw and pcpyld.

The preceding two matches are ScaleRelativeXY and MulScalarRelativeXY in
Hero.cpp. xySplit.cpp separates the scalar transfer from the initial
matrix load. mulClean.cpp uses a union for the X scalar and a float
for Y, preserving two copies from the original register.

Troy kept D25 unchanged. Do not insert daddu helpers for ScaleMotion,
ScaleRelativeZ or MulScalarRelativeZ. zx0.s shows the self-copy in the
branch delay slot. In zx.cc.sched2 it appears in the correct position
but SN removes it before emitting zx.s. No new barriers are permitted.

The preceding six matches are
VerticalThrust, KillGadget, WallSloopMotion, GetHeroRelativeGroundAngs,
WhoHitMe and SpawnLavaAssParticles. All are in Hero.cpp.

The preceding batch added GetGroundCollTestVecs,
CheckForSquattingYourAss, AddGravity, GetAutoTargetMoby, ComputeTargetScore,
ComputeTargetScoreSpherical and CheckFloorOkAhead.
The squat check keeps its float limit and state comparisons local to the loop.
The target score uses distinct yaw and elevation temporaries. Keep FastArcTan
declared before both scoring routines. WallSloopMotion now matches. VEC_LOW_ORDERED
with the zero register keeps the second andi in its retail delay slot.
The same transfer in SpawnWaterSplash reduces differences from 12 to six
in water90base.cpp. The initial position stores and a trig store remain.

In g87/NOTES.md, fp19b.cpp has
three mismatches for ToggleFPSMode around the Level branch. ev5b.cpp has
eight for HandleEvent including three stack address calculations. mp_PlayHelp
in b75/mp_PlayHelpBest.cpp swaps the load and address calculation at +0x88.
GB_CheckForCheaters in g85/ck.cpp swaps the byte store at +0x10c with
the loop index reset. The explicit back edge in ck100.py made this worse.
help89.py through help92.py tried pointers, local register bindings and
index widths without resolving it. The byte-offset variants in mp100.py
also failed. ScaleMotion in sm2.cpp now differs by two words. Using sqc2
for the behavior vector fixed the final store order. The scale transfer
still needs mfc1 $2 then daddu $2,$2,$0. sm111.py and sm112.py varied
operand constraints, type widths and register bindings without matching.
RotateAroundPoint in h87/r8save.cpp has eight differences. CheckGrindAtPos
in g87/gr5b.cpp differs at 91 words, including sd/ld vs sq/lq saves.

WhoHitMe matches with explicit parent traversal and shared exit labels.
This prevents loop-invariant hoisting of three class and gadget constants.
The CollDamage symbol resolves to CollOutput + 0x80. SpawnLavaAssParticles
uses MU.GetVectorSphere and the prototype SpawnPart_004 and SpawnPart_025
signatures. Both linked exactly. SpawnLavaDeathParts remains ten words
off in lv10.cpp, and Turn3D has five prologue saves out of order in turn5.cpp.
GetHeroRelativeGroundAngs matches using fastSqrt and an unpinned sine
temporary with FLOAT_BITS_ORDERED on the Z rotation. ForwardThrust in
t87/fw7.cpp is seven words off, including two similar rotation swaps.
KillGadget now matches at 0x174. Its old ID test must remain even though
the compiler merges the final slot checks. See g87/KillGadgetBest.cpp.
VerticalThrust now matches with the e constraint on the magnitude input
to qmtc2. That keeps the transfer on $2 during delay slot optimization.
The linked 0x1b8 function uses the existing Hero.cpp signature.
UnderwaterTransitions remains eight instructions off in h87.

SpawnWaterBubbles still needs the immediate transfer scheduled in the branch
delay slot. See h87/notes.txt for variants. No explicit waits were added.

The preceding three additions
are IsTired, SpawnWaterWake and CancelGravity. All three are in Hero.cpp.
IsTired matches in C++ with the health ratio calculated on its own line.
For CancelGravity the ground normal uses vf0w as the vrsqrt numerator.
The assembler emits the timing instructions. This also works for five
existing Hero calculations and the shared vehicle exit helper after
separating ACC operations and the square root.

SpawnWaterWake calls SpawnPart_046 with the prototype signature from
dlfuncs.txt. The final water height pointer is passed in $6. The root
partupd.cpp implementation calls that register an integer lifespan.
Both encode the same call ABI. Leave investigation of the root definition
to the root owner.

Troy declined representing unidentified stack space in JumpOrSnapJumpCheck.
Keep it in assembly until the locals are identified. dlfuncs.txt confirms
hitFrame at sp-0x30, which is offset 0x20 in the retail 0x50 frame.
Do not use empty barriers outside InitBodyState.

Workers finished. Scratch under build/guber-work includes h86/p2.cpp
(GetHeroRelativePolarVector swaps the stack adjustment and vector load),
g86/r22b.cpp (GB_FindValidResurrectionSpot has five differences at the
4.0f load), t86/b2m.cpp (SpawnWaterBubbles loads a literal from memory
instead of an immediate), and t86/s12.cpp (SpawnWaterSplash has 12
differences). None of those candidates counts toward coverage.

The preceding pass added six.
ThrustToMotion uses two separate D25 zero loads to construct the vector.
SpawnWaterDrops uses a contiguous MMI rotation and two low-word transfers.
The remaining four are GetAnimScaledVal and three Vehicle functions
(GB_VehicleExitPassenger, GB_VehicleExitDriver and GB_GetCOOPRespawnHoverBike).
Troy approved the two individual FPU conversion helpers in HeroMath.h for
GetAnimScaledVal. The SN disassembler prints trunc.w.s for the same encoded
word as retail cvt.w.s. Keeping the intermediate in an FPU register avoids
an extra transfer pair. No other function needs these helpers.

Updated 19 uppercase FUN_ symbols for compiled functions with source names,
including SetGadgetLevel. GetGadgetEvent___dupe2 distinguishes the GadgetBox
link name from Hero's GetGadgetEvent. Lowercase func_ and assembly-only names
remain unchanged. Run a fresh isolated split before comparisons with new names.

The earlier batch added 31 exact functions.

Scratch h85/foot7.cpp has seven mismatched words for PlayFootStep.
h85/GetHeroRelativePolarVectorBest.cpp has 11, including the stack
adjustment and pextlw ordering. u85.py got UnderwaterTransitions to eight
differences. g85/ck.cpp still swaps the byte store and index initialization.
ScaleMotion
(sm4.py) differs at +0x08, +0x10, +0x3c and +0x54 due to the scale
register and store order. No new empty barriers were used.

The last four matches in that batch are InitTweakers, SurfBob, GB_DisplayGameOverMsg
(including the switch table at 0x003d4c90) and GB_GetNumVehicles. The split, inventory and compiled slot now
agree on the start of Vehicle at ROM 0x43cbd0. The total entry count is unchanged.
Scratch hit80.py reached two differences for SendGetHitMessage at +0x38
and +0x3c. The grouped MMI variant regressed. WhoHitMe needs a different
second switch tree (h80/who.py).

The first 27 matches today add 16 Hero, nine GadgetBox and two Vehicle
functions. This includes the previously pending GB_QueuePrintMsg, both
vehicle entry checks, and four jump tables. Both state tables use the
Hero enums from HeroInitBodyState.h. Empty barriers remain exclusive to
InitBodyState. The other AI owns the root game sources and shared tools.
Use build/guber-work/checkpoint80.sh to copy tools into a private snapshot.
The Qo2UrW snapshot needed a make retry after the assembler stalled on
space.cpp. The slot audit and comparison to the previous baseline passed.

ConvertToJuggernaut preloads the next entry in the original loop delay
slot. The last load reads ObjectList immediately after the ten player
pointers and discards it. The prototype's 70-byte message buffer starts
at 0x003392b0. For SpawnBackpack, keeping the two interface checks separate
preserves the hero pointer in the gravity load. For HandleLockon, a vec4f
temporary for the length preserves the store in the floating branch delay slot.

Local scratch under build/guber-work includes h80 (Hero), g80 (GadgetBox
and Vehicle), t80 (GameController and water effects). QueueGadgetEvent is
the one remaining GadgetBox entry. Its callee-save widths still differ.
GetJumpPeakBest.cpp has four differences. Keep all unmatched candidates
out of the shipped source and progress tally.

## 2026-12-12 Guber batch

Stopped at the requested 70% checkpoint. Eleven additional definitions
passed the full link and retail checks. All workers stopped. Empty compiler
barriers remain authorized for InitBodyState only.

- Hero gained KillLoopingSounds, ForwardComponent and RelativeZComponent.
- GuberMoby finished with GetMasterHandler and GetBestMaster.
- GadgetBox gained Init, ActivateMod and the post-FX AddPoolMod overload.
- GameController gained GB_DisplayFragMess. Keep the GP definition of
  g_CurrentFontName after this function for its absolute load.
- Targeting gained GB_SetGunpointMobyIfTarget. The prototype remoteTarget
  XOR and retail load identify g_nethash at 0x0021db4c.
- Vehicle gained GB_VehicleCheckBadHotSpot. The original 0x0053e118 slot
  starts with eight bytes of orphaned epilogue. The switch at 0x0053e120
  matches the prototype cases and all 13 words at 0x003d47d0. The split
  adds one inventory row and one debris region. It removes eight debris
  bytes from the function byte denominator and keeps 400 functions.

Next candidate in local build/guber-work/b109/GB_QueuePrintMsgBest.cpp
passed the object comparison only. Verify GB_msg02 at 0x003552a0 and the
two timer aliases before linking. No credit taken. The gc109 candidate
for GB_CheckForCheaters and hero109FUN_005198b8.cpp each have a pair of
swapped instructions. Continue with ordinary C++ scheduling.

## Previous Guber batch

Seven additional functions passed the full link and retail checks.
Hero adds RotateAroundCG, GetSnapJumpSnapWindow and FriendlyToTeam.
Vehicle and GuberMoby add their FriendlyToTeam overrides. GameController
adds GB_CheckResurrectionSpot and GB_UpdatePlayerHillTimeList. The three
team checks use a narrow comparison result to preserve the transfer from
$2 to $4. Separate VU transfers preserve the pivot setup before the call
in RotateAroundCG. No new empty compiler barriers were used.

CheckForSquattingYourAss is still assembly. Scratch sqbase108.cpp uses
a backward branch and an explicit vector of ones to avoid hoisting death
state constants. It matches the prologue up to offset 0x54, where retail
has a loop alignment nop. The first vector loads also need rescheduling.
sq108 through sq113 tested register constraints and alternate loops.
GetGadgetLevelDef still has a reversed pointer add and return-address
reload at offsets 0x28 and 0x2c. See event/GetGadgetLevelDef_ref.cpp
and gg108.py in build/guber-work. All three workers are finished.

# Next recovery work and known traps

- Core: `GetObject___dupe2` is one redundant argument-move short despite its
  correct 0xf0 size; `CreateReservedObject` and `CreateMaster` need initial list
  base/register scheduling. `DeleteMaster` differs in two load/store positions.
  Best candidates and exact offsets are in `build/guber-work/core/NOTES.md`.
- GuberFunc distance: correct 0x88 size, nine differing words; VU arithmetic is
  established but integer register allocation and scratch-store scheduling differ.
  Keep the real function in assembly until exact. Integrated helpers use no VU asm.
- Master selection, migration-update and event-dispatch
  paths still need recovery. Candidate functions remain in `main/` scratch.
- GadgetBox: `IsGadgetQuickSelectable` misses two conditional-move words;
  `GetGadgetLevelDef` differs in final pointer-add/return scheduling;
  `GadgetAmmoAdd` swaps saved registers and comparisons. Mod loops have additional
  allocator/induction differences. Retain the unused-but-observable
  `GetActivePostFXMod` call in the completed active-weapon getter.
- `HasGadget` uses a u8 result and local u64 byte/bit extraction. Retail and the
  implementation return the full register value 0 or 1 for all 256 possible
  level bytes. SN native bool normalization changes instructions; the explicit
  width preserves the observed ABI. Its RemoveGadget caller also remains exact.
- GetAnimScaledVal and GB_GetPlayerScore are now exact.
- Vehicle driver teleport's second call passes gettingOut=true, unlike the
  misleading prototype pseudocode. Targeting rejection uses <=0 hit points to
  preserve retail NaN behavior. Keep the verified FXSpawn empty-object size 1;
  an unsized byte-array declaration changes address-load scheduling.
- Hero `SendConvertToJuggernaut` uses `g_NetMessageId[11]`, not prototype [16].
  The explicit unsigned-byte transport-flags overload preserves the retail call
  ABI alongside the SDK's signed-char overload.
- `FUN_0053cc50` is now compiled as GB_GetNumVehicles in Vehicle.cpp.
- Vehicle `func_0053E118` contains a stack remnant followed by a real jump-table
  predicate at 0x0053e120. Do not classify the whole entry as debris.
- Fourteen classified remnants in Event/LevelBox/GadgetBox have no split branch
  references or aligned absolute-pointer occurrences anywhere in the retail ELF.
  Their instructions and original slots are preserved with JUNK_ASM, without
  counting them as recovered functions. Other suspicious entries remain assembly.

The ignored scratch directory retains candidate files and detailed worker notes;
production source, this document, the retail inventory and the scoped report are
the durable handoff. Large untouched Hero behavior/state-transition paths remain
for later work; use Ghidra plus retail assembly before translating the prototype.

## Reproduction

From the existing build container, with a fresh isolated snapshot after serial
split and forced ELF compilation:

```sh
python3 TESTS/check_guber_layouts.py
python3 TESTS/check_guber.py ../assets/dl/boot.elf SNAPSHOT/dl/build/boot_elf.elf SNAPSHOT/dl/build/code --report DOCS/progress/GUBER.json
python3 ../tools/compare_elf.py ../assets/dl/boot.elf SNAPSHOT/dl/build/boot_elf.elf
```

The strict whole-game command is expected to report the documented 726 existing
differences; the Guber checker must pass with zero differences. Saved baseline
comparison, split/build and slot-audit logs are in `build/guber-work/` along with
`checkpoint.sh`, `baseline.elf`, `rebuilt.elf`, and `checkpoint-root.txt`.

## Active Hero continuation (2026-12-12)

User committed the 155-function checkpoint and requested Hero files first.
Lead owns Hero.cpp integration, manifests, and linked verification.
Parallel workers own scratch event/backpack helpers, multiplayer/help helpers,
and HeroTransitions.cpp respectively. Root game files remain outside this batch.
Ghidra retail metadata confirmed; decompiler currently throws Java RMI NoSuchObjectException.
Retail split instructions and prototype evidence remain available.

## Hero restart handoff (2026-12-12)

User requested a safe breaking point before restarting VSCode. All three workers
finished and stopped. New source batch: Hero.cpp gains GetJuggSafeTeam,
ZeroMovement, QueueGadgetEvent, PeekGadgetEvent, GetGadgetEvent, PlayBackpackIdle,
GetBackpackAnim, SnapAnim, GetStartWeaponGadgetId, CreateSheepDeathEvent, and
mp_PlayControllerHelp; HeroTransitions.cpp gains TryFlailAttack. Original names
and existing public addresses are retained. No new runtime globals.

Recovery details needed for continuation:
- Hero.cpp combined local check: 40/40 exact. HeroTransitions: 1/1 exact.
- GetStartWeaponGadgetId local initializer is compiled into its original
  32-byte constant slot 0x3d3dc8..0x3d3de8: 2,3,7,5,6,4,15,8.
- GetBackpackAnim retains original prototype local `int candidates[20]`
  (game_dl/guber/Hero.cpp lines18486..18493); this produces the retail0x50
  stack frame. No invented padding.
- ZeroMovement uses the established zero-quadword register idiom documented in
  GAME_VU0.md, without inline instructions; independent speed-store source order
  determines retail scheduling.
- QueueGadgetEvent loads isLocal/mpIndex before resolving gadgetID -1.
- CreateSheepDeathEvent serializes u8 locals: this compiler's bool is4bytes.
- GetJuggSafeTeam calls verified GetTeam vtable offset0x24; TryFlailAttack calls
  verified InitBodyState offset0x3c with four state arguments. No invented vtable
  struct or guessed callback members.
- SnapAnim preserves retail free-then-read-nextLayer order. Full MobyAnimLayer
  is in owner mobyanim_c.h (0x20). Existing private root mobyanim_c.cpp duplicate
  and partial pose-index view were merged into this header; field accesses use
  original names. This is the only required root implementation edit.
- Layer evidence: prototype mobyanim_c.h22..35 / dltypes.txt841;
  MobyAllocAnimLayer stride0x20; MobyFreeAnimLayer clears0x20;
  MobyAttachAnimLayer0x46f100 verifies all fields except pose index;
  AllocPoseCacheEntry0x46fce4 and FreePoseCacheEntry0x46fd10 verify signed16 at0x0e.
  Actual SN checks cover size and all12fields (586 total layout checks).

Remaining scratch research (all near-matches still explicit assembly):
- TransBackpackAnim0x110 vs retail0x114: fallback sequence/register/control flow.
  Do not assume cvt.w.s versus objdump trunc.w.s text alone implies byte mismatch;
  compare encoded instruction words.
- LookmodeTransition has matching0x130 size, six timeout-selection words differ.
- UnderwaterTransitions0xb8 vs0xc0: byte normalization and floating branch schedule.
- DeIceMe0x8c and IsPlayerLinkHealthy0xa8: register/store scheduling differs.
- Earlier UpdateStateHistory, PlayFootStep, KillLoopingSounds, ScaleMotion probes
  remain nonmatching; do not integrate them from candidate files.
- func_0053C8C0 and other Hero split remnants were not reclassified without a
  complete reference/boundary audit.

Local detailed evidence persists under build/guber-work/hero-events/NOTES.md,
hero-helpers/NOTES.md, hero-transitions/NOTES.md, and hero-main/NOTES.md.
Worker exact.cpp files are ready references; candidates.cpp may include failures.
The Ghidra bridge metadata works for the correct retail program, but decompile
calls fail Java RMI NoSuchObjectException. No Ghidra database edits were made.
Continue with Hero files first after restart, using independent scratch batches.
No commit, ISO packaging, emulator boot, or gameplay test performed.

Final restart checkpoint: /tmp/guber-checkpoint.LYczp1.
- 167 compiled functions across14modules; 14debris; 290assembly entries remain.
- Hero.cpp40compiled/170assembly; HeroTransitions1compiled/6assembly.
- All238,404 Guber module bytes and all128bytes in three compiled tables match retail.
- Isolated split, forced build, compiled-definition/slot/runtime-header audits PASS.
- Strict whole-game comparator still reports726 pre-existing differing bytes outside
  Guber. Entire loaded image equals the previous ASTRM/Guber baseline; root animation
  type merge therefore introduces zero executable differences.
- 586 actual SN layout/offset checks and18bitfield vectors PASS; diff whitespace PASS.
- GUBER.json, progress README and recovered-header index updated.
- All agents/probes/builds stopped. Changes are saved but NOT committed.

## Hero continuation after restart

Checkpoint /tmp/guber-checkpoint.zDSPbT supersedes the previous counts.
DeIceMe (0x51a790, 0x8c) matches with radius, radiusSqd, top, ideal_top,
bot, ideal_bot store order. LookmodeTransition (0x534c40, 0x130) matches
with explicit timeout assignments in both branches. Both linked exactly.
Hero.cpp now has 41 compiled functions and HeroTransitions.cpp has two.
Guber has 169 compiled, 14 debris and 288 assembly entries. All 238,404
module bytes and three tables match. Clean split, forced link, slot audit and
baseline comparison passed. Strict comparison still has 726 differences
in bytes outside Guber. Gameplay untested. No workers active.
RotateAroundCG remains assembly. The nonvolatile paired VU transfer probe
in hero-main/rotate.cpp matched size but had six scheduling differences
before the volatile variant (seven). Resume with the original Hero priority.

## Hero.cpp priority checkpoint, 2026-12-12

The lead integrated UpdateStateHistory and the workers' four Hero.cpp matches.
All workers finished. Continue InitBodyState first. This file now has 46 compiled
and 164 assembly entries. Guber has 174 compiled, 14 debris and 283 retained.
Snapshot /tmp/guber-checkpoint.GHxNcu passed split, forced rebuild, slot audit,
all 238,404 Guber module bytes and all three tables. Strict comparison retains
726 prior differing bytes elsewhere. Loaded image equals baseline. No gameplay test.

- UpdateStateHistory snapshots previous state and type before stores. The two
  identical timer values need separate stores in the verified source order.
- IsPlayerLinkHealthy uses the prototype timeDT local and explicit <= 1500 test.
- TransBackpackAnim uses long for the constant fallback animSwitch instead of
  prototype int to preserve the second comparison's independent register.
- ClearIdleTweakVals uses the member offset with a byte cursor to retain the
  Hero base in the loop. ResetTweakers uses both pointer and index induction
  across all 18 elements and the documented zero quadword register.
- Scratch evidence is in build/guber-work/hero-main/history.cpp, idle.cpp,
  hero-helpers/link.cpp and hero-events/verified.cpp. Earlier mismatch notes
  for these five functions are superseded. No compiler or layout changes.

## Larger Hero.cpp routines, 2026-12-12

Checkpoint /tmp/guber-checkpoint.Uq4Xay. All workers finished.
Hero.cpp now has 50 of 210 entries compiled, covering 5,556 of 89,264
inventory body bytes. This batch adds 2,032 bytes. Keep prioritizing larger
Hero.cpp functions before other files.

- FeetSounds (428 bytes) uses a 93-entry switch at 0x3d3c10..0x3d3d84.
  Checked the twelve non-default cases against retail and all linked table bytes.
- UpdateCameraData (608 bytes) uses the camera data pointer for the matrix and
  scalars, direct camera fields for vectors, and vehicle callback slot 18.
  The 16-byte jump gravity copy spans adjacent fields as in retail.
- GetSpecialIdle (612 bytes) shares the index across three loops.
- IsLoopingAnim (384 bytes) preserves retail order for all 46 animation IDs.

50/50 combined compiler check. Split, forced build, slot audit and baseline
comparison passed. All 238,404 Guber bytes and four tables totaling 500 bytes
match retail. 178 compiled, 14 debris and 279 remaining assembly entries.
Strict whole-game comparison retains 726 prior differing bytes. No gameplay test.

Resume under build/guber-work with anim2/trans.cpp (TransAnim six differences
around table lookup at +0x48, investigate PlayerAnimEnvTickCnts at 0x220cf8),
jump2/jump2.cpp (JumpLandTransitions seven differences +0xd4..+0xec, verify
PlayerWalkStartFrames before mapping), hero-main/init3.cpp (InitTweakers
0x31c vs 0x310, game type selection and store scheduling). All three remain
assembly. Camera and idle evidence in camera2 and jump2.

## Guber 50% function checkpoint, 2026-12-12

Snapshot /tmp/guber-checkpoint.AsS04d. All workers finished. This checkpoint
supersedes earlier totals. 203 compiled C++ functions, 197 retained assembly
entries, 71 preserved non-function regions. Of 471 original split entries,
400 are currently counted as functions. 203/400 = 50.75%. The 25 new matches
alone give 203/457 on the former denominator. Compiled function bodies account
for 21,632 of 236,300 bytes (9.15%), excluding alignment and debris.
Hero.cpp has 51 compiled, 124 assembly, 35 remnants. Continue larger Hero work
first. 5,700 of 88,876 Hero function bytes are compiled.

- Hero.cpp gained FPS_ResetCameraHeight. A local height before the state-type
  override recovers the branch and store order. DropFlag and DecHitPoints
  remain unmatched in build/guber-work/hero-main.
- GadgetBox gained 15 matches including ammo, mod, power and XP logic.
  g_GadgetMegaLevelInfos at 0x3de168 uses the existing 16-byte record.
- Guber and Master gained CreateReservedObject and CreateMaster. References
  to both list heads before the conditional reproduce register allocation.
- GameController gained six matches and Team gained GetTeamCount. NumTeams
  at 0x220dd8, sDroppedPlayerMsg at 0x354c98, sNumDroppedPlayerMsgs at
  0x222060 and g_NodesOwnedList at 0x355080 name existing storage.
  Node stride is 0x10. IsGameRanked uses the unsigned byte loaded in
  GB_StartGameStatsAdjust. See controller50, box50 and vehicle50 scratch notes.

Remnant audit (local build/guber-work/audit50.py, applied to pre-batch report):
57 newly classified regions comprise Hero 35, HeroTransitions 1, GameController 2,
GuberFunc 5, GuberMoby 4, Master 2 and Vehicle 8. These orphaned instructions
follow jr ra and its delay slot, with zero alignment where applicable. They
lack control flow and have no aligned absolute pointer or direct jump/branch
target into their ranges in the scanned ELF. Indirect use cannot be ruled
out by a static scan alone. All bytes remain at their original addresses.
0x53e0d0 follows the return, stack restoration and three zero words.
Keep 0x53e118 in assembly because a real predicate starts inside it.
Two GP stores use the original signed displacements -0x4000 and 0 in
retained assembly. Hero remnant declarations go last so the original
GetStartWeaponGadgetId initializer remains attached to its compiler section.

Clean split, forced build, slot/runtime audit and Guber verifier passed.
All 238,404 module bytes and 500 compiled table bytes match retail including
retained assembly. Whole-game strict comparison still reports 726 differing
bytes elsewhere. Baseline loaded comparison passed. 591 SN layout checks
and 18 bitfield vectors passed. No boot or gameplay tests. No commit.

## Follow-up toward 75% (2026-12-12)

Verified 245/400 (61.25%), 32,808/236,300 body bytes. Need 55 more
functions to reach 75%. Same inventory and exclusions. See GUBER.json for
the exact symbol list. Guber and Master now complete. Hero gains include
DecHitPoints, HandleStrafeMovement, MakeVisible, SpawnWaterRings, DropFlag
and GiveMeRandomWeapons. Shared tuning declarations live in tuning.h.
MakeVisible uses update/moby4244.h for pOtherGun at +0x64. GuberMoby
HandleClassEvent owns the table at 0x3d4b50 through 0x3d4b63.
GameController gains GB_UpdateNodeLockDown and GB_UpdatePlayerHillReward.

Clean isolated split and forced ELF build passed. Slot and runtime header
audit passed. All 238,404 Guber bytes and 520 table bytes match retail.
Whole-game strict still differs by 726 bytes outside Guber, unchanged from
baseline. 629 SN layout checks and 18 bitfield vectors passed. No gameplay
tests or commit.

Resume Hero first. InitGadgetBox and UnconvertJuggernaut verified.
HasGadget uses inferred u64 return with u8 caller narrowing. An s32 return
with explicit narrowing in the callee also matched in scratch.
Review b75/cleanexact.cpp before integrating CleanTemporaryWeapons.
The four iterations index two-slot arrays. Verify bounds and adjacent
storage for g_LastGadgetEquipped at 0x00220d70 first. GadgetBox GetGadgetLevelDef has a late scheduling
difference. ActivateMod has the right size but the slot address calculation
and loop setup still differ. Scratch variants are ignored. Recheck all
direct calls after linking since game_test masks relocations.

## Post-245 checkpoint (2026-12-12)

261/400 compiled (65.25%), 41,452/236,300 body bytes. 39 more functions
needed for 75%. No inventory changes. See GUBER.json for verified addresses.
Hero gains TransAnim, mp_IsHelpPlayed, mp_MarkHelpPlayed, CleanTemporaryWeapons,
PlayGetHitSound and GetPlayerInput. Hero vtable slot 12 and prototype identify the empty
GetPlayerInput at 0x525bf8. Keep the original D_001DFD70 alias for mpProfiles.
The shared profile definition now lives in gameglobals.h. PlayerAnimEnvTickCnts
and mpProfileUsed use explicit small data sections with default flags.
CleanTemporaryWeapons accesses four words from 0x220d70 despite the prototype's
two-slot declaration. The last two saved-byte accesses overlap tempWeapons.
The retail access range is known, the underlying array extent remains uncertain.

GuberFunc adds GB_GetDistSquaredToClosestPlayer3D.
HeroBehavior now compiles DoBehavior_IceCube. GameController adds random
resurrection selection, HUD setup and update, juggernaut update and both
state callbacks. GadgetBox adds both formatted upgrade and mod messages.
GB_QueuePrintMsg still differs in timer address generation (queue3.cpp).
Continue InitBodyState first. Scratch files under build/guber-work are ignored.

Clean split and forced link passed. Slot audit and baseline compare passed.
All 238,404 Guber bytes and 520 table bytes match. Whole-game strict comparison
still finds 726 differences elsewhere. 674 SN layout checks and 18 bitfield
vectors passed. No gameplay test or commit.

## Historical InitBodyState experiments before the exact match

Production still uses INCLUDE_ASM. No credit toward the 261/400 count.
The 0x481c-byte routine spans 0x5301f8..0x534a14 (exclusive). The dispatch
at 0x53032c uses 154 absolute pointers at 0x3d42b0..0x3d4518. Of these,
72 go directly to the shared tail at 0x534728. The remaining 82 labels
share 54 destinations. Static tracing covers every word between 0x530334
and 0x534728. Counts include delay slots and shared blocks, so do not add
the per-target byte totals. Several paths enter the tail at +4 or +8, or
return early via 0x5349dc. Retain the original switch and table ownership.

Run from dl in the compiler container. The first command works on a clean
checkout with the original ELF. The second uses ignored local drafts.

```sh
python3 TESTS/trace_init_body_state.py ../assets/dl/boot.elf
python3 TESTS/trace_init_body_state.py ../assets/dl/boot.elf --candidate build/guber-work/s53.cpp
```

The scratch draft build/guber-work/s53.cpp covers all 82 explicit
labels. The previous partial ibody.cpp is obsolete. With GASM pointing at
a private split dl tree, run these from build/guber-work in the container.

```sh
python3 compareinit.py s53.cpp
python3 compareinit.py s53.cpp 43
python3 ibcalls.py s53
python3 linkbody.py s53
python3 ../../TESTS/trace_init_body_state.py ../../../assets/dl/boot.elf --object /tmp/s53-comparison/a.o
python3 ../../TESTS/trace_init_body_state.py ../../../assets/dl/boot.elf --linked /tmp/s53-comparison/test.elf
```

The optional decimal argument selects one table index, -1 for the entry,
4 for the shared tail. s53 scores 4593/4615 in a per-span subsequence
comparison masking branches, calls and address operands. This measures
tuning progress only. The private link uses definitions
from /tmp/guber-checkpoint.Vnqsmg/dl/build/boot_elf.elf plus the retail
PlayerAttackDefs address. Set GBASE to a verified linked boot_elf.elf after a
container restart. All 616 linked table bytes match, but the linked body
still has 44 positional word differences (150 bytes).
The function symbol is exactly 0x481c (section rounded to 0x4820). All
154 table offsets match and the 182 direct calls have the same target
counts. Preserve the 0xe0 frame. The current draft uses message ID
0x2120f8 and network flag +0x7f8. Verify PlayerAttackDefs at 0x3d3a28 and
move update4246 into the proper header before integration. Require a linked
match for both the routine and its 616-byte table.

Reusing speed for params[9] in state 43 restores the fp load order.
Keeping actor in a0 across the conditional PlaySound call restores the
jump branch delay slot. Apply volatile access to individual sinCos writes,
not the whole local, to keep network stack reuse and delay slots intact.
The final 187 words of the shared tail now match after normalization.

A local copy of the files and scripts is in build/guber-work/InitBodyState-s53.zip.
A second copy lives at D:/Repos/ProjectRYNO/InitBodyState-s53.zip outside
the repository because make clean deletes build. Extract to build/guber-work
if needed. The zip excludes ELF, object and asset data.
Keep the ignored local candidate with s43_game_vu0.h and s44_fastfunc.h.
The two scratch headers isolate the D25 transfers and ordered zero. Move
the helpers to the respective owner headers only when integrating. No
inline scalar constants outside D25. The only extra linker symbol is
PlayerAttackDefs. PlayerWalkStartFrames[2] has 15,16 at 0x220bc0. Keep its
extent for the correct la expansion. State 0x16 matches by reading
hitMoby->collDamage directly in the guard and both array references.

Remaining linked positions in s53 are listed by representative state.
Ranges are contiguous layout intervals, not the union of executed paths.

| State | First difference | Words | Area |
|---|---|---:|---|
| 0x7e | 0x5305c8 | 8 | constant load and surf height |
| 0x36 | 0x53093c | 5 | depth, ordered zero and motion |
| 0x23 | 0x531004 | 2 | immediate load order |
| 0x3e | 0x53180c | 3 | speed product and timer load |
| 0x17 | 0x531974 | 2 | previous type and height |
| 0x07 | 0x532038 | 22 | water test, jump reset, flip branch |
| 0x8e | 0x5341fc | 2 | store and mfc1 |

posbody.py scores normalized positions. compareinit.py shows sequence
differences. Only the linked check tests every byte. The 0x7e experiment
using an immediate 1 in scalar asm is outside D25 and must not be used.

D23 small view for HeliPackThrustTable fixes 0x532eb0..0x532ed0.
Use flipbody.py s53.cpp 7 to retain branch offsets in the diff. Branch
0x532264 reaches 0x53317c in the draft vs retail 0x533180. Both paths
store 1, but retail skips a redundant li. Removing goto enableFlip puts
an extra instruction back into the first jump path. The remaining hit
reaction words at 0x53180c..0x531818 are the timer load, constant setup and x product.
No production registration or count until the entire linked body matches.


The archived draft was recompiled from a fresh extraction and linked
against the verified 261-function checkpoint. The linked test reproduced
44 different words and no table differences. The same test reports zero
differences for the production build retaining assembly. No gameplay test.
The shared flag trials (f4.cpp, flipscan.py) moved the extra li to a
different branch at 0x5330c8. The water test variants in swimscan.py
and the additional register-transfer trials in other75 did not improve
the s53 linked result. Start future experiments from a copy of s53.

The s53 hit reaction keeps xs and ys in f0 and f1, computes early before
the ordered y transfer, and uses !early for the original time >= 16 guard.
It matches 159/162 linked words. The remaining three are the positions
0x53180c, 0x531810 and 0x531818. The previous s52 archive is unchanged.
wc53.py and wc54.py tested water checks using inline argument ordering
and a reused wet flag. Neither improved the linked baseline. prod53.py
tested the transfer order and load constraints without another gain.

## InitBodyState in the source tree

The working copy now lives in code/game/guber/HeroInitBodyState.cpp.
Define DL_WIP_INIT_BODY_STATE for this translation unit during isolated
SN comparisons. GAME_WIP_SECTION emits the same section as GAME_SECTION
and keeps the draft out of the default compiled inventory. Leave the
switch off for normal builds. Both original assembly entries remain.

From build/guber-work in the comparison container with GASM set, run

```sh
EXTRA=-DDL_WIP_INIT_BODY_STATE python3 flipbody.py ../../code/game/guber/HeroInitBodyState.cpp
python3 linkbody.py HeroInitBodyState
python3 ../../TESTS/trace_init_body_state.py ../../../assets/dl/boot.elf --linked /tmp/HeroInitBodyState-comparison/test.elf
```

The first two commands use the local comparison scripts archived with
s53. The private link supplies PlayerAttackDefs at 0x3d3a28. The source
tree reproduces s53 with 44 differing words (150 bytes) and all 154
jump table entries matching. grind55.py tested 64 combinations of speed
and scale registers, upward velocity type, volatile stores and motion
load constraints. None improved case 0x3e. The default rebuild matched
the baseline and passed the 238404-byte Guber check at 261/400.

### Instruction comparison follow-up

Append `--details` to the linked trace command above for retail and
candidate instruction words by address. Of 44 differing positions, 42
have a counterpart at another differing position in the same handler
range, counting duplicates. This does not establish equivalent behavior.
Only the jump handler has unmatched encodings. Inspect the splash branch
at 0x532058 and the target at 0x532264 first. The default ELF passes
this check with zero differences.

scan56.py tested splash expressions, surf loads and float transfers.
The last 32 variants failed to compile because they used motion before
its declaration. scan57.py tested camera and jump reset ordering.
share58.py tried sharing the flip flag between the two incoming paths.
None improved the full candidate. Keep the tracked C++ as the baseline.

### Enum conversion and jump splash checkpoint

HeroInitBodyState.h preserves the two prototype dltypes.txt declarations
verbatim, including their numbering gaps. The dispatch trace now resolves
HERO_STATE names and finds 82 explicit cases with no missing non-default
labels. Keep the original signed function signature and shared Hero layout.
The enum-only conversion reproduced the previous linked output.

Use the tracked HeroInitBodyState.cpp as the next starting point. The
isolated DL_WIP_INIT_BODY_STATE build matches 4576/4615 linked words,
with 134 differing bytes and all 154 table entries exact. The default
build remains at 261/400 and every Guber module byte matches retail.

| Handler | First difference | Words |
| --- | --- | ---: |
| ICEWATER_FREEZE | 0x5305c8 | 8 |
| IDLESURF | 0x53093c | 5 |
| GRAPPLE_SHOOT | 0x531004 | 2 |
| GRIND_HIT | 0x53180c | 3 |
| LEDGE_GRAB | 0x531974 | 2 |
| JUMP | 0x53203c | 17 |
| GET_FLATTENED | 0x5341fc | 2 |

spl5934 and scan61 improved the splash block by loading water first,
reading z without volatile and initializing the bound splash boolean
separately. The branch at 0x532058 now matches. Five words remain in
that comparison, eleven in the resets at 0x5320a0 and one at 0x532264.
The draft uses movz where retail masks the low byte. Compare scan62
and scan65 before trying more boolean helper return types. scan63
tried narrow register constants in the resets. grap59 and scan64
found that a narrow grapple type can shift both mismatches into the
following load and store. scan60 tried speed and motion load order.
None of those alternatives bettered the tracked source.

### Jump branch solved at 0x532264

The current HeroInitBodyState.cpp is the baseline. In the JUMP and
JUMP_TO_POS path, chain the doubleJumpOk and flipJumpOk assignments
and fall through after setting descendGravity. Removing the goto and
label lets SN share the final byte store without reloading 1. The
branch now reaches 0x533180. Scratch spl68_508.cpp demonstrates the
same change on the older numeric source.

The private link matches 4577/4615 words. The remaining 38 words
differ in 133 bytes. The table matches 154/154, the source accounts
for all 82 explicit cases, and all 182 calls match by target count.
Use the preceding ledger with JUMP reduced to 16 words. The remaining
jump differences are the five splash words and eleven reset words.

SN emits its scheduler dumps with -dS and -dR. They are useful for
checking instruction pairings before testing another source change.
The .sched2 dump marks the start of each issue group with insn:TI.
Compare the generated assembly as well since the assembler expands
li.s. Keep these diagnostics out of normal compiler flags.

- scan66 through scan70 tested the position load, zero and float
  transfers, and register scheduling for IDLESURF and GET_FLATTENED.
  Moving the state store earlier also displaced the position load.
- gr68 and scan71 varied the camera and comparison types. The LEDGE_GRAB
  comparison constant pairs with the camera store. A 128-bit comparison
  is unsupported by this compiler. Discard those scan71 trials.
- spl68 and scan71 tested register widths and volatile accesses in
  the splash and gravity reset. The branch fix was the only gain.
- scan67, scan72 and scan73 tested GRIND_HIT. A float in $5 keeps the
  two constant instructions together but places them after the first
  multiply. The integer version remains closer.

### GET_FLATTENED matched

Start from the tracked HeroInitBodyState.cpp. scan78 variant 17
(scratch s78.cpp with numeric state names) resolves GET_FLATTENED.
The height remains a float in $4. Its copy in $2 feeds qmtc2, and the
original stays live as an input to the following vaddx.z. This lets SN
emit the transfer and copy itself and matches all 54 handler words.

The linked draft now has 36 differing words (125 bytes), 154/154
table entries exact and 182 calls matching by target count. The six
remaining ranges are ICEWATER_FREEZE (8), IDLESURF (5), GRAPPLE_SHOOT
(2), GRIND_HIT (3), LEDGE_GRAB (2) and JUMP (16). Of these positions
33 have a matching word at a different offset in the same range.
The splash comparison still uses a conditional move at 0x532064.

flags74 showed no improvement over the standard Makefile flags.
scan75 tried enum comparison and aggregate setup. scan77 supersedes
the invalid declarations in scan76. scan79 and scan80 explored float
register lifetimes, vector inputs and constant folding in GRIND_HIT,
IDLESURF and ICEWATER_FREEZE. No additional gains. No empty compiler
barriers were added.

### IDLESURF matched

Use HeroInitBodyState.cpp as the baseline. The scratch equivalent with
numeric names is gr68wtest1.cpp. The linked candidate matches 4584/4615
words. All 154 jump table entries match. There are 31 differing words
(106 bytes) across ICEWATER_FREEZE (8), GRAPPLE_SHOOT (2), GRIND_HIT (3),
LEDGE_GRAB (2) and JUMP (16). The target of 30 remains open.

IDLESURF now matches all 115 words. Load position z and speed before
subtracting the water height. Load motion before calculating the rate,
use fastZero() after the multiply and subtract level after loading the
cap. Splitting vmove.xyzw and qmtc2.ni into two VU0_OP statements fixed
the final four positions. The ordered zero helper was no longer needed
and was removed. No flags or empty compiler barriers were used for this
change. The isolated default rebuild matched the baseline and passed
the Guber check for all 238404 bytes.

scan81 through scan85 did not improve ice-water, reset or grapple load
ordering. scan87 through scan93 tested splitting the trig and packed zero
operations, C++ vector loads, additional MMI operands, narrow camera
and type temporaries, and splash condition register lifetimes. Discard
the undeclared early trials in scan88. The corrected time reuse in
scan89 did not improve the best match.
