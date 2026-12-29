# Guber recovery and coordination

Updated 2026-12-29. Claude owns the game root.

Apply D29 to each function. Simple functions require 100% and harder
functions require at least 98% of retail instruction words at matching
offsets. Historical difference counts are diagnostic only. Preserve
logic and slot size, then verify linked functions and tables.


## December 29 - Guber accepted, stop tuning

All 399 functions meet D29. Zero INCLUDE_ASM, 388 exact, 11 accepted with markers. ap15610 removed the yc register pin. ap15612 candidate 33 kept wordsYzx for xc. The ordered sy read and early-clobber prot3w allow the cy read before the sz store. trial15613 changed only +0x294 and +0x2a0 in RelativeZAngle. active15614 reproduced it at 408/416 (98.077%) in 1664 bytes. flow15615 verified remaining windows for RelativeZAngle and GB_GetResurrectionSpot. audit15616 verified 399 sizes and 2612 calls in order. All 18 tables exact. D07 strict NONMATCH remains 1010 Guber bytes. No gameplay test.

merge15617 on e0b205f with minimal15097.patch passed check_main_elf.py with 64397 differing bytes, all registered. Preserve concurrent root edits and consult the game handoff before taking a root file. Earlier progress entries are historical.

## December 29 - Axis pairs in second rotation

av15605 confirmed all 10 current linked differences. ap15606 paired the second rotation trig stores by axis. Candidate 12 preserves the +294/+298 swap, 268 the +2c4/+2cc swap. ap15607 split xsy from pinned cxsy at 16 positions with ordered or free cy. No gain. Keep active15450.

## December 29 - Equal dependency counts at entry

ap15598 pad(0) gives both self and zero four dependents (rtl15599, ag15600) with padZero before fy, but the pointer still wins. ap15601 normal(40) uses vecLoadGpr for the first ordered read so that #82 depends on both instead of one. rtl15602 and ag15603 confirm three dependents apiece. ad15604 shows a three-way rotation at +4 through +c and the f21 save swapped with mfc1. Equal dependency counts alone do not recover the opening. No source promotion.

## December 29 - Second rotation matrix component timing

ad15594 confirms a pinned sz read fixes +2c4/+2cc but disrupts +284 through +2b8. ap15596 moved cx * cy earlier with an explicit zz local or reused cx. Best modified candidate 27. ap15597 tested the unitW store at eight positions with ordered, native, and volatile stores plus free loads. A volatile native store before xx also ties at 10 with +294..2a8 matching. No tracked code change. Keep active15450.

## December 29 - Last use after register reuse

ap15590 updating sz directly with cy * sz and ap15591 assigning sz into pinned yx at 16 positions both tied 10. rtl15592 and ag15593 show GCC eliminates even the copy immediately before the multiply. Both variants 20 and 24 still kill pseudo 277 at #1324, before xx. Avoid further source-only moves of the sz to yx assignment. Keep active15450.

## December 29 - Final rotation product lifetimes

ad15586 shows +568..59c in the tracked source cycles the m21, vmove, sxsy and xx instructions. ap15587 tested moving z0f around the vector copy with alternate x0, y0 and z0 transfers on alt(512). Best modified result 12. ap15588 tested splitting prodX, assigning the sum back to m21, delaying the addition until the y2 transfer and varying the multiply position. Only the original m21 position with unchanged neg destination and addition timing tied 10, including a separate prodX local. Keep active15450.

## December 29 - Third rotation scratch inputs

ad15583 confirms move(0) issues the cx store before rotatedX and sx. move(16) restores this ordering but z0 precedes cy. ap15584 tied the high0 pextlw scratch output to zeroA or z0, varied m21, rotatedX, rotatedY and z0f pins plus ordered transfers. Best 10 at move(16), 11 at move(0). ap15585 varied the three store aliases with the tied scratch operands and never improved on 11 in modified candidates. Keep active15450.

## December 29 - Prologue dependency propagation

ag15577 identifies the shared edge from self #5 and zero #20 to forwardX #104. ap15578 and ap15580 tried 1280 combinations with free transfers. rtl15581 and ag15582 show the shared edge simply moves to cx #180 in later(4), still 10 differences. Releasing the remaining transfers up to padZero adds a self edge to #214 and shifts the shared one to #230. Avoid further attempts to improve the relative priority by removing volatility from later transfers. Keep active15450.

## December 29 - Second rotation dependency tests

ap15569 changed the neg result and m21 consumers, direction load and cy store. Only tied active15450. ad15570 confirmed that unpinning neg adds two swaps. ap15571 moved x0 before ground or the row pack using floatBits and missed at least 21 words. ap15572 moved cxsy after cz and missed at least 18. Keeping cxsy before cz in ap15574 brought the best back to 10, with the cy/m21 swap unchanged. Preserve the early cxsy multiply and ordered x0 transfer in future tests. Parallel angleHY, spotHP and resetHQ found no improvements. No tracked code changes.

## December 29 - sz last use confirmed

ag15555 shows REG_DEAD on pseudo 277 in yx #1321 only, before reload. Both multiplies ready at 43, then at 38 after reload where source order from the first pass is preserved. ap15556..58 tested cz aliases and delaying sz uses (stack write and individual products) with alternate direction loads. No gains. angleHX and resetHP cy/sz aliases tied or regressed. Keep active15450. Next consider an alternate priority(0) that keeps vecStore separating the multiplies and changes cy priority through earlier consumers instead.


## December 29 - Second rotation product priority

rtl15545 priority(16) and ag15546..48 show yx #1321, fourth-row store #1316 and xx #1313 ready at cycle 38, yx selected first. ag15551 confirms their sole direct successor is ordered ground load #1331. ap15544 sz lifetimes, ap15549 reversed row transfers, ap15553 late pin, ap15554 ground load placements and agent batches angleHW/resetHO/spotHN tied or lost. Keep active15450. Next inspect first scheduler pressure from sz dying on yx and whether changing the source lifetime of cz through the remaining cxsy product can compensate.


## December 29 - Second rotation register recovery

rtl15530 and ag15531 confirmed pseudo 262 and 283 in v1 and 253 and 264 in v0. ap15532..35 and ad15534 recovered retail registers. ap15535 adjust(0) and adjust(2) only swap +294/+298 in second rotation. ag15537 shows they issue together in the same cycle. ap15538 priority(16) and priority(17) with native fourth-row store restore both words and match through +2c0, now swapping just xx and yx multiplies +2c4/+2cc (ad15539). ap15540..42 store order and high0/low0 consumer sweeps tied at best. Next inspect scheduler on priority(16) and change sz lifetime or use a different form for yx. No tracked source promotion, retain active15450. angleHV, resetHN and spotHM no gains.


## December 29 - Sky matrix builtin comparison

av15518 found UpdateSkyShellMatrix +170 shares seven opcodes. Its alternative float literal constraint is invalid here (ap15519..20), but __builtin_prot3w in ap15521 builtin(352) restores exact order with only register changes +250 through +294. ap15524 pins alone ignored. ap15525 direct yp output disrupts order. ap15527 tmp(260) matches +294..+2a8 and all subsequent second rotation words but changes 14 words through +28c. ap15529 early(1) reduces this to 12 there. tmp(9) leaves two swaps +258/+25c and +294/+298. angleHU, spotHL and resetHM found no net gain. Keep active15450. Next investigate why builtin(352) coalesces yp with yc and xp with xc using lreg.


## December 29 - Issue pairs around cy

rtl15511 and ag15512–13 show reg(261) puts cy on cycle 31 but pairs m21 with the sz store and m20 with zeroA. reg(262) isolates m21 on 31 and cy on 32 then pairs the remaining stores correctly. rtl15514 pure variants instead pair the store with cy or m11. ap15516 free final vmove with multiply permutations and ap15517 ordered opening sine with earlier rowBits also regressed. No tracked code changes. Keep active15450.


## December 29 - Second rotation adjacent pair

ap15506 toggled all six trig stores. ap15507 reg(262) using VEC_LOW_ORDERED(cy, yc) after m21 and a plain sz store matches +29c onward but swaps +294/+298 (ad15508). ap15509 puts m21 after cy but zeroA overtakes m20, best 16 differences. ap15510 free transfer variants cost at least eight matches. angleHT, spotHK and resetHL tied or regressed. Retain active15450. Next inspect the first scheduler difference between reg(261) and reg(262).


## December 29 - Prototype first sine scope

proto15504 mdebug IDs 616809..811 show Tmp1 in a0, Tmp2 in v0 and vu0_tmp in vf15. The following front pack uses a2/a1 and t0/a3. ap15505 reused a0 for input and sine output with v0 as cosine. The first eight words still differ at two positions. ap15498 early padZero and ap15499 third rotation downstream scheduling also failed to improve active15450. No tracked code changes.


## December 29 - Third rotation pair assignment

ap15495 explicit hero address aliases tied at best. ap15496 aggregate sine/cosine pair copies never retained the 416-word slot. ap15497 inlined paired field setters fit, but best modified result was 12 differing words. Keep active15450. No tracked code changes.


## December 29 - Prototype cross-check and angle input

av15491 verified all 416 words of the prototype against retail, differing only at calls +218, +3a0 and +664. ap15492 adopted the direct angleBits input from HeroResetRotation.inl. Best tied 10. ap15493 delayed pinning of padZero after early conversion, but ad15494 shows a 417-word body with pad in a2 instead of the expected rowBits transfer to t4. No tracked code change. Keep active15450.


## December 29 - Opening ready list

ag15485 and resetHK count four direct dependents of self #5 versus three of zero #20 after reload in rtl15481 probe1. ag15488 confirms stack decrement pairs with self in cycle 1, then ra save with zero in cycle 2. ap15484/86/87 changed rowBits, padZero and origin lifetimes. ap15489 ordered first qmtc2 leaves a three-way rotation in focus(208) even though both a0 transfers match. angleHS and spotHJ tied at best. Keep active15450.


## December 29 - Using origin for the initial zero

ap15476..77 split frame locals without gains. Hero.cpp already has register s128 origin bound to hardware $0 for the orientation and tilt vectors. ap15478 test(0) hoists that declaration and uses vecLowFloat(origin), restoring both a0 transfers within 416 words. The only prologue differences now are swapped +4/+c mtc1 and move. ap15480, rtl15481 and ap15483 show self copy #5 wins over zero #20 in the first ready list despite varying hero aliases. No promotion. Next explore prioritizing zero through rowBits and padZero uses with this new origin variant. Keep active15450.


## December 29 - Reload dependency on final row load

rtl15470 and ag15471..73 show direct(40) reload #1427 for the tied zero depends on ordered vf5 load #1397. Its earlier schedule pairs prot3w and m10 on cycle 29, cy and m21 on 30, m20 and sz on 31, yy and cx on 32. ap15469 zeroB sharing and ap15474 native or free loads do not free the reload without changing other words. ag15475 shows named zeroA paired with free yc and cy also advances prot3w at +284. angleHR, spotHI and resetHJ found no improvement. Keep active15450.


## December 29 - Direct matrix zero operands

rtl15461 and ag15464 confirm both zeros and sz store ready at cycle 32 for move(64). ap15460 sharing zero values tied at best. ap15465 direct(40) nonvolatile yc/cy, plain sz and tied constant 0 matches through +2a4 but reload inserts the zero at +2e8 (ad15466). ap15467..68 ordinary and pinned zeroA moved it too early. Try direct(40) with alternate zeroB consumption to distinguish the two zeros. angleHQ and spotHH no improvement. resetHF follow-up reference is older Sony 2.9-sky scheduler only, not SN source. Keep active15450.


## December 29 - Native cosine conversions

ap15455 and ad15456 showed s128 union low-float extraction emits a stack store/reload and 417 words, narrower integer conversions 419. ap15457 direct float prot3w output fits but ad15459 shows mtc1 delayed to +2b0 or +2b4, best 18 differences. ap15458 applying float outputs to baseCos and xCos had at least 14 differences. angleHP, resetHI and spotHG also found no improvement. Keep active15450.


## December 29 - Native transfer allocation

rtl15451 and ag15452 show the first mfc1 output still assigned to vf15 in lreg, so reload introduces the v0 temporary. Reusing base for input and output produces the same RTL. Explicitly forcing the seed changes the scheduling dependencies and adds an instruction in test(0). ap15453 and ap15454 tested third rotation row-store and negation lifetimes. angleHO, resetHH and spotHF also tied at best. No tracked code changes, retain active15450.


## December 29 - Native first vector transfer

ap15445..46 tested zero representation and initialPair lifetimes. ap15449 found sc = vecFromFloatFree(zero) lets GCC generate qmtc2 itself. Applied in Hero.cpp. live15450 verified PT_LOAD identical to active15422. 406/416, 1018 Guber bytes different, all 399 fit, 18 exact tables. merge15447 on pre-cleanup active15422 in isolated root4947 with the minimal manifest patch passed runtime headers and slots, 64405 changed bytes. angleHN, resetHG and spotHE found no gains. No gameplay test.


## December 29 - Opening zero transfer

av15439 confirmed ten linked differences. ap15440 and ad15441..42 tested existing vecLowFloat helpers with s128 zero. Both transfers use a0 in test(0), but the compiler adds a zero initialization even when bound to the hardware zero register, producing 417 words. Reject. ap15443 volatile zero and ap15444 baseCos and xPair lifetimes tied at best. No tracked code changes. Retain active15422.


## December 29 - Third rotation store dependency

resetHF first scheduler shows move(0) has cx → cy → ordered z0 because both stores target sp+100. cx takes priority over the subtraction. move(16) places ordered z0 before cy, fixing +458 but swapping +470/+474. ap15434, ap15436..38 tested native float transfer, store order, earlier rotatedX uses and per-field volatility. ap15437 earlier x1 transfers cost at least eight matches. angleHM, spotHD and resetHE tied at best. No source promotion. active15422 remains at 406/416.


## December 29 - Second rotation issue cycles

rtl15426 and ag15428 confirm active15422 pairs m10 with the sz store on cycle 30, m21 and m20 on 31/32, then cy on 33. ap15425 probe(20) gets cy to 31 but pairs the store with m21 and zeroA with m20. ap15429 move(64) restores cy and m21 but zeroA still pairs with m20 (ad15430). ap15431 high0 constraint changes did not move zeroA. angleHL, spotHC and resetHE tied at best. Keep active15422. Next consider delaying zeroA via zeroB reuse or investigate third rotation +470/+474 alternate pair.


## December 29 - RelativeZAngle 406/416

Promoted angleHKpass67 store order plus ad15416 separate yx lifetime and removed redundant tmp2. Trial15421 changed only +294/+2a4/+2a8. live15422 from tracked Hero.cpp reproduced PT_LOAD. The second rotation now only swaps +294 mtc1 and +2a0 swc1. 10 differences, 97.596%, two more matching words required. flow15423 all 13 static windows ok, audit15424 399 slots fit and 2612 calls in order. 18 tables exact, zero retained, strict NONMATCH 1018 Guber bytes. No gameplay test. Next try changing cy transfer scheduling against the sz store on the new baseline.


## December 29 - Second rotation paired issues

rtl15403 and ag15404 show later(9) already delays m20 before register allocation. ap15406..09 tested trig access, product input pins and store forms. ad15410 adjust(130) using unpinned sz and vecStore restores zeroA, yy and everything after +2a0 except reversed multiply operands at +2cc. Two adjacent swaps remain +294/+298 and +29c/+2a0. 13 differences so no promotion. Try varying the cy transfer and yc extraction in this shape. resetHC VF unpins, angleHJ yy and spotHA combined MMI replacements found no improvement. Keep active15397.


## December 29 - Second rotation high0 inputs

ap15398, ap15400 and ap15402 tested tying the two high0 inputs to row scratch registers, delayed zeroA and zeroB, and float lifetimes. ad15401 later(9) restores the zeroA move at +2a8 without disturbing +2b0 onward. However m21 and cy swap and m20 falls to +2ac after the store, yy and down. 14 differences total. Operand pins did not resolve this. Keep active15397. Next investigate issue pairing of prot3w with m10 in later(9) before changing the store.


## December 29 - Second rotation direction load

ap15391 and ap15393 tested zero types, qualifiers and transfer positions. Neither improved the ordering at +294. av15392 confirmed both zeros use daddu. ap15394 tested 15 MMI helper substitutions. ap15395..96 found dir = vecLoad(work.dir) retained all 416 words. Applied that D28 cleanup. live15397 PT_LOAD identical to active15386. 399 slots fit, zero retained, 18 tables exact, strict NONMATCH 1026 Guber bytes. RelativeZAngle still 404/416. angleHI, spotGZ and resetHB found no net gains. No gameplay test.


## December 29 - RelativeZAngle pin audit

ap15384 tested 132 individual scalar/GPR pin removals. Only pz2 and zCos retained all compiled words. ap15385 tested both together. Removed both constraints from Hero.cpp and verified live15386 PT_LOAD identical to active15382, 399 slots fit, zero retained, 18 tables exact. Still 404/416 and strict NONMATCH 1026 Guber bytes. ap15387 tested 142 single helper substitutions. Only vecLowFloatOrdered(yc) to vecLowFloat(yc) in the second rotation recovered a missing word, costing more elsewhere. ap15389 tried 1024 neighboring helper combinations with that change, best 18 differences. No gameplay test.


## December 29 - Third rotation angle cleanup

resetHA4 identified a redundant f0 pin on angle after FastArcTan(nz, nz). Removed it from Hero.cpp. live15382 compares all linked PT_LOAD segments against active15351 and found identical bytes. 399 slots fit, zero retained, 18 tables exact, strict NONMATCH 1026 bytes. RelativeZAngle remains 404/416. ap15378..81 final multiply ordering and transfer changes still issue stores one slot early when vmove matches. angleHH and spotGY named trig fields gave no gains. No gameplay test.


## December 29 - Scheduler dependencies

op15371..75 local allocation puts pseudo 119 in v0. Pinning it to a0 adds an anti-dependency on the hero move and the first scheduler prioritizes that move over float zero. ap15373 padZero lifetime changes left at least 15 differences. spotGX found both schedulers force m21 ahead of volatile vecCopy when it appears first in source. ap15376 reordered sxsy, xx and m21 around the copy and stores. Best modified result 14 differences, best matching +0x568 had 19. angleHG and resetGZ also stayed below the threshold. Retain active15351.


## December 29 - Pointer lifetime and row transfers

op15368 corrects the opening diagnosis. Before allocation, insn 5 copies a0 to pseudo 116 before mfc1, then insn 18 copies 116 to t2 after mfc1. Coalescing removes the first copy. ap15367 normal/rx loads, ap15369 direct float transfer and ap15370 rotatedX/Y consumers with split trig stores all tied 404/416 at best. angleHF, resetGY and spotGW tested 2704 downstream changes with no improvement. Keep active15351. Investigate register preferences in the local allocation dump before more source ordering tests.


## December 29 - Opening transfer register allocation

rtl15360 greg shows mfc1 before self moves from a0 to t2. The final scheduling pass moves the pointer copy ahead of mfc1 after v0 is already assigned. Pinning the seed to a0 changes the stack save order. ap15362 and ap15366 tested 2048 variants including float and integer pins, initialPair and row lifetime changes. Best modified result 15 differences. angleHE, resetGX and spotGV tested 2560 rotation variants with no net improvement. Keep active15351 at 404/416. Next investigate moving the pointer copy before mfc1 in the first scheduling pass via the normal load consumer.


## December 28 - User requested work order after Guber

Finish Guber first. Use only D29 match percentages (100% for simple functions, at least 98% for harder functions). This supersedes any instruction-count target in the goal text. Leave passing functions alone. Verify logic, slot fit and D31 linked checks. After verification, commit and push the scoped changes. Then review Claude's latest game-root handoff, active claims, commits and local edits, and resume that work where Claude stopped. Preserve existing edits and keep unrelated files out of the Guber commit. This supersedes the earlier instruction to stop after Guber.


## December 29 - Integrated check at 403/416

merge15270 refreshed the five Guber files in the isolated origin/master e0b205f workspace with minimal15097 manifest registrations. Main ELF PASS, 64420 changed bytes all registered, other loaded bytes and runtime headers identical. Guber strict NONMATCH 1033 bytes, 13 differing words in RelativeZAngle, same as active15225. Shared config remains untouched. Compiler flags af15269 match the scan. Prototype records 616397/616776 confirm size 0x680, this $10, RotationMatrix sp+0, FacingVector vf4, Tmp1 $4, Tmp2 $2 and vu0_tmp vf15. +4 maps to mobyutil.h:462, +c to Hero.cpp:18960, +14/+1c to mathfunc_inline.h:567/568. ap15275 nested inline temporaries tied 13. spotGG confirmed XY $2 and ZW reuse for the last two rotations, angleGP and resetGI no gain. Next investigate mobyutil.h:462 via neighboring prototype functions and whether the zero input originates in an inlined accessor.


## December 29 - Accumulator consumer results

ap15357 using accMulXTokenFree, accMaddYFree and accMaddZFree across the third rotation produced no 416-word output. ad15358 shows a 417th word with an extra register transfer near +4e8. ap15359 retained the earlier accumulator sequence and varied only the final vmaddw operands and row stores. It tied 12 with the paired store +470 swap. No promotion. angleHD, resetGW and spotGU tried release of downstream ordered operations in the other clusters and tied 12. Keep active15351. The remaining prologue seed issue is allocation rather than scheduling, so next examine register selection during the first reload pass.


## December 29 - Separate VU operations reach 404/416

D28 grouping question is obsolete. No exception used. rtl15345path comparison led to ap15347 #153, minimized in ap15349 small(0). Free baseCos rotation, xPair mfc1 and xPair input transfer allow the earlier hero save. trial15350 only swaps +c and +14. Tracked active15351 PT_LOAD reproduced. flow15352 and audit15353 passed all static ranges, 2612 calls and 399 slots. 18 tables exact, zero retained, strict NONMATCH 1026 bytes. merge15356 on isolated e0b205f with minimal15097 manifest PASS 64413 changed bytes confined to registered slots. RelativeZAngle now 404/416 (97.11538%), four more matches needed. av15354 remaining +14/1c register, +294/2a0/2a4/2a8, +458/45c, +568/56c/58c/59c. ap15355 seed pins did not improve. No gameplay test. Next investigate the other matrix critical paths via the same technique of freeing consumers rather than their inputs.


## December 29 - Candidate awaiting D28 decision

ap15334 fix(3) with the first VU sine/cosine transfer, microcall and readback in a single VU0_OP improved to 404/416. Formatted by15340.cpp and trial15342 linked. Only +c and +14 swap, no changed instruction multiset, +c now matches. flow15343 passed. Asked the user about grouping qmtc2 with the call under D28. No approval yet, do not promote unless allowed. restore15344 confirmed private ELF back at active15225. Separate forms ap15337 and ap15339 tied 13. ap15341 did not get below 12. Keep working on other groups independently.


## December 29 - D20 inventory audit

Added 15 missing Guber helper entries to GAME_VU0.md. inv15328 and inv15330 scan GAME_SECTION functions for VU0/MMI, vector, accumulator, floatBits and fastAbs calls and compare both symbol and source names to the Guber rows. No missing entries in that scan after the edit. Include the scoped inventory hunk in the eventual commit. ap15326 stored sx operand tied 13 with no added load. ap15327 moving sy ahead of transfers reached 14 at best. angleHA, resetGT and spotGR through-use variants did not improve the full function. Retain active15225.


## December 29 - Paired store dependency trace

rtl15322path probes 1/2/3 and ag15324 compare move(16), move(0), move(80). With cy after ordered z0 the cycle 124 ready list ends in 2223 (sub.s) and 2229 (sx) issues alongside it. With cy before z0 the pending write to the same address promotes 2233 (cx) ahead of both. Making z0 free moves it to cycle 125. ap15321 tied z0 to pextlw at 18 or worse. ap15325 and resetGS same-field and layout tests tied 13. Other paired store tests angleGZ and spotGQ no gain. Do not repeat field permutations. Keep active15225. Next inspect whether the sx store can have its own true downstream use before the ordered z0 without moving other stores.


## December 29 - Isolated third rotation transfer swap

ap15313 paired sine/cosine members produced a correct +458..46c but delayed the cy store. ap15316 move(16), saved as angle384/paired15320.cpp, ties 13 with +458/+45c both fixed and only +470/+474 swapped (ad15317). Ordered z0 transfer now immediately precedes cy. ap15319 plain cy still ties. Do not promote a tie. Next try direct z0 float-to-GPR input with tied pextlw as in first matrix on this new candidate. No prologue flag or ABI changes. Independent resetGR comparison reconfirmed 403/416 in active15225.


## December 29 - Prologue and saved floating-point registers

ap15310 varied the last matrix products and heading return. ad15311 shows the +14 transfer only aligns after losing the f20/f21 saves, dropping the frame from 0xc0 to 0xb0 and shrinking the function to 414 words. Reject. ap15312 changed self storage order with the 0xc0 frame, no +14. spotGO return and rotation-pointer variants also failed. resetGQ confirmed +458 blocked by sub before reload and angleGX confirmed the same early scheduling dependency between m21 and vmove. Keep active15225. Next examine whether legitimate paired source expressions can shorten the store dependency chain before reload.


## December 29 - Matrix boundary and member ABI

resetGP confirmed $12 is dead at the first matrix pack and clobbered by FastArcTan. ap15308 y/z transfer lifetime and direct constant forms found no gain. ap15309 tested actual C++ member entry points in scratch with both implicit this and pinned hero. None of 500 variants put mfc1 $4 at +14. No reason to change the project ABI. spotGN and angleGW later scalar consumers tied 13 at best. Keep active15225. Next investigate a different route through the timing of the saved FPRs, which are used only at the end of the function.


## December 29 - Competing integer issue slot

rtl15300 and ag15301/05/06 show sweep(329) can schedule m21 and m20 on consecutive cycles 32 and 33. zeroB (1335) wins the integer slot on 32, ahead of sz (1310). m20, sz and zeroB share dependencies 974/1295. Current evidence rules out a direct f5/f6 conflict. ap15302 delayed declaration, load and store variants and ap15307 scalar zero types all scored 17 or more. angleGV changed zeroB consumers without effect, spotGM and resetGO changed stores and arithmetic. Keep active15225. Further variants must address availability at cycle 32 rather than declaration order.


## December 29 - Second cosine paired with m21

ad15294 and ag15295 compare the four rotations. Only the second has zeroA ready alongside m10 on cycle 30. ap15296 sweep(265) disproves a general conflict between +294 and +298. With cx at f7, cxsy unpinned and sz store plain, both match (110000) but zeroB moves to +29c and total differences rise to 17. sweep(320) instead matched +294 and +29c (101000). ap15298 and ap15299 changing further pins and zero placement did not combine these. No promotion. Next compare the two profiles' first and second scheduler passes for why the f5 and f6 lifetimes compete with zeroB. Keep active15225.


## December 29 - Second rotation match patterns

ap15291 varying VU transfer lifetime tied 13. ap15292 recorded all patterns for +294/298/29c/2a0/2a4/2a8 in 1024 variants. Matching +294 always lost both following multiplies. No case restored +2a8. The closest local improvement 011010 had 14 overall. ap15293 moved zeroA/B independently around that form with no improvement. Avoid repeating zero declaration movement alone. angleGT split calls, resetGM row aliases and spotGK direct input also failed. Keep active15225. Next inspect codegen differences between +294 and the other three cosine extractions in the same function.


## December 29 - Native vector copy

rtl15287path probe1 shows output = last emits vf4=vf1 at cycle 183, paired with the cx store. The sx store issues one cycle earlier, while z0f negation slips to cycle 190. 23 differences, or 25 moving m21 later. ap15289 changing trig store qualifiers did not help. ap15290 register qualifiers around rotatedX tied 13, and angleGS, spotGJ and resetGL no gain. Retain active15225 and vecCopy. The original helper waits for m21 and direct assignment lets stores start too early. Next investigate hard-register lifetime at the VU to GPR boundaries instead of volatile qualifiers.


## December 29 - Matrix expression boundaries

proto15282 confirms the +568 copy between matrix lines. ap15283 inline scalar multiplies and ap15286 ordered versus free extraction kept alt(512) at 15 or worse. ap15284 complete row expressions failed. ad15285 build(291) recovered +58c but delayed the f17 product until +5e4, shifting stores. Neighboring inline helper tests angleGR, spotGI and resetGK had no gain. Keep active15225. Next focus on the scheduler priorities of the two multiplies before the first volatile store after the copy. Cross-check whether the prototype uses a true VU register assignment at +568 instead of a volatile helper.


## December 29 - Constant angle and inline source lines

proto15276..78 and spotGH show mobyutil.h:462 at the zero-angle paths of ThrustToMotion, ForwardThrust and RelativeZAngle. All lack the Angle_ local present on variable-angle paths. ap15279 float reference outputs scored 28 or worse. ap15280 separate initial and comparison zeroes got +14/+1c at index 425, but ad15281 shows a second FPR and 418 words. Reject. angleGQ found +294 on mathfunc_inline.h:577 and +2a8 on :1233. resetGJ found +568 at Hero.cpp:18987, a separate copy between transforms, +56c at mathfunc_inline.h:3210 and +59c at :3211. Keep active15225. Next examine inlining of a matrix product helper across the Hero.cpp copy rather than moving that copy alone.


## December 29 - Incoming self and first sine

ad15261/62 confirm ap15260 #266 swaps +8 and +c and keeps the seed in $2 despite the tied $4 variable. rtl15264path and ag15266 show hard $4 advances the save of self before register spills. ap15263 explicit transfers and ap15268 reusing base for the input and output never matched +14. Excluded impossible reload variants in ap15267. spotGF confirmed the standalone +2a8 daddu remains C++ under D25. angleGO and resetGH had no improvements. Keep active15225. Next try alternate ordinary C++ lifetime for the two zero sources with the shared s128 base unpinned, or reprioritize second rotation stores.


## December 29 - Shared zero and transfer constraints

ag15255 shows zeroA paired with m10 at cycle 30, cy blocked until cycle 33. ap15257 sharing zeroB or changing zero type and ap15259 ordinary local products restore +294 but move the store ahead of m21/m20 (ad15258), best 18. Avoid s128 zero casts in ap15256 which the compiler rejects. ap15260 tried the tied register qmtc2 pattern already present elsewhere in Hero.cpp. Best 14 and no gain on the first 8 instructions. angleGN, spotGE and resetGG also no improvement. Keep active15225. Next inspect the difference at ap15260 #266 and whether first zero and rowBits can use distinct ordered and free helpers.


## December 29 - Store priority tests

rtl15247path probe1 and ag15250 show the first two trig stores winning priority over the subtract and add on cycles 124/125. On cycle 126 the multiply wins. ap15249 native volatile input loads and pure VU source variants tied 13. ap15251 downstream transfer ordering did not improve that. resetGF4 and ap15253 alt(0) nonvolatile sz restore +2a4 but move sz to +2b8. ad15254 shows cx and zeroB slide earlier by one slot. Keep active15225. Next examine whether the float and integer zero assignments for the second matrix can share existing zero materializations without adding instructions.


## December 29 - Load and store timing

rtl15239path alt(512) has the negate before vecCopy, with xx scheduled after both neg and m21. ap15241 varying ordered downstream transfers and separating scaledY did not improve it. ag15243 baseline shows sub.s cycle 123 then lqc2 alone 124. ap15244 test(156) restores +458 but the two following stores lead their arithmetic instead of following it (ad15245). ap15246 plain store tests scored 14 at best, a locally matching pair displaced many other words. No promotion. angleGL, spotGC and resetGE also tied at best. Keep active15225. Next compare priority of the first two trig stores against the third, which already follows the retail order.


## December 29 - Final rotation timing

rtl15229path and ag15231 show volatile vecCopy #2860 waits on m21 #2842 until cycle 186. ap15232 test(7) moves m21 later and fixes +568, but the first store then issues before the multiply on cycle 185 and displaces the following stores (rtl15233path, ag15234). ap15236 alt(512) moves sxsy before vecCopy and m21 after neg, restoring stores but shifting +564 and +594. ap15238 permutations tied 15 at best. angleGK zeroA ties, resetGD prologue pins and spotGB scratch changes did not improve 13. Keep active15225. Next examine ready list priority between neg and xx in alt(512), and the vmove issue boundary.


## December 29 - First matrix matches

angleGJ01 trial(0), trial15224, tracked active15225. high1 pextlw ties pz1 to the $8 float scratch with "0". Only +104 and +11c changed, both exact. RelativeZAngle 403/416 (96.875%), needs five more matches. Remaining groups +c/14/1c, +294/2a0/2a4/2a8, +458/45c and +568/56c/58c/59c. flow15226 verified all ranges and audit15227 checked 399 slots and 2612 calls. PT_LOAD identical, 18 tables exact, zero retained, strict NONMATCH 1033 Guber bytes. No gameplay test. ap15222 and ap15228 final low2/low0 transfer and tied scratch tests did not move +568. resetGC found cy depends on zeroA and two multiplies, moving it earlier disrupted stores. Next inspect post-reload dependencies of sxsy and m21 before changing their consumers again.


## December 29 - First rotation now only a register difference

ap15209 #13 and spotFZ4, trial15212, active15213. Pin padZero/high1 to $5 and zCos to $2. Two pextlw scratch outputs with the first in $8 produced the correct schedule. +104 and +11c use $3 instead of $8. flow15214 checks through +120, audit15215 all 2612 calls and 399 slots. ap15216 clean(5) removes two redundant pins and the z1 copy, keeping both prototype scratch outputs. trial15218 identical instructions, active15219 reproduced PT_LOAD. RelativeZAngle 401/416 (96.39%), needs seven more. Zero retained, 18 tables exact, strict NONMATCH 1035 Guber bytes. No gameplay test. Next target the later rotation sequences as $8 early-clobber prevents the $8 input in the first rotation.


## December 29 - First rotation scheduler evidence

rtl15193path probes 0 and 1 compare the current explicit z1 transfer with direct pz1 packing. Same cycles, opposite issue order at d4 and e4. resetGA found mfc1 frees f1 for m21. ap15201 trial(152) matches ALL of d4..104 via high1 scratch $3/$2, zCos $2, padZero $5, high0 $6 and plain m21. ad15202 shows high1 allocated to $9 instead of $5, displacing normal and changing the other row reloads. 25 differences overall. ap15205 tying padZero or pinning row results did not repair that. Keep active15184. Next examine high1 scratch reuse at the reload pass, especially $4 for z1 when high1 is pinned. No tracked code change.


## December 29 - Packing tests after active15184

Keep active15184. ap15189 tying padZero to high1 retains four early matches at best 26 total differences. ap15191 z1 integer, float, bit transfer and lifetime variants tied 19. ap15192 inline pack functions displaced the +0x9c compare in every candidate. angleGG kept the four early words but missed +0x100/104. resetFZ recovered +0x458 at a cost elsewhere. spotFX variants matching +0x568 scored 26 or worse. Next inspect the compiler's reload decisions for high1 as a float input compared with explicit z1, especially the competing use of $2 by zCos.


## December 29 - First row register restored

angleGF02 further(0), trial15183 and tracked active15184. y0 in $8 after z1 expires recovers +0x150 and +0x15c with no other linked changes. 397/416 (95.43%) in RelativeZAngle. flow15187 and audit15188 checked the dataflow windows, all 399 slots and 2612 calls. 18 tables exact, no retained functions, PT_LOAD identical to trial. D07 NONMATCH 1055 Guber bytes, no gameplay test. ap15177 tied. ad15185 and ap15186 show packing pz1 directly from f1 recovers +d4/d8/e4/e8 but moves high1 before zCos, best 26 differences. Next check the lifetime of padZero shared between high0 and high1 or the zCos dependency.


## December 28 - Negative sine and first row

ap15170 #306, formatted by15171, trial15172 and tracked active15174. Hero.cpp pins pz1 to f1, transfers z1 to $8, and packs the negative sine from f0 with the two scratch outputs on pextlw. RelativeZAngle now 395/416 (94.95%), needs 13 more matches. av15173 shows independent swaps at d4/d8, e4/e8 and 100/104. resetFX1 confirms volatile z0 delays the normal comparison before register allocation. Keep those transfers nonvolatile. flow15175 passed all 13 ranges, audit15176 checked all 2612 calls and 399 slots. 18 tables exact, zero retained, strict NONMATCH 1058 Guber bytes. Tracked PT_LOAD reproduced trial. No gameplay test.


## December 28 - Transfer ordering and comparison

active15147 remains best at 389/416. ap15161 and resetFW5 explicit z1 transfer recover +0xd4 but lose elsewhere. ap15162 pinning the initial zero did not fix the prologue. ap15163 #305 and ap15165 #257 (normal in $9) recover vcallms through prot3w except +0xf8. The latter still has 59 total differences. ad15164 shows the nx comparison moves out of +0x9c and rz loads early. Avoid combining ordered rz, sc and z0 transfers. Next isolate the comparison lifetime before varying high0. angleGD, spotFU and resetFV found no overall improvement in the later clusters. No source promotion.


## December 28 - Correlated row reloads

av15151 rechecked the linked 27 differences. spotFS2 tweak(1) and ap15156 #111 recover +0x150 and +0x15c by getting register 8, but then +0x170 and +0x194 reuse 8 instead of 12, losing four words. 1000 mixed scratch assignments tied 29 at best. ap15152 VU operand ordering tied 27 and ap15155 negative sine direct packing reached 34. rtl15153 and ag15154 show the Z load and negation paired on cycle 37, Z component multiplies on 39 and 40. Keep active15147.


## December 28 - active15147 RelativeZAngle 389/416

spotFR3_1 cleaned in ap15145. la15146 verified only +0x170 and +0x180 changed and both now match. live15147 reproduced it from tracked sources, strict NONMATCH 1077 bytes, 399 slot sizes and 18 tables exact. flow15149 passed. 27 differing words, 19 more matches needed. ap15148 high2/low0 transfer variants and ap15150 pinning low0 scratch did not recover +0x150. spotFR follow-ups reached 30 when matching +0x150, inspect next. Leave 398 passing functions alone.


## December 28 - active15139 RelativeZAngle 387/416

spotFQ4_2, ap15137 variant 33, la15138, live15139. Pin cxsy to f7 per prototype and use the two scratch output pattern of draw.cpp for low2 with X then Y constraints. Only +0x194 and +0x1a0 changed and both match retail. flow15140 passed the changed regions. Tracked rebuild 29 differing words (93.03%), 21 more matches needed. 399 slots fit, 18 tables exact and strict NONMATCH 1079 bytes. af15133 confirmed the reference extra compiler flags had no effect on this function. No flag changes. ap15134 full row rewrite and ap15136 split lane stores regressed. ap15141 low0 constraints tied at best.


## December 28 - RelativeZAngle packing reloads

rtl15127 and ag15128/29 identify low1 and low2 spill pairs (2,7) and (3,7) at insns 745 and 812. ap15125 combined scratch outputs on upper and lower pairs, ap15126 tested ordered VU transfers, and ap15132 varied early clobbers directly on both low pairs. None beat 31. spotFP later rotations left both at 7. angleFY reduced the first cluster to six at 40 total. resetFR reproduced 48 with the reference zero constraints. Keep active15122 and leave spawn alone.


## December 28 - active15122 spawn meets D29

spotFO1_5 cleaned in sp15119, linked trial15120 and reproduced directly from tracked GameController.cpp in live15122. GB_GetResurrectionSpot 975/993 = 98.19%, 3972 bytes, 16 calls unchanged. Stop tuning it. Reused the same two packing scratch registers on zhi, removing two explicit float pins. flow15121 verified all changed regions including the independent accMaddY and cx transfer swap. audit15124 checked all 399 sizes and 2612 call words. 398 accepted, only RelativeZAngle remains (385/416). All 18 tables exact, strict NONMATCH 1081 bytes, zero retained assembly. Rebuild merged snapshot again before integration. ap15123 and angleFX single-pair scratch pins tied or regressed. Next investigate combined upper and lower paired temporaries.


## December 28 - active15117 spawn 973/993

sp15108 cand(32), sp15112, link15113 and tracked rebuild live15117. GB_GetResurrectionSpot 20 differences, 97.9859%, still needs one word. Retail +0xc28..0xc40 recovered all five words. +298/+2a0 and +990/+994 now differ only by register. Existing game/draw.cpp lines 290/784 and prototype row scratch ints support the two temporary pextlw operands. Reused bby/bbx after their last read. flow15115/16 checked straight-line operations, writes and branch paths assuming normal call signatures. No gameplay test. 16 calls in order, 399 slots fit and 18 tables exact, strict NONMATCH 1078 bytes. Current Guber baseline active15117 supersedes merged test active15097. Next try alternate scratch constraints around xlo and zhi to recover the second spill register 9 instead of 3. RelativeZAngle still 31 differences. ap15101 and ap15102 partial scratch conversions did not improve that.


## December 28 - Current merged verification active15097

Private e0b205f snapshot with all five current Guber files. merge15093 active15092 passed check_main_elf and audit15094 verified all 399 linked functions identical to active15076 with 2612 calls in retail order. merge15097 repeated with origin/master manifest plus only six function registrations and one corrected C++ rodata owner (build/guber-work/minimal15097.patch). The official checker passed again and every loaded segment was identical to active15092. No shared slot reorder needed. Total 64475 differing bytes inside permitted ranges only. Guber strict NONMATCH 1088 bytes, all 18 tables exact, no size changes, 397 accepted. Shared working config unchanged. Removed two duplicate copies of notes accidentally inserted before older headings with a common prefix.


## December 28 - Prototype row packing

proto15064 and resetFN checked Hero.cpp debug records 616830..616893. The XY/ZW register pairs match retail (2/6, 3/5, 2/4). The four integer temporaries in each scope do not match final mfc1 registers. angleFT result pins tied at best. ap15065/66 partial packing, ap15067 complete inline rows and ap15069 only pinning pairs gave no improvement. Best changed complete row scored 49, or 56 with unpinned bit conversions. spotFK confirmed same debug pattern for spawn with no address reload changes. No source change. Retain active15063.


## December 28 - Isolated merged verifier fix

merged15088 checked function symbols in objects and ELF for six missing rodata owners in e0b205f-based active14889. merged15089 fixed a private manifest copy, and the unchanged official check_main_elf.py passed with 64475 bytes inside allowed slots and identical runtime headers. merged15091.patch in build/guber-work produces equivalent YAML. At integration, register PowerOffThread 0x159de0, nwSetGameSetupFlagsForGameType__Fi 0x1608d0, nmsCreate 0x1629a0, NetConnect_PeerToPeerUDP 0x1ea2e98, FUN_01ec6770 0x1ec6770, ElementErrorExceedsThreshold 0x1ecba88 and update the nwObjects rodata function owner to include __Fi. Retain section name. Recheck against current upstream before applying separately. Shared config untouched. This was a diagnostic on the older merged build, not a verification of the eventual merge. active15076 still current. ap15084 zero operand alternatives reached 36 at best.


## December 28 - Scheduler cycles at +0x458

rtl15077 and ag15079 compare active15076 with subtraction after vecLoad and vecLoadFree. Probe 1 issues the load at 123 then pairs the first trig store with subtraction at 124. Probe 2 pairs load and subtraction but moves both trig stores ahead of the undo angle reads. ap15080/81/83 and angleFV/resetFP tested alternative stores, volatile inputs and subtraction forms. Best matching both words still had 35 differences. Reject ap15082 store reordering. spotFM loop control did not recover +0xc38. Keep active15076.


## December 28 - active15076

sp15074 mask 2058, link15075 and live15076 replaced three GB_GetResurrectionSpot conversions with floatBits. Using it for xb as well loses 18 matches. All loadable segments identical to active15063. Strict NONMATCH 1088 bytes, 399 sizes and 18 tables exact. sp15070/71 width tests, spotFL ranking and resetFO fallback counters did not recover high registers. angleFU integer widths also did not improve +0x150..1a0. Retain original widths.


## December 28 - active15063

ap15058 case(255), ap15061, la15062 and live15063. Share rowBits for the two register 12 packing transfers in RelativeZAngle. All loadable segments unchanged from active15056. 399 slots fit, 18 tables exact, strict NONMATCH 1088 bytes. ap15057 and ap15058 explicit low-row bit transfers, angleFS high references, spotFJ bit copies and resetFM zero lifetimes failed to improve 31 and 21. No new assembly.


## December 28 - active15056

ap15048/49 first rotation conversion changes regressed. ap15050 isolated declaration order from conversion form. ap15053 checked all 256 combinations of eight declarations moved to first assignment. la15055 and live15056 verified all eight together with load segments identical to active15047. Strict NONMATCH 1088 bytes, 399 slots fit, 18 exact tables. angleFR sharing z0/z2 lost at least 30 matches, resetFL sharing z1/y0 did not recover +0x150, and spotFI shared references tied at best.


## December 28 - active15047

spotFH1 and resetFK5 combined in link15046. GB_GetResurrectionSpot uses DeathMatchGameData pointers, direct frame stores and typed volatile vector stores. live15047 reproduced active15042 load segments exactly. All 399 functions and 18 tables fit, zero retained assembly functions, strict NONMATCH 1088 bytes. sp15044 tested 512 combinations of loop counters and pointer declarations. All use v1 at +0x638. angleFQ low row conversions lost at least seven words.


## December 28 - active15042

angleFPclean and la15041 replaced six FLOAT_BITS macros with floatBits and vecFromFloatFree in RelativeZAngle. live15042 reproduced active15033 PT_LOAD exactly, 399 compiled, 0 retained, 18 exact tables, no slot changes. Strict NONMATCH 1088 bytes. ap15035 with xx in f3 recovered three words in the alternative +0x458 schedule but still lost six overall. ap15037 ordered load could not match the pair. spotFG sharing the three volatile reads and resetFJ volatile angle reads did not improve matching.


## December 28 - active15033

resetFI3/4 and la15030 removed redundant qualifiers and row casts in RelativeZAngle and combined 35 declaration/assignment pairs. spotFF3_12 and link15032 replaced the home base and node volatile casts with a team reference and typed data pointers. live15033 rebuilt both tracked sources, all PT_LOAD segments identical to active14992. Strict comparison still 1088 bytes different, all 18 tables exact, 399 slots fit. ap15028 found matching +0x458/45c at 40 differences with the free load, versus 31 overall previously. Use updated sources for new trials.


## December 28 - active14992 branch audit

flow15015 rechecked the complete 13 mismatch windows against the linked ELF including the current +0xc..1c prologue. Symbolic operations and ordered stores agree. flow15027 walked both outputs beyond each window and separately followed taken delay slots at +19c, +bb8 and +bec. No differing temporary reaches a read before replacement, return or a caller-saved boundary under the known signatures for FastArcTan, MB_rand, memset and GetVectorSphere. Assumes identical VU calls and normal ABI behavior. Static only, no timing or gameplay verification. ap15018 moving the hero pointer save and varying its type did not improve the prologue across 576 alternatives.


## December 28 - Rotation search

ap15011 tested 1920 distinct source combinations over 12 generations. Mask 134250496 changes z1 to FLOAT_BITS_REG and pins row0, recovering +0xd4..dc but losing +0xe8 and +0x108/10c/114. ap15014 moving high0 among eight positions reached 32 at best. resetFH verified all four nearby retail trig calls pair vcallms and qmfc2.i consecutively. spotFE could not combine the two useful register spills. Keep active14992.


## December 28 - Late scheduling tests

sv15003 and sp15006 confirmed spill 5 recovers all four words +0xbb8..+0xbc4, including the shift after the load. sp15007/8 could only reproduce it with at least 31 total differences. spotFD outside matrix packing kept register 2. sp15009 roster and index variants did not restore +0xc38. angleFM direct rotation access retained the early negation. resetFG recovery at +0x294 cost six other words. Keep active14992.


## December 28 - Spill and constant tests

sp14993 isolated the four +0x9b0 losses when +0x19c recovers. sg14997 confirmed the two extra spills are registers 6 and 7. sp15000 corrected the ylo test for wordsMergeLowNew and tested 384 variants, none recovering a target high register. sp15002 splitting the east constant pack reached 23 differences at best. resetFF removed even all downstream integer pins without changing +0x150. angleFL and spotFC helper replacements regressed. Retain active14992.


## December 28 - active14992

Removed the redundant third register pin and used floatBits(zero) in RelativeZAngle. live14990 and live14992 verified identical PT_LOAD segments to active14959. All 399 slots fit, zero retained assembly entries, 18 exact tables. Strict NONMATCH remains 1088 bytes. sp14989 single pin removals outside matrix packing recovered none of the seven high registers. sp14991 homeBaseIndex temporaries did not recover +0xbb8. spotFB hoisting worsened +0x638. angleFK prologue transfers tied at best.


## December 28 - RelativeZAngle register tests

ap14984 direct low-row input pins gave at least 48 differences. ap14985 pinning packed outputs tied at 31. resetFD recovered the +0x458 load but displaced the subtraction with a trig store. ap14986 moving the x1 transfer earlier gave at least 48. angleFJ found no improvement at +0x294. spotFA recovered +0x19c at 23 differences and never recovered +0x1f8. No trial promoted.


## December 28 - Percentage audit of active14959

audit14980 checked 399 linked sizes and 2612 calls. No INCLUDE_ASM remains. GB_GetResurrectionSpot matches 972/993 and RelativeZAngle matches 385/416. sp14982 tested 204 final matrix packing and transfer variants with no improvement. spotEZ reached 23 differences at best across 512 variants. angleFI (810 first-block variants) and resetFC (1314 late scheduling variants) did not improve RelativeZAngle. Matching +0x568 alone cost seven additional mismatches overall. Keep active14959 and investigate the middle block next.


## December 28 - D31 supersedes earlier checkpoint notes

The user removed the mandatory 726-byte total. Earlier references to that number as a gate or blocker are obsolete. Report actual differences and keep linked verification. D29 still requires equivalent logic, original slots, exact simple functions and at least 98% matching instruction words for harder functions. No change to D25 or D28 assembly limits. active14959 is still the verified source build. ap14965 late(28) follow-ups did not beat 31.


## December 28 - Resumed lifetime trials after active14959

v14960 rechecked tracked files and isolated load bytes. ap14961 life(770) lets rz share a lifetime with pz1 and restores +d4..dc but allocates cy to f7. ap14963 early(538) recovers 9/13 words in +d4..104. av14964 shows pz2 scheduled late and transferred too early; ap14965 late(28) pins zero to f12 and high1/2, still 48 differences overall. No promotion. angleFE, resetEY, spotEX all regressed when recovering their targets. The literal 726 gate remains outside the scope of Guber alone.


## December 28 - Z register reuse and checkpoint active14959

angleFD, trial14958 and active14959 reuse the register 4 Z input for the result. Rebuilt tracked code matches all prior load bytes. ap14955 prologue, spotEW spill and resetEX third Z reuse tests yielded no word gains. ver14954 and owners14956 again show zero loaded changes outside Guber versus the 12b67b4 same-input control, but 1117 outside-Guber differences versus retail. Even fully exact Guber cannot meet the literal D29 726-byte gate in this build. Asked whether to use unchanged outside-Guber bytes for that gate. Do not modify Claude's root files or assume a waiver. Still need two more words for GB_GetResurrectionSpot and 23 for RelativeZAngle. No gameplay test or commit.


## December 28 - Shared X rotation helper active14953

spotEV3 trial14948 switched ylo to wordsMergeLowNew, dropping its pin. angleFC, ap14949 and trial14952 replace the direct X sin/cos pair with vecFromBits then vecSinCos reusing the existing register 5. Rebuilt both tracked files. active14953 load segments match active14870, strict NONMATCH 1088 Guber bytes, 18 tables exact and 399 slot sizes exact. ap14947 2048 ordered transfers and register choices did not improve +d4..104. Still 397 accepted. No gameplay test.


## December 28 - Rotation helpers active14945

ap14939 less(342), resetEV4, ap14941 test2(9), trial14944. Used vecFromBits plus vecSinCos for both middle Y pairs and wordsYzx for second yc. Removed one pin and three direct asm statements. Verified tracked rebuild active14945 identical to active14870 in all load segments. Strict NONMATCH 1088 Guber bytes, all 18 tables and 399 sizes exact. Still 31 and 21 different. sp14938 scheduling the Y pair early always retained the seven high reloads. spotEU confirmed mask 816 changes the roster address via spill 5. No runtime test.


## December 28 - Same-input build comparison active14922

baseline14933 and owners14934 rebuilt the five Guber files from git HEAD 12b67b4 in root25, held all other inputs fixed, then restored working sources and reproduced every active14922 load segment. Versus retail the committed Guber code had 16593 differing bytes, now 1088. All 16397 bytes changed between builds are in the four Guber objects, none outside. Both builds differ from retail outside Guber by 1117 bytes, 726 in game/boot and 391 in other game root modules. Literal 726 cannot be reached in Guber alone. Do not compare against eight.elf as a same-input baseline (63 unrelated changed bytes). sp14931 tail changes and spotET/angleFA variants did not improve either target.


## December 28 - First rotation transfer audit after active14922

v14923 confirmed tracked sources and ELF. ap14924 direct negative sine float assigned to GPR 7 matched some earlier words but best full score was 54 differences. ap14925 tested 1024 combinations of z0/z1/z2 helpers. Only the original transfers tied 31. av14926 with explicit z0 in a3 moves high0 to t1 and normal to t5. ap14927 row0 pin restores total 31 but none of the six later transfer mismatches. angleEZ z reference variants and resetEU final products tied. spotES roster changes combined with unpinned Z pair stayed at 23. No promotion.


## December 28 - Helper and register audit active14922

spotER pin 10 removed from spawn diff, trial14913 and active14914. angleEYsimple plus resetET6, ap14916, trial14917, active14918 remove yc and three row packing pins. resetET8 plus ap14920 replaces the fourth low1 pin and three direct pcpyld statements using existing shared helpers. Trial14921 reproduced by tracked active14922, all PT_LOAD segments identical to active14870. ap14912 tested 1024 first rotation pin subsets with no gain. Strict NONMATCH 1088 Guber bytes, 18 exact tables, all sizes exact, 397 accepted, no runtime test. No change to the checkpoint issue below.


## December 28 - Checkpoint scope after active14894

main14907: TESTS/check_main_elf.py passes slot containment on isolated root25 active14894 with 2205 differing bytes total (1088 Guber). Numerical 726 checkpoint NOT met. On merged e0b205f snapshot with Guber slot corrections active14889 the official checker fails at PowerOffThread: rodata entries refer to six names absent from manifest functions (ro14908). Origin source does define PowerOffThread. main14909 independent read-only comparison checks equal runtime headers and 64475 changed bytes inside registered function and associated rodata ranges, zero outside. This does not clear the official manifest failure. No shared config changes. sp14903 reversed Z packing inputs and paired constraints did not improve on 23, spotEQ confirms reload spills 6/7 at insn 2854. No promotion.


## December 28 - Second rotation and east vector after active14894

v14896 confirmed source and ELF. sp14898 unpacking the east-vector initialization into ordinary constants plus helpers cost at least three words and never changed the seven high registers. spotEP row wrappers lost 12 or more. angleEW/resetES later row join helpers changed low registers. ap14899 #29 recovered +2a4 but lost +2b0 and +2b8. ap14901 tested declaration order, shared zero initialization and transfer ordering together. No improvement over 31. No promotion.


## December 28 - First matrix row cleanup active14894

merge14889 rebuilt the isolated e0b205f PR merge snapshot with the Guber slot configuration. ma14890 verified identical linked bytes for all 399 functions vs active14886 and retail call sequences. resetER1 #312, ap14891 high0 removal and ap14892 clean(31) remove four pins and two raw assembly calls. Trial14893 and tracked active14894 identical in all PT_LOAD segments to active14870. Strict NONMATCH 1088 bytes, zero retained, all sizes and 18 tables exact. ap14895 high row variations tied. Still 397 accepted. No gameplay test.


## December 28 - Shared vector operations active14886

spotEN, sp14881 clean(6), trial14882 and active14883 replace two direct VU0 statements with vecLoad and vecCopy. Local frame.direction no longer needs volatile or a cast. ap14880 and resetEQ1 identified yPair = vecSinCosFree(sc). trial14885 and rebuilt active14886 include both source changes. All PT_LOAD bytes identical to active14870. Both targets retain their original sizes and thresholds remain unmet at 21 and 31 differing words. No retained assembly entries. Strict NONMATCH 1088 bytes, 18 exact tables. Do not switch zPair to vecSinCosFree alone (adds one mismatch). No gameplay test.


## December 28 - Linked call and size audit active14870

audit14878 reads both ELFs, verifies active14870 loads, and checks each of the 399 compiled entries (74 debris records excluded). Every slot size and recorded mismatch count agrees. All 2612 jal and jalr words occur in retail order within each function. This checks the indirect call instruction, not runtime target values. No nonexact function at or below 256 bytes. Only RelativeZAngle and GB_GetResurrectionSpot miss 98%. sp14874 split fallback branches and spotEM references tied at best. ap14875 matching pcpyld operands and reversed input constraints tied 31. resetEP identified reloads 3274, 3280 and 3286 choosing a3, with no gains from relaxing earlier pins. No tracked source change.


## December 28 - RelativeZAngle matrix stores active14870

ap14868 cleanup(9), trial14869 and tracked rebuild active14870. The existing vf0 pin now supplies all three W rows. The second uses C++ assignment, third uses vecStore. Removed two direct sqc2 statements. All loadable segments exactly equal active14858. Strict NONMATCH 1088 bytes, 399 compiled, no retained functions, all 18 tables and sizes exact. Still 31 and 21 differences. ap14862 and angleES prologue changes tied, rtl14863 shows a pinned zeroBits pushes hero copy to entry insn 5, unpinned uses insn 18 after mfc1. spotEL shared loop indices tied. No gameplay test.


## December 28 - RelativeZAngle prologue active14858

ap14851 pro(0), ap14852, trial14856. Use 0.0f, unpinned zeroBits and existing nonvolatile helpers. Removed two explicit register pins. av14857 checked hero preserved in t2 before a0 overwritten and v0 zero consumed before next prot3w. +4/+8 now match, +c/+14/+1c differ. Same 385/416 but two more matching bytes. Tracked rebuild identical to trial, 1664 bytes, same three calls, all 399 sizes and 18 tables exact, zero retained. Strict NONMATCH 1088 bytes. Still 397 accepted. No gameplay test. First rotation separate row tests ap14850, resetEN, angleER tied 31. Prototype spawn 0x545b58 has same 993 words except relocations, and int packing temps, but spotEK conversions did not improve 21.


## December 28 - Prototype row scopes active14809

Prototype RelativeZAngle__4Hero 0x524028 differs from retail only at three jal targets. mdebug 616830–616893 reports three Angle_ scopes and three row scopes with four int temps and s128 XY and ZW. ap14845 SinCos(z) followed by negative sine and Z components tied 31. ap14848 separate four-component packs reached 67 at 416 words. Reject earlier ap14846 as cz overwrites pinned sy before negation; keep down before cz. The closest other retail sequence is Transitions +3494..3508 (30 opcode forms). That source itself reorders nine words. ap14844 adapting it to vf2 reached 65. spotEJ direct field accesses from exact kill-message function regressed. No promotion.


## December 28 - Linked dataflow audit active14809

av14838 rechecked inputs and ELF. flow14840 and flow14841 compare all 13 changed windows at 0x523b40 and 0x5459b8. Symbolic operation multisets and ordered stores match for straight-line execution, assuming the same VU sine/cosine operation. No additional word differences outside those windows. branches14842 and independent review checked taken paths at +19c (v1/a2 unused), +bb8 (net player v1 intact, v0 replaced at +be4) and +bec (a0 overwritten at +c24). +638 still leaves t8 = 0x350000 and s4 loaded from 0x354c90. RelativeZAngle saves down in a2 before reusing f0. Transient a3/t0/t4 differ but are overwritten before use. VU operation order preserved, +560 to +568 multiply dependency may stall. Static checks only, no gameplay or cycle test. ap14843 and angleEP transfers tied at best. No promotion.


## December 28 - Object and linked comparison active14809

verify14832 confirmed the five tracked inputs and active ELF loads, then compared both standalone objects to linked code, masking only relocated fields including R_MIPS_26 targets. No register or scheduling differences across 993 and 416 words. ap14834 row result pins and transfer choices tied at 31. ap14835 tested 14 direct MMI to shared helper substitutions. av14836 high1 via wordsMergeLowFree recovered +d4..dc but lost later positions, ap14837 still at best 32. high2 with float z2 grew to 417. spotEH, angleEO and resetEK found no independent scheduling gains for +c38, +640 or +bc4. No tracked code change.


## December 28 - Spawn address reloads after active14809

sp14822 checked all five files and ELF loads. GCC global CSE merges g_GameControllerData highs into pseudo 912, then greg rematerializes it (e.g. 5395 for 3712). sp14826 tried 1024 zeroZ/cbz transfers. The best with +19c restored still lost four at +9b0. sp14827 and sp14829 coupled DM, homeBase and homeNode choices, including the GameData pointer spanning MB_rand with register 16. No improvement over 21. sp14830 confirmed removing each of nine nearby pins independently changes the words. No promotion. Avoid redoing the same address type or pin splits.


## December 28 - Lifetime tests after active14809

verify14820 confirmed the five working sources equal the isolated inputs and all ELF load segments still equal active14809. No promotion. sp14814 mixed s128 and float transfer widths tied 21, spotEF safe frame pointer after cby got 23. ap14816 early hero loads cost at least two words. resetEI2 test(29) moved the nx comparison from +9c to +1ac. ap14819 mix(24) matched 9/13 at +d4..104 but lost elsewhere (69 differences total). angleEM lastZero reuse and ap14821 m21 placement and pin splits tied 31. Avoid optimizing this slice without preserving the nx compare and high2 lifetime.


## December 28 - RelativeZAngle active14809

angleEJby2.cpp with s32 zeroA, trial14807. Reordered second rotation locals and trig stores. av14808 confirmed v0 intact from prot3w to mtc1, zeroA initialized after a1 read. Rebuilt tracked ELF reproduces trial. 385/416 (92.55%, 31 different), 23 more needed. 399 compiled, zero retained, all sizes and 18 tables exact. Strict NONMATCH 1090 Guber bytes. No gameplay test. Rejected trial14811 (30 differences) because fastZeroOrdered uses addiu where retail uses move. Restored isolated build and verified identical loads. Reject spotEE3 matrix pointer in $7 because cby overwrites it before stores.


## December 28 - Follow-up after active14791

No promotion. ap14795 (1281 first rotation order variants), ap14797 (transfer ordering), ap14805 (separate negative sine), angleEI (transfer pins), resetEE and resetEF tied or regressed in words. resetEF2 test(115) saved two bytes only. spotED ranking, fallback and random-spawn loop changes left the best at 972/993. Still require 98% per complex function, exact for simple functions.


## December 28 - RelativeZAngle second rotation active14791

ap14785 trial(792), ap14787 opt(4), trial14789. Named down = -sy, float lifetimes and pinned yc in v0 recover one net word. Removing the pin or using wordsYzx lost the gain. av14790 checked v0 from prot3w survives through mtc1. Only ordering changed at +29c..2b8, loads elsewhere and all three calls identical. Tracked active14791 verified 384/416 (92.31%, 32 different, 24 more needed) in 1664 bytes. 397 accepted, zero retained of 399, all 18 tables and all sizes exact. Strict NONMATCH 1091 Guber bytes. No gameplay test. ap14792 repeated zero and store reorderings tied. GB_GetResurrectionSpot unchanged at 21.


## December 28 - Controller reload pool active14764

rtl14765 and sg14766 confirmed the function-wide spill pool, including a1 with 816 and a2/a3 with 3200. sp14768 (3072,8) reproduces a2 at +19c with no cost at +298. It loses four words at +9b0..9bc, 23 total. sp14770 changing zhi ordering could not retain both registers. sp14775 corrects the experimental switch scope bit and sp14776 tested controller lifetimes after the team selection. The early scope reverses v1/a0 at +19c and +1f8 but loses 17 words. No tracked source change, retain 21 and 33 differences.


## December 28 - Resurrection rotation copies and heading active14764

sv14748 retail +a48 explicitly stores at sp, confirmed OpenRAC hero_get_spawn_point.c line 206. active14752 replaces pointer punning there with __builtin_memcpy and comments the local-only rotation and discarded roster read. resetEB5 plus sp14760/61 final(0) allows both heading prot3w statements to use shared helpers with one volatile position read and ordered x extraction. link14763 and active14764 match previous load segments exactly. 16 calls, 3972 bytes. 397 accepted, 399 compiled, 18 exact tables, no size changes, strict NONMATCH 1096 bytes. No gameplay test. sp14747 matrix pattern 816 recovers the entire +bb8 cluster by spilling a1 but loses twelve matrix words and two roster words, 31 total. Pattern 3200 recovers +19c without losing +298 but loses nine matrix words. No match change.


## December 28 - Scheduling investigation on active14725

sv14728 reconfirmed 21 differences. sg14734 sched2 shows controller address and shift ready simultaneously at +bb8, and controller low and roster high together near +c38. sp14736 yy/bx packing did not change the reload order. ag14742 identifies the +458 load as separate cycle 129 following sub.s (128). ap14739/40 native load and lifetime changes, ap14744/46 volatile scalar and vector ordering with native vf0 stores failed to improve the 33-word baseline. av14745 shows paired load and multiply in reverse order and nine other displaced words. No source promotion.


## December 28 - Shared matrix packing active14725

ap14722 clean(48) removes two direct pextlw statements and the x1/x2 copies in RelativeZAngle. The existing wordsMergeLowFree helper takes the float operands directly. Trial14724 and tracked active14725 reproduce active14706 load segments exactly, including all three calls. 383/416 matching, 33 differences. RTL14714 shows GCC reloading into a3 at insns 686 and 747. Pinning t4 through explicit transfers changes scheduling. ap14726/27 found no gain. 397 accepted, zero retained, 18 exact tables and unchanged sizes. Strict NONMATCH 1096 Guber bytes. No gameplay test.


## December 28 - RelativeZAngle first matrix rows active14706

angleEA02 #449 reproduced by ap14703 combine(b), trial14704, tracked active14706. Moving x0 after the y0 bit copy and using plain float x1 and x2 removed two pins. av14705 shows the remaining six differences between +140..1b8 only substitute a3 for t0 or t4 in three mfc1/pextlw pairs. 383/416 matching (92.07%, 33 off, 25 more needed). Three exact calls and no outside changes, 1664 bytes, 399 compiled, zero retained, all slots and 18 tables exact, strict NONMATCH 1096 bytes. 397 accepted. No gameplay test. Earlier trial14701 saved four words in +c4..104 but combining with new rows regressed. ap14707/09/11/13 early pins did not improve on 33. Keep GB_GetResurrectionSpot at 21 differences for now.


## December 28 - RelativeZAngle bit copy active14696

ap14694 verified the cy word can use __builtin_memcpy instead of an s32 reference cast. The direct float produced different code. trial14695 and tracked active14696 produced identical PT_LOAD contents to active14679. 397 accepted, 399 compiled, no retained assembly, 18 exact tables, unchanged sizes, strict NONMATCH 1126 bytes. Static checks against active14679 show matching live results and stores across RelativeZAngle differences. GB_GetResurrectionSpot differences are address register and scheduling only. The unused last hero read lands at ObjectList per the symbol map, a PS2-specific behavior. No gameplay test. sp14693 zeroZ variants failed. sp14697 volatile access restored +638 but folded the low address into the load and introduced a nop. sp14698 extending picks and top lifetimes also failed. Keep working on the 21 and 40 word differences.


## December 28 - Controller address reloads after active14679

rtl14682 and sg14683 confirm removing zeroZ pin causes an extra spill of register 6 at insn 2848. That changes high register selection earlier in the function, including +19c, but also +298. sp14688 direct float inputs for one or two packing operands did not recover net words. sp14689 tested 256 variants for settings address, no correct v0 high at +638 in any same-size output. sp14690 split deathMatchGameData pointer and initialization variants never recovered +c38. ap14692 hero pointer widths left at least three entry differences. No tracked code change. Keep active14679.


## December 28 - DoBehavior passes 98% active14679

bs14654 #9 isolated u64 liftBits, angleDW02 and bs14675 #15 simplified both teleport position loads. No extra pins or volatile casts. Linked trial14677 recovered three words, and tracked source reproduced it in active14679. bv14680 verified 4412/4501 identical words (98.02%, 89 different), 18004 bytes, 688-byte frame, 154/154 exact dispatch targets. All 222 call sites preserved. Original target plus destination still forms the offset before adding 0.2 to Z, followed by the same sphere test. No other linked changes. 399 compiled, zero retained, 18 exact tables, unchanged slots, strict NONMATCH 1126 Guber bytes. 397 accepted. Leave DoBehavior alone. Remaining GB_GetResurrectionSpot 972/993 needs two, RelativeZAngle 376/416 needs 32. No gameplay test. Prior momentum.w caveat remains.


## December 28 - Walk-speed branch tests after active14384

bv14385 confirmed +277c and +27f8 load order. bs14387 probe(0) loads speed before scale at +277c but SN then shares the multiply across the two arms and emits one load in a GP-relative delay slot, shortening the function by two words. bs14388 probe(4) keeps size but transfers all three differences to +2790. bs14391/92 local rate and scale alternatives, bs14393 non-spherical modifier and adjustment pins and bs14395 reordered loads all tied or lost. angleCO grapple normalization, spotCO fall speed and resetCM clamp tests did not improve the baseline. No source change.


## December 28 - Register allocation checks against active14633

sp14640..45 isolated all 78 integer pin removals in GB_GetResurrectionSpot. Only cbz and zeroZ affect the seven high registers at unchanged size with all seven lui present. Removing zeroZ recovers +19c and +1a4 but loses +298, +2a0 and +9b4..9bc. No net gain from transfer replacements. bv14646/47 mapped DoBehavior stack slots. bs14648 taper scratch variants shrink the frame. bs14649 SN rejects the 128-bit >>64 expression. bs14650 probe(9) keeps the frame but moves animation, impact, stride, probe and glide up 16 bytes per bo14651. No tracked code change.


## December 28 - DoBehavior collision loop active14633

Simplified the collision loop to a counted for and removed the classId register pin using resetDO2 test(4). bs14630, trial14631 and rebuilt tracked source active14633 agree. Only +29d8 and +29dc swap, one more matching byte, same 4409/4501 words, 222 calls and 154 dispatch targets unchanged. 399 compiled, 0 retained, 18 exact tables, unchanged slots. Strict NONMATCH 1135 bytes, 396 accepted. No gameplay test. RelativeZAngle ap14629 and ap14635 transferring pz1 earlier did not improve 40 differences. av14636 confirms ap13821 #3 recovers +d4..dc but pushes pz2 to +104 and high0 to +114.


## December 28 - Follow-up checks on active14607

DoBehavior bs14616 particle call scheduling and bs14617 grind flag tests tie at best. bs14618 duplicate stores in both comparison arms add at least four words. bs14620 probe(8) swaps +29d8 and +29dc for a byte gain only. bs14622 placing ZeroVec inside the collision loop loses at least one word. No promotions. GB_GetResurrectionSpot sv14623 confirms the 21 remaining linked differences. sp14625 widening the home base byte offset adds two words, sp14626 explicit 32-bit offset loses at least one match. Keep the existing indexing. No new link needed.


## December 28 - DoBehavior grind count active14607

Reproduced trial14604 from tracked HeroBehavior.cpp. Signed GrindPathCnt through s64 then s32 in v0 recovers +0x177c. Linked DoBehavior 4409/4501 (97.96%, two more required), unchanged slot and calls, no changes outside target. All 399 compiled, no retained assembly, 18 exact tables, no size changes, strict NONMATCH 1136 differing bytes. Remaining two other functions unchanged. bs14606 index variants failed. bs14608/10/11/12/14 vf3 stride pins affected unrelated stack offsets and scheduling. Do not promote them. No gameplay test.


## December 28 - DoBehavior particle and grind stores active14598

Isolated rebuild reproduced trial14596. DoBehavior gained 11 words to 4408/4501 (97.93%, three more needed), 18004 bytes. Particle velocity and rise transfer gained seven, unpinned saveGrindLength gained two and interleaving independent position and motion stores gained two. Shared rise helper shortened the slot. No new scalar asm. All 399 compiled, no retained assembly, 18 exact tables, no size changes, strict NONMATCH 1137 differing bytes. Still below 98% are DoBehavior, GB_GetResurrectionSpot (21/993 differences) and RelativeZAngle (40/416). No gameplay test.


## December 28 - DoBehavior impact and grind position active14584

4397/4501 linked words (97.69%), 104 differences, 14 more needed. New masked baseline 4178. bs14579 #22 kept only the final position write in storeGrindPosition and moved the X/Y writes to the caller. Direct vecStore in bs14580 disrupted both water-hit paths. Combined with spotDI5 via bs14581 #16, the shared vecFromBitsV0Free and vecScale3Free removed a transfer asm and vf2 pin, recovered +cfc/+d00. Trial14582 and bv14583 isolated changes to those words and +1b20..+1b7c. bv14585 checked bc1tl only executes slti a2,a1,49 when posZ < railZ, preserving the initial zero otherwise. Source link reproduced trial, 18004 slot, 688 frame, 222 calls, 154 dispatch targets unchanged. Strict NONMATCH 1174 bytes, zero retained, 18 tables exact. 396/399 accepted, no gameplay tests. bs14586 materializing the predicate grew the slot. Do not reuse old behaviorGrindMotion probes without adapting to storeGrindPosition.


## December 28 - DoBehavior grind switch scheduling active14562

bo14565 clarified the two extra water-hit words after expanding behaviorGrindMotion are nops between mtc1 and mul.s, not additional stores. bs14568 #48 using vecStore for both work[1] writes removes those nops. bo14569 shows the +1b20 extra move is gone, but SN GCC still emits slti a2,a1,49 instead of slti v0,a1,49 and move a2,v0. bo14572 confirms subsequent instructions shift early. bs14571 and bs14573 alternate tick widths and volatile pinned results did not resolve it. bs14567 passing motion/position references tied at best. angleDJ lift, resetDG hitPoint, and spotDH ledge variants did not improve. Keep active14562. Next test a separate inline helper returning the tick predicate at +1b54.


## December 28 - DoBehavior grind attack active14562

bs14556 #26 (trial14559) recovered three words overall. The ordered form of the existing lift transfer and explicit hitMoby, radius and hitDamage arguments match +22a8/+22b0/+22b4/+22c0, leaving the position store and its address calculation reversed. bs14558 removing pins lost matches, bs14561 shared vecFromBits lost at least four versus this version. bv14560 verified all changes confined to +22a8..22c0, 222 calls, 154 dispatch targets and frame 688 unchanged. Source link reproduced trial14559. DoBehavior 4389/4501 (97.51%), 22 more needed, 18004 bytes. 396/399 accepted, zero retained, 18 tables exact. Strict NONMATCH 1206 bytes. No gameplay tests. bv14554/55 confirms sp+448 has no direct store. SetCollDamIn copies momentum and sets flags=1. OpenRAC hero_move_by_state.c also passes an uninitialized direction as the W lane source. Retain initialized zero for W and the existing caveat about the special marker in Hero.cpp.


## December 28 - DoBehavior teleport approach active14526

bv14541/42 confirmed +2c88 through +2cf0 mismatch. bs14543/44 forcing vf3 moves the stride reload from sp+464 to sp+384 and loses 25 words. bs14546/48 lift and destination pins tied at best. bs14551 #4 matched the stride store +2cc0 and dest +2cc8 but moved radius and argument setup. One byte gained and zero words. bs14553 separate argument setup lost at least three. angleDH speed and turn stores and spotDF earlier path variants did not improve. Correction to previous note: resetDE checked insn 815 and it reads f1 in a comparison, not the address register. Y/Z address lifetime variants tied. Keep active14526.


## December 28 - Inner ranking loop and rotation dumps active14526

sp14537 varied inner ranking data, next index, cursor and score lifetimes. All 256 variants missed all four +638 group words. sg14538 shows the high part for insn 1593 changes from pseudo 391 in loop to 912 before regmove and stays shared until greg reload. sp14540 initializing the fallback roster through index zero did not move the clear to +c38. Keep the current source. resetDD RTL shows RelativeZAngle rz before neg.s at sched, reversed by sched2 after an anti-dependence on insn 815 ($4). Investigate the lifetime of the address of hero->rot across Y/Z transfers before more packing changes.


## December 28 - GB_GetResurrectionSpot reload diagnostics active14526

The probe0 section of rtl13504path/a.cc.greg identifies the high register as a reload. sg14528..30 show insns 306, 400, 1593, 1848, 3657, 3719, 3802. At +638, insn 5384 creates v1 and insn 1593 needs the low address in v0. Retail uses v0 for both and copies the high part to t8 before the low add. sp14532 controller/settings pointer pins, sp14534 pointer shared across team checks and random selection and sp14536 preceding initialization loop cursors all tied at best. None of the 128 initialization variants recovered even one of the four +638 group words. resetDC9, angleDF and spotDE found no net gains at +19c, +bec and +c38. Keep active14526. Investigate the use of the shared high part within the inner ranking loop instead of the initialization cursors.


## December 28 - ResetHero passes D29 active14526

ResetHero 1008/1026 (98.25%), 18 differences, accepted. No further tuning needed. GCC RTL dumps rtl14511 and rtl14518 showed the first scheduler moving the final store before the rotation store. rh14523 #2 groups the two 10.f frequency writes and puts initialRot after initialPos. trial14524 verified only +f9c/+fa0/+fa4/+fa8 changed, all four recovered. 4104 bytes, frame 432, all 27 calls unchanged, outside loaded bytes unchanged. Rebuilt source reproduced trial14524. Strict NONMATCH 1221 Guber bytes, 399 compiled, zero retained, 18 tables exact. 396/399 accepted, 388 exact. Remaining GB_GetResurrectionSpot 21/993 (needs 2), DoBehavior 115/4501 (needs 25), RelativeZAngle 40/416 (needs 32). No gameplay tests. resetDB notes on GCC greg register spilling may help the controller address cases.


## December 28 - ResetHero scheduling checks after active14501

rh14504 changed only the type of the existing position memory operand, tied. rh14505 direct memory operand lost 23. resetDA7 moving count before lateralOffset restores +688 but reverses +68c/+690. rh14508 zero register and rh14509 GP/float lateralBits did not resolve it. rh14507 placing the gadget initialization in both branch arms grows the slot to 4116. angleDD pointer variations tied. spotDC s64 verticalBits and ordered position load restores +24c/+250/+25c but shifts earlier operations. Keep active14501. Further tests should inspect scheduler priorities around the earlier pool load and height setup before changing counter form again.


## December 28 - ResetHero second spawn load active14501

ResetHero 1004/1026 (97.86%), 22 differences, two more needed. rh14494 #4 and simplified rh14497 #0 use the ordered VU load only for the existing-armor position. Shared vecLoad cost 23 words. trial14498 recovered +668, +680 and +684 and moved the count initialization ahead of the position load (+688/+68c). Correct pool v1 into v0, height a0 into vf5, partner a1 retained, lateral from v0 before v1 takes the address, count s2 independent. Active14501 reproduced the trial, 27 unchanged calls, 432 frame, 4104 slot, other linked bytes unchanged. Strict NONMATCH 1234 bytes, 399 compiled, 18 tables exact. No gameplay tests. rh14500 count placement tied. rh14503 camera/position volatile reads tied. rh14493 chained idle stores and spotDB ordered stores did not recover the last four stores. Next investigate +688 and +68c independently from +668.


## December 28 - ResetHero spawn coordinates active14489

ResetHero 1003/1026 (97.76%), 23 differences, three more needed. angleDA02 #24 used y=545.f and x=544.f for the two MMI inputs. rh14486 baseline linked as trial14487, only +5f8 and +5fc changed, all 27 calls unchanged. Active14489 reproduced the trial. 4104 slot, 432 frame, 399 compiled, 18 tables exact, strict NONMATCH 1238 bytes. No gameplay tests. rh14478 transfer and load variants tied. rh14480 exact 0.47249997f for verticalBits lost five. rh14483 moving the gadget call argument to the call hoisted the center address into the earlier delay slot. rh14486/90 and spotDA chained and reordered idle stores did not help. resetCY boot settings, angleDB filter/plane, resetCX pool variants tied at best. Use rpre2 with the current source.


## December 28 - ResetHero pointer saves active14475

ResetHero 1001/1026 (97.56%), 25 words off, five more needed. rh14463 recovered +88..ac but passing savedUnit by reference grew the frame setup. rh14466 inlined the first ray, rh14469 restored vf1 for both up loads, reused work.lengthSq as retail does at +8fc and ordered the rocketHitMe write. The prior secondUpLengthSq field at +64 now has no accesses, consistent with the retail frame. rh14472 #5 recovered the mines loop with a descending integer cursor. resetCW6 #42 recovered +5f4 via the levelID/missionID test before loading the pool. trial14474 reproduced by active14475. All 27 calls, 4104 slot, 432 frame, outside loaded bytes and 18 tables verified. Strict NONMATCH 1246 bytes. rv14476 shows only 25 remaining differences. No gameplay tests. Start new probes with rh14457.py before b=b[:b.index for the updated header. Target +668 and +24c, +f9c, +5f8.


## December 28 - ResetHero global and spawn paths active14459

ResetHero 990/1026 (96.49%), 36 differing words, 16 more needed. GAME.md line 53 and game_section.h document GAME_GP_DATA = 0 and game_fix_symtab externalization. resetCV2 confirmed this solves all four GP-relative D_220C10 loads. No .extern directive or exception needed. rh14450 #72 recovered first spawn and team loads. resetCV10 and resetCV13 supplied the pool, bitwise mission test, partner and firstAxis changes. Formatted trial14458 reproduced by active14459, outside loaded bytes unchanged, slot 4104, frame 432, 27 calls. rv14460 confirmed firstAxis s3 = sp+96 on both paths and pool a1 consumed at +668 before partner reload +684. Strict NONMATCH 1280 bytes, 399 compiled, zero retained, 18 tables exact, 395 accepted. No gameplay tests. New reset probes must include vecSinCosFree and change the old extern in the scratch header as in rh14457. Next focus on +5f4 pool allocation and +668 displacement. rh14457 simple pool pin did not help.


## December 28 - RelativeZAngle register tests after active14431

av14436 verified 40 linked differences. ap14437 direct z0 float into a3 lost at least 32 matches. ap14438 explicit Y transfers for low1 and low2 lost at least eight. ap14440/41 ordering the zeroBits transfer recovered +8 but lost two others. ap14442 zero literals, ordered conversions and explicit vector transfer tied at best. resetCT trig scheduling and spotCV m21 scheduling did not improve. angleCV01 tied DoBehavior in words with two more matching bytes, but avoid reading uninitialized stack data to imitate +3404. Keep active14431.


## December 28 - Controller selection tests after active14431

sv14432 confirms all 21 differences remain in the seven controller address sequences. sp14434 split home-team, base array and index calculations with real pointer and offset lifetimes. sp14435 shared the controller pointer through the ranking loop and MB_rand, including a separate s0 pointer for the post-loop read. Both tied at best (21 words, 45 bytes in the masked comparison). Keep the current source. A change to the address high register alone at +0x19c, +0x1f8, +0x744 or +0xbec would recover the two needed words. resetCR confirmed the rotation sequences already match. angleCU sine helper substitutions tied at best.


## December 28 - ResetHero X rotation active14431

ResetHero matches 954/1026 words (92.98%). resetCQ9 and trial14430 use the nonvolatile form of vecSinCos for the X input only in both rotations. Only +0x9e0 and +0x9e4 changed. Same frame, slot and 27 calls. Local helper in Hero.cpp keeps Claude's shared header untouched. Active link reproduced the trial, 1398 differing bytes, 18 tables exact. Strict check still NONMATCH. No gameplay test.


## December 28 - Path node offset active14426

DoBehavior now matches 4386/4501 words (97.45%). Computing the node offset before vecOne and using sizeof(Path) recovered +0x1720 and +0x1724. Isolated link reproduced trial14424, same slot, frame and calls. 399 compiled, zero INCLUDE_ASM, 18 tables exact, 1406 differing bytes. Four functions still below 98%. No gameplay test.


## December 28 - StepPathNode return active14417

angleCQ02 via bs14414 probe(1) separates nextIndex from the upcoming index kept in s0. Unpinned variant ties. bv14416 confirmed only +1710/+1714 changed and both are now exact, +29cc preserved, 222 calls and all 154 dispatch targets unchanged. Source reproduced trial14415, 4384/4501 words (117 differences, 27 more needed), 17601/18004 bytes, frame 688. Strict NONMATCH 1414 Guber bytes, zero retained, sizes and 18 tables exact, 395/399 accepted. No gameplay test. sv14409 confirmed GB_GetResurrectionSpot masked score and linked both have 21 differences. sp14410 volatile settings folds the field offset and loses three net. sp14413 fallback data base and cursor variants tied.


## December 28 - Walk collision list active14406

spotCP4 trial(5) via bs14402 pins ZeroVec instead of CollMobyList. Masked tie 4163 but bv14404 confirms +29cc is now the high address of CollMobyList. bv14405 verified s1 list and s2 zero at the collision call, 222 call sites and 154 dispatch entries unchanged. Source reproduced trial14403. 4382/4501 (119 differences, 29 more needed), 17593/18004 matching bytes. Strict NONMATCH 1422 Guber bytes, zero retained, sizes and 18 tables exact. 395/399 pass, no gameplay test. bo14407 found one remaining masked false positive at +4180, address vs 11.f. bs14408 speed threshold variants tie. bs14397 separate cursor creates another pointer copy at +2cd0. bs14399 explicit vf3 reload goes through s1 with a smaller frame. bs14401 collision arguments tie.


## December 28 - Grind switch time active14384

resetCL7 via bs14381 probe(3) uses oldTick in v1, start in f1, shared vecLoad for both endpoints, clamp after end, and ordinary duration and finish. bv14383 confirmed only the seven words at +1a54..1a88 changed, all now exact. Source reproduced trial14382, unchanged 688 frame, 222 calls and all 154 dispatch targets. 4381/4501 words, 120 differences (30 more needed), 17593/18004 matching bytes. Strict NONMATCH 1422 Guber bytes, zero retained or size changes, 18 tables exact. 395/399 accepted, no gameplay test. bs14370/71 alternate clamp types and explicit helper hero pin changed code size, even in earlier cases. bo14372 shows two additional vector stores at +170 and +1f0 when using the explicit pin.


## December 28 - Grind node address active14368

bs14365 probe(3) pins src and nextPath to v1/a0 using the original shared vecLoadFree. Both pins needed, no new assembly instructions. bv14367 confirmed only +17d0 and +17d4 changed, now exact. 4374/4501 (127 differences, 37 more needed), 17578/18004 bytes, 688 frame. 222 calls and all dispatch targets unchanged. Source reproduced trial14366, strict NONMATCH 1437 bytes, no retained functions, sizes unchanged and 18 tables exact. 395/399 accepted. No gameplay test. bs14355 inlining behaviorGrindMotion eliminates the hero copy but shifts other states. bs14358 returning clamp and bs14359 passing references did not improve.


## December 28 - Grind path and acceleration active14350

spotCL1 via bs14341 probe(3) retains path in v1 and squared distance in f0. +5 at +17f4..181c, linked 4370/4501 active14344. resetCJ8 via bs14347 probe(15) reloads the zero argument in f12 and uses vecStore for initial length and f14 for damping. +2 at +2094..20bc. bv14343/49 confirmed both trials keep 222 calls, all dispatch entries and no outside changes. Both reproduced from source. 4372/4501 (129 differences, 39 more needed), 17576/18004 bytes, 688 frame. Strict NONMATCH 1439 bytes, 18 tables exact, no retention or size changes, 395/399 accepted, no gameplay tests. bs14346 explicit end pointer changes allocation across later states. bs14340 work[0] shrinks frame and work[1] shifts many slots.


## December 28 - ResetHero camera and owner tests after active14330

rv14331 confirms the linked camera differences +d78/+d80, +e40/+e48 and +e74/+e7c. rh14332 sound cursor variations and rh14333 pointer reuse did not recover either bootSettings high register. rh14334 moving camera to +64 loses its +d74 reload. rh14337 ordered pointer/plane reads and filter size pin tie. rh14338 taking the InitGadgetBox owner in each arm shifts later code. angleCK virtual call, resetCI timer and spotCK square alternatives failed to improve within the slot. No source change.


## December 28 - ResetHero saved pointers active14330

rh14322 adjust(0) and rv14329. Save sounds, position, camera at +264/+268/+272, loop over sounds backwards with the same cursor and -1 register reuse as retail. All four reloads at +cfc/+d28/+d74/+d7c now exact, offset by losses at +a4/+a8 and a gain at +b4 plus losses at +e40/+e48. Net D29 +1 to 952/1026, 74 differences, 54 more needed. Raw matching bytes decrease by three to 3861/4104. Stack 432, 27 calls identical, no outside changes. Reproduced from source, strict NONMATCH 1453 code bytes, all 18 tables exact, 399 compiled, no retained entries or slot differences. No gameplay tests. rh14324..26 explicit one/mines fields recover two words locally but change vector spill behavior. rh14328 boot settings variants tied.


## December 28 - ResetHero first upward ray active14309

rh14307 uses rh14304 trial(1). Keep &hero->pos in work.position at sp+64 through the camera setup. The first ray shares work.lengthSq with the trig scratch, the second uses rayScratch.secondUpLengthSq at sp+272. Pin first downBits to $2 before vf2 as ro14300 shows the unpinned transfer lost +32c/+330. No added pointer pins. rv14308 confirmed +a8/+4d4 recovered, remaining changed pointer spills paired, 27 calls unchanged, no outside changes. Source reproduced trial14308. 951/1026 (75 differences, 55 more needed), 3864/4104 bytes, 432 frame. 1450 Guber bytes differ in strict check, 399 compiled, zero retained, 18 tables exact, sizes unchanged. No gameplay tests.


## December 28 - ResetHero endpoint stores active14296

spotCH8 adjust(8) via rh14294. Load firstUp and secondUp directly and store both translated endpoints to the same firstTop and secondTop objects passed to CollLine_Fix. Take the address of minesPendingExplode before the virtual call. rv14295 confirmed +538 and +960 now exact, mine pointer at +304, other pointer spills paired correctly, no outside changes, 27 unchanged calls. 949/1026, 77 words different, needs 57 more to reach 98%. 4104 bytes, 432 frame. Source reproduced trial14295. Strict NONMATCH 1451 code bytes, no retained functions or size changes, 18 tables exact, 395/399 accepted. No gameplay test. rh14288 camera at +64 did not help. rh14291 explicit mines at +64 shrank the frame to 416. Keep current pointer local.


## December 28 - ResetHero ray lifetimes after active14227

rh14278 trial(0) scores 948 but leaves work.upLengthSq unused at sp+64, so rejected. rv14279 confirms no direct 64(sp) accesses in retail. rh14280..82 using this space for camera or position keeps 432 bytes but trades the new match for other losses. rh14284 adds sounds at sp+264 but gets only 943. spotCG5 reached 945 by grouping three pointers. resetCE3 trial(18) demonstrates a GP-relative mask load at +1cc via a delay slot, at cost of 16 matches. rh14274..77 split final X argument and varied the downward transfer, no gain at +9e0. No source change.


## December 28 - Gravity sources after active14227

bs14264 probe(1) recovers s3 at +3950 by setting gravityHero last but delays the a0 copy. bs14269 and bs14271 using h in both arms shortens the code two words even with a separate a2 local. bs14270 probe(0) instead uses gravityHero in SLOPESLIDE and h in the later arm, trading one word for one. bs14265 quicksand split depth restores +43fc but loads half too late, explicit f3 in bs14268 ties. angleCF ledge, resetCD native declarations and spotCF controller field pointer all tied or lost. No source change.


## December 28 - First matrix transfer ordering after active14227

RelativeZAngle ap14255 alt(129) (dedup index 66) pins the first row y operand to t0 before x0 and uses wordsMergeLowFree for the next two rows. ao14256 confirms +14c..160 recovered but the later transfers and padZero register suffer, 41 vs 40. ap14258..59 restoring explicit x1/x2 pins and ap14261 reversing pextlw operand constraints tie at best. ao14260 confirms t0 by itself without changing later rows corrects the register but not the transfer order. No further improvements in angleCE, resetCC or spotCE. No promotion.


## December 28 - ResetHero field and call order after active14227

rv14241 confirms the ray top/bottom and one are already at +256/+260/+288. ro14242 (rh14156 #32) restores +264/+268/+272 at cost of virtual dispatch order and sounds in v0 instead of a0. rh14243 and rh14245 including explicit vt, argument registers, volatile reads and sound loop lifetimes cap at 943 vs 947. Pinning sounds alone shortens the loop. rh14247 volatile idle sequence restores +f9c..fa8 but delays frequency constant materialization, and rh14249 explicit float locals still lose 15 or more. resetCB, angleCD and spotCD found no overall improvement. Keep active14227.


## December 28 - Controller address lifetimes after active14227

sv14233 confirmed the seven HI16 sites still account for all 21 differences in GB_GetResurrectionSpot. sp14236 hoisting the controller pointer across ranges moved the first change earlier and lost size or alignment. sp14238 tried 256 home-base index, pointer, team and scaled offset combinations. sp14239 shows #40 moved the shift into the branch delay slot at +bb8, reversing the desired order and swapping v0/v1 for the baseTeam read. No gain from angleCC prologue, resetCA scoring loop or spotCC fallback experiments. Remain at 972/993. No source promotion.


## December 28 - Stack allocation tests after active14227

bs14229 variant 1 shares taperUnit with savedUnit and separates grappleDest from vectorScratch. Recovers +280, +370 and +1770/+1778 but the address-taken destination goes to sp+400 instead of +480, moving probe, animation, glide and impact up 16 bytes. Net loss six masked words. bs14232 splitting WALK displacement from correction instead shrinks the frame to 672. spotCB aggregate initialization moves the +1380 pair to +1388. angleCB and resetBZ found no improvement at +10ac or +2844. No promotion.


## December 28 - Grind state scheduling active14227

DoBehavior bs14224 combined angleCA05 and spotCA4. Read position on each centering path and let vecToGprFree allocate the distance result. Isolated link reproduced trial14225, +3 matching words (4365/4501, 136 differences, needs 46 more). Same 688-byte frame, calls and dispatch. 399 compiled, zero retained, 18 tables exact, strict NONMATCH 1457 bytes. Four functions still below 98%. No gameplay test.


## December 28 - First ray and pointer lifetimes after active14206

rh14211..18 firstAxis pointer restored the s3 accesses +4f0/+4fc and +1c8 call. ro14217 shows the extra setup consumes the +2bc alignment nop, shifting +2b0..2b8. rh14219..21 firstAxis plus early mines pointer restores +c5c, tying 947. No promotion. ro14214 direct endpoint stores recover +538/+960 but exchange +510/+514 and +938/+93c. angleBZ mask load, resetBX grouping and spotBZ spawn tests also found no gain. Keep active14206.


## December 28 - ResetHero team bangle mask active14206

spotBY3 reproduced by rh14204 #0. Keep the single team value and the bits and look register bindings (removing either lost the gain). Trial14205 and the source rebuild agree. rv14205 verified only +564..580 changed, team one reaches both the store and MB_SetMobyTeamTex, and the object pointer is reloaded in the delay slot. All 27 calls unchanged and no outside changes. 947/1026 (+4, 79 different, 59 needed), 3857 matching bytes, 4104 size, 432 frame. 399 compiled, zero retained, 18 exact tables, no slot changes, strict NONMATCH 1473 bytes. No gameplay test. No .extern added.

rh14201 first ray axis pointer trades +2bc alignment nop and team load order for correct s3. rh14209 #0 direct stores plus valid-only pointer recover +4f0/+4fc but net -3. resetBW early counter and angleBY mission tests still limited by two-word D_220C10 loads.


## December 28 - ResetHero mission branch active14197

rh14185 #7 plus rh14188 #39 and rh14190 #2, trial14192 active14193 +16. The paired XOR tests select the override exactly for level 31 and mission 2. The object-list load is in the branch delay slot +5f4, override yaw stored at +64c. MB_SetMobyTeamTex now at retail +57c using start and team 1, the team store executes in the delay slot. All three paths initialize s3 to sp+160 (+584/+630/+6d8) after displacement use, then normalize through it at +918/+924. No other call moved. rh14194 #5 trial14196 active14197 +2 holds the partner in a1. rv14198 verified a1 uninterrupted from +248 to +284 and +670 to +6b0. 943/1026 (83 different, 63 needed), 3837 matching bytes, 4104 size, 432 frame, 27 calls, outside bytes unchanged. Source reproduced both trials, 399 compiled, zero retained, 18 exact tables, no slot changes, strict NONMATCH 1493 bytes. No gameplay test. No .extern added.


## December 28 - ResetHero partner path active14173

rh14166 #47 moved both endpoint assignments after the existing armor helper and used the same push pointer. rh14169 merged duplicate vector loads. rh14170 #0 kept local vector operations after shared forms lost matches. trial14171 and source rebuild agree, 925/1026 (+4, 101 different, 81 needed), 3767 matching bytes, 4104 size, 432 frame, 27 calls unchanged, no outside bytes changed. rv14172 checked s6 is set at +15c and not overwritten before +2c4 or +6ec. Override branch +5f4 lands at +64c, yaw stored in the unconditional branch delay slot on override only. 399 compiled, zero retained, 18 tables exact, no size changes, strict NONMATCH 1563 bytes. No gameplay test.

rh14174 #8 loading MobyInstances before override produces the intended GP delay load and recovers +650 but starts the override a word late because of the earlier absolute lhu. rh14176 changing the armor argument and axis pointer did not fix that. No .extern change. Keep active14173.


## December 28 - ResetHero first snapshot active14155

angleBV03 #16 trial14154 moved dst before idAddr in the first snapshot. rv14154 verified only +4c and +54 changed to retail. Source reproduced the link. 921/1026 words, 3759 bytes, 105 differing words, 85 more needed. 4104 bytes, frame 432, 27 calls, outside bytes unchanged. 399 compiled, zero retained, 18 exact tables, no slot changes, strict NONMATCH 1571 bytes. No gameplay test.

rh14152 grouping sounds, position and camera at +264/+268/+272 shortened the sound loop by two words. rh14156 #32 recovered the exact length with a local s32 *sounds = rayScratch.sounds before the loop. rh14159..62 virtual call setup, separate field and pin tests topped out at 917. Do not pin mines across calls. resetBT and spotBV found no further gains on squares and endpoint stores.


## December 28 - ResetHero final axis active14150

rh14148 #0 trial14149 reproduced. Keep the downward ray in resetDownRay, normalize through axisRef and use work.finalUp for the direct stores and load. Verified s8 = sp+208 and accesses +b5c, +b88, +b94, +b9c, +ba4 all use this axis. First upward length store at +4d4 now uses rayScratch.firstUpLengthSq (+272), still different from retail +32. The two pointers at +256 and +260 are followed by the 16-byte aligned vector at +272. rv14149 confirmed only seven words changed, net +3, calls unchanged (27), frame 432, 4104 bytes and no outside changes. 919/1026 (107 differing, 87 needed), 3751 matching bytes. 399 compiled, zero retained, all 18 tables exact, no slot changes, strict NONMATCH 1579 bytes. No gameplay test. Future reset scan/link templates must start at static inline void resetDownRay instead of resetFinalRay.


## December 28 - DoBehavior walk and teleport after active14115

bv14121 mapped the remaining +2300..3000 differences. bs14122/24 forcing vf3 on stride with direct vadd reduced the frame to 672 or moved stride to +384. bs14126/27 and bs14131 walking speed loads tied or merged two spherical branches and lost two words. bs14132 #6 fixes the turn and strength stores at +2844/+2848 but moves the preceding lwc1 ahead of the 1.f constant. #14 loses an earlier word too. angleBT grapple reuse moved spills, resetBR quicksand and fall speed tied, spotBT inline rail remained two words oversized. Keep active14115. No source change.


## December 28 - Stored trigonometric values after active14115

ap14116 using stored y cosine in RelativeZAngle as in ResetHero tied 40 at best. ap14117 combined the earlier z1 transfer with shared low pack helpers, 42. ap14118 isolated the low1 and low2 alternatives. The pair recovers seven positions but loses eight due to register selection. ap14119 varying y/z reads and f3/f7 assignment and ap14120 varying the placement of hero/zero before the first sine call tied at best. angleBS tested the second rotation. resetBQ final ray aliasing and spotBS attempt initializations tied 916 at best. Keep active14115.


## December 28 - ResetHero rotation and attempts active14115

angleBR07 trial14104 active14105 reads the stored cy via trig.y for z1, fixing the neg.s and lwc1 order in all three rotations (+398, +7c0, +a38). spotBR7 adapted via rh14112 #6, rh14113, trial14114 active14115. The common attempts counter uses s2 on both partner paths and inputRot no longer needs a pin. Direct zero and unpinned forms rh14108/10/11/12 fell short. rv14114 verified same loaded segments as trial14109. Saves at +90/+98/+ac/+b4 and corresponding reloads +cfc/+d28, +c5c, +d7c, +d74 shifted together. +c5c now exact. 916/1026 (110 different, 90 more needed), 3746 matching bytes, frame 432, 4104 bytes, 27 calls unchanged, outside bytes unchanged. 399 compiled, zero retained, 18 exact tables, no size changes, strict NONMATCH 1584 bytes. Gameplay untested. No .extern added.


## December 28 - ResetHero collision pointers active14096

spotBQ6 adapted in rh14093 #12. Direct &CollOutput.ip and &CollOutput.push, remove inputMoby pin. Shared wordsMergeLow variants lose t2, so the nonfinal row1 uses the same individual pextlw as row2. rv14095 checked t2 is zero from +334/+75c to +3d8/+800. Stack saves and corresponding reloads moved together. trial14094 reproduced, 909/1026 (117 differences, 97 needed), 4104 bytes, frame 432, 27 calls unchanged, outside bytes unchanged. 399 compiled, zero retained, 18 exact tables, no size changes, strict NONMATCH 1602 bytes. Gameplay untested.

rh14088 diagnostic found the .extern size placed before first use instead of after the loads gives all four D_220C10 GPREL16 relocations. No directive applied, pending user response. rh14089 temporary diagnostic shortened the body 16 bytes without corresponding pointer lifetimes. rh14092 #3,11,19,27,33,35,41,43,49,51,57,59 put the three anchors +2/+4/+4 words on active14082, recheck on active14096. Avoid keeping pinned s3 pointers across displacement use. Do not change build flags or postprocess assembly.


## December 28 - ResetHero collision rays active14082

spotBP2 first ray reproduced in rh14077 trial14078 active14079. rh14080 #1 applied same change to second ray in trial14081 active14082. Read hero->pMoby->pos.v for rise before the subsequent fall read via origin. Both references still name the same object. Only four lqc2 base registers changed a3 to v0 at +530/+53c and +958/+964. 902/1026 match (124 differences, 104 more required), 4104 bytes, 432 frame, all 27 calls and outside bytes unchanged. rh14073 #1 leaves an unused vector so rejected. rh14084 endpoint store changes tied at best. 399 compiled, zero retained, 18 exact tables, no size changes, strict NONMATCH 1625 bytes. Gameplay not tested.


## December 28 - RelativeZAngle row packing after active14054

av14061 linked comparison has six retail encodings missing from the instruction multiset, 40 unequal offsets. +300..400 is exact. ap14062..65 explicit transfers, operand order and arithmetic permutations tied at best. ap14066 var(0) using wordsMergeLowFree for both low1/low2 recovered order at +14c, +154, +158, +160, +178, +184, +19c but swapped f3/f7 and used a3 for the low components. Masked byte differences 142 to 123 but word differences 40 to 41, rejected. ap14068..70 pins inside and outside helpers failed to improve the word count. resetBM, spotBO and angleBO also tied at best. No source change.


## December 28 - Resurrection address loads after active14054

sv14055 confirmed 21 differences across seven address materializations (+19c, +1f8, +638, +744, +bb8, +bec, +c28). sp14057 varied cursor and settings initialization order and volatile reads, sp14059 varied pick/top and post-loop MB_rand argument registers, sp14060 varied fallback hero aliases and initialization order. All tied at best. angleBN early loads and spotBN loop changes did not improve. Keep active14054 and investigate how the compiler splits the shared high-address pseudo across blocks before further local reordering.


## December 28 - DoBehavior deathSink active14054

resetBK10 #3 trial14052 reproduced. Ordered speed and hero scale reads restore +0x44e8..44f0, sole three changed words. 4362/4501 (139 different, 49 needed), masked 4144, 18004 bytes, frame 688, 222 calls unchanged, 154 dispatch targets exact, outside bytes identical. 399 compiled, zero retained, 18 exact tables, no size changes, strict NONMATCH 1629 bytes. No gameplay test.


## December 28 - DoBehavior offset square active14049

bs14046 #0 trial14047 reproduced from source. Reuse work[0] for offsetSq once taper normalization is complete. Sole linked change at +0x39c restores sqc2 vf1,0(sp). 4359/4501 (142 different, 52 needed), 18004 bytes, frame 688, all 222 calls unchanged, 154 dispatch entries exact and outside bytes unchanged. 399 compiled, zero retained, 18 tables exact, no size changes, strict NONMATCH 1641 bytes. bs14044/45 impact and bubble scheduling tied, bs14050/51 broader scratch reuse regressed. No gameplay test.


## December 28 - Scheduling checks after active14034

bs14036/37/40 pointer references, local s3 pin and clamp temporaries did not improve the 4140 masked baseline. bs14041/42 tested pMoby staging and position store ordering at +22a8..22c0 with the same ceiling. No promotion. spotBL DM_DATA addressing fixed +638 but regressed to 24 differences. resetBJ2-7 and angleBL rotation variants also failed to improve. Keep active14034.


## December 28 - DoBehavior rail active14034

Isolated link reproduced trial14032. DoBehavior 4358/4501 (+11 since active14006), 143 differing words, 18004 bytes, 688-byte frame, 222 calls and 154 dispatch targets checked. active14019 gained four with the v1 length transfer and dz load ordering, active14029 two from path read ordering, active14034 five from returning height in behaviorGrindMotion. Shared transfer variants cost an extra word. Outside bytes unchanged per trial. 399 compiled, zero retained, 18 exact tables, no size changes, strict NONMATCH 1642 bytes. Four below D29. No gameplay test.


## December 28 - DoBehavior spill layout and bounce active14006

bs13993 #88 + bs13995 #3 + spotBH2 via bs14002. Split taper and grapple units, use shared vecSum3Self in grapple, local bounce square and behaviorStoreWork in ledge. trial14003/bv14004..05 verified stack and branch changes, 222 calls unchanged, 154 dispatch targets exact and no outside differences. Animation saved/restored at +420, impact +432, stride +464, glide vz +416. Bounce +3d0c and +3d30 now exact. Grind +1770/+1778 stores reversed, non-likely branch still executes both. Grapple loads unit from +480 into vf3 after squaring. live14006 reproduced, 4347/4501 (+2 words), 17493/18004 (-6 bytes), frame 688. D29 uses whole instruction matches. Strict NONMATCH 1682 code bytes, 18 exact tables, all slots fit, 395/399 passing. No gameplay test.

bs13992 impact load trials, bs13997/99 stride and bs14008 ledge trials did not improve the respective baselines.


## December 28 - DoBehavior attack collision active13986

bs13973 owner and position variants tied. bs13974 got +1 by using vecToGpr for momentum. bs13977 +4 but removed a volatile qualifier, so instead bs13983 #1 uses plain trig storage and *(trig + 1) for cosine. Indexing trig[1] produced a nop at +2298 (bo13982). trial13984 and bv13985 confirmed only +2284/88/8c/98 changed, all to retail. live13986 reproduced 4345/4501 words and 17499/18004 bytes, frame 688, 222 calls and 154 dispatch targets unchanged. Strict NONMATCH 1676 code bytes, 18 exact tables, all sizes exact, 395/399 pass. No gameplay test. Existing zero initialization for momentum.w retained.

ap13987 pointer forms for angle rows and trig tied. ap13989 alternate z0 transfers and Z loads regressed. No angle source changes.


## December 28 - DoBehavior grind correction active13971

resetBD5 and bs13964/65 tried vecOneFree and vecOne with both square helpers. Free unit commoning shifts code, ordered helper ties baseline. bs13968 #0 uses one D28 vmaxw via VU0_OP and vecSquareFree. trial13969, bv13970 show five changed words at +20ac..20cc, net +2, verified 222 calls, 154 dispatch entries, outside bytes and 688 frame. live13971 reproduced, 4341/4501 words, 17483/18004 bytes. Strict NONMATCH 1692 code bytes, all 18 tables exact, 399 compiled and 395 pass. No gameplay test.

bs13959 sharing stride with grapple moved it to 400 and disrupted teleport. bs13961 #2 separate grapple destination and behaviorStoreWork for step gained +3c60 but lost probe +3bd0 and +3bf0. Need an actual intermediate allocated after the ledge probe to keep that at 400.


## December 28 - DoBehavior walking displacement active13952

resetBC5 #1 via bs13949 moves correction to function scope. WALK_TO_POS now keeps it across FastArcTan without manually storing and reloading vectorScratch. vecLowFloat on dx. trial13950 and bv13951 verified only +2698 and +26b8 changed from 96(sp) to 528(sp), both exact. live13952 reproduced, 4339/4501 words, 17475/18004 bytes, 688 frame, all 222 call sites and 154 dispatch targets retained. Strict NONMATCH 1700 bytes, 18 exact tables and no size changes. 395/399 pass, no gameplay tests.

bs13942/46 walk speed and strength volatile ordering tied or lost. spotBC3 +39c leaves work[1] unused so did not promote. bs13948 reducing to one vec4 shifts the frame or removes two words. bs13954..56 sharing water scratch with len, speedSq or GET_HIT_UNDER lost matches.


## December 28 - DoBehavior camera height active13936

bs13933 #0 uses per-path heightScale reads in ledge and glide. The explicit descending flag and u8 test now recover +43ac without expanding the slot because GCC merges the load at +43c4. trial13934, bv13935 and live13936 verified nine exact corrections only at +3a94 and +43ac..43c8, 222 call sites unchanged and all 154 dispatch targets exact. 4337/4501 words and 17471/18004 bytes, frame 688. Strict NONMATCH 1704 code bytes, 18 tables exact, all sizes unchanged. 395/399 pass. No gameplay tests.

bs13938 quicksand motion, bs13939 sink gravity assignment order and ap13928..30 angle tilt and final multiplications tied at best. Next inspect earlier DoBehavior branches for similar shared expressions.


## December 28 - RelativeZAngle tilt stores active13922

angleAZby8 block isolated in ap13920. trial13921 swapped the order in +458..468 without changing instruction counts. Both stores now match, +458 and +45c load/subtract reversed. Three calls exact, all other linked bytes unchanged. live13922 reproduced, 376/416 words. ap13926 tried 480 shared load, scheduling and register variants with no further gain. Strict NONMATCH 1735 bytes, 399 compiled, 395 pass, all sizes and 18 tables exact. No gameplay test.

ResetHero rh13910/12 shared push, rh13914/17 secondUp binding and rotation reload, rh13919 team argument reuse and rh13924 post-helper pointer lifetime did not beat 898. ro13915/16 showed an extra loop alignment nop, ro13923 visible offset shifts despite 4104 size. resetAY9 DoBehavior vector regrouping gained three bytes but lost one word, rejected.


## December 28 - ResetHero collision and camera active13908

rh13898 #123 via rh13899 orders the flags and low vector before the high store, then reads top, bottom and moby into locals. trial13900 and rv13901 recovered six words and verified the four relocated spills. active13902 reproduced. resetAW3 introduced camera and position locals for FPSCam_Init. trial13906 and rv13907 verified four stack stores and five corresponding reads, recovering +c5c without changing the differing byte count. live13908 reproduced. Both changes kept the 432 frame, 4104 slot, all 27 calls and all other linked bytes unchanged. 898/1026 words, 3701/4104 bytes. Strict NONMATCH 1737 code bytes, all 18 tables exact, all slots fit, 395/399 passing. No gameplay test.

rh13903 two earlier ray argument variants and rh13905 refs expansion gained nothing beyond resetAW3. angleAV isolated compiler tests showed the assembler selected GPREL16 for a delay-slot read but HI16/LO16 for ordinary D_220C10 loads despite the same declaration. No toolchain change.


## December 28 - ResetHero final ray pointers active13889

resetAU7 and formatted rh13886 #0 grouped top/bottom references. trial13887, rv13888 and live13889 confirm 891/1026 words (+8), 3677/4104 bytes, all 27 calls unchanged, 432 frame and unchanged bytes outside. Both pointers stored/reloaded at 256 and 260, unit vector at 288. Strict NONMATCH 1761 code bytes, 18 exact tables, all sizes exact. 395/399 pass D29. No gameplay test.

rh13890/91 putting the final axis at 208 and extending refs to include sound/position/camera pointers shrank frame to 416. trial13880 loop-local save alias lost a linked word despite masked +1. trial13876 RelativeZAngle fastZeroOrdered gained one word but substituted addiu for retail move, rejected. restore13881 reproduced active13870 before new work.


## December 28 - ResetHero collision pass active13870

resetAR6 restored the second zero vector store to sp+48. resetAR8 used vf2 for fall and vecStore for secondTop. resetAS5 scoped collision to the spawn loop. Cleaned rh13867 reproduced AS5 exactly in trial13868. rv13869 verified the only call that moved (+968 to +970) now matches retail, 27 calls same targets, frame 432, unchanged bytes outside. CollOutput (0x239740) + 0x30 = CollOutputPush (0x239770), verified both linked paths. vec4 reference versions exceeded the slot. rh13861/62/64 origin and top variants tied at best. live13870 reproduced trial, 883/1026 words (+18), 3670/4104 bytes. Strict NONMATCH 1768 bytes, 399 compiled, 395 pass, all 18 tables exact, no size changes. No gameplay test.

RelativeZAngle ap13851 and ap13853 tried matrix transfer and prologue variants. No gains. ap13852 confirms changing low0 alters padZero allocation and costs two earlier words.


## December 28 - DoBehavior ledge store active13849

spotAQ6 #9 reproduced via sp13846, trial13847 and bv13848. Hoisting taperLengthSq to the shared function scope and storing the ledge squared length after vecCopy recovered sqc2 vf1,80(sp) at +3ba8 with the existing helpers. Only that word changed in linked code. All 222 calls and 154 dispatch entries unchanged, frame 688. active13849 reproduced trial13847. 4328/4501 words, 17440/18004 bytes. Strict NONMATCH 1832 code bytes, 18 exact tables, no size changes. 395/399 pass D29. No gameplay test.

sp13836/38 matrix constraints and pins, sp13840 home base offsets and sp13841 random spawn iteration tied at best. angleAQ DM_DATA scheduling tied. resetAP extra squared length store overflowed by 8 bytes. resetAQ final RelativeZAngle four differences tied.


## December 28 - Spawn and behavior checks after active13789

No promotion. sp13831 freeing zeroZ gains the +19c pair but loses more at +298 and +9b4. sp13833 tested 256 matrix register and transfer variants. sp13834 tested 128 roster and candidate read variants. Best 21 differences, need 19 or fewer. sv13832 confirms all 21 linked differences. bs13827 grapple unit changes on bs13792 #88 peaked at 4108 masked against 4109 baseline. bs13829 teleport collision argument and lift transfers failed to improve it. Keep the initialized velocity at +1094.


## December 28 - Rotation and reset tests after active13789

Kept active13789. av13796 reconfirmed 41 differences. ap13821 #3 (see ap13823) moves z1 extraction before cz with an explicit float bit transfer. It fixes +d4/d8/dc but loses +e8 and +108/10c/114. ap13824/25 tested 768 followups with ordering, lifetime and row pins, best 42. ap13818 reversed pextlw operand numbering, tied only. The old seven.cpp relies on grouped asm and scalar FP asm, outside D28.

rv13806 mapped ResetHero stack slots. rh13808 #0 groups upAxis, top and bot at +208/224/240 matching retail but moves hero into s8 and shifts both collision sequences two words. ro13809 shows the address calculation in the branch delay slot instead of the prologue. rh13813 forcing hero to s1 increased size by 16 bytes. rh13811 #2 kept prologue but put the two ray arguments 16 bytes too low. rh13805/15/17 tested idle stores, InitGadgetBox dispatch and ray argument order. None beat 867 masked matches. No tracked source changes or new link.

## December 28 - DoBehavior grind and grapple locals active13789

DoBehavior 4327/4501 (174 differences, 84 more matches needed for 98%). angleAM10 recovered the grindUnit delay slot by sharing savedUnit across disjoint states. bs13785 #6 / bs13786 made grapple use vectorScratch for the target, moved ledgeUnit to a separate live vector and used a volatile length store. bv13788 verified seven net gains. Current slots +96 grapple target, +400 ledge probe, +416 step length, +432 bounce length, +448 glide, +452 animation save/restore, +464 impact, +480 stride, +496 ledge unit, +512 shared unit. Frame 688, 18004 bytes, all 222 calls and 154 dispatch entries preserved. Source reproduced trial13787, strict NONMATCH 1835 code bytes, no table or size differences. 395/399 accepted, no gameplay test.

bs13792 #88 gets the desired 420/432/464 animation, impact and stride offsets by replacing both length stores with behaviorStoreWork and splitting taperUnit and grappleUnit. It loses one net word because grindUnit moves before the branch again and the grapple unit loads late at +3438 into vf3. bo13793 shows the exact losses. Pinning vf5 via explicit vmaddz spills into s0 instead, shrinking the frame. bs13795 extracting grapple destination Z via union or vector cast causes early stack allocation. bs13790 WALK displacement variants introduce extra vector copies or move the FastArcTan delay slot. Next try other independent sequences or improving the grapple unit load on bs13792 #88.

## December 28 - DoBehavior stack allocation active13774

DoBehavior 4320/4501, 181 different, 91 additional matching words needed. bs13730 #129 combined behaviorStoreWork at +3c60 (sp+64) and resetAL5 split vector sum with a taper unit saved across calls. bs13747 #7 moved impact, stride and stepUnit declarations to outer scope, shifting the taper unit to +512. bs13769 #15 shares savedUnit across taper, grapple and ledge and separates grindUnit at sp+496. Helpers alone in bs13766 lost the vf4 and vf5 register schedule at +204c and +3440. Two local vmaddz pins replace the prior local lqc2 and sqc2. Do not use bs13754 #3, which read the wrong variable. bv13771 confirmed all grind unit references use the same stored value. Animation save and restore now +452. 688-byte frame, 18004 bytes, 222 calls, 154 dispatch entries preserved. Renaming vectorScratch reproduced trial13770 in live13774. 395/399 accepted, 1848 code bytes different, all 18 tables exact, no size changes or retained entries. No gameplay test.

Next opportunity: get the +1770 scratch store and +1774 branch back before grindUnit store in the delay slot. bs13768 did not do so. bo13738 showed outer declaration ordering controls spill locations. Need remove 32 further bytes of early allocations and replace with genuine late spills to put animation at +420. Retail uses +432 impact, +448 momentum, +464 stride, +480 grapple target, +496 blank, +512 common unit, +528 walk and grind delta. Keep the existing deterministic momentum initialization unless evidence supports another value.

## December 28 - Register and stack tests after active13687

No candidate promoted. sv13690 reconfirmed GB_GetResurrectionSpot's 21 differences. sp13691 homeBaseIndex sentinel forms and sp13693 ranking cursor changes tied at best. sp13694 using volatile DM_DATA makes the first lui use v0 at +638 but folds the address into lw and produces 24 differences. resetAK, angleAK, spotAK did not improve on 21.

DoBehavior bo13713 confirms s32 descending = 1 followed by if (!(current < previous)) descending = 0 and testing (u8)descending restores +43ac andi. This needs the shared block at +43c4 to start with the speed adjuster load before multiplying, otherwise the assembler inserts a nop and displaces following code. bs13715/16 did not fix that. bo13706 vecLoad(impact) orders +cfc/d00 correctly but allocates impact at 192 early. bs13708 mix(7) shares impact with ones and gives grapple a distinct unit, still two down. bs13718/20 binding vf3 for stride pulls the vector into s1 across calls or changes stack layout. Favor addressing stack locals before isolated scratch access swaps. No new gameplay or link result.

## December 28 - Transitions passes D29 active13687

6479/6611 linked words (98.003%, 132 differences). Stop here on Transitions. resetAJ9 + ts13684 #11 coordinate vf5 and vf1 for the rotated direction square and use vf5 for the step length unit. vecSquare and vecSquareNew failed the register schedule. tv13686 verified the ten changes only affect vector allocation/scheduling at +4b84..4d30. All 393 calls, 154 dispatch entries, 592-byte frame and 26444-byte slot preserved. Source reproduced trial13685. 395/399 accepted, 1854 differing code bytes, no size or table differences, no gameplay test. Remaining GB_GetResurrectionSpot, RelativeZAngle, ResetHero and DoBehavior.

## December 28 - Respawn register allocation active13666

spotAI5 / ts13660 #0 gained one linked word (6476/6611, 135 differences, three matches short). tv13662 and tv13667 verified both stores, the ten-player bound before the next read, all 393 calls and 154 dispatch entries. Tracked files reproduced trial13661, all 18 tables unchanged and sizes fit. 394/399 accepted, 1864 differing code bytes. No gameplay test. ts13653 quicksand, ts13656 CoreIdle and epilogue, ts13659 grind jump, ts13664/65 player pointer and flags changes did not improve this result.

## December 28 - Grind fall check active13652

resetAH4 and tv13651 verified the actor and state argument bindings and volatile closest point read. Transitions now 6475/6611 (136 differences, four more matches needed). All 393 calls and 154 dispatch targets preserved. Tracked source reproduced trial13650 in isolated link. 394/399 accepted, 1864 differing code bytes, zero table differences or size failures. No gameplay test. angleAH and spotAH found no gains at +3944 and +2338.

## December 28 - Bounded player iteration and landing check active13637

Transitions 6471/6611, eight more words needed. ts13629 #5 reads g_Hero[0] first and advances a pointer starting at g_Hero[1] only while players remain. tv13631 verified the loop count decrements once on every branch, and branches to the epilogue before loading beyond g_Hero[9]. Removing the waiting pin also improved the recovery loop setup. Net +6. sp13633 tried the same pattern in GB_GetResurrectionSpot, but its best bounded form had 44 differences instead of 21.

ts13634 #0 and lt13635 used transitionMaxZ locally to allow the health comparison before the vector clamps. tv13636 verified exactly +4 words from +0x4808 to +0x4814. All 393 calls and 154 dispatch entries unchanged. audit13643: 394/399 accepted, no retained entries, 1879 differing code bytes, no size or table changes. No gameplay test.

## December 28 - Ramp jump origin active13619

Transitions 6461/6611. ts13616 #8 uses the existing MMI_OP por pattern to zero the origin before wordsJoinLow. Native zero and pinned base tests reversed the pair. tv13618 verified only +0x37c0 and +0x37c4 moved, with identical 393 calls and 154 table entries. Other grind tests ts13612, ts13614, ts13621/22 and ts13624 tied or lost, including explicit argument ordering for the virtual call and PredictLand.

audit13625: 394/399 accepted, 1907 different code bytes, 18 exact tables and no size changes. No gameplay tests.

## December 28 - Ledge offsets active13608

Transitions 6459/6611, 152 differences, needs 20 more matched words. active13595 fixed four trig stores via spotAE5. active13602 fixed the two pairs of pcpyld and actor moves using spotAE9 with cosine and sx pins removed (ts13599 #6). ts13603 #0 applied the same ordering before GetIdealThrustFromPad. tv13601 and tv13606 verified the three exact ledge sequences, all 393 calls and 154 dispatch entries. active13608 combined the ordered vadd.xy into addTransitionOffsetOrdered and reproduced trial13605. Using the ordered version at the unrelated grind probe lost two words in ts13604.

audit13609: 394/399 accepted. 1913 code bytes differ, no size changes, no retained functions, all 18 tables exact. No gameplay tests.

## December 28 - Relative angle intermediates active13583

RelativeZAngle 375/416 (41 differences). ap13568 derived from resetAD3 #24 uses rotatedX and rotatedY locals. la13569 found a swap at +0x460 and +0x46c with identical instruction multiset and three unchanged calls. ap13581 #4 uses native assignments for the yaw transfer and last rotation row. la13582 found no changed words or outside loads. Frame and 1664-byte size unchanged. ap13573 through ap13580 tested entry setup, first matrix and yaw alternatives. The earlier z1 conversion repaired three words but displaced four others. No gameplay tests.

audit13584 confirms 394/399 accepted, 1945 differing code bytes, all 18 tables exact, all sizes preserved. Words needed are 2 for GB_GetResurrectionSpot, 30 for Transitions, 33 for RelativeZAngle, 95 for DoBehavior and 141 for ResetHero.

## December 28 - Rail, drowning and gravity active13564

DoBehavior 4316/4501, now needs 95 words. bs13546 +3 rail-height test, bs13553 +2 drowning and +1 wrench gravity pointer. bv13555 and bv13556 verified speed at sp+112 and unit at sp+96, set before later reads. The gravity base is a0 copied from s3 before use. bs13559 removed the duration pin for 11 more matching bytes at unchanged word count. All 222 calls and dispatch targets, 688-byte frame and outside loads unchanged. bs13563 shifting the switchTime update gave no extra words.

394/399 accepted, 1948 different code bytes and no size or table changes. No gameplay tests.

## December 28 - Final collision ray active13538

ResetHero gained three linked words (865/1026) using rh13534 #2 based on spotAB9. Restored the second zero-axis store at +0xba0, moved the final position additions into the caller and used the existing work.downLengthSq as fallback scratch. rv13536/37 checked sp+256, both ray endpoints, zero and valid paths, early argument spills, and all 27 unchanged calls. 4104 bytes, 432-byte frame. rh13539 tied at best. rh13540 moving the final axis into work shrank the frame to 416. Avoid the apparent gain from reusing work.lengthSq if that leaves fields unused.

GLOBAL_VARIABLES.csv lists prototype bangleMask, retail lit.data.s owns the word 0x1002 at 0x220c10. rh13525 confirmed 2- and 4-byte external aliases still generate absolute relocations. Do not duplicate the data. audit13541 shows 394/399 pass, 1973 code bytes different, no retained assembly or size changes, all 18 tables exact. No gameplay tests.

## December 28 - Resurrection register audit active13511

GB_GetResurrectionSpot sp13507 individually removed 78 integer register pins. Only the other player pointer could lose its pin with identical instructions. Applied that simplification. link13510 compared every loaded segment with active13498 and live13511 reproduced it. Still 972/993. rtl13504 confirmed the compiler reload pass splits out the high half of g_GameControllerData, independent of the C++ pointer. The last block uses v1 instead of t0, which also affects scheduling of the loop setup. Tests of the other six high halves by angleAA, resetAA and spotAA found no gain.

Transitions probeLedge ts13513 through ts13521 tried changing the order of stores, multiplies, rotation argument and packed vector setup. Direct scratch access avoids an additional address calculation, but earlier stores displace the multiply. No ledge edits promoted. Same report as active13498.

## December 28 - Entry snapshots active13498

Transitions 6449/6611, needs 30 more words. ts13494 loads subState before animSeqId using the retail argument registers as local pins. tv13496 checked that only four instructions at +0x50 through +0x60 changed, with both snapshots saved at sp+380 and sp+384. All calls, tables, frame and size preserved. ts13497, ts13500 and ts13501 tested fewer pins, narrower types and volatile stack snapshots without further gain. ts13488/90/91/93 tested landing health, stuck recovery vector lengths and idle setup without improvement.

Linked audit 1976 differing code bytes and no table or size differences. No gameplay tests.

## December 28 - Ledge and grind fall active13485

Transitions gained 13 linked words. ts13472 put the ledge actor in a0 with vecFromBitsFree (+3). ts13477 used a volatile vtable load at the grind fall check, slot 15 with arguments 6,1,0,1 and normal timer stores (+8). tv13479 checked slot and timer values. ts13482 moved the existing qmtc2 transfer out of vecFromBitsV0Free to order it before the timer (+2). Shared helpers lost matches. tv13484 found only the timer and vaddx.z swapped. All 393 call positions and encoded targets match retail, 154 dispatch entries exact. No runtime tests.

audit13486 on active13485 gives 394/399 accepted. 1979 differing code bytes, zero retained, 18 exact tables, all sizes unchanged. Additional matching words needed are 2 GB_GetResurrectionSpot, 31 Transitions, 34 RelativeZAngle, 101 DoBehavior and 144 ResetHero. sp13464 and sp13466 bounded the extra g_Hero read in scratch but lost 21 or more words. No change to that loop.

## December 28 - Bounded respawn and yaw active13461

Transitions 6435/6611, 176 differences, needs 44 more. ts13448 made the yaw transfer ordered and kept the pitch sign conversion native. ts13458 supersedes ts13452. The respawn loop tests the previous remaining count, decrements in the delay slot and reads only the next valid player. mf_deathsInMission uses retail high-address load and GP store to the same 0x21f1a4. FadeToBlack now at retail +0x1628. tv13460 verified all 393 call targets and 154 dispatch entries. Only the indirect call near +0x3f00 remains one word early. 2018 Guber code bytes differ, 18 exact tables, all original sizes. No gameplay tests.

GB_GetResurrectionSpot still 972/993 after sp13444 and sp13445. Its separate fallback loop retains the retail discarded read beyond g_Hero[9]. Bounded variants tested by reset_recheck lost at least 21 additional words.

## December 28 - Resurrection point fallback active13440

GB_GetResurrectionSpot now 972/993 after reading Cuboids before deathMatchGameData at afterSelect (resetU5, link13439). Only +0xc2c through +0xc38 changed. Same 16 calls, same 3972 bytes and identical linked bytes outside the function. 320 setup variants in sp13441 tied at best. Still needs two matching words. 2041 Guber code bytes differ, tables exact and all sizes unchanged.

## December 28 - Grind rotation, ledge, grapple and particles active13437

Private linked checks active13410/13416/13429/13433/13437. DoBehavior gained 8 words from the ledge unit copy, grapple target and particle velocity setup (bs13407/13430/13434). Transitions gained 32 from wind and grind rotation (ts13413/13426). Shared wordsMergeLowNew handles the two offset halves. Replacing the three row pextlw operations separately lost one word each and replacing all shifted the function. wordsJoinLow also lost matches. Compared the changed instructions, calls and dispatch entries against prior links. No gameplay tests.

399 compiled, no retained functions, 18 exact tables, 2049 differing code bytes. 388 exact plus six accepted. Below 98% are GB_GetResurrectionSpot 970/993, RelativeZAngle 374/416, ResetHero 862/1026, DoBehavior 4310/4501 and Transitions 6428/6611. Claude owns game root.

## December 28 - Gadget snapshot and grind height active13398

ResetHero active13394 via rh13391 uses the same ID address stride as the second snapshot. rv13393 verified six loads and stores at stride 80 and 4, 27 calls unchanged, +5 words to 862/1026. Transitions active13398 via ts13395 trial(2) gained one word from heightBits and unordered roll extraction. tv13397 changes confined to +33b8..33e8, 393 calls and 154 table entries preserved. ts13399 and ts13401 split offset packing tied at best. Strict NONMATCH 2184 code bytes, no size changes, 18 exact tables, 399 compiled, 394 passing. No gameplay tests.

## December 28 - Grind row packing active13383

Transitions 6395/6611 exact words, 84 more needed. ts13375 active13378 gained 32 via explicit row products and upper lanes. tv13377 verified all three packed rows and ACC operations, no changes outside +33c4..34fc. ts13379 trial(41) active13383 gained three more via wordsJoinLow, vf5 and later row store. tv13382 only ten instructions reordered or reassigned, all 393 calls and 154 table entries preserved. Source reproduced both trials, strict NONMATCH 2199 code bytes, no size changes, all 18 tables exact. 394/399 pass. No gameplay tests. Next focus on +3374..3444 timing of the first two rotation inputs.

## December 28 - Grind rotation and reset trig active13358

active13354 ts13350 final(6) gained 12 words. Earlier ts13336 trial(9) unsafe f0 reuse, rejected. tv13352 checked pitch products before yaw, three row packs, vmulax/vmadday/vmaddaz and collision args, 393 calls unchanged and all 154 targets exact. Removing transitionXYZ kept identical loaded bytes. active13358 resetP9 uses vecLowFloat and trig.x in HeroResetRotation.inl, rv13356 verified three independent reorderings and matching pointer spill reads with 27 calls intact. Use rotation13355.inl for future live ResetHero verifications. 2321 differing code bytes, zero retained, 399 fit, 18 exact tables, 394 passing. No gameplay tests.

## December 28 - Scratch vectors and jump bounce active13329

Transitions active13325 ts13322 comb(3) combines scratch into three vectors and pins rollBits. tv13324 verified 6348/6611 and preserved all calls/dispatch. DoBehavior active13329 bs13326 probe(0) orders actualFromBehavior.z and acceleration reads without a rate pin. bv13328 verified only +3e08..3e20 and unchanged 222 calls, 4302/4501. Source reproduced both. Strict NONMATCH 2352 code bytes, zero retained, 399 fit, all 18 tables exact, 394 pass. No gameplay tests. ts13330 aliases grind angles and trig to scratch but loses 32 frame bytes. ts13331 trial(50) uses scratch[5] and three retail row stores restoring 592 frame. ts13333 trial(33) within one masked word of current. Next tune pitch timing +3404 before committing to expanded matrix.

## December 28 - Fall and grind branches, second ray active13316

Transitions active13299/13306 gained 12 words by replacing two boolean temporaries and jumps with direct state transitions. tv13298/13305 checked death and grind arguments and shared tails, 393 calls maintained, 154 targets exact. ResetHero active13316 +1 word using unpinned second rise/fall vectors and topArg. rv13314 differs from pinned trial13310 in vector allocation as expected after inspection, rv13315 validated both endpoints and 27 calls. Earlier exact-position ray call at +970 in rh13294 overflows by 8 bytes, rejected. Strict NONMATCH 2363 code bytes, no size changes, all 18 tables exact, 399 compiled and 394 passing D29. No gameplay tests.

## December 28 - Grind thresholds and first spawn ray active13286

DoBehavior active13270 +3 from angleL03, bs13267 all three pins needed, unchanged 222 calls and dispatch. ResetHero active13278/13282 +9 from spotL5/10. rh13274 removed unneeded rise and pointer pins, rv13276/77 checked 27 calls and both path arguments. First ray joins directly at +968. rv13281 only three words changed linking the rise store through topArg. Transitions active13286 resetL6 +1, tv13285 confirmed +3eec and +3ef0 reordered, all calls unchanged. RelativeZAngle ap13262/65 matrix transfer pins lost words. All links reproduced, 399 compiled, no size changes, strict NONMATCH 2408 code bytes, all 18 tables exact. 394 pass. No gameplay tests.

## December 28 - Local respawn checks active13260

Transitions 6331/6611. resetK5 trial(66) reproduced by ts13256, tv13258/59 verified +119c and +1408 return via +6710 retaining the s0 restoration and passing s3 in a0 to both slot queries. Only six instructions changed. Calls unchanged, 154 dispatch entries correct. Source reproduced link, 2455 differing code bytes, all 18 tables exact, no size changes, 394 pass. ResetHero rh13250 explicit pointers restored frame but lost matches. rh13253/55 reusing first square location and adding the final zero vector store tied at best. No gameplay tests.

## December 28 - Jump unit, charge impact and grapple active13246

active13235 Transitions resetJ6 via ts13231 clean(0) uses vf6 unit in vectorScratch and consumes it after the length comparison. Shared helper variant lost two words. +5450 store at sp+96 vs retail +448. 6329/6611, 393 calls unchanged. active13246 DoBehavior angleI10 separates charge impact and shares ones for grapple. bs13237/45 helper trials lost words or exceeded slot. bv13240/44 confirmed animation saved/restored at +484, impact +496, grapple unit +112, 222 calls unchanged and all 154 targets correct. Three SolveQuad accesses recovered, one charge word lost, net +2 words despite four fewer matching bytes, 4297/4501. Strict NONMATCH 2457 code bytes, 18 tables exact, all sizes exact, 394 pass. No gameplay tests. sp13220 tied. rtl13221path GCC dumps confirm reg 910 high controller pseudo rematerialized during reload in seven locations.

## December 28 - Charge distance active13216

DoBehavior 4295/4501. bs13214 trial(8) via vecFromBits(distance) linked identically to angleH14, no new local asm. bv13213 verified only +cf8/+cfc swapped, all 222 calls and 154 table entries preserved. 7.f loaded after actual stored, before motion reload. bs13217 replacing preceding 3.f transfer with shared helpers lost 11+ words. sp13211 settings/controller variants tied at best. Strict NONMATCH 2459 code bytes, zero table bytes, no size changes. 394/399 pass, no gameplay test.

## December 28 - Collision prediction and home node active13209

DoBehavior active13204 and active13209 from angleH03/06. +c30 now jumps to the 3.f load rather than executing it in the delay slot. +cbc/+cc0 origin load and vector multiply match. 4294/4501, 222 calls unchanged, 154 targets exact. GB_GetResurrectionSpot active13206 from spotG16_71 orders team and base reads at +bf8/+bfc. Only these two instructions changed. 970/993, needs four more, 16 calls identical. Source reproduced all three links. Strict NONMATCH 2466 code bytes, 399 compiled, zero retained, no size changes, all 18 tables exact, 394 pass. rh13198 trial(0) corrects a square store but leaves unused scratch, rejected pending legitimate layout. No gameplay tests.

## December 28 - ResetHero relocation diagnosis

rv13187 confirms all 27 calls in sequence, with five displaced. rh13189..93: varying the armor mask declaration, section or symbol spelling leaves HI16/LO16. In the same object g_gameType has GPREL16 at +c8c/+ca0/+cac in branch delay slots under nomacro, HI16/LO16 elsewhere. Look for natural delay-slot scheduling opportunities. rh13194 alternate second mask reads and partner pointers lost at least three masked matches. rh13196 first snapshot counter and pointer forms tied at best. No source candidate promoted. active13185 remains current.

## December 28 - Transitions timer stores active13185

Kept noLedge write ordered with noInput. Only three independent halfword stores changed order at +0x3f0c. 6326/6611 exact words, frame and calls preserved. Rebuilt from source, 2487 differing code bytes, zero table or slot changes. Trial13186 also ordering noGrind lost two words, rejected. RelativeZAngle ap13182 y0 and transfer combinations tied at best.

## December 28 - Transitions grind and ledge active13180

active13175 grind landing +3, active13180 probeLedge actor argument in $4 +4. Only independent instructions reordered in the two ledge probes. 6324/6611 exact words, 393 calls in order, 154 table entries correct. Isolated linked check 399 compiled, zero retained, 2490 differing code bytes, all 18 tables exact, no size changes. 394 meet D29. No gameplay test.

## December 28 - Walk targets and tilt matrix active13155

active13149 and active13155 use resetE9/E16. Separated each limit assignment from its distance comparison and loaded the destination first. tv13148 and tv13154 confirmed 14 exact corrections only, 6317/6611 and 25538/26444, 393 calls unchanged and 154 exact targets. active13152 spotE10 split prodX and relaxed the x0 transfer. Only +488/+48c changed, 374/416, three exact calls. rh13143 confirmed HI16/LO16 for all four D_220C10 reads despite .extern size 2. rh13146 and rh13156 animation and camera locals tied or lost. angleE rail pointer simplification overflowed the slot. audit13157 confirms 394/399 pass, all fit, no retained entries, strict NONMATCH 2510 code bytes and 18 exact tables. No gameplay test.

## December 28 - Teleport, swim and stuck checks active13136

active13129 uses angleD11 and D15 with bs13126 clean(2). Restored the retail floating-point teleport comparison, removed all scale pins and two volatile stores, and split the swim rate transfer. Shared qRsqrt introduced a nop. Verified 4290/4501, 17340/18004, 222 unchanged calls and 154 exact targets. active13136 resetD16 uses explicit nonzero and zero step assignments, with zeroAxis, zero and one now at sp+400,416,432. Verified matching reloads and that the axis W lane is overwritten before use. 6303/6611 words and 25490/26444 bytes, 393 calls unchanged and 154 exact targets. Strict NONMATCH 2566 code bytes, 399 fit, zero retained, all 18 tables exact. sp13113..20 and spotD aliases, ranking initialization, fallback and team loads tied or lost. No gameplay test.

## December 28 - Jump bounce, grind and spawn roster active13111

active13085 gained 14 Transitions words via named thresholds, separate unit vectors and a single-line store/sqrt pair after the helpers added a nop. active13096 moved the actual speed unit into its branch and removed a pin (+5). active13106 used resetC15 clean(3) for grind collision (+4), with ordinary mask and ignore locals. The accAddW helper variant gained only two. tv13102 and tv13105 checked the linked argument registers, vector use and unchanged outside loads. 6297/6611 words, 25470/26444 bytes, 393 calls unchanged, all 154 targets exact. angleC teleport probes tied or lost. active13111 uses spotC18 with the dBits pin removed. Both g_Hero accesses use 0x3367b8, cuboids and controller loads preserved. 16 calls unchanged. Gains one D29 word (968/993, six short) but loses 11 linked matching bytes from scheduling at +c2c. Strict NONMATCH 2654 code bytes. 399 fit, zero retained, 18 exact tables. No gameplay test.

## December 28 - Resurrection matrix active13074

spotB27 from the parallel matrix review moved vecOne before ay, separated bx, released two volatile stores and used individual pextlw operations where the shared templates lost the schedule. Linked trial13073 changed only +918 and +91c, retained all 16 calls and exact table. Working source reproduced 967/993 in 3972 bytes, seven more needed for 98%. All 399 fit, no retained entries, strict NONMATCH 2722 code bytes and 18 exact tables. No gameplay test.

## December 28 - Charge, grapple and ledge active13067

active13045 fixed 11 Transitions words at +2580..25c8 by splitting units and keeping the two single VU operations on one line. Shared helpers added an extra debug label and nop. 6274/6611, 393 calls unchanged, 154 exact entries. resetB guard trials tied or lost. Rejected the +17 alternative requiring an out-of-array read or changing the external roster declaration. active13050 used angleB11 to regain the grapple scratch store and direction copy (+3). active13067 restored float 0.2f on ledge, used the same single-line scheduling for sqc2/vrsqrt and moved the grapple unit to its own local (+9). Checked paired loads at 384, 400 and 416(sp), all 222 calls and 154 targets. Retail side-length scratch store still absent at +3ba8. 4270/4501, 688 frame. audit13068 reports 394/399 passing D29, all 399 fit, no retained bodies, 2730 code bytes differ, 18 tables exact. No gameplay test.

## December 28 - Four-worker checks after active13033

spotA4 and spotA6 tested 176 controller aliases, spawn routing and lifetime variants. Same-size ties kept the wrong high registers. angleA1..8 yaw packing, matrix-row transfers and rotation scheduling tied or lost. resetA gadget, idle animation, first ray and owner call tests did not beat baseline. ts13035 split the two charge-contact unit vectors, lost 19 words at best. No promotions. The three other agents used active12979. active13033 differs only at the two Transitions camera checks.

## December 28 - Transitions walk camera active13033

Troy reaffirmed the 98% rule. Leave Swing at 7/764 differences. bs13013..15 DoBehavior unit scratch changes tied or lost. ts13030 index 3 named the 2.5f threshold and stored magnitude after extracting distance. Linked trial13031 fixed +0xac0..ac8 and +0xca4..cac only. 393 calls unchanged, 154 exact dispatch entries, 592 frame. Working rebuild reproduced 6263/6611 words and 25357/26444 bytes. 399 fit, zero retained, 2805 differing code bytes, all 18 tables exact. No gameplay test.

## December 28 - Ledge assembly and bounce frame, active12979 retained

The raw compiler assembly in dump13005 emits vmaddz, sqc2 and vrsqrt without explicit nops, whereas the assembled object has two nops after sqc2. Moving the store earlier in bs13006 did not recover the extra word. bs13008 index 10 collects the bounce length via work[0] before qWaitScale3 and gains two local matches, but the frame shrinks to 672. Changing scope of other real vector locals and volatile stores in bs13009..10 did not recover 688. No promotion.

## December 28 - Ledge traversal and gravity probes, active12979 retained

bs12990 index 0 reproduces the retail 0.2f transfer at +0x3b70 through +0x3b8c by assigning float distance before vecOne and transferring it after. The work[2] reference restores the branch delay store but leaves two nops before vrsqrt instead of one and grows the frame to 736. bs12992 and bs12994 failed to remove the extra word. bs12996 bounce velocity locals, bs12998 and bs12999 gravity source ordering tied or lost. No source change.

## December 28 - DoBehavior walk modifier active12979

Removed the $f1 pin on the walk modifier outside SphericalWorld. trial12977 fixed +0x27c4 and +0x27c8 with no other linked changes. Verified 222 calls, 154 dispatch entries and working source reproduction. 4258/4501 words, 17231/18004 bytes. All 399 fit, zero retained and 2825 differing code bytes. All 18 tables exact. bs12980..84 showed loading speed[2] before the speed scale merges branch tails and shortens the function by two or four words. No gameplay test.

## December 28 - DoBehavior gravity and walk target active12974

active12968 matched +0x2b00..2b10 by assigning gravitySource last and using retail $f1 for 54.f. active12974 moved the full stick strength constant to $f1 before the facing load at +0x2838. Two independent stores still swap. Net +5 words. Both links retained all 222 calls, 154 dispatch entries and all outside bytes. Rebuilt 4256/4501 words and 17223/18004 bytes. 399 fit, zero retained, 2833 differing code bytes, 18 exact tables. Teleport tests bs12959..60 did not improve stride storage or load scheduling. No gameplay test.

## December 28 - DoBehavior grind centering active12955

bs12952 moved the squared length store before scaling via a reference, used vecAdd3Free and extracted position Z with wordsZFirst and vecLowFloat. trial12953 matched six more words at +0x2110..2184. Preserved 222 calls, 154 dispatch entries and all bytes outside the function. Working source reproduced the isolated link at 4251/4501 words, 17207/18004 bytes, 250 differing words. All 399 fit, no retained bodies, 2849 differing code bytes and zero differing bytes across 18 tables. bs12956 and bs12957 store ordering and offset variants tied or lost. No gameplay test.

## December 28 - Rail switching and path search, active12913 retained

bs12935 through bs12947 tested rail motion scheduling and path-search register allocation. trial12945 pinned only the path search heroZ to $f1. It preserved 222 calls and 154 dispatch entries and gained three bytes but zero instruction words (4245/4501). Left the unpinned C++ in place. A second heroZ at +0x3338 must remain independent. A separate nearby bool overflowed by four bytes and an early continue shifted later code.

## December 28 - DoBehavior grind and camera probes, active12913 retained

bs12916 through bs12932 found no net gain. Glide height normalization restored the comparison but overflowed the slot. Grind speed and path work-vector references tied or lost. Moving the vertical argument before FastArcTan into a local cost 86 masked words even when pinned. Register changes alone tied. audit12933 reconfirmed 394/399 passing D29. No source changes from these probes.

## December 28 - DoBehavior skid, teleport and underwater active12913

active12895 uses work vector references to restore skid and teleport stores at +2a6c and +2c68 (+4). active12913 expands the underwater limit calculation with vf2 square, retaining waterHitLimit for surface (vf3 zero). Shared variants bs12909/10 tied old build. Only +134/+138 changed (+2). bv12894/12912 checked unchanged 222 calls, 154 dispatch entries, outside loads. Trial12911 reproduced, 4245/4501 words, 17195/18004 bytes, frame 688. Strict NONMATCH 2861 code bytes, all 18 tables exact. bs12897/12900 ledge 0.2f float conversion restored +3b70..3b8c but extra nop before vrsqrt. bs12903/06 tied or lost. No gameplay test.

## December 28 - DoBehavior grapple active12889

active12875 grapple angle rise and length store +3 words. active12889 vehicle pull length store via reference fills delay slot and fixes both branch paths (+7). Retail copies vf6 to vf5 at +35b4 and scales from vf5 at +35d4. Current code uses still-live vf6 directly. Adding explicit copy introduces extra nop before vrsqrt (bs12880). bs12877 standalone pull +3458 variants tied or lost. bv12874/88 verify unchanged 222 calls and 154 targets, outside loads identical. Isolated rebuild reproduced trial12887, 4239/4501 words, 17183/18004 bytes, frame 688. Strict NONMATCH 2873 code bytes, 18 exact tables. No gameplay test.

## December 28 - DoBehavior slope and walk active12869

active12863 computes rise before reading Q and assigns length through the second work vector reference. All six changes +1e38..1e50 now match. active12869 restores spherical WALK_TO_POS second store at +26f0. bv12862/68 checked 222 call sites, 154 dispatch targets, outside loads. Source reproduced trial12867, 4229/4501 words, 17146/18004 bytes, 688 frame. Strict NONMATCH 2910 code bytes, 18 exact tables. bs12852/53/57 switch clamp tied or lost. Inlining motion changes earlier stores at +170 and +1f0 and overflowed slot. No gameplay test.

## December 28 - DoBehavior grind slope active12850

Inlined single-use behaviorLen2 at rail slope calculation, stored the heading after squaring ahead and extracted height after qWaitRead. Local reference for the second length store puts it in FastArcTan delay slot. bv12842 all eight changed words +1870..18ac now retail, 222 calls unchanged, all 154 dispatch entries checked. active12850 removes volatile and height pin with identical PT_LOAD bytes to active12843 (bv12849). Reproduced trial12848, 4222/4501 words, 17120/18004 bytes, 688 frame. Strict NONMATCH 2936 code bytes, 18 exact tables. No gameplay test. Next inspect +1b08..1b7c switch clamp and motion stores.

## December 28 - DoBehavior grind attack active12831

active12822 moved hit and damage declarations earlier (+1). active12831 separates xy packing and sets the damage pointer argument before joining zw in $3. wordsJoinLow and Free variants lost the retail registers (bs12823/25), so D28 single MMI_ASM pcpyld at +2278 (+4). Rebuilt trial12828, 4214/4501 words and 17097/18004 bytes, 688 frame. bv12821/29 verify unchanged 222 call sites, all 154 dispatch entries and outside loads. Strict NONMATCH 2959 code bytes, zero table differences across 18. +2248 still uses zero for momentum.w. Retail loads 448(sp) with no identified preceding write. No gameplay test.

## December 28 - RelativeZAngle active12779 audit

av12803 confirms 44/416 differing words. av12806 verifies the unusual FastArcTan(nz, nz) at +3a0 via mov.s f13,f12 in the call delay slot. ap12804/05/13 yaw packing, ap12807/08 final rotation products, ap12809/10/15 trig stores and conversion scheduling tied or regressed. ap12811/12 shared MMI and vecSinCos substitutions failed to preserve all prior matches. No promotion. Keep active12779.

## December 28 - GB_GetResurrectionSpot active12779 audit

sv12793 rechecked 28/993 differing words in the linked image (965 match, need 974). sp12795 and sp12801 tried fallback player array lifetime, first load, cursor, boxes and index bindings. sp12797 base and team lookup ordering, sp12799 and sp12800 unit-vector scheduling and conversion choices, sp12802 ranking scan pointer aliases and initial address binding. All tied or worse. Keeping active12779. Remaining mismatches are 20 controller-address and nearby scheduling words, six g_Hero words and two matrix operations. No gameplay test.

## December 28 - Transitions rail scheduling tests after active12779

No promotion. ts12782/84 argument references and packing variants at +3c14 tied or lost. ts12786 GetPathPoint speed and velocity loads tied at best. ts12787 replacing the scale transfer lost at least three matches. ts12789/90 replacing either or both ramp pextlw instructions with shared helpers lost at least three. ts12791 moving the camera sum from vectorScratch to scratch[0] changes later stack layout and costs 59 words. +4a0 is GetSpecialIdle output at sp+80 versus retail sp+96. Continue from active12779.

## December 28 - Transitions rail landing active12779

Both rail landing height reads volatile, same two loads and comparison, improving four words across +3970..3990. ts12775 plain locals and pins failed to replicate. trial12777 reproduced, 6257/6611 words, 25337/26444 bytes, frame 592, 393 call targets and 154 dispatch entries checked. Strict NONMATCH 2977 code bytes, zero table differences across 18. ts12766/68 fall comparison and ts12770 scratch matrix changes tied or lost. No gameplay test.

## December 28 - Transitions swim to wade active12763

Animation selection with zero case first and behavior loaded into vf1 between fastZeroOrdered and vecFromBits recover all five differences +180c..1840. Only those five words changed. trial12761 reproduced, 6253/6611 words, 25323/26444 bytes, frame 592, 393 call targets and 154 dispatch entries checked. Strict NONMATCH 2991 code bytes, 18 exact tables. ts12764 argument pin changes tied at best, kept transitionState. ts12754/57 ten-player respawn scan at +15cc: direct load inside loop two words short; guarded tail alternatives tied or lost. No gameplay test.

## December 28 - Transitions charge speed active12747

Split vecToGprFree and vecLowFloat around accAddZ to recover one word (+25c0). Only +25bc/+25c0 exchanged in linked image. trial12745 reproduced, 6248/6611 words, 25312/26444 bytes, frame 592, 393 call targets and 154 dispatch entries checked. Strict NONMATCH 3002 code bytes, zero table differences across 18. ts12741 local cameraUnit spilled at 400 not 448 and changed frame. ts12744 still adds nop. ts12749..51 walkTargetDistance comparison and vector helper combinations tied or lost. No gameplay test.

## December 28 - Transitions cast cleanup active12733

Removed six redundant volatile casts (state reads, rotation y/z, speed2D). Compared all PT_LOAD data to active12726 and reproduced trial12731 from source, identical. Still 6247/6611, strict NONMATCH 3004 code bytes, 18 exact tables. ts12735 #3 splits vf2/vf3 for charge bounce and matches +25ac..25cc but extra nop at +25d0 shifts later code. ts12739/40 register and speed placement scans failed to improve. Keep shuriken interping local as dropping it shrinks function by four words. No gameplay test.

## December 28 - Transitions crouch and taunt active12726

active12719 restores 20 words at +2e90..2ef8 by removing volatile noStand and calling transitionState directly for LOOK and SLOPESLIDE. active12725 restores 16 more (+8e4..1d68) with direct taunts and THROW_ATTACK idle, ordinary mayaFrm load. Removed remaining unused returnToIdle label and rebuilt active12726 identical to trial12723. No manual jumpMethods or crouchChange left. 6247/6611 words, 25310/26444 bytes, 592 frame, 393 call targets and 154 dispatch entries checked. Strict NONMATCH 3004 code bytes, 18 exact tables. No gameplay test.

## December 28 - Transitions direct state changes active12713

active12709 uses transitionState for GET_HIT_SURF, idle, ledge and post-ScaleMotion paths. Eight more matches, spill stores and reloads moved together. active12713 adds TAUNT_SQUAT and idle after attack (+3). All 11 recovered via ts12705 and ts12710 subset scans. Reproduced trial12711, 6211/6611 words, 25196/26444 bytes, frame 592, calls 393 and dispatch 154 checked. Strict NONMATCH 3118 code bytes, zero table bytes across 18. No gameplay test.

## December 28 - Transitions GET_HIT active12704

Use transitionState on each skydiving hit path instead of hoisting a volatile vtable read. Nine recovered words at +6138..6164, no other linked changes. trial12702 reproduced, 6200/6611 words, 25164/26444 bytes, 592 frame, 393 calls and 154 dispatch targets checked. Strict NONMATCH 3150 code bytes and zero table differences across 18. ts12695/96 timer and threshold variants tied or worse, ts12698 scoped unit vector exceeded slot. No gameplay test.

## December 28 - Transitions walk branches active12692

Direct transitionState and break for ice or shallow water in both landing branches replace quickWalk and goto. All ten changed words match retail (+4fcc through +507c). Isolated rebuild reproduced trial12690, 6191/6611 words, 25135 matching bytes, unchanged frame, call targets and dispatch. Strict NONMATCH 3179 code bytes, 18 exact tables. Five functions below 98%. No gameplay test.

## December 28 - Transitions stuck constants active12687

Shared vecOneFree via vf3 before the two zero vectors, axisPtr in s1 and later startPoint declaration recover three words. Reload offsets follow their respective spills. 6181/6611 words, 25103 matching bytes, 592 frame, all 393 call targets and 154 dispatch entries checked. Isolated rebuild reproduced trial12684. Strict NONMATCH 3211 code bytes, zero table differences across 18. No gameplay test.

## December 28 - Transitions stuck recovery active12672

ts12666 trial(10) separates quaternion construction from transitionRotateDirection. rotPtr uses s6, quaternion reload uses rotation.v, vf6 zero and vf3 scale precede the sine/cosine call as in retail. tv12670 verified 26 changed words limited to +4b84..4ca4, unchanged calls and other linked bytes, 154 exact dispatch entries. live12672 reproduced trial12669, 6178/6611 words (+4), 25093 matching bytes, 26444 slot, frame 592, 393 call sites. Strict NONMATCH 3221 code bytes, zero table differences across 18 tables, no size changes, 399 compiled and zero retained. ts12671 constant reorder tied on words. No gameplay test.

## December 28 - Grapple and crouch schedule active12629

bs12645/51/53 height subtraction variants recover +333c but bo12652 puts sqc2 before the call and leaves a nop. bs12647 cable copy restores vf5 at +35b4 but adds a second nop and shifts calls. ts12655 split noStand reads on either side of the boot settings test displaced other transitions. No promotion. Next focus Transitions +4b80..4d60 stuck player motion.

## December 28 - DoBehavior stack sharing active12629

bs12631 local skid dot store eliminated or shifted the branch. bs12633/35 teleport pointer, lift, stride and vf3 trials tied or lost. bs12637 grapple target bindings tied. bv12638 lists stack mismatches. bs12640 compiler-managed unit without stepUnit reuse increases frame to 704. With reuse bo12642/43 show 688 frame but unit at 496, saved sequence at 484, and lost vector scheduling. No promotion. Next examine +0x3300..0x3800 grapple arithmetic, maintaining the existing unit storage.

## December 28 - DoBehavior collision countdown active12629

bs12624 #12 uses a guarded countdown over CollMobyList and loads skid gravity before multiplying by 54. bv12626 verified changes only in loop setup and skid factor load order. bv12628 verified exact +29e4..2a2f including null and class skips, decrement and advance. 222 calls, 154 dispatch entries and all other linked bytes unchanged. live12629 reproduced trial12625, 4209/4501 words, 17079 matching bytes, frame 688, slot 18004. Strict NONMATCH 3236 Guber code bytes, 18 tables exact, no size changes, 399 compiled zero retained. No gameplay test. bs12627 setup permutations tied. Next examine skid projection +2a5c and teleport +2c88.

## December 28 - DoBehavior particle follow-up active12600

bs12602/03/05 later SpawnPart_025 argument scheduling tied or lost. bo12610 matches bubble vector register choices through +380, but assembly inserts a second nop before vrsqrt shifting the calls from +410. bs12611/12 moving the position store and magnitude transfer did not recover alignment. bs12614 SpawnPart_034 color and pointer pins tied at best. No promotion. Next examine remaining differences in +0x2800..0x3300.

## December 28 - DoBehavior particle velocity active12600

bs12597 #3 binds the velocity pointer to s0 earlier, orders the existing pextlw, uses wordsJoinLowFree and swaps independent rate and maxUp multiplies. bv12599 confirms only +1070/74/78/88/8c changed and all five match retail. 222 calls, 154 dispatch entries and other linked bytes unchanged. live12600 reproduced trial12598, 4203/4501 words, 17058 matching bytes, 18004 slot, frame 688. Strict NONMATCH 3257 code bytes, all 18 tables exact, no size changes, 399 compiled and zero retained. No gameplay test. bs12584 #0 matches rail slope through +18a4 but stores before jal, shifting calls. Hero.cpp:473 tests momentum.w against 5627.925f. Zero avoids that marker, retail stack contents remain unknown.

## December 28 - DoBehavior grind attack active12523

bs12572/75 squared-length store and below-rail comparison, bs12577/78/80 collision argument lifetimes, MMI packing and stores tied or lost. bv12579 found no explicit earlier store to 448(sp) before retail +2248 loads the momentum vector and replaces xyz. Current C++ zeroes w. SetCollDamIn copies all four lanes. Preserve defined initialization and investigate consumers if gameplay testing shows any discrepancy. No source promotion. Next inspect +0x1000 and +0x1800.

## December 28 - DoBehavior gravity and ledge active12523

bs12559/60 gravity assignment permutations and register changes did not beat 3980 masked. bo12567/70 confirm neither compiler .s nor compat.s contains the two nops before ledge vrsqrt. They appear in the assembled object. bo12568 float 0.2 restores the constant load, but has two nops before vrsqrt and one after beqz where retail stores the squared length. bs12564 volatile length and bs12569 permutations of unit, step, length, Q and valid did not fit. No changes to assembler or source. Next examine the +0x2100 and +0x2200 regions.

## December 28 - DoBehavior glide and quicksand active12523

bo12551 shows register s32 descending in v0 and a u8 test recover andi +43ac but grow the function one word. Common ledge/glide join should start +43c4 with lwc1 f0,9668(s3) before the multiply. bs12552/55 speed adjustment locals and register bindings leave a nop there. bs12557 duplicating Delt grows three words or more. bs12556 quicksand variable and pointer reorder tied at best. No promotion. Remaining distinct target is the shared gravity call at +44e8, with scale load and motion argument swapped.

## December 28 - DoBehavior water and grind interaction active12523

bo12536 corrects the earlier spill diagnosis. The same sqc2 moves from the delay slot to +170 and +1f0, adding a nop each time. bs12537..39 did not restore alignment. bs12542..46 using vecStore in waterHitLimit restored early call offsets but bo12547 shows separate drift at +1340, +1864, +1cd8, +23e0, +2570 and +3d80. The direct motion expansion affects too many unrelated regions. Keep the helper, move to other state-specific differences. No source promotion.

## December 28 - DoBehavior grind motion experiments active12523

bs12527 trial(0) produces retail s3 motion stores, v1/v0 Z extraction and interleaving but adds one word overall. bo12532 traces the first new spills to +170/+1f0, both sqc2 vf1,16(sp), well before the grind branch. bs12530/33 changing motion pins or using a reference still grew. bs12534/35 changing the helper signature or pinning the hero inside the helper also shifted unrelated code. No promotion. Investigate the water hit vector lifetime and early spills before retrying this schedule.

## December 28 - DoBehavior rail height active12523

bs12519 #0 binds the retail pextuw rail height to v1. wordsZFirstFree/wordsZFirst variants bs12520 left it in a0. bv12522 confirmed only +1ad0 and +1ad4 changed, both exact, 222 calls and all 154 dispatch entries unchanged. live12523 reproduced trial12521, 4198/4501 words, 17040 matching bytes, 18004 slot, frame 688. Strict NONMATCH 3275 code bytes, all 18 tables exact, no size changes, 399 compiled, zero retained. No gameplay test. bs12524/26 position extraction and self variants tied or lost. bo12525 shows v1/v0 position extraction needs to move later, while motion still uses a3 instead of s3.

## December 28 - Post active12506 scheduling tests

rh12508 partner height and offset order, rh12510 armor save pointers and rh12511 existing armor yaw reload did not beat 848 masked. sv12512 confirmed 28 linked differences in GB_GetResurrectionSpot. sp12513 moving the unit vector before ay and changing float bit transfers made at least eight more words differ. sp12514 splitting heroes[0] and the cursor base with register variants gave no gain. active12506 remains the verified build.

## December 28 - ResetHero partner loads active12506

rh12501 trial(0) separated existing and converted armor pointer bindings in resetPartnerPosition. Shared variants rh12494/96/97 and rh12502/05 lost the gain. rv12504 verifies only +250..25c changed in trial12503, preserving the object address, height and lateral vector, all 27 calls and all other linked bytes. live12506 reproduced the trial from formatted source. 846/1026 words and 3547 bytes match, 180 words left, 4104 bytes, frame 432. Strict NONMATCH 3277 code bytes, no size changes, all 18 tables exact, 399 compiled and zero retained. No gameplay test. Next try separate height scheduling in converted path.

## December 28 - ResetHero collision address allocation active12439

rh12485 trial(11) restored the fallback store and s7 hit-point load using CollOutput.push and the row1 MMI form, but the tail starts one word early. rh12488 trial(8) restores tail alignment. rh12490 trial(1) adds the retail pMoby reload for yaw, reaching 826 masked vs 847 baseline. ro12491 shows second push address recomputed at +6dc in s3, displacing the up vector. rh12492 passing pushPtr through the helper lost more. No promotion. Next investigate second partner loop register lifetimes before altering the collision tail.

## December 28 - ResetHero spawn vectors active12439

rh12476 #2 recovered +4d4 and +8fc at the object level by using work.lengthSq for both upward squares, but leaves otherSquare and upLengthSq unused. Not promoted. Retail uses sp+208 for the final axis and sp+48 for the invalid vector fallback. rh12479 moving final axis to otherSquare with an explicit unit vector cut frame to 416. rh12480 adding the second zero store grew the function to 4112. rh12481 vf3/vf2 load ordering alone tied. Next try the fallback store with a shorter common CollLine_Fix call sequence to absorb the extra instruction.

## December 28 - ResetHero stack tests active12439

rh12465/66/68 idle animation assignment order, spherical owner lifetime and camera pins tied or lost. rv12469/71 identify retail gadget IDs at sp+256 vs 288 and unit spill at sp+288 vs 272. rh12470 permuting four declarations tied at best. rh12472 embedding IDs and ray in scratch with shared length changed frame to 416 and size to 4112. rh12473 restoring separate square kept 432/4104 but lost register allocation (635 vs 847 masked). No promotion. Next investigate the two upward spawn rays independently of gadget IDs.

## December 28 - RelativeZAngle scheduling review active12439

No promotion. ap12460/61 tested the second rotation cy transfer, yy, zeroA, trig store and pin combinations at +294 through +2ac. Best remains 44 differing words. audit12462 reads the linked report for active12439 and confirms 394/399 at D29, 388 exact. GB_GetResurrectionSpot needs 9 words, RelativeZAngle 36, ResetHero 161, DoBehavior 215 and Transitions 305. No gameplay test.

## December 28 - DoBehavior water hit limits active12439

waterHitLimit ordinary work[1].v assignment restores both VecLimitLen2 delay slots. bv12438 only changed +174/+180/+1f4/+200, all exact. Private build reproduced trial12437. 4196/4501 words (+4, 305 left), 17038 matching bytes, 18004 slot, 688 frame, all 222 calls and 154 dispatch targets unchanged. Strict NONMATCH 3280 code bytes, 18 tables exact. Five below D29. No gameplay test. bs12430 #32 restores unit sp+512 and teleport stride sp+464 but loses nearby scheduling. bs12409/12 ledge float 0.2 still too long. bs12441 other work[1] substitutions tied or lost.

## December 28 - DoBehavior underwater bubble active12406

Separated taperLengthSq and reused work[0] for offsetSq. bv12404 shows +398..3b4 now follows retail branch and delay sequence. Earlier speedSq store moved to sp+80. bo12405 confirms s0 at +2280 now points to sp+32 for both SetCollDamIn and CollMobysSphere_Fix. Private build reproduced trial12403, 4192/4501 words (+7, 309 left), 17022 matching bytes, 18004 slot, 688 frame. 222 calls unchanged and 154 exact dispatch targets. Strict NONMATCH 3296 code bytes and 18 exact tables. Five below D29. No gameplay test. bs12393 #34 still had one extra nop before vrsqrt. Next inspect +1000 and +3b00.

## December 28 - DoBehavior clamp and rail height active12388

active12383 restored the clamp mask and branch at +1b5c/+1b60 without moving the position store. bs12384 shared vecFromBits did not retain vf6, so active12388 used the retail qmtc2 pin. bv12386 and bo12387 confirm only +1bc0/+1bcc changed and neither intervening instruction overwrites vf6. Both private rebuilds reproduced. 4185/4501 words (+4, 316 left), 16994 matching bytes, 18004 slot, 688 frame, same 222 calls and 154 dispatch entries. Strict NONMATCH 3324 code bytes, 18 tables exact, five below D29. No gameplay test. bs12379 pinning the helper actor disrupted unrelated spills.

## December 28 - DoBehavior grind switch active12374

active12370 restored vf2 next point preload in branch delay and v1-to-vf1 lift transfer. Shared vecFromBits dropped the required register copy (bs12367). bv12369 confirms changes confined to +1a2c..1b80, including both fallback branches to +1b80 with vf2 intact. active12374 vecLoad(other.v) gained three more. Both private builds reproduced. DoBehavior 4181/4501 words (+17, 320 left), 16990 matching bytes, 18004 slot, 688 frame, 222 calls unchanged, 154 dispatch entries exact. Strict NONMATCH 3328 code bytes and 18 tables exact. Five below D29. No gameplay test. Next try schedule compare between motion component stores +1b40 while retaining Hero pointer wrapper, since inlining it disturbs spill layout throughout.

## December 28 - GB_GetResurrectionSpot register tests after active12340

sv12342 reconfirmed 28/993 differing, nine more matches needed. sp12343/45/47/48 moving vecOne and changing adjacent conversion order did not reverse +918/+91c alone. sp12346 tested 128 hero list cursor and first-load forms, none restored t0 high at +c3c. sp12349/50 last-row packing #32 restores +19c and +1a4 but sends zero into a2 instead of t0, disrupts +c28..c44, net 33 differences. Rejected all, no source change. Avoid repeating standalone pin permutations. Next focus DoBehavior +1a00..1c00.

## December 28 - Transitions grind roll active12340

Used existing transitionSinCos for roll. tv12339 only changed +33b0..33bc with v1 and v0 swapping the result and rotated word. Private rebuild reproduced trial12338, 6174/6611 words (+1, 437 left), 25078 matching bytes, slot 26444 frame 592. Verified 393 ordered calls, 154 exact dispatch targets, unchanged outside loads. Strict NONMATCH 3380 code bytes and 18 tables exact. Five below D29, no gameplay test. Larger matrix experiment ts12334 #17 based on active12314 restored sp+160 probe and sp+48/64/80 matrix stores but only tied the smaller gain with extra aliases, so left out. ts12341 extraction order tied or lost.

## December 28 - Transitions landing timer active12314

Read unsigned byte land_timer into a0 and widen for the bounce condition in v0. tv12313 shows both tests use the zero-extended byte and the fall path still selects state 6. Reproduced trial12312, 6173/6611 words (+3, 438 left), 25077 matching bytes, 26444 slot, 592 frame, 393 calls in order, 154 exact dispatch targets. Strict NONMATCH 3381 code bytes and all 18 tables exact. Five below D29. No gameplay test. ts12315 grind/fall pins and ts12316 threshold placement tied or lost.

## December 28 - Transitions wall bounce active12303

Merged the two speed calculations in the short-circuited bounce test. qWait before motion load, qRead before target square root. tv12301 and to12302 confirm vf6 and vf3 survive to their uses. Private rebuild reproduced trial12300, 6170/6611 words (+2, 441 left), 25060 matching bytes, 26444 slot, 592 frame, same 393 ordered calls and 154 dispatch entries. Strict NONMATCH 3398 code bytes, 18 tables exact. Five below D29. No gameplay test. ts12299 ordinary if variants lost the gain. ts12282 removing volatile noStand shifted the crouch path.

## December 28 - Transitions recovery lengths active12279

active12274 uses accSum2 and accAddZSelf with axisLen vf2, +7 words. ts12275 tested 64 step square helper forms including vecSquareNew, all tied or lost. active12279 uses the single retail VU0_ASM vmul with vf3 input and vf1 result as in camera code. tv12278 verified only +4d20 and +4d24 changed, both exact. Total 6168/6611 (443 left), 25054 matching bytes. Both private builds reproduced, 26444 slot, 592 frame, 393 calls in order and all 154 dispatch targets exact. Strict NONMATCH 3404 code bytes, 18 tables exact, five below D29. No gameplay test.

## December 28 - Transitions half angle active12263

Moved vecSinCos to caller with existing FLOAT_BITS_ORDERED for the half angle. trial12261 reproduced, 6159/6611 words (452 left), 25030 matching bytes, 26444 slot and 592 frame. tv12262 verified ordered 393 calls, 154 dispatch entries, unchanged outside loads. GetPathPoint spill offsets moved together with corresponding loads. Strict NONMATCH 3428 code bytes, all 18 tables exact. Five below D29. No gameplay test. Explicit zero local ts12253 and split rotation references ts12254 lost or tied. Next examine +4c18 square before store with vecSum3Self split into accumulator operations.

## December 28 - Transitions recovery constants active12248

Scan 12244 #36 initializes zeroAxis via vecZero3 before one and quaternion zero. Verified fallback reads sp+400 and quaternion zero sp+432. Reproduced trial12246 from source, 6157/6611 linked words (454 left), 25025 matching bytes, 26444 slot, 592 frame. Same ordered 393 calls and exact 154 dispatch entries. Strict NONMATCH 3433 code bytes, all 18 tables exact. Five below D29. No gameplay test. Narrow scale lost overall. Hoisted stride/reach tests 12249/50 tied or lost. Next inspect half angle transfer at +4c78..4c98.

## December 28 - Transitions collision pointers active12242

active12238 pins the recovery start to s5. active12242 scopes test and its pointer outside the loop, restoring s7 direction, s6 rotation and s4 endpoint across calls. Linked gain 3 words (6154/6611, 457 left), 25019 matching bytes. Both private rebuilds reproduced, 592 frame, 26444 slot, 393 calls in order and 154 exact dispatch targets. Strict NONMATCH 3439 code bytes with all 18 tables exact. Five below D29, no gameplay test. Splitting the step ternary did not help.

## December 28 - Transitions recovery vector loads active12230

Direct axisVec and direction loads restore two retail stack accesses. Linked 6151/6611 words, 25014 bytes matching, 460 words left. Frame 592, slot 26444, all 393 call targets and 154 dispatch entries verified. Rebuilt trial12228 from source. Strict NONMATCH 3444 code bytes and zero differences in 18 tables. Five functions below D29. No gameplay test. Grind probes 12223/12224 lost matches even with corrected scratch reuse.

## December 28 - Transitions stride and quaternion active12222

Reused vector scratch across separate camera paths and moved the quaternion zero out of the recovery loop. Passing scale and preparing stride before rotation gained 8 linked words. Transitions matches 6149/6611 (462 differ), 25007 bytes, frame 592 and 26444 bytes. Verified call order, 154 dispatch entries and unchanged outside load bytes. Full private build reproduced trial12219. Strict NONMATCH remains at 3451 code bytes, zero table differences across 18 tables. 399 compiled, five below D29. No gameplay test.

## December 28 - Transitions axis and quaternion active12184

Transitions 6141/6611 words (470 off), 24974 matching bytes. ts12165 #4 moved rotation storage to caller, tv12167 verified sp+320 rotation and sp+336 axis, reproduced active12169. ts12179 #14 moved axis and rotation pointers before the retry loop and set collision endpoints explicitly. tv12181/82 verified s4=sp+304 direction survives the call for wind, s5=hero+240, s6=sp+320, s1=sp+336, a1=sp+352 at CollLine_Fix. Checked zero/normalized axis paths and reassigned s5/s6/s7 at +15dc and +3b68. Trial12180 reproduced, frame 592, slot 26444, 393 calls unchanged, 154 table entries exact, outside loaded bytes identical. Strict NONMATCH 3484 code bytes, 18 tables exact, 399 compiled, five below D29. No gameplay test. ts12186/87 axis pin and square helper combinations tied or lost. Next try the pre-loop one/zero construction and angle at +4b80..4c10 with this register allocation.

## December 28 - Transitions collision reach active12159

Transitions 6133/6611 words, 24954/26444 bytes. ts12151 #36 introduced reach and used direction.v (sp+304 equals s7). tv12153 checked only +4d14..4d24 changed. ts12155 #48 uses vecFromBitsFree(floatBits(.75f)) and scratch[0].v for final length. tv12157/58 verified s5=sp+16 scratch, s4=hero+240 cg, s1=sp+352 probe. Both normalization branches and CollLine_Fix arguments reviewed. All 393 calls unchanged and 154 dispatch entries exact. Rebuild reproduced trial12156, 592 frame, strict NONMATCH 3504 Guber bytes, all 18 tables exact. No gameplay test. ts12160/61 input copy and pointers failed to improve. Next investigate axisVec vs rotation declaration order and zeroAxis lifetime at +4b80.

## December 28 - Transitions stuck step active12150

Transitions 6129/6611 words, 24923/26444 bytes. ts12123/24 seven pins tied the score but changed nine instructions. ts12128 removed only behaviorSum, up, offset and velocity pins, verified all loaded bytes identical via tv12130, active12131. ts12147 #1 puts the stride and half-angle calculation in the caller of transitionRotate, passes the half angle, keeps v and step in vf5/vf4. tv12149 reviewed +4bb0..4d50 only, f22 stride, f21 half and f20 reach, both zero and normalized paths copy the step then store v, all 393 calls unchanged and all 154 dispatch entries retail. Rebuild reproduced trial12148 at frame 592, strict NONMATCH 3535 Guber code bytes, 18 tables exact. 399 compiled, five below D29. No gameplay test. ts12133 full grind matrix still causes 608 frame. Next investigate moving the .75f transfer before the step copy and using separate rotation and axis locations for +4c14..4c60.

## December 28 - Transitions roll and stuck recovery active12112

Transitions 6126/6611 words, 24915/26444 bytes. ts12096 #3 used vecFromFloatFree and vecLowFloatOrdered for grind roll. tv12100 verified +3374..33e0 only and six additional matching bytes. ts12109 #3 put zeroAxis before vecOne. tv12111 confirmed 400(sp) now stores and reloads the zero-axis fallback, 416(sp) the unit for all three sums. Two additional matching words, 393 calls unchanged, all 154 dispatch entries exact. Rebuild reproduced trial12110 at 592 frame with 3543 differing Guber bytes, 18 tables exact, no size changes, five below D29, gameplay untested.

Matrix ts12087/88/91/95: pinning origin in s2 before GetPathPoint recovers 592 frame but shifts +39c0 and +3b48 (to12089). ts12105/08 hoisting quaternion zero grows frame to 608/624. ts12106 s32 scale with half in f0 is two words short. ts12113 stride/extent pins tied or lost. Next investigate quaternion input via original helper and explicitly scoped angle half before the call.

## December 28 - Transitions grind probe active12086

Transitions 6124/6611 words, 24905/26444 bytes. ts12072 #16 used vecStore for the rotated probe. tv12074 saw only +3508..3514 change. ts12082 moved the probe pointer earlier, +22 matching bytes at equal words. tv12084/85 verified a0 holds sp+160 to CollSphere_Fix, the three reassigned pointers at +3b48 reach the same stack slots, all 393 call targets and 154 dispatch entries exact, calls stationary vs active11998, outside loaded bytes identical. Rebuilt both trials with 592 frame. 399 compiled, 18 tables exact, strict NONMATCH 3553 bytes. Five below D29, gameplay untested.

Matrix trials ts12056/62/64/69/70/71/76/80 use matrix stores but move GetPathPoint pointers from sp+432/436 to +464/468, growing frame to 608. ts12057 removing distanceSum shrinks frame but shifts locals from sp+96 onward. Avoid ts12067 as sy in f0 may be overwritten by yaw. Rebase future scans on new probe declaration. rh12026..48 armor variants retained active11998 ResetHero.

## December 28 - ResetHero armor path alignment active11998

No production edits. rv12028/29: retail +5f4 loads MobyInstances in the delay slot of the override branch. rh12031 #64 recovered the GP load and +650 but the branch itself is late by one word because +5b4 uses an absolute mask load. rh12034 partner as the armor argument restored the delay store without removing that word. rh12038 #68 shared push and reloaded yaw, moving +650 to +64c. rh12040 #68 passing secondUp in s3 shifted the branch to +654. rh12043/44 mask and team variants, rh12046 combined instances/secondUp, rh12047/48 separate armor and HeroSave lifetimes no gain. Keep verified active11998. Next focus on another function rather than repeating these combinations.

## December 28 - ResetHero ray scratch investigation active11998

rv12000/02/10 show sp+256..272 are pointer spills and retail unit at +288, while current unit is at +272 before the pointers. rh12009 #0 reused work.lengthSq at sp+32 for both upward lengths, matching +4d4 and +8fc. Rejected because otherSquare and upLengthSq became unused. rh12001/03/11 removing otherSquare and putting finalUp at +208 shrinks the frame to 416. rh12014/15 reassigning the previous square to the old upAxis location changed the saved registers. rh12005 pitch products, rh12017/19/21 camera and gadget arguments, rh12023/25 partner position and yaw reload no gain. No source promotion. Next examine the two-word offset from +630 to +664 together with shortening the first ray via common CollLine arguments. Keep 432 frame and verify s2/s3 across both spawn paths.

## December 28 - ResetHero idle initialization active11998

rh11995 #9 orders noClank and SpecialIdles[1].anim with volatile stores. rv11997 verified only the independent stores at +f98/+f9c exchanged positions, all 27 call sites and all other loaded bytes identical. 845/1026 words, 3544 matching bytes, 4104 bytes, frame 432. Strict NONMATCH 3576 Guber bytes, 399 compiled, 18 tables exact, still five below D29. Gameplay not tested. rh11990/91/94 frequency placements and pin combinations no further gain. sp11983 trig product orders, sp11985/86 home base and node locals tied or regressed (sp11985 optional per-range print failed after scoring). Next investigate ResetHero +d74 position reloads.

## December 28 - DoBehavior rail clamp active11981

bs11976 trial11977 moved the corrected position Z read before the motion stores, separated the switch timer test and used fastZero for the non-switching path. Reproduced 4164/4501 words, 337 off. Reviewed the changed rail branches and register lifetimes. Same 222 calls and 154 dispatch targets. Isolated 399 compiled, zero retained, 3580 differing bytes, all 18 tables exact. Five functions below D29. No gameplay test.

## December 28 - DoBehavior particle scheduling active11938

No promotion. bs11954 bubble color, center, velocity pointer and up transfers tied. bs11957 unpinning teleport depth lost or removed two words. bo11959 confirms the direct ratio test still adds two nops between -0.2f and div.s. bs11961/63 changing grind particle arguments, decomposing gravity and postponing velocity load failed to improve +10ac..10e4. Next look at +1a50..1bc0 path arithmetic.

## December 28 - DoBehavior collision and bubble trials active11938

No source promotion. bs11941 targetClass looked +1 masked, but bv11947 shows the call at +29bc moved one word late and linked score fell to 4162. bs11943/45 guards and moving zero lookup inside loop lost or tied. bs11949 shared helpers tied. bo11951 explicit vf6 and vf3 match +374..380 but emit two nops before vrsqrt instead of one, shifting the next region despite identical slot size. bs11952 position and velocity order did not recover it. Keep active11938 and target the argument sequence after +3c4 separately.

## December 28 - DoBehavior damage vectors active11938

DoBehavior 342 -> 338 differences (4163/4501). bs11923 vecLoadGprFree reorders the collision impulse and hero position loads at +d84..d94. bs11935 #4 transfers 0.6f from v0 to vf3 at +22ac using one VU0_OP after bs11930/31 helpers grew by two words or tied and bs11934 unpinning lost the gain. bv11925/33/37 verified both calls, lift and vector sources, 222 calls unchanged, 154 exact dispatch entries. Both isolated builds reproduced trials at 18004 bytes and frame 688. 399 compiled, strict NONMATCH 3581 code bytes and 18 exact tables. Five below D29. Gameplay untested.

## December 28 - ResetHero camera extension active11912

ResetHero 186 -> 182 differences (844/1026, 3540 bytes). rh11906/07/08 use -6.f directly in v0 and vecLoad in both camera branches. Shared vecFromBits works for level 1. Other levels still need the existing vf3 transfer with ordered VU0_ASM. rv11910/11 verified four camera changes now retail at +eb0/eb4/ed4/ed8 and all other changes consistently relocate five stack slots. Same 27 calls, outside bytes identical. Rebuild reproduced trial11909 at 4104 bytes, 432 frame. 399 compiled, 18 tables exact, strict NONMATCH 3600 code bytes, five below D29. rh11913 shadow plane timing variants tied at best. No gameplay test.

## December 28 - Rotation transfer follow-up active11892

No source promotion. ap11893/95/98/99 tried the ResetHero ordered yaw transfer around the first RelativeZAngle pitch products. av11897 shows the comparison at +9c moving out of its retail position and t3 shifting to +b0, changing the product sequence. Explicit earlier hasX computation and f1/f12 bindings did not recover it. rh11900/01 trig stores and lane extraction tied at best. rh11903 explicit a2 offset transfer displaced first rotation by two words. Keep active11892, next inspect ResetHero +c00..f98 outside the rotations.

## December 28 - ResetHero rotation argument active11892

ResetHero 195 -> 186 differences (840/1026, 3524 bytes). rh11884 ip sharing lost, rh11886 direct float packing lost. rh11888 #74 splits the yaw bits and vf15 transfer around z1, then ordered z0Bits. rv11890/91 verified all nine reordered words now retail across +3a4, +7cc, +a44, consistent mapping of all six stack slots, all 27 calls unchanged, outside loaded bytes identical. Rebuild reproduced trial11889 at 4104 bytes and 432 frame. 399 compiled, 18 tables exact, strict NONMATCH 3616 code bytes. Five below D29, gameplay untested. Rotation reference now rootbeh/rotation11889.inl. Try same ordered angle transfer for RelativeZAngle yaw.

## December 28 - ResetHero vector and gadget tests active11865

ResetHero remains 831/1026. rh11869 first gadget loop permutations with explicit id and independent increments peaked at 824 masked vs 833. rv11875 confirms retail upward squared lengths at sp+32 and invalid second normalization stores zero to sp+48. rh11874 adding that store makes 4112 bytes. rh11876/78 moving final axis to sp+208 either lost 16 frame bytes or changed allocation throughout. rh11880 first ray high/bottom and origin load variants tied at best. No production change. Future tests should account for the shared CollLine_Fix argument setup at +960 and the extra absolute ip lookup on hit at +974.

## December 28 - Transitions walk camera distance active11865

Transitions 491 -> 488 differences (6123/6611). ts11862 unpinned threshold after qWaitRead, distance before magnitude store. tv11864 confirms only +f28..f30 changed and now exact. All 393 calls unchanged and 154 dispatch targets exact. Rebuilt trial11863 at 26444 bytes, frame 592. 399 compiled, strict NONMATCH 3644 code bytes, 18 tables exact, five below D29. No gameplay test. ts11851/52/55 matrix stores still need frame 608. ts11857 roll and offset alone tied. Future matrix tests must update vecStore(distanceSum.v, sum) directly, as this site no longer uses transitionLength.

## December 28 - Transitions switch grind active11850

Transitions 496 -> 491 differing words (6120/6611). ts11837/38 loop locals and argument pointers tied or changed spill counts. ts11842 PredictLand and ts11844 GetPathPoint inputs did not improve. ts11847 #2 removed the sine pin from ts11846 and reused scratch[0] for both trig stores. tv11849 verified +3c00..3c48 only, both scaled components packed into vf2 and added to vf1 before CheckGrindAtPos, calls unchanged, all 154 dispatch targets exact. Full isolated rebuild reproduced trial11848, 26444 bytes and 592 frame. 399 compiled, strict NONMATCH 3654 code bytes, 18 tables exact, five below D29. No gameplay test. Rebase matrix trials on this version without reapplying the switch trig edits.

## December 28 - Transitions grind matrix stack investigation active11795

No promotion. ts11819 scratch aliases put rotation at sp+16 and trig at +32. ts11824 moved row packing to GPRs with explicit stores at 48/64/80, 624 frame. ts11833 trial 9 using scratch[0] directly for distanceSum and switch-grind sine/cosine restores idle sp+96, probe sp+160 and 6611 words. Frame 608 vs 592, masked 6073 vs 6116. to11834 shows +3b74/7c spill at 464/468 vs 432/436, saved s0 at 512 vs 496. ts11827/35 switch grind alone tied. Next compare +3b6c switch path input lifetimes to avoid extra spill pair before tuning the new matrix sequence. Check pinned vf2 survives all three rows before accepting any change.

## December 28 - RelativeZAngle register tests active11795

Linked av11808 confirms 372/416. ap11809 none of the initial zero transfer, hero pointer or rx load variants matched the first four words. ap11811 mixed direct float and ordered row packing tied at best. ap11814 replacing z0 transfer with direct register float cost 21 or more matches. ap11813/16 varying trig store qualifiers, m20 placement and pins at +45c and ap11815 cy and yy order near +294 also failed to improve. No source changes. Next focus Transitions grind matrix row storage.

## December 28 - Resurrection fallback register audit active11795

GB_GetResurrectionSpot still 965/993. sp11798 expanded the earlier 8 hero pointer cases to 256. sp11800 combined cuboid, hero cursor, missing and index bindings. sp11802 tried retail MMI outputs for x/y/z packing, including zeroZ alternatives. No improvement. sp11804 varied native vector stores and shared vecStore. sp11807 verified apparent v0 at +638 is addiu 0x24620000 from shifted code, not the desired lui. No source changes. Check opcode as well as register in future reload scans.

## December 28 - DoBehavior grapple pitch active11795

DoBehavior 345 -> 342 differences (4159/4501). bs11788 #107 expands behaviorLen2 using shared helpers, loads destination and hero Z after qWait, leaves subtraction in FastArcTan delay slot. bv11794 verified same linked output as pinned #99, only +3334..3348 changed. All 222 calls unchanged, 154/154 dispatch targets exact. Isolated rebuild reproduced trial11793, 18004 bytes, frame 688. 399 compiled, 18 tables exact, strict NONMATCH 3671 code bytes, five below D29. No gameplay test.

## December 28 - DoBehavior grapple roots active11780

DoBehavior 348 -> 345 differences (4156/4501). bs11766 declaration order tied, bs11769 sharing removed 16 bytes per vector, bs11771 separate delta lost. bs11777 uses shared ones in grapple pull and explicit sideLengthSq on the ledge. bv11779 confirmed t0/t1 at 384/388, destination 400..415 and unit 112 stored before calls and reloaded without intervening writes. No call movement, frame 688, 154/154 dispatch. Full isolated build reproduced trial11778 at 18004 bytes. 399 compiled, 18 exact tables, strict NONMATCH 3687 code bytes, five below 98%. No gameplay test.

## December 28 - DoBehavior ledge scheduling tests

Kept active11758. bs11759 tested 128 load and pin combinations at +3e10 with no gain. bs11762 moving the ledge 0.2f through f0 added 2-3 words. bs11763/65 changing store and travel order and vector move constraints at +3c30 tied or lost. Next investigate the stack lifetime of stepUnit (432 vs retail 512) and probe (448 vs 400) before revisiting scheduling.

## December 28 - DoBehavior bounce active11758

DoBehavior 357 -> 348 differing words (4153/4501). bs11752 shared merges did not improve scheduling. bs11755 variant 15 pins the two zero lanes, angle, distance, cosine and XY products at retail MMI packing. Only nine words changed, all to retail at +3da0..+3df8. bv11757 verified all 222 calls and 154 dispatch targets unchanged. Isolated rebuild reproduced trial11756, 3690 code bytes differ, 18 tables exact, 399 source functions. Camera bs11740..46 added a word, quicksand bs11748..49 tied. Still five below D29. No gameplay test.

## December 28 - DoBehavior grind speed active11735

bs11729 trial 90 computes combined speed separately from the clamp, with shared free vector subtraction and transfer helpers. bv11734 verified changes only +1ff8..2030, closest point minus position in vf2 survives until qmfc2 s0, combined speed clamped to zero. Rebuilt trial11733, 4144/4501 words (357 differ), 16874 matching bytes, 688 frame, unchanged 222 calls and 154 exact dispatch entries. Strict NONMATCH 3715 code bytes, all 18 tables exact. bs11721/23/26/27 rail-height store and flag changes tied or lost. bs11736/37 AccelDelt pins and order tied or lost. No gameplay test. Next inspect +0x4300.

## December 28 - DoBehavior grind damage and linked paths active11719

active11709 recovered two words in the grind attack. bv11707 confirmed the flags assignment follows the sine/cosine transfers, W stays zero, and the same damage record reaches both calls. Shared vecCopyXyzFree lost the register bindings. active11719 removed a volatile cast and moved linked initialization after i. bv11718 verified changes only +1774..178c with the unit store in the ordinary bc1f delay slot and both counter initializations preserved. Rebuilt trial11717, 4142/4501 words (359 differ), 16867 bytes matching, 688 frame, all 222 calls and 154 dispatch entries unchanged. All 18 tables exact. No gameplay test. bs11714/15 split and short-circuit dz comparisons lost alignment. Next investigate +0x2000.

## December 28 - DoBehavior stack lifetime comparison active11666

bv11680 maps retail unit-vector spill at sp+512 across swim, grind and ledge. Current ones is sp+112, teleport stride is sp+512 instead of sp+464. bs11668/69 and bs11671 lift and stride changes lost. bs11675 #4 got sqc2 into +2c68 with sp+112 instead of 0, no word gain. Local nonvolatile scratch disappears, volatile scratch stores before branch. bs11681 swim scratch reuse shrank frame to 672. bo11691 correct swim vf6 and vf3 but two nops at +384 instead of one before vrsqrt. bs11692 restoring length via alternate speed loads lost 13 words. bs11694 color and speed pointer changes tied or lost. Keep active11666. Next examine +0x1700 and +0x2200. No production edits.

## December 28 - DoBehavior teleport vector active11666

4138/4501 words, 16853 matching bytes, 363 differences. active11657 recovered three words using vf6 copy and vecSquareNew plus v1 zero transfer. bs11663 #1 uses shared vecSub3Free, ordered loads and earlier fastZero. bv11665 confirmed five further words and only +2c68 differs from +2bf0 through +2c84. Checked both zero and nonzero paths, unchanged 222 calls and exact 154 dispatch entries. Reproduced trial11664 at 18004 bytes, frame 688. All 18 tables match. No gameplay test. Next address +2c88 constant and stride scheduling after the normalization.

## December 28 - DoBehavior WALK_TO_POS active11643

DoBehavior now 4130/4501 words (371 differences), 16833 matching bytes. bs11640 #3 recovered 18 linked words by separating spherical and planar threshold and speed table reads. bv11642 verified only +2740..2804 changed, FastArcTan restored to +27bc from +27b8, 221 other calls unmoved, all 154 dispatch entries exact. Checked threshold at +12, speed at +8 or +24 and both multipliers. Rebuilt trial11641 at 18004 bytes, 688 frame. Strict NONMATCH 3756 code bytes, all 18 tables exact, 394/399 pass D29. No gameplay test. bs11644 angle and strength order tied or lost. Next examine +2c00.

## December 28 - DoBehavior rail correction active11625

DoBehavior 4112/4501 words (389 differences), 16773 matching bytes. bs11620 #13 keeps pre-height movement delta and post-height position separate. Shared vecAddZFree and vecToGprFree retained. Shared copy or vmax versions lost the gain. bv11624 verified identical load segments to trial11618 with two fewer pins, only +1afc..1b80 differ from active11588. Checked dz and height transfers, tick <= 48 and low-Z clamp. Rebuilt trial11621, 222 calls unchanged, 154 dispatch entries exact, 688 frame, 18004 bytes. Strict NONMATCH 3816 differing code bytes and zero table differences across 18 tables. 394/399 pass. No gameplay test. ap11606/08 earlier z angle and z1 transfer changes tied or lost.

## December 28 - RelativeZAngle scheduling active11588

av11591 linked 44 differences cluster at +004 (3), +0d4 (12), +14c (13), +294 (6), +45c (6), +568 (4). ap11592/93 merging sy directly or via pinned a3 scored at best 51/68 differences. ap11595 explicit lane transfers best 50 changed. ap11596..11600, 11604/05 trig stores, intermediate ordering, pins and cy/yy placement did not improve. ap11602/03 native zero raised differences to 46. No source changes. Next concentrate on first rotation and test loading the z angle through the existing rotation pointer earlier than the sy/cy stores.

## December 28 - ResetHero idle timings active11588

rh11582 #253 chained the equal 5.5f, 8.f and 5.f timings and dropped both volatile casts. rv11587 verified only seven words changed in +f9c..fc0, same idle values, initial position, rotation and noClank. 27 calls fixed, all other loaded bytes identical. Rebuilt trial11586 at 4104 bytes, frame 432, 831/1026 words and 3496 bytes matching. Strict NONMATCH 3835 code bytes, 18 tables exact, 394/399 meet D29. Remaining tail mismatch +f98..fa8 is an early 10.f store. rh11584/85/89/90 frequency placements and animation pins tied or lost. No gameplay test.

## December 28 - ResetHero saved registers active11552

rv11565/66 confirmed retail s6 holds CollOutput.push and s7 = s6 - 16 at +16c. Current s7 supplies rotation zero at +3d8 and +800. rh11568/70/72 tested shared push/ip, binding both merge inputs to t2 and GPR vector load. ro11571 confirms t2 fixes both merges but s7 then holds &hero->pos from +9c and calls shift. rh11573/75/78 gadget snapshot pointer, counter and vector-one orders tied or lost. ro11577 explicit dst swaps a0/v1 while counter stays a1. No production edits. Next investigate end-of-function scheduling separately from spawn registers.

## December 28 - ResetHero collision alignment study active11552

rv11553..57 verified linked calls. First ray +50c..548 needs two more words before the second armor path to compensate for two absolute D_220C10 loads vs retail GP. Second ray +930 has an additional zero-path scratch store and +970 calls CollLine_Fix two words later, then uses cached s7 for CollOutput.ip. rh11556/58..64 tested separate and combined ray loads, zero store, up pointer, armor and shared collision arguments. Combined rh11559 shortened both paths by two words. rh11561 firstUp pin moved first rotation two words late. rh11562 #8/24 gained two object bytes at equal word score. No promotion. Next investigate retaining CollOutput.ip across both paths independently from the vector inputs. ResetHero remains 828/1026.

## December 28 - Transitions register cleanup active11552

Removed reset, dx, point and testPoint register bindings. tv11551 verified identical linked load segments to active11533 and private rebuild reproduced trial11550. 3848 differing bytes, all 18 tables match. sp11535/36/38 found no gain from vector-one placement, six-operation permutations or respawn hero cursor changes. GB_GetResurrectionSpot still 28 words off. No gameplay test.

## December 28 - Grind probe active11533

Transitions 6115/6611 words, 496 differ. GetPathPoint fallback uses one pinned qmtc2 for the 48.f scale. Shared vecFromBitsV0Free did not improve words and pinned vecFromBits increased frame to 608 (ts11527/11532). Linked tv11531 changes confined to +3bd0..3be4, only first two loads reversed. Private rebuild reproduced trial11530, 592 frame, 393 calls, 154 exact dispatch entries, 3848 differing Guber code bytes, 18 exact tables. Wider crouch cleanup still spills to 608 even with loop permutations, scalar pin removals and grind references (ts11520..23). No gameplay test.

## December 28 - Pullshot changes active11519

Transitions now matches 6112/6611 words (499 differ). Replaced shared changeMovement with transitionState for pullshot and idle, removed the mode register pin. Private full link reproduced trial11517 with 592-byte frame, 393 calls in target order and 154 matching dispatch entries. Strict audit 3854 differing code bytes, all 18 tables exact. 394/399 meet D29. No gameplay test.

## December 28 - Walk changes active11507

Transitions 6098/6611 words, 24823 bytes. Gain 21. Reproduced trial11505. Removed walkChange and split jump bounce and walk scopes. All 21 changed words at +1ee8..2154 now retail exact per tv11506. All calls unchanged, all 154 entries exact. 592 frame, 26444 slot. Strict NONMATCH 3880 code bytes, zero differing table bytes, no size changes. No gameplay test. 394/399 pass D29. Next investigate remaining jumpChange and changeMovement users with direct calls plus balancing the three taunt cases.


## December 28 - All 18 tables exact, active11501

Transitions 6077/6611 words, 24756 bytes. Gain 192. active11489 moved ordinaryJump after attackJump, restored direct glove check, native grapple store, nested grind drop test and shared enterGrind, direct ledge grind and bailout calls. tv11486-88 verified GLOVE_ATTACK +6620, all 154 retail targets, final +6680 call, grind valid and timer/landing branches. Virtual call now +668c after both mapped pad calls, restoring retail target order. active11501 reproduced trial11498 replacing 63 explicit method/dest/actor jump sequences by transitionState then finish. Verified all 63 destinations and 1,0,1 flags. tv11499/11500 verified 110 changed words, 105 now exact, other 5 in GET_HIT with correct skydive and death flags. All 393 calls in retail order, only FadeToBlack (-2) and virtual at +3f00 (-1) displaced. All table bytes exact, no other loads changed, frame 592 size 26444. Strict NONMATCH 3947 code bytes. 394/399 pass D29. No gameplay test. ts11497 leaves three taunt paths and two movement paths shared due to alignment. Next try removing walkChange through direct calls, restoring timer ordering around +1f18.


## December 28 - Surf, grind attack and targeting active11462

Transitions 5885/6611 words, 24231 bytes. Gains 9/11/1 from trials 11444/11451/11460 reproduced in order. tv11445/46 checked IDLESURF strength then timer and SWIMSURF (53). tv11452/53 verified grind attack short circuit, GRIND_JUMP (40) and GRIND (39) via +1d44/+3004. tv11461 verified LOOK/TARGETING glide timer and FALL (6), removed previous/timer pins. Slot 15 flags 1,0,1 throughout. All 393 calls fixed, 592 frame, 26444 bytes, 153/154 dispatch matches. Strict NONMATCH 4472 code and one table byte. 394/399 pass D29. No gameplay test. ts11456 nested grind jump tests lost at least five words. Scratch linker script must replace 443 before substituting any scan ID containing 443.


## December 28 - Taunt fall active11435

Transitions 5864/6611 words, 24161 bytes. Reproduced trial11432. Gain 6. tv11433/34 verified previous GLIDE state before timer check and both paths including +53a4 loading FALL in the delay slot before +bf4. State 6 and flags 1,0,1 via +3004. All 393 calls fixed, 592 frame, 26444 bytes, 153/154 dispatch targets exact. Strict NONMATCH 4542 code plus one table byte. 394/399 pass D29. No gameplay test. ts11419/22/23/25/27 stuck probe pins shifted srand and MB_randRot. GET_HIT 11429 and speed tests 11436/39 lost. ot11437 aligns +25ac..25cc but adds a second nop before the square root.


## December 28 - Death state checks active11414

Transitions 5858/6611 words, 24138 bytes. Reproduced trial11402 then trial11412. Gain 45. tv11403/04 verified explicit states 150/151 then 43 and both paths to death (57) via +1d44. Later +482c loads vtable in delay slot. tv11413 verified +310..3ac only for height check. Retail low-byte flag and exclusions 118/153/126/122/49 exact, levels with remainder 5 choose 122 else 118 via +3004, slot 15 flags 1,0,1. All 393 calls fixed, 592 frame, 26444 bytes, 153/154 table matches. Strict NONMATCH 4565 code and one table byte. 394/399 pass D29. No gameplay test. Grind jump 11396 lost, respawn loop 11399 tied. Retained guard against final out-of-range player read.


## December 28 - Charge jump landing active11390

Transitions 5813/6611 words, 24042 bytes. Reproduced trial11388. 19 words changed +5d54..5dc4, gain 18. Separate landingState reload without volatile and timer before stickLanding. Only +5d90 differs locally, branch via +3004 to +6624 verified slot 15 with hero,6,1,0,1. All 393 calls fixed, 592 frame, size 26444, 153/154 table matches. Strict NONMATCH 4661 code and one table byte. 394/399 pass D29. No gameplay test. sp11370/72/74 trigonometry and both player loops tied or lost. Crouch 11376/78/79 and grind jump 11392/95 lost. Grind jump trial 35 is two words short by +39c0, missing slti and nop.


## December 28 - Walk slope active11366

Transitions 5795/6611 words, 23980 bytes. Reproduced trial11362. Eight words changed +1f18..1f44. Verified both offGood delay slots and slope branch via +3024, +3004, +6624 to slot 15 with hero,120,1,0,1. All 393 call sites unchanged, 592 frame, 26444 bytes, 153/154 dispatch matches. Strict NONMATCH 4723 code and one table byte. 394/399 pass D29. No gameplay test. ResetHero scans 11339-56 tied or lost including partner offset a2 with early bangle mask, ray zero stores, FPS transfers and idle store ordering. No ResetHero edits.


## December 28 - Grind switch active11336

Transitions 5792/6611 words, 23971 bytes. Reproduced trial11334, only +3bfc..3c48 changed. Checked both offset components into pextlw, current path t3 and path/closest stack references (s6/sp+200 and s7/sp+208). All 393 call sites unchanged, frame 592, size 26444. Table 153/154. Moving crouchChange or splitting a new attackChange (11323-24) caused widespread earlier merges. Strict NONMATCH 4732 code bytes plus one table byte. 394/399 pass D29. No gameplay test.


## December 28 - Particle velocity active11320

DoBehavior 4108/4501 words, 16754 bytes. Reproduced trial11317, changed +10ac..1110 only. Shared vecSetZFree scan 11313 reversed vf1/vf2, so pinned the retail vaddx.z and C++ gravity packing. Verified the two velocity stores and argument setup. 222 calls unchanged, 154/154 dispatch targets, 688 frame, 18004 bytes. Strict NONMATCH 4734 code bytes plus one table byte. 394/399 pass D29. No gameplay test. Walking 11294-96, glide 11306-07 tied at best. Direct ratio >= -0.2f in teleport added two nops before div.s, kept integer threshold.


## December 28 - Grind height active11291

DoBehavior now 4102/4501 words, 16746 bytes. Linked changes confined to +1ae8..1b80, reviewed height and rail clamp transfers. Reject trial11283 despite score (pextuw overwrites dz in v0). Walking and ledge scans 11273/74/76 did not improve. Reproduced trial11289, 222 calls unchanged, 154/154 dispatch targets, 688 frame. Strict NONMATCH 4742 code bytes plus one table byte. 394/399 pass D29. No gameplay test.


## December 28 - Bubble and bounce active11270

DoBehavior 4099/4501, 402 differences. Reproduced trial11253 on active11255 (+3) retaining the velocity before the Z add and trial11268 on active11270 (+11) scheduling the XY copy and separating airborne/grounded stores. bv11254 and bv11269 verified only +3e8..414 and +3df4..3e4c changed, 222 call positions and targets fixed, all 154 table entries exact. bs11262/64/67 shared vecSetZFree and unpinned flat lose the retail vf3 binding at +3e48/4c, hence single VU0_OP for vaddx.z on the grounded path. No scalar asm added. 18004 bytes, 688 frame. Strict NONMATCH 4756 code bytes plus one table byte. No gameplay tests.

## December 28 - Grind link search active11239

DoBehavior 4085/4501, 416 differences. bs11235 #18 checks GrindPathCnt before a do/while and reuses the vf3 unit vector loaded at +1768. Only +177c..17a8 changed. bv11238 confirms t0 count preserved before v0 reuse, inactive candidates increment and compare, 222 calls fixed and 154/154 table exact. Source reproduced trial11237 (18004 bytes, 688 frame). Strict NONMATCH 4801 code bytes plus one table byte. bs11240/42 split comparisons moved code. bs11245/47 teleport float test adds two nops after threshold load, integer variants tied. No gameplay tests.

## December 28 - Stuck direction branch active11226

Transitions 5790/6611 words, 821 differences. Trial11224 reproduced. ts11223 #1 writes direction before copying the step. +4d04 branch target restored, both paths store vf1 to 0(s7), then copy vf1 to vf2. Four changed words, one more exact word, two fewer matching bytes. 393 calls and table unchanged, strict NONMATCH 4830 code bytes plus one table byte. ts11213 rotation argument tied, ts11214 grouped vectors moved to sp+80, ts11217/18/20 and ts11228 explicit lengths and vector pins did not beat this. No gameplay tests.

## December 28 - Axis storage follow-up

Kept active11210. ts11211 in-place transitionRotate with earlier rotation declaration grew the frame to 608 in top candidates. ts11212 axis pointer in s1, preserving helper, best 5789 masked vs 5790 baseline. Next test passing rotation by reference from the caller and hoisting full zero vector via the helper.

## December 28 - Glide and stuck wind active11210

Transitions 5789/6611, 822 differences. Reproduced trial11202 (+25) and trial11208 (+3). Shared GLIDE changeMovement, .3f radius, s7 direction at sp+304 and wind stores. JumpOrSnapJumpCheck moved to retail +4b64. Verified 393 ordered calls and 153/154 dispatch entries unchanged, s5/s6/s7 pointer uses at +15dc and +3b68 paired correctly. 26444 bytes, frame 592. Strict NONMATCH 4828 code bytes plus one table byte. Next examine rotation at sp+336 vs retail +320 and axis at +320 vs +336. No gameplay tests.

## December 28 - RelativeZAngle scheduling tests against active11167

RelativeZAngle stays at 372/416 (44 differences). ap11169/71 register and transfer variants for +d4; ap11172/73/85/88 first matrix packing and ordering; ap11175 final m21 placement; ap11177/78/80 second rotation yc and products; ap11182/86 scratch writes all tied or lost. av11179 candidate 14 fixes +29c and +2a4 but displaces stores and negation through +2bc. ap11187 tested each of 23 remaining direct MMI packing, prot3w and qmtc2 sites with shared helpers, every single change regressed. No source changes. Next focus other functions or investigate initial hero pointer allocation before rotation.

## December 28 - Reset camera active11167

ResetHero 828/1026, 198 differences, 3483 matching bytes. rh11164 #93 camera settings pointer and stores changed only +e78 and +e80. All 27 calls fixed. Rebuilt corrected indentation and marker, PT_LOAD identical to trial11165, size 4104 frame 432. Strict NONMATCH 4918 code bytes plus one table byte. rh11154/55/58 second up vector pointer and armor mask combinations lost alignment. rh11161/63 direct -6 camera constant pins did not improve. No gameplay tests.

## December 28 - Resurrection reload analysis active11114

No source change. spotrtl11131.cc.lreg has shared high:SI pseudo 910, with REG_EQUIV and REG_DEAD at final fallback. spotrtl11131.cc.greg reload spills only 2,3,4. sp11139/40 found removing float zeroZ pin changes +19c to retail a2 and +1a4 matches, but moves +1f8 and +c28 and harms +9b4, net 33 vs 28. sp11146 settings permutations never place v0 at +638. sp11150 exhaustive 1024 subsets of ten scalar-to-MMI conversions yielded eight register patterns at 993 words, none improved 28. Every same-size candidate still uses v1/a0 at +638/+744. Avoid repeating pin-only searches. Investigate additional simultaneous register pressure in original vector construction or prioritize other functions.

## December 28 - Resurrection register tests against active11114

GB_GetResurrectionSpot remains 965/993 (28 differences). No candidate promoted. sp11126 probe 17 unpins all and pins cubes to t2. sp11127 confirms +298 lui v0 now correct, but +2a0 destination v1 instead of t1, +2b4/2b8 and +3b0 change to a separate induction variable, net 32 differences. sp11128 postincrement gets both +298 and +2a0 at the cost of downstream alignment, indexed sp11130 also regresses. sp11118 direct g_Hero[0] adds a copy of the high half at +c44. sp11119/21/22/24/29 position and pin changes cannot put vmaxw between the two multiplies. Next investigate high-half pseudo lifetime across basic blocks instead of local pointer casts. No source changes or gameplay tests.

## December 28 - Grind offset active11114

Transitions 5761/6611 words, 850 differences. Trial11112 reproduced. Two more exact words, eight fewer matching bytes. Only +0x33b8..34e8 changed, all 393 calls and 153 exact table entries preserved. Checked vf1/vf3 survive VU0_SIN_COS in vutext.vsm at 0xc60..0xd20. Strict NONMATCH 4922 code bytes plus one table byte. ts11099 matrix rows matched offsets but frame 608, ts11110 scratch probe and direct packed constants restored frame 592 and exact size but lost hundreds of words. No gameplay tests.

## December 28 - Grind probe active11095

Transitions 5759/6611 words, 852 differences. Reproduced trial11091, changes limited to +0x3358..3514. Checked radius f12 and position vf3 live ranges. 393 calls and table unchanged (153/154), strict NONMATCH 4914 code bytes plus one table byte. Retail rotation/trig at sp+16/32, three matrix stores at +48/64/80, current rotation/trig at +48/64. ts11079/82/87 shared attack call shifts earlier merges by up to 16 words, rejected. No gameplay tests.

## December 28 - Pullshot dispatch active11077

Transitions 5750/6611 words, 861 differences. Trial11075 reproduced from source. Both idle paths share changeMovement. PULLSHOT_PULL dispatch now exact at +0x3010. 153/154 entries exact, only GLOVE_ATTACK remains (+0x6638 vs retail +0x6620). All 393 call locations/targets stable, 592 frame, 26444 bytes. Outside function and table unchanged. Strict NONMATCH 4960 code bytes plus one table byte. ts11065 rerouting walloper/glove to crouchChange disrupted earlier code. No gameplay tests.

## December 28 - Walk speed active11063

DoBehavior 4080/4501 words, 421 differences. Trial11060 reproduced. Spherical WALK_TO_POS now stores ideal thrust once on each path after comparison. Only +0x2768..2788 changed, same calls and 154/154 dispatch entries. Strict NONMATCH 5019 code bytes plus two table bytes. bs11059/61 speed scale and comparison locals did not improve. No gameplay tests.

## December 28 - Grind switch active11053

DoBehavior 4079/4501 words, 422 differences. Keep incremented tick and derive rail height from the loaded vector. Trial11051 reproduced, only +0x1a3c..1b70 changed, calls unmoved, 154/154 dispatch entries exact. Strict NONMATCH 5022 code bytes and two table bytes. bs11050 explicit rise transfer shifted downstream code. No gameplay tests.

## December 28 - Electric hit and jump ledge active11041

Transitions 5736/6611 (+11). Trial11039 uses changeMovement for ledge 23, death 57 and idle 0. Verified +0x6070..60d8 matches except three branches to the equivalent shared call at +0x3000. All 393 calls and tables unchanged. Strict NONMATCH 5044 code and two table bytes. GB_GetResurrectionSpot scans sp11030/32/33 tied at 28. No gain from moving vecOne, changing ax/ay register lifetimes or reordering the later float transfers.

## December 28 - Pullshot and bounce active11027

Transitions 5725/6611 (+12). Active11017 routes wrong gadget via idle setup at +0x4754. Active11027 unpins bounce, uses s32 then tests low byte and shares jumpChange. Verified flag branches +0x53c8..5400 exact, KillSoundByID with 25 before state 121, all 393 calls and tables unchanged. Strict NONMATCH 5081 code and two table bytes. States 34/141 remain. Direct jump call in glove shifts tail by 15 words (11005..07), moving changeMovement to grapple or pull exits shifts skid (11009..14).

## December 28 - Four dispatch entries active11002

Transitions 5713/6611 (+37), 152/154 dispatch entries. Active10986 restored GET_HIT_SURF and FLAIL_ATTACK, active10998 GLIDE and active11002 LEDGE_GRAB. Verified all 393 call sites unchanged and shared movement via +0x3000, jump +0x1d44 and zero-init +0x6620. All three clean links reproduced. Strict NONMATCH 5110 code and two table bytes. tv11003 verified remaining IDs 34 (+0x6638 should be +0x6620, shared virtual call placed before state) and 141 (+0x300c should be +0x3010). Keep changeMovement reachable by glide and grind if altering pullshot.

## December 28 - Idle surf and slope slide active10976

Transitions 5676/6611 (+27), 148/154 dispatch entries. Trial10967 countdown scans ten player slots, guards last load, restores IDLESURF +0x166c and four calls. FadeToBlack now +0x1620 instead of +0x1628. Trial10974 restored SLOPESLIDE +0x46d8 via direct local timeout check and shared ledge, fall and idle exits. Only +0x46c8..0x475c and that dispatch entry changed since active10970. Both links reproduced with original 592 frame and 393 call targets. Strict NONMATCH 5247 code and six table bytes. Remaining state IDs 8,23,34,116,141,145.

## December 28 - Position states active10951

Transitions 5649/6611 (+17), 146/154 exact dispatch entries. Scan 10944 index 9 shared jumpChange for position states, cleaned unused charge locals in 10948. SKID_TO_POS +0x2858 and IDLE_TO_POS +0x2874 now exact, UpdateWalkAnim +0x2848 restored. Verified all call targets and unchanged bytes beyond +0x26dc..0x2940 and the two corrected table entries. Trial10949 reproduced, strict NONMATCH 5350 code and eight table bytes. Pullshot trials 10952..58 rejected, sharing idle paths merges skid dispatch code. Remaining state IDs 8,23,34,54,116,120,141,145.

## December 28 - Idle walk and jump landing active10930

Transitions 5632/6611. Active10920 recovered 27 words using the strafe result directly and sharing the walk exit, both footsteps realigned. Trial10927 recovered 34 more, removing the modes pin and two volatile casts. Verified ordinary/flip/run state IDs 7/11/9, both GetSnapJumpDir and JumpLandTransitions at retail positions. Only shared branch destinations differ within +0x5bd0..0x5d50. Calls and tables preserved, reproduced trial10927. Strict NONMATCH 5416 code and 10 table bytes. Grind matrix 10921..23 scratch reuse shrank frame to 576, angle and axis stores need joint work.

## December 28 - Ledge probe scratch active10912

Transitions 5571/6611 (+10). Scan 10907 variant 6, linked trial10909. Both probes use scratch[0] for sine and cosine at retail offsets 16/20, in reverse store order. Both UpdateLedge calls realigned (+0x43b8 and +0x44b0), traversal 25/26 via jumpChange. Only +0x4390..0x44c8 changed, tables unchanged. Strict NONMATCH 5624 code and 10 table bytes. Removing volatile noStand in crouch adds a word, sharing slope via jumpChange collapses crouchInit and shifts other sections (10898..10905).

## December 28 - Walk button and ledges active10895

Transitions 5561/6611. Active10868 gained nine from button selection and walk exit. Active10875 gained 31 from saving the left probe pointer in s0 across FastAddRots and sharing ledge jump. Active10895 gained 18 from scratch[0] trig, direct rotation argument, ordinary flag read and shared idle. Verified UpdateLedge at retail +0x45d8 and idle 24 via +0x1d44. All tables unchanged. Trial10893 reproduced, strict NONMATCH 5658 code and 10 table bytes. Probe macro experiment h10886 plus both traverse exits gains only two more words. Consider scheduling the sine and cosine stores separately. Other drift at +0x2e80 and +0x4b00.

## December 28 - Walk taunts and footsteps active10863

Transitions 5503/6611. Active10854 gained 31 words realigning six taunt calls. Removed unused startTransitionTaunt. Active10863 gained 13 by moving groundType after the movement test and sharing beginWalk via jumpChange. Both PlayFootStep calls realigned, branches at +0xb6c/4fe0/5078 still load v1 in the delay slot. Reproduced trial10861, all tables unchanged. Strict NONMATCH 5852 code and 10 table bytes. Glide probes 10844/46/47: hoisting quaternion zero grew frame to 608, try reusing existing vec4 scratch and passing zero into transitionRotate. +0xd50 needs shared walk exit balanced by button select.

## December 28 - Magnetic jump and hit recovery active10840

Transitions 5459/6611. Active10822 gained 29 words, matching +0x950..0xa24 except two shared branches. Scan 10836 gained 39 by sharing jumpChange for hit exits and crouchChange for idle after ScaleMotion. Verified fall, death, targeting and idle arguments and timer threshold. ScaleMotion realigned at +0x624c, other calls and table unchanged. Only +0x60f0..0x6264 changed vs active10822. Reproduced trial10837, strict NONMATCH 6007 code and 10 table bytes. Next investigate +0x4b18 or +0xd54.

## December 28 - Idle slope and fall active10815

Transitions 5391/6611 (+33). Scan 10811 shares slope and fall via jumpChange, ordering the fall assignments to avoid GCC merging with skid, and compares mode directly in s1. Verified s2 holds 1 for mode, button and look checks. All calls and dispatch entries unchanged, trial10812 reproduced. Strict NONMATCH 6261 code and 10 table bytes. Next check +0x950..0xa10 magnetic jump or +0x61a0.

## December 28 - Idle taunts active10807

Transitions gained 50 words (5358/6611). Scan 10802 variant 88 with unused startPoint label removed in 10803. All eight shifted calls realigned. Verified all three taunt state inputs and walk branches at +0xe58/+0xe7c. Trial10804 reproduced, all tables unchanged, strict NONMATCH 6388 code bytes and 10 table bytes. Scan 10809 found no gains from pinning mode/button alone.

## December 28 - Skid dispatch and grind landing active10799

Transitions 5308/6611. Active10790 gained 11 words by sharing the grind animation exit and testing a byte landing flag. Scan 10795 index 20 gained 56 more by assigning jumpActor first on the magnetic attack exit, sharing jumpChange for skid fall and idle and crouchChange for zero-init idle. SKID now targets retail +0x2cec (144/154), all three moved calls at retail positions. Verified jump and idle arguments, call targets, unchanged loads elsewhere and reproduced trial10796. Strict NONMATCH 6572 code and 10 table bytes. Next +0x760 and +0x884 have +1 drift, +0x61a0 has +2. See tv10783.

## December 28 - Shared zip active10781

Transitions gained nine words (5241/6611). Scan 10777 variant 6 uses jumpChange for zip (115), orders grind fall noGrind/noLedge/noInput as retail and advances the finish reload into the branch delay slot. Verified redirected zip checks and all call sites and tables. Reproduced trial10778. Strict NONMATCH 6838 code bytes and 11 table bytes. The subtraction at +0x3ecc still schedules late. Try sharing jumpChange elsewhere when setup is one word long.

## December 28 - Shared grind jump active10776

Transitions gained 19 words (5232/6611). Scan 10773 shares jumpChange between attack and grind, with ordinary jump 7 via +0x1d38 and grind jump 40 via +0x1d44. Verified +0x35ec through +0x3663 exact. All 393 call sites and table unchanged. Reproduced trial10774. Strict NONMATCH 6864 code bytes and 11 table bytes. Try sharing zip at +0x3f30 with jumpChange and isolating the grind height comparison.

## December 28 - Grind fall active10770

Transitions 5213/6611. Scan 10767 variant 32 pinned the fall argument like the earlier grind exit. Only +0x3ef0 and +0x3ef4 exchanged instructions. All calls and dispatch entries unchanged. Reproduced trial10768, 6926 code and 11 table bytes differ. Next investigate sharing the +0x35e4 grind jump and ordinaryJump tail to remove the extra a2 setup.

## December 28 - Grind state reload active10763

Transitions gained ten matches (5212/6611). Verified the grind attack timer store precedes the state reload, pitch and yaw reach the correct VU calls, and all 393 calls and the dispatch table remain unchanged. Isolated link reproduced trial10761. Strict NONMATCH with 6928 code bytes and 11 table bytes differing. Five functions below 98%.

## December 28 - Charge camera length active10745

Transitions 5202/6611 (+1), 21876 matching bytes. ts10736 trial 64 restores scratch[0] for charge stop camera. tv10744 verified only +249c changed, now retail sqc2 vf1,16(sp) in the length branch delay slot. All 393 calls and table unchanged (143/154 exact). live10745 reproduced trial10743, 26444 bytes, 592 frame, 399 compiled, no retained. Strict NONMATCH 6952 code and 11 table bytes. No gameplay test. ts10736/38/41/42/46 separate vf2 and vf3 ones generally pull bounce initialization into +2578, drifting through +25c8. Next look at +3054..32d0 or +3400.

## December 28 - Walk jump, grind and wade active10733

Transitions 5201/6611 (+30), 21873 matching bytes. ts10721 trial 39 reuses walkChange for RUN_JUMP and GRIND, tests state before shallow water and unpins strafeCenter (+28). tv10725/26 verified five branches to +20b0 all load v1, a1=9/39 via +1f38. Pad_MappedPad and OutsideStrafeDirTolerance now retail +20c8/+2168. ts10730 trial 24 uses f2 scale and vecStore (+2), tv10732 only +2334..233c reordered. All 393 targets preserved, 143/154 dispatch entries exact. live10727/33 reproduced trial10724/31, 26444 bytes, 592 frame, 399 compiled zero retained. Strict NONMATCH 6955 code and 11 table bytes. No gameplay test. Next inspect +2400..25cc or +3400.

## December 28 - Walk floor check active10718

Transitions 5171/6611 (+11), 21782 bytes. ts10714 #100 shares JUMP_BOUNCE idle, slope and fall. Removed unused attackIdle label. tv10717 confirmed only +1ed8..1fa8 changed, a1=0/120/6 through +1f38, vtable slot 15 and a2=1. CheckFloorOkAhead now retail +1f8c, other 392 calls unchanged, 143/154 dispatch exact. live10718 reproduced trial10716, 26444 bytes, frame 592, 399 compiled, no retained. Strict NONMATCH 7046 code and 11 table bytes. No gameplay test. ts10709..12 local idle and jump relocation did not improve, ts10719 slope check reorder tied or lost. Next inspect +20bc..21c0 or +3400.

## December 28 - Combo and throw state exit active10707

Transitions 5160/6611 (+33), 21756 bytes. ts10699 #16 tests interping first and shares LOOK/WALK/JUMP transition (+20), ts10704 #17 moves shared call after ordinaryJump (+13). tv10701/02/06 verified all eight incoming branches and delay slots. Look/walk set a1=1/2 to +1d44, ordinary jump sets a1=7 through +1d38/3c/40 with v1 and a0 loaded. All 393 call sites and 154 table entries unchanged, 143 exact. live10703/07 reproduced trial10700/05, 26444 bytes, 592 frame, 399 compiled, zero retained, strict NONMATCH 7072 code and 11 table bytes. Gameplay untested. Next inspect +1d18..1d6c trying local idle call or +1ee0.

## December 28 - Crouch look and slope active10693

Transitions 5127/6611 (+13), 21649 matching bytes. ts10690 #1 shares LOOK and SLOPESLIDE with separate init (0/1) and reads noStand after timeout. tv10692 verified only +2df4..2efc changed, Pad_MappedPad from +2ea4 to retail +2ea0, CrouchJumpTransitions still retail +2f00. Both paths load v1, actor a0 and states 1/120 to +6620. All 393 targets and 154 dispatch entries unchanged, 143 exact. live10693 reproduced trial10691, frame 592, 26444 bytes, 399 compiled, 0 retained, strict NONMATCH 7179 code and 11 table bytes. Gameplay untested. ts10694 removing volatile noStand or sharing with changeMovement shifted later calls. Next inspect +1b28..1c98 or +3400.

## December 28 - Grapple trigger and crouch active10678

Transitions 5114/6611 (+19), 21612 bytes. ts10673 variant 43 shares fall, pullshot pull and grapple pull call, checks previous state before timer per retail. tv10676/77 confirmed a1=6,141,36 via +3000 vtable slot 15 with a2=1. Five external branches follow idle at +301c/3020. GRAPPLE_SHOOT now retail +3030 and MB_MayaFrameTrigger +3038, PULLSHOT_PULL +300c now one early. 143/154 exact, all 393 call targets unchanged. live10678 reproduced trial10675, 26444 bytes, 592 frame, 399 compiled, zero retained. Strict NONMATCH 7216 code and 11 table bytes. No gameplay test. ts10679 target alias and idle call changes no gain. Next inspect +2e78..2f00 or +3400.

## December 28 - Attack exit order active10662

Transitions 5095/6611 (+24), 21545 matching bytes. ts10659 #1 tests interping before etcTransFrm as retail, shares jump/flail idle call. tv10661 confirmed jump a2=0, flail a2=1, both a1=0 and vtable 15 via +6620. Gadget 15 branches to combo at +1b28. Changed code confined to +1a84..1b24. Pad_MappedPad and PadRingBitsOn now retail +1ab0 and +1ac4, all 393 targets and dispatch unchanged, 142/154 exact. FLAIL_ATTACK remains one word early. live10662 reproduced trial10660, 26444 bytes, 592 frame, 399 compiled, zero retained. Strict NONMATCH 7283 code bytes and 12 table bytes. Gameplay untested. Next inspect +2ff0..3054, state 141 two words early and 35 one early.

## December 27 - Position method loads active10647

Transitions 5071/6611 (+8), 21453 matching bytes. ts10630 #2 pins methods to v1 (+2). ts10639 #2 reorders methods before actor on walkToPos (+2), ts10643 #2 does the same for charge bounce (+4). tv10634/41/45/46 checked exact diffs. At +2654 bnel loads v1 only when taken, fallthrough sets camera a0 at +26b4 then reloads v1 at +26d4. Both set actor a0 at +26d8. All 393 calls and 154 dispatch entries unchanged (142 exact). live10635/42/47 reproduced linked trials 10633/40/44, 26444 bytes, 592 frame, strict NONMATCH 7375 code and 12 table bytes. No gameplay test. ts10632 shared SKID and D_21DE3C paths shift quicksand one late. Next investigate +1b0c or +3010.

## December 27 - Walk target and charge dispatch active10628

Transitions 5063/6611 (+61), 21430 matching bytes. ts10622 #42 shared charge bounce and position state call with actor in a0. tv10624/27 verified vtable slot 15 and states 121, 102 and 100, including branch at +2654. WALK_TO_POS now retail +26e4, IDLE_TO_POS starts +2880 instead of +2878 (retail +2874), SKID_TO_POS unchanged +2860. 142/154 exact. All 393 targets preserved, only call position change +28cc to retail +28d0. No code edits outside +2654..2944 in linked image. live10628 reproduced trial10623, 26444 bytes, 592 frame, strict NONMATCH 7398 code and 12 table bytes. Zero retained, 394/399 D29. No gameplay test. ts10625/26 skid sharing and changeDest relocation lost matches. Next try pinning methods to v1 and different SKID_TO_POS tail to shorten +2844..2880.

## December 27 - Shared surface transitions active10613

Transitions 5002/6611 (+25), 21213 bytes. ts10609 #1 shares WATER_JUMP and both IDLESURF transitions, removes WADE pin, uses D25 fastZeroOrdered for retail li 0 (only x used by vaddx.z). tv10611 verified changed code +1780..18d4 only. Calls at +1800 and +1830 now retail, other sites unchanged, same 393 targets. Water jump sets a1=18,a2=1 to +18cc. Idle and recovery set a2=1/0 respectively before +18c8 sets a1=54. All load vtable slot 15 and use +6624. GET_HIT_SURF changed +18b8 to +18b0, starts on state timer load, still one word off +18b4. 141/154 exact preserved. live10613 reproduced trial10610, frame 592, 26444 bytes. Strict NONMATCH 7615 code and 13 table bytes. 399 compiled, zero retained. No gameplay test. ts10612 ordering alone did not improve. Next try changing movz to movn for animation 11/6 at +1834 or examine +26e4.

## December 27 - Wade state argument active10590

Transitions 4977/6611 (+1), 21128 bytes. ts10587 trial 2 pins WADE to a1. tv10589 only +17f8 and +17fc swapped, vtable slot 15, state 114 and args 0,0,1. All 393 calls and 154 dispatch entries unchanged (141 exact). live10590 reproduced trial10588, strict NONMATCH 7700 code and 13 table bytes, 399 compiled, no retained. Gameplay untested. ts10579 countdown shortens by two, ts10583/84 pointer and index loops no gain, ts10586/91 animation argument variants tied. IDLESURF still -1, GET_HIT_SURF +1. Next consider sharing SWIMSURF water jump via explicit state variable with the final idle-surf transition and restore retail qmtc2 zero at +1840.

## December 27 - Slope slide call alignment active10576

Transitions 4976/6611 words (+18), 21125 matching bytes. ts10563 #25 shared ledge jump and slope fall transition. tv10575 checked only +46c8..475c changed and dispatch 120 moved from +46dc to +46d4 (still one word off retail +46d8, now early). This is the actual start lbu isLocal. All 141 exact entries preserved. Pad branch carries a1=27 and loads v1 on jump to +474c. Slope falling sets a1=6, grounded goes to +3018. All three changed call sites now retail +46fc, +471c, +4728, same 393 targets. live10576 reproduced trial10574 with 26444 bytes, frame 592, 399 compiled, no retained, strict NONMATCH 7703 code and 13 table bytes. No gameplay test. ts10567 grind landing / LEDGE_GRAB sharing, ts10570..72 separate ledge jump and slope call variants did not fix either entry. Next address +166c or +18b4.

## December 27 - Electric hit dispatch active10557

Transitions now matches 4958/6611 words (+4), 21057 bytes. ts10554 #27 shares the ledge and death state call. tv10556 confirmed state 144 moved from +6098 to retail +6094, 141/154 exact dispatch entries, all 393 call sites unchanged and only +6074..60d4 changed in code. Verified branch to +60c0 carries a1=23 for valid non-flip ledge, death gets 57, surviving hit branches to idle. live10557 reproduced trial10555 after label indentation cleanup, 26444 bytes, 592 frame. Strict NONMATCH 7771 code bytes and 13 table bytes, 399 compiled, 394 meet D29, no gameplay test. ts10540..42 partial grind axes failed to improve. ts10546 #34 shifted SKID from +1 to -1 and failed table check, ts10548/50/52 no fix. Next investigate +46d8 or +4128.

## December 27 - Grind offset ordering active10539

Transitions 21034 matching bytes (+4), unchanged 4954/6611 words. ts10532 trial 7 builds localOffset after yaw before matrix axes. tv10538 confirmed vf1 offset loaded after all vcallms, vf3 position and vf4/2/6 axes preserved, all calls and tables unchanged, changes confined to +3390..34ec. live10539 reproduced trial10537, strict NONMATCH 7794 code and 14 table bytes. No gameplay test. ts10526/27 shared ledge and explicit vtable trials did not improve words. Retail builds partial packed axis before yaw at +344c, next investigate splitting transitionXYZ there.

## December 27 - Transitions shared glide change active10525

Transitions now matches 4954/6611 words (+9), 21030 matching bytes. SKYDIVE, GLIDE release and ledge grab share the next state call. Direct offGood guard preserves unordered float behavior. tv10524 checked identical call sites and targets, unchanged table (140/154 retail entries), unchanged loads outside Transitions. live10525 reproduced the trial, 26444 bytes, 592 frame. Strict NONMATCH expected (7798 code bytes and 14 table bytes across Guber). Zero INCLUDE_ASM, 394/399 meet D29. GLIDE still starts one word early. No runtime testing.

## December 27 - Transitions ledge probe products active10513

ts10510 #5 computes the scaled sine and cosine before forming the rotation pointer. ts10509 individual pin removal and wordsMergeLow lost matches; ts10510 unpinned pextlw also lost two. lt10511 applied the shared macro. tv10512 verified only eight changes +4390..439c and +4488..4494, preserving the sine store and packing the same float bits in the same order. All 393 calls unchanged, 140/154 dispatch entries exact, no other loaded changes. live10513 reproduced 4945/6611 (+6), 20988 matching bytes, 26444 size, 592 frame. Strict NONMATCH 7840 code and 14 table bytes; 399 compiled with no retained functions or slot changes. No gameplay test. Next inspect glide entry and motion checks around +4e24.

## December 27 - Transitions ledge dispatch active10499

Transitions 4939/6611 (+4), 20968 matching bytes, 140/154 exact dispatch targets (+2). LEDGE_TRAVERSE_LEFT and RIGHT now both at retail +44cc. ts10494 #1 pins testPoint to s0 and packs the two scaled trig products via pextlw; individual pin removal and wordsMergeLow lost matches. tv10496 verified 393 targets in order, only the right probe UpdateLedge moved +44b0 to +44ac with correct args and sp+272 probe. Traverse uses sp+288 and s1 rotation. No unrelated loaded byte changes. lt10497 removed the redundant macro selector with identical loaded bytes. live10499 reproduced trial10495, size 26444 frame 592. Strict NONMATCH 7860 code +14 table bytes, 399 compiled zero retained no slot changes. No gameplay test. Future probes should use the three-argument probeLedge. Next inspect the two trig products and stack writes in that macro around +4384/+4480.

## December 27 - Transitions branch and dispatch audit

active10445 retained. tv10446 lists all 16 shifted dispatch indices: 3,8,23,25,26,34,35,54,100,101,102,116,120,141,144,145. ts10450/52 restoring shared jump tail removes 57 words; expanding all direct transitions still leaves 1 short with drift up to 12 in the middle. ts10460..62 hit recovery alternatives tied at best. ts10472 #1 gets state 144 at +6094 via grabLedge and volatile state access, loses 2 code matches. ts10474/77/78 direct test with that entry put the next state one word off. ts10479 timer compensation lost 13 matches. No source change. Next examine +4128..44cc for shared jump or ledge logic instead of final hit paths.

## December 27 - DoBehavior grind slope active10445

bs10442 #1 reads the path height between qWait and qRead without additional pins. bv10444 verified four instructions reordered only at +1e34..1e44, same distance and path Z minus closest point Z, 222 calls unchanged, 154/154 dispatch entries retail. live10445 reproduced trial10443 at 4074/4501 (+1), 16633 matching bytes, size 18004 and frame 688. Strict NONMATCH 7880 code and 16 table bytes, no retained entries or size changes. No gameplay test. bs10434 #97 same approach for grapple ties words, bs10439/41 shared slope helper grew the function. Next inspect the remaining dispatch differences in Transitions.

## December 27 - DoBehavior grapple offset active10426

bs10419 #1 uses in-place pcpyld on zw and the vf1 position load. Removing the individual instructions or pin in #2..8 lost matches. bv10421 checked cosine low/sine high, zero upper pair, position plus offset and target minus base. bs10423 #1 then moves both trig stores before x transfer. bv10425 verified only +33f4/+33f8 swapped. live10422 and live10426 reproduced both trials. DoBehavior 4073/4501 (+12), 16628 bytes exact, 18004 size and 688 frame. 222 calls unchanged and 154/154 dispatch targets retail. Strict NONMATCH 7885 code and 16 table bytes, 399 compiled, no retained or size changes. No gameplay test. Keep the defined blank at +3404. Next inspect the preceding FastArcTan height at +3334 and nearby call offsets.

## December 27 - DoBehavior grapple pull active10409

bs10404 #1 separates the grapple unit vector from ones, drops an unused square store, and splits the speed transfer. bv10407/08 verified sp+384 unit slot from +30ac to +342c with no intervening accesses, sp+400/+404 call args and sp+416 destination with consistent reads. All 222 calls and 154/154 dispatch entries unchanged. live10409 reproduced trial10406 at 4061/4501 (+3), 16594 matching bytes, 688 frame and 18004 bytes. Strict NONMATCH 7919 code and 16 table bytes. All 399 compiled, no retained entries or slot changes. No gameplay test. Next inspect +33f0..3428 for position register and packed offset scheduling. Retail +3404 reads sp+496 with no observed preceding vector store, keep defined source for vecCopyXyzFree.

## December 27 - DoBehavior grind height load active10386

bs10381 #17 pins the retail lqc2 to vf1. Plain C++, vecLoad/vecLoadFree and unpinned VU0_ASM in bs10378/82/85 swapped vf1 and vf2 or moved the transfer. bv10384 verified only +0x21c8 and +0x21cc changed: lqc2 now precedes mfc1 as in retail. All 222 calls and 154/154 dispatch targets unchanged. live10386 reproduced trial10383, 4058/4501 words, 16575 matching bytes, 18004 size, 688 frame. Strict NONMATCH 7938 code and 16 table bytes; no slot changes, no retained entries. No gameplay test. bs10371/75 moving work[0] before valid branch shifted it instead of filling delay slot. Next investigate +0x3430 vf2 transfer and pull vector square.

## December 27 - Bounded hero iteration tests

active10331 retained. sv10351/53 confirmed the retail bgez delay load and array setup. sp10354/55/56/57/60/61 bounded cursor alternatives avoid the unused read after the tenth hero. sp10357 #2 fits at 993 words but the compiler rotates the loop, putting a branch at +c80, a load at +c88, and shifting 21 words (49 total differences vs 28). sp10358 captures those locations. Existing integer cursor still reads the next word on the PS2 as retail does, a portability risk. sp10365 volatile trig stores and one scheduling did not reverse +918. No production changes. Next focus on another function rather than repeating hero cursor tests.

## December 27 - Partner pointer and home spawn probes

Keep active10331. rh10333/35/36/44 changing pool, origin and load helpers did not improve +24c..25c or +674..684. rh10339/41 passing CollOutputPush to both paths produced retail s6 at +6ec but removed the second address setup, shifting the sphere loop. rv10342 shows the consequent branch drift. sp10349/50 tried explicitly computing the team array offset in a1 and pinning team and data pointers for both home spawn checks or node only. Best changed candidates had 30 and 29 differences vs 28. No production edits. Next inspect +298 and +c3c together for shared g_Hero high half allocation, avoiding cross-field pointer arithmetic.

## December 27 - ResetHero partner axis address active10331

rh10328 #1 pins the reloaded object array to v1 and adds its 32-bit address to the byte displacement. rv10330 verified only +0x294 and +0x6c0 changed, both addu v1,v1,s3 to addu v1,s3,v1. All 27 calls unchanged. live10331 reproduced trial10329. ResetHero 826/1026 (+2), 3479 matching bytes, 4104 bytes and 432 frame. Strict NONMATCH 7944 code and 16 table bytes, no slot changes or retained entries. No gameplay test. rh10313/15/16/19/22 endpoints and collision args did not improve; separate calls duplicate jal, shared tail merges early. rh10324 rotation setup did not improve. Next examine first partner start load +24c..25c and corresponding second path.

## December 27 - ResetHero spawn ray unit loads active10311

rh10307 #1 uses vecCopy, vecSquareNewFree, accSum2 and accAddZSelf with vf5 for both spawn paths. No new inline assembly. rv10310 confirms all 27 calls unchanged and all six moved pointer spills have corresponding reloads. Same 432-byte frame, 4104-byte slot. The unit loads are now at the correct offsets in vf5 but sp+272 still differs from retail sp+288. ResetHero 824/1026 (+6), 3475 matching bytes. live10311 reproduced trial10309; 399 compiled, zero retained, no size changes, strict NONMATCH 7948 code and 16 table bytes. No gameplay test. Next inspect +4fc..548 and +928..970 together for matching bottom/top endpoint scheduling.

## December 27 - ResetHero scratch lifetime and rotation probes

rv10285/88/92/95 show retail s8 = sp+208 only used for nonzero final normalization, all other axis accesses direct. Retail stores both upward squares at sp+32 (+4d4, +8fc). rh10286/89/91 moving the axis into scratch or grouping it with the final ray disturbed s8 or reduced the frame to 416. rh10293 #1 scored 821 vs 820 but left an unused vector at +0x20 in resetScratch_t, so rejected. No retail sp+64 reference seen. rh10297 rotation aliases/volatile stores did not fix +388/+a28. Keep active10271. Next target the shared vecOneFree spill (retail sp+288 instead of sp+272), seven accesses including the prologue.

## December 27 - ResetHero camera and gadget loop probes

Retained active10271. rh10276/77 tested FPS slot, targeting pointer, camera index and owner ordering and playerSlot allocation. rh10279/81/83/84 tested the first gadget snapshot with indexed, address-stride, typed Gadget pointer and independent counters. No higher exact-slot score in 1216 trials. Pinned countdown with indexed source introduces multiply (rv10280), explicit pointer increment leads to branch-likely and extra move (rv10282). Next investigate lifetime of the upAxis pointer vs ray base in the prologue, affecting multiple sp-relative offsets.

## December 27 - ResetHero final ray stores active10271

Compute the bottom endpoint first and store it after the top endpoint. Only +0xbd0 and +0xbd8 changed, both now exact. All 27 calls unchanged. ResetHero 208 differing words, 4104 bytes. 394/399 meet D29, zero INCLUDE_ASM, strict NONMATCH 7971 code bytes and 16 table bytes. No gameplay test.

## December 27 - ResetHero special idle settings active10264

ResetHero 816/1026 (+1), 3448 matching bytes. rh10261 #65 moves the last idle minimum repeat assignment. rv10263 verified only three independent stores at +f9c, +fbc and +fc0 reordered with unchanged register and destination pairs. All other loaded bytes and all 27 calls unchanged. live10264 reproduced trial10262, frame 432 size 4104. Strict NONMATCH 7975 code +16 table bytes, 399 compiled, no retained entries or size changes. No gameplay test. rh10252/54/60 other idle permutations, rh10255 owner pins and rh10258 FPS offsets did not improve. Next inspect final rotation +b00..bd4 and HeroResetRotation.inl.

## December 27 - ResetHero second ray active10246

ResetHero 815/1026 (+1), 3446 matching bytes. rh10243 #1 uses vecLoadFree for work.secondUp. rv10245 verified only +938/+93c swap the stack store and pMoby load. All 27 calls unchanged. live10246 reproduced trial10244, frame 432 size 4104. Strict NONMATCH 7977 code +16 table bytes, 399 compiled, zero retained and size changes. No gameplay test. rh10236 partner pointer variants, rh10240 ip pin, rh10248/49 first gadget snapshot alternatives did not improve. Next inspect final gadget restoration +f38..1008.

## December 27 - Rail landing active10233

Transitions 4935/6611 (+6), 20948 matching bytes. ts10229 #2 uses floatBits and vecStore. tv10231 verified eight changed instructions +3e9c..3ebc. Corrected Z transferred via v0 to vf2 before v1 reused for land_timer. Only timer constant and masked Z add reversed in landing body. 393 calls and dispatch unchanged, 138/154 exact. live10233 reproduced trial10230, frame 592, 26444 bytes. Strict NONMATCH 7981 code +16 table bytes, 399 compiled, no retained entries or size changes. No gameplay test. ts10232 alternative VU scheduling tied at best. Next investigate +3ecc fall threshold and ZIP tail together or switch to ResetHero.

## December 27 - Shared probe packing active10219

Transitions 4929/6611 (+1), 20922 matching bytes. ts10214 #17 applied to probeLedge in lt10216. Both sides use wordsClearHigh and no sine pin. tv10217 verified six changes +4384..43a0 in left probe only, f0/f1 products packed via v0/v1, high half zero. Right side, calls and table unchanged. live10219 reproduced trial10216 at 26444 bytes. Strict NONMATCH 8007 code +16 table bytes, 399 compiled, no retained assembly entries or size changes. No gameplay test. ts10218 ordered transfers and x/y pins tied at best. Next inspect +0x3edc grind hit transition.

## December 27 - Ledge traversal active10207

Transitions 4928/6611 (+19), 20919 matching bytes. ts10203 #1 uses a local rotation pointer and volatile flags. tv10206 verified 27 changes confined to +4568..45d0. GetIdealThrustFromPad, FastAddRots and FastDiffRots returned to retail offsets. UpdateLedge receives hero, sp+288 probe, hero+176 rotation, null. Rejected ts10201 #52 despite higher score because a0 was not restored after FastDiffRots. All 393 call targets and dispatch unchanged (138/154 exact). live10207 reproduced trial10205 at 26444 bytes, frame 592. Strict NONMATCH 8010 code +16 table bytes, 399 compiled and zero retained, no size changes. No gameplay test. ts10210 ledge idle sharing and point pins tied at best. Next inspect left ledge probe +4370..43d4 independently.

## December 27 - Jump landing selection active10194

Transitions 4909/6611 (+10), 20847 matching bytes. ts10190 #6 keeps the FirstPersonModeOn address in s0 across GetSnapJumpDir, reads state and descend as volatile in the land check. tv10192/93 verified every entry to +5c30 sets v0 high for the speed table, mode base 0x171de0, 393 targets preserved. FastDiffRots now retail +5c58, GetSnapJumpDir +5be4 and JumpLandTransitions +5ce8 each off one. Only +5a94..5cf8 changed. Table unchanged at 138/154 exact. live10194 reproduced trial10191 at 26444 bytes frame 592. Strict NONMATCH 8082 code +16 table bytes, 399 compiled, zero retained and size changes. No gameplay test. ts10195 timer and stickLanding permutations tied at best. Next investigate ledge traversal +456c..45c8, 24 words one early.

## December 27 - WALK_TO_POS and CROUCH after active10158

Retain active10158. ts10161 #25 restored common tail and slot size with 393 calls but only 1709 masked words, drift traced in tv10162. ts10164 #3 gained 28 in spherical but lost 30 in camera and 34 in flat distance. ts10167 target-first loads and ordered transfers in idle arrival lost matches, ts10170 quicksand tied. ts10174 pin subsets and explicit vtable calls put CROUCH Pad_MappedPad either side of +2ea0, unpinned shares +6614 (tv10175) and update pin shares +6624. Next inspect +5c50..5cc0 in JUMP where two runs are a word late.

## December 27 - CHARGE bounce and FPS active10158

Transitions 4899/6611 (+16), 20813 matching bytes. ts10144 #4 reuses vf3 unit for both lengths with accAddZAny then accAddZ, tests low byte of bounce. tv10146/47 verified both calculations and retail +25cc..264c, CheckWall back at +2620, other 392 calls unchanged. live10148 reproduced trial10145. ts10154 #1 moves single-use transitionResetFps into CHARGE to share scratch[0]. Passing scratch by reference grew two words. tv10157 verified only +2694 changed from nop to retail sqc2 vf1,16(sp), all calls and dispatch unchanged. live10158 reproduced trial10156, 26444 bytes, frame 592, 138/154 dispatch targets exact. Strict NONMATCH 8116 code +16 table bytes, 399 compiled, no assembly entries or size changes. No gameplay test. Next try WALK_TO_POS +26e4..278c, spherical distance one word late after jump bounce tail.

## December 27 - Transitions charge jump active10139

Removed chargeTime register binding, assign glideTime = 8 directly. tv10138 proved every loaded segment identical to active10090, live10139 reproduced trial10137. Strict NONMATCH 8177 code +16 table bytes. Transitions 4883/6611, 138/154 exact dispatch, 393 calls. No gameplay test. ts10130 binding audit: removing both position and z pins changes six vector registers with no gain, rejected. ts10119 quickWalk direct calls add one word each. ts10120 idle setup, ts10123 and ts10126 taunt sharing tests did not improve. tv10121 ranks exact shifted runs. Next try CHARGE at +25cc, 23 words one late.

## December 27 - SKYDIVE and GLIDE after active10090

Verified the one-word dispatch drift at +4e24 ends by Pad_MappedPad +4e44. ts10106 direct transitionState adds two words while folding canDrop removes one. ts10110 #9 balances size with a direct offGood test but drops five words. ts10112 moving startGlide to SKYDIVE shortens preceding code, direct enterGrind adds two. ts10114 wind step and square pins tied or lost. ts10115 materialized glide booleans oversize. No source promotion. Next inspect Transitions +0x4f00..51c8 for opportunities independent of dispatch.

## December 27 - Transitions dispatch audit active10090

v10091/tv10091 maps all 48 unique entries. 16 table words differ. First offset is IDLESURF (-1 word), recovered by SWIMSURF. Retail +1640 bgez delay slot reads a player pointer even on the final iteration. Keep bounded accesses. ts10098 counter loop moved decrement into branch delays and was short. ts10104 guarded next load fit but lost at least three matches. Discard ts10101 (some generated variants incorrectly re-read g_Hero[0]). ts10095 GLOVE direct call shortened by 55 words due to global tail sharing. No production or private link changes. Next inspect +0x4e24 GLIDE, -1 at entry, zero by JUMP.

## December 27 - Grind node register cleanup active10090

bs10087 #5 removes register bindings on upcoming, threshold and len. bv10089 verified identical loaded segments to active10072, live10090 reproduced trial10088. DoBehavior still 4056/4501 with 154/154 correct dispatch entries. Strict NONMATCH 8177 code +16 table bytes. No gameplay test. bs10078 #9 matched the three loads before FastArcTan but adds a nop at +1628. bs10080 reuse of unit shortens loop two words, bs10085 heroZ pin ties words, bs10086 short circuit shifts code. Next inspect +0x2000 or Transitions.

## December 27 - Grapple vehicle drag active10072

bs10068 #17 / bs10069 #3 read the target before applying drag with vecScale3. bv10071 verified only +3518..3520 changed, all three now retail. Calls unchanged (222), dispatch 154/154 correct. live10072 reproduced trial10070 at 4056/4501 (16569 bytes), 18004 bytes frame 688. Strict NONMATCH 8177 code +16 table bytes. No gameplay test. bs10064/66/67 extra radial copy at +35b4 lost matches or exceeded slot as GCC fills branch delay with the zero path copy. bs10074 displacement pins and vector helper swaps tied. Next inspect +0x1600.

## December 27 - WALK_TO_POS heading active10062

bs10059 #25 reads delta directly from ones.v and uses a volatile SphericalWorld read. bv10061 verified four changes at +0x26a8..26b8 only, three more matching words, delta reload still uses the matching local save slot sp+112 instead of retail sp+528. All 222 calls unchanged, 154/154 dispatch entries correct. live10062 reproduced trial10060 at 4053/4501 (16557 bytes), 18004 bytes frame 688. Strict NONMATCH 8189 code +16 table bytes. No gameplay test. bs10053 branch duplication tied, bs10055/56/58 extra length store lost matches through tail merging or exceeded slot. Next inspect +0x3400.

## December 27 - DoBehavior follow-up against active10041

Retain active10041. At +0x1a2c grind switching, bs10047 #37 saved five bytes but lost two words. bv10048 shows the pinned railZ comparison uses f2 while the clamp transfer still uses f3, so avoid this pin. bs10049 split clamp initialization and tick check shifted downstream code. bs10051 swim bubble magnitude, unit, push and color pins at +0x370 did not improve on 3833 masked words. Investigate +0x2600 next.

## December 27 - Direct Turn calls active10041

DoBehavior gained 80 words to 4050/4501 (16543 matching bytes). bs10038 #2 uses six direct calls instead of goto applyTurn, normal accel reads, volatile speed and two local gain pins to f12. GCC shares the final multiplies at retail +0x45d4. bv10040 confirmed no s7/s8 or animation slot changes, all 222 calls unchanged, 154/154 dispatch entries retail. Frame 688, 18004 bytes. live10041 reproduced trial10039. Strict NONMATCH 8203 code +16 table bytes. No gameplay test.

## December 27 - Teleport direction active10028

DoBehavior gained three words to 3970/4501, 16274 matching bytes. bs10011 #8 copies the flattened direction before storing it. bv10015 confirmed only +0x2c3c/40 changed, live10016 reproduced trial10014. bs10024 #5 as bs10025 separates magnitude float bits from vector transfer, trades vf5 pin for v0. bv10022/27 verified v0 holds zero until qmtc2 and then the magnitude, four edits +0x2c14..30, trial10026 identical to trial10021. Both preserved 222 call sites and all 154 retail dispatch targets. live10028 reproduced trial10026. Frame 688, 18004 bytes. Strict NONMATCH 8472 code +16 table bytes. Gameplay untested. bs10001-07 timer/rail cache changes lost matches. bs10017/19 work store before branch costs two words. Next investigate +0x4500 or +0x3e00.

## December 27 - Walk speed calculation active9995

DoBehavior gained 10 linked words to 3967/4501 (16259 matching bytes). bs9988 #3 as bs9989 computes the spherical speed threshold before writing idealVec and shares the final speed scaling. bv9991/94 checked +0x2740..+0x280c, gp 0x22597f -31627 resolves to 0x21ddf4 like retail. FastArcTan at +0x27b8 is now one word early. All 222 targets in order and 154/154 dispatch entries retail. Frame 688, size 18004. live9995 reproduced trial9990. Strict NONMATCH 8487 code +16 table bytes. Gameplay untested. bs9992/96/97 speedScale ordering, flat selection temporary and pin changes did not improve. Next inspect +0x1a00..+0x1bff or +0x2c00.

## December 27 - Wind collision register active9976

Transitions 4883/6611 words, 20752 matching bytes. ts9970/71 shared vecAdd3Free with pinned vf3 inserted an extra move to vf2. ts9973 #0 uses a single VU0_OP vadd.xyz with the actual read/write probe, keeping vf3 through both stores. tv9975 confirmed only seven register changes +0x4d50..+0x4d88 (six net matches), all calls and dispatch entries unchanged. live9976 reproduced trial9974, 26444 bytes, frame 592. Strict NONMATCH 8514 code +16 table bytes. Gameplay untested. ts9977/78 additional step register and length transfers did not improve. ts9958..68 glove, electric hit, get hit and look condition combinations shifted calls or lost words. Next inspect earlier state blocks or switch to DoBehavior.

## December 27 - Shared bounce unit vector active9950

Transitions gained 30 words to 4877/6611 (20743 matching bytes). ts9946 #20 repeated as ts9947. Compute vecOne before bounce, reuse it for the actual and target length sums, and retain separate waits. tv9949 verified 57 edits confined to +0x53ac..+0x5494, correct Q reads and vf3 lifetime, 393 calls and table unchanged. live9950 reproduced trial9948 in 26444 bytes, frame 592, 138/154 dispatch entries exact. Strict NONMATCH 8523 code +16 table bytes. No gameplay test. ts9951 removing pins lost words. ts9953/55 swapping the stickLanding and state timer checks at +0x5db0 saved one word but shifted the suffix, reloading currentJump shifted it the other way. Next target +0x5c24 flip jump or inspect +0x5e60 onward.

## December 27 - Jump bounce actual speed active9934

Transitions 4847/6611 matching words, 20630 matching bytes. ts9926 #6 uses vecToGprFree and the same magnitude store as other transitionLength calls. tv9931 verified eight edits confined to +0x5474..+0x5494, both Q reads still follow waits, 393 calls and table unchanged. live9932 reproduced trial9930. Removed unused orderedStore option in transitionLength, tv9933 and live9934 proved identical linked loads. 26444 bytes, frame 592. Strict NONMATCH 8636 code +16 table bytes. Gameplay untested. ts9914..20 half-angle inside rotation did not gain. Hoisted full zero increased frame to 608 and scratch alternative lost matches. ts9923 idle reorder tied, ts9924/27 bailout and landing flags moved branches earlier. Next explore the mismatch at +0x53b4 with an explicit conditional long/charge-jump test and compare bounce handling at +0x5504.

## December 27 - Wind recovery probe active9907

Transitions now 4846/6611 words (20630 bytes). ts9898 #1 reuses rotated and normalized vectors on both Q paths and uses scratch[1] for the retail zero-axis fallback. tv9900 verified trial9899, live9901 reproduced. ts9904 #4 removes vf3 pin and loads cg directly while keeping the normalized direction for wind. tv9906 verified +0x4cfc..+0x4d88 only vs active9901, both probe paths store before CollLine_Fix. live9907 reproduced trial9905. Both links preserved 393 calls and dispatch table, 26444 bytes, 592 frame. Strict NONMATCH 8636 code +16 table bytes. Gameplay untested. ts9908..10 additional pins, scope changes and radius hoist did not improve. ts9912/13 direct glide/grind calls and simplified flags disturbed offsets. Retail +0x4c64 loads half angle in f0, while active hoists to f20. Next test half-angle inside transitionRotate with actual inline helper (ts9896 expansion changed length), keeping Q scheduling intact.

## December 27 - Stuck recovery rotation active9892

Transitions gained 16 linked words to 4834/6611 (20558 matching bytes). ts9879 #7 uses scratch[0] for squared length and a separate axis vector, drops the first step copy and keeps the quarter turn in f0. tv9881 found only +0x4b94..+0x4d78 changed, MB_randRot moved to retail +0x4c04. live9882 reproduced trial9880. ts9889 #1 puts vecToGpr(len) in v0 before the scratch store (unbound emitted extra por). tv9891 confirmed only six changes +0x4c2c..+0x4c5c. Same 393 targets, table unchanged 138/154, 592 frame and 26444 bytes. live9892 reproduced trial9890. Strict NONMATCH 8708 code +16 table bytes, no gameplay test. Next investigate direction at sp+336 vs retail +304 and axis +304 vs retail +336. Reversing declarations alone failed in ts9883. Resurrection sp9866/68/69 hero cursor, home-base ordering and matrix product scheduling did not beat 28.

## December 27 - Ledge and landing experiments after active9847

No source promotion. ts9848 tested 64 grindHit flag and load variants, none exceeded 4819 masked words. Retail +0x40bc starts one word earlier because of the preceding GRIND dispatch. ts9852 first ledge probe scratch writes cost later alignment, ts9855/56 traversal trig order and scratch variants tied at best. Retail saves the sine and cosine at sp+16/20, current traversal at +48/52. ts9858..60 fall death comparison and movement register tests did not improve. ts9862 only retained the score with all four traversal pins. Next target the shared transition branch layout before revisiting these, or focus on another function. active9847 still current.

## December 27 - Grind movement register active9847

Transitions 4818/6611 words, 20484 bytes. ts9841 #7 keeps behavior in vf1 through the masked Z update. vecSetZ assigned vf2 even with a pinned input, so used one VU0_ASM vaddx.z with the actual read/write operand. ts9846 unpinned worse. tv9843 verified changes confined to +0x3e58..+0x3ec0, no other load, table or call changes. 393 calls, frame 592, size 26444. live9847 reproduced trial9842. Strict NONMATCH 8782 code and 16 table bytes. No gameplay test. ts9838 two-entry GLOVE/WALLOPER tail lost 79-86 words of length and shifted nearly everything. Avoid repeating. Next investigate grindHit landed boolean +0x40c8.

## December 27 - Single rail height read active9837

Transitions now matches 4815/6611 words (20482 bytes). ts9834 uses the ordered Z extraction helpers, caches both heights and reuses movement. Removed unnecessary vf1 and landing pins from ts9829. tv9836 verified identical linked loads to trial9830, unchanged 393 calls and table vs active9815. Only +0x3e54..+0x3ec0 changed. Original 26444 bytes, frame 592. Private live9837 reproduced trial9835, strict NONMATCH 8784 code and 16 table bytes. 394/399 pass D29. No gameplay test. Next try splitting the final transition call into separate initialized and invoke labels for GLOVE/WALLOPER.

## December 27 - Grind timer and landing active9815

ts9801 #0 removed the grind reference, zeroed the rotation via a local union and used a byte test on the landing comparison. tv9803..05 verified the matrix, timer offsets and NearestPointOnPath pointer at hero+1088 with no spill to sp+444. live9806 reproduced trial9802 (+2). ts9810 #3 uses volatile player Z and direct rail Z. tv9814 verified the eight differences, both timers branch to +3ec4, player height minus rail height compared with -2.5. live9815 reproduced trial9813 (+6). 4804/6611 words, 20447 matching bytes, 592 frame, 26444 slot. Both links kept all 393 calls and dispatch, other loads identical. Strict NONMATCH 8819 code and 16 table bytes, zero retained, 394/399 D29. No gameplay test. Next try scalar rail Z in the first comparison at +3e74 with the new spill layout.

## December 27 - Grind collision and ramp velocity active9786

ts9760 #8 uses wordsMergeLowNew in transitionXYZ. tv9763 checked matrix packing and component order, 23 changes +341c..34ec only. live9764 gained one word. ts9772 read gravity before packing XY, tv9774 verified +37b0..37c0, live9775 gained one. ts9767/69/71/76 shared helpers and join trials could not preserve retail registers. ts9778..83 isolated two pextlw via D28 MMI_ASM, each binding removal lost matches. tv9785 verified five changes at +37ac..37c0, Z from f0 before a2 reuse, XYW zero, gravity f12 and base zero. live9786 reproduced trial9784 (+4). All three private links retained 393 call sites, dispatch and outside loads, 592 frame, 26444 slot. 4796/6611 words, 20427 matching bytes. Strict NONMATCH 8839 code +16 table bytes, 399 compiled zero retained, 394/399 D29. No gameplay test. Next check grind EOP and noGroundTime near +386c and +390c.

## December 27 - Transitions register cleanup active9754

ts9743/44/45 identified unnecessary bindings. ts9751 subset 502 dropped seven and kept position in vf3 through both vecSinCos calls. tv9753 checked ten changes +344c..3514: X/Y/Z vf4/2/6, offset vf1, position vf3, result vf1 with retail store at +3514. Calls and dispatch unchanged, outside loads identical. live9754 reproduced trial9752. 4790/6611 (+1), same 20409 matching bytes, 592 frame and 26444 slot. Strict NONMATCH 8857 code +16 table bytes, zero retained, 394/399 D29. No gameplay test. ts9714/17/19 glide, ts9723/25/27/28 bounce and ts9731/36/39 flip jump variants tied or worse. Next inspect grind matrix column evaluation around +344c..34ec now that three constraints are gone.

## December 27 - Stuck recovery collision active9709

ts9705 #45 pins the fixed/random angle to f1, removes a redundant vector copy, passes .75f via vecFromFloat and shares enterGrind. tv9707/08 confirmed angle survives through the half-angle multiply, reciprocal square root inputs 0.3 and 0.75, ten iterations and shared grind state 39 init 1. CollLine_Fix moved from +4d7c to retail +4d84. Same 393 targets in order, identical dispatch table and loads outside Transitions. live9709 reproduced trial9706, 4789/6611 words (+7), 20409 matching bytes, 592 frame and 26444 slot. Strict NONMATCH 8857 code +16 table bytes, zero retained, 394/399 D29. No gameplay test. ts9697/98 zero hoisting and ts9703 narrow scaleBits regressed other regions. ts9710..12 probe stores and register variants tied at best on words. Next inspect +4e94 glide branch to +4db0 and quickWalk.

## December 27 - Shared call layout and grind spill investigation

tv9660: retail 88 branches to +6680, active9645 64 to +6620. Restoring glove jump and direct pad condition alone saves 56 words. ts9663/66..69 expanded state-specific calls, including startPoint, startAssRub, idlePos, startGlide, grabLedge. tv9665 recovered 85 branches but 608 frame. tv9670 identified sp+432/436/440 sliding to +464/468/472 because of the grind pointer spill. ts9678 #4 moved HeroGrind reference to grounded and split the two state checks. tv9679 confirms 592 frame, 6610 words, 393 calls, 85 branches to +667c but only 1649 matches. Keep experiments isolated. Remaining drift reaches -11 words at +4c04 and recovers at +5094. ts9673/74 path pointer order tied at best. ts9677 #17 reproduced the first grind checks but shifted later calls. ts9682/84/87 full zero initialization emits por and sq but tied at best. Next focus on +3efc through +4bd0, which moved one early with ts9682 #0. No production change, active9645 remains verified.

## December 27 - Throw animation frame active9645

ts9641 trial 1 saved the frame once after the detached check, matching retail for 2.5 < frame < 59. tv9644 confirmed only +1da4 changed from f2 to f1. All 393 calls and table unchanged, 592 frame, 26444 bytes. live9645 reproduced trial9643, 4782/6611 words (+1), 20389 matching bytes. Strict NONMATCH 8877 code +16 table bytes, zero retained, 394/399 D29. No gameplay test. ts9647/49/50 walk noStand, offGood, distance, strafe pin and enterGrind sharing lost matches. ts9654/56/59 MAGNE_ATTACK and SKID sharing lost two words of length or shifted later calls. Next address the shared a2=1 tail across the function, which accounts for repeated one-word shifts before SKID and WADE.

## December 27 - Shared attack idle active9635

ts9632 trial 0 shares the idle transition from JUMP_ATTACK with COMBO_ATTACK. tv9634 checked +1af8..1b04 only, inverted flag branch preserves the vtable and stateType delay loads on the respective paths. All 393 calls and table unchanged, 592 frame, 26444 bytes. live9635 reproduced trial9633, 4781/6611 words (+1), 20388 matching bytes. Strict NONMATCH 8878 code +16 table bytes, zero retained, 394/399 D29. No gameplay test. ts9623/25 SWIMSURF fastZero and vecFromBits variants moved downstream calls. ts9636/38 interping reorder tied at best. Next examine THROW_SHURIKEN and timing before +1d44, where the ordinaryJump block currently lands.

## December 27 - Countdown and jump follow-up

ts9612/18 tested countdown, postincrement and explicit first-player preload. Postincrement fits but loses five words, preload adds a branch and shifts later cases. Do not copy the retail final delay-slot read beyond the ten-player array into C++. ts9615/20 relocating ordinaryJump or simplifying glove input lost matches. No promotion after active9610. Parallel RelativeZAngle search tied 372/416.

## December 27 - Transitions taunt speed active9610

The taunt camera distance now uses vecToGprFree around transitionLength. Only +0xf48 changed (sq to retail sqc2). Private link reproduced trial9607, 4780/6611 words, 20385 matching bytes, 592 frame, all calls and table unchanged. Strict check 8881 code bytes and 16 table bytes differ, zero retained, 394/399 meet D29. No gameplay test.

## December 27 - Transitions idle and taunt camera active9592

Rejected trial9575 (+58 words) because three taunt table entries moved farther from retail. ts9583 #40 and ts9588 use one checkWalkCamera macro and existing scratch[0..1], preserving the close-camera test and shared footsteps. The inline function form generated a larger slot or fewer matches. tv9590/91 verified shared WALK at +fcc, FALL at +bf4, timer >=15 or previous not GLIDE, and camera sums/magnitudes at sp+16/+32. Two idle footstep calls moved +8 bytes, three taunt calls now at retail offsets. Same 393 call targets in order. Only three dispatch entries changed, all now exact (+b74), 138/154 exact. Other loaded bytes identical. live9592 reproduced trial9589, 4779/6611 (+44), 20383 matching bytes, 592 frame and 26444 bytes. Strict NONMATCH 8883 code +16 table bytes, 394/399 D29. No gameplay test. ts9594 threshold scheduling tied at best. Next inspect taunt pad setup +d58 and final walk +f1c.

## December 27 - Transitions taunt and jump checks active9559

tv9528 proved the etcTransFrm volatile cast redundant. ts9546/48 share only the point transition, keeping preparation and local GUI checks separate. tv9550/51 verified targets 150/151, timer 5, jump allowed after LOOK or TARGETING at state timer >=5, JumpOrSnapJumpCheck restored at +998. Five call sites moved three words earlier, 393 targets in order. live9552 +20. ts9553 #7 uses the s16 magnetic field directly with v1 instead of a volatile cast. tv9558 verified just five instructions +9a8..9b8 swap registers, branch destination unchanged. live9559 reproduced trial9557 at 4735/6611 (+1), 20236 matching bytes, frame 592, size 26444. Table unchanged (135/154 exact), all other loaded bytes identical. Strict NONMATCH 9030 code +19 table bytes, 394/399 D29, no gameplay test. Next inspect +b6c..d10 walk and taunt exits.

## December 27 - Transitions attack jump active9520

ts9496/97/9500 timer and idle variants tied at best. Reject trial9503 extra pad call. ts9507 moved attackJump into glove case but shifted +1d30..2c04 one word. ts9512 #4230 and formatted ts9515 #4 remove second volatile mayaFrm reload and inline walk transition. tv9514/16/17/19 verified all three incoming branches load mpIndex, call Pad_MappedPad(8, mpIndex) at +668c instead of +1d30 and join ordinaryJump. Frame in f2 from +1be0/+1bec reaches the 2.5 test without intervening calls. 393 calls, only this one moved, same target counts. Table unchanged, 135/154 exact, other loads identical. live9520 reproduced trial9518, 4714/6611 words (+18), 20158 matching bytes, frame 592, 26444 size. Strict NONMATCH 9108 code + 19 table bytes. 394/399 D29. No gameplay test. Next inspect earlier walk exit and ordinaryJump setup with this layout.

## December 27 - Transitions airborne hit recovery active9494

tv9474 shows glide +5dd4..6060 exact. ts9477/79 and ts9481/85 plain exit sharing lost matches. ts9487 and ts9491 #1 cache the vtable before the skydive health check, handle other airborne hits with FALL, and choose the non-lava death in C++. tv9489/90 and tv9493 confirm both skydive calls moved back to retail +616c/+6188 and all six shared TransAnim branches now match. Verified slot 15 arguments, death choice, other loaded bytes unchanged, same 393 call targets and unchanged table (135/154 retail). live9494 reproduced trial9492, 4696/6611 words (+15), 20078 matching bytes, 26444 size, 592 frame. Strict NONMATCH 9188 code and 19 table bytes, 394/399 D29. No gameplay test. Next consider the recovery timer at +61a4 or late shared transition calls.

## December 27 - Transitions charge jump state active9473

raw9453.s and tv9454 show assembler inserts two nop words before the second vsqrt despite intervening sqc2. ts9448..59 no promotion. ts9462 flip exit tied or worse. ts9464/67 reversing stickLanding and timer shifts later code. ts9469/70 single native currentJump snapshot after possible Fall call, prior to charge and landing checks. Any further state transition exits through finish. tv9472 confirms only seven words changed at +5cf8..5da4 (four loads and three branches t1 to v1), all 393 call sites fixed, table unchanged (135/154 retail), all other loaded bytes identical. live9473 reproduced trial9471, 4681/6611 words (+4), 20049 matching bytes, 26444 size, frame 592. Strict NONMATCH 9217 code and 19 table bytes, 394/399 D29. No gameplay test. Next check glide lookBack and FPS below +5dd4.

## December 27 - Transitions jump bounce active9446

sp9427/30/31/35 player loop trials for GB_GetResurrectionSpot recovered the g_Hero high half but disturbed the null check and loop increment. Best unchanged 28/993 differing. ts9438/40 bailout and bounce condition changes regressed. ts9442/43 isolated the second behavior speed sum in vf3 using existing helpers. tv9445 showed four words changed at +5484..54a4, actual speed transferred out of vf3 before reuse. All 393 calls fixed, table identical to active9422 (135/154 retail), other loads unchanged. live9446 reproduced trial9444, 4677/6611 words (+3), 20044 matching bytes, 26444 bytes, frame 592. Strict NONMATCH 9222 code + 19 table bytes. 394/399 D29, no gameplay test. Next check +5450..5480 ordering of actual speed and unit creation.

## December 27 - ResetHero partner displacement active9422

rh9419 byte-pointer variant keeps the 256-byte MobyInstance stride in s3 for both partner paths, reloading the base for the vertical adjustment. rv9421 verified only ten words changed (s2/s3 lifetime swap and commutative adds), 27 calls fixed, all other loaded bytes identical. live9422 reproduced trial9420. 814/1026 (+3), frame 432, size 4104. Strict NONMATCH 9226 code +19 table bytes, 394/399 D29. No gameplay test. rh9410 explicit secondUp extended beyond slot, rh9411/12 vector pins and rh9415 loop offset failed to improve. Next investigate HeroSave pointer allocation or return to Transitions.

## December 27 - ResetHero second spawn endpoints active9406

rh9397/98 first gadget loop rewrites tied or lost. rh9400 trial 24 and rh9403 scoped version produce identical linked bytes. Second path top in s5 and bottom in s4 across all three branches. rv9405 confirms only six endpoint initializations and two argument moves changed, still a0=sp+176, a1=sp+192, all 27 calls fixed. live9406 reproduced trial9404, 811/1026 (+3), frame 432, size 4104. Strict NONMATCH 9227 code and 19 table bytes. 394/399 meet D29. No gameplay test. Next look at partner position vector and index around +674.

## December 27 - ResetHero spawn rays active9390

Trial9387 (rh9385 variant 4) uses the existing otherSquare scratch, tests the vector bits and joins both endpoint paths at CollLine_Fix. rv9388/89 checked both argument paths, zero branches and all 27 calls in linked code. Private rebuild reproduced the trial, 808/1026 words match (+27), 4104 bytes, frame 432. Strict NONMATCH 9230 code bytes and 19 table bytes. 394/399 meet D29, zero INCLUDE_ASM. No gameplay test.

## December 27 - Transitions targeting glide exception active9360

tv9343/44 confirmed +5538..5b60 exact. ts9346 snap and ts9350/52 hit exits tied or regressed. ts9353/55/59 isolated previous state in v1 and timer in v0 for LOOK/TARGETING. ts9355 index 12 gained five words, removing either binding lost matches. tv9357/58 confirmed +62f8..632c only, both offGood and distance skips load lookAndThrowWrench in delay slots, glide with timer <15 exits and other cases enter FALL (6) via +6620. All 393 calls and table unchanged, 135/154 retail dispatch targets. live9360 reproduced trial9356 at 4674/6611, 20040 bytes, frame 592. Strict NONMATCH 9327 code and 19 table bytes, 399 compiled zero retained sizes unchanged. Gameplay untested. Next inspect earlier +800..a00 transitions or return to ResetHero.

## December 27 - Transitions bailout and speed active9342

ts9325/29 normalized landing and bailout flags. ts9327 integer bounce one word too long. ts9332/33 combined speed versions shifted later code. ts9336/37 separated the vector result of transitionLength from its scalar transfer. ts9338 isolated #26 using bool landed and bail, no new bindings. tv9340/41 verified only +5370..54d4 changed, grind exit 39, land_timer loaded at +5370, bailout to +bf8 (fall 6), speed threshold before second comparison, both VU waits and half-speed comparison retained. All 393 call sites, 135/154 exact dispatch entries, table and other loads unchanged. live9342 reproduced trial9339 with 4669/6611 words (+1), 20026 bytes (+26), 592 frame. Strict NONMATCH 9341 code and 19 table bytes, 399 compiled zero retained sizes unchanged. Gameplay untested. Rebase future scripts on transitionLength returning a vector. Next inspect +5528..57c0.

## December 27 - Transitions target distance active9321

ts9295 MAGNE_ATTACK sharing shifted SKID. ts9301/03/05 bounce ordering retained two nop words before second vsqrt and lost alignment with byte test. ts9308/09 idle variants tied or worse. ts9314/16 split qWait/qRead plus vecLowFloat(vecToGprFree(value)) gained one. ts9317 inline function exceeded slot. ts9318 removed the unused ordered option from walkTargetDistance (all three callers passed false). tv9320 verified just seven words changed at +2724..2930, vector register allocation and scratch stores, +27d4 retail. All 393 call sites and table unchanged, 135/154 entries exact. live9321 reproduced trial9319 with 4668/6611 words, 20000 matching bytes, 592 frame. Strict NONMATCH 9367 code and 19 table bytes, 399 compiled zero retained sizes unchanged. Gameplay untested. Next inspect +5380 and +5400.

## December 27 - Transitions glide and grind attack active9291

ts9277 #5 separated landingState and jumpState, checking stickLanding before timer >=26. tv9280/81 verified +5cf8..5de0 and state reloads on every path after calls. live9282 reproduced trial9279 at 4642/6611. ts9286 #11 isolated in ts9287 combined the zero test for two int timers and separated the frame comparison from the off-rail checks. tv9289/90 verified +3870..38f8 only changed, +3884..38bc exact, PadRingBitsOn restored at +3890, grind via +5378 (39), fall (6) with noGrind 8 and noLedge 70. Both preserve 393 call targets, 135/154 retail dispatch entries and identical table and other loads. live9291 reproduced trial9288 at 4667/6611 (+25), 19998 matching bytes, 592 frame. Strict NONMATCH 9369 code and 19 table bytes, 399 compiled zero retained sizes unchanged. Gameplay untested. Next inspect +2700 or +2d00.

## December 27 - Transitions double jump active9270

tv9244 lists shifted clusters. ts9249 slope and ts9254 ledge variants regressed or tied. ts9253/55 removed the fall actual vector pin, tv9257 verified all loads identical and live9258 reproduced trial9256. ts9261 flip/run jump tied. ts9264 then ts9267 #1 use direct ground distance reads and fastAbs. tv9269 confirmed +5ed8..5fb4 exact. Only +5ef0..5f7c changed. RelativeZComponent moved to retail +5f68 with the threshold loaded AFTER the call. All 393 targets preserved, 135/154 dispatch entries retail and table unchanged, no other loaded changes. live9270 reproduced trial9268 at 4641/6611 (+15), 19901 matching bytes, frame 592. Strict NONMATCH 9466 code and 19 table bytes, 399 compiled zero retained sizes unchanged. Gameplay untested. Next inspect +5d54..5de0 or +3880.

## December 27 - Transitions Walloper and glove active9240

ts9228/34 one word at entry required two pins and volatile reads, skipped. ts9230 individual taunts shifted GadgetTransitions. ts9235 #26 direct Walloper condition and byte tests on normalized glove flags gained six. ts9239 byte locals shortened the slot. tv9237/38/42 verified all 76 earlier changes retarget the same shared exit eight bytes earlier, identical decoded sequence including branch to +66d8 (raw displacement differs). All 393 call targets preserved in order, three sites eight bytes earlier. Only glove dispatch moves +6640 to +6638 toward +6620, still 135/154 exact. Outside function and table unchanged. live9240 reproduced trial9236 at 4626/6611, 19850 bytes, 592 frame. Strict NONMATCH 9517 code and 19 table bytes, 399 compiled zero retained sizes unchanged. Gameplay untested.

## December 27 - DoBehavior underwater particle active9222

bs9213/14 changed frame to 672. bs9217 #59 followed by bs9218/19 removed color and rise pins and used vecAdd3Free. bv9221 checked +3c4..414 including a0 center, a1 velocity, f12 size, f13 -1 and a2 color completed in delay slot. All 222 calls and 154 retail targets unchanged, other loads identical. live9222 reproduced trial9220 at 3957/4501, 16232 matching bytes. Strict NONMATCH 9527 code and 19 table bytes, 399 compiled zero retained sizes unchanged. Reject bs9223 #1: bv9224 shows scratch store aliasing position at sp+128. bv9225 confirmed active9222 scratch at sp+32 separate from position and velocity at +128/+144. No gameplay test. Next inspect other state cases or Transitions.

## December 27 - DoBehavior underwater deceleration active9211

bs9195/96 waterHitLimit variants tied or exceeded slot. bs9201 found the delay slot store by reusing work[0] with vecBits. bs9203/04 retained all gains using shared vecFromBits and vecSquareNew without the trial pins. bv9206 confirmed +284..2d4 exact including zero branch and +288..2ac only changes. live9207 reproduced trial9205 at 3953/4501. bs9208 #1 pinned adjust to f1 for Delt (unpinned tied). bv9210 confirmed only +25c..26c changed. Both trials preserved 222 calls, 154 retail dispatch targets and other loaded bytes. live9211 reproduced trial9209 at 3955/4501, 16226 matching bytes. Strict NONMATCH 9533 code and 19 table bytes, 399 compiled, zero retained, sizes unchanged. Gameplay untested. Next inspect +380..410 bubble velocity.

## December 27 - DoBehavior grind angle and surface swim active9193

bs9181 split qWaitRead into qWait and qRead. bv9185 verified +1614..1620 and FastArcTan arguments, live9186 reproduced 3944 words. bs9189 shared wordsMergeLow/New lost a0. bs9190 factored the existing grind pextlw and w pin into behaviorZeroZW for both sites. bv9192 verified only +710..718 changed, zero consumed before angle transfer, grind code unchanged. Both trials kept 222 call sites, 154 retail dispatch targets and all other loads unchanged. live9193 reproduced trial9191 at 3946/4501, 16195 bytes, strict NONMATCH 9564 code and 19 table bytes, 399 compiled zero retained, sizes unchanged. No gameplay test. Next inspect +134..280.

## December 27 - DoBehavior grind particles and speed active9177

bs9165/67 vertical pins lost matches. bs9168 #55 nonvolatile gravity transfer and vecCopyWFree gained five words. bv9171 verified +10d8..1110 and the gravity lane before SpawnPart_025. live9172 reproduced trial9170 at 3941/4501. bs9174 #3 kept the speed adjustment in f2 (unpinned tied). bv9176 verified only +12f0..12f8 changed and comparison operands preserved. Both checks found all 222 calls unchanged, 154 retail dispatch targets and other loads identical. live9177 reproduced trial9175 at 3943/4501, 16192 matching bytes. Strict NONMATCH 9567 code and 19 table bytes, all 399 compiled, zero retained, sizes unchanged. Gameplay untested. Next inspect +13ac..1700.

## December 27 - DoBehavior charge scale active9162

bs9153 shared scale helper lost the vf3 assignment even with a pin. bs9156/57 narrowed this to the factor pin and one nonvolatile vmulx.xyz using VU0_OP, retaining vecFromBitsFree. bs9161 volatile form lost three words. bv9160 verified only +cac..ccc changed, multiplication reads vf3 before addition of vf2, 222 unchanged call sites, 154 retail dispatch targets, other loaded bytes identical. live9162 reproduced trial9159 at 3936/4501 (+2), 16154 matching bytes. Strict NONMATCH 9605 code and 19 table bytes, all 399 compiled, zero retained, sizes unchanged. Gameplay untested. Next inspect +1020..1348.

## December 27 - DoBehavior teleport threshold active9150

bs9139/42 direct float test added two stalls. bs9145 compensated via glove attack but lost 43 words. bs9147 reused the signed frame delta for the threshold without a register pin. bv9151 checked all 65536 signed timer inputs against the old threshold and float32 comparison. bv9149 isolated edits to +878..890, with 222 calls and all 154 dispatch targets unchanged. live9150 reproduced trial9148 at 3934/4501 (+2), 16152 bytes. Strict NONMATCH 9607 code and 19 table bytes, 399 compiled zero retained, all sizes unchanged. Gameplay untested.

## December 27 - DoBehavior grind direction active9136

bs9120/22 SpawnPart_025 tied. bs9124 used FLOAT_BITS_REG for both sine/cosine products. bv9126 verified +137c..1388 and live9127 reproduced 3930/4501. bs9131 wordsMergeLow/New lost a0. bs9132 kept w and angleBits successively in a0 with one pextlw. bv9135 confirmed changes confined to +134c..1354, 222 unchanged calls, all 154 dispatch targets exact and other loaded bytes unchanged. live9136 reproduced trial9134 at 3932/4501 (16150 bytes). Strict NONMATCH 9609 code and 19 table bytes, 399 compiled, zero retained, no size changes. Next inspect +800..a00. Gameplay untested.

## December 27 - DoBehavior grind slope active9118

bs9112..14 helper expansion and candidate loop bindings regressed or tied. bs9115 index 15 moved existing ahead transfer before behaviorLen2 and height extraction after angle assignment. bv9117 confirmed only +1870..1894 changed, a0 holds ahead until pextuw, f12/f13 carry XY length and Z to FastArcTan, f0 saved to grind.ang before call executes. All 222 calls unchanged and 154/154 dispatch entries exact. live9118 reproduced trial9116 at 3928/4501 (+4), 16144 bytes, 18004 slot 688 frame. Strict NONMATCH 9615 code and 19 table bytes, 399 compiled zero retained no size changes. No gameplay test. Next check +1000..1300 against active9118.

## December 27 - Grind attack checks after active9082

bv9103/06 checked SetCollDamIn +2294 and CollMobysSphere_Fix +22c8. Both call offsets are correct. bs9104/05/07 velocity and elevation helpers, moby pointer read placement tied or regressed. bs9108/10 explicit transfers matched a few more bytes but no more words. Keep the shared helpers. No promotion. Next check +1700..1900 against active9082.

## December 27 - Grind centering checks active9082

bv9094/96 and bv9100 show the correction reload and unit creation reversed at +20c8/cc. AccelDelt remains at retail +20c0. bs9095/97/98 scratch store placement, below flag binding, and separate position reads tied or regressed. bs9099 reordered speed clamp lost at least five. bs9101/02 explicit gain/damping and separate sum components did not improve 3706 masked. No promotion. Next check grind attack +2200..2300 after the height clamp.

## December 27 - ResetHero collision and tail trials after active8947

rv8949 shows second CollLine_Fix at +968 vs +970 retail. rh8950..52 tried retaining ip and origin, explicit bottom/top registers, zero-path scratch store and caching hit. Extra zero store pushed size to 4112 or more. rv8953 shows only 26 differences after +be0. rh8954/55/57 varied idle and camera store ordering, owner lifetime and vector loads without improving 783 masked. No source promotion. Focus next on the earlier +180..328 and +54c..750 partner paths.

## December 27 - Grapple offset after active9082

bv9087 shows retail loads sp+496 into vf2 before replacing xyz. The fourth lane does not contribute to direction since vsub.xyz preserves target.w and the length sum only uses xyz. bs9088/89 shared helper and packed-value choices tied at best. bs9091 trial 19 put the pack in v1 and displacement in vf2, but bv9092 confirmed the pack remains one word early and speed loaded before pextlw. bs9093 delayed speed and varied length stores without gain. No promotion. Next check +2000..2200 differences against active9082.

## December 27 - DoBehavior vehicle anchor active9082

bs9079 split the distance sum around the anchor copy using accSum2 and accAddZ. bv9081 confirmed only +3560/+3564 changed, vf5 gets vf7 without modifying ACC, all 222 calls unchanged and dispatch 154/154 exact. live9082 reproduced trial9080 at 3924/4501 (+2), 16126 bytes, frame 688 slot 18004. Strict NONMATCH 9633 code and 19 table bytes, 399 compiled zero retained no size changes. No gameplay test. bs9076 radial copy lost two words. bs9083/86 height timing before FastArcTan tied or added two words. Next examine the grapple offset pack at +33e8..3458.

## December 27 - Ledge unit preservation after active9061

bs9065/66 removing stepUnit caused an extra spill/reload or reduced frame to 656. bv9067 confirmed compiler reload before first qRsqrt. bs9069/71 float magnitude and store timing still one or two words long. bs9072 removing second vector copy restored size at cost of 18 matches. bs9073 integer magnitude variants tied. Keep active9061 explicit stepUnit and both UpdateLedge offsets. Next examine the +3300..3600 cluster.

## December 27 - DoBehavior ledge cross active9061

bs9057 pinned forward to retail vf3. bv9060 checked vf3 receives vf2 before the split, both left cross ops use vf3, right unchanged. Only +3b50 changed, all 222 calls unchanged and 154/154 exact table. live9061 reproduced trial9059 at 3922/4501 (+1), 16120 bytes, 18004 slot frame 688. Strict NONMATCH 9639 code and 19 table bytes, 399 compiled zero retained no size changes. No gameplay test. bs9058 second probe stores tied at best. bs9062/64 float 0.2 and qWaitScale3 variants remain one or two words long. Next test keeping unit directly across both UpdateLedge calls instead of explicit stepUnit store/load.

## December 27 - WALK_TO_POS speed branches after active9042

bs9044 shared speed and base shortened by six words. bs9046/48/49 restored size with scoped reads but trial9050 tied 3921, lost nine matching bytes and moved FastArcTan to +27b8. bv9051 shows the first spherical speed load uses gp in the delay slot and the flat branch loses a word. bs9052 gained one more object word with extra volatile accesses and pins, fewer matching bytes, not promoted. bs9053 local ordering tied. restore9054 re-linked and verified loaded bytes identical to active9042. Next check +3b00..3d00 separately.

## December 27 - DoBehavior WALK_TO_POS active9042

bs9031/34 dedicated delta grew the frame. bs9035/38 reused the mutually exclusive ones slot at sp+112 rather than retail sp+528. bv9040 confirmed the same delta saved and loaded around FastArcTan, heading store in branch delay slot, both distance paths correct, spherical result goes to f20 without retail's unused sp+16 store. Only +2698..26e8 changed, only FastArcTan moved to retail +26a0 among 222 calls, 154/154 dispatch entries exact. live9042 reproduced trial9039 at 3921/4501 (+14), 16119 bytes, slot 18004 frame 688. Strict NONMATCH 9640 code and 19 table bytes, 399 compiled zero retained no size changes. No gameplay test. Next inspect shared speed calculation at +2744..2804.

## December 27 - DoBehavior teleport zero active9029

bs9020..22 stride load, store and lift variants tied or regressed. bs9024 uses shared vecOne and D25 fastZero for retail addiu v1,zero,0. bv9026 shows only +2bfc..2c14 changed, same positions and subtraction, zero still scheduled later, 222 calls unchanged and 154/154 exact dispatch entries. Explicit position loads bs9028 added two words. live9029 reproduced trial9025 at 3907/4501 (+1), 16067 bytes, 18004 slot, frame 688. Strict NONMATCH 9692 code and 19 table bytes, 399 compiled zero retained no size changes. No gameplay test. Next try the +2600..2800 cluster using active9029.

## December 27 - DoBehavior teleport direction active9018

bs9014 trial 1 uses a separate flat copy and ordered length test. Removed compiler-eliminated lengthSq before promotion. Retail stores sq in the delay slot, ours has a nop there. bv9016 verified +2c30..2c70 only, delta and flattened stores to sp+368, vf7 input and vf6 scaled step, unchanged valid/zero paths, 222 unchanged calls and 154/154 exact targets. live9018 reproduced trial9015 at 3906/4501 (+6), 16061 bytes, 18004 slot, frame 688. Strict NONMATCH 9698 code and 19 table bytes, 399 compiled zero retained no size changes. No gameplay test. Next check +2c88 lift constant and stride store and loads before the two sphere calls.

## December 27 - DoBehavior bounce active9005

bs8997 common motion store aligned FastAddRots but shifted the following states. bs9002 separate acceleration reads for gain/damping and speed before limit restored alignment. The setting is read twice vs once in retail with no intervening call or write. bv9004 verified both Z paths feed the common store, only +3d98..3eb0 changed, 222 calls in order with only FastAddRots moving to retail +3e60, 154/154 dispatch entries exact and outside loads unchanged. live9005 reproduced trial9003 at 3900/4501 (+9), 16044 matching bytes, slot 18004 frame 688. Strict NONMATCH 9715 code and 19 table bytes, 399 compiled zero retained no size changes. No gameplay test. Next inspect the +2c00 cluster with active9005.

## December 27 - DoBehavior shared turn and bounce active8947

bv8988/89 confirmed Turn at +45e4 with 33 mismatches in +4500. bs8990..92 shared turn parameter pins, branch-local arguments and gain/damping storage did not improve 3675 object words. bv8993/94 shows FastAddRots two words late at +3e68, first delay at +3dfc, second a nop at +3e48. bs8995/96 bounce packing, transfers and bool variants tied or regressed. No promotions. Next isolate +3e44 delay slot using common motion result across both paths.

## December 27 - Inverse rotation scheduling active8947

av8983 isolated the final four RelativeZAngle differences to identical instruction words at +568/56c/58c/59c in another order. ap8984 tested earlier sxsy, xx and m21 placements. ap8985 delayed m21 through the high/low transfers (best 52 differences). ap8986 trig qualifiers and row stores tied at best. ap8987 unpinning subsets of eight floats or delaying neg+m21 regressed. No source promotion. Return to DoBehavior and isolate a local block with fixed call offsets.

## December 27 - RelativeZAngle scheduling after active8947

av8976 confirms 44 differing words. ap8977/78 tested first rotation and zero transfer bindings. ap8980 tested moving cy, yy, sy and the sz store in the second rotation. ap8982 permuted the third rotation's first five arithmetic/store statements and trig qualifiers. Best tied 44 differences and 155 bytes. av8981 verified the unusual FastArcTan(nz, nz) is correct, retail mov.s f13,f12 in the call delay slot. No promotions. Next isolate +568..59c in the final inverse rotation.

## December 27 - GB_GetResurrectionSpot address and transfer trials active8947

sv8966/71 verified retail +c70 uses the low relocation on the load and +cd8 loads in the loop exit delay slot. Keep the memcpy cursor read. sp8968..72 direct array accesses shifted the tail by two words, integer cursor variations did not combine t0 load with t2 base. sp8975 tested 128 ordered/free transfer combinations after the rotation multiplies. None reversed +918/91c. Baseline remains 28/993 differing words. No promotions. Switch focus to RelativeZAngle and compare the corresponding VU scheduling against this block.

## December 27 - Partner and respawn checks after active8947

rv8958/61 traced both partner paths. rh8959/60/62/63 tried cached partner, yaw reload, lateral bits, typed array addressing, vector helpers and mission condition scheduling. Best tied 783 masked words. Direct partner switch loses one word overall despite correcting the call locally. sv8964 reconfirmed 28 differences in GB_GetResurrectionSpot. sp8965 moving vecOne/vecOneFree around cy*sz and swapping operands did not improve +918. No source promotion. Next inspect the +c3c Hero array base and +c70 load in GB_GetResurrectionSpot.

## December 27 - ResetHero final up pointer active8947

rv8941..42 found retail s8 holds the up pointer and s7 holds CollOutput.ip. rh8943 direct row1 t2 lost 44 words. rh8944 index 1 bound the nonzero up pointer to s8. rv8946 showed only paired s7/s8 substitutions across saves, both rotation uses and both final up paths, no call or outside load changes. live8947 reproduced trial8945 at 781/1026 (+4), 3341 matching bytes, 4104 slot, 432 frame. Strict NONMATCH 9755 code bytes and 19 table bytes, 399 compiled zero retained no size changes. No gameplay test. rh8948 moving upAxis into work.otherSquare regressed. Next examine second ray +920..980 and CollOutput.ip pointer hoisting.

## December 27 - ResetHero final endpoints active8940

rh8934 grouping three vectors shifted code. rh8935 index 5 grouped only top/bot, kept upAxis separate and reused lengthSq. rv8937/38 confirmed 27 unchanged call words, no outside load changes, spill stores paired with reloads, s7/s8 swapped consistently, sp+256 upAxis on both paths, top/bot stored and passed at retail sp+224/240. live8940 reproduced trial8936 after field comments and renaming at 777/1026 words (+5), 3330 matching bytes, 4104 slot and 432 frame. Strict NONMATCH 9766 code bytes plus 19 table bytes, 399 compiled zero retained no size changes. No gameplay test. Next investigate s7/s8 selection for upAxis and the partner packed value at +3d8/+800.

## December 27 - ResetHero final downward length active8931

rh8927 tried the final ray vf3/vf5 pipeline for both spawn paths without gains. rh8928 index 1 reused work.lengthSq after resetFinalRotation. rv8930 confirmed only +b2c changed from sp+48 to retail sp+32 and all 27 calls and outside loads unchanged. live8931 reproduced trial8929 at 772/1026 words, 3301 bytes, 4104 slot, frame 432. Strict NONMATCH 9795 code bytes and 19 table bytes, 399 compiled zero retained no size changes. No gameplay test. rv8932 shows retail up at sp+208, top at +224 and bottom at +240. rh8933 direct stores and reloads with separate locals peaked at 667 masked vs 774. Next try grouping all three final vectors in a separate struct and inspect s8 base selection.

## December 27 - ResetHero stack and gadget trials after active8918

rv8919..20 verified unit vector retail sp+288 vs compiled sp+272 and scalar spill offsets. rh8921 removing otherSquare dropped the frame to 416, rh8922 moving it outside scratch added two instructions, rh8924 permuting the four last vectors within and outside scratch at best tied 773 masked words. rh8925 pointer-based first gadget loop peaked at 767 vs 773. No source promotions. Keep active8918 and focus next on the VU register allocation in the three normalization blocks rather than stack declaration order.

## December 27 - ResetHero first ray active8918

rh8913..15 split length stores, tested vector pins and base access. rh8915 index 107 reused work.downLengthSq, read position directly and used vecToGpr for the up test. rv8917 checked both branches, stores at sp+96/112/128, all 27 calls, no changes outside +480..54b. live8918 reproduced trial8916 at 771/1026 words (+1), 3300 matching bytes, 4104 slot, 432 frame. Strict NONMATCH 9796 code and 19 table bytes. 399 compiled, zero retained, no size changes. No gameplay test. Next investigate unit vector spill at sp+272 versus retail sp+288.

## December 27 - ResetHero spawn ray layout active8911

rh8904 trial 16 isolated rh8905 grouped existing first and second collision vectors in resetScratch, split first up-axis sum using accSum2 and accAddZSelf without a new pin. rv8907..8910 verified first endpoints sp+112/128 and second sp+176/192 on both index paths, corresponding up stores sp+96/160, zero and nonzero paths, all 27 call words and outside loads unchanged. Six scalar spill addresses rotated with corresponding loads. live8911 reproduced trial8906 at 770/1026 words (+9), 3294 bytes, 4104 slot, 432 frame. Strict NONMATCH 9802 code and 19 table bytes, 399 compiled zero retained no size changes. No gameplay test. Next examine first ray code +48c..54c with bot vf3 and separate length stores, using active8911 as baseline.

## December 27 - Spawn selection follow-up active8883

sv8884 rechecked all 28 differences in GB_GetResurrectionSpot. sp8887 direct g_Hero fallback changed the high register but reordered the setup and cost two words. sp8889/91 unpinning all and pinning the per-iteration slot still moved the increment. sp8894 trial 64 puts vmaxw at +918 but sends the multiply to +934 and swaps f15/f16 (sv8895). sp8896 pinned my and nz and tested 240 permutations of the five independent statements. None matched both +918 and +91c. No production changes.

## December 27 - Death height state snapshot active8883

ts8880 trial 2 removed the belowDeathHeight pin and reads hero state once after the height, ground and base guards. The volatile read preserves retail load order. tv8882 confirmed only 11 words at +340..36c changed, same five exclusions (118,153,126,122,49), unchanged calls, table and outside loads. live8883 reproduced trial8881 with 4620/6611 matching words (+5), 19840 matching bytes, 592 frame and 135/154 exact entries. Strict NONMATCH 9815 code and 19 table bytes, 399 compiled zero retained, no size differences. No gameplay test.

## December 27 - Remote connection and taunt checks active8874

ts8869 trial 38 pins only the boolean result in v0 and saves connected in s64. Checked HeroInitBodyState.h for adjacent 150 and 151 and grouped those two via unsigned range after the swing check. tv8873 confirmed +64..fc exact, old and new predicates agree for all states and signed extremes, only +94..178 changed. Calls and table identical, death entry remains at +180 instead of +184. live8874 reproduced trial8872 with 4615/6611 matching words (+32 linked vs +33 masked), 19818 matching bytes, 393 calls, 135/154 entries exact, 592 frame. Strict NONMATCH 9837 code and 19 table bytes, 399 compiled zero retained no size differences. No gameplay test.

## December 27 - Entry and timer snapshots active8864

ts8856 trial 17 isolated ts8857 read seqState before subState, replaced pinned bool connected with plain s32. tv8859 checked all null and dropped guards and saved fields, HandleDamage +5c and HandleLockon +6c restored, active8860 +20 words. ts8861 trial 0 declares subState first and assigns it after seqState. tv8863 confirmed only four offsets change and restored sp+380 subState and sp+384 seqState including epilogue, +1 word. live8864 reproduced trial8862 with 4583/6611 words, 19699 matching bytes, 393 call targets unchanged in order and same 135/154 dispatch entries. Strict NONMATCH 9956 code and 19 table bytes, 399 compiled zero retained no size differences. No gameplay test.

ts8846 shared glove exit plus expanding 26 local exits arrived five words short with 608 frame. ts8851 index 111 aligned the glove variant through +780 with 592 frame, then loses one word per transition and 10 by +102c. Use tv8852 drift report for future work and rebase scripts on changed entry.

## December 27 - Jump and recovery comparisons, retain active8831

tv8832 verified the isolated image. ts8836 combined electric and normal hit exits lost matches. tv8839 and ts8838 confirm the scalar distance reload places RelativeZComponent correctly but leaves one extra word because abs.s runs before the limit load. Preserve the correct threshold after the call. ts8842/44 direct bailout adds six words, integer bounce adds one, changing first magnitude store removes two. None improve. tv8845 shows shared tail setup adds a word at +5c24 shifting the walk-speed test and seven incoming branches. Revisit the shared tail as a whole.

## December 27 - Fall wind load active8831

ts8827 trial 16 isolated in ts8828 loads stepDir before the -1 multiplier. tv8830 verified only six words at +4b24..4b40 changed, negated direction still stored to wind velocity and scratch, hadWind set, 393 calls and whole table unchanged. live8831 reproduced trial8829 with 19610 matching bytes (+2), 4562/6611 words unchanged, 135/154 dispatch targets retail. Strict NONMATCH 10045 code and 19 table bytes, 399 compiled zero retained, all sizes exact. No gameplay test. ts8816/18/19/22/25 glide, ledge, quickWalk and vector storage variants lost matches. Direct canDrop saves one word but needs a compensating instruction before GLIDE without shifting Death.

## December 27 - Fall entries active8813

ts8809 trial 40 formatted in ts8810. Named local slope expiry and used direct timer test in fall. tv8812 checked local player, 301 frames, damage 50, virtual death fall and Death(true), 18 frames or distance >1.75, +4760..47bc retail. Only +46e0..4774 code changed. Three slope calls one instruction later than active8768, all 393 targets in order. FALL and SWING_FALL restored to +4760. live8813 reproduced trial8811 with 4562/6611 matching words (+6), 19608 bytes and 135/154 dispatch entries exact. Strict NONMATCH 10047 code bytes and 19 table bytes, 399 compiled zero retained, sizes unchanged. No gameplay test. ts8803/05 ledge grab changes and ts8807 traversal pins did not improve.

## December 27 - Grapple and grind review, active8768 retained

tv8785 found only the shared tail branch at +3170 differs in +3054..31fc. ts8789/90/92 local grind exit adds four words and direct offRail saves two. Sharing ramp jump or the later landing and fall exits lost matches. tv8793 shows scalar height in retail at +3e74 and vector extraction in active. ts8794/95/97 and ts8801 tested scalar height, landing flag, timer and dz alternatives. Scalar height shifts later code at least two words without compensation, best compensated variant still loses a word. No production edit. Next check ledge grab and traversal from +4080.

## December 27 - Skid through grapple trials, retain active8768

tv8769 confirmed active8768. ts8771/74/77/78 found sharing MAGNE_ATTACK idle with returnToIdle shifts SKID from +1 to -1 word. Forcing an integer reload of etcTransFrm adds two words. ts8779/80 local pullshot idle adds four, sharing the preceding crouch fall does not balance it without losing matches. tv8781/83 show the crouch LOOK transition sets the following Pad_MappedPad at +2ea4 with update pinned and +2e9c without (retail +2ea0). ts8782/84 direct slope and alternative argument pins at best tie. No source promotion. Next investigate GRAPPLE_PULL after +3054.

## December 27 - Position state exits active8768

ts8765 trial 5 shared the walkToPos exit and separated the animation flag and heading load. tv8767 verified skid flag branch +2860 to +2938 and idle +2878 (teleport flag reloaded after virtual idle call, XY distance >0.2, state 100). Both dispatch entries remain nonexact, skid one further word late and idle one closer. Only +2748..2938 code changed, FastDiffRots now retail +2814, UpdateWalkAnim +2850, 393 call targets unchanged in order. live8768 reproduced trial8766 with 4556/6611 words (+5), 19580 matching bytes, 592 frame, 133/154 dispatch entries exact. Strict NONMATCH 10075 code bytes and 21 table bytes, 399 compiled zero retained, sizes unchanged. No gameplay test. All walkTargetDistance invocations now use ordered=false.

## December 27 - Charge collision helpers active8759

ts8755 trial 2 isolated in ts8756 replaced both direct VU0_ASM statements in the charge collision sum with shared accSum2 and accAddZ. tv8758 confirmed every linked load identical to active8741. live8759 reproduced trial8757, 4551/6611 words and 133/154 table entries retail, strict NONMATCH 10095 code and 21 table bytes, 399 compiled zero retained, no size changes. No gameplay test. ts8744/45 floor, lookback, strafe and wade variants did not improve. ts8749 and ts8753/54 bounce and speed scheduling failed to remove the extra nop at +25d0 without losing matches.

## December 27 - Walk entry active8741

ts8736 trial 15 formatted in ts8738. Share jump bounce idle exit, keep slope slide local, cache offGood and remove previous/shallow pins. tv8740 verified jump bounce checks bit 1 before idle +301c, slope and fall arguments, 393 calls unchanged in order (LookmodeTransition now retail +1f04). Only +1ed8..1f58 changed in code, WALK, ICE_WALK and WADE restored to +1ef0. live8741 reproduced trial8739 at 4551/6611 words (+9), 19560 matching bytes, 592 frame, 133/154 entries retail. Strict NONMATCH 10095 code bytes and 21 table bytes, 399 compiled zero retained and no size differences. No gameplay test. Floor check still one instruction early at +1f88.

## December 27 - Throw attack and shuriken active8728

ts8724 trial 22 formatted in ts8725. Reload mayaFrm for both throw bounds and cache shuriken interping before the input check. tv8727 checked the flag is read again after PadRingBitsOn, only +1d74..1df4 changed in code, all 393 call targets in order with SnapAnim moved to retail +1dcc. Only THROW_SHURIKEN moved in the table, now retail +1ddc. live8728 reproduced trial8726 at 4542/6611 words (+22), 19508 matching bytes, 592 frame, 130/154 table entries exact. Strict NONMATCH 10147 code bytes, 24 table bytes, zero size differences and zero retained of 399. No gameplay test. ts8721 jump attack reorder alone lost alignment.

## December 27 - Idle surface swim active8718

ts8715 candidate 17 cached stateTime after the optional TransAnim before checking stickStrength then time. tv8717 verified only +1738..176c changed, float threshold 0.2 and state >10, 393 calls and entire dispatch table unchanged. live8718 reproduced trial8716 with 4520/6611 matching words (+6), 19425 matching bytes, 592 frame, 129/154 retail dispatch entries. 399 compiled zero retained, no sizes changed, strict NONMATCH 10230 code bytes and 25 table bytes. No gameplay test. ts8709 countdown variants and ts8714 shared water jump lost alignment. Directly reversing comparisons without saving time shifts SWIMSURF one instruction late.

## December 27 - Taunt exit and death states active8703

ts8685 trial 44 split the walkOk check and cached ground type before strafe decision. tv8688/89 verified both footsteps, four retargeted branches to beginWalk at +fcc, all 393 call targets in order, unchanged outside loads except six table entries now retail. active8690 gained 32 words. ts8691 trial 32 expanded delay selection, tv8693 only +100c/1010 changed for active8694 +2. ts8699 trial 7 of ts8698 split the local flag from the saved localPlayer and removed the gameType pin and volatile cast. tv8702 verified +fdc..1128 exact, calls and table unchanged. live8703 reproduced 4514/6611 words, 129/154 table targets retail, 26444-byte slot, 592 frame. Strict NONMATCH 10256 code bytes and 25 table bytes, 399 compiled zero retained, no size changes. No gameplay test.

## December 27 - Grind vector reuse active8672

bs8659 keeping a unit vector live across calls grew the frame. bs8660/64/67/68 tested the existing ones vector and correction scratch writes. bs8669 trial 14 split rate times cap before the final multiply. bv8671 checked the unit vector store at +1774 before the branch, no overwrites or dispatch entries before the last reload at +212c. The four loads use sp+112 versus retail sp+512. Calls and dispatch unchanged, all other loaded bytes preserved. live8672 verified 3891/4501 words, 16004 bytes matched, frame 688. Strict NONMATCH 10412 code and 31 table bytes, 399 compiled, no retained entries or size changes. bs8674 speed store reordering at +2018 tied at best. No gameplay test.

## December 27 - Rail switch loads active8655

bv8630/31 traced bs8629 trial 128 drift to +2374, where the swing fall global load loses its GP branch delay slot. bs8635/38 did not recover it. bs8640..47 tested smaller changes to switch time and the rail load. bs8651 separated vertical extraction with pextuw. bs8652 shared helpers lost three words versus trial8653. bv8654 verified only +1ac4..1adc changed, v0 consumed before rail load, v1 used for after. Same 222 calls and 154 retail dispatch targets, outside loads and frame. live8655 reproduced 3887/4501 words and 15980 bytes. Strict NONMATCH 10436 code and 31 table bytes, 399 compiled, no retained entries or size changes. No gameplay test.

## December 27 - Grind rail offset active8614

bs8608..11 isolated pos vf3 and rise vf5 at the vertical add. The shared helper lost both pins. bv8613 verified only +1bb0..1bc8 changed. Updated position feeds the rail subtraction and store. Motion written before clearing vf1. Same 222 calls, 154 dispatch targets and all other loaded bytes. live8614 reproduced 3885/4501 words and 15973 bytes, frame 688. Strict NONMATCH 10443 code and 31 table bytes, 399 compiled, zero retained, no size changes. bs8616/18 railZ and interleaved motion and bs8621 caching ++switchTime missed by one word either direction. Discard bs8623/26 which duplicated the zero constant. Corrected bs8628/29 also missed size. No gameplay test.

## December 27 - Grind movement active8606

bs8592 trial 19 plus 384 uses two explicit vecStore helpers, ordinary scratch write in branch delay, checked distance flag and separated sum. bv8594 verified only +1c10..1c6c changed. +15 matching words. bs8602 trial 34 uses bool clamp, reads delta through a0 between motion load and X copy and writes Y with a normal assignment. bv8604/05 checked both paths load closestPoint into vf4, same switchTime <= 48, position and motion stores. +10 more words. Both linked trials preserved all 222 calls, all 154 retail dispatch targets, outside loads, 688 frame. live8606 reproduced 3880/4501 and 15964 matching bytes. Strict NONMATCH 10452 code and 31 table bytes, 399 compiled and zero retained, no size changes. Next try +1bb0..1bcc position vf3, delta vf5 and zero vf6. No gameplay test.

## December 27 - RelativeZAngle vector helpers active8580

ap8563/64 first rotation Z and XY transfers, ap8566 prologue, ap8568/70/72 second rotation yc and zeroA scheduling and ap8573/74 later products tied or regressed. av8571 moved two differences out of +28c..2ac but lost four at +2b0..2bc. ap8575 MMI substitutions regressed. ap8578 identified three equivalent VU operations. la8579 replaced the rzBits transfer and two final row loads with shared helpers, verified all loaded segments identical to active8560, three retail calls, 1664 bytes. live8580 reproduced 372/416 words. Strict NONMATCH 10548 code and 31 table bytes, 399 compiled and zero retained, sizes unchanged. No gameplay test.

## December 27 - ResetHero final ray active8560

rh8552 first spawn ray and duplicate collision call variants regressed. rh8555 separates accSum2 and accAddZSelf with unit vf5. rh8556 unpinned alternative lost three matches. rv8558 verified 27 calls and all outside loads unchanged. rv8559 checked all six stack offsets remapped consistently outside +b00..b14. live8560 reproduced trial8557 at 761/1026 words, 4104 bytes, frame 432. rh8561 upward ray no gain. Strict NONMATCH 10548 code bytes and 31 table bytes, 399 compiled, zero retained, no size changes. No gameplay test.

## December 27 - Transitions direction stores active8548

tv8532/33 verified MB_randRot three words early and CollLine_Fix two early. ts8534/39 float scales and angle lifetimes grew or regressed. ts8540..43 wind stores, axis and step variants tied at best. tv8546 showed only trial 18 of 1..23 matched the baseline object exactly. Replaced both direction vecStore calls with assignments. lt8547 verified identical loaded segments to active8528 and live8548 reproduced that ELF. 4476/6611 retail words, 393 calls, 123/154 retail table targets. Strict NONMATCH 10563 code and 31 table bytes, 399 compiled and zero retained, no size changes. No gameplay test.

## December 27 - Resurrection spawn transfers active8528

sv8518 confirmed 28 differences. sp8521 tested base and node lookups together (256 variants), sp8523 tested moving the Y transfer around the one-vector creation, no gain. sp8524/25 isolated an unnecessary vf3 pin. sp8526 replaced four raw qmtc2 transfers in the two destination cases with vecFromBits. link8527 checked identical loaded segments to active8517, all 16 calls and 3972-byte slot. live8528 reproduced the trial. Strict NONMATCH 10563 code and 31 table bytes, 399 compiled and zero retained, no size changes. sp8529 remaining vector and MMI substitutions all regressed. No gameplay test.

## December 27 - Bounce motion active8517

bs8513 pins motion at the XY copy after plain pin/helper trials bs8507 failed. bv8516 verified only vf1/vf2 interchange at ten sites +3dc4..3e58 across the original motion load, XY copy and both Z paths. Calls, dispatch table and outside loaded bytes unchanged. live8517 reproduced 3855/4501 matching words, 15868 bytes. Strict NONMATCH 10563 code and 31 table bytes, 399 compiled, zero retained, no size changes. bs8510/12 ordinary airborne write shared Z tail and shrank 1-2 words shifting later cases. bs8514 packed XY pins no gain. FastAddRots still two words late. No gameplay test.

## December 27 - Cable length active8501

bs8496 splits vecSum3 into accSum2 and accAddZ around the independent distance transfer. bv8500 confirms only +35a8/+35ac changed, both now retail. Same loaded bytes outside DoBehavior, 222 call sites and 154 retail table targets. live8501 reproduced 3853/4501 words, 15866 bytes, 18004-byte slot. Strict NONMATCH 10565 code and 31 table bytes, 399 compiled, zero retained, no size changes. Extra direction copy in bs8493/95/98 grew by 1-2 words. bs8503/04 swim particle tests at +370 (one, magnitude, copy, store) lost matches. No gameplay test.

## December 27 - Grapple pull vehicle active8491

bs8483 plain pins unchanged. bs8488 uses vecLoad for actual, pins the copy and position load to match retail. bv8486 and bv8490 checked trial8485 and identical trial8489, changes confined to +34f8..3560. vf1 copied to vf2 before position reuses vf1, drag vf3 and gravity vf4. All 222 calls and 154 dispatch targets unchanged. live8491 reproduced 3851/4501 words and 15858 matching bytes. Strict NONMATCH 10573 code and 31 table bytes, all 399 compiled, zero retained, sizes unchanged. Next try radial copy at +35b4 before qWaitScale3 and zero path. No gameplay test.

## December 27 - Ledge traverse active8481

bs8475 moves the copy inside behaviorCross between vopmula and vopmsub, uses the bits of 0.2f in the ledge step scale. bv8477 checked only +3b38..3bac changed, left uses facing x gravity and right gravity x facing, valid/zero results vf2, same 222 calls, 154 retail dispatch targets and outside loaded bytes. live8478 and live8481 (removed unused behaviorScale overloads) reproduced trial8476 with 3843/4501 words, 15846 matching bytes, frame 688. Strict NONMATCH 10585 code and 31 table bytes, 399 compiled and zero retained, no size changes.

## December 27 - Particle speed active8463

bs8460 uses ordered sin/cos extraction, low and high speed products
and an XYZ copy into a zero vector before MB_randRange. bv8462 checked
only +1040..10a4 changed, f12 and f13 bounds, XY products and sp+208
store in the delay slot, same 222 calls, 154 retail table entries and
other loaded bytes. live8463 reproduced trial8461 at 3832/4501 words,
15800 bytes, frame 688. Strict NONMATCH 10631 code and 31 table bytes,
399 compiled, no retained assembly or size changes. bs8453 gravity
attempts lost words. Next inspect +3b00.

## December 27 - Particle velocity active8451

bs8448 pinned the two retail pextlw operations. bv8450 checked only
+1060..1088 changed, zw packed before a0/a1 reused for xy, correct
pcpyld and velocity store, same 222 calls, 154 retail dispatch targets
and outside loaded bytes. live8451 reproduced trial8449 at 3825/4501
words, 15777 bytes and frame 688. Strict NONMATCH 10654 code and 31
table bytes, no size changes, 399 compiled, zero retained. Reject
bs8438 probe 41 despite higher score because f0 was overwritten by
node height before the distance comparison. bs8440..44 did not gain.

## December 27 - Grind path setup active8436

bs8433 selected the shared loads for next and upcoming node and
saved the unit vector to ones before the rail search. bv8435 verified
only +1714..179c changed, s0 node index, f1 threshold, vf3 unit
stored and reloaded at sp+112, same 222 calls, 154 retail dispatch
targets and other loaded bytes. live8436 reproduced trial8434 at
3820/4501 words, 15767 bytes and frame 688. Strict NONMATCH 10664
code and 31 table bytes, 399 compiled, zero retained, no size changes.
Next check the candidate height and separation tests at +17c4..1820.

## December 27 - Grind AccelDelt active8423

bs8419 uses bs8418 probe 56, sharing the initial speed adjustment and
splitting the first length calculation around the rate loads. bv8421
verified +2028..20c4 only, f15 cap scaled before f0 reused, negative
distance at sp+328, correction saved at sp+528, 222 calls, 154 retail
dispatch targets and other loaded bytes unchanged. live8422 and live8423
after dropping unused behaviorStoredLength both reproduced trial8420,
3809/4501 words and 15730 bytes with frame 688. Strict NONMATCH 10701
code and 31 table bytes, 399 compiled, zero retained and no size changes.
Next check +1700 path setup. Use active8423 for the next comparison.

## December 27 - Grapple angle active8409

bs8406 uses bs8405 probe 4 with shared loads and pinned retail vsub.xyz.
bv8408 verified only +3310 and +3314 changed, vf6 from dest at sp+400,
same FastArcTan inputs, 222 calls, 154 retail targets and outside loaded
bytes. live8409 reproduced trial8407 at 3788/4501 words, 15672 matching
bytes and frame 688. Strict NONMATCH 10759 code and 31 table bytes,
399 compiled and no retained assembly or size changes. bs8399/8402/8403
splitting qWait and qRead left the call delay slot empty. +24b0 to
+267c exact. Pull turn bs8395 and anchor bs8397 did not improve.

## December 27 - Slope slide active8392

bs8389 changed rate to f1 and assigned gravitySource after the scale.
bv8391 verified +22d0 through +24ac exact, only +2330..2344 changed,
same shared gravity branch, 222 calls, 154 retail dispatch targets and
outside loaded bytes. live8392 reproduced trial8390 at 3787/4501 words,
15670 matching bytes, frame 688. Strict NONMATCH 10761 code and 31
table bytes, 399 compiled, zero retained, no size changes. bs8382,
8384, 8385, 8387 collision and rail trials tied or regressed.

## December 27 - Grind attack active8380

bs8376 selects bs8375 probe 52. Ordered angle transfer and shared
sin/cos macro, explicit origin load and walk delta transfer. bv8378
verified +2234..22cc and +2674/+267c only, attack velocity, hit and
sphere arguments intact. bv8379 confirmed the latter two zero motion
words now match retail v0. Walk +27ac unchanged, same 222 calls,
154 retail dispatch targets and outside loaded bytes. live8380
reproduced trial8377 with 3783/4501 words, 15660 bytes, frame 688.
Strict NONMATCH 10771 code and 31 table bytes, no size changes,
399 compiled and zero retained. Next inspect +22a8 source load.

## December 27 - Grind centering speed active8370

bs8367 split the length wait and read around the centeringSpeed load,
then used accAddZSelf with accSum2Free for normalization. bv8369 checked
+20f0..2140 only, Q read before the next division, correct source vector
and speed, unchanged 222 calls, 154 retail dispatch targets and outside
loaded bytes. live8370 reproduced trial8368 with 3768/4501 words, 15611
matching bytes, frame 688. Strict NONMATCH 10820 code and 31 table bytes,
399 compiled, zero retained, no size changes. bs8366 reusing the outer
unit grew the frame to 704. The +20cc repeated instruction sequence
was another length calculation, not a displaced branch.

## December 27 - Grind switch trials after active8347

bs8350..8358 hoisting switchTime and railZ and interleaving the motion
and position updates aligned +1b28..1b3c locally but shifted later
blocks. Combining the u8 comparison and vector zero variants did not
recover the full score. bs8359 pinning railZ alone tied in words.
No promotion. For the next pass check the longer shifted +20cc block
and the earlier branch layout instead of the +1b80 tail.

## December 27 - Grind length active8343 and active8347

bs8340 split qWait and qRead around the adjuster load. bv8342 verified
only +1bd0..1c04 changed and Q preserved. bs8344 split accSum2 and
accAddZSelf with vecOne between them. bv8346 verified only +1bd8..1bdc
changed and ACC preserved. Both retained 222 calls, 154 retail table
targets and other loaded bytes. live8347 reproduced trial8345 with
3762/4501 words, 15596 matching bytes and frame 688. Strict NONMATCH
10835 code and 31 table bytes, 399 compiled, zero retained, no size
changes. bs8339 restoring the u8 mask shifted later code, rejected.

## December 27 - Grind clamp active8336

bs8333 uses the existing vector helpers and reuses the first work slot
after reading the length. bv8331 checked +1bc8..1c60 only, saved center
reloaded on clamp, zero fallback and final XY update preserved, same 222
calls, all 154 retail dispatch targets and outside loaded bytes. bv8335
verified trial8334 identical to trial8330 without the redundant u8 cast.
live8336 reproduced trial8334 with 3755/4501 words, 15572 matching bytes
and frame 688. Strict NONMATCH 10859 code and 31 table bytes across
18 tables checked, 399 compiled, zero retained and no size changes.

## December 27 - Grind centering active8325

bs8321 preserved the horizontal vector across the distance test and
expanded the length calculation. bv8323 verified +1bb0..1c60 only,
v1 saved from vf4 until the clamp, f2 max and f1 distance, same 222
calls and all 154 retail dispatch entries, other loaded bytes unchanged.
bs8324 narrower scope tied. live8325 reproduced trial8322 with 3748/4501
words, 15544 bytes, frame 688. Strict NONMATCH 10887 code and 31 table
bytes, 399 compiled, zero retained, no size changes. Next try the
center clamp scale path +1c38..1c90 with the saved input.

## December 27 - End of DoBehavior after active8300

bv8302 shows missing andi at +43ac offset by a nop before the camera
rate multiply. bs8303/4 casts and pins did not restore it. bs8306/7
quicksand permutations scored at most 3526 versus 3527. bs8309 single
accel load in bolt crank saves two words, bs8310 separate Turn calls
add 3, 6 or 13. bs8312 death gravity assignments tied at best. Keep
active8300. Next investigate the +1be4 grind block.

## December 27 - Grapple speed active8300

bs8297 selects bs8296 probe(4), an ordinary local speed read before
offset conversion. bv8299 verified +33fc..3420 only, same vf2 speed
transfer, all 222 calls, 154 retail dispatch targets and other loaded
bytes. live8300 reproduced trial8298 with 3742/4501 words, 15522 bytes,
frame 688. Strict NONMATCH 10909 code and 31 table bytes, no size
changes, 399 compiled, zero retained. No direct store to sp+496 seen
before +3404, keep initialized displacement. Next check +43b4.

## December 27 - Grapple offset active8290

bs8287 uses bs8286 clean(6) with ordinary float products and the shared
wordsJoinLow. bv8289 verified +33e0..3404 only, target in a0 and
scaled sine and cosine in a3 and t0, unchanged 222 calls, 154 retail
dispatch targets and other loaded bytes. live8290 reproduced trial8288
with 3740/4501 words, 15510 matching bytes, frame 688. Strict NONMATCH
10921 code and 31 table bytes, 399 compiled, zero retained, no size
changes. Still investigate retail vf2 load at +3404 before vmove.xyz
and the length store in the branch delay slot at +3458.

## December 27 - Grind heading active8278

bs8275 pinned both retail ahead vector transfers. bv8277 verified
changes only within +1850..18a4, ahead saved and reloaded at sp+544,
same FastArcTan arguments and all 222 call sites, 154 retail dispatch
targets and outside loaded bytes. live8278 reproduced trial8276 with
3737/4501 words, 15499 bytes and frame 688. Strict NONMATCH 10932
code bytes and 31 table bytes across 18 tables checked, no size changes,
399 compiled and zero retained. bs8270 explicit length work got the angle
store at +1874 but left a nop at +18ac shifting subsequent code.

## December 27 - Walk speed sharing trial8264

bs8255 sharing the last two multiplies saved six words. bs8257 and
bs8259 recovered size by separating speed loads. bs8260 scored 3518
masked but trial8264 linked at 3732 with eight fewer matching bytes.
bs8262 and bs8263 moving the intermediate thrust store lost matches.
restore8265 reproduced active8253 loaded segments. No promotion.
Next try the shifted sequence at +1878 identified by bv8246.

## December 27 - DoBehavior walk heading active8253

bs8248 split the Y extraction into the retail prot3w and ordered float
transfers. bv8252 checked +268c..2698 only, unchanged 222 calls, all
154 dispatch targets and other loaded bytes. bs8250 explicit savedDelta
grew the frame to 704, rejected. live8253 reproduced trial8251 with
3732/4501 words, 15491 bytes, 688-byte frame. Strict NONMATCH 10940
code and 31 table bytes, no size changes, 399 compiled, zero retained.
Next check the two walk speed assignments near +27cc for delay slots.

## December 27 - Controller lookup and transition tails

sp8235 sharing the controller pointer across home base and node checks
shortened the function by one word but caused 935 mismatches. sp8236
separate declarations stayed at 28. tv8237 verified the same 48 dispatch
groups. ts8239 vtable and walk variants tied at best. ts8241 duplicating
the glove jump shortened the shared transition tail by 47 to 52 words
across the function. ts8244 direct timer check alone saves one word.
ts8245 sharing grabLedge with a boolean death test recovered slot size
but scored 4473 versus 4477 masked. No source promotion. For future
tail changes account for the global shift before scoring local changes.

## December 27 - Spawn and bounce checks after active8216

No promotion. sv8228 confirmed 28 linked word differences in
GB_GetResurrectionSpot. sp8229 tested the fallback hero cursor and
controller pointer loads. sp8230 through sp8233 tested vecOne placement,
rotation permutations and multiply operands. Swapping ax and ay moved
the mismatch to +914 without fixing +91c. Best still 28. Focus next
on the +bb8 and +bec base and node index calculations together.
bs8225 tested the bounce vector and distance comparison in DoBehavior.
No candidate beat 3514 masked object matches. audit8227 used report8216,
394 of 399 at threshold, no retained assembly.

## December 27 - DoBehavior teleport retry active8216

bs8212 uses a local stride saved before the collision call. bv8215
verified both paths produce vf6, save to sp+512 and reload for each
retry. Only +2c70..2cf0 changed. Same 222 call sites, 154 retail
dispatch targets and outside loaded bytes. live8216 reproduced
trial8214, 3729/4501 words, 15487 matching bytes and 688-byte frame.
Strict NONMATCH 10944 code and 31 table bytes, 399 compiled, zero
retained, 18 tables checked and no size changes. No gameplay test.

## December 27 - DoBehavior teleport step active8205

bs8202 captured the source moby before clearing both scale components
and separated the horizontal direction from the squared input. bv8204
verified only +2bf8..2c3c changed, with the scaled or zero step saved
at sp+512 for the retry loop. GCC coalesces the direction copy in vf2.
All 222 call sites, 154 dispatch targets and other loaded bytes stayed
identical. live8205 reproduced trial8203, 3724/4501 words, 15470 matching
bytes and 688-byte frame. Strict NONMATCH 10961 code and 31 table
bytes, 399 compiled, zero retained, 18 tables checked, no size changes.
No gameplay test.

## December 27 - ResetHero armor mask and initial loop

rh8165/67 fixing the gadget loop registers displaced the prologue.
rh8171 grouping both spawn paths' vectors did not restore the frame
and call offsets together. rh8175 trial 1 reads D_220C10 into a u16
in a0 before the 0x23f7 mpIndex test. rv8176/77 confirmed a GP load
in the branch delay slot with no assembler changes. Both armor calls
line up, but MB_SetMobyTeamTex moves to +578 instead of +57c and
CreateMoby and MB_SpawnInit move early. rh8180/82/84/86 combining
ray pointers, yaw reload and earlier MobyInstances loads lost matches.
rh8187 mission checks tied at best. Keep active8163.

## December 27 - ResetHero shared ray origin active8163

rh8160 trial 9 reads base.v once in C++ and adds it to both endpoints.
rv8162 verified the normal and zero paths join at +ba0 with vf1 set,
vf3 supplies both additions, and the delay slot stores top before
CollLine_Fix. Six changed pointer spills pair with their reloads.
All 27 call offsets and targets and loaded bytes outside ResetHero
unchanged. live8163 reproduced trial8161, 757/1026 words, 4104 bytes
in slot, 432-byte frame. Strict NONMATCH unchanged at 10979 code
bytes and 31 table bytes. All 399 compiled, 18 tables checked, no
size changes or retained assembly. No gameplay test.

## December 27 - ResetHero first spawn ray

rv8132 localized 53 differences to +480..57c. rh8134..8143 adapting
the second ray's accumulator order introduced extra por copies on
the 64-bit length checks. Keep those checks intact. rh8144 trial 46
moved the downward ray into the caller, restoring vf3 and the wait
order. rv8148/49 show +580 through +5cc one word early and s5/s6
reassigned until +714. rh8147/8150 store variants did not restore
alignment. Keep active8102. Next investigate the independent final
collision setup around +b00..bfc.

## December 27 - RelativeZAngle second and third rotations

av8117 checked the second rotation against active8102. ap8118..8127
varied product order, cy placement and yc binding. ap8125 #19 gained
two matches within +290..2ac but displaced four more through +2bc.
The third rotation ap8129..8131 showed direct volatile sx storage
loses one word despite reordering m20/yy/sxsy. Keep the existing
416-word version. No linked changes from these experiments.

## December 27 - RelativeZAngle rotation scheduling

av8103 checked active8102. ap8104/05 tested explicit Z and Y transfers,
ap8106/07 the final products, ap8110 the prologue, ap8111/12 the first
sin/cos and upper row. ap8114 variant 65 matches +e8 through +fc but
av8115 shows GCC moves z2 from +144 to +100 and changes the following
products. ap8116 pinning those products and delaying z2 still loses
18 words. Retain the 44-word difference. Next focus on the second
rotation at +294 rather than the first or final row.

## December 27 - Transitions crouch active8102

tv8084 showed the pullshot shift ends when loop alignment drops the
nop at +3b8c. Kept the original pullshot labels. ts8099 trial 0 shares
startSlope from CROUCH and pins the LOOK update argument. tv8101
checked LOOK (1,0,0,1) via +662c, slide (120,1,0,1) via +758 and
the CrouchJumpTransitions fallthrough. Second Pad_MappedPad moved
from +2e9c to +2ea4 (retail +2ea0). Same 393 call targets, unchanged
dispatch and outside bytes. live8102 reproduced trial8100, 4476/6611
words and 19243 matching bytes, 592-byte frame. Strict NONMATCH
10979 code and 31 table bytes, 18 tables, 399 compiled, no retained
assembly or size changes. No gameplay test.

## December 27 - Transitions shared exits after active8067

tv8068 verified the private ELF still equals active8067. tv8073 traces
the five shared death entries to the extra init argument at +fd4.
ts8072 sharing walloper/glove exits lost 52 to 73 words of length.
ts8079 trial 0 moves returnToIdle into PULLSHOT_ATTACH and gives
GRAPPLE_SHOOT the retail offset +3030, but tv8080/82 show every call
from ScaleAnim +3070 through +3b38 one word late. The trial fits yet
loses 448 matches. Keep active8067. Next inspect why the displacement
vanishes after +3b38 before revisiting the pullshot label.

## December 27 - DoBehavior rail and position loads active8067

bs8051..8058 carrying railZ and the switch frame across motion shifted
later calls. bs8063 probe 32 reads closestPoint and pos before target.
bv8066 verified the changes stay within +1abc..1aec, both loads precede
their uses, 222 identical calls and 154/154 dispatch targets. live8067
reproduced trial8065 with 3719/4501 words and 15452 bytes matching,
688-byte frame. Strict NONMATCH 10980 code and 31 table bytes. All
399 compiled, 18 tables checked, zero size changes. No gameplay test.

## December 27 - DoBehavior grind interpolation active8049

bs8044/45 separated the previous height extraction and removed the
redundant position copy. bs8046 using vecFromBitsFree dropped two
instructions and shifted subsequent code, so keep the pinned qmtc2
transfers. bv8048 verified the vf6 and vf3 factors are consumed before
reuse, next minus previous height, unchanged 222 call sites and 154
dispatch targets and identical surrounding loaded bytes. live8049
reproduced trial8047, 3716/4501 words, 15451 matching bytes, 688-byte
frame. Strict NONMATCH 10981 code bytes plus 31 table bytes. All 399
compiled, no size changes, 18 tables checked. No gameplay test.

## December 27 - Resurrection spot active8034

sp8023 GCC dumps show reload creates insn 5292 for the high half
feeding insn 148. sp8028 unpinning zeroZ gives retail a2 at +19c
but also a2 instead of t0 at +c28. sp8031 float bindings for both
operands of the Y high half also changed the spill order without
improving the total. Removing the z result pin was neutral. link8033
and live8034 verified identical load segments to active7997 and all
16 calls, 3972 bytes. Strict check still NONMATCH, 11006 code and
31 table bytes, 18 tables, no size changes or retained assembly.

## December 27 - Resurrection spot register allocation

sv8015 confirmed 28 differing words in active7997. sp8016 changing
the float transfers around +918, sp8018/8020/8021 varying the player
array reference and fallback loop registers, and sp8022 varying the
ranking settings lifetime at +638 never beat 28. Direct g_Hero[0]
in sp8018 probe 0 grew to 995 words, two over the slot. Keep the
993-word source. For further work inspect GCC reload dumps for the
shared high half before trying more local aliases.

## December 27 - ResetHero collision address tests

rh7998..8005 and rh8008/8011/8013 left active7997 ahead or tied.
Binding the spawn row1 zero to t2 fixes the pextlw operands but
shifts the prologue and spills. Passing the hit pointer into both
partner calls also loses alignment. Keep the original field accesses.
audit8014 rechecked report7997, 394/399 meet 98%. No production
changes from these tests.

## December 27 - ResetHero spawn ray active7997

rh7981..7987 moving the first ray into resetScratch or swapping slots
did not improve alignment. rh7989/7991 split the first ray after
qRsqrt. rh7994 removed the unused argument and axis pin. rv7996 checked
the five moved pointer spills and reloads, Q use before the second
ray and 27 unchanged calls. Loaded bytes outside ResetHero unchanged.
live7997 reproduced trial7995, 755/1026 words, 4104 bytes, 432-byte
frame. Strict NONMATCH 11006 code and 31 table bytes, 399 compiled,
zero retained, 18 tables checked, no size changes. No gameplay test.

## December 27 - ResetHero placement and snapshots

Keep active7958. rv7962 identifies the +5f4 retail delay slot as
MobyInstances (gp - 17803). rh7963/66 passing that pointer into
resetPartnerPosition moved the load but shifted the override path and
lost matches. rh7967 yaw variants also lost. rh7969 inputMoby unpin
tied on words but changed spill slots and lost a byte. rh7972/73/76
countdown and pointer variants disturbed the prologue. rh7978/79
SpecialIdles ordering and rh7980 camera scheduling did not improve the
751 masked words. No production changes or new link in this pass.

## December 27 - ResetHero final ray active7958

rh7944 inlining the second ray pattern into the first changed the frame
and shifted code. rh7954 vecCopy lost the two gains from rh7953.
rh7955 used one retail vmove and removed axis and length pins. rv7957
checked the nine changes at +b00..b2c. vf3 is consumed before the
unit reload, and the length store executes in the branch delay slot.
All 27 calls and loaded bytes outside ResetHero unchanged. live7958
reproduced trial7956, 748/1026 words, 4104 bytes, 432-byte frame.
Strict NONMATCH 11034 code and 31 table bytes, 399 compiled, zero
retained, 18 tables checked, no size changes. No gameplay test.

## December 27 - Transitions death dispatch tests

Keep active7929. tv7931/32 verified the five death entries still start
one word late at +fe0. The +fdc delay slot sets a2 to 1. ts7934
special flag changes tied at best. tv7935 showed the ternary adds a
branch. ts7937 tested all 32 subsets of the five later WALK exits.
Only the current selection kept the best score. ts7938 walk conditions
and ts7940/41 camera distance stores and threshold pins did not help.
No production changes. The earlier +dec and +8ec taunt offsets also
depend on sharing the init argument in the virtual call tail.

## December 27 - Transitions ledge traversal active7929

tv7913 mapped the remaining 31 dispatch differences to 21 destinations.
ts7917 duplicating returnToIdle grew the function. ts7919 slope and
ledge variants did not improve alignment. ts7925 trial(1) ordered the
y transfer without a pin. tv7928 verified only five reordered instructions
at +453c..454c, all 393 calls and the table unchanged. active7929
reproduced trial7927, 4475/6611 words, 19242 matching bytes, 123/154
exact dispatch addresses. Strict NONMATCH 11043 code and 31 table bytes,
399 compiled, zero retained, 18 tables checked, no size changes.
No gameplay test.

## December 27 - DoBehavior rail centering active7912

bs7905 #13 computes the centering correction in the caller and stores
the squared length after both scale paths. bs7909 moving it into the
old helper lost matches. Removed that unused helper in trial7910.
bv7911 verified identical loaded segments to trial7908 and changes
confined to +2110..218f versus active7901. vf1 survives both paths
to the store at +2168. live7912 reproduced trial7910, 3709/4501 words,
15426 matching bytes, 688-byte frame, 222 unchanged calls, 154/154
dispatch targets. Strict NONMATCH 11054 code and 31 table bytes, 399
compiled, zero retained, 18 tables checked, no size changes. No gameplay test.

## December 27 - DoBehavior grind correction active7901

bs7888..7894 unit reuse added a spill at +1780 and shifted seven
calls. bs7897 #1 kept the correction local, with center in vf4 and
scaled in vf3. bv7899/7900 checked the +1a40 load, both scale paths,
and the vf2 reuse at +2134 after vmaddz. live7901 reproduced trial7898
with 3702/4501 words and 15396 matching bytes, 688-byte frame, 222
unchanged calls and 154/154 dispatch targets. Strict NONMATCH 11084
code and 31 table bytes, 399 compiled, zero retained, 18 tables checked,
no size changes. No gameplay test.

## December 27 - DoBehavior grind switch active7886

bs7872..7878 changing the motion overload and keeping the incremented
frame live shifted later calls. bs7880/83 sharing the 48-frame duration
in f2 restored both divisions. bv7885 checked the seven changed words,
all in +1a54..1a84. live7886 reproduced trial7884, 3694/4501 words,
15382 matching bytes. All 222 calls unchanged, 154/154 dispatch targets,
688-byte frame. Strict NONMATCH 11098 code and 31 table bytes, 399
compiled, zero retained, 18 tables checked, no size changes. No gameplay test.

## December 27 - DoBehavior bounce active7869

bs7862 moved the bounce squared-length store past the scale branch.
bs7865 probe(6) retains the store in C++ and removes the direction pin.
bv7868 checked both paths preserve vf1 through the store at +3d30.
Only eight instructions changed, six more now match. All 222 calls,
154 dispatch entries and loaded bytes outside DoBehavior unchanged.
live7869 reproduced trial7867, 3692/4501 words, 15379 matching bytes,
688-byte frame. Strict NONMATCH 11101 code and 31 table bytes, 399
compiled, zero retained, 18 tables checked, no size changes. bs7870
found no similar gain for pull or step stores. No gameplay test.

## December 27 - DoBehavior combined pass active7857

bs7852 combines grind bs88024 (.data extern on GrindPathCnt in this
translation unit for the retail lui/lw), grind attack bs88108, grapple
bs88218 and ledge bs7846. bs7856 removing the byte offset pin or
switching to array indexing lost matches. bs7837 bounce +3ce8 fixed
the vector registers but was one word over from the branch delay slot.
Do not promote that variant. bv7854/55 checked all 222 call targets
in order, one FastArcTan moved from +1860 to retail +1864. 154/154
dispatch targets exact, loaded image outside DoBehavior unchanged.
live7857 reproduced trial7853, 3686/4501 words, 15358 matching bytes,
688-byte frame. Strict NONMATCH 11122 code and 31 table bytes, 399
compiled, zero retained, 18 tables checked, no size changes. No gameplay test.

## December 27 - DoBehavior retail frame active7827

bs7809 #56 used vecStore for the existing pull, step and bounce length
stores. The three separate locals restored the 688-byte frame without
the extra instructions from bs7434. bv7812 checked moved spills, saved
animation at sp+500 and matching restores. active7813 gained 28 words.
bs7819 #9 moved drown work outside the inner block and reused the
charge sphere center for impact after CollMobysSphere_Fix reads it.
The reference variant overflowed. Keep collisionVector. bv7825 checked
all changed offsets. At +227c s0 holds the same pointer for both calls.
active7827 reproduced trial7824, gaining 10 more words. 3651/4501,
15215 matching bytes, 222 calls unchanged, 154/154 dispatch targets,
loaded image unchanged outside DoBehavior. Strict NONMATCH 11265 code
and 31 table bytes, 399 compiled, zero retained, 18 tables checked, no
size changes. No gameplay test.

## December 27 - RelativeZAngle active7807

ap7792..7805 tested scalar pins, arithmetic ordering, prologue zero
transfers and paired moves at +294 and +568. No improvement over 44.
ap7806 showed both y temporaries can go directly into pextlw, but
removing the x2 pin costs six words. live7807 verified identical loaded
segments to active7790 after removing y1 and y2. Same strict report.

## December 27 - RelativeZAngle active7790

sp7776, sp7779 and sp7782 tested alternate g_Hero indexing and shared
controller pointers at entry and near first use. None beat 28 words.
ap7785 and ap7787 removed the z0 and y2 pins. av7789 confirmed only
two producer/consumer register pairs changed (+dc/+104 and +17c/+188).
trial7788 preserved calls, the 1664-byte slot and all loaded bytes outside
RelativeZAngle. live7790 reproduced it at 372/416 matching words.
Strict NONMATCH 11299 code and 31 table bytes across 18 tables checked,
399 compiled, zero retained, no size changes. No gameplay test.

## December 27 - Transitions register cleanup active7760

tv7719..7721 confirmed +5558..5b60 matches. ts7724 flip jump,
ts7727..30 landing distance and ts7734..49 GET_HIT sharing failed
to improve the score. Retain the threshold load after RelativeZComponent.
ts7751 volatile cast removals lost matches. ts7752..57 found eight
unneeded register pins. Keep connected pinned (tv7756 +c4/+c8).
tv7759 confirmed all loaded segments of trial7758 equal active7685.
active7760 reproduced that trial, 4474/6611 words, 393 calls, 123/154
exact dispatch entries. Strict NONMATCH 11300 code and 31 table bytes,
399 compiled, zero retained, 18 tables, no size changes. No gameplay test.

## December 27 - jump bounce and wind loop

Keep active7685. tv7686 maps 14 vmaddz.x sites. ts7690 #45
restored the wind loop size but lost six words. tv7692 showed the
compiler still hoists pi/2 into f22. ts7696..7718 tried pairing
actual and behavior lengths like CHARGE. tv7712 confirmed alt(51)
in ts7710 matches +5478..549c then hits the same second assembler
nop as CHARGE. ts7715 test(3) restores size but loses four words.
tv7716 shows the first vector starts two words early at +53f8.
ts7717 sharing GRIND introduces drift back in WALK. Avoid that
route. Next inspect the post-bounce double jump calculation after
+5558 independently. No production changes.

## December 27 - charge camera reset active7685

ts7679/81 and lt7683 moved the camera vector setup into
transitionResetFps. The squared vector is also the destination for
the accumulated length. vecSquare and accAddZSelf variants lost
the register allocation. tv7684 confirmed exactly five changed
words at +2668..267c, all now retail. All 393 call sites and all
154 table entries unchanged, outside loaded bytes identical. live7685
reproduced 4474/6611 words, 19231 matching bytes, 26444 slot.
Strict NONMATCH 11300 code and 31 table bytes, 399 compiled, zero
retained, 18 tables and no size changes. No gameplay test. ts7672
direct IDLE_TO_POS calls did not improve the dispatch offsets.

## December 27 - Transitions walking slope active7668

ts7663 #12 shares the SLOPESLIDE call with IDLE, tests previousType
before shallow water and directly requests FALL after CheckFloorOkAhead.
tv7666 verified the taken branch at +1f34 loads the vtable then
enters +758 with a1 set to 120 before +6628. tv7667 checked all
393 call targets in order (floor check moved +1f94 to +1f88), all
154 dispatch entries unchanged, and identical loaded bytes outside
Transitions. Only +1efc..1fa8 changed. active7668 reproduced trial7665,
4469/6611 words, 19215 bytes matching, 26444 slot, frame 592. Strict
NONMATCH 11316 code and 31 table bytes, 399 compiled, 0 retained,
18 tables, no size changes. No gameplay test. tv7644 found 88 retail
branches to +6680 versus 68 compiled to +6628 before this change.

## December 27 - DoBehavior compiler constraints active7641

bs7624 #127 removed seven volatile casts, trial7626 identical to
active7613. bs7630..39 tested compiler allocation without hard pins.
Removed 34 pins in trial7640, both loaded segments identical to
active7628. Avoid bs7633 #14 despite one extra byte because +2238
reads s6 instead of zero. live7641 reproduced 18004 bytes, 222 calls,
154 exact targets, 3613/4501 words. Strict NONMATCH 11336 code and
31 table bytes, 399 compiled, 0 retained, no size changes, 18 tables.
No gameplay test. bv7615 maps vector stack slots. Separating swim
and pull storage grew the frame to 656 but lost four words. Impact
is currently sp+176 vs retail +432. bs7621 changing its type and
loads did not recover that spill. Regenerate probes from live source
as pin indices and volatile cast positions have changed.

## December 27 - ResetHero shared trig scratch active7613

rv7597..7601 found no reads of sp+48 after retail zero-axis stores.
The trig stores at sp+32/36 precede the length stores at sp+32.
rh7607 trial 1 shares this storage for the second downward ray.
rv7612 verified only +8bc changed to sqc2 vf1,32(sp), all 27 calls
and other loaded bytes unchanged. active7613 reproduced trial7611,
746/1026 words, 4104 bytes. Strict NONMATCH 11336 code, 31 table
bytes, 399 compiled, zero retained, no size changes, 18 tables.
No gameplay test. Sharing both lengths would leave upLengthSq
unused. rh7608 shrinking scratch changed the frame to 416. rh7609
modeling the zero store did not improve the overall score. rh7600/04
final up reloads shift the last rotation or exceed the slot.

## December 27 - ResetHero ray layout trials

rh7583 #33 restores firstUp at sp+96 and secondPos at sp+144,
but linked trial lr7588 measured 4096 instead of 4104. rv7589 and
rv7590 show two key differences. Retail reloads one at sp+288
and writes the zero vector at both sp+96 and sp+48 on the first
up normalization failure. The trial reloads at sp+272 and only
writes sp+96 there. Investigate the lifetime of the length output
before changing those stores. rh7585 and rh7591/92 restored size
in some cases but peaked at 721 vs 748 masked. rh7593 regrouping
and rh7595 camera field ordering tied at best. restore7596 rebuilt
the unmodified production Hero.cpp and verified the loaded segments
against active7582. No source promotion.

## December 27 - ResetHero partner positions active7582

rh7579 #1 moved both partner position vectors into resetScratch_t
and passes them by reference. The second position is now at sp+144.
rv7581 checked all 27 calls and all loaded bytes outside ResetHero
against active7554. Only stack offsets changed, including paired
spill/reloads. active7582 reproduced trial7580, 4104 bytes, 432 frame,
745/1026 words (five gained). Strict NONMATCH 11337 code and 31 table
bytes, 18 tables, 399 compiled, zero retained and no size changes.
No gameplay test. Next try keeping secondPos at +144 while moving
secondUp/Top/Bot to +160/+176/+192. rh7575 grouping both sets lost
alignment. ab7565 early yPair ordering improved two local words in
RelativeZAngle but increased total differences from 45 to 74.

## December 27 - RelativeZAngle scheduling

av7563 compares +bc..108 against active7554. The first divergence
is the negation before the z load, freeing f0 early for cy*sx.
Retail keeps f0 live until +ec, so cy*sx uses f1 after the angle
transfer. ab7559 and ab7564 varied those pins, transfer ordering
and both product positions without beating 45. ab7556 tested
explicit y0 and low1 registers. ab7558 varied volatile trig stores
and the two final products. ab7561 early zero choices can improve
the byte count to 155 but lose one word. No source promotion.
Next inspect the scheduler dependencies before +bc (yPair and
input transfers) rather than moving products after the load.

## December 27 - spawn transfer ordering active7554

sp7549 varied settings, base and cursor lifetimes without improving
+638. sp7552 index 242 removes volatile ordering from az and abx
using FLOAT_BITS_REG. link7553 matched active7511 across all loaded
segments and 16 calls. live7554 rebuilt the edited source identically,
3972 bytes, 28 words off. Strict NONMATCH, 399 compiled, zero retained,
18 tables, no size changes, 11342 code and 31 table bytes different.
No gameplay test. Further scheduling work can now move both transfers.

## December 27 - shared exits and surf dispatch

GB_GetResurrectionSpot sv7544 confirms retail +cd4 is bgez, not
bgezl. Its delay slot lw v1,0(a0) at +cd8 runs even on exit, reading
past g_Hero[10] (last valid index 9). Current integer cursor memcpy
duplicates the read. This is a portability risk outside the PS2 image.
sp7542 guarding the load grew to 996 words vs 993, sp7543 loading at
loop top shrank to 992 and shifted the remainder. sp7546 moving
vecOne among the trig products never beat 28 differences. Next try
changing the live ranges around +638 rather than the fallback loop.

Keep active7511. ts7526 trial 23 inlined the glove jump and recovered
the final block, but shared virtual calls changed across Transitions.
It produced 6557 of 6611 words and 394 calls versus 393 in active7511.
tv7531 and tv7536 show the player loop ends one word early. ts7537
tested a countdown and the GET_HIT_SURF condition together. No equal-size
variant beat 4466 masked words. Named condition sweeps sp7533, ab7534
and rh7535 also gave no improvement for GB_GetResurrectionSpot,
RelativeZAngle or ResetHero. No production code changed in these tests.

## December 27 - Transitions death dispatch investigation

tv7512 identified 31 mismatched entries. Five death states share
+fdc (current +fe0), WAIT_FOR_RESURRECT starts +1084 (current +1088).
tv7522 shows the death calls already align after a one-word shift.
The preceding WALK exit branches to +6628 with a2=1 in the delay slot,
whereas retail branches to +6680 with a1=2 there. ts7517 changing
localPlayer and gameType changed sizes by even words only. ts7520
walk camera variants had the same issue. ts7523 moving beginWalk
to IDLE saved four words globally but to7524 shows the same +fe0
entry when balanced by a separate taunt call. Keep active7511.

## December 27 - walking transitions active7511

ts7504 pair 106/109 and ts7506 name the look-mode and fall tests
for WALK, ICE_WALK and WADE. tv7508 checked the short-circuit tests
and unchanged dispatch table and call sequence. CheckFloorOkAhead
moved from +1f98 to +1f94 (retail +1f8c). No changes outside
+1efc..1fa0. ts7510 local fall calls did not improve it. live7511
reproduced trial7507. 4465/6611 words and 19195/26444 bytes, 393
calls, 123/154 exact dispatch entries. Strict NONMATCH 11342 code and
31 table bytes. No gameplay test.

## December 27 - DoBehavior magic teleport active7501

bs7486 #13 and bs7496 #27 use a named effect test and separate XY
and depth clamps. bv7498 checked the stores, preserved 222 calls,
154 retail targets and all other loaded bytes outside the slot.
check7500 compared the existing >=36 cutoff to (frames-40)/20 >=
-0.2f across all 65536 signed halfwords in host binary32. Direct
ratio tests bs7491/99 exceeded the slot. live7501 reproduced 3613
of 4501 words and 15181/18004 bytes. Strict NONMATCH 11349 code
and 31 table bytes. No gameplay test. ts7488 found no further
word gains from isolated boolean conditions in Transitions.

## December 27 - Transitions surf recovery active7481

ts7475 #28 isolated the GET_HIT_SURF recovery comparison. ts7478
names the bool recovered. tv7480 checked the threshold (>50), state
54 and exit path at +18c0..18cc, 393 unchanged calls, unchanged
dispatch table and all other loaded bytes. live7481 reproduced
trial7479. 4463/6611 words, 19188/26444 bytes, 123/154 exact dispatch
entries. Strict NONMATCH 11353 code and 31 table bytes. No gameplay
test. ts7477 pairing opposite size changes, ts7482 inverted branches,
ts7483/84 actor and vtable pins did not improve the score.

## December 27 - spawn rotation active7472

sp7469/70 found cbz and zeroZ can feed wordsMergeLow as floats
without two FLOAT_BITS_ORDERED calls. link7471 verified all loaded
segments identical to active7456, 16 calls and retail dispatch table.
live7472 reproduced 3972 bytes, 28 differing words. Strict NONMATCH
11357 code and 31 table bytes. sp7461 team base pins and sp7464
ranking cursors could not change the high address reloads at +19c
or +638 to retail. sp7467 did not fix the +918 order. No gameplay test.

## December 27 - DoBehavior grapple target active7456

bs7452 uses BEHAVIOR_SIN_COS and passes the scaled sine and cosine
directly to pextlw. bv7454 checked a0 holds the target until the
position load, a1 feeds both sine and cosine, and the register packing
is unchanged. Only +33d0..3420 changed. live7456 verified 3608/4501
words, 15177/18004 bytes, all 222 calls unchanged, 154 retail targets.
Strict NONMATCH 11357 code and 31 table bytes. No gameplay test.
bs7441 reached 672 frame bytes with extra base store/load (bo7443).
bs7445 hoisting the zero vector across calls added 2-5 instructions.
Retain 640 frame. bs7455 additional float pins did not help.

## December 27 - DoBehavior ledge vector active7435

bs7428 #16 separated stepUnit from ones. bv7432 checked every changed
stack access. Saved animation moved to sp+452 at both +50 and +4608.
Frame 640 vs retail 688, unchanged 18004 bytes, identical 222 calls
and 154 retail dispatch entries. live7435 reproduced trial7431 with
3607/4501 words, 15176 matching bytes. Strict NONMATCH 11358 code
and 31 table bytes. No gameplay test. bs7426/30 local length stores
lost matches. bs7434 outer length vectors reached 688 but exceeded
the slot. bv7423 shows retail unit vector spills at +512 across states.

## December 27 - paired vector operations active7415

bs7409 found two gains in 437 nearby helper pairs. bs7412 combined
the grind rise and collision probe changes. bv7414 verified the same
instructions reordered at +1ac8 and +22ac, 222 identical calls and
154 retail dispatch entries. live7415 reproduced 3606/4501 words,
15173/18004 bytes, 895 words off. Strict NONMATCH 11361 code and
31 table bytes, no size changes. ts7416/rh7417/ab7418/sp7419 found
no word gains in the other four functions. No gameplay test.

## December 27 - vector helper scheduling active7407

* bs7393/94 combined five independent changes. bv7396 verified the
  changed instructions, unchanged calls and all 154 retail targets.
  active7397 DoBehavior 3604/4501 words, 15161/18004 bytes.
* ts7399 #38 used vecFromFloatFree for the grind landing delta.
  tv7401 checked the four changed instructions and identical calls
  and table. active7402 Transitions 4462/6611, 123/154 table entries.
* rh7404 #23 used vecSquareFree in resetFinalRay. lr7405 checked all
  27 calls, only +b00..b08 changed. active7407 ResetHero 740/1026.
* sp7403 and ab7408 found no single helper gains. Strict NONMATCH
  11373 code and 31 table bytes. 399 compiled, zero retained, no
  size changes, 18 tables. No gameplay test.

## December 27 - DoBehavior active7391

bs7388 #35 uses vecBitsFree for three validity checks. bv7390 verified
only sqc2/qmfc2 pairs changed order at +2a0, +2c5c and +3d00. All 222
calls unchanged and 154 dispatch entries match retail. live7391
reproduced trial7389, 3594/4501 words and 15107/18004 bytes, 907
words off. Strict NONMATCH 11436 code and 31 table bytes, 399 compiled,
zero retained and no size changes. No gameplay test. bs7382/83/84
grind closest point snapshots and motion expansion lost alignment.

## December 27 - RelativeZAngle active7378

ab7375/76 found the third rotation can pass z0f to pextlw directly
through a1 without FLOAT_BITS_ORDERED. la7377 and live7378 verified
identical loaded segments to active7365. The same substitution in
rotation two costs two words. ab7368/70/71/73/74 tested rotation
input transfers, cy and yy lifetimes and first-row packing without
improving 45. Strict NONMATCH unchanged. No gameplay test.

## December 27 - RelativeZAngle active7365

ab7359 #14 passed x1, x2 and y2 to the retail pextlw instructions
as floats in t4, t4 and v1. ab7362 #2 ordered the first row store
like the other rows. av7361/64 checked t4 is read before reuse and
the xyz accumulator sequence is intact. la7363 checked three retail
calls, 1664 bytes, and unchanged loaded bytes outside this slot.
live7365 reproduced trial7363. Now 371/416 (89.18%), 45 words off.
Strict NONMATCH 11445 code and 31 table bytes, 399 compiled, no
retained assembly or slot size changes. No gameplay test. ab7366
explicit y0 variants did not improve the score.

## December 27 - RelativeZAngle active7358

ab7355 #2 recovered another word by passing y1 in v0 to pextlw.
av7357 confirms the previous v0 value is consumed before reuse.
la7356 and live7358 verified 1664 bytes, three retail calls and
unchanged loaded segments outside this function. 364/416 (87.50%),
52 words off. Strict NONMATCH 11474 code and 31 table bytes, no size
changes. y0 and y2 variants failed to improve. No gameplay test.

## December 27 - RelativeZAngle active7354

ab7351 #2 uses the same float-to-MMI packing pattern as z2 for z1
and keeps high0 in a2. av7353 checked the t0 value is consumed before
reuse. la7352 verified three call sites, 1664 bytes and no other loaded
changes. live7354 reproduced trial7352. Now 363/416 words, 53 off
instead of 55. Strict NONMATCH 11477 code and 31 table bytes, 399
compiled, zero retained, no size changes, 18 tables. No gameplay test.
ab7346/47 explicit FLOAT_BITS_REG for z1 was worse. Next investigate
packing y0 from cy directly with the same MMI pattern.

## December 27 - ResetHero ray stack map

rv7339 and rv7340 establish retail first partner position +80,
up/top/bottom +96/+112/+128, second partner +144, up/top/bottom
+160/+176/+192 and final up/top/bottom +208/+224/+240. The second
CollLine_Fix uses a0=s5 and a1=s4, opposite the first pair. Current
code shares the call, using s4/s5 for both. rh7331 expanding the
first ray reduced the frame to 416. rh7332/34/35 references, pointer
lifetimes and grouping did not help. rh7341 separate calls added four
words. rh7342 #37 (trial 36) recovers the correct size and all three
rotation offsets using explicit up and square references, but scores
740 vs 742 masked. rh7344 vector pin and load changes tied 740.
No source change. Check emitted call sharing before adopting any split.

## December 27 - ResetHero local scheduling checks

rv7316/17/24 compare active7282. rh7319/20 pointer and register
variants for the first ID loop, rh7321 idle field qualifiers, rh7323
FPS distance transfers, rh7325 final ray and rh7326 shadow/filter
setup did not beat 742 masked words (739 linked). rh7322 hit a GCC
constraint error in a temporary variant. rv7327 confirms the desired
store at +e78 is special_target_func, but swapping its source order
with cam_slot in rh7328 lost at least nine words. Keep the current
order. Next focus on shared stack allocation across the three rays,
especially base pointers spilled before the virtual call at entry.

## December 27 - Transitions shared virtual call tail

ts7308 angle constants did not improve words. tv7309/7313 identify
why the second and third taunts drift. Retail branches to +6680
which sets a2 to 1. Current code branches to +6628 after setting a2
at each caller. ts7311/12 local state and label changes failed to
recover words. ts7314 putting the jump call in GLOVE_ATTACK instead
of using attackJump changes global tail merging and removes 48 to 52
words. tv7315 shows widespread offsets. Keep the existing label while
testing other sections. No production change.

## December 27 - Transitions stuck recovery loop

tv7301/04 localized the offset drift. JumpOrSnapJumpCheck is two words
late, srand aligned, MB_randRot three early, CollLine_Fix two early and
Death aligned. Retail keeps separate zero vectors at sp+400 and sp+416
and one at sp+448. ts7303 tested angle, axis, direction and probe pins.
ts7305/06 moving the quaternion zero outside the loop grew the frame
to 608. ts7307 sharing rotation and direction restored 592 but lost
21 masked matches. No variants promoted. Investigate the hoisted angle
constants in f20/f21 before changing vector lifetimes again.

## December 27 - spawn register audit

sp7292 isolated an unnecessary $5 pin on the mine loop index k.
link7297 verified plain s32 k produces identical loaded segments to
active7282, including all 16 calls. audit7299 confirmed 399 compiled,
zero retained, no size changes, 11481 code and 31 table bytes different.
GB_GetResurrectionSpot remains 28/993 words off. sp7295 tested 256
combinations of scoped team/base loads at homeBaseIndex and homeNodeIndex.
Best was 32 differences. Leave those comparisons alone and investigate
the shared controller address reloads instead.

## December 27 - controller passes D29 (active7282)

GB_UpdateGameController now 1031/1048 (98.38%), 17 differing words,
4192 bytes. Stop tuning it. gd7263/64 showed which state constants
were hoisted. gc7279 isolated the team sentinel as another competing
constant. gc7280 uses scoped v0 comparisons and leaves DROPPED to
the compiler. No new assembly instructions. lg7281 checked all 44
call sites, retail dispatch, unchanged outside loads and exact code
from +0xd70 to the end. live7282 reproduced trial7281 from source.

audit7284: 394/399 pass (388 exact), zero retained, no size changes,
18 tables. Strict NONMATCH 11481 code bytes plus 31 table bytes.
Words still needed for 98% are GB_GetResurrectionSpot 9,
RelativeZAngle 47, ResetHero 267, DoBehavior 820, Transitions 2018.
No gameplay run. Keep Claude's game root and config edits separate.

## December 27 - scoring register allocation (active7258)

gd7246..50 showed the same options pseudo 946 feeds the scoring and
elimination checks. gc7253 reserved t1 for the empty client sentinel
on the individual branch and t2 for team kills. The allocator now
keeps options in t3 and team IDs in t1. gc7256 index 2 also computes
the comparison in v0. lg7257 verified all 44 calls at the same offsets,
the retail dispatch table and unchanged outside loads. live7258
reproduced trial7257. GB_UpdateGameController now 1024/1048 (97.71%),
4192 bytes, 24 words off, four away from D29. gc7259..62 settings
pointer, initialization order and stats aliases tied at best.
Next inspect s8 allocation via the elimination loop RTL. Never pin
the local dropped constant to s8 across other sections (gc7242).
Strict NONMATCH 11494 code bytes and 31 table bytes. 399 compiled,
zero retained, no size changes, 393 pass. No gameplay run.

## December 27 - resurrection fallback and rotation

sv7228 checked active7206 against retail. GB_GetResurrectionSpot
still differs at 28/993 words, nine beyond D29. sp7232/33 varied
controller, Cuboids and g_Hero declarations together. Direct g_Hero[0]
with a separate cursor added a copy and a nop in the fallback.
rd7238 traced +0x918/+0x91c to GCC: multiply 2512 precedes vmaxw 2530
in both sched and sched2 in the baseline dump. sp7235 and sp7239
varied the ay product, adjacent multiply pins and vecOne placement.
None of the 1024 rotation variants got this pair in retail order.
No source change or new linked result.

## December 27 - walk and skid branch audit

Keep active7206. ts7210/12/16 tried MAGNE_ATTACK frame decisions
and SKID idle sharing. The best tied on words. tv7214 confirms
TELEPORT_IN matches through +0x2ca8. ts7220/24/26 checked WALK
bounce and WALK_TO_POS distance. asm7225.s lines 13418..13430
contain vmaddz.x, sqc2, vsqrt without explicit nops. The assembler
inserts two nops before vsqrt while retail has one at +0x25cc.
Moving qmfc2/mtc1 between the multiply and store still leaves two
nops (tv7227). The extra word cancels after CheckWall where the
current bool test lacks the retail andi. No candidate promoted.

## December 27 - saved state offsets (active7206)

ts7197 index 3 uses an s128 zero axis and reloads the direction
for qWaitScale3. The saved moby, state type, substate and animation
now use retail sp+372/376/380/384. tv7199 checked the zero branch,
normalization, restores, call sites and dispatch. live7200 reproduced
trial7198 (+13 words). ts7201 uses vecOneFree and vecZero3Free.
tv7204 localized the change to +0x4b8c..4bcc. live7206 reproduced
trial7203 (+1). The one and zero vectors spill at sp+400/416.
ts7205 moving the quaternion zero outside the loop overflowed by
one word with a 608-byte frame. Keep the 592-byte frame.

Transitions 4461/6611 words, 19182 matching bytes, exact size.
Strict NONMATCH 11503 code bytes plus 31 table bytes, no size
changes, 18 tables, 399 compiled, zero retained, 393 pass.
No gameplay run.

## December 27 - attack exits and rotation (active7191)

ts7182 index 4 stores the actual Walloper and Glove decisions in bool
locals. This restored the shared exit at +0x66d4 and recovered 113
linked words. Rejected ts7179 for duplicating a Pad_MappedPad site.
tv7184/85 checked the earlier branch destinations, the two dispatch
target moves (+0x66bc to +0x66d4 and +0x6638 to +0x6640), and all
393 call targets in order. live7186 reproduced trial7183.

ts7187 index 17 keeps the rotation scale in s2, uses a local zero
axis and reuses the direction load. Another 27 linked words recovered.
tv7189/90 verified unchanged call sites and dispatch, scale transfer,
saved state and restores. live7191 reproduced trial7188. Transitions
4447/6611 words, 19162 matching bytes, exact size 26444 and retail
592-byte frame with full s1/s2 saves. State locals still 16 bytes high
at sp+388..400. ts7192 scratch changes tied at best. Strict NONMATCH
11523 code bytes plus 31 table bytes. All 399 compiled, zero retained,
18 tables, no size changes, 393 pass. No gameplay run.

## December 27 - grind constants (active7170)

Promoted ts7166 index 9. Restored the network player guard and kept
the 48.f vector input, zero speed multiplier and 0.75f increment local
to the grind paths. No f23/f24 uses remain. GetPathPoint and
CheckGrindAtPos now both align at +0x3bc0/+0x3c5c. tv7168/69 checked
the angle, distance, saved state, call targets, unchanged dispatch and
outside loads. live7170 reproduced trial7167, 4307/6611 words (+28),
18929 bytes (+91), 26420 bytes of code, 576-byte frame. Strict NONMATCH
11756 code bytes plus 105 table bytes. 399 compiled, zero retained,
393 pass. No gameplay run.

The exit at +0x66bc needs to move six words later for 96 branch
encodings. There is now room for six words. ts7154 moved attackJump
to the glove case and recovered the retail tail but shortened earlier
shared exits throughout. ts7171 and ts7174 recovered full-width s2
saves using the rotation scale but peaked one word below active7170.

## December 27 - grind angle and probe (active7145)

Promoted ts7140 index 9. The grind angle stays in s1 through GetPathPoint.
Using vecLoadGprFree for the probe and direct hero->grind fields avoids
reloading a spilled grind reference. The saved position and closestPoint
pointers at sp+424/+428 reach NearestPointOnPath. tv7142..44 checked
the angle paths, loop, 393 call targets, dispatch and other loaded bytes.
live7145 reproduced trial7141 from source after renaming shared macros.
Transitions matches 4279/6611 words (+7), 18838 bytes (+42), 592-byte
frame and 26428 bytes of code (16 under slot). Strict NONMATCH 11847
code bytes and 105 table bytes across 18 tables. 399 compiled, zero
retained, 393 pass. No gameplay run. f23/f24 still hold grind constants.

## December 27 - Transitions frame and live registers

tv7120 traced every f23..f25 use outside the saves to the grind loop
(zero, 48.f and 0.75f). Retail saves s1 and s2 full-width for qmtc2
at +0x3bec (grind angle) and +0x4c84 (rotation scale). ts7122 trial 2
recovered mfc1 s1,f20 at +0x3b44 and the 592-byte frame, but still
saves f23/f24 and only half of s2. ts7126 trial 64 recovered alignment
from GadgetTransitions to +0x351c. tv7127 shows the next drift starts
one word late at +0x351c and two at +0x3894. Inspect those regions
before retrying the frame change. ts7128 and ts7129 did not improve
it. Keep the saved subState unpinned across calls.

Retail +0x6680 shares the glove jump call tail with grind and fall.
Moving Pad_MappedPad and the jump into the glove case changes code
generation throughout the function (ts7115/7116/7118). No source
promotion. active7088 remains the linked baseline.

## December 27 - stuck jump and bounce

Retail +0x4c90 does use qmfc2.i followed by qmtc2. Keep both in
transitionRotate. ts7099/7102/7105/7106 tested 416 variants. Pinning
0.3f and 0.75f in f21/f20 restored the in-loop angle constants but
shifted CollLine_Fix by three words versus active7088. Reusing vectors
restored the size but lost seven matches. ts7109/7112 tested 192
landing timer, bounce flag and magnitude store variants. A byte cast
alone did not recover the retail andi in the branch delay slots.
Next inspect the shared enterGrind / leaveGround exits before +0x5400.
No improvements over the 4274 masked-word baseline.

## December 27 - grind switch probe

Kept active7088. Four isolated batches (ts7091, ts7093, ts7094, ts7096)
tested 256 Transitions variants around GetPathPoint and CheckGrindAtPos.
The ledge sin/cos sequence alone peaked at 4273 masked object words
against 4274 for the baseline. Moving the angle bits outside the loop
changed the prologue (first call +0x6c to +0x68). In ts7093 trial 36
the angle spilled to sp+392 instead of staying in s1 for the retail
qmtc2 at +0x3bec. Check saved registers before revisiting this loop.
No candidate promoted or counted as a linked improvement.

## December 27 - traversal and fall camera

active7088 reproduced trial7086. Transitions 4272/6611 (+31 words),
18796 matching bytes (+103), size 26432, 576 frame. Strict NONMATCH
11889 code and 105 table bytes. Still 393/399 pass D29. No runtime test.

* active7069 reproduced trial7066 (ts7065). Traversal saves the probe
  before testing side and shares ledgeSinCos and addLedgeOffset with
  the probes. tv7067 verified only +0x44e8..456c changed and FastAddRots
  moved from +0x4500 to retail +0x44fc.
* ts7085 keeps enterDeath outside the initial state check and reuses
  it on landing. The fall camera stores now branch as in retail.
  tv7084/87 checked the health branch and both clamps. Changes confined
  to +0x4760..4830. PlayJumpLandSound moved from +0x47e4 to retail
  +0x47ec. Both builds preserved all 393 call targets, dispatch table
  and other loaded bytes. ts7073 sharing the two ledge jumps cuts two
  words where only one needs to go.

## December 27 - Transitions ledge probes

active7051 reproduced trial7050 and active7042. Right probe ts7033
and left probe ts7039 recovered 30 words and 109 bytes together.
Transitions 4241/6611, size 26432, 576 frame. tv7035 and tv7041
confirmed all 393 call sites and targets, dispatch table and loaded
bytes outside Transitions unchanged. Strict NONMATCH 11992 code and
105 table bytes. Still 393/399 pass D29. No gameplay test.

probeLedge combines both probes. vecSinCos dropped the v1 result pin
in ts7032. th7044 ordinary inline helper moved a1 ahead of vcallms.
th7049 removing the right point pointer shifted the tail. Keep the
pointer and the separate trigger for left vs right packing. ts7025
traversal probe changed alignment up to the next jump block.

## December 27 - DoBehavior vector transfers

active7011 reproduced trial7008. DoBehavior 3591/4501 (+31 words),
15098 matching bytes (+50), 18004 bytes. bv6986/6993/7001/7009
checked all 222 call words and positions, all 154 retail dispatch
targets and unchanged loaded bytes outside this function at each step.
The edits do not touch saved state registers or the animation spill.
Strict NONMATCH 12101 code and 105 table bytes, 393/399 pass D29.
No gameplay test.

* active6987 direct delta copy to a0 before FastArcTan +0x27a4..27b8.
* active6995 grind height +0x2178..2180. bs6991 native and helper
  copies lost a0, so bind the single qmfc2 directly.
* active7002 reused the swing sin/cos macro for swim, grind and bounce
  after bs6997 found vecSinCos dropped the result pin. Renamed macro
  BEHAVIOR_SIN_COS. Batch scans need the bs7007 prefix so the trailing
  undef is removed only in the multi-function test translation unit.
* active7011 corrected swim zero-store order, angle transfer and vf1
  load. bs7010 helper and direct load variants lost the schedule.
  bs7012/14/16 bounce vector and turn combinations did not improve.

## December 27 - ResetHero spherical center

active6957 reproduced trial6955 with redundant team and height pins
removed and no loaded byte changes. active6976 reproduced trial6966
(rh6965 #34). The sphere center load at +0xf28..f30 now matches.
The InitGadgetBox argument moves from +0xf3c to +0xf24 and executes
on both paths. Calls unchanged, size 4104. Net +1 matching word under
D29 (739/1026), but 3216 matching bytes instead of 3221. Strict
NONMATCH 12151 code and 105 table bytes, 393/399 pass. No runtime test.
rh6973 shows using v1 without preassigning owner puts the center lui
in the branch delay slot and shifts the entire tail. rh6944 forcing
the rotation row1 zero lane removes two instructions from the function.
rh6959/60 and rh6962..64 idle stores and camera order did not improve.

## December 27 - RelativeZAngle first rotation

active6929 reproduced trial6928. ab6926 simple(19) passes the bit
patterns of pz1 and cy directly to the existing word merges. Removed
four pins and two FLOAT_BITS_REG uses. Compared with active6919 only
+0xd4..1b8 changed, all three retail calls at original offsets, 1664
bytes. av6924 shows sy captured before f0 reuse and pz1 transferred
before loading cz. 361/416 (+1 word, +13 bytes). Strict NONMATCH
12146 code bytes, 105 table bytes, 393/399 pass D29. No runtime test.
ab6931 other individual bit casts and ab6933/35 Z input and second
rotation cy scheduling did not improve the score.

## December 27 - targeting fall check

active6919 reproduced trial6917 (ts6916 #1). LOOK/TARGETING now checks
ground directly, keeps the early glide timer test and calls the FALL
transition locally. tv6918 verified 15 changed words at +0x62d4..6328,
all 393 call targets and dispatch table preserved, other loaded bytes
identical. Transitions 4211/6611 (+3), 26432 bytes, 576 frame. Strict
NONMATCH 12159 code bytes and 105 table bytes. 393/399 pass D29.
No runtime test.

Reject ts6894 #41 despite score gain. The threshold in f1 is lost
across RelativeZComponent at +0x5f68. tv6911 shows duplicating the
glove attack jump changes shared transition calls starting at +0x194.
sp6876 unpinned all gets the correct high half but advances the cursor
in the null check delay slot. sp6880 pinning start and gc6882 explicit
loop exits did not improve the controllers.

## December 27 - spawn register cleanup

active6875 reproduced trial6874 after removing five redundant register
pins in GB_GetResurrectionSpot (three base data pointers, self and next).
Loaded bytes unchanged from active6867. Still 28/993 words different.
sp6872 removing the all cursor pin alone fixes the high address register
but changes the cursor and Cuboids registers.

## December 27 - spawn mine list base

active6867 reproduced trial6866. sp6864 #4 cleaned in sp6865
uses Paths + mineListOffset directly at all three reads and drops
the rows register pin. Only +0x3c8/3cc/3d0/400 changed, all four
now retail. All 16 calls and offsets and other loaded bytes unchanged.
GB_GetResurrectionSpot 965/993, 3972 bytes, nine words short of
D29. Strict NONMATCH 12168 code and 105 table bytes. 399 compiled,
zero retained, 393 pass D29. No runtime test.

rd6858 showed direct g_Hero access preserves the high half in t0
and full pointer in t2, but sp6859/60 lost surrounding loads.
rd6862 traces controller high pseudo 900 shared by GCSE, then
rematerialized at reload. Next try varying controller address use
across the switch arms while keeping the new Paths expressions.
For RTL dumps run -da in a private temp working directory as rtl6855.

## December 27 - spawn fallback address use

Keep active6823. sv6846/50 show retail shares t0 between the
controller high half and the g_Hero high half, retaining t2 as
the full cursor base. sp6847/49 cursor types and declaration
locations and sp6851 entry/index register choices did not recover
that split. sp6848 explicit byte offsets did not produce the a1
high half at +0xbb8. sv6852 confirms the final load at +0xcd8
is in the retail bgez delay slot even on exit. Only ten players
are scored. Avoid converting that final speculative read to a
typed dereference past the array. No production edits. Next
investigate how the compiler forms high halves before register
allocation rather than pinning the full pointer.

## December 27 - controller and spawn recheck

both6837 verified active6823 has 33/1048 controller and 32/993
spawn mismatches. Each needs 13 more matching words for D29.
gc6841 team and client bases declared inside the inner loop and
gc6842 kill initialization and counter variants tied at best.
sv6843 shows Paths still built with the full symbol then +1016.
sp6845 tested 1440 placements of ax, ay and vecOne/vecOneFree.
None emitted both words at +0x918/91c. No production edits.
Next inspect the controller data loads +0xbb8..c34 and the Hero
array base +0xc3c..c7c together, particularly the shifted index.

## December 27 - idle target and quicksand

Keep active6823. tv6829 confirms the teleport and arrival block
is one word early through +0x2908. Sharing WALK_TO_POS backwards
removes two words. ts6830 converting the skid flag to bool restores
the length but tv6831 shows the block then runs one word late.
ts6825/26/28/32/34 other exit and distance variants tied at best.
tv6835 shows the quicksand Z load filling the delay before sub.s.
ts6836 local height and flag variants tied or lost matches. No
production change. Next revisit the smaller controller and spawn
gaps using active6823 before further Transitions scheduling work.

## December 27 - shared walk target exit

active6823 reproduced trial6820 after label indentation cleanup.
ts6819 #4 shares the IDLE_TO_POS call and uses the native magnitude
store for spherical targets. tv6817/18 trace position into vf4 in
the death-height branch delay before dispatch in both builds.
tv6821 verifies the spherical speed branch goes to +0x283c and
only the flat path checks rotation. FastDiffRots moved from +0x2814
to +0x2810. All 393 call targets, dispatch and outside loads
unchanged. Transitions 4208/6611 (+5), 18575 bytes matching (+20),
26432 bytes. Strict NONMATCH 12182 code and 105 table bytes.
393 pass D29, no runtime test. ts6811 flip exits tied. Next inspect
the IDLE_TO_POS movement test +0x2890..2908.

## December 27 - resurrection local-player check

active6807 reproduced trial6805. ts6804 removes both register pins
and holds the local flag in a native EE integer, testing the low byte
both times. tv6806 verified one lbu, remote animation stop, game
type in a0 through +0x112c, and the three radar conditions. Only
17 words at +0x108c..10e8 changed. All 393 calls and offsets,
dispatch and other loaded bytes unchanged. Transitions 4203/6611
(+8), 18555 matching bytes (+20), 26432 bytes. Strict NONMATCH
12202 code and 105 table bytes. 399 compiled, zero retained,
393 pass D29. No gameplay test. ts6793/96/98 could not remove
the earlier walk exit init argument. Next inspect +0x5c2c..5cb4.

## December 27 - taunt exits

active6789 reproduced trial6787. ts6783 #23 cleaned up in ts6786
uses startTransitionTaunt for squat and point and shares only the
last state change for ASSRUB. tv6788 verified 0x20/10/40 select
149/150/151, timer 5 and local GUI_NoInput preserved. Only
+0xda0..e80 changed. All 393 call targets, table and outside
loads unchanged. Transitions 4195/6611 (+15), 18535 matching
bytes (+55), 26432 bytes in slot. Strict NONMATCH 12222 code and
105 table bytes. 399 compiled, zero retained, 393 pass D29. No
gameplay test. ts6781 jumpAllowed and ts6791 further shared taunt
exits lost matches. Next try the +0xfdc..109c death entry shift.

## December 27 - ramp velocity and grind attack

active6777 reproduced trial6774. rank6768 identified a two-word
shift at +0x37c8. ts6771 native zero pins collapsed. ts6773 #9
uses existing fastZeroOrdered twice for retail's two addiu zeros,
shares enterGrind and names offRail. tv6775/76 checked the Z bits,
the state 39 branch at +0x5378, both >=6 checks and the 8/70
timer stores. All 393 call targets unchanged, four positions moved,
three now exact, PadRingBitsOn at +0x3894 one late. Dispatch and
other loaded bytes unchanged. Transitions 4180/6611 (+32), 18480
bytes matching (+109), 26432 bytes. Strict NONMATCH 12277 code and
105 table bytes. 399 compiled, zero retained, 393 pass D29. No
runtime test. Next rank6768 ranges +0xfdc..109c and +0x8ec..a10.

## December 27 - skid and pullshot exits

Keep active6757. tv6758..60 show shared state calls add a word
at MAGNE_ATTACK then two more by +0x2dac. The final SKID idle
branch saves three, realigning CROUCH. ts6761 #2 sharing the
pullshot idle label removes two words instead of one. ts6763 #8
compensates with an airborne check but loses two matches. tv6764
shows SWING aligned except branches to finish. ts6765 thrust and
ts6767 pullshot variants tied at best. No source change. Next
look for larger shifts earlier in Transitions before +0x2a18.

## December 27 - grind contact vectors

active6757 reproduced trial6755. ts6754 #0 loads position in vf3
before pitch and yaw and uses retail vf1/vf5/vf6 for the basis.
tv6744/45 and tv6756 confirm vf3 spans the same two vcallms 0xc60
as retail. Only +0x33d8..3504 changed. All 393 call sites, dispatch
and outside loads unchanged. 18371 matching bytes (+11), still
4148/6611 whole words at 26432 bytes. Strict NONMATCH 12386
code and 105 table bytes. 393 pass D29. No gameplay test.
ts6748..53 moving localOffset or sharing f12 lost alignment or
tied. Next inspect the earlier jump-turn switch before +0x3318.

## December 27 - grind state entry

active6743 reproduced trial6738. tv6731 located the 424(sp)
spill at +0x3328. ts6733 direct field combinations did not improve
the match. ts6736 #1 uses mutually exclusive hit and attack checks
and unpins blocked. tv6739..42 verified changes confined to
+0x331c..34e8, t1 is the dispatch state, s0 remains zero for the
four pextlw reads before CollSphere_Fix. All 393 calls, table and
outside loads unchanged. Transitions 4148/6611 (+3), 18360 matching
bytes, 26432 bytes in slot. Strict NONMATCH 12397 code and 105
table bytes. 399 compiled, zero retained, 393 pass D29. No runtime
test. Next compare transitionXYZ packing against retail at +0x3434.

## December 27 - rail landing comparison

Keep active6717. ts6720/22 trig pair and distance variants tied
at best. tv6721 shows CheckGrindAtPos three words late but the
loop increment uses f23 instead of loading .75, restoring alignment
at +0x3ca0. tv6726 shows retail reads 1096(s3) directly for both
landing and fall. ts6724 #2 direct fall access drops four words
including two before GetJumpPeak. ts6727/29/30 direct landing
access with pinned locals and explicit behavior load lost at least
two matches. Next check the earlier grind.closestPoint address
used by NearestPointOnPath and how it spills to 424(sp). No
production changes in these trials.

## December 27 - grind probe advance

active6717 reproduced trial6714. ts6712 #11 cleaned up in ts6713
separates the movement scaled by 48.f from the position load.
tv6715/16 verified the five changed grind instructions at +0x3bd4
and three VU register substitutions at +0xf24, +0x4c10 and +0x4cb8.
All 393 call positions and targets, dispatch table and outside loads
unchanged. Transitions 4145/6611 (+2), 18357 matching bytes, 26432
bytes in slot. Strict NONMATCH 12400 code and 105 table bytes.
399 compiled, 0 retained, 393 pass D29. No runtime test.
ts6718 advance load and store alternatives tied. Next inspect the
trig pair extraction and spill at +0x3c04 through +0x3c48.

## December 27 - quaternion scale lifetime

tv6699/6700 identify the retail s2 quadword as 0x3fb504f3
at +0x4b94/4bc8 transferred to vf3 at +0x4c84. ts6701 #0
using vecFromBits((s128)0x3fb504f3) restores the 592-byte frame
but loses one masked word. ts6705 #1 also assigning direction.v
directly for wind ties on words and loses five bytes. Keep active6648.
ts6702 and ts6704..6710 register, radius and length alternatives
did not improve it. tv6703 shows retail keeps .3 and .75 in f21
and f20, loading half and pi/2 inside the loop. Next investigate
the grind loop 48.f constant in f24 independently of s2. No
production changes or runtime tests.

## December 27 - shared exit and grind register saves

Keep active6648. tv6691 shows retail shares the walloper state
call with the glove jump at +0x6684. ts6692 #2 splitting out
Pad_MappedPad before goto ordinaryJump gains one masked word but
overflows by four bytes. tv6694 confirms three extra float restores
and s1/s2 saved as doublewords instead of quadwords. tv6695 found
f25 only used for the grind speed multiply. ts6697 #26 carrying
the angle bits in s1 and using hero directly for path/wrap restores
the 592-byte frame and s1 quadword save but loses f25. tv6698
finds calls one word early from +0x6c, two early by +0x1fd0 and
one late after grind. Try tracking the second quadword in retail
before changing frame allocation again. No production changes.

## December 27 - rotation and glide checks

Keep active6648. tv6679 confirms the +64 axis, +32 direction,
zero fallback and quaternion operation order at +0x4c10. ts6682
axis storage and register variants tied at best. tv6683 shows
CollLine_Fix two words early but Death and both pad calls aligned.
ts6685 direct glide branches and ts6686 combined camera edits lost
matches. tv6687/88 show the shared state call setup adds one word
at +0x6150 and ScaleMotion is three late, then calls align from
+0x6288 to +0x65c4. ts6690 direct fall, recovery and shared death
branches tied at best. Next inspect the common tail at +0x6620
where pad calls are six late and KillLoopingSounds six early.
No source changes or gameplay tests in this pass.

## December 27 - fall camera and stuck jump

Keep active6648. ts6663 #3 explicit camera branches and native
behavior store align PlayJumpLandSound and the two camera stores,
but leave one extra state argument before +0x4834. tv6664 confirms
the later calls shift by one word. ts6666 removing lateFall in
combination lost 17, ts6667/69 no gain. ts6672/74 wind changes
shorten the full function by two words but tv6675 shows only one
word removed before JumpOrSnapJumpCheck. ts6676/78 angle and
wind variants tied at best. Next check the axis normalization and
transitionRotate at +0x4c10..4cc0. No production code change.

## December 27 - shared traversal alignment

Keep active6648. ts6650 #4 (point plus offsetLedgeProbe) aligned
the thrust, angle and UpdateLedge calls at +0x456c..45d8 but adds
a word through the already aligned drop checks +0x4608..46c0 and
beyond. tv6658 shows the extra init argument before the branch
to the common state-change call. ts6655 removing volatile state
lost seven. ts6657 #34 direct late fall comparison realigns from
+0x47b0 but loses twelve overall. ts6661 localized XY lost two at
best. Next inspect the fall animations starting at +0x47b0.

## December 27 - right ledge probe

active6648 reproduced trial6646. ts6645 plain point pointer and
wordsClearHigh in offsetLedgeProbe gained four words and 15 bytes.
tv6647 checked XY packing and UpdateLedge arguments. Only FastAddRots
moved, from +0x4440 to retail +0x4444. All 17 changed words within
+0x4434..44a4, same dispatch, calls and outside bytes. Transitions
4143/6611, 18352 matching bytes, 26432 size. Strict NONMATCH 12405
code and 105 table bytes. No gameplay test. ts6638/40 left probe
changes shifted later calls. Next inspect +0x44cc through +0x45d8.

## December 27 - grind hit ascent and landing

active6619 and active6635 reproduced trials 6617 and 6633. ts6616 #6
direct behavior Z with zero in f0 recovered all 14 words +0x3fe8..401c
(plain local gained 11). ts6632 separates animation end and landing
using scalar Z reads, timer >10, negative motion and absolute gap
below 0.3. Seven more matches with no extra pins. tv6618/6634 checked
both branches to state 39, unchanged calls, dispatch and outside loads.
Transitions 4139/6611 and 18337 bytes in 26432 bytes. Strict NONMATCH
12420 code and 105 table bytes. No runtime test. Next ledge +0x4128.

## December 27 - switch loop and landing trials

Keep active6597. ts6599 #3 (s32 angleBits before loop) preserves
the existing offsets of GetPathPoint and CheckGrindAtPos but
moves NearestPointOnPath and subsequent angle calls two words early
and shortens the function by one word. tv6602 shows spill at sp+388. ts6601/03/04
ordered XY, direct grind references, and explicit probe loads tied
at best. ts6606/07 PredictLand argument ordering tied or lost.
ts6609 #12 scalar rail Z and ordered dz transfer lost eight. ts6611
replacing zOf in fall check shifts code before the probe. ts6612
timer swaps did not recover it. Next inspect zip and grind-hit
transitions after +0x3f20. No source promotion.

## December 27 - grind ramp and switch angle

active6593 and active6597 reproduced trials 6591 and 6595. Transitions
4118/6611 words, 18253 bytes in 26432 bytes. ts6588 #3 direct onRamp
recovered +0x35bc. ts6594 #2 pinned angle to retail f20 for five more
words. tv6592/96 verified no other loads, calls or dispatch changes.
All 13 angle-loop changes exchange f20 and f21 consistently, including
the alternate angle, distance increment and limit. Strict NONMATCH
12504 code and 105 table bytes. No gameplay test. GetPathPoint is
still one word late and CheckGrindAtPos three late. Next inspect the
fallback probe vector and packed XY at +0x3bcc..3c58.

## December 27 - rail distance loads

active6585 reproduced trial6583, 4112/6611 words and 18247 bytes
in 26432 bytes. ts6582 #1 uses hero->grind for the rail checks and
drops the unused grindJump label. tv6584 verified all six changes
+0x3930..3970 are exact loads from s3 instead of s1 (offset +1088).
Same calls, table and all other loaded bytes. Strict NONMATCH 12510
code and 105 table bytes. No gameplay test. ts6576/78 grounded and
shared grind exits shifted later code. Next inspect GetPathPoint
arguments at +0x39c0..3a20 and the following probe.

## December 27 - grind turn and ramp exit

active6574 reproduced trial6571. Transitions gained 36 words and 118
bytes, 4106/6611 and 18229 bytes. Size 26432, frame 576. ts6554..58
probe scheduling tied at best. ts6569 #5 shares the grind turn call,
tests both ramp flags directly and gives grind attack its own jump
statement. ts6570 removing the velocity zBits pin lost one match.
tv6572/73 verified all 96 changed words within +0x358c..38e4,
unchanged dispatch and outside bytes. Old jalr +0x3720 now branches
to +0x6628 with state 63, init 1, arg 0, update 1. Remaining call
sequence unchanged, 393 static calls as in retail. Checked ramp
clears and velocity Z. Strict NONMATCH 12528 code and 105 table
bytes. No gameplay test. Next inspect +0x3868..38d0 and grounded
flag scheduling before the grind attack exit.

## December 27 - grind probe and jump alignment

active6552 reproduced trial6551 and trial6547. Transitions gained 23
words and 89 bytes, now 4070/6611 and 18111 bytes, 26432 size and
576 frame. ts6546 #11 localized the grind probe, used ordinaryJump,
and kept the 70 timer value through the fall call. Without the fall
argument pin #3 lost four words. ts6548 retaining the probe helper
overflowed. tv6549/50 checked the ordinary jump and grind hit paths,
both timer stores, branch retargets, same dispatch and calls. Only
CollSphere_Fix and two pad calls moved, all to retail offsets. No
outside loaded changes. Strict NONMATCH 12646 code and 105 table
bytes. No runtime test. Next inspect grind probe +0x34ec..3518.
The Glove shared tail still differs, see tv6536/37 and ts6099.

## December 27 - charge stop checks

active6533 reproduced trial6531. Plain s32 stop initialized to zero
and set independently for magnetic ground, timer and firing recovered
all four words at +0x2410, 2414, 2420 and 242c. tv6532 verified all
four against retail, no other loaded changes, same calls and table.
Transitions matches 4047/6611 words, 18022 bytes in 26432 bytes.
Strict NONMATCH 12735 code and 105 table bytes. No runtime test.
ts6530 WADE scale variants tied at best. tv6534/35 confirms the
walk-to-pos shift follows a2 setup before the shared state call,
see tv4690. Next check the switch tail near +0x6614 for a way to
share the a2=1 path without relocating ordinaryJump.

## December 27 - Transitions charge collision

active6526 reproduced trial6524, 4043/6611 words and 18010 bytes.
tv6511 confirms the second FPS unit lives at sp+432. sp+448 saves s0.
ts6514 early flag alone lost one. ts6523 initializes bounce before
the speed computations and splits the sum around the speed read.
tv6525 checked both square roots and accumulator inputs. Changes only
+0x2588..25fc. Same calls, dispatch and other loaded bytes. 26432 bytes,
576 frame, strict NONMATCH 12747 code and 105 table bytes. No gameplay
test. ts6519/22 could not remove the second nop before the second
square root. Next inspect the charge entry before +0x2450.

## December 27 - both FPS reset calls

active6508 reproduced trial6506. Transitions matches 4040/6611 words
and 17997 bytes, size 26432 and frame 576. Plain locals for camera,
pitch and point plus vecLoad (ts6505 #8) beat pinned arguments. tv6507
verified all twelve changed words match retail at +0x24bc..24d0 and
+0x26b4..26c8. Identical dispatch, call sequence and other loaded bytes.
Strict NONMATCH 12760 code and 105 table bytes. No gameplay test.
ts6510 localized second normalization tied at best. Check common unit
spill from +0x2600 (432 vs 448 retail) before changing it again.

## December 27 - Transitions first FPS reset

active6500 reproduced trial6498. Transitions matches 4028/6611
words and 17953 bytes in 26432 bytes with a 576-byte frame. ts6492
localizing the first reset with vf4 gained seven words. ts6496/97
single multiply vf4 to vf2 gained two more. Dropping vf2 lost five.
tv6499 verified ten changed words confined to +0x2474..24d8, both
zero and scaled paths, identical calls, dispatch and other loaded
bytes against active6486. The other reset still uses transitionResetFps.
Strict NONMATCH 12804 code and 105 table bytes. No gameplay test.
Next inspect reset argument scheduling +0x24bc..24d0.

## December 27 - underwater and bounce normalization

active6486 reproduced trial6484, identical loaded bytes to trial6481.
Shared vecCopy lost vf4, so bs6483 uses a single VU move at both sites
and retains vecSquare. bv6482/85 checked the paired register uses
+0x284..290 and +0x3ce4..3cf0, all calls, tables and outside bytes.
DoBehavior matches 3560/4501 words and 15048 bytes in 18004 bytes.
bs6473/76/78 earlier magnitude transfer left an extra branch delay
nop, shifting later code. Strict NONMATCH 12822 code and 105 table
bytes. No gameplay test. Next review Transitions for similar copies.

## December 27 - underwater bubble normalization

active6471 reproduced trial6469. DoBehavior now matches 3558/4501
words and 15046 bytes in 18004 bytes. bs6458/6460 impulse changes
did not improve matches. bs6467/6468 retained shared vecAdd3 and
split vecSum3Self to load the unit between accumulator operations.
bv6470 checked the four changed words (+0x358, +0x36c..374), vf3
is reused for magnitude after the sum. All 222 calls and 154 dispatch
targets unchanged, no other loaded bytes changed outside DoBehavior.
Strict NONMATCH 12824 code and 105 table bytes. No gameplay test.
Next inspect the analogous taper in +0x270..2b0.

## December 27 - drowning bubble vector packing

active6456 reproduced trial6454. DoBehavior now matches 3556/4501
words and 15039 bytes in 18004 bytes. bs6450/51 shared helpers tied.
bs6453 #8 uses three single MMI operations for the local X offset.
Removing any one pin lost matches. bv6455 verified only nine words
changed, all now exact at +0x2fc..328. All 222 calls, 154 dispatch
targets and other loaded bytes unchanged. Strict NONMATCH reports
12831 code and 105 table bytes. No gameplay test. Next check offset
normalization +0x358..3b4 and the velocity impulse together.

## December 27 - LEDGE_TRAVERSE_LEFT and RIGHT

Compared active6422 +0x3a9c..3c98 in bv6437. The first mismatch
is the missing facing copy before the cross product at +0x3b38.
bs6440 load and travel ordering tied at best. bs6441/42/44/48
split normalization and qWait from scaling. Reusing scratch restored
the 624-byte frame but the variants still exceeded the slot. bs6446/47
isolated normalization in a helper. bs6447 #5 fit and gained two
bytes but no words (3333 masked), so no promotion. Next inspect DROWN
at +0x210..4b8. No change to active6422.

## December 27 - DoBehavior jump bounce

Compared active6422 against retail. FastAddRots lands at +0x3e68
instead of +0x3e60. bs6428/6430/6432/6433/6436 tested 384 variants
of vector register allocation, stores, ordered transfers and turn gains.
Direct behavior assignment can recover two words of size, but pairing
it with ordered transfers to preserve the slot lost 42 matching words
(3291 vs 3333 in the object comparison). No variant promoted.
Next inspect LEDGE_TRAVERSE_LEFT at +0x3a9c through +0x3c98.

## December 27 - DoBehavior walk speed table

active6422 reproduced trial6420 from bs6419 #4. Scoped speed table
pointers to each walk branch, held the spherical modifier in f3 and
kept the planar W load inside its branch. bv6421 checked saved s7/s8,
222 calls, all 154 retail dispatch entries and identical outside loads.
Changes confined to WALK_TO_POS. DoBehavior 3547/4501 (+9), 15026
matching bytes (+42), 18004 total. Strict NONMATCH 12844 code bytes,
105 table bytes across 18 tables, 399 compiled, zero retained.
No gameplay test. bs6417 sharing the final multiply lost six words.

## December 27 - DoBehavior saved substate correction

active6411 reproduced trial6409 from bs6407 #38. Do not restore the
subState register pin. bv6398 showed CHARGE and WALK_TO_POS overwrote
s8 with a counter and ZeroVec pointer before the timer comparison.
bv6410 verified s8 is now loaded at +0x4c and preserved to +0x45fc.
s7 retains pMoby. CHARGE reloads each collision entry after crate
and morph calls. All 222 calls unchanged, 154 retail dispatch entries
match, outside loads identical. DoBehavior 3538/4501 (+30), 14984
bytes (+91), 18004 total. Strict NONMATCH 12886 code bytes, 105 table
bytes across 18 tables. 399 compiled and zero retained. No gameplay
test. Recheck saved s8 and s7 in future DoBehavior builds.

## December 27 - grind particle angle

active6395 reproduced trial6393 from bs6390 #28. bv6394 verified
the low bound uses f1 before the sine product reuses it. The minimum
and maximum reach f12 and f13. Only +0x1020..10ab changed. All 222
calls unchanged, all 154 dispatch entries match, outside loads identical.
DoBehavior 3508/4501 (+2), 14893 bytes (+7), 18004 total. Strict
NONMATCH 12977 code bytes, 105 table bytes across 18 tables, 399
compiled and zero retained. No gameplay test. bs6392 tied at best.
Use active6395 next. Inspect WALK_TO_POS, especially the collision
loop near +0x29e8.

## December 27 - grind particle velocity

active6388 reproduced trial6386 from bs6385 #72. Load the velocity
vector explicitly and schedule the Z update alongside gravity. bv6387
verified random Z, negative gravity W, unchanged 222 calls, all 154
retail dispatch entries and identical outside loads. Only +0x10a8..1127
changed. DoBehavior 3506/4501 (+6), 14886 bytes (+23), 18004 total.
Strict NONMATCH 12984 code bytes, 105 table bytes across 18 tables,
399 compiled and zero retained. No gameplay test. bs6384 register
changes alone tied. Next inspect the sine/cosine order at +0x103c.

## December 27 - DoBehavior grind heading and slope

Keep active6375. bv6367 measured 396 of 1003 differing words in GRIND.
bs6378/6382 varied candidate, count and endpoint registers and tied at
best. bs6379/6381 expanded behaviorLen2. bv6380 shows directionBits
can move after qWaitRead, but GCC emits the second scratch store before
the call instead of in the delay slot. This cancels the first angle
call's one-word displacement. Leave both helpers intact for now.
Next inspect the 40 differences at +0x1000..10ff in the grind setup.

## December 27 - DoBehavior grind switch position

active6375 reproduced trial6373 from bs6370. Compute the motion delta
before applying rail rise, then store XY motion and position. bv6374
checked the generated vectors, the unchanged 222 call sequence, all 154
retail table entries and identical outside loads. Changes confined to
+0x1a00..1bff. DoBehavior 3500/4501 (+2), 14863 bytes (+15), 18004
total. Strict NONMATCH 13007 code bytes and 105 table bytes across
18 tables. 399 compiled, zero retained. No gameplay test. bs6372 early
timer and rail height loads tied at best. Next inspect the grind angle
branch near +0x1830 where FastArcTan is one instruction early.

## December 27 - DoBehavior dispatch complete

active6366 reproduced trial6364 from bs6361 #45. bv6360 checked the
36-frame threshold against the float32 comparison for all signed short
values. bv6365 verified all 154 table entries against retail and the
222 call sequence against active6354. Entry 34 now targets +0x8fc.
Only +0x870..+0x9df and the table byte at 0x3d4018 changed. Preserve
the full dispatch table in later trials. DoBehavior 3498/4501 (+38),
14848 bytes (+158), 18004 total. Strict NONMATCH 13022 Guber code
bytes and 105 table bytes across 18 tables. 399 compiled, zero retained.
No gameplay test.

## December 27 - DoBehavior Vendor Booth and NPC dispatch

active6354 reproduced trial6352 from bs6351 #5. Split the teleport
and vendor stores, expanded the Glove look check and adjusted the
Bolt Crank damping and gain. bv6353 verified 222 calls in order.
Only outside differences were dispatch entries 34, 98 and 99.
Vendor Booth and NPC now match +0x45f4. Glove moved from +0x900 to
+0x904 vs retail +0x8fc. It is the last mismatched DoBehavior entry.
DoBehavior 3460/4501 (+3), 14690 bytes (+25), 18004 total.
Strict NONMATCH 13180 code bytes and 106 table bytes across 18 tables,
399 compiled, zero retained. No gameplay test. Next pair shortening
teleport by two words with lengthening the Glove turn setup by two.

## December 27 - teleport division and halt paths

Keep active6335. bs6337/6340/6341/6343 separated the teleport and
vendor motion stores and varied threshold, half, duration, scale and
ratio lifetimes. bv6344 shows even with the divisor in f2 and result
in f3 the compiler emits two nops before div.s (+0x89c and +0x8a0).
Retail has neither. This places the independent ZeroVec store and
Glove entry two words late. Check the integer-to-float conversion
schedule at +0x884 before changing the scale stores again.

## December 27 - DoBehavior slope dispatch

active6335 reproduced trial6333 from bs6332 #7. Use the full zero
register for the grind velocity before copying xyz. bv6323 verified
ZeroVec is 16 zero bytes. The 18.f slope rate in f3 restores the
branch to +0x4500. haltMotion in v0 preserves the flattened path.
bv6334 verified the 222 call sequence and only outside change at
0x3d4170, restoring dispatch 120 to +0x22d8. DoBehavior 3457/4501
(+23), 14665 bytes (+85), 18004 total. Strict NONMATCH 13205 code
bytes and 108 table bytes across 18 tables. 399 compiled, zero retained.
No gameplay test. Remaining DoBehavior dispatch indices 34, 98 and 99.

## December 27 - DoBehavior idle-to-position dispatch

active6315 reproduced trial6312 from bs6311 #6. The 54.f multiplier
uses f2, the branch now goes to +0x4500, and vecStoreZero clears
motion in the delay slot. bv6313/14 verified all 222 calls, the a0
assignment at +0x2ab4 and the only outside change at 0x3d4128.
Entry 102 now matches +0x2b14. DoBehavior 3434/4501 (+2), 14580
bytes (+7), 18004 bytes total. Strict NONMATCH 13290 code bytes,
109 table bytes across 18 tables, 399 compiled, zero retained.
No gameplay test. Four DoBehavior destinations remain. bs6308 split
halt stores lost alignment and bs6309 isolated bolt pins tied at best.

## December 27 - DoBehavior ledge dispatch and shared gravity

active6304 reproduced trial6302 from bs6299 #85. Kept gravity arguments
in a0..a2, reused the acceleration load for off-ground motion, transferred
idealGrabPos through a general register and reused sinkMotion. bv6303
verified the 222 call sequence and the only outside changes at 0x3d3fec
and 0x3d3ff0. Entries 23/24 now match retail +0x3988. Five dispatch
targets still differ. DoBehavior 3432/4501 (+46), 14573 bytes (+169),
18004 bytes total. Strict NONMATCH 13297 Guber code bytes and 110 table
bytes across 18 tables, 399 compiled, zero retained. No gameplay test.
Use active6304 next. The slope and knee paths still share +0x3948 and
+0x3950 before branching to +0x4500. Preserve the aligned ledge entry.

## December 27 - DoBehavior shared gravity arguments

bv6287 confirms retail +0x2340, +0x2b0c and +0x3954 branch to +0x4500
with a0..a2 set and the delay slot computing f12. The call delay slot
multiplies f0 by f12. bs6288/89 and bs6291/93 did not beat active6269.
bs6293 #65 recovered five object words in the third region. bv6294
shows ApplyTaper back at retail but AddGravity one word later than
the current build, and the +0x44cc call two words early. Inspect the
off-ground gravity call after +0x395c and the shared deathSink entry
together. Do not promote the shorter variant on its own.

## December 27 - DoBehavior grind attack and slope gravity

Keep active6269. bs6281 speed in f3 tied on object words. bs6283
direct 0.6f bits and the initial position store shortened the function
by four words or more. bs6284 #65 restored size but emitted a separate
AddGravity at +0x2348. bv6285 shows JumpTranslation at +0x231c vs
+0x2318 and the fall handler four words late. bs6286 shared motion
pointer variants lost more matches. Retail branches to +0x4500 from
the slope handler. Inspect the other callers of +0x4500 before moving
the shared gravity arguments again.

## December 27 - Transitions early death branches

Keep active6269. ts6271 #1 restored the state load at +0xf8 but
GadgetTransitions shifted to +0x198 because the shared call at +0x6620
needs a2 initialized before the branch. Retail branches to +0x6680.
ts6276 death-height flag and destination variants tied at best.
ts6277 #5 combined the state pin and unpinned flag, restoring overall
size but losing 61 object matches. Revisit these after changing the
shared transition call. Do not shift the currently aligned pad checks.

## December 27 - Transitions network check and local recovery

active6269 reproduced trial6267 from ts6264 mix(44). Test health
directly, materialize the remote connection result, create one only
for local stuck recovery and transfer the exact .3f and .75f bits.
tv6268 verified unchanged call sequence, dispatch and outside loads.
4019/6611 matching words (+8), 17935 matching bytes (+35), 26432
bytes in the slot. Strict NONMATCH 13466 code bytes and 112 table
bytes across 18 tables. 399 compiled, zero retained. No gameplay test.
ts6262 #34 with the alternate grind loop lost alignment from +0x3bc4
through +0x4d7c. Use active6269 for further work.

## December 27 - Transitions float saves recovered in isolated trial

ts6255 #49 (trial 48) saves only f20..22 and saves s1 as a quadword.
tv6256 confirms the entire grind increment from lui 0x3f40 through
the loop delay load matches at a displacement of -6 words. Keep the
step in f0 inside the failed CheckGrindAtPos block only. Never pin it
across calls. This trial still loses overall alignment. tv6257 shows
the early vecOne spill at sp+384 displaces the state locals. Retail
loads stateType, subState and seqState before any vector spill and
saves s2 as a quadword too. Next trace the use of one in the early
handlers and match the prologue before combining with ts6247.

## December 27 - Transitions shared grind call and finish branches

tv6243 confirms the retail GRIND_HIT jumps to +0x668c. ts6244 and
ts6247 failed to improve the full function. ts6247 #5 recovered 43
early object matches but overflowed by three words. tv6248 shows early
finish branches gain from shifting the tail six words. tv6249 explains
the size conflict. Retail finish starts at +0x66d8 vs +0x66c0 and saves
f20..22 vs f20..25 in the draft. Recover the three excess callee-saved
floats before moving finish. Retail saves s1 and s2 as quadwords.

## December 27 - Transitions recovery and attack exits

ts6239 swapped the normalized axis and squared length storage to match
the retail scratch locations. Best tied 4013 object words and lost two
bytes. ts6241 shared Walloper idle and Glove jump through explicit state
and init locals. All 32 variants exceeded the slot by five words. tv6242
shows call offsets already diverge at +0x3584 despite editing the tail.
Retain active6166. Check the shared exit near +0x3584 before attempting
another Glove split.

## December 27 - GB_GetResurrectionSpot mine rows

sp6235 tested 64-element s16 rows at Paths + 0x3f8. sp6236 isolated
variant 8. It builds the full row pointer in s3 and copies it twice,
where retail copies the high half and adds the low half twice. Only
+0x3c8, +0x3d0 and +0x400 changed in the object. Still 32 differences,
one more differing object byte. Keep the existing indexed source.

## December 27 - GB_UpdateGameController score and elimination loops

active6166 still differs in 33/1048 words. gc6225 tested the dropped and
waiting state constants with different scopes and player registers. gc6226
cached the options pointer before the score flag check and exceeded the
slot. gc6227 tested caching inside the guard and varying the kill, names,
teams and client registers. No improvement. The +0x96c..+0x988 run is
one displaced zero initialization. gc6230 tested incrementing the names,
kills and suicides pointers. gc6231 tested explicit team and client bases.
The latter recovered two late words at the cost of 20 earlier ones.
gc6232 moved kills initialization before the team check and regressed
to at least 61 differences. Preserve the indexed loop. The retail loop
increments a2 by 16 and a1 by 2, using a0 for the player index.

## December 27 - RelativeZAngle first rotation

The linked active6166 comparison places the cx * cy multiply at +0x104
instead of +0xe0. Searches ab6215, ab6218 and ab6219 varied row packing,
ordered transfers, explicit z2 bit extraction and register pins. None beat
56 differing words out of 416. Kept the existing implementation.
Follow-ups ab6220, ab6222 and ab6223 varied cosine lifetimes, explicit
row transfers and the packed row registers from ang21/seven.cpp. All
tied or regressed. The old seven-word result relies on grouped transfers
and scalar multiplication in assembly. Avoid restoring those blocks.

## December 27 - ResetHero camera and mine field pointers

Keep active6166. rv6205/07 identify 9960 as minesPendingExplode,
11568 as loopingSounds, 6512 as fps.fVars and 160 as pos.
rh6206 FPS arguments and rh6213 shadow stores tied at best.
rh6208/09 and rv6212 show moving mines earlier recovers the
addiu a1,s1,9960 at +0x8c but moves its spill from 304 to 288
and loses the reload at +0xc5c. No source change. Next check
RelativeZAngle's three rotations for reusable ResetHero scheduling
improvements.

## December 27 - ResetHero camera transfers

Retain active6166. rh6197/98 explicit offset bits and transfer
order tied at best. rv6201 confirms swapping cam_slot and the
target function also perturbs +0x8c..b4 and +0xba4..bb8.
rh6202 bootSettings pointer lifetimes did not help. rh6204
SphericalWorld and center pins lost at least 46 words. Next
check the +0xd74..80 field copy near the camera initialization
and its relationship to the +0x8c..b4 spills.

## December 27 - ResetHero snapshots and idle stores

Keep active6166. rv6186 verified the second snapshot loop is exact.
rh6187 indexed loops tied at best. rv6190 shows a Gadget pointer
can recover a1/v1 but changes the load to 72(a0). rh6191 using
the ID address directly lost at least eight words in the prologue.
rv6192/93 confirmed nine displaced stores at +0xf98..fc0. rh6194
swapping equal idle frequencies and repeat times and rh6195 varying
volatile stores did not improve the baseline. Next isolate the
two camera transfer pairs at +0xeb0 and +0xed4.

## December 27 - ResetHero partner position

Keep active6166. rv6180/81 pinpoint the first MB_SetMobyTeamTex
one word late and MB_SpawnInit one early. Retail initializes s2
after CreateMoby. rh6182 passing a caller-initialized collision
counter lost at least 38 matching words. rv6183 shows both partner
paths schedule qmtc2 after the address calculation. rh6184 explicit
MobyInstances bases and ordered vector accesses tied at best, as
did rh6185 permutations of the five setup statements. Next check
the gadget snapshot induction at +0x44..84 independently.

## December 27 - ResetHero shared collision call

Keep active6166. rh6171/72 rotation pointer placement and vf15
input choices tied at best. rh6175 pairwise vec4 declarations and
rh6176 grouped rays did not improve the frame. rv6177 shows retail
passes s4/s5 on the first spawn and s5/s4 on the second, joining
at the jal +0x970. Current paths join at +0x958 before argument
setup. rh6178 separate source calls grew to 4136 bytes, rh6179
compensating ray changes lost alignment. Next inspect the earlier
partner position computation around +0x180.

## December 27 - active6166 ResetHero final collision distance

rh6163 #2 keeps -3.f in f1 before FLOAT_BITS_REG. lr6164 gained
four retail words at +0x9cc..9d8. rv6165 verified the transfer
before the VU call, unchanged call sites and identical loaded bytes
outside ResetHero. live6166 reproduced the trial, 738/1026 words,
4104 bytes, 432-byte frame. Strict NONMATCH 13501 code bytes and
112 table bytes, 399 compiled, zero retained. No gameplay test.
rv6167 shows the same store/multiply and mfc1 scheduling issues in
both rotations. rh6168 ordered/free transfers and cy store variants
tied at best. Next check rotation pointer setup +0x9e0..9e4.

## December 27 - first spawn and final ResetHero ray

Keep active6136. sp6153 local controller references did not select
the retail high registers at +0x19c or +0x1f8. sp6156 increments
in the roster null check still lose at least seven words when
matching +0x298. rv6157 finds no long simple shift in ResetHero.
rv6158 locates the final ray mismatches at +0xb00..bd8. rh6159
axis copies, shared origin and stores lost words. rh6160 spilling
up through top.v and reloading before Q scaling produced no new
4104-byte variant with a 432-byte frame. Next compare the second
rotation at +0x900 and first rotation for independent scheduling.

## December 27 - smart spawn address allocation

sv6144/46/49 show the ranking body matches at +0x654..744.
sp6145 controller pointer lifetime, sp6147 initialization order,
sp6148 removing ranking pins and sp6151 pinning pick, top, source
pointers, sentinel, data and dm never selected v0 for the high half
at +0x638 or t1 at +0x744. Keep active6136. Do not add scalar
load helpers here. Next check the first spawn setup +0x19c and
+0x1f8 for common pointer use across the intervening calls.

## December 27 - deleted player indexing and resurrection rotation

Retain active6136. gc6139 combined deleted team, client and team ID
bases with name accesses. Best nonbaseline 34 vs 33. sv6140 verified
32/993 different words for GB_GetResurrectionSpot. sp6142 moved ay
through the matrix calculation up to its first use and tried compound
multiplies. sp6143 varied the four float bit transfers. Neither emitted
the retail pair at +0x918/91c. No production changes. Next investigate
the controller data address reuse across +0x638 and +0x744.

## December 27 - active6136 controller score initialization

gc6132 #4 moves i before the team and player sentinels. lg6135
changed only +0x94c, +0x950 and +0x954 and preserved all 44 calls.
live6136 reproduced the isolated link. GB_UpdateGameController
1015/1048 words, 77 differing bytes, 4192 bytes in slot. Strict
NONMATCH 13505 code bytes and 112 table bytes. No gameplay test.
gc6133 explicit settings pointer lost ground, gc6134 chained
initialization tied, gc6138 permutations of kills, j and names tied.
gv6137 still shows the settings load before the sentinel loads.
Next investigate the deleted-player lookup and team ID base together.

## December 27 - active6130 controller game-over loop

gc6128 #2 guards the first stopPadWave loop with a positive count
and retains the per-iteration check against the current last slot.
lg6129 verified only +0x4c, +0x50 and +0x54 changed, all to retail.
All 44 calls unchanged. live6130 reproduced the linked candidate,
4192 bytes, 1014/1048 words (96.76%), 81 differing bytes.
Strict NONMATCH 13509 code bytes and 112 table bytes, 399 compiled
and zero retained. No gameplay test. gc6122 stats pointers, gc6124
structured scoring loops and gc6125 kills initializers did not help.
The remaining three loop differences at +0xb0..b8 keep the next
block aligned. Next inspect the scoring branch's settings load order.

## December 27 - controller scoring register allocation

Retain active6085. gv6115 shows t1 holds options at +0x938 and
+0xef0, t3 holds team IDs at +0x99c. Retail swaps these. gc6114
settings and team ID pinning reduced the last region from nine
to seven differences but added 15 elsewhere. gc6117 dropping
combinations of the six scoring pins, gc6118 kill/index widths
and gc6119 narrower options lifetimes did not beat 37. gc6121
assigning successive exclusion states to v0 disrupted the death
checks. No production changes. Next investigate whether an indexed
player stats pointer can change the kills initialization at +0x96c.

## December 27 - glove exit and controller alignment

Keep active6085. ts6099 local GLOVE_ATTACK jump changes shared
branches from the start of Transitions, removing 53 words overall.
tv6102 finds 4830 equal words allowing arbitrary shifts vs 4739
before, but just 99 at correct offsets. No source change.

gv6103 confirms 37 differences in GB_UpdateGameController.
gc6105 #1 with i < *gNumLocalHeroes has the right loop body.
gv6108..11 prove the assembler aligns the loop head at +0x58
via .p2align 3 but the exit label lacks alignment. Retail has a
nop at +0xbc after the delay slot, generated code starts the draw
call setup there. gc6112 guarded do-while forms still end up 1046
words. No manual padding. Next target scoring +0x938..abc.

## December 27 - bailout and common exit

tv6089 confirms +0x51d4..5368 exact. ts6092/96 replacing goto
leaveGround with a direct FALL adds six words, three over slot.
ts6094 #30 recovers the size through vector temporaries but loses
one matching word. No promotion. tv6097 shows why the oversized
case gains matches throughout earlier cases. The shared finish
load shifts from +0x66bc to retail +0x66d4. To exploit this, aim
to recover the three excess callee-saved FPR restores and rebuild
the final jump path locally instead of branching to +0x1d30.
Preserve active6085 as baseline.

## December 27 - active6085 share glide entry

ts6082 #20 shares startGlide from SKYDIVE and names tooHigh.
tv6084 verified the skydiving branch to +0x4b14 with the vtable
load in its delay slot, unchanged calls and dispatch grouping.
Only GLIDE moved (+0x4e28 to +0x4e20, retail +0x4e24), correctly
entering the timer check. No other loaded changes outside the
function and its table. live6085 reproduced trial6083 after label
indentation cleanup. 4011/6611 words, 17900 matching bytes, size
26432, frame 576. Strict NONMATCH 13519 code bytes and 112 table
bytes. No gameplay test. ts6086 and ts6088 did not improve this.
Each direct walk condition with inline call costs one extra word.
Next trace the cases after GetSnapJumpSnapWindow at +0x51d4.

## December 27 - stuck recovery angle and vector lifetimes

tv6072 shows retail loads pi/2 at +0x4bf0 on the i < 4 path.
GCC hoists it, so MB_randRot lands at +0x4bf8 instead of +0x4c04.
ts6073/6076 tried angle and vector registers and retaining rotated
and step across qWaitScale3. ts6077 #57 hoists quaternion zero
and restores the 592-byte frame. The single extra matching word
is in the prologue and the byte count regresses. tv6078 still has
CollLine_Fix two words early. ts6079 did not improve this. Keep
active6066. Next inspect the +0x4da0 ledge/grind exit and glide.

## December 27 - active6066 landing velocity

ts6063 #3 assigns behavior and actual to retail vf1 and vf2 after
PlayJumpLandSound. tv6065 verified five changed words at +0x47f0
through +0x4810, both vmaxx.z and stores before the health branch,
unchanged calls, dispatch and other loaded bytes. live6066 reproduced
trial6064. Transitions 4007/6611 matching, 2604 different, 26432
bytes, frame 576. Strict NONMATCH 13533 code bytes and 112 table
bytes. No gameplay test. +0x4900..49d0 exact. ts6070 wind store
variants tied at best. Next compare the stuck recovery angle loop
at +0x4bd0..4c04 (srand aligned, MB_randRot three words early).

## December 26 - active6056 grind switch probe

ts6053 uses the shared wordsClearHigh for retail pcpyld with zero,
keeps the sin/cos pair in vec4f and reads currentPath after GetPathPoint.
Linked +3 words and +13 bytes in Transitions (4006/6611, 2605
different, 26432 bytes). tv6055 verified identical call sequence,
dispatch and all other loaded bytes against active6024. live6056
reproduced trial6054. Its final assertion expected the old 592-byte
frame. tv6057 verified the new 576-byte allocation, matching release
and all register saves/restores. Use c0fdbd27 for this baseline.
Strict NONMATCH 13534 code bytes and 112 table bytes, 399 compiled,
zero retained. No gameplay test. Angle bits before loop still lose
alignment. Inspect +0x46a0 next.

## December 26 - skid and grind switch register lifetimes

tv6036 shows the +0x2d00 shift starts at MAGNE_ATTACK +0x2ce4
(init argument before the common virtual call). SKID cancels it
by +0x2df0. ts6037/6039 sharing idle or selecting nextState lost
alignment. ts6044 #5 uses vecFromBits(0x42400000) for 48.f and
local zero in f12 for GetPathPoint. tv6045 confirms f24/f25 saves
disappear but the frame shrinks to 576. The body runs two words
early before grind switch and six early afterwards. Retain active6024.
Before retrying, account for the s1 quadword angle save and the
extra stack pointers at +0x3b68..3b8c in retail.

## December 26 - grind probe and taunt selection

Retain active6024. ts6027 state reuse and ts6030 matrix temporaries
did not exceed 4005 matching object words in Transitions. Clearing
the full angles vector added two words, shifting the following cases.
ts6034 tested sharing subsets of the first three taunt exits. Reject
variant 14 despite eight extra matching bytes. tv6035 shows the
failed 0x40 check branches to +0x940 with a caller-saved a1 across
Pad_NonLaggedBits. Keep the separate exits. Next inspect the
one-word shift around +0x2d00 independently of taunt selection.

## December 26 - vehicle grapple and grind entry

Private active6024 reproduced trial6021. Transitions gained 33 words
(4003/6611) with the thrust store and blocked flag in ts6020 #1.
Only +0x3208..34e8 changed in code. Dispatch entries 39 through 43,
62 and 63 now point to retail offsets. All other loaded bytes and
the call sequence are unchanged. The no-contact branch clears s0 in
its delay slot. No intervening s0 write before CollSphere_Fix.
Size remains 26,432 bytes. Strict NONMATCH reports 13,547 code and
112 table bytes. No runtime test. Next inspect transitionGrindProbe
at +0x3350..3518, especially the state reload and vector construction.

## December 26 - wait for resurrection

Private active6009 reproduced trial6007. Transitions gained seven
words (3970/6611) at +0x1090..10e0. Hero::isLocal is unsigned char
at 0x266d. Both uses of the local byte precede calls. The linked call
sequence and table are unchanged from active5968, as are all loaded
bytes outside Transitions. Size 26,432 bytes, 12 under slot. Strict
NONMATCH reports 13,683 code and 119 table bytes. No gameplay test.
sp5983..87 base and node loads did not improve resurrection. ts5992
through ts6003 ledge and fall changes lost alignment after the shared
state call. Next examine the +0x32a0 interval, 27/40 matching at +4.

## December 26 - resurrection cursor allocation

active5968 remains current. sp5976 #2 matches the lui at +0x298 but
changes the low half to v1 and replaces the branch-likely increment
with a separate next pointer. It loses seven words overall. sp5978
separating the initial pointer did not restore the loop. sp5979 direct
g_Hero[0] with an integer cursor grew the function. sp5981 first spawn
controller pointer variants tied. No resurrection changes installed.
Next examine the two base-team comparisons before +0xbb8 and +0xbec.

## December 26 - EndGame passes D29

Private active5968 reproduced trial5967. GB_GameControllerEndGame now
matches 933/949 words (98.31%) in 3,796 bytes. el5966 #225 split the
hero slot and flag pointers and removed the a0 and a1 pins. Only
+0x2ac, +0x2b4, +0x310 and +0x314 changed, all to retail. All 15 calls
and other loaded bytes unchanged. Leave the remaining 16 words alone.
393/399 pass. Six below threshold remain in the private build. Strict
NONMATCH reports 13,715 code and 119 table bytes, zero retained, 18
tables. No gameplay test. sp5970 fallback hero array and sp5972/73
rotation variants tied at best. Resurrection still differs by 32/993.
Next inspect the +0x3c8 address computation for the spawn search.

## December 26 - EndGame destination pointer

Private active5959 reproduced trial5958, 929/949 matching words (97.89%).
Two more needed for D29. The linked case 2..9 copy loads player and team
in v1 and a0, stores player at 32(a1), advances a1 by 28 after its last
header use and stores team at 0(a1). Reject el5954 #45 even though it
ties on words because it clobbers a0. Only five words changed, all in
+0xdf0..e04. All 15 calls and other loaded bytes unchanged. Strict
NONMATCH reports 13,719 code and 119 table bytes. No runtime test.
el5960..63 player pointer and count variants tied or lost. Without the
teams pin, +0x330/334 match but the header reload moves to +0x348.
Next investigate the two high-half loads at +0x2ac and +0x310 together.

## December 26 - EndGame winner fields

Private active5944 reproduced trial5942. GB_GameControllerEndGame now
matches 926/949 words (23 differences, five more needed for 98%).
Cases 2 through 9 use the controller base in $2 and retain player then
team order for both reads and writes. Only +0xdec..e04 changed. All
15 calls and other loaded bytes unchanged. Scope probes to the switch
case because the same winningPlayer assignment occurs at line 1452.
Strict NONMATCH reports 13,733 code and 119 table bytes, 399 compiled,
zero retained and 18 tables. No gameplay test. DoBehavior glide, sink
and common turn trials 5923-5927 tied at best. Next investigate keeping
the destination base in a1 for the two EndGame stores.

## December 26 - bounce and animation check

Private active5913 and active5920 reproduced trials 5910 and 5918.
DoBehavior gained three words at +0x3d88, +0x3d8c and +0x460c for
3386/4501 matches. The bounce Z transfer uses the float bits directly.
The slot stays at 18,004 bytes. Calls (222), dispatch table and loaded
bytes outside DoBehavior unchanged. Strict NONMATCH still reports 13,734
code and 119 table bytes. No gameplay test. The +0x3e60 call remains
two words late. Native stores merged the two Z paths in 5902. Swapping
the fall cap assignments in 5915 shortened unrelated code. Next inspect
the glide and shared turn blocks at +0x41b4..45fc.

## December 26 - throw gravity and ledge traverse

Private active5886 and active5899 reproduced trials 5884 and 5897.
DoBehavior gained two words at +0x3938/+0x3944 and six at
+0x3aa0..3aac and +0x3b24/+0x3b28. It matches 3383/4501 words,
fills 18,004 bytes and retains all 222 calls and the dispatch table.
No other loaded bytes changed. The single vf3 subtraction follows
the adjacent ledge-grab pattern. Shared vecSub3 lost four matches in
5896. Sharing the acceleration read shifted slope and fall in 5879.
Strict NONMATCH remains at 13,745 code and 119 table bytes. No runtime
test. Next inspect the two-word shift at +0x3e60 before pad thrust.

## December 26 - grapple vehicle cable

Private active5877 reproduced trial5873. DoBehavior gained nine words
(3375/4501) and still fills 18,004 bytes. The gravity and cable transfers
use existing helpers. Scaling radial directly removed a redundant copy.
Both cable paths preserve target W through vecAdd3. Earlier changes at
+0x400, +0x1c54 and +0x2134 were paired vector register substitutions.
All 222 calls, dispatch entries and loaded bytes outside DoBehavior
remained unchanged. Strict NONMATCH reports 13,767 code and 119 table
bytes. No gameplay test. Next inspect shared gravity at +0x3934..3988.

## December 26 - grapple distance

Private active5851 reproduced trial5849. Splitting qWait and qRead
around the speed read gained 10 words at +0x3088..30bc, using the
shared helpers. DoBehavior now matches 3366/4501 words, fills 18,004
bytes and retains all 222 calls and the prior dispatch table. No other
loaded bytes changed. Strict NONMATCH remains at 13,809 code and 119
table bytes. No runtime test. Trials 5852-5856 splitting the horizontal
length left an empty FastArcTan delay slot at +0x3350 or tied baseline.
Next inspect the rotation and velocity after +0x3398.

## December 26 - grapple pull

Private active5839 reproduced trial5837. DoBehavior gained 15 words
(3356/4501) and still fills 18,004 bytes. Dispatch entry 36 now points
to retail +0x304c. All other entries and 222 calls unchanged, seven
dispatch differences left. Only byte outside the function that changed
was at 0x3d4020 in that entry. Prefer this version over trials 5832
and 5835 which loaded the acceleration adjuster twice. The shared
vecFromBits did not hold vf4, so the destination transfer uses the
single retail qmtc2. Next check +0x3088 through +0x30bc scheduling.
Strict NONMATCH remains at 13,844 code and 119 table bytes. No runtime test.

## December 26 - DoBehavior turn damping

Private active5823 reproduced trial5821. Pinning the damping input to
$f13 matches the retail load at +0x2eb0. Only its multiply at +0x2edc
also changed. All 222 calls, dispatch entries and loaded bytes outside
DoBehavior stayed unchanged from active5776. The function fills its
18,004-byte slot with 3341/4501 words matching. Strict check still reports
13,905 code bytes and 120 table bytes different. Seven functions remain
below 98%. No gameplay test.

Trials 5801-5819 did not improve taper, teleport or shared turn logic.
The teleport vector copies cost two words and merging the acceleration
reads shifted intervening calls. Next inspect grapple pull at +0x3040.
SetCollDamIn stores the entire momentum vector, so keep W initialized.

## December 26 - slope and flattened interaction

bs5779 probe(5) with the direct 0.6f transfer, origin store and volatile acceleration retained fall alignment, but bv5782/85 found the compiler merged away GET_FLATTENED at +0x2674. bs5787 test(1) recovered overall size using vecStoreZeroAsm there. bs5788 slope(8) was three object words behind active5776. No promotion. bv5789 shows SetCollDamIn is already two words late because the vector is loaded via a global address instead of the stack. Next check the origin of the stack copy at +0x2248 before changing that load.

## December 26 - active5776 normal and swing fall exact

bs5771 snapshots gravity before setting fallMotion. bs5773 #25 keeps the second AccelDeltAng damping intermediate in f20 and scales adjustment in f13. bv5775 asserted all 153 words from +0x2348 up to +0x25ac match retail, including death fall. No other code or table changes, all 222 call targets preserved. active5776 reproduced trial5774 at 3340/4501 (+5) in 18004 bytes. Strict NONMATCH 13906 code and 120 table bytes. bs5777 scale and limit variants tied. The shared cap still differs at +0x4178..418c. No gameplay test. Next inspect the four-instruction displacement at the preceding collision call.

## December 26 - active5769 death fall exact

bs5760 #33 moved the motion pointer calculation to the VecLimitLen2 delay slot and aligned Delt and RotateAroundCG. active5763 gained 24 words. bs5764 expanded behaviorLen2 to load damping after qWaitRead. bs5766 read gravity before storing the limited vector. bv5768 asserted the entire 61-word death-fall range +0x24b8..25ab equals retail. Both trials changed only that range, preserving all dispatch entries and 222 call targets. active5769 reproduced 3335/4501 (+40) in 18004 bytes. Strict NONMATCH 13919 code and 120 table bytes, 399 compiled, zero retained. No gameplay test. Next check normal fall at +0x2488..2490 and the shared cap at +0x4188.

## December 26 - active5755 separate fall calls

bs5744 #25 restored RelativeZComponent at +0x24a0. bs5748 #26 removed the extra GET_HIT pointer copy. bs5752 #3 also placed the cap multiplier in f3. bv5754 verified trial5753 restores the retail call at +0x24a0 with the previous 221 call targets still in order. Both 50.f paths initialize f1 in the branch delay before +0x4188. The 11.f path loads f1 before falling through. Only +0x2480..25bc and +0x4188/418c changed in code. Dispatch entries 22, 118 and 144 now match retail, eight offsets still differ. active5755 reproduced 3295/4501 (+26) at 18004 bytes. Strict NONMATCH 14069 code and 120 table bytes, 399 compiled and zero retained. No gameplay test. Next defer the death-fall s0 calculation from +0x24e0 to +0x2574 to align the two Delt calls.

## December 26 - active5737 swing fall rotation

bs5725 #9 pinned the 18.f slope rate and moved the swing speed after the target. bv5727/28 verified s0 holds behavior across JumpTranslation, f1 is initialized after the call, and the 0x394c path uses both factors. active5729 recovered 22 words and corrected dispatch entries 6 and 44. bs5733 #2 then exposed the first scale and pinned acceleration and damping constants. bv5735 verified the first rotation matches and only +0x2400/2418 differ in the second (f14 rather than f20 holds the intermediate). bs5736 tied. Both links preserved 221 call targets and all other loaded bytes except those two dispatch entries. active5737 matches 3269/4501, 11 dispatch offsets differ. Strict NONMATCH 14159 code and 123 table bytes, 399 compiled, zero retained. No gameplay test. Next examine the death fall entry at +0x24b8.

## December 26 - active5720 ledge direction

bs5712 extra transfer oversized. bs5716 shared vecSub3 and vecSub3Free lost vf2 allocation. bs5717 #1 pins only the retail vsub.xyz and uses shared loads and vecToGpr. bv5719 verified trial5718 changes +0x398c..3998 only, loading wall into vf1 and grab into vf2 and subtracting wall from grab, preserving grab W. Same dispatch table, call targets and all other loaded bytes. active5720 reproduced 3240/4501 (+3) in 18004 bytes. Strict NONMATCH 14275 code and 125 table bytes, 399 compiled and zero retained. No gameplay test. Next examine the shifted run at +0x2370 in normal fall.

## December 26 - throw and ledge alignment

bv5704/06 confirm sharing acceleration before the throw branch moves the skid tail from +0x3950 to +0x44f8, shifting the intervening states. bs5707 shared destination and bs5708 local throw changes tied at best. bv5709 shows retail starts LEDGE_GRAB one word earlier with lq and qmtc2 for idealGrabPos, then rejoins at +0x399c. bs5711 restoring that transfer plus sharing acceleration was at least one word oversized. Retain active5696. Next test the ledge transfer with the throw path using separate speed loads and inspect code at +0x3988.

## December 26 - skid gravity merge

bv5698/99 showed that pinning motion to s0 introduces a copy into s1 at +0x2a90. bs5697/5700 tied the 3044-word object score. bv5702 confirmed direct AddGravity (bs5701 #25) aligns ApplyTaper, but merges into +0x3970 and starts IDLE_TO_POS one word early. #65 exceeds the slot by two words. bs5703 factoring the speed and acceleration did not improve the direct call. Retain active5696. Next check the other side of this merge near +0x3970 for a way to isolate the skid call.

## December 26 - active5696 skid to position

bs5693 #5 uses the existing vecStoreZeroAsm and vecStoreZero helpers, pins the 54.f coefficient and preserves the gravity adjuster load. bv5695 verified trial5694 changes only +0x2a50..2b20, with the same dispatch table and call target sequence. bc1fl clears behavior in its taken delay slot, and the other path clears taper then behavior. The grounded path loads the speed factor in the branch delay before +0x3950. active5696 reproduced 3237/4501 (+5), 18004 bytes. Strict NONMATCH 14280 code and 125 table bytes, zero retained, 399 compiled. No gameplay test. Next inspect the remaining one-word shift at ApplyTaper and the copy from v0 to s0.

## December 26 - DoBehavior fall paths

bv5679 on active5652 found 13 dispatch offsets differing. Three displaced exact runs are +0x2370 (17 words, +3), +0x24e0 (19 words, -2), +0x2a98 (20 words, +2). bv5681/82 confirm both fall calls branch to the same speed cap in retail. bs5683 explicitly loading the scale along all three paths and varying the motion pointer scored 3037 at best versus 3040 object words. No promotion. Next target the two extra words before +0x2a98 independently of the fall merge.

## December 26 - mine list address split

sv5669 confirms retail keeps the upper half of 0x26fa38 in s3. sp5671 typed rows tied. sp5673 #4 using Paths + 0x3f8 for the count and an independently named mineLists alias for the entries matched +0x400 but lost +0x3c0. trial5676 verified 32 differing words, 77 versus 78 differing bytes, same 16 calls. No alias added for a word tie. sp5677 pinning the table pointer tied. restore5678 rebuilt the shared GameController source privately and verified all loaded segments against active5652.

## December 26 - resurrection switch alignment

sp5663/sv5664/66 compared the 992-word node variant with active5652. +0x60 is a branch destination change. The first missing word is a lui folded into the branch delay at +0xdc, then loop alignment loses the nop at +0x12c. The node sentinel branch also becomes beql. sp5665 deathmatch pointer changes tied at best. sp5667/sv5668 dropping the first node pointer pin restored 993 words but changed the three spawn branch targets and scored 43 differences. Keep active5652. Next investigate the Paths address at +0x3c8 independently.

## December 26 - home-base and node selection

sv5658 shows retail shifts the base index after loading allYourBaseGameData, but the node index before the address low half. sp5659 explicit base offsets cost at least one match. sp5660/61 separating both volatile node reads shortened the function and moved code from +0x60. Of 256 combined sp5662 variants, 172 were 992 words and 84 kept 993 words, at best 33 differences. Keep active5652. Next compare the early +0x60 path in a 992-word variant to see which address was shared.

## December 26 - resurrection rotation scheduling

sv5653 confirms only vmaxw and the cy * sz multiply remain reversed in +0x8e0..964. sp5654/56 tested the six adjacent assignments with sxsy before ay. Moving vecOne before the cy store cost at least eight matches. sp5655 moving ay down through the rotation setup and varying pins never matched that pair. sp5657 matching the home-node read style to the home-base path tied at best. Retain active5652. Next inspect the shifted index at +0xbbc on the home-base path.

## December 26 - active5652 resurrection direction

el5644/46 combined roster changes failed to recover the EndGame header base. sv5647 and sp5649 isolated the direction load. Native sp5651 tied at best. Shared vecLoad cannot bind volatile s128, so trial5650 uses one retail VU0_ASM lqc2 with frame.direction as the volatile memory operand. Only +0x8fc and +0x900 changed, exchanging independent neg.s and swc1. All 16 calls unchanged and no other loaded bytes changed. active5652 reproduced the 3972-byte function at 961/993. Strict NONMATCH 14290 code bytes, 125 table bytes, 399 compiled, zero retained, 18 tables. No gameplay test. Next inspect vecOne versus the cy*sz multiply at +0x918.

## December 26 - EndGame deleted-player row

Pre-loop CSE insn 478 adds 120 to pseudo 236, while 498 adds 40. el5637/38 sharing the team row tied neither base and cost at least four words. ev5640 confirms s4 is loaded on both paths at +0x1b8/1e8, survives strcpy and is used at +0x268/290. el5641/42 sharing the teamPlay pointer removed the two instructions at +0x274/27c because s7 still points at counts. el5643 pinning that count pointer did not restore alignment. Keep active5627. Further work needs to address the s7 allocation in the live player path together with this deleted-player change.

## December 26 - EndGame optimizer trace

ed5633 (-da) shows loop insns 4469 and 4473 hoist both addresses. In cse2, pseudo 397 becomes pseudo 298 minus 120, and greg keeps 298 in s7. el5635 introducing the header earlier through deleted-player columns failed to recover +0x140 and changed slot size in most variants. el5636 separate count symbols did not recover +0x140 either. Neither source pattern installed. Keep active5627. Next inspect the pre-loop CSE for original insn 478 and whether the deleted-player count can use the same row pointer as its index without creating a separate count base.

## December 26 - EndGame team write

el5628/29 #17 removed the a2 pin on resultTeams and matched +0x330/334, but changed the loop setup starting at +0x13c and delayed the mpGameOverData base load to +0x348. Total rose from 24 to 43. el5630..32 count and local pointer variants, direct versus builtin stores and call argument pins tied at best. Keep active5627. Next investigate why the hoisted base at +0x140 is numPlayers instead of the header by examining the compiler loop optimization dump.

## December 26 - active5627 EndGame player slot

ev5620 confirmed +0x310 addresses g_Hero. el5625 #25 keeps the slot across GetJuggSafeTeam and reloads its contents afterwards. Pinning the final cursor to a3 restored the explosion loop. trial5626 changed only +0x314 and +0x318, where the address low half now goes to a1 and the addition reads a1. All 15 calls and other loaded bytes unchanged. active5627 reproduced the 3796-byte slot with 925/949 matching words. Strict NONMATCH 14298 code bytes and 125 table bytes, 399 compiled, zero retained. No gameplay test. Next target the resultTeams destination at +0x330 with this new register allocation.

## December 26 - EndGame roster base addresses

ev5616 checked active5574. The winner copy accounts for six of 25 differing words, so at least one other word must improve even if it becomes exact. el5617 assigning both team-index bases to s4 and s7 caused at least 166 differences in the linked probe. el5618 changing one base at a time and el5619 changing the deleted-player count, row pointer and index types tied at best. Keep the reload after the index store. Next examine the address of resultTeams at +0x310 and its use across GetJuggSafeTeam.

## December 26 - ResetHero idle timing stores

rv5610/13 confirm the gadget equip logic matches from +0xbdc through +0xcf8. Retail stores idle timing pairs for indices 1, 3, 0, 2 in that order. rh5611/12 and rh5614 reordered the independent anim and timing assignments and varied volatile accesses. Best score tied 737, so keep the original stores. rh5615 tried direct and shared vector loads for both camera branches without improving +0xeb0/ed4. Keep active5574. For the next pass inspect the EndGame winner copy instead of repeating these permutations.

## December 26 - ResetHero first ray split

rv5605 shows the first axis load at +0x480 versus retail +0x468. rh5606 length extraction, field access and vector choices tied at best. Splitting down and up (rh5607/08) moved the first rotation two words early even in 4104-byte variants with 432-byte frames. Best split scored 495 versus 737. rh5609 permutations of the five vector references tied at best. Retain active5574. Next look outside this ray for independent gains, especially the zeroing and equipment code after the final rotation.

## December 26 - ResetHero collision base

rv5598/5601 traced the spawn offset through SwitchArmor2. Retail uses s3 for the offset, s5 for HeroSave, s6 for push and s7 for ip. The compiler uses s2, s3, s5 and s7 respectively. rh5600 byte induction scored 735 versus the 737 object baseline. Verified CollOutput + 0x30 equals CollOutputPush at 0x239770 and ip is at +0x20. Direct CollOutput.push grew the slot by 8 bytes. rh5602/04 tested sharing those addresses with different start and origin allocations and tied at best. Do not install pointer subtraction across fields. Keep active5574. Next isolate the ray at +0x4d0 where retail extracts vf2 before storing through s3.

## December 26 - ResetHero spawn and gadget loops

Keep active5574 (734/1026 linked). In isolated object tests rh5590 tied the 737-word object baseline at best with changes to the partner loads and registers. Moving the position scratch into the caller added 16 bytes for both paths (rh5593) or 8 for armor alone (rh5594), exceeding the 4104-byte slot. rv5595 confirmed the first snapshot swaps a1 and v1. Reusing the second loop scored at most 731 with the original size and frame (rh5596). Indexed loops with pinned counter or pointers tied at best (rh5597). No candidate installed. Investigate the lifetime of the loop's byte offset across SwitchArmor2 and the later collision calls.

## December 26 - rotation scheduling follow-up

Retain active5574. ab5576/77 permutations of the third rotation products and temporary stores tied at best. ab5579 moving the second rotation cosine transfer and zero initialization regressed to at least 61 differences. av5580 shows the first rotation cx * cy delayed from +0xe0 until +0x104. ab5581/82 reordering the packing and moving the z2 conversion did not beat 56. Do not reuse ab5581 orders without checking that cz uses the original cy. No production changes. Next inspect the ResetHero branch destinations and first divergent calls against active5574.

## December 26 - RelativeZAngle final rotation

Active5574 reproduced trial5571. ab5570 #351 moved the independent negation and two rotation products. Only +0x564, +0x568 and +0x58c changed, with the identical instruction multiset. av5572 checked f5 feeds f17 and f4 is consumed by f21 before reuse. Three calls, slot size 1664 and other loaded bytes unchanged. RelativeZAngle now matches 360/416. Strict NONMATCH reports 14299 code bytes and 125 table bytes. No gameplay test. ab5573 tied. gc5566 could not isolate the two late options reads from the earlier scoring changes. Next inspect the third rotation at +0x45c..48c.

## December 26 - controller elimination and scoring

Retain active5533. gc5551/53/55 tried different lifetimes for DROPPED and WAIT_FOR_RESURRECT, connection and death checks. The compiler hoists 148 instead of 155 when 153 is forced out of s8. gc5557 kill declarations tied. gc5559 late options pins disrupted earlier blocks. gv5562 showed gc5560 #17 pinning team IDs to t1 moves options to t2 and kills to t3. gc5563 #37 got the last region from nine differences to seven but increased scoring from 22 to 38. No promotion. For another pass inspect the two regional improvements independently of the team ID pin. No source or linked changes.

## December 26 - shared turn and controller addressing

Keep active5533. Bolt crank bs5538 #10 gained one masked word but trial5539 tied at 3232/4501 after linking. bv5540 showed changed branches from glove, pullshot, grapple and bounce. bs5541 combining argument multiplies tied that trial at best. EndGame ev5542 confirms 19 roster differences plus six winner differences. el5544 linked header-relative row indexing variants, none below 25. UpdateGameController gv5546 confirms 37. gc5547 changing the first loop to strict less-than lost two words of length, shifting nearly the entire function. gc5548 pinning options to t3 within the scoring block increased differences to at least 65. Next inspect the controller state comparisons at +0xdac through +0xe84, particularly the lifetime of 155 vs 153.

## December 26 - shared motion stores

Active5533 reproduced trial5531. bs5530 #1 shares setSinkSpeed between swim and quicksand, and halt between the ZeroVec and zero motion paths. Separate vector loads plus a shared halt store prevent GCC adding a word near +0x8fc and alignment nop near +0xd28. bv5532 confirmed all 221 calls unchanged, both branch delay loads, the Z write, lava call and zero stores. Only other loaded bytes changed were 0x3d4178 and 0x3d417c, restoring dispatch entries 122 and 123 to retail. 13 differing DoBehavior targets remain. Gain 14 words and 50 bytes to 3232/4501, 18004 bytes. Strict NONMATCH reports 14302 code and 125 table bytes. No gameplay test. bs5536 gravity argument variants tied at best. Next inspect bolt crank +0x455c and shared turn +0x45c8.

## December 26 - glide and ledge camera height

Active5513 reproduced trial5511. bs5510 #1 separates the height rate multiplication before Delt. bv5512 checked the 3.f ledge and 4.f glide inputs, scale and shared branch. Only +0x43c4, +0x43c8 and +0x43d0 changed, with the final multiply now exact. Same calls, dispatch and other loaded bytes. DoBehavior matches 3218/4501 words, 18004 bytes. Strict NONMATCH reports 14352 code and 127 table bytes differing. No gameplay test. Jump bounce bs5500/02/03/05 did not improve. Next inspect the quicksand motion pointer scheduling at +0x43f0 and death sink through +0x4500.

## December 26 - ledge traverse

Active5498 reproduced trial5496. bs5493 #2 uses vecSum3Self and reads the squared length between the two travel transfers. bv5495/97 verified +0x3c50..58 now exact, correct reciprocal square root inputs and zero check, unchanged calls, dispatch and unrelated bytes. Omitting the travelBits pin gave identical loaded segments. DoBehavior matches 3217/4501 words, 18004 bytes. Strict NONMATCH reports 14354 code bytes and 127 table bytes. No gameplay test. Vehicle gravity variants bs5480/81 added one word. Throw gravity and ledge entry bs5484 shifted alignment. Next inspect +0x3ce4..3d0c.

## December 26 - grapple pull vector

Active5478 reproduced trial5476. bs5475 #7 computes target minus the displaced hero position and sums the squared vector in vf1 with the unit in vf5. bv5477 verified the reciprocal square root, zero check and both paths. Changes confined to +0x3408..3450. Same calls, dispatch and other loaded bytes. DoBehavior matches 3214/4501 words in 18004 bytes. Strict NONMATCH reports 14361 code bytes and 127 table bytes. No gameplay test. bs5468/69 separate height delta trials grew the function. +0x3460..350c matches. Next inspect GRAPPLE_PULL_VEHICLE from +0x3510.

## December 26 - grapple entry

Active5455 reproduced trial5452 (+1 word). Active5465 supersedes it with trial5461 (+2 more). GRAPPLE_SHOOT reads turn speed before setting the limit. GRAPPLE_PULL uses direct hero fields and computes distance before storing the unit vector. bv5462 checked the speed test, division, 221 calls and dispatch equivalence. Only byte outside DoBehavior changed at 0x3d4020, entry 36 moved from +0x303c to +0x3048 (retail +0x304c). bs5464 variants tied at best. Now 3213/4501 words, 18004 bytes. Strict NONMATCH reports 14367 code bytes and 127 table bytes. No gameplay test. Next inspect +0x32fc onward.

## December 26 - collision loop through pullshot

Retain active5430. +0x2850..29c4 matches. Reject trial5435 despite one net word gained, since it checks count twice and changes +0xd14..d9c. Single-check loop bs5437 saved two words and shifted later cases. bs5439 #19 with skid gravity restored size but lost 73 words. Teleport bs5441/42/44 tied at best. Pullshot bs5447/48 sharing the acceleration read removed one to four words. Pairing with the explicit teleport vector copy in bs5449 lost at least 105 at equal size. Next inspect the grapple turn from +0x2ee0, especially ways to keep its argument setup separate from pullshot.

## December 26 - planar walk speed

Active5430 reproduced trial5428 (bs5427 #19). Planar walk selects between speed values and reads the modifier into f1 after FastArcTan. Near-target branches set stick strength alongside the corresponding rotation. bv5429 checked both stores, table offsets 8 and 24, unchanged calls, dispatch and loaded bytes outside DoBehavior. Changes confined to +0x2738..2848. Now 3210/4501 words, 18004 bytes. Strict NONMATCH reports 14376 code bytes and 127 table bytes. No gameplay test. Next inspect +0x2850 onward.

## December 26 - walk distance

Active5420 reproduced trial5418. bs5417 #1 stores the planar length vector before extracting its scalar. bv5419 confirmed only +0x2714 and +0x2718 changed, both now retail. Calls, dispatch and other loaded bytes unchanged. DoBehavior matches 3205/4501 words in 18004 bytes. Strict NONMATCH reports 14390 code bytes and 127 table bytes. bs5413 hit pointer and bs5416 walk angle trials did not improve. Next inspect +0x2720 through the second FastArcTan at +0x27bc. No gameplay test.

## December 26 - rail attack and fall alignment

Keep active5390. The rail clamp and slope probes through bs5402 did not improve the word count. In bs5406-5408 the direct 0.6f bit transfer saved six words overall, but shifted downstream code. An explicit slope-slide AddGravity recovered the size and lost 81 matching object words (bs5407 index 34). Register variants in bs5410 did not improve the normal fall path. Retail calls RelativeZComponent at +0x24a0. The compiler branches into the death-fall path at +0x2590 instead. Next examine the shared limitFallSpeed inputs in both cases together.

## December 26 - ramp turn and rail switch

Active5390 reproduced trial5387. A single acceleration read for the ramp turn and ordered start/finish conversions for the rail switch recovered 20 words and 70 bytes. Checked the switch timer, after-minus-before height delta, XY stores and rise update. Changes confined to +0x1968..1b14. Calls, dispatch and other loaded bytes unchanged. DoBehavior matches 3203/4501. Strict audit reports 14398 differing code bytes and 127 table bytes. Unit-vector and slope variants bs5378-5382 lost alignment. Next inspect the rail clamp and non-switch path from +0x1b38.

## December 26 - grind gravity and path lookahead

Active5370 reproduced trial5368. Loaded motion before gravity and initialized the path segment after copying the position. All eight changed words at +0x13c0..13d0, +0x1470, +0x1474 and +0x1490 now match. Calls, dispatch and other loaded bytes unchanged. DoBehavior matches 3183/4501. Strict audit reports 14468 differing code bytes and 127 table bytes. Earlier vertical loads for FastArcTan in bs5372/73 ran two words long. Path count and unit vector variants bs5374/76 did not improve words. Next inspect path node indexing at +0x17a8 and the angle after +0x1830.

## December 26 - grind speed threshold and direction

Private active5349 and active5360 reproduced trials 5346 and 5358. Inlined the two remaining single-use helpers. Checked the direction products, angle transfer, square root wait/read and speed comparison branch at +0x1308. Combined gain of 14 words and 54 bytes. DoBehavior matches 3175/4501 words. Calls, dispatch and other loaded bytes unchanged. Strict audit reports 14492 differing code bytes and 127 table bytes. Next inspect gravity at +0x13c0 and the path step from +0x1470.

## December 26 - grind particle velocity

Private active5341 reproduced trial5339. Directly packed the horizontal components with zero Z and W before the vertical random speed and gravity updates. Checked both products use the original speed, and the 3 and 5 bounds use the same rate and adjustment. Changes confined to +0x1018 through +0x1110. Calls, dispatch and other loaded bytes unchanged. DoBehavior matches 3161/4501, up 12 words and 46 bytes. Strict audit reports 14546 differing code bytes and 127 table bytes. Next check the grind movement path after +0x1240.

## December 26 - charge collision sphere

Active5324 reproduced trial5322. Removed the advance register pin and loaded the origin before storing the scaled motion. Five instructions changed between +0xcc0 and +0xcd4. Net gain of one word and three bytes, with calls, dispatch and other loaded bytes unchanged. DoBehavior matches 3149/4501 words. Strict audit reports 14592 differing code bytes and 127 table bytes. Teleport and glove trials 5307-5314 and collision loop 5318 did not improve alignment. Next inspect the charge lean and subsequent handlers from +0xda4.

## December 26 - surface swim motion

Active5304 reproduced trial5302. Ordered angle transfer, 5.5f multiplier, paired products and vecStoreZero recovered 17 words and 74 bytes. Verified both idle stores, the trigonometric lanes and the paired register change at +0x1058. Calls, dispatch and other loaded bytes unchanged. DoBehavior matches 3148/4501. Strict audit reports 14595 differing code bytes and 127 table bytes. Explicit shared buoyancy/quicksand exit bs5289 lost alignment. Next inspect the states after SurfBob at +0x830.

## December 26 - bubble velocity

Active5277 and active5285 reproduced trials 5274 and 5283. The zero-length path now clears XYZ while retaining offset W. Checked the nonzero scale and particle arguments, including color in $6. Net gain of ten words and 39 bytes. DoBehavior matches 3131/4501 words. Calls, dispatch and loaded bytes outside the function stayed unchanged. Strict audit reports 14669 code bytes and 127 table bytes differing. Next inspect the timer and buoyancy code after +0x418.

## December 26 - drowning bubble offset

Private active5270 reproduced trial5268. Used the swim case's 0.4f bit pattern and shared matrix and vector helpers, including the direction copy before reciprocal square root. Removed the single-use behaviorTransform helper. DoBehavior gained 13 words and 64 bytes (3121/4501 words). Three other register changes at +0x1b78, +0x1c54 and +0x2ce8 were paired writes and reads. Calls, tables and other loaded bytes unchanged. Strict audit reports 14708 differing code bytes and 127 table bytes. Next inspect bubble velocity and up impulse from +0x354.

## December 26 - underwater taper speed

Active5256 reproduced trial5254. Localized the stored-length calculation to the drowning and electric death case, using vecLoad before vecOne and retail $f0 for deceleration. Only +0x23c through +0x26c changed. Net gain of four words and 19 bytes, with unchanged calls, dispatch and other loaded bytes. DoBehavior matches 3108/4501. Strict audit reports 14772 differing code bytes and 127 table bytes. Shared helper trial5249 lost matches. Water hit load variants 5237-5241 exceeded the slot or tied. Next inspect the joint offset vector construction at +0x2f8.

## December 26 - water hit speed limits

Active5235 reproduced trial5232. The shared waterHitLimit helper computes the same flattened planar speed times 0.92 for both hit states. Linked gain of 12 words and 46 bytes, confined to +0x160..180 and +0x1e0..200. Calls, dispatch and other loaded bytes unchanged. DoBehavior matches 3104/4501 words. Strict audit reports 14791 differing code bytes and 127 table bytes. The scale parameter variant (5234) lost matches. Late turn, fall rate and sink variants 5213-5225 failed to improve overall alignment. Next check moving the motion read before the temporary length store at +0x174 and +0x1f4.

## December 26 - bounce angle and acceleration

Private active5205 and active5210 reproduced trials 5203 and 5208. Expanded the bounce calculation locally using shared helpers, then used retail $f0 for the acceleration rate. The two earlier zero-lane register matches changed, but the lanes remain zero. Net gain of five words and 30 bytes. DoBehavior matches 3092/4501 words. Calls, dispatch and other loaded bytes unchanged. Strict audit reports 14837 code bytes and 127 table bytes differing. Next check the two-word shift into applyTurn at +0x3e6c.

## December 26 - jump bounce

Private active5195 reproduced trial5193. Using wordsMergeLowNew for the two zero lanes changed only +0x3da0 and +0x3da8, both now exact. Calls, tables and all other loaded bytes stayed unchanged. DoBehavior matches 3087/4501 words. Strict audit reports 14867 differing code bytes and 127 table bytes. Ledge cross and scale variants bs5182-84 ran long, and combining with a shorter bounce path in bs5191 lost alignment. Next inspect angle and thrust scheduling at +0x3dac in behaviorGrindVector's bounce call.

## December 26 - ledge traversal

Active5172 and active5179 reproduced trials 5170 and 5176. Loaded the wall before the grab position and bound the left traversal state to retail $3 after Turn. Combined gain of six words and 20 bytes in DoBehavior (3085/4501). Calls, dispatch and loaded bytes outside DoBehavior stayed unchanged. Strict audit reports 14869 differing code bytes and 127 table bytes. Explicit radial copy in bs5160 exceeded the slot by one word. Shared acceleration and direct gravity variants bs5166/5167 lost alignment. Next inspect behaviorCross and behaviorScale from +0x3b40.

## December 26 - grapple vehicle

Active5158 reproduced trial5156 from HeroBehavior.cpp. Computing vecOne before gravity as an ordinary local produced identical loaded segments to pinned trial5152. Four other register changes were paired producer/consumer renames. Calls and dispatch stayed unchanged. DoBehavior gained four words and 14 bytes (3079/4501, 18004 bytes). Strict audit reports 14889 code and 127 table bytes differing. Earlier target pointer loads in bs5145 lost words and normalization variants bs5147/5149 tied. Next inspect the zero-length cable branch at +0x35c8.

## December 26 - grapple pull

Follow-up active5144 reproduced trial5142. Using vecLowFloatOrdered for sine restores the retail multiply at +0x33e0. The changed instructions still pack cosine in the low word and sine in the high word. Calls, table and other loaded bytes are unchanged. DoBehavior now matches 3075/4501 words, with 14903 code bytes and 127 table bytes differing across Guber. Next check the target pointer load at +0x33d4 and the stack vector at +0x3404.

DoBehavior uses wordsMergeLowNew and an unpinned radians local in GRAPPLE_PULL. Trial5137 changed six words at +0x33b0 through +0x33c8, all to retail. Calls, dispatch entries and loaded bytes outside the function stayed unchanged. Private active5139 reproduced the trial from source at 18004 bytes with 3074/4501 matching words. Strict audit still reports 14904 differing code bytes and 127 differing table bytes. Seven functions remain below 98%.

## December 26 - jump branch checks

Keep active5093. tv5115/16/17 confirmed RelativeZComponent one
word early with the threshold correctly initialized after the call.
ts5118 statement expressions lengthened the path. ts5119 separate
distance and speed guards tied. tv5120/21 show the flip-jump
argument setup shifts FastDiffRots by one word, then both paths
align at +0x5ccc. ts5122 exit and modifier variants tied at best.
tv5123 and ts5124 checked the bailout and bounce conditions.
Direct fall, timer locals and width changes did not improve the
3965 object matches. No production edits.

## December 26 - glide and skydive

tv5104/05/08/12 show the GLIDE case starts one word late and the
pad calls two late, but all calls from +0x4efc to +0x51b8 align.
ts5106 idle argument order tied. ts5107 sharing the drop and ledge
exit lost three words. ts5109 combining fall ledge and grind lost
six. ts5111 moving grabLedge to GLIDE lost 19. ts5114 explicit
walk vtable loads shifted the jump case. Keep active5093.

## December 26 - stuck-player rotation and collision

Keep active5093. tv5095/97/98 and tv5100 show the quarter-turn
constant hoisted to +0x4bb0 and MB_randRot three words early.
The collision call is two words early. ts5096 angle and vector
pins and ts5099 explicit wind and reach constants lost or tied.
ts5101 probe stores, direction reuse and collision arguments tied
at best. tv5102 measured the size changes. ts5103 pairing opposite
one- and two-word changes recovered the size but peaked at 3962
object words vs 3965. No production edits. Next inspect the glide
checks after +0x4e24 independently of the stuck-player loop.

## December 26 - active5093 Transitions landing

ts5090 #19 removes the trial register pins. Ordinary zero local
before PlayJumpLandSound and loading both vectors before clamping
recovered four words and 18 bytes. tv5092 checked both Z clamps,
stores and the health test. active5093 reproduced trial5091 from
live HeroTransitions.cpp. tv5094 verified 17 changed words from
+0x47e0 through +0x4824, same call order, identical 154 dispatch
entries and unchanged outside LOAD bytes compared with active5065.
Transitions matches 3963/6611 words, 2648 differ, 26432 bytes.
Strict NONMATCH 14921 code bytes, 127 table bytes across 18 tables,
399 compiled and zero retained. Seven below D29. No gameplay test.
Use active5093 next. Inspect the random rotation near +0x4c04.

## December 26 - surf and crouch alignment

Keep active5065. tv5067/68/70/71 traced the one-word shift at
IDLESURF to the mission loop exit and the shared virtual call.
ts5069 bounded countdown lost at least 18 object words. ts5072
and ts5074 reversing the stick/timer checks and changing vector
zero construction shifted the later code even at the same size.
tv5075/77 and ts5076/78 checked CROUCH and PULLSHOT together.
Testing previousState first gained eight words in the local bin
but lost 240 overall. Alternate pullshot exits did not restore
alignment. No production source changes.

## December 26 - active5065 Transitions respawn countdown

ts5061 #94 and trial5062 recovered 51 words by reading isLocal
at both countdown decisions, keeping the initial game type in a0
and publishing D_220D40 before checking the timer. tv5063/64
checked the local-player branch at +0x1400 and the earlier
countdown path. No pinned value is needed across a call.
active5065 reproduced the candidate from live HeroTransitions.cpp.
tv5066 checked identical outside LOAD bytes, the same 154 dispatch
targets, 48 groups and unchanged call sequence against active4895.
Only 84 words in +0x1088..+0x1408 changed. Transitions 3959/6611
matching, 2652 differing, 26432 bytes, 12 bytes under slot.
Strict NONMATCH 14939 code and 127 table bytes across 18 tables.
399 compiled, zero retained, 392 pass D29. No gameplay test.
Use active5065 as the next baseline. ts5055 shared state exits
overflowed and ts5056 changing localPlayer alone tied at best.

## December 26 - shared fall speed limit

bv5042 and bv5044 show the +0x24a4 branch to the shared call at
+0x2590. bs5043 argument pins tied or removed two to six words.
bs5045 delaying the death fall motion pointer after VecLimitLen2
overshot by one word or lost alignment. trial5048 linked the
explicit adjuster variant 29. bv5049/50 confirmed only +0x4188,
+0x418c and +0x4190 changed and all three regressed. The same
221 calls remain. bs5051 f3 speed scale variants lost at least
two object matches. restore5052 rebuilt the production source and
verified every LOAD identical to active4895. No promotion.

## December 26 - controller score loop and elimination

gv5030/31/34/37 compared active4895. UpdateGameController still
has 37 differing words (6 pad, 22 scoring, 9 elimination and
options). gc5032 direct less-than pad loops shifted later calls.
gc5035 separating dropped and waiting state constants lost at
least 11 words. gc5036 explicit option and settings pointers lost.
gc5038/39 and gc5041 tested team ID and client array addressing.
gc5041 #19 had 39 differences. #21 matched both later options
accesses but raised the score loop to 38 differences. Keep the
production source. Avoid repeating the array pin combinations.

## December 26 - collision stack and spawn scoring checks

Keep active4895. rv5005/08/10 pinpointed the second partner position
at sp+192 vs retail sp+144 and the final collision ray temporary at
sp+208 in retail. rh5006/07 storing the final upward axis in a prior
local or the top endpoint lost matches or exceeded 4104 bytes.
rh5009 second square reuse and vf pins tied. rh5011 separate caller
locals cost 16 bytes. rh5012/13 scope and inline changes and rh5014
delayed ray pointers did not beat 737 masked words. Check mpIndex
before changing any ray pointer pins.

sv5019 confirmed 34 linked differences in GB_GetResurrectionSpot.
sp5021/29 separate first-player reads and cursor pins did not fix
+0xc3c. sp5025 probe 66 tied on words but sp5026 shows it moved
the high load to +0x3d0. sp5027 combining the typed mine table
with the player loop lost at least 67 words. Keep Paths unchanged.
RelativeZAngle ang4985 and ab4987/88 product, entry and second
rotation variants tied at best (57 words). No source edits promoted.

## December 26 - EndGame linked batch checks

el4979.py uses ee-ld -R with the private ELF symbols and retail
GP derived from g_NW_GameOptions at +0x128. It reproduces all 25
linked mismatches at the same offsets as ev4967 for probe zero.
Score only the first 949 words, then separately check size and the
full link before promotion (the section includes alignment).
All eight masked ties in eg4970 still differ by 25 after linking.
el4981 paired header-relative stores and el4982 independent bases
for the live path also failed to improve. Avoid repeating the
base alias variants. Keep active4895.

## December 26 - dispatch and team-count probes

Keep active4895. ts4966 splitting the glove attack jump gained
one object word but overflowed by four bytes. Do not reuse the
returnToIdle variant for Walloper (different transition flag).
ev4967 confirmed 25 linked differences in EndGame, 19 through
+0x380 and six around +0xdec. eg4968/69 changing the team index
store to a header-relative access with a pinned or ordinary base
disrupted the earlier loop. eg4970 separate count base at +0x78
did not beat the 21 masked object differences. Check linked
addresses even on object ties. No source changes from these probes.

## December 26 - merged master integration build active4959

Isolated root4947 uses origin/master e0b205f plus the five Guber
source edits and the shared working tree's eight YAML slot moves.
This does not verify unmodified master. Keep those moves separate
from Guber edits and coordinate with the game root owner. All 18
Guber tables belong under asm/build/data.data. The archive needs LF
for the old compiler, and absolute assembly includes must use the
isolated split output (otherwise weapons references stale D_3DB568).
merge4951 split and reb4958 elf passed. audit4959 reproduced 399
compiled, zero retained, all fit, 388 exact and 392 pass D29. Strict
NONMATCH 15132 code and 127 table bytes. Transitions is 12 bytes short.

check4961/62 compared all 399 slots and 18 tables byte for byte
against active4895. No merge regressions. Both 154-entry dispatch
tables have aligned targets within compiled code and retain all
retail case groupings (43 DoBehavior, 48 Transitions). Respectively
15 and 112 targets differ from retail. Transitions retains all 328
direct calls by target count. DoBehavior has 219 vs 220, one fewer
0x524b88 (shared RelativeZComponent). Not a runtime logic test.
Use root25 for ongoing probes and root4947 for integration checks.

## December 26 - controller and resurrection checks

view4930 compared active4895 with retail. gc4933 direct local hero
count bound cut two words, losing the aligned loop and exit. gc4935
hoisting DROPPED and gc4937 pinning WAIT_FOR_RESURRECT lost matches.
gc4939 #5 pinned the team array inside the score loop. This fixed
two late options accesses but cost 20 words in the loop itself.

sp4941 explicit node and base offsets lost at least two words.
sv4942 shows the controller address high half copied at +0x650
instead of +0x640 before the smart spawn loop. sp4943 settings
and controller pointer lifetimes tied at 34 words, 80 bytes.
No promotion. Next examine the score-loop invariant team flag load
and its relationship to the late options pointer before changing
the team array register again.

## December 26 - spawn index and RelativeZAngle scheduling

rh4914 moving count before CreateMoby kept the slot but lost 38
object words. Pinning the loop index to s3 grew ResetHero by 24
bytes. Passing the byte displacement into resetPartnerPosition
and separating the count limit from CollSphere_Fix tied at best.

av4915/17/20/23/26 checked RelativeZAngle against active4895.
ab4916/18/29 first matrix packing, ab4919/21 final rotation,
ab4922 trig stores and ab4925 cosine transfer all tied or lost.
ab4927 plain float zero reached 207 differing bytes but 58 words
vs 208 bytes and 57 words. Keep active4895 under D29. Next look
at the controller update and resurrection functions before further
angle scheduling searches.

## December 26 - first spawn ray and rotation register use

rv4900 shows matching rotation stores through +0x458. rh4901 moving
the helper body into ResetHero shrank the frame to 416 and shifted
all three rotations. rh4902 moby argument and rh4903 argument order
tied at best. rv4905/06 confirm the null inputMoby in s0 supplies
the row1 zero lane via s7 on both spawn paths. Retail uses t2 there
and s7 holds CollOutput.ip. rh4907 using the row2 packing pattern
for row1 recovered both pextlw operands but shifted all rotations
by two words. rh4908 #41 recovered their positions but lost 57
object words overall. rh4910/12/13 armor pointer, override yaw and
partner transfer trials tied or lost. Keep active4895. Next inspect
the retry counter initialization and array index together, since
both occupy s2 at different times where retail uses s2 and s3.

## December 26 - active4895 ResetHero second spawn ray

rh4892 #8 reads secondBot before assigning rayTop using vecLoadFree.
rv4894 confirmed both endpoints still add the moby position, and
only +0x934..954 changed. active4895 reproduced trial4893. ResetHero
734/1026 linked words (+2), 3217 matching bytes (+6), size 4104,
frame 432. Strict NONMATCH 15132 code bytes, 127 table bytes across
18 tables. 399 compiled, zero retained, seven below D29. No gameplay test.

rv4886 shows why CollLine_Fix is two words early. The hit path
rematerializes CollOutput.ip instead of using s7. rh4887 pinning
ip grew the function. rh4890 sharing the moby pointer did not help.
rv4896/98 first ray starts five words late and rejoins at +0x54c.
rh4897/99 endpoint load and scale changes tied at best. Next inspect
the first ray argument setup at +0x45c before changing its math.

## December 26 - active4885 ResetHero shadow plane

rh4881 #35 orders the Z read and gadget filter clear. trial4882
changed only +0xd80/84/88. active4885 reproduced 732/1026 linked
words (+2), 3211 matching bytes (+8), 4104 total, frame 432.
Strict NONMATCH 15138 code bytes, 127 table bytes across 18 tables.
399 compiled, zero retained, seven below D29. No gameplay test.

rh4877 callback and slot order, rh4878/80 camera offset transfers
and rh4884 earlier FPSCam_Init pointers did not beat that result.
Next inspect the second spawn collision ray before +0x970. The
call is still two words early and realigns by SetMobyObjectPtrToMe.

## December 26 - active4870 ResetHero ray endpoints

rh4863 #75 and rh4867 #0 linked identically (rv4869). Read the
upward squared length through vecToGprFree before starting qInvSqrt,
keep its 64-bit zero test, and build the endpoints in bot and top.
rv4865 checked both normalization paths. active4870 reproduced
trial4868 at 730/1026 linked words (+9), 3203 bytes (+33), 4104
bytes total, frame 432. Strict NONMATCH 15146 code bytes and 127
table bytes across 18 tables. 399 compiled, zero retained, seven
below D29. No gameplay test.

rh4861 axis storage grew by 16 bytes. rh4862 reusing top for the
axis lost matches. rh4871 downward copy variants and rh4875 idle
stores tied at best. rv4872 shows the next camera opportunities
at +0xe74 and +0xeb0, before the SphericalCenter branch.

## December 26 - active4859 ResetHero final collision ray

rh4855 #22 separates the down and up squared lengths, reuses
work.downLengthSq, and accumulates the up square like the second
spawn ray. rv4857 inspected the vf1/vf2 sequence and endpoint
stores. active4859 reproduced trial4856 after naming both outputs.
ResetHero 721/1026 linked words (+3), 3170 matching bytes (+7),
4104 bytes, frame 432. Strict NONMATCH 15179 code bytes, 127 table
bytes across 18 tables. 399 compiled, zero retained, seven below
D29. No gameplay test.

eg4840/42 local player and hero pointer pins near GetJuggSafeTeam
regressed or tied. rh4846/47 first gadget loop variants tied at best.
rh4850 sharing both length outputs with work shrank the frame to
416. Next inspect storing and reloading the upward axis before the
second qInvSqrt in resetFinalRay, as retail does at +0xb5c/+0xb88.

## December 26 - skid branch and team counts

bv4826 against active4825 corrects the earlier +0x2b04 note.
The active skid path branches to +0x394c at +0x2b08. Only the
direct AddGravity test bv4830 emits a call at +0x2b04. Its zero
stores fold into bc1tl and shift ApplyTaper through WallSloopMotion
one word early. bs4828/29/32/34/35/36 did not improve the whole
function. Keep active4825.

ev4837 confirms 25 EndGame differences. eg4838 trying a shared count
base and separate team store pointers tied at best (21 masked).
Next examine the actuator argument at +0x310 and the preceding local
pointer at +0x2ac independently of the count base. No source promotion.

## December 26 - active4825 DoBehavior sink gravity

bs4822 #5 swapped the two sink gravity factors. bv4824 compared
trial4823 to active4809, only +0x44ec and +0x44f4 changed. Both
loads now use retail registers. The other entries skip these loads.
active4825 reproduced 3068/4501 words (+2), 13229 bytes (+2), same
calls and dispatch. Strict NONMATCH 15186 code bytes, 127 table bytes,
18 tables checked. 399 compiled, zero retained, seven below D29.
No gameplay test.

bs4811 gravity pins tied at best. bs4813/17/18/20/21 tried sharing
the swimming and quicksand Z write. bv4819 shows GCC merging lqc2
at +0x44ac instead of keeping it in the +0x4b0 branch delay slot.
Separating those loads disrupted earlier offsets. Next investigate
the independent +0x2b04 gravity call vs retail branch at +0x2b0c.

## December 26 - active4809 DoBehavior grind direction

bs4807 selected bs4803 probe(87). The unit-speed grind attack packs
the sin/cos pair before the two retail stack stores and names the
damage source. Same score as trial4804 without its extra GPR pins.
active4809 reproduced trial4808 at 3066/4501 words (+2), 13227 bytes
(+6), same calls and dispatch targets. Strict NONMATCH 15188 code
bytes and 127 table bytes across 18 tables, 399 compiled, zero retained.
No gameplay test.

bs4797-99 tried the 0.6f lift as immediate bits, the original position
store, direct vs shared gravity and moving the swing speed. None kept
later blocks aligned while improving the full score. SLOPESLIDE starts
five words late, SWING_FALL three late, aligned again at +0x23d0.
Next investigate the gravity tail shared at retail +0x4500 vs +0x44f8.

## December 26 - active4792 DoBehavior grind attack

bs4788 #64 uses ZeroVec for the XYZ copy destination and removes
the overwritten position assignment. Checked all 16 ZeroVec bytes
at 0x2212b0 in retail and linked ELF. Both are zero. trial4789 and
active4792 agree at 3064/4501 words (+1), 13221 bytes (+9), same
221 calls and unchanged dispatch targets. Strict NONMATCH remains
15194 code bytes and 127 table bytes across 18 checked tables.
399 compiled, zero retained, seven below D29. No gameplay test.

bv4780/83/84 isolated two pre-div.s nops in MAGIC_TELEPORT to
assembly, absent from both compiler and compatibility output even
when moving half into the conditional. bs4782 and SLOPESLIDE bs4787
did not improve the word count. Next inspect the grind sin/cos
stack stores and remaining offset into SLOPESLIDE.

## December 26 - DoBehavior fall call sharing

bv4770/72 confirmed retail branches to +0x4188 after separate
RelativeZComponent calls, current FALL branches to +0x2590.
bs4771 moving fallMotion earlier cut four or six words. bs4773/74
explicit speed adjustment in all three paths usually added two
words. bs4776 changing the death fall AddGravity inputs reached
2870 vs 2873 baseline object words in slot. No promotion.
Next inspect the +0x870..0x9f4 region from bv4768/69.

## December 26 - EndGame roster and draw setup

ev4763/64 confirm the current s4 header is available after both
name paths but s7 points to the first count at header+120.
eg4765 simultaneous row and results pointers tied. ev4766 and
eg4767 checked the winner copy together with a separate local
hero lookup. No improvement over 21 masked / 25 linked differences.
Keep active4752. No changes to production sources.

## December 26 - Juggernaut loop scheduling

gv4760 shows settings loaded at +0x944 instead of +0x950 and
kills cleared at +0x988 instead of +0x96c. gc4759 explicit settings
loads and gc4761 initialization order tied at best. gc4762 #93
advancing names and frags with indexed clients and team IDs fixed
the two late options accesses but raised the score-loop differences
from 22 to 119. No promotion. Keep active4752.

## December 26 - UpdateGameController options lifetime

gv4754/55 verified active4752. Retail holds options in t3 and
the team IDs in t1. The current register assignment is reversed.
gc4756 forcing t3 across the team path usually adds two words.
gc4757 separate client and team array pointers and gc4758 split
elimination checks tied at best. Keep active4752. Next inspect
the timing of the g_NW_GameSettings load at +0x950 and the
kills initialization at +0x96c together.

## December 26 - active4752 elimination loop

gc4748 #3 uses v1 for candidate and state and a1 for the dropped
state constant. gv4750/51 checked the skip paths through +0xed0
and +0xed4, with one index increment each. Only the elimination
loop changed and all calls are unchanged. live4752 reproduced
trial4749, GB_UpdateGameController 1011/1048 (+11), 4192 bytes.
Strict NONMATCH 15203 code bytes, 127 table bytes, 399 compiled,
zero retained, 392 pass D29. gc4753 score-loop register variants
tied at best. The common options pointer still occupies t1 instead
of t3 in both the score and elimination paths. Use active4752.

## December 26 - RelativeZAngle first rotation products

av4737/39 show cx * cy at +0x104 vs retail +0xe0, with the
same inputs. ab4738 varied the z2 transfer and neighboring
VU transfers. ab4740 moved the entire upper pair after the
last zPair use. ab4741 moved sx * sz after the negation
product and tested the low pair helpers. None beat active4726
(57 words, 208 bytes). No source change. Avoid further variations
on the z2 transfer in isolation.

## December 26 - RelativeZAngle first rotation stores

av4733 shows retail transfers row0 at +0x16c and stores it at
+0x190. active4726 transfers it at +0x178 and stores at +0x1b8.
ab4734 tried the shared GPR stores and accumulator variants,
ab4735 varied operand widths and ab4736 moved the first two
stores relative to their consumers. Best remained 57 words and
208 bytes. Keep active4726. Look upstream at the product sequence
before +0x140 instead of further store-only changes.

## December 26 - RelativeZAngle second rotation

av4727 confirms the mtc1 at +0x294 is five words late. ab4728,
ab4731 and ab4732 varied the cosine transfer, product lifetimes,
zero initialization and trig stores. ab4730 tested the prologue
zero and hero pointer lifetimes. All tied at best (57 words,
208 bytes). No promotion. Keep active4726. The first rotation
remains the largest cluster, particularly +0x140..0x1b8.

## December 26 - active4726 RelativeZAngle

ab4723 #129 recovered the final add.s and swc1 order at +0x5f4
and +0x5f8. trial4725 confirmed only the last low1 merge needs
wordsMergeLowFree. No other instruction changed. The three calls
match retail. live4726 reproduced 359/416 (+2), 1664 bytes.
Strict NONMATCH 15224 code bytes, 127 table bytes, 399 compiled,
zero retained, 392 pass D29. ab4718/20/21 tried the first row
packing, trig stores and final products. Next check shared helpers
around +0x294..0x2ac. Use active4726.

## December 26 - ResetHero small-data relocation check

gp4706..13 checked SN assembler output. A small diagnostic getter
gets GPREL16 for the same u16 even in the same object as ResetHero.
All four mask reads inside ResetHero get HI16/LO16. For g_gameType,
the three noreorder loads get GPREL16 and three reorder loads get
HI16/LO16. Testing names and widths did not change this. Retail
uses gp outside delay slots at +0x1b8 and +0x568. Avoid further
declaration changes. rh4716 tested ray and loop pointer registers
without improving 721 object words. No changes to build settings
or source. Use active4702.

## December 26 - active4702 ResetHero final ray

rh4699 #33 reads the low 64 bits for the downward branch through
vecToGprFree. rv4701 verified qmfc2 before the store and matching
upper unit register use. live4702 reproduced trial4700 at 718/1026
(+1) in 4104 bytes. rv4703 confirms both armor mask reads still
expand to lui/lhu. rh4705 partner, mask and armor variants tied.
Strict NONMATCH 15232 code bytes and 127 table bytes, 399 compiled,
zero retained, 392 pass D29. Use active4702 for the next link.

## December 26 - Transitions shared call census

tv4690 counted 88 unconditional branches to retail +0x6680 (a2=1)
and 8 to +0x6684. active4679 has 69 to +0x6620 after a2 is set.
The walloper idle path supplies zero at +0x661c. ts4691 moving
ordinaryJump alone or with attackJump to glove reduced the slot
by 56..61 words or overflowed by 86..95. tv4693 shows calls from
+0x6288 through +0x65c4 aligned. ts4695 factoring the GET_HIT
death or targeting states did not improve the match. No promotion.
Avoid further global jump relocation without a plan to recover
alignment across the earlier cases.

## December 26 - shared transition calls

tv4680 ranked 96-word windows by alignment gain. +0x880 (+2),
+0x3280 (+1) and +0x2780 (+1) each follow a branch that sets a2
at the caller instead of branching to retail's shared +0x6680.
ts4684 grapple exit and thrust variants tied at best. ts4688/89
bounce, walk and spherical distance variants also tied. No promotion.
Next compare the shared state call at +0x6620 against retail +0x6680,
including the predecessor that sets a2 there, before more local edits.

## December 26 - active4679 bounce lengths

ts4671 #57 interleaves behavior squaring with the actual speed read
after qWait. ts4675 #47 removed five pins, keeping only behaviorSum.
tv4678 verified identical LOADs for trial4672 and trial4677, changes
confined to +0x2580..0x263c and identical dispatch to active4657.
live4679 reproduced trial4677 at 3908/6611 (+4), 26432 bytes,
frame 592. Strict NONMATCH 15236 code bytes, 127 table bytes,
399 compiled, zero retained, 392 pass D29. Explicit s32 bounce
with a low byte test shifted the following block in ts4670.

## December 26 - active4657 bounce camera

ts4652 moving the vector square into the callers tied. ts4654 #2
uses vecLoad for the bounce camera up vector. tv4656 confirmed only
the two loads at +0x265c and +0x2660 swapped. live4657 reproduced
trial4655 at 3904/6611 (+2), 26432 bytes, frame 592 and unchanged
dispatch. Strict NONMATCH 15252 code bytes, 127 table bytes, 399
compiled, zero retained, 392 pass D29. The boolean cast in ts4654
did not recover the CheckWall sequence. Inspect +0x25c0 to +0x2638
as a whole before retrying the low byte check.

## December 26 - active4650 camera reset

tv4635 showed GetSpecialIdle at sp+80 vs retail sp+96 but the
two camera positions already at sp+112 and sp+128. ts4640 split
the reset calls for testing. Keep the shared helper in trial4646.
tv4647 checked both low-64-bit branches, position stores, vector
adds and identical dispatch table. lt4648 passing scratch by
reference exceeds the slot by four bytes. live4650 reproduced
trial4646 at 3902/6611 (+12), 26432 bytes and frame 592. Strict
NONMATCH 15260 code bytes, 127 table bytes, 399 compiled, zero
retained, 392 pass D29. Next try the scale and up vector load
ordering before +0x2474 and +0x2670.

## December 26 - active4634 Transitions stack

ts4630 #25 groups the shared vectors at 16(sp) and 32(sp) and
uses a separate distanceSum. tv4633 confirmed only stack-relative
changes from active4622, identical dispatch table, and balanced
592-byte frame matching retail. Named references to array members
in ts4632 shifted most of the function. live4634 reproduced trial4631
at 3890/6611 (+17), 26432 bytes. Strict NONMATCH 15311 code bytes
and 127 table bytes, 399 compiled, zero retained, 392 pass D29.
Earlier grind field and timer variants ts4627 tied. Inspect +0x4a0
and +0x24b0 again with this new layout before more stack changes.

## December 26 - active4622 ramp jump

ts4612 #33 combined a ramp boolean, velocity packing and scalar Z.
trial4619 removed unnecessary pins and scopes. The workspace rebuild
reproduced its LOADs. Transitions now matches 3873/6611 (+10),
26432 bytes, 12 under slot. tv4621 verified the two register changes
from trial4616. The velocity is (0,0,v,0). live4622's last assertion
expects the old 592-byte frame. tv4623/24 verified the new 576-byte
frame balances and saved registers have matching restores. Retail
uses 592. All 154 dispatch addresses land inside the function with
48 groups as before, 112 addresses differ from retail. The extra
virtual call site remains. No gameplay test.

399 compiled, zero retained, 392 pass D29. Strict NONMATCH 15331
code bytes (-101), 127 table bytes across 18 tables. Private build
now has the workspace DoBehavior again. Use active4622 as base.

## December 26 - Transitions ramp jump

tv4599 checked the 154 dispatch groupings. Retail branches from
+0x371c to the shared jalr at +0x668c, while active4568 has a
local jalr at +0x3720. Call counts alone cannot verify these paths.
tv4606 shows two pextlw and a pcpyld before MB_getJumpPeak.
ts4607 wordsMergeLow and wordsJoinLow removed the stack velocity
and reduced the frame to 576, adding two words. Reading position Z
directly at +0x396c removes four. ts4608 and ts4610 did not restore
alignment. Next inspect the earlier +0x371c join and the branch
to grindJump at +0x3858 together. No source changes.

## December 26 - ResurrectionSpot home selection

sv4593 and sv4595 compare active4568. Retail reads the controller
pointer before mpTeam at +0xbc0 but after mpTeam at +0xbfc.
sp4594 tested volatile reads and hero-list pins. sp4596 separated
team and controller locals on both paths, costing at least one word.
sp4597/98 isolated the node path including offset and owner locals.
None improved 34 differing words. At +0xc3c retail retains the
high half of g_Hero for the first load at +0xc70 and uses the full
address for the cursor. Check whether other g_Hero uses in this
function also need that split before revisiting those pins.

## December 26 - EndGame roster addressing

ev4587 rechecked active4568. The 98% cutoff allows 18 of 949
words to differ, so seven matches are needed. The six winner
differences alone cannot clear it. eg4590 tested 128 player,
team-slot and count register choices. eg4592 tested 256 combinations
of header-relative indexing, count addressing and team writes.
Neither beat the baseline of 21 masked differences. Using resultTeams
for deleted players also changed code before the loop. No promotion.

## December 26 - DoBehavior grind unit vector

Retail stores vf3 at 512(sp) in the delay slot at +0x1778 after
the ahead length check. Both +0x1bdc and +0x1c4c reload that slot.
bs4581 closest-point reuse and vector pins tied 2873 object words.
bs4582 storing ones inside the non-switch path reached 2870.
bs4586 moving that store before the path check and using both reloads
reached only 2341 in slot. Check alignment from StepPathNode through
the GrindPathCnt loop before retrying the early store. No promotion.

## December 26 - active4568 grind position

stk4560 counted 44 isolated stack offsets, 30 differing by 64.
bs4562 #23 isolated as bs4563 removes the intermediate position
store and recovers six bytes at equal word count. bv4565/67 checked
the adjusted vector through the XY writes. bs4566 caching switchTime
shifted later code. active4568 reproduces trial4564, 3063/4501,
18004 bytes, same calls and dispatch. 399 fit, zero retained, 392
pass D29. Strict NONMATCH 15432 code and 127 table bytes. No gameplay
test. Next examine the start and finish interpolation at +0x1a30.

## December 26 - DoBehavior frame and crank

bv4553/56 confirm the vehicle animation is aligned. bs4554/55
crank rates and shared argument registers did not improve the
2873 object matches. bs4557 moving vector declarations left the
frame unchanged. bs4558 local scratch stores grew it to 640.
bs4559 function-wide work vectors reproduced 688 but exceeded
the slot by 23 words. Retain active4542. Next inspect which
stack references contribute most mismatches across the entire
function before another change to the frame.

## December 26 - active4552 glide camera

bv4543 confirms the skydive twist matches. bs4546/48 quicksand
and lava transfers tied or regressed. bs4549 #9 reads camHeight
before current z. bv4551 verified only +0x4390 and +0x4394 changed.
active4552 reproduces trial4550, 3063/4501 words, 18004 bytes,
unchanged calls and dispatch. 399 fit, zero retained, 392 pass D29.
Strict NONMATCH 15438 code and 127 table bytes. No gameplay test.
Next inspect the vehicle turn rates and shared tail after +0x4500.

## December 26 - active4542 planar bounce

bs4540 names the packed zeros and thrust before the distance read.
Kept the shared behaviorGrindVector and one acceleration read.
trial4537 gained one additional word but duplicated the acceleration
load. active4542 reproduced trial4541, 3061/4501 words, 18004 bytes,
same 221 calls and dispatch. 399 fit, zero retained, 392 pass D29.
Strict NONMATCH 15444 code and 127 table bytes. No gameplay test.
FastAddRots is two words late. Skydive calls align. Inspect the
twist calculation following JumpTranslation at +0x3f68 next.

## December 26 - active4525 ledge travel

bs4522 #9 expanded the post-UpdateLedge movement scale. bv4524
verified delta is copied and stored before vf1 is reused. The only
other changes are the paired vf2 transfer and vrsqrt in jump bounce.
bs4527 did not improve those. active4525 reproduced trial4523,
3060/4501 (+11), 18004 bytes, unchanged calls and dispatch. All
399 fit, zero retained, 392 pass D29. Strict NONMATCH 15449 code
and 127 table bytes. No gameplay test. Next inspect +0x3d70 onward.

## December 26 - active4517 traverse direction

bs4511 altered behaviorCross and lost to active4509. bs4514 #35
keeps the original helper, passes facing directly and uses a single
acceleration read. bv4516 verified opposite cross operands, aligned
FastArcTan, Turn and both UpdateLedge calls. No changes outside
+0x3a9c..+0x3bd8. active4517 reproduced trial4515 (+18 words),
3049/4501, 18004 bytes, unchanged 221 calls and dispatch. 399 fit,
zero retained, 392 pass D29. Strict NONMATCH 15476 code and 127
table bytes. No gameplay test. Next inspect +0x3bf8 onward.

## December 26 - active4509 ledge height

bs4506 #5 sets heightSpeed before heightZ. bv4508 verified only
+0x3a88..+0x3a90 changed. active4509 reproduces trial4507 at
3031/4501 words, 18004 bytes, unchanged 221 calls and dispatch.
399 fit, zero retained, 392 pass D29. Strict NONMATCH 15541 code
and 127 table bytes. No gameplay test. bs4503/04/05 expanded side
scaling grew past the slot. Traverse angle and Turn are one word
early but both UpdateLedge calls align. Check the cross product
copy order at +0x3b38 and +0x3b48 next.

## December 26 - active4500 ledge movement

bv4488/89 show +0x35ec through +0x3930 already match. bs4490
changing gravity and grab loads tied or lost. bs4496 #6 isolated
as bs4497 #0 uses plain delta, limit and scale locals. bv4499
confirms only +0x3a58..+0x3a68 changed, all five now exact.
active4500 reproduces trial4498, DoBehavior 3028/4501, 18004 bytes,
same 221 calls and dispatch. Strict NONMATCH 15553 code and 127
table bytes. 399 fit, zero retained, 392 pass D29. No gameplay test.
Next inspect height and traverse at +0x3a88 and +0x3a9c together.

## December 26 - active4487 vehicle cable

bs4479 #33 split the distance wait/read around motion and preserved
the float bits through a union. bv4482 checked both cable paths.
active4483 reproduced trial4481 (+3). bs4484 #36 reads cable length
before radial and stores the distance before qRsqrt. bv4486 confines
changes to +0x3584..+0x35c4. active4487 reproduced trial4485 (+4).
DoBehavior 3023/4501, 18004 bytes, same 221 calls and dispatch.
399 fit, zero retained, 392 pass D29. Strict NONMATCH 15573 code
and 127 table bytes. No gameplay test. Next inspect +0x35ec onward.

## December 26 - active4475 vehicle grapple

bs4468/69/70 did not improve the normal grapple. bs4472 #7 moved
the vehicle gravity rate and speed scale before motion. bv4474
confirmed f2 and f1 reach both multiplies. active4475 reproduces
trial4473, 3016/4501 words, 18004 bytes, same 221 calls and dispatch.
399 fit, zero retained, 392 pass D29. Strict NONMATCH 15598 code
and 127 table bytes. No gameplay test. Next inspect vehicle anchor
and radial vector loads around +0x3598.

## December 26 - active4466 grapple displacement

bs4463 #1 uses FLOAT_BITS_ORDERED before packing the zero components
and keeps -0.57f in f1. bv4465 verified the x/y product order.
active4466 reproduces trial4464, 3013/4501 words, 18004 bytes,
same 221 calls and 15 differing dispatch entries. Strict NONMATCH
15616 code and 127 table bytes. 399 fit, zero retained, 392 pass
D29. No gameplay test. Next inspect the target load and vector
subtraction at +0x3408 through the reciprocal square root.

## December 26 - grapple angle and speed

bv4453/54 show only the three grapple base uses at +0x30e4,
+0x3118 and +0x3208 differ from +0x30c0 through +0x330c.
bs4455 direct field accesses lost matches. Retail subtracts
height between vwaitq and vaddq.x. bs4457/59/60 separate height
and split qWait/qRead variants all exceeded the slot by at least
one word. Retain active4443. Next inspect the zero pair and angle
transfer at +0x33ac before the grapple displacement calculation.

## December 26 - grapple pull entry

bv4444/45 confirm slot 36 starts at +0x303c vs retail +0x304c,
then Delt aligns at +0x3110. bs4446/48 and bs4452 tested turn
loads, separate vector inputs, timeout and speed. bs4448 #25
isolated in bs4450 linked as trial4451. Slot 36 moved to +0x3044
but still missed. One more byte, no word gain at 3010/4501, so
keep active4443. Inspect +0x30c0 through the speed Delt next.

## December 26 - active4443 pullshot and grapple

bs4439 #44 recovered 30 linked words and aligned dispatch slot 35
at +0x2ee0. Pullshot reads NtscPalAccelAdjuster separately for gain
and damping where retail reuses a load. bv4441/42 checked the shared
turn arguments and two temporary register changes at +0x33c4 and
+0x3424. active4443 reproduced trial4440, DoBehavior 3010/4501,
18004 bytes, same 221 calls, 15 differing dispatch entries. All
399 fit, zero retained, 392 pass D29. Strict NONMATCH 15628 code
and 127 table bytes. No gameplay test. Next inspect the grapple
turn at +0x3034 and compare the acceleration reads.

## December 26 - teleport retry and pullshot

bv4428 confirms only the step reload differs in the retry loop,
448(sp) vs 464(sp). bs4429 lift transfer and bs4430 explicit vector
storage did not improve. bs4431 #113 target and destination loads
tied at 2980 linked words and 12892 bytes in trial4432. Retain
active4427. bv4434 confirms +0x2d40 through +0x2e94 already match.
Resume at the acceleration load at +0x2e98.

## December 26 - active4427 idle teleport

bs4424 #33 expanded the teleport step with magnitude in vf5 and
squared length in vf3. bv4426 verified changes only at +0x2bfc
through +0x2c70. active4427 reproduced trial4425, 2980/4501 words,
18004 bytes, unchanged 221 calls and dispatch. 399 fit, zero retained,
392 pass D29. Strict NONMATCH 15752 code and 128 table bytes. No
gameplay test. Next inspect the lift transfer and destination load
order around +0x2c90. Both collision calls and Warp are aligned.

## December 26 - skid and idle gravity audit

bs4413 #56 isolated with bs4415. Reject trial4416 despite 2978
linked words and 15 differing dispatch entries. It adds a separate
AddGravity call at +0x2b04 where retail branches to +0x4500.
bv4417/18 confirm retail has 222 calls and active4411 has 221.
The missing site is RelativeZComponent (merged fall paths at
+0x24a4). bs4414/19 did not improve the shared gravity version.
Retain active4411. Next inspect idle teleport after +0x2b44.

## December 26 - active4411 skid projection

bs4403 #66 recovered three linked words in active4406. bs4407 #21
then recovered two more by reading the projection before the work
store and clearing taper through a volatile vector reference.
bv4409/10 confirm the negative-only taper clear and idle movement
clear. active4411 reproduces trial4408 at 2977/4501 words, 18004
bytes, 221 calls, unchanged dispatch. 399 fit, zero retained, 392
pass D29. Strict NONMATCH 15756 code and 128 table bytes. No gameplay
test. Next inspect the +0x2a74 movement clear and +0x2b10 idle clear
together because the compiler shares zero register allocation.

## December 26 - active4401 collision class

bs4397 #33 isolated by bs4398. Binding class 0x10ae to callee-saved
s2 recovered five linked words. bv4400 limits changes to +0xd04
through +0xd9c. active4401 reproduces trial4399, DoBehavior 2972/4501,
18004 bytes, same 221 calls and dispatch table. Rejected trial4391
because it duplicated the count check. bv4388 verifies +0x2850
through +0x29ac already match. Next inspect skid dot at +0x2a44.
399 fit, zero retained, 392 pass D29, strict NONMATCH 15770 code
and 128 table bytes. No gameplay test.

## December 26 - DoBehavior walk speed

bv4381/82 confirm gp 0x22597f minus 27479 is SphericalWorld
at 0x21ee28. Retail selects between float values at +0x27e4.
bs4384 selecting values saves two words and shifts later cases.
bs4386 with an explicit vector local regained the length but grew
the frame to 640. bs4387 retained 624 and reached 2776 of 2781
baseline object matches. Keep active4345. Inspect +0x2850 onward
for the next speed or turn discrepancy before combining with #87.

## December 26 - DoBehavior limit and walk

bv4374/75 confirm +0x4188 through ScaleRelativeZ already matches.
Only the rate and 11.f loads swap at +0x4178. bs4376 did not help.
bv4377/78 show the hit path realigns at +0x25bc, then walk uses
464(sp) instead of 528(sp) for delta and calls FastArcTan a word
early. bs4379 explicit direction storage and bs4380 splitting
vecYFloat into wordsYzx and vecXFloat did not improve the score.
Keep active4345. Check the spherical and planar join at +0x26f4
before attempting another change to the angle inputs.

## December 26 - DoBehavior shared calls

bv4369 confirms slope enters the wrench gravity code at +0x394c,
then branches to +0x44f8, while retail branches to +0x4500.
bs4370/71 shared destination and hero argument variants regressed
even at equal length. bv4372 identifies a second merge at +0x24a4
to +0x2590 instead of a separate RelativeZComponent call. bs4373
moving the rate read into each caller grew the best trial by one
word and lost matches. Keep active4345. Inspect the +0x4188 cap
comparison and its delay slot before changing fall inputs again.

## December 26 - DoBehavior slope gravity

bv4363/64/66 against active4345 show the grind 0.6f transfer goes
through COP1. Retail goes directly to vf3. JumpTranslation is five
words late but FALL is aligned because slope joins at +0x394c
instead of retail +0x4500. bs4365/67/68 tried the direct transfer,
fall reloads, gravity assignment permutations and local AddGravity.
Best alternative 2704 vs 2781 object words. Retain active4345.
Next inspect the other gravity path at +0x394c for tail merging
before changing grind again. Death fall Delt calls are two words early.

## December 26 - EndGame register lifetimes

ev4356 shows s7 is live from +0x140 to +0x358, s4 is assigned on
both paths (+0x1b8 and +0x1e8). eg4358/59 pinning the pre-loop
base costs 13 differences before +0x16c alone. ev4360 confirms
the draw join is +0xe08. eg4361 explicit labels with a volatile
controller did not help. Discard interleaved defaults since those
can skip winner assignment. Retain active4345 and move to another
function before spending more time on this switch.

## December 26 - EndGame count addressing

ev4350 confirms 19 roster and six winner differences in active4345.
eg4352 tested indexing from the first numPlayers field and sharing
the count pointer. eg4355 also bound the first count, entry and row
bases to retail registers. Neither improved the 21 masked differences.
The combined row offset approach can shorten the function to 948
words, shifting the rest. Keep active4345. Investigate the common
base before the loop instead of further count pointer variants.

## December 26 - active4345 ledge probes

Reproduced trial4341 in the private link. Transitions recovered 11 words
with the right ledge and traverse probe changes, leaving 2748/6611
different. Both traverse entries are now one word late. ts4344 did
not improve this. All 399 fit, zero retained, 388 exact, 392 pass D29.
Strict NONMATCH remains at 15787 code bytes and 128 table bytes.

## December 26 - active4336 landing jump selection

ts4329 #17 orders the speed2D read after FastDiffRots. tv4333/34
confirmed only +0x5c7c and +0x5cc0 changed. The branch delay slot
loads the vtable for both ordinary and run jumps. ts4331/35 mode
and plain speed locals did not improve it. active4336 reproduced
trial4332, 3852/6611 (+1), 26432 bytes, frame 592 and unchanged
dispatch. Strict NONMATCH 15841 code bytes and 128 table bytes
across 18 tables. 392 pass D29. No gameplay test. Next inspect
the shifted run near +0x4540 identified by tv4318.

## December 26 - active4326 swing landing

ts4314 quicksand and ts4317 SKID variants tied at best. tv4322
identified retail's a0=1 before the landing timer check. ts4323
#1 pins the comparison value there. tv4325 verified the path to
+0x48c0 skips the calls and +0x4834..+0x48ef now matches retail.
active4326 reproduced trial4324, 3851/6611 (+36), 26432 bytes,
frame 592 and unchanged dispatch. Strict NONMATCH 15844 code
bytes and 128 table bytes across 18 tables. 392 pass D29.
No gameplay test. Next inspect the +0x5c00 run from tv4318.

## December 26 - active4308 flat walk target

ts4303 #5 keeps the spherical and idle stores ordered. tv4305
verified the direct target load is in the flat branch delay slot.
ts4306/07 and ts4310 shared exits did not improve it. active4308
reproduced trial4304, 3815/6611 (+1), 26432 bytes, frame 592,
dispatch unchanged. Strict NONMATCH 15972 code bytes, 128 table
bytes across 18 tables. 392 pass D29. No gameplay test.
Next inspect the quicksand and death checks from +0x2974.

## December 26 - active4297 shared charge reset

ts4294 and trial4295 consolidated both charge camera resets into
transitionResetFps with distinct unit and scale inputs. tv4296
checked both normalization branches. active4297 reproduced the
trial, 3814/6611 (+3), 26432 bytes, frame 592, dispatch unchanged.
Strict NONMATCH 15980 code bytes and 128 table bytes across 18
tables. 392 pass D29. No gameplay test. ts4300 #35 direct target
and magnitude access only on flat WALK_TO_POS gained one object
word. ts4301 speed changes tied and ts4302 applying the same change
to IDLE_TO_POS regressed. Next test an ordered argument to the
existing macro, keeping the idle case unchanged.

## December 26 - active4291 WADE and CHARGE

ts4277 ordered the wading speed transfer. ts4284/87/88 used vf5
and vf1 for the first charge FPS reset. tv4286 verified both
normalization paths and tv4290 confirmed removing extra pins
preserved all words. active4291 reproduced trial4289, 3811/6611
(+7), 26432 bytes, frame 592, unchanged dispatch offsets.
Strict NONMATCH 15985 code bytes and 128 table bytes across
18 tables. 392 pass D29. No gameplay test. Next compare the
second charge reset near +0x2660, where retail uses vf4 and vf1.

## December 26 - active4260 walk and floor checks

tv4263/65 retail tests previousType before shallow water. ts4264
#8 linked as trial4268 tied at 3804 but moved WALK, ICE_WALK and
WADE from one late to one early. ts4266/70 could not combine the
retail order with later alignment. tv4271/72/74 traced the late
strafe call to GRIND loading a2. ts4273/75 pointer and state tests
regressed. Keep active4260. Next inspect the WADE speed calculation
after UpdateWalkAnim at +0x22cc. No compiled source changes.

## December 26 - active4260 throw and shuriken

ts4256 #2 moved attackJump and ordinaryJump after the throw exit,
split the animation checks and reused returnToIdle for a missing
wrench. tv4258/4261/4262 checked attack branches to +0x1d30,
ordinary branches past Pad_MappedPad and idle arguments. Only
THROW_SHURIKEN changed dispatch offset, +0x1dc0 to +0x1dd8
(retail +0x1ddc). ts4259 lost matches. active4260 reproduced
trial4257, 3804/6611 (+40), 26432 bytes, frame 592. Strict NONMATCH
16005 code bytes and 128 table bytes across 18 tables. 392 pass D29.
No gameplay test. Next trace CheckFloorOkAhead near +0x1f8c.

## December 26 - first taunt camera comparison

tv4235 confirms the first camera is two words late until its two
missing vector stores. ts4236..38 expanding transitionLength and
changing the fall exit did not recover the lead-in. ts4239/40
second camera vector pins and threshold lifetime tied or regressed.
Keep active4234. Next trace the seven-word lead near +0x1d80
from tv4198. No changes to compiled files in this pass.

## December 26 - active4234 taunt camera

ts4231 #1 uses an unpinned taunt selection and transitionLength
for the second camera test. tv4233 verified s0 zero at +0xda8,
149/150/151 after GUI calls, and zero bypasses the transition at
+0xe6c. Reject trial4228 despite its higher score because a1 was
live across Pad_NonLaggedBits on the no-button path. active4234
reproduced trial4232, 3764/6611 (+41), size 26432, frame 592,
unchanged dispatch targets. Strict NONMATCH 16145 code bytes and
128 table bytes across 18 tables. 392 pass D29. No gameplay test.
Next compare the first camera test near +0xc3c with the second.

## December 26 - active4212 magnetic jump address check

tv4214..16 verified the +0x98c load at gp 0x22597f minus 27475
and the +0x9c0/4 address both resolve to SphericalCageMatch
at 0x21ee2c. ts4217/18 lookback and magnetic checks tied at best.
tv4219 traced the late taunt entry to the WALK call's extra a2
setup at +0xb74. ts4221 inline walk and shared fall exits did not
improve 3725 object words. Next trace +0xe80 back to the second
taunt button test. No source changes.

## December 26 - active4212 idle checks

ts4209 #18 checks previousState before the glide timer and computes
jumpAllowed before the magnetic check. tv4211 confirmed the first
taunt calls align and the camera calls remain aligned. The second
and third taunts are now one and two words late. ts4213 argument
pins and split preparation tied at best. active4212 reproduced
trial4210, +7 linked words, 3723/6611, 26432 bytes, frame 592,
unchanged dispatch targets. Strict NONMATCH 16274 code bytes and
128 table bytes across 18 tables. 392 pass D29. No gameplay test.
Next examine the jump lookback argument around +0x998.

## December 26 - active4164 retained after vehicle idle trials

ab4196/97 second trig zero lifetime and product pins tied at best.
tv4198/99 found the swing sequence one word late. ts4200/02 tested
late idle labels, ts4203 #3 reused returnToIdle plus a second grind
state read. Trial4204 tied at 3716 linked despite +1 object word.
tv4205 showed the compiler folded the idle arm to bc1t, moving
SWING and six grind entries from one word late to four early.
ts4206 relocating the label also lost matches. Next check the
independent +0x800 run (26/32 one early) from tv4198.

## December 26 - active4164 retained after matrix probes

ev4187/eg4188 local and team slots plus shared hero pointers tied
the 21 masked EndGame differences. av4189 compares the linked angle.
ab4191..93 tested row stores, GPR pins, independent product order,
and explicit pz2 transfers. None beat 59 words / 216 bytes different.
The first matrix dominates. Next isolate the second trig setup at
+0x294..+0x2ac and compare the zero argument lifetime.

## December 26 - EndGame loop and winner join

ev4180/81 show the weapon loop uses s3, with s7 dead until +0x684.
eg4182 changing induction tests and binding results to s7 lost matches.
eg4183 compared eg4175 #1 to baseline. The dropped path loses +0x274
and +0x27c, then gains a word near +0x2a8. eg4184 split count bases
did not restore layout. ev4185 confirmed the draw sequence is aligned
in active4164. eg4186 branch-local hero calls grew to 953 words.
Keep active4164. Next look at the independent resultLocal address
at +0x2ac and team store at +0x330 without changing the switch.

## December 26 - EndGame pointer lifetimes

ev4173 showed retail s4 and s7 both point to mpGameOverData,
with s4 used at +0x290 and s7 at +0x358. eg4174/75 shortened the
loop to 948 total words while eg4178 confirmed s7 still points
to mpGameOverData+120. eg4179 separate header/count aliases also
regressed. Keep active4164. Next compare the induction variables
for the player and weapon loops before further roster edits.

## December 26 - active4164 retained

rv4168 and rh4169/70 tested FPS assignment order, settings base,
volatile stores and vector transfers. No gain over 720 object words.
ev4171 confirms EndGame needs seven more linked matches. eg4172
tested both team index stores, count reuse and row pointers without
improving the 21 masked differences (25 linked). Next examine how
the loop preheader chooses s7 for numPlayers instead of the struct
base at +0x140. No changes to compiled files in this pass.

## December 26 - active4164 final ray

rh4160 #3 pins the downward result to vf3. rv4162 confirmed only
the vector register and paired stack saves/reloads changed. active4164
reproduced trial4161, ResetHero 717/1026 in 4104 bytes. rh4163 upper
vector changes and rh4166/67 sphere center and idle store tests did
not improve it. Next investigate the FPS setup near +0xe74 in rv4165.
Strict NONMATCH 16287 code bytes and 128 table bytes across 18 tables.
392 pass D29, no gameplay test.

## December 26 - active4158 final rotation

rh4152 staging endpoint loads did not beat baseline. rh4153 #21
now uses the same X transfer for both rotations and vecFromBitsV0Free
for the final -3.f. rv4156/57 checked paired spill offsets and vf2
across the three sin/cos microcalls. active4158 reproduced trial4154,
ResetHero 716/1026 in 4104 bytes. Use rotation4154.inl with Hero.cpp.
Strict NONMATCH 16288 code bytes and 128 table bytes across 18 tables.
392 pass D29, no gameplay test. Next inspect final ray after +0xb20.

## December 26 - ResetHero collision paths, active4145 retained

rv4146 shows first-path ray addresses hoisted before the rotation
copy. Expanding that path like the second (rh4147) shrank the frame
to 416 in the best variant. Second-path vector pins and load forms
(rh4148), local swaps (rh4149) and grouping ray vectors (rh4150)
all failed to improve the 717-word object baseline. No source changes.
Next inspect the shared CollLine_Fix argument setup after +0x934.

## December 26 - active4145 spawn rotation inputs

rv4129/30 verified s7 is zero via the null input moby branch.
rh4131/35 freed only the spawn X input transfer. rh4143 #10 also
uses vecFromBitsV0Free for the second downward vector. Keep the
ordered final angle. Only +0x338, +0x33c, +0x75c, +0x760 and +0x764
changed and all five now match. active4145 reproduced trial4144,
ResetHero 714/1026, 4104 bytes. Include HeroResetRotation.inl
with Hero.cpp. Use rotation4144.inl for subsequent live checks.
Strict NONMATCH, 16299 code bytes and 128 table bytes different.
392 pass D29. No gameplay validation. Next compare the upward
and downward vector stores after +0x45c and +0x884.

## December 26 - active4124 second partner armor

rv4112/15 and rh4113/14 reconfirm the four mask loads expand to
lui/lhu in ResetHero. rh4116..19 sharing team in a1 restores the
first texture call but shifts the partner path. rh4120 #33 uses
hero->pMoby after storing the second partner. rv4122 verified the
mask address, bangles update and armor argument. rh4123 tied at
best. Only six words within +0x5b0..+0x5c8 changed. active4124
reproduced trial4121. ResetHero 709/1026 (+1), 4104 bytes.
Strict NONMATCH, 16313 code and 128 table bytes different. 392 pass
D29. No gameplay validation. Next inspect the two spawn orientation
calculations near +0x328 and after the second CollSphere_Fix.

## December 26 - recovery branches and reset snapshot

tv4096/97 show GET_HIT TransAnim one word late and ScaleMotion
three late. GET_FLATTENED already aligns. ts4098/4100/4102 shared
death branches, ts4104 LOOK exit and ts4105 recovery flags tied
or lost. Keep active4095. rv4106 shows both reset snapshots still
bracket the virtual reset and InitTweakers. rh4107 pointer forms
lost at least eight object words. rh4108 indexed snapshot variants
tied at best. rv4109/10 found the shadow plane load four words late
at +0xd88. rh4111 timer, plane and camera input locals tied or lost.
Next compare the two MB_SetMobyTeamTex calls (+0x1c8 and +0x57c)
which are each one word late. No source changes in these scans.

## December 26 - active4095 double jump correctness

Do not restore the threshold pin from active2686. tv4075/78 show
the earlier code compares against f1 after RelativeZComponent without
loading 0x3dc5f92d. The call may destroy f1. ts4076 direct comparison
restored the constant but shifted later code. ts4092 #8 reads ground
distance once and sends a successful double jump to the ledge check.
tv4094 verified abs.s, lui 0x3dc5, ori 0xf92d, mtc1 and c.lt.s in
the linked output. The call moved from +0x5f68 to +0x5f64. Only
+0x5ee0..+0x5f8c changed. Take the eight-word loss for correct logic.
active4095 reproduced trial4093, 3716/6611, 26432 bytes, unchanged
tables. Strict NONMATCH, 16317 code and 128 table bytes different,
392 pass D29. No gameplay validation. Next inspect GET_HIT and
GET_FLATTENED after +0x60d8. Check pinned operands across calls.

## December 26 - active4074 charge jump and glide

ts4054/59 jump bailout and shared bounce exits tied or lost. ts4063/64
flip jump and run jump changes did not improve +0x5c30. ts4068
cached the state after the fall check. ts4071 #13 uses s32 for the
local glide delay (only 8, 17 or 20). tv4073 verified all three
values and the original fall arguments to the +0x6620 tail. Only
+0x5d50..+0x5e5c changed. active4074 reproduced trial4072. Transitions
3724/6611 (+10), 26432 bytes, unchanged calls and tables. Strict
NONMATCH, 16287 code bytes and 128 table bytes different. 392 pass
D29. No gameplay validation. Next inspect the threshold after
RelativeZComponent near +0x5f70 and the GLIDE entry.

## December 26 - active4051 bounce length stores

ts4038/39 and ts4041/43/44 split waits and walk target checks tied
or lost. ts4046 explicit jump bounce pipeline shifted the tail.
ts4047/48 isolated the actual motion stores. lt4049 keeps the
shared macro and uses plain assignment for actual motion. tv4050
confirmed both writes at sp+96 through the transferred GPR and
unchanged calls. Only +0x25a8..25f4 and +0x5470..54bc changed.
active4051 reproduced trial4049, 3714/6611 (+4 linked words, two
fewer matching bytes), 26432 bytes, unchanged tables. Strict
NONMATCH, 16318 code bytes and 128 table bytes different. 392 pass
D29. No gameplay validation. Next inspect the first jump bounce
speed comparison and the four-word lead before +0x5400.

## December 26 - active4036 wading speed

tv4018/22 mapped the early stack slots. ts4020 camera stores lost
alignment and ts4021 existing declaration scopes tied. tv4023/24
identify the grind matrix at sp+48/64/80. ts4025 explicit stores
grew the frame to 640. No padding or frame changes retained.

ts4027 split qWait and qRead to load the speed adjuster between
them (+7). ts4031 #18 used vecToGprFree and a direct magnitude
assignment (+1). tv4033/34 checked the sp+80/96 swap and unchanged
calls. active4036 reproduced trial4032, 3710/6611 Transitions words,
592-byte frame, 26432 bytes, unchanged tables. Strict NONMATCH,
16316 code bytes and 128 table bytes different. 392 pass D29.
No gameplay validation. Next compare the same Q scheduling in
transitionLength and walkTargetDistance near +0x25a0 and +0x271c.

## December 26 - SKID and landing checks

tv4004..07 confirm the SKID drift cancels at CROUCH. ts4009
sharing the MAGNE_ATTACK idle exit with SKID and varying the
attack definition lookup lost at least 270 words in fitting trials.
tv4011 isolated the PredictLand Z load and player argument swap.
ts4012 tied at best. ts4014/15 quicksand height, Z and timeout
variants tied or shortened the block. tv4016 shows retail loads
the vtable before testing shallow water. ts4017 replacing the
quickWalk booleans or beginWalk jumps shifted subsequent code.
Keep active4003. Next examine the sp+48 vs sp+96 GetSpecialIdle
output at +0x4a0 together with the sp+128 vs sp+144 pad output.

## December 26 - active4003 walk to idle

ts3992/93 ledge scratch stores and wordsClearHigh lost matches.
ts3997 #8 kept the strafe result in v0 and gained 28 words but
loaded the gadget id before testing firing. ts4000 #1 instead tests
firing first like retail. tv4002 confirms changes within +0x215c
through +0x223c only. IdleCycleFiringTransition moved to +0x21ec.
All other calls and table entries unchanged from active3985.
active4003 reproduced trial4001. Transitions 3702/6611 (+31 words),
26432 bytes, 12 spare. Strict NONMATCH with 16342 code bytes and
128 table bytes across 18 tables. 392 pass D29, no gameplay test.
Next trace the one-word shift near +0x2d00 identified by tv3986.

## December 26 - active3985 teleport scale

bs3980 glove gain pins lost. bs3981 #2 names the 0.5f minimum
before division. bv3983 changes confined to +0x89c..+0x8e0.
bs3984 scale store order tied it. active3985 reproduced trial3982,
2967/4501 linked DoBehavior words, 221 calls and unchanged dispatch
groups. One more whole word despite one fewer byte matching. Strict
NONMATCH with 16460 code and 128 table bytes different. 392 pass D29.
tv3986/87 identified 29 words one early near Transitions +0x4580.
ts3988 inlining drops the two trig stores. ts3989 volatile stores
restore size but tie on words. Next examine the earlier ledge probes
around +0x4444 and +0x44b0, one and two words early respectively.

## December 26 - active3973 walk-to-position taper

sv3965 and sp3966 controller and team read probes tied at best.
bs3970 #35 releases the motion pointer pin and keeps the 27.f
coefficient in f1. bv3972 checked register changes. active3973
reproduced trial3971 with 2966/4501 DoBehavior words matching,
221 calls and unchanged dispatch groups. Still fits at 18004 bytes.
Strict NONMATCH, 16459 code and 128 table bytes differ. 392 pass D29.
bs3975 direct grounded gravity overshoots the slot. bs3976 zero
stores and shared gravity variants lose at least 59 words when fit.
Next trace the two-word shift around +0x900 identified by bv3968.

## December 26 - b029030 roster and mine checks

ev3949/3953/3955/3956 confirm 25 linked EndGame differences. The
object scan masks relocations and counts only 21. eg3950..54 count
aliases and player base pins tied or lost. eg3958 separate header
references lost matches. eg3959 typed entry probes shortened the
function and shifted the tail. Keep both roster paths as committed.

sv3960 shows 34 differences in 993 ResurrectionSpot words plus
one trailing zero in the inspection range. sp3961/62 row aliases
load the full address into s3 then copy it, whereas retail copies
the high half into s3 and adds the low half separately at both uses.
sp3964 rotation product pins and reordered negation tied at best.
No source changes. Next inspect the controller accesses at +0xbb8
and +0xbec together with the register lifetimes after +0xc28.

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

When all 399 functions meet D29, verify the linked functions and tables,
commit and push the Guber changes, then check Claude's game root handoff.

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
After clearing fallbacks, apply D29 to each function.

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
