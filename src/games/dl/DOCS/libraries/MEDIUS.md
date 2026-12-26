# Deadlocked Medius library

## Pinned for later

**Re-check pins made with the old probe (2026-11-24).** `build/medius-work/probe.py` assembled
without `-g`, but `MEDIUS_AS_FLAGS` uses `as -EL -G0 -g`, which keeps the compiler's own `nop`s
and delay slots. Without `-g` the assembler reorders and fills delay slots, so the probe reported
false "unfilled delay slot", "`bnez` vs `bnezl`" and "extra `nop`" differences. The probe now
passes `-g`. Treat pins in the table below that blame delay slots or `nop`s as unverified until
re-probed (batch 23).

**Branch-likely depends on which callees are compiled above the caller (batch 37).** ee-gcc 2.96
treats v0/v1 as live across a `jal` to a function it has not compiled yet in the same file. A
delay slot that would need v0/v1 (`li v0,N`, `lui v0,%hi(sym)`, `lw v1,global`) is then annulled
and the branch becomes `bnezl`/`beqzl`/`blezl`. When the callee's C body is defined earlier in
the file, the branch stays plain, as in retail. So a stand-alone candidate that only declares its
callees can be off by one branch-likely and still match once it sits in its module, below
compiled callees. A callee kept as `INCLUDE_ASM` counts as not compiled. When probing, copy the
module's already-matched callees above the function. Re-check pins below that blame
`bnezl`/`beqzl`. In batch 38, re-probing 82 near misses in module context changed none of
them; every new match there needed a body change.

**decomp-permuter for register and order near misses (2026-12-04).** decomp-permuter is
installed in the `ryno-claude` container at `/opt/decomp-permuter`, with `pycparser` and `toml`
from pip (or copied in without network, batch 44). It is not part of the repository; a fresh container needs it copied in again (a clone
sits next to the project at `reverse/decomp-permuter`). To set up one function:

    cd /ProjectRYNO/dl/build/medius-work
    python3 perm_import.py <module path> <function> <candidate .c> <name>
    python3 /opt/decomp-permuter/permuter.py perm/<name> -j 8

The candidate uses the `run.sh` format (extra declarations, then the definition).
`perm_import.py` preprocesses the whole module with the candidate spliced in, so other compiled
functions stay in place; INCLUDE_ASM functions become declarations. Its `compile.sh` drops every
other function from the compiler's assembly, and `target.o` is the retail `.s` alone, so the
score covers only the target. Results land in `perm/<name>/output-<score>-<n>/` (`source.c`,
`diff.txt`). A score of 0 is not an exact match: the scorer ignores branch targets, stack
offsets (unless `--stack-diffs` is given) and some delay-slot placement. Compare the bytes of
`compile.sh <output>/source.c` against `target.o`, or probe with `run.sh`, before integrating.
`perm_queue.sh <seconds> <name>...` runs several imported directories one after another and logs
the best score of each to `perm/queue.log`; `perm_queue.txt` lists the 13 near misses imported so far.

First one-hour queue (`-j 8`, 30 minutes per function at most): RemoteClientDisconnectEvent
and `rt_circ_buf_copy` reached 0 but are still off by one branch target and one delay-slot store;
AcceptClientIntoGame went down to 130 and UpdateClientStatusPacketHandler to 375. The other nine
did not run. These 13 are pinned: they stay as retained assembly until
newly matched neighbours (callee signatures, shared structs, the same patterns in sibling
functions) give them more context to retry with.

These real functions are set aside and stay as retained assembly (`INCLUDE_ASM`), so
every module is still byte-identical to retail. Numbers are differing words against
retail for the best candidate so far. Pick them up from here; the shapes already tried
are in the linked notes. One-instruction padding fragments (`func_XXXXXXXX`) are not
real functions and are not listed.

| Module | Function | Best | Blocker / notes |
| --- | --- | --- | --- |
| rt_circ_buf | free, use, copy, normalize_with_buf | 1 to 28 | free/use: right size with the batch 19 shape (16 words); retail stores the new position after a `beql`, gcc uses `movz` and hoists the `nUsed` load. normalize_with_buf matches once copy is compiled C (batch 40). See [MEDIUS_OPEN_PATTERN.md](MEDIUS_OPEN_PATTERN.md) |
| rt_pack | rt_pack_cstring | 13 | register allocation in the rollback tail (batch 3) |
| rt_list_buf | pool_alloc, pool_free | ~58, 13 | scan-loop peeling; `mflo` scheduled before the branch (batch 5) |
| rt_time | delay | 12 | v0-compare pattern |
| rt_time | timestamp_to_msecs, timestamp_to_usecs | 26, 13 | result kept in `v0` across the arithmetic (batch 6) |
| ps2/rt_time_platform | update_base | 31 | empty delay slot after the unsigned-to-float conversion (batch 7) |
| ps2/rt_time_platform | timer_getcount | - | COP0 `mfc0 Count`; inline asm, keep as assembly unless asm-in-C is wanted |
| rt_token | create_table, release_ownership | 8, 21 | v0-compare pattern; positive-test shape helps only partly. release_ownership: retail re-loads 0xDAC2 into `v0` in every delay slot; `&&` chains, nesting and a preset `result` (22 to 33) do not reproduce it (batch 19). create_table has assembler `nop`s in its loop |
| rt_token | list_release_ownership | 63 | bit/id registers swapped, rotated loop (batch 36) |
| ps2/rt_mtrandgen_platform | ScrambleSeed, setNewSeed_platform | - | not attempted: COP0 Count/Random inline asm, RCNT hardware counters |
| rt_crypt | KM_DeleteSymmetricKey | 9 | retail does not tail-call the last `memset`; keep the original inverted `pDecrypt` test |
| rt_crypt | KM_Decrypt2 | 21 | `b42a_kd2c.c` is the right size and layout; `pKeyMaster` and `pBuffer` swap s1/s2. KM_Decrypt (same body with lookups) matches, so compare against it |
| rt_crypt_client | KM_GetMediusPublicKey | 37 | `b42a_gmpk2.c` (`if (pKey) { *pKey = mediusPublicKey; return 0; } return -1;`) is the right size; the unaligned 64-byte copy uses other scratch registers. No callers |
| LargeInt | lintIncrement | 18 | retail jumps to the loop test first (no rotated copy); `for`, `while`, pointer and index forms tried (batch 10) |
| LargeInt | QRMOD | 46 | block order of the subtract/shift branches; both orders tried |
| LargeInt | EMOD, EMODM | - | not attempted: many PS2 assembly helpers (`MULT`, `XMOD`, `MontPro`) and `__assert` strings in rodata |
| DmeMetrics | MetricsEvent | 37 | retail keeps a `sltiu <2` range check before `== 1` (a `switch`?) and copies the 12-byte record with unaligned `ldl/lwl`. It builds `NetLatencyMetricsDataArgs` with `LatencyMin`/`LatencyMax` swapped and calls the `LatencyMetrics` pair at 0x00167F80 |
| rt_parse | rt_parse_register | 20 | right size; retail copies the old count (`move a3,a0`) and stores `*pMessageType` after the `mult` (`build/medius-work/claude/r2.c`, batch 19) |
| rt_parse | rt_parse_fragment_message | 23 | right size (`b43a_pfm_f.c`, with `RT_DATA_VECTOR` from rt_udp.c and `RT_PARSE_FRAG_HDR.pad6` as the fragment index); the `(Length + nChunk - 1) / nChunk` divide and the MsgId/header stores are scheduled differently (batch 43) |
| DmeList | NetGenerateClientList, NetGenerateJoinedClientList | 12, ~33 | single exit (`result = NetErrorInvalidArg; if (h && list) { ... result = NetErrorNone; }`) leaves only a s0/s1 swap between the handle and the strength-reduced loop pointer (`build/medius-work/cl5.c`); an explicit pointer walk is worse (batch 13) |
| MediusDList_shared | MediusDListSubscribePack | 36 | `\|\|` chain and ternary tail both tried (batch 11) |
| DmeAddress | StringAddressToNetAddress, NetIAddressToStringAddress | 12, 32 | String: `pAddress` and `Type` swap s1/s2 (equal global-alloc priority; the lower pseudo wins). NetI: retail leaves `nop` in both `jal rt_comm_linkaddress_tostr` delay slots and keeps the error in v0 (batch 12; best tries in `build/medius-work/dad_best_partial.c`) |
| DmeToken | HostProcessTokenMessage; TokenNotifyEvent, TokenHostEvent, TokenEvent | 25; - | HostProcessTokenMessage: Ghidra's shared-tail shape (`build/medius-work/tk_hptm_best.c`) is the right size, only registers differ; `tk_h9.c` (74) has retail's global registers but case 1 is not cross-jumped. The others not attempted (batch 13) |
| sequence, vsequence | GetSequenceData; AddVSequence; GetVDataBytes, GetVSequenceData | 69; 37; - | AddVSequence does use a block pointer (`avseq2.c`): register choice and one unfilled delay slot remain. GetSequenceData is a first draft (batch 13) |
| MediusClient | MediusGetUniverseInformation, MediusSessionBegin | 2, 3 | GetUniverseInformation: retail stores UA[56] before FP[56] (FP in the `jal` delay slot); 240 more orderings and pointer temps tried. SessionBegin: the request byte store may alias the globals, so `sb` first lets GCC hoist the struct-copy loads (42+ words) (batch 13; `mc2_uv_a.c`, `mc2_sb1.c`) |
| MediusClient | MediusJoinGame, MediusAccountLoginInternal | - | not attempted: billing paths with `printf`, struct copies into 0x001B78E0, NetResolveAddr in JoinGame |
| rt_udp | rt_udp_send_list | 29 | `b44_slj.c`: opcodes and registers match; only the frame is off. Retail's spill slots start right after `Info` (0x64), ours start 16-aligned (0x70), so the frame is 208 instead of 192 (batch 44) |
| rt_p2p | rt_p2p_process_new_peer | 175 | `b44_f2.c`: 16 bytes short; status-check and host-copy registers, `connId == dstConnId` block (batch 44) |
| rt_udp | rt_udp_create | 152 | `b43_udpB.c` (probe with `run.sh`) has retail's layout: separate early `return 2`s, then `while (allocate, pChannel != 0)`. Params/ret swap s0/s1, the `ret = 100` block for a failed connection array sits after the loop instead of before its body, and retail copies pChannel to t0 for the default checks. rt_udp.c already has the struct changes it needs (batch 43) |
| DmeGameFind | OnReceivedLANFindReply | 103 | `b43s_olfr3.c` is 4 bytes long; structure right (sprintf version, aligned/unaligned 0x48-byte copy loops), scheduling of the `lhu` loads and 8-byte tail copies differs |
| MediusDType | getFieldId___dupe2; createMask, create___dupe2 | 12; - | retail keeps the 0xFFFF default in v0 and loads straight into it; createMask is varargs with qsort (batch 13) |
| MediusDArgList | FindFirstFieldId_; flush, pushRowData, FlushField_, popField, pushField, popRowData, popFieldData | 17; - | `li v1,-1` scheduled into an earlier delay slot (batch 13) |
| DmeObject | NetRegisterStructure; NetCreateObject, NetObjectField | 4; - | first two arguments land in s1/s0 instead of s0/s1 (batch 13) |
| DmeLocal | RemoteClientDisconnectEvent | 1 | `b41c_rcde_mod.c` (named interface slots) builds to the right size with every register right; one branch target differs: gcc's cross-jumping sends the first `pf0C(MyClientIndex)` path into the `peer == 0xFFFE` block, retail sends it into the last `WaitingForInfoCount` block. Making `RemoteClientDisconnects` `void` doesn't help, and it grows by 4 bytes (`memset` becomes a tail call), so it stays `int` |
| MediusMessage | send | - | not retried; the other eight functions of the module match since batch 38 (two separate `return -0x15` null checks give retail's hoisted error load and the `j`) |
| callback | MediusUniqueCallbackUniverseVariableInfoHandler | - | not attempted: flag-driven unpack into a 0x3C0-byte local, then `memcmp` against `mediusUniverseSvoURL` |
| MediusFileServices | MediusFileUpload, MediusFileInitAttributes | 19, - | Upload does extra work; InitAttributes is not a request wrapper |

PS2 declarations: Medius objects compile with the open-source PS2SDK headers
(`PS2SDK_FLAGS` in the Makefile: `-D_EE`, `/opt/ps2dev/ps2sdk/{ee,common}/include`, plus the
ps2dev gcc include directory for `stddef.h`/`stdarg.h`, which the 2.96 package lacks).
Use them for EE kernel and libcdvd calls (`kernel.h`: `ee_sema_t`, `CreateSema`,
`GetThreadId`; `libcdvd-common.h`: `sceCdCLOCK`). Sony SDK calls that PS2SDK lacks
(`sceDevctl`, `sceScfGetLocalTimefromRTC`) are declared in `code/sdk/sce_missing.h`.
Add new ones there rather than in individual files.

## Medius batch 83 (2026-12-26)

**1,375 Medius functions now compile to exact retail bytes** (1,353 after batch 82): all 22
remaining non-padding `INCLUDE_ASM` functions are compiled, leaving only the 72 padding
fragments. The Medius load segment has 0 differing bytes of 647,072.

| Module | Added |
| --- | --- |
| `StreamMedia/src/codec.c` | EncodeData |
| `dme_client/src/DmeGameFind.c` | OnReceivedLANFindReply |
| `dme_client/src/DmeLocal.c` | NetIInitialize, NetCreateP2PInfo, NetConnect_ClientServerTCP, NetConnect_PeerToPeerUDP, NetIHostPeerToPeer |
| `dme_client/src/DmeMessage.c` | PingPacketHandler |
| `dme_object/src/DmeObjectLocal.c` | NetIRequestObjectPrivateOwnership, NetIReleaseObjectPrivateOwnership, ElementErrorExceedsThreshold, SendClientDataStreams, DmeObjectResolveInterface |
| `dme_object/src/DmeObjectMessage.c` | FieldUpdatePacketHandler |
| `dme_object/src/DmeObjectRegister.c` | NetIObjectField |
| `rt_libnet/ee/src/libnetb.c` | sceBInetSendTo |
| `rt_msg/src/rt_msg_client/rt_msg_client.c` | FUN_01ec6770, FUN_01ec7368 |
| `rt_udp/src/rt_p2p.c` | rt_p2p_incoming_peer, rt_p2p_connect, rt_p2p_send_overlay |
| `rt_udp/src/rt_udp.c` | rt_udp_send |

The new jump-table and constant slots are the DmeLocal table at `0x00195E70`, the two
rt_msg_client tables at `0x00197A98` and `0x00197AC4`, the ElementErrorExceedsThreshold table at
`0x00197BE0`, and its double constant at `0x00197C20`. NetIReleaseObjectPrivateOwnership calls the
existing RemoteObjectUpdate body in the same module.

## Medius batch 82 (2026-12-16)

No new matches; totals stay at batch 81 (1,353 compile, 22 non-padding `INCLUDE_ASM`). Nothing
in code/ or config/ changed.

This round tested position (MEDIUS_PATTERNS 13.36) on every near miss with two new tools,
`claude/b84B_pos.py` (tries the body before each function and at the end) and
`claude/b84A_split.py`. Position did not bring any function to 0. It also showed the
cross-function state in rt_p2p is gcc's memory layout rather than the label counter; 13.36 is
updated.

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| rt_p2p_send_overlay | 2 | `b82A_so4.c` | `move a2,zero` / `move t0,zero` swapped around the `beqz` of the duplicated exit test |
| NetConnect_ClientServerTCP | 2 | `b81B_cs_i.c` | load of offset 192 before offset 4 |
| NetCreateP2PInfo | 2 | `b82B_cw_v1.c` | `p.f0` / `p.f14` store order |
| OnReceivedLANFindReply | 2 | `b73B_grv1.c` | `addiu a2,s0,24` before `lw a1,20(s0)` |
| NetIReleaseObjectPrivateOwnership | 2 | `b76B_h_or_best.c` | memset argument order |
| FieldUpdatePacketHandler | 6 (from 10), 1 pin, 1 asm | `b84B_h_fu6.c` | second loop: `Offsets` load and `n` register |
| sceBInetSendTo | 6 | `b83A_h_sendto_best.c` | `cid` register, tmp store order, epilogue order |
| rt_p2p_connect | 7 | `b75A_pcd500.c` | `VirtualPort` load and callback `lui`s scheduled late |
| rt_p2p_incoming_peer | 7 | `b83A_h_rip_best.c` | same pattern as rt_p2p_connect |
| NetIHostPeerToPeer | 10 | `b81B_hp_best.c` | copy-block load/store interleaving |
| EncodeData | 12 (from 14) | `b82B_h84cdx_b.c` | `nBytesEncodedFrame` load order, delay slot after memcpy |
| NetConnect_PeerToPeerUDP | 12 | `b81B_pu_best.c` | not worked |
| NetIInitialize | 12 | `b79C_ii_y.c` | constant 1 in s0, memset arguments, copy order |
| PingPacketHandler | 13 | `b83B_pgC.c` | `IP` load before `TimeStamp`, CurrentUDPSource block |
| rt_udp_send | 55 raw | `b84A_h_u8.c` | no-op `xori v1,v1,0` retail keeps, an extra `nop` |

Almost all of these come down to the order of one pair of instructions inside a copy or store
block. Pins, empty asm and position have not moved them.

## Medius batch 81 (2026-12-16)

**1,353 Medius functions now compile to exact retail bytes** (1,350 after batch 80): 1,332 in
plain C and 21 fake matches. There are also the 24 inline-asm functions. 22 non-padding
functions are still `INCLUDE_ASM`. The Medius load segment has 0 differing bytes of 647,072;
check_medius reports 1,380 PASS lines.

| Module | Added | Kind |
| --- | --- | --- |
| `StreamMedia/src/codec.c` | DecodeData | 2 pins |
| `rt_udp/src/rt_p2p.c` | rt_p2p_complete_connection | 2 pins |
| `rt_udp/src/rt_p2p.c` | rt_p2p_generic_disconnect | 1 pin, 1 `__asm__("")` |

- DecodeData pins `nIn` to s4 (the parameter is renamed `nIn_`) and `nFrame` to s6; with `nEnc`
  set before the `nFrame == 0` test, a `goto test; do ... while` loop and one `done:` return,
  `count` lands in retail's spill slot 0(sp). codec.c gains `memcpy` and `memmove` prototypes.
- rt_p2p_complete_connection pins `peers` to s2 and `peer` to s1; its jump table
  `jtbl_001973A0` (0x001973A0–0x001973C7) is registered as rodata.
- rt_p2p_generic_disconnect is the batch 78 body (`claude/b80B_gd1.c`); its `//@@SUB` turns
  `pad1e2` into `RT_U2BYTE nCoordConnId`.
- Both rt_p2p bodies are registered by hand (generic_disconnect is an asm-label alias).

The rt_p2p_get_peer_grid_edges problem (MEDIUS_PATTERNS 13.36) is solved by position:
rt_p2p_complete_connection's body sits at the end of rt_p2p.c instead of at its INCLUDE_ASM
line. Each function has its own `.medius_p2p_<name>` section placed by
`decompiled_functions.yaml`, so its position in the file does not change the link, and with it
at the end all 97 compiled functions match, with or without generic_disconnect.

Near misses:

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| rt_p2p_incoming_peer | 4 (from 11), 6 pins, 2 asm | `b83A_h_rip_best.c` | VirtualPort `lhu` priority against the `cp` loads |
| sceBInetSendTo | 6 (from 7) | `b83A_h_sendto_best.c` | store priority, a0/a2 delay slot, epilogue order |
| EncodeData | 14 (from 192) | `b83B_cd_EncodeData_best.c` | two scheduling spots |
| PingPacketHandler | about 16 (from 22) | `b83B_pgC.c` | IP load order, gDmeGlobals block order, `addu` operands |
| rt_p2p_send_overlay | 2 | `b82A_so4.c` | CSE replaces `i` with `cnt` in the loop exit test, and combine moves `cnt = 0` |

## Medius batch 80 (2026-12-16)

**1,350 Medius functions now compile to exact retail bytes** (1,347 after batch 79): 1,332 in
plain C and 18 fake matches. There are also the 24 inline-asm functions. 25 non-padding
functions are still `INCLUDE_ASM`. The Medius load segment has 0 differing bytes of 647,072;
check_medius reports 1,377 PASS lines.

| Module | Added | Kind |
| --- | --- | --- |
| `rt_udp/src/rt_udp.c` | rt_udp_connect | 6 pins, 4 `__asm__("")` |
| `rt_libnet/ee/src/libnetb.c` | sceBInetVSendTo | 4 pins, 1 `__asm__("")`, 1 `"r"` asm |
| `rt_upnp/src/rt_upnp.c` | process_nat_resolution_timeslice | 3 pins, 1 `"+r"` asm, 2 `__asm__("")` |

Declaration changes:
- rt_udp: adds `RT_UNALIGNED_U8`, `UDP_SEC_E` and prototypes for `rt_udp_find_free_connection`
  and `rt_udp_add_conn_to_list`; the crypt interface gains `fn2C` and `fn54` in place of padding.
- libnetb: the `CID_DATA_TO` typedef moves, unchanged, above sceBInetVSendTo. A future
  sceBInetSendTo body comes before it and must take the typedef along.
- rt_upnp: adds an `rt_comm_receive_from` prototype and the `UPNP_NAT_REPLY` typedef.

rt_udp_connect needs `__asm__("")` barriers around the unaligned `DestAddress` copy; removing
any one of the four costs 2 to 27 words.

Near misses:

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| rt_p2p_send_overlay | 2 (from 6), 1 pin | `b82A_so4.c` | `move a2,zero` before the `lhu MaxPeers` instead of after |
| NetCreateP2PInfo | 2 (from 3) | `b82B_cw_v1.c` | `p.f0`/`p.f14` stores in LUID order |
| NetConnect_ClientServerTCP | 2 | `b81B_cs_i.c` | store pair ranked by sched2 priority, not a tie |
| OnReceivedLANFindReply | 2 | `b73B_grv1.c` | sched2 tie decided by LUID |
| NetIReleaseObjectPrivateOwnership | 2 | `b76B_h_or_best.c` | memset argument order |
| sceBInetSendTo | 7 (from 9) | `b82A_h_sendto_best.c` | argument-move placement |

rt_p2p_generic_disconnect with `b80B_gd1.c` still leaves rt_p2p_get_peer_grid_edges 114 words
off, since no rt_p2p function was added this round. sched2 dumps (`-dS -dR -dd`) show the
ready list per cycle and separate true ties (decided by LUID) from priority differences.

## Medius batch 79 (2026-12-16)

**1,347 Medius functions now compile to exact retail bytes** (1,346 after batch 78): 1,332 in
plain C and 15 fake matches. There are also the 24 inline-asm functions. 28 non-padding
functions are still `INCLUDE_ASM`. The Medius load segment has 0 differing bytes of 647,072;
check_medius reports 1,374 PASS lines.

| Module | Added | Kind |
| --- | --- | --- |
| `dme_client/src/DmeGameFind.c` | SendLANFindReply | 3 pins |

SendLANFindReply pins `pa` to s1 in a block-local shadow and the two `rt_msg_set_u2byte`
address arguments to a0, so the address is built in a0 and copied, as retail does. No
declarations changed.

rt_p2p_generic_disconnect, continued: `rt_p2p_get_peer_grid_edges` depends on how many labels
gcc has numbered before it in the file (the counter is not reset between functions). Unused
labels change nothing; labels that are jumped to do. With `b80B_gd1.c` in place, grid_edges
matches only after about 88 to 112 extra jumped-to labels, which no natural body provides. The
four still-assembly functions in front of it (incoming_peer, connect, send_overlay,
complete_connection) will add labels when they get C bodies, so `b80B_gd1.c` is kept unchanged
and should be re-tested in the full module after each of them is merged. Probes:
`claude/b81A_*` (`b81A_gen3.py` adds k goto/label pairs).

Near misses:

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| NetConnect_ClientServerTCP | 2 (from 10), 2 pins | `b81B_cs_i.c` | retail loads src 192 before src 4 |
| NetIHostPeerToPeer | 10 (from 18), all registers pinned | `b81B_hp_best.c` | order of six copies |
| NetConnect_PeerToPeerUDP | 12 (from 13) | `b81B_pu_best.c` | copy-block order |
| FieldUpdatePacketHandler | 10 | `b78B_fu0.c` | a pin on `f->Count` fixes registers but moves loads (12) |

In NetIHostPeerToPeer's `TokenParams`, source offset 168 is the callback, 172 the data and 176
`bUseToken`; retail branches on the loaded `bUseToken`, so its copy comes last.

## Medius batch 78 (2026-12-15): fake matches under D27

**1,346 Medius functions now compile to exact retail bytes** (1,341 after batch 77): 1,332 in
plain C and 14 fake matches. There are also the 24 inline-asm functions. 29 non-padding
functions are still `INCLUDE_ASM`. The Medius load segment has 0 differing bytes of 647,072;
check_medius reports 1,373 PASS lines.

Decision D27 (`docs/decompilation/DECISIONS.md`) allows, as a temporary measure, register
pinning (`register T x __asm__("$N");`) and empty-asm operand statements that only change
register allocation or scheduling. Each use carries a trailing `// fake match: register
pinning` or `// fake match: scheduling` comment.

| Module | Added | Kind |
| --- | --- | --- |
| `rt_udp/src/rt_p2p.c` | rt_p2p_send_peer_info | plain C |
| `StreamMedia/src/vsequence.c` | AddVSequence | 7 pins |
| `rt_udp/src/rt_udp.c` | rt_udp_send_messages | 2 pins |
| `rt_libnet/ee/src/libnetb.c` | sceBInetSendEcho | 1 pin |
| `dme_object/src/DmeObjectMessage.c` | NetObjectFullUpdatePacketHandler | 9 pins |

Declaration changes:
- rt_p2p: `RT_P2P_CB_E` takes `(void *pUserData, RT_PEER_INDEX peerIndex)` (only pf210/pf48
  use it); the crypt interface gains `fn28` at 0x28 from `pad28`; adds `RT_P2P_KEY_SEND_MSG` and
  prototypes for `rt_p2p_set_peer_update_bit` and `rt_p2p_send_my_broadcast_flag`.
  rt_p2p_send_peer_info's s1/s2 swap came from CSE reusing the `tmsg+2` address for a later
  `pD = tmsg`; the tail is now `pD = tmsg; pD += 2;` with a separate `type` local.
- rt_udp: `pad6a` is split to add `RT_U4BYTE nCriticalPending` at 0x6C; the crypt interface's
  `pad34` is split to add `fn3C`; adds `RT_UDP_PACKET_HEADER` and a `rt_comm_vsend_to` prototype.
- libnetb: adds the `CID_DATA_TO` typedef (the sceBInetSendTo and sceBInetVSendTo drafts define
  it too; drop their copies when they are merged).
- DmeObjectMessage: adds the `NOFField`, `NOFStruct` and `NOFObj` types and externs for
  `LocalObjectName2Index`, `FindFreeLocalObject` and `RemoteObjectCreation`.

The 12 empty-asm statements merged before D27 now carry the same marks.

**Fake-matched functions** (revisit these first if a plain-C form is found):

| Function | Module | Statements |
| --- | --- | --- |
| NetObjectFullUpdatePacketHandler | DmeObjectMessage | 9 pins |
| SendLANFindReply | DmeGameFind | 3 pins (batch 79) |
| rt_udp_connect | rt_udp | 6 pins, 4 `__asm__("")` (batch 80) |
| sceBInetVSendTo | libnetb | 4 pins, 2 asm (batch 80) |
| process_nat_resolution_timeslice | rt_upnp | 3 pins, 3 asm (batch 80) |
| DecodeData | codec | 2 pins (batch 81) |
| rt_p2p_complete_connection | rt_p2p | 2 pins (batch 81) |
| rt_p2p_generic_disconnect | rt_p2p | 1 pin, 1 `__asm__("")` (batch 81) |
| AddVSequence | vsequence | 7 pins |
| rt_udp_send_messages | rt_udp | 2 pins |
| sceBInetSendEcho | libnetb | 1 pin |
| rt_token_update_ownership | rt_token | 3 `__asm__("")` |
| NetIsPeerToPeerHost | DmeLocal | 1 `__asm__("")` |
| AddToObjectUpdateList | DmeObjectLocal | 1 `__asm__("")` |
| rt_token_release_ownership | rt_token | 1 `__asm__("")` |
| rt_token_create_table | rt_token | 1 `__asm__("")` |
| rt_comm_platform_create | rt_comm_platform | 1 `"r"` asm |
| rt_token_list_release_ownership | rt_token | 1 `"r"` asm |
| StreamMediaBufferRequestHandler | StreamMedia | 1 `"+r"` asm |
| CreateClientKeyExchangeMsg | ClientMsg | 1 `$2` clobber |
| rt_udp_process_message | rt_udp | 1 `.p2align 3` |

The `$2` clobber and the `.p2align 3` directive are not among the forms D27 lists; they predate
it and are marked so they are not lost.

**rt_p2p_generic_disconnect matches but is not merged.** With one pin (`b80B_gd1.c`) it is
exact on its own, but adding it to rt_p2p.c makes `rt_p2p_get_peer_grid_edges` (the 33-case
switch further down) 114 words off and 0x18 bytes short. Moving it after grid_edges fixes
grid_edges but leaves generic_disconnect itself 2 words off. Dummy functions or no-op
statements between the two change grid_edges' output in steps, so its code depends on compiler
state carried between functions in one file, not on generic_disconnect's own code. Empty
`do {} while (0)` statements (1 to 30) and unused static inline functions (1 to 10) found no
working state; an emitted dummy function with 7 or 8 labels did, but it would add code. The
probes are `claude/b80Z_*.c`.

Near misses after this round:

| Function | Words | Best |
| --- | --- | --- |
| rt_p2p_incoming_peer | 11 (from 32), plain C | `b80A_h_rip_c.c` |
| NetConnect_PeerToPeerUDP | 13 (from 17), all registers pinned, copy order left | `b80A_pu_13.c` |
| PingPacketHandler | 22 (from 47), pins and asm | `b80A_h_pg_e.c` |
| rt_udp_connect | 5 (from 8) | `b80B_h_cn22.c` |

The 3.2 compiler (rt_msg_client) does not respond usefully to pinning: pinning any long-lived
local changed 80 to 480 words.

## Medius batch 77 (2026-12-15)

No new matches; 1,341 functions compile from C and 34 remain. This round ran the declaration-order
search (MEDIUS_PATTERNS 13.34) over every near miss; it improved none of them.

- rt_p2p_complete_connection: the value that loses its s1 tie is the `i*4` temporary gcc creates
  when it expands `peers[i]`, so it is always numbered after every declared local and declaration
  order cannot reach it. The natural form (`claude/b79A_pcc_nat.c`, 13 words) is a pure s1/s2
  swap of `peers` and `i*4`.
- NetIInitialize: 12 words with no asm statements (`claude/b79C_ii_y.c`, from 15 with one asm). It
  compares against `pOut->bIsSet` instead of the constant 1; the natural `(pIn->bDefaultSet ^ 1)`
  form is 13 (`b79C_ii_x.c`).
- NetConnect_PeerToPeerUDP: 17 (`claude/b79C_pu_17.c`).
- NetIReleaseObjectPrivateOwnership: removing each of its 7 asm statements alone gives 4 to 34
  words.

Declaration-order search tools: `claude/b79A_perm.py` (2.96, 4 probes in parallel, handles
asm-label aliases) and `b79A_h_perm.py` (also the 3.2 path).

## Medius batch 76 (2026-12-15)

**1,341 Medius functions now compile from C to exact retail bytes** (1,340 after batch 75), plus
the 24 inline-asm functions. 34 non-padding functions are still `INCLUDE_ASM`. The Medius load
segment has 0 differing bytes of 647,072; check_medius reports 1,368 PASS lines.

| Module | Added |
| --- | --- |
| `rt_comm/src/ps2/scei/rt_comm_platform.c` | 1: rt_comm_platform_create |

rt_comm_platform_create:
- Defined through the asm-label alias `rt_comm_platform_create_`, because the module declares it
  `void(void)`; registered by hand like rt_p2p_send_list.
- Adds the typedefs `RT_COMM_CREATE_CFG` and `RT_BCREATE_PARAMS`, `extern unsigned int D_16950C`
  and prototypes for `randomMT`, `sceBInetCreate` and `sceBInetOpen`.
- What fixed it: the `sceBInetOpen` result reuses the `port` variable, the `*pbOut` tail is an
  `if/else` (retail spills `pbOut` to 188(sp)), and the retry path has its own duplicated
  `return RT_COMM_ERROR;` (MEDIUS_PATTERNS 13.22).
- Workaround statements: `__asm__ volatile("" :: "r"(ms));` in the type 1 branch breaks an
  s7/s8 priority tie between `ms` and `&params`; the best plain-C version
  (`claude/b78A_cpc_6.c`) is 10 words off with those two swapped. The
  `{ unsigned int *ps = &D_16950C; *ps = randomMT(); ... }` block is also needed.

Near misses:

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| rt_p2p_complete_connection | 7 (from 203), right size | `b78A_pcc_best.c` | global-allocation tie between `peers` and `i*4` for s1 |
| SendLANFindReply | 6 (from 8) | `b78B_c_sl1.c` | address built in s1 instead of a0 |
| NetObjectFullUpdatePacketHandler | 20 | `b74B_nf0.c` | reloaded `obj` conflicts with hard a0 |
| FieldUpdatePacketHandler | 10 | `b78B_fu0.c` | loop 1 a0/v1 tie; `n++` order in loop 2 |
| AddVSequence | 13 | `b74B_h_av0.c` | `seq` gets a0 instead of a3 |
| rt_p2p_incoming_peer | 32 | `b75A_h_rip_best.c` | VirtualPort load; merged return-0 blocks |

rt_p2p_complete_connection was rewritten from the retail asm. What brought it down: explicit
`case 0:` and `case 9:` so the switch uses the 10-entry table `jtbl_001973A0`
(0x001973A0–0x001973C7), declaring `myState, nConn, rank` before the other locals (it sets the
spill slots and puts `my` in s8), and one `if` around everything after the first loop (13.27).

## Medius batch 75 (2026-12-15)

**1,340 Medius functions now compile from C to exact retail bytes** (1,339 after batch 74), plus
the 24 inline-asm functions. 35 non-padding functions are still `INCLUDE_ASM`. The Medius load
segment has 0 differing bytes of 647,072; check_medius reports 1,367 PASS lines.

| Module | Added |
| --- | --- |
| `rt_udp/src/rt_p2p.c` | 1: rt_p2p_send_new_peer_info |

rt_p2p_send_new_peer_info reads `peer->pMask` at every use instead of caching it (MEDIUS_PATTERNS
13.32). No declarations changed and it has no workaround statements.

Near misses:

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| NetIReleaseObjectPrivateOwnership | 2, 7 asm statements | `b76B_h_or_best.c` | memset argument order is an issue-slot effect of the `"+r"(o)` asm (13.33) |
| rt_p2p_send_overlay | 6 | `b76A_so1.c` | vec-append registers; `cnt`/`i` init |
| NetConnect_ClientServerTCP | 10 (from 15) | `b77B_cs_best.c` | two load-order ties in the callback copies; the token block now matches |
| process_nat_resolution_timeslice | 11 | `b77A_una18a.c` | timeout path: delay slot, load order, `bnezl` |
| NetIHostPeerToPeer | 18 | `b75B_hpb_best.c` | callback-copy block order |
| NetConnect_PeerToPeerUDP | 18 | `b75B_pua_best.c` | callback-copy block order |
| rt_p2p_incoming_peer | 32 | `b75A_h_rip_best.c` | VirtualPort load; cross-jumped tail |

DmeLocal.c has no matched function with a `TokenParams` or callback copy block, so there is no
sibling to copy for the NetConnect functions (13.31).

## Medius batch 74 (2026-12-15)

**1,339 Medius functions now compile from C to exact retail bytes** (1,338 after batch 73), plus
the 24 inline-asm functions. 36 non-padding functions are still `INCLUDE_ASM`. The Medius load
segment has 0 differing bytes of 647,072; check_medius reports 1,366 PASS lines.

| Module | Added |
| --- | --- |
| `rt_udp/src/rt_p2p.c` | 1: rt_p2p_send_list |

rt_p2p_send_list is defined through an asm-label alias (`rt_p2p_send_list_c ...
__asm__("rt_p2p_send_list")`), because the module declares `extern void rt_p2p_send_list();`.
Its loop copies the shape of the matched `rt_p2p_send` (MEDIUS_PATTERNS 13.31). No other
declarations changed and it has no workaround statements. `b34_addcfg.py` cannot find aliased
definitions, so this one was registered in `decompiled_functions.yaml` and `check_medius.py` by
hand.

Near misses:

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| NetIReleaseObjectPrivateOwnership | 2 (from 15), 7 asm statements | `b76B_h_or_best.c` | memset argument order |
| rt_p2p_send_overlay | 6 | `b76A_so1.c` | `li`/`addu` registers in the vec append; `cnt`/`i` init around the `beqz` |
| rt_p2p_connect | 7 | `b75A_pcd500.c` | `lhu VirtualPort` scheduled last |
| rt_p2p_send_new_peer_info | 11 (from 71), right size | `b76A_h3_snpi_best.c` | vec-append store order |
| process_nat_resolution_timeslice | 11 (from 17) | `b76A_una_noT.c` | `andi` vs `lhu` of the port; `move a0,s0` placement |
| NetConnect_ClientServerTCP | 15 (from 302), right size | `b76B_cs_best.c` | register swaps in the local-callback copy; token-block store order |
| NetObjectFullUpdatePacketHandler | 20 | `b74B_nf0.c` | register allocation in three spots |

NetConnect_ClientServerTCP was written fresh from the retail asm this round; its chunk adds
prototypes for `MsgClientSystemMessageCallback`, `TokenEvent`, `MetricsEvent`, `rt_token_start`
and the typedefs `NetConnectOutParamsCS`, `NetKey17` and `MsgClientConnectParams`.

## Medius batch 73 (2026-12-15)

**1,338 Medius functions now compile from C to exact retail bytes** (1,336 after batch 72), plus
the 24 inline-asm functions. 37 non-padding functions are still `INCLUDE_ASM`. The Medius load
segment has 0 differing bytes of 647,072; check_medius reports 1,365 PASS lines.

| Module | Added |
| --- | --- |
| `rt_util/rt_list_buf.c` | 1: pool_alloc |
| `dme_object/src/DmeObjectLocal.c` | 1: NetJoin2 |

Module changes:

- rt_list_buf: none. pool_alloc uses three separate `return NULL` guards, a run-end variable
  apart from the scan index, and `| 0x80U` (MEDIUS_PATTERNS 13.30); no workaround statements.
- DmeObjectLocal:
  - `NetConnInfo.pfCallback` is typed `void (*)(struct NetTypeOwnershipData_ *)` instead of
    `void (*)(void *)`, so it differs from `pfSMCallback` (13.1). The struct tag is incomplete;
    tagging the existing `NetTypeOwnershipData` typedef was not tried.
  - `MediusObjectLocals` gains `Field134` (0x134) in place of padding.
  - NetJoin2 adds the views `Nj2In`, `Nj2Conn`, `Nj2Client`, a local `Nj2ClientStatus` enum (the
    module's `NetClientStatusE` is defined after it) and externs for its callees.
  - Workaround-looking statements: `*(Nj2ClientStatus *)&ci->ClientStatus = 3;` and `State`
    typed `void (*)()` stored as `(int)p->State`.

This round worked only on functions with little earlier effort. Results:

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| rt_p2p_send_overlay | 6 | `b75A_h_so_best.c` | two register-order swaps (first real attempt) |
| rt_p2p_connect | 7 | `b75A_pcd500.c` | VirtualPort load after the buffer-size loads |
| process_nat_resolution_timeslice | 17 | `b66A_ctx_una.c` | store order, `li 0xd6d9`, `bnezl` |
| NetIHostPeerToPeer | 18 | `b75B_hpb_best.c` | bUseToken load hoisted to the top of the copy block |
| NetConnect_PeerToPeerUDP | 18 | `b75B_pua_best.c` | same copy block |
| NetObjectFullUpdatePacketHandler | 20 | `b74B_nf0.c` | register allocation only |
| rt_p2p_incoming_peer | 32 | `b75A_h_rip_best.c` | VirtualPort load; cross-jumped tail |
| rt_p2p_send_peer_info | 37 | `b75A_h_spi_best.c` | s1/s2 swap |

Not reached: rt_p2p_send_list, rt_p2p_send_new_peer_info, rt_p2p_complete_connection,
NetConnect_ClientServerTCP.

## Medius batch 72 (2026-12-15)

No new matches; 1,336 functions compile from C and 39 remain. All near misses were re-measured
on the rebased modules.

| Function | Words | Best | Finding |
| --- | --- | --- | --- |
| rt_comm_platform_create | 59 (from 179), 0x378 vs 0x380 | `b74A_h_ct_e.c` | `{ unsigned int *ps = &D_16950C; *ps = randomMT(); ... }` gives retail's store; s-register priority among `ms`, `&params` and `pbOut` remains |
| NetIRequestObjectPrivateOwnership | 26 | `b74B_rq0.c` | sched1 always puts the `&rmsg` address first: it ties on priority but has three dependents to the constants' two |
| rt_udp_send_messages | 2 | `b66A_smL.c` | both `li 4` are reload insns, so 13.28 does not apply; reload's spill-register rotation decides |
| sceBInetSendEcho | 3 | `b65A_seA.c` | sched1 always places the hard-register `a0 = m` set third among the stores |
| SendLANFindReply | 8 (6 before the rebase) | `b74B_h_sl0.c` | delay-slot copy of `&a` and the zero-store order |
| NetIReleaseObjectPrivateOwnership | 15 with 7 asm; 67 in plain C | `b74B_or0.c` | retail keeps -1 in s0 for reuse after the calls |
| NetIInitialize | 15 with one asm; 25 in plain C | `b74B_h_ii0.c` | v0/v1 and a1/a2 swaps |

The other near misses are unchanged. NetJoin2's draft needs its field names re-based (`Field18`
for `NumDataStreams`). Tools: `claude/b74B_mk.py` and `b74B_t.sh` build and probe a function
chunk against the current module; `claude/b74A_h_d.py` prints only real instruction differences.

## Medius batch 71 (2026-12-15)

**1,336 Medius functions now compile from C to exact retail bytes** (1,335 after batch 70), plus
the 24 inline-asm functions. 39 non-padding functions are still `INCLUDE_ASM`. The Medius load
segment has 0 differing bytes of 647,072; check_medius reports 1,363 PASS lines.

The branch was rebased onto `origin/master` (6ad8954) before this batch was checked; the only
conflict was both sides appending to `config/symbols_core.text.txt`, resolved by keeping both.
The full build still matches outside Medius except the known 726 bytes in core.text.

| Module | Added |
| --- | --- |
| `rt_libnet/common/src/dma_pump.c` | 1: dma_pump_get_block |

dma_pump_get_block computes `left` inside the only branch that uses it (MEDIUS_PATTERNS 13.26);
no declarations changed and it has no workaround statements.

This batch also mined the 1,335 matched functions for the shapes that block the remaining near
misses (MEDIUS_PATTERNS 13.26 to 13.29). Findings:

- No matched function shows the call-argument schedule of the sceBInet send functions, the
  `xori r,r,0` of rt_udp_send (one 3.2 case only), the `li v0,4` reload of
  rt_udp_send_messages, the `addiu a0,sp,N; jal; move sN,a0` of SendLANFindReply, or a long
  field-copy block like NetIHostPeerToPeer's. Those near misses have no precedent to copy.
- Return constants hoisted above their test have a plain-C fix (13.27), and so does the register
  order of single-block constants (13.28).
- Matched Medius C has only 11 scheduling `asm` statements in total (13.29).

Near misses:

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| NetIRequestObjectPrivateOwnership | 26 (from 114, right size) | `b73B_rqpg2.c` | first `NetISendMessage` call merged into the second; no asm statements |
| OnReceivedLANFindReply | 2 | `b61B_grA.c` | sched1 tie decided by insn order |
| NetCreateP2PInfo | 3 | `b67B_cpA.c` | `xori` vs `xor` |
| AddVSequence | 13 | `b59B_havA.c` | `seq` register |
| PingPacketHandler | 46 | `b62B_pgY.c` | missing `addu $7; move $3,$7` address copy |

The other near misses are unchanged from batch 70. Pattern notes and scanners:
`build/medius-work/claude/b73A_patterns.md`, `b73A_patterns_e.md`, `b73B_patterns.md`,
`b73A_scan.py`, `b73B_scan.py`.

## Medius batch 70 (2026-12-14)

**1,335 Medius functions now compile from C to exact retail bytes** (1,334 after batch 69), plus
the 24 inline-asm functions. 40 non-padding functions are still `INCLUDE_ASM`. The Medius load
segment has 0 differing bytes of 647,072; check_medius reports 1,362 PASS lines.

| Module | Added |
| --- | --- |
| `dme_object/src/DmeObjectLocal.c` | 1: NetISendObjectFullUpdate |

Module changes:

- DmeObjectLocal: new `NetBitMaskIsSet`. NetISendObjectFullUpdate reuses `NCRPkt`, `CffStruct`,
  `CffField` and the `GFU*` types from SendGroupedFieldUpdate.
- Its packet buffer is `mediusClientTable + 0x408` (0x001B6E58, 0x200 bytes; the length is capped
  at 0x1FE). With `+ 0x208` used by SendGroupedFieldUpdate, this supports separate 0x200-byte
  buffers after `mediusClientTable`, which could get their own symbols.
- What looked like a block-scoped local sharing a stack slot is `in`: the filter result is copied
  into `in.TargetClient`, and the later `memset(&in, 0, 0x40)` overwrites it.
- Workaround-looking statements: one `char *p` reused with `(CffField *)p` casts
  (MEDIUS_PATTERNS 13.25), a `q` temporary with a fixed `in.*` store order, raw offsets
  `obj + 0x24/0x28/0x34/0x44`, `*(int *)st` for the struct size, and the filter-table expression
  written twice as in SendGroupedFieldUpdate.

Near misses improved this round, each with a 13.24 empty-asm use:

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| FUN_01ec6770 (3.2) | 2 (from 8) | `b72A_h67X4.c` | `addiu s0` / `move s5` order around `sw t7` in the prologue |
| sceBInetSendTo | 9 (from 28) | `b72A_stF2.c` | stores before the struct copy; `move a0`/`move a2` around the `jal` |
| sceBInetVSendTo | 10 (from 21) | `b72A_vsY04.c` | same pre-copy schedule |
| NetIReleaseObjectPrivateOwnership | 15 | `b71B_orelF.c` | memset argument order; store/callback schedule |
| NetIInitialize | 15 (from 102) | `b72B_iiC.c` | v0/v1 constants, a1/a2 swap; needs `gCryptGlobals` (0x0016819C) |

Unchanged: OnReceivedLANFindReply 2, NetCreateP2PInfo 3, sceBInetSendEcho 3, FUN_01ec7368 3,
SendLANFindReply 6, NetJoin2 10, FieldUpdatePacketHandler 10, AddVSequence 13,
NetObjectFullUpdatePacketHandler 20.

## Medius batch 69 (2026-12-14)

**1,334 Medius functions now compile from C to exact retail bytes** (1,331 after batch 68), plus
the 24 inline-asm functions. 41 non-padding functions are still `INCLUDE_ASM`. The Medius load
segment has 0 differing bytes of 647,072; check_medius reports 1,361 PASS lines.
`StreamMedia/src/StreamMedia.c` is now fully C.

The `ryno-claude` container was rebuilt for this batch after Docker Desktop lost its containers
and images. The image comes from `src/games/Dockerfile` without the `cli-build` stage, because
no `ratchet-ps2-cli` checkout is present; only the ISO targets use that CLI. The rebuilt
container reproduced batch 68 exactly (1,358 PASS lines, 0 differing bytes).

| Module | Added |
| --- | --- |
| `StreamMedia/src/StreamMedia.c` | 1: StreamMediaBufferRequestHandler |
| `rt_msg/src/rt_msg_client/rt_msg_client.c` (Sony 3.2) | 1: FUN_01ec7e20 |
| `rt_util/rt_token.c` | 1: rt_token_list_release_ownership |

Module changes:

- rt_msg_client: `rt_timebase_reset_globaltime` (declared `int`; rt_p2p.c declares it `void`
  and rt_timebase.c returns `RT_TIME_VAL`) and the callback type `RT_MSGC_CB`.
- StreamMedia and rt_token: no declaration changes.
- Workaround-looking statements:
  - StreamMediaBufferRequestHandler: `slot = i = Max; __asm__ volatile("" : "+r"(slot));` before
    the loop (MEDIUS_PATTERNS 13.24). It also keeps the raw `gP2PInterfacePtr` offsets.
  - rt_token_list_release_ownership: `__asm__ volatile("" :: "r"(p));` before `byte++;` (13.24).
  - FUN_01ec7e20: a dead `have = 1;` with `ext = have;`, and `k = cnt;` before the callback test
    (12.9e).

Near misses:

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| rt_p2p_generic_disconnect | 2 | `b68A_gdA.c` | 0x1A0 load always scheduled first |
| rt_udp_send_messages | 2 | `b66A_smL.c` | reload rotation gives the constant 4 v1 |
| OnReceivedLANFindReply | 2 | `b59B_grctx3.c` | f14 load before the b18 address |
| sceBInetSendEcho | 3 | `b65A_seA.c` | call arguments scheduled before the constant-1 store |
| NetCreateP2PInfo | 3 | `b67B_cpA.c` | `xori` vs `xor` |
| FUN_01ec7368 | 3 | `b56B_73C.c` | `andi t5` vs `move` |
| dma_pump_get_block | 9 | `b71A_dga.c` | `left` scheduled after the `sltu` |
| NetIReleaseObjectPrivateOwnership | 25 lines | `b71B_orelF.c` | `in` store order, memset argument order (fresh draft, several 13.24 asm uses) |

## Medius batch 68 (2026-12-14)

**1,331 Medius functions now compile from C to exact retail bytes** (1,329 after batch 67), plus
the 24 inline-asm functions. 44 non-padding functions are still `INCLUDE_ASM`. The Medius load
segment has 0 differing bytes of 647,072; check_medius reports 1,358 PASS lines.

| Module | Added |
| --- | --- |
| `rt_udp/src/rt_p2p.c` | 1: rt_p2p_get_peer_address |
| `dme_object/src/DmeObjectLocal.c` | 1: SendGroupedFieldUpdate |

Module changes:

- rt_p2p: none. rt_p2p_get_peer_address gives each `type` branch its own copy of the
  `conn != 0` tail (MEDIUS_PATTERNS 13.22) and reads `p->PeerInfo[peerIndex]` directly.
- DmeObjectLocal:
  - `SendGroupedFieldUpdate` is declared `int (NetTypeObjectInfo *, unsigned char, unsigned char)`.
  - `CheckFieldsForUpdate` returns `unsigned char`; it still matches, and SendGroupedFieldUpdate
    needs it (61 words off with `int`).
  - New `GFUHdr`, `GFUHdrU`, `GFUBlk`, `GFUFilterBuf`, `GFUFilterEntry` and
    `NetGenerateJoinedClientList`.
- Workaround-looking statements in SendGroupedFieldUpdate:
  - the `GFUHdrU` union store (13.23) and `*(int *)gb = *(int *)&hdr;`;
  - the filter-table expression written twice, with `buf.Arg =` assigned inside the argument;
  - raw offsets `obj + 0x2C/0x30`, the filter table at `mediusObjectLocals + 0x164` (still
    `pad164` in `MediusObjectLocals`), and `D_NCRBuf + 0x208`, which is `mediusClientTable +
    0x208` in retail and probably a separate 0x200-byte buffer at 0x001B6C58.

Near misses: NetIReleaseObjectPrivateOwnership is still about 100 lines off (s-register rotation
and `in.*` store order). NetISendObjectFullUpdate was not reached.

## Medius batch 67 (2026-12-14)

**1,329 Medius functions now compile from C to exact retail bytes** (1,323 after batch 66), plus
the 24 inline-asm functions. 46 non-padding functions are still `INCLUDE_ASM`. The Medius load
segment has 0 differing bytes of 647,072; check_medius reports 1,356 PASS lines.

| Module | Added |
| --- | --- |
| `rt_util/rt_pack.c` | 1: rt_pack_cstring |
| `rt_ssl/src/SSLLib.c` | 1: CalculateMAC |
| `rt_udp/src/rt_udp.c` | 1: rt_udp_calculate_rto |
| `rt_crypt/src/RSA2048.c` | 1: RSA2048Encrypt (newly integrated module, prefix `rsa2048`) |
| `rt_msg/src/rt_msg_client/rt_msg_client.c` (Sony 3.2) | 1: FUN_01ec61f0 |
| `dme_object/src/DmeObjectLocal.c` | 1: NetICreateObject |

Module changes:

- RSA2048: integrated with `build/medius-work/tpl_rsa2048.json` (0x01EAE830 to 0x01EAE980);
  `RSA2048.o` added to the Makefile after `DmeMetrics.o`. Declares `memset` and `EMODM`.
- rt_pack: `rt_strnlen`. rt_udp: `rt_time_elapsed_usecs`.
- rt_msg_client: `RT_MSGC_CRYPT_IF` gains `fn50` at 0x50 in place of padding.
- DmeObjectLocal: local views `NCOObj` (0x50) and `NCOStruct`, and `strncpy`.
- Workaround-looking statements:
  - rt_pack_cstring: `goto one;` to a final `return 1` (MEDIUS_PATTERNS 13.21).
  - CalculateMAC: the `*p++` sequence bytes with a `p - seq` length, a re-read carry test, and MAC
    keys at `pSSL->pad110` and `pad110 + 0x10`.
  - rt_udp_calculate_rto: the `Rto` divide written before the `LatencyC`/`RttVar` stores (13.15).
  - RSA2048Encrypt: a separate `m = pMod` copy for the first loop.
  - FUN_01ec61f0: an `unsigned int one = 1` and two block-local `n = len - 6` arms.
  - NetICreateObject: offset casts on `gObjectInterfacePtr + 0xF8` and
    `mediusObjectLocals + 0x16C`.

Near misses:

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| rt_p2p_generic_disconnect | 1 load pair | `b68A_gdA.c` | 0x19E / 0x1A0 load order in `nPendingCoordinate += nConnected` |
| rt_udp_send | about 2 instructions | `b67A_usA.c` | `andi 0xffff` in the delay slot; `xori v1,v1,0` |
| rt_udp_send_messages | 2 | `b66A_smL.c` | hoisted constant 4 reloaded into v1 |
| OnReceivedLANFindReply | 2 | `b59B_grctx3.c` | f14 load scheduled before the b18 address |
| NetCreateP2PInfo | 3 | `b67B_cpA.c` | cse folds `t` to 1, so `xori` not `xor` |
| FUN_01ec7368 | 3 | `b56B_73C.c` | `andi t5,s4,0xff` vs `move` |
| sceBInetSendEcho | 3 | `b65A_seA.c` | constant 1 gets `a1` |
| StreamMediaBufferRequestHandler | 3 | `b39a_ctx_b64B_brA_gt.c` | cse picks `slot` as the loop-entry copy |

The rt_udp_send draft needs `rt_udp_send_` with `__asm__("rt_udp_send")` and the section macro,
because the module declares `extern void rt_udp_send();` for its function table.
Tools: `claude/b67B_d.py` prints a normalized asm diff; `claude/b68A_var.py` runs
`OLD>>>NEW` variant blocks.

## Medius batch 66 (2026-12-14)

**1,323 Medius functions now compile from C to exact retail bytes** (1,320 after batch 65), plus
the 24 inline-asm functions. 52 non-padding functions are still `INCLUDE_ASM`. The Medius load
segment has 0 differing bytes of 647,072; check_medius reports 1,350 PASS lines.

| Module | Added |
| --- | --- |
| `rt_udp/src/rt_udp.c` | 1: rt_udp_event_check |
| `dme_object/src/DmeObjectMessage.c` | 1: GetFreeNetObjectBlock |
| `MediusClientLibrary/src/MediusClient.c` | 1: MediusUpdateUniverseInformation |

Module changes:

- rt_udp:
  - `rt_udp_event_check` is declared `RT_RESULT (RT_UDP_ICHANNEL *)`.
  - `RT_UDP_ICONNECTION` gains `m4` in place of padding; it is the fourth argument of the `m80`
    event callback.
  - New `rt_upnp_update`, `rt_udp_del_conn_from_list`, and the casts `RT_UDP_RECV_CB`,
    `RT_UDP_EVENT_CB` and `RT_UDP_UNCONN_CB`.
  - Rodata: rt_udp_event_check's jump table at 0x00197570 to 0x001975A8.
- MediusClient: `G_MCL_uiRequestInfoType`, `G_MCL_uiCurInfoType` and `D_169D2C` are declared
  again above MediusUpdateUniverseInformation, since the module's own declarations come later.
- Workaround-looking statements in rt_udp_event_check: `case 0: case 1: case 11: break;`
  (MEDIUS_PATTERNS 13.20), `__builtin_memcpy` for the seed (13.2), and a `do`/`while` with a
  `pNext` copy in the second loop.

Near misses:

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| rt_udp_send_messages | 2 | `b66A_smL.c` | first `nHeader = 4` in v1, retail v0 (first attempt) |
| OnReceivedLANFindReply | 2 | `b61B_grA.c` | `lw a1,20(s0)` before `addiu a2` |
| rt_p2p_generic_disconnect | 3 | `b66A_gdS0.c` | `lhu 0x19E` / `0x1A0` order (first attempt) |
| StreamMediaBufferRequestHandler | 3 | `b39a_ctx_b64B_brA_gt.c` | cse picks `slot` as the loop-entry copy |
| FUN_01ec7368 | 3 | `b56B_73C.c` | `andi t5` vs `move` |
| SendLANFindReply | 6 | `b39a_ctx_b66B_sla.c` | `&a` built in s1, retail a0 |
| rt_udp_connect | 8 | `b66A_cnA.c` | `m1C` load after the address copy (re-based) |
| NetJoin2 | 9 | `b66B_njA_full.c` | p+40 / p+48 load order; tail store order |
| FieldUpdatePacketHandler | 10 | `b65B_fuA.c` | register allocation around the mult |
| FUN_01ec61f0 | 18 | `b66A_m61a.c` | load order around the 0xAC callback |

`rt_udp_send` now gives 56 words against the current module (about 2 in batch 63); the
declarations added since changed its codegen. `NetConnect_ClientServerTCP` compiles again
(`b66B_csA.c`) but is 302 words off and needs a fresh decompilation.

## Medius batch 65 (2026-12-14)

**1,320 Medius functions now compile from C to exact retail bytes** (1,316 after batch 64), plus
the 24 inline-asm functions. 55 non-padding functions are still `INCLUDE_ASM`. The Medius load
segment has 0 differing bytes of 647,072; check_medius reports 1,347 PASS lines.

| Module | Added |
| --- | --- |
| `StreamMedia/src/StreamMedia.c` | 2: NetStreamMediaRecordVideo, StreamMediaResolveInterface |
| `rt_udp/src/rt_p2p.c` | 2: rt_p2p_process_new_peer, rt_p2p_process_grid_data |

Module changes:

- StreamMedia:
  - `NetTypeStreamMediaInfo` gains `pfVideoRecord`, `pVideoRecordData` (0x58), `pfDataRecord`
    and `pDataRecordData` (0x68) in place of padding. `pfDataRecord` is typed `int` and cast
    at the call.
  - New `NetStreamMediaVideoMsg`, `NetStreamMediaDataMsg`, `StreamMediaInterface` (29 slots,
    0x74 bytes, at `mediusObjectLocals + 0x378`) and `gStreamMediaInterfacePtr`.
- rt_p2p:
  - New `RT_P2P_UDP_CONNECT_PARAMS` (0x28), `RT_P2P_GRID_HDR` and `RT_P2P_GRID_CB`.
  - Prototypes for `rt_udp_connect`, `rt_udp_pre_accept`, `rt_comm_linkaddress_isnull` and
    `rt_p2p_find_backlog_connection`.
  - `pGridCallback` stays `void *` and is cast at the call.
- Workaround-looking statements:
  - NetStreamMediaRecordVideo has a `while` and a `do`/`while` for two identical loops
    (MEDIUS_PATTERNS 13.18), field casts carried over from batch 61, and the codec called through
    `gVCodecJPEGInterfacePtr`.
  - rt_p2p_process_grid_data computes its sequence pointer with raw arithmetic
    (`(mode << 1) + hdr.src * 0x50 + (RT_U4BYTE)p->PeerInfo + 0x36`); the typed form gives a
    different size.

Near misses:

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| rt_udp_send | about 2 instructions | `b63A_usQ.c` | `xori v1,v1,0` from the late if-conversion |
| OnReceivedLANFindReply | 2 | `b61B_grA.c` | `lw a1,20(s0)` before `addiu a2` |
| StreamMediaBufferRequestHandler | 3 | `b39a_ctx_b64B_brA_gt.c` | cse makes `slot`, not `i`, the loop-entry copy |
| sceBInetSendEcho | 3 | `b65A_seA.c` | constant 1 gets `a1` |
| FUN_01ec7368 | 3 | `b56B_73C.c` | `andi t5` vs `move` |
| GetFreeNetObjectBlock | 6 | `b53B_gfA.c` | a0/v1 tie |
| rt_token_list_release_ownership | 6 | `b65A_tkP1.c` | s1/s2 swap |
| FUN_01ec6770 | 8 | `b63A_m67A.c` | `switch (msg.type)` fixes the `sltiu` but swaps s0/s1 |
| rt_p2p_connect | 8 | `b59A_h_pcd.c` | `pAltConnection` loaded first |
| FieldUpdatePacketHandler | 10 | `b65B_fuA.c` | size-loop register swaps |
| NetObjectFullUpdatePacketHandler | 20 | `b65B_nofX.c` | scratch-register ties (first attempt, from 228) |

`rt_udp_connect`'s and `NetConnect_ClientServerTCP`'s old candidates no longer compile against
their current modules and need re-basing.

## Medius batch 64 (2026-12-11)

**1,316 Medius functions now compile from C to exact retail bytes** (1,309 after batch 63), plus
the 24 inline-asm functions. 59 non-padding functions are still `INCLUDE_ASM`. The Medius load
segment has 0 differing bytes of 647,072; check_medius reports 1,343 PASS lines. `rt_cert/src/x509.c`
is now fully C.

| Module | Added |
| --- | --- |
| `rt_cert/src/x509.c` | 2: ParseTBSCertificate, ParseX509Name |
| `rt_msg/src/rt_msg_client/rt_msg_client.c` (Sony 3.2) | 2: FUN_01ec4d48, FUN_01ec8ba8 |
| `rt_udp/src/rt_udp.c` | 1: rt_udp_process_message |
| `rt_udp/src/rt_p2p.c` | 1: rt_p2p_create |
| `StreamMedia/src/StreamMedia.c` | 1: NetStreamMediaCreateInfo |

Module changes:

- rt_p2p:
  - `rt_p2p_create` is declared `RT_RESULT`.
  - `RT_P2P` gains `bTimebase` (0x1C0), `pGridCallback` (0x1EC, `void *`; a function-pointer type
    breaks rt_p2p_fill_new_peer_struct) and `pf1F4`, `pf1F8`, `pf208`, `pf20C`, `pf210` in place of
    padding. The five callbacks use placeholder types `RT_P2P_CB_A` to `RT_P2P_CB_E`; they only need
    to differ for the schedule (MEDIUS_PATTERNS 13.17), and only `pf1F8`'s `(peerIndex, pUserData)`
    signature is confirmed.
  - New `RT_P2P_OVERLAY_TYPE`, `RT_P2P_CREATE_PARAMS` (0x54), `RT_P2P_CHANNEL_REF` (0x10) and the
    allocation, random, channel-ref and timebase callees.
- rt_udp: forward prototypes for the handlers rt_udp_process_message calls.
- rt_msg_client: `rt_circ_buf_create`.
- StreamMedia: `SMJ` and `SMCParams` views; NetStreamMediaCreateInfo casts its params.
- x509: the assert strings `D_19AA88`..`D_19ABE0`, `X509NAME_STR`, and prototypes for
  ParseX509Name, ParseUTCTime and ParseGENTime. Rodata: ParseX509Name's jump table at 0x0019AC50 to
  0x0019AC68.
- Workaround-looking statements:
  - `__asm__(".p2align 3");` before the loop label in rt_udp_process_message (13.16). It relies on
    the function's retail address (0x01EC0630) being 8-aligned.
  - rt_udp_process_message also exits through `goto done` and sets `result = 0xD2F5` late.
  - rt_p2p_create: `sizeof` products, `(MaxPeers + 31U) >> 5`, the enum overlay type and an early
    `*ppP2P = p;`.
  - x509: `#define item item_.it` over a padded local, split `oid`/`oid2`, and duplicated case
    bodies and tails.
  - NetStreamMediaCreateInfo: `bEncode` typed `void *`, a re-read loop bound and goto-built paths.
  - rt_msg_client: a `for (;;) { ...; break; }` in FUN_01ec4d48 and `__builtin_expect` in
    FUN_01ec8ba8 (12.9e).

Near misses:

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| rt_udp_send | about 2 instructions | `b63A_usQ.c` | `xori v1,v1,0`; `b64A_usdI.c` gets it at the cost of a `move` |
| StreamMediaBufferRequestHandler | about 2 instructions | `b39a_ctx_b64B_brA_gt.c` | loop-entry `move a2,s0` |
| OnReceivedLANFindReply | 2 | `b61B_grA.c` | `lw a1,20(s0)` before `addiu a2` |
| NetStreamMediaRecordVideo | 2 | `b63B_ctx_rvA.c` | `li s6,4` / `li s5,504` around the `jal` |
| FUN_01ec7368 | 3 | `b56B_73C.c` | `andi t5` vs `move` |
| rt_p2p_process_new_peer | 4 | `b64A_npU.c` | `cp.nPeerID` copy in v1; store order |
| FUN_01ec6770 | 8 | `b63A_m67A.c` | switch range check; s0/s1 |
| NetIHostPeerToPeer | 20 | `b64B_hpF.c` | order of the 17 callback copies |
| NetConnect_PeerToPeerUDP | 20 | `b64B_pupE_ctx_der1_hc_02341.c` | same copy block; jtbl 0x00195E70 to 0x00195E90 |
| NetIRequestObjectPrivateOwnership | 27 | `b39a_ctx_rox_n1_r0_o0.c` | `return 0xB` set in v0 before the branch |

Tools: `b64B_hc.py` and `b64B_hc2.py` hill-climb statement order and per-statement variants.

## Medius batch 63 (2026-12-11)

**1,309 Medius functions now compile from C to exact retail bytes** (1,302 after batch 62), plus
the 24 inline-asm functions. 66 non-padding functions are still `INCLUDE_ASM`. The Medius load
segment has 0 differing bytes of 647,072; check_medius reports 1,336 PASS lines.

| Module | Added |
| --- | --- |
| `rt_udp/src/rt_udp.c` | 2: rt_udp_create, FUN_01ec0fa8 (the incoming-connect handler) |
| `rt_util/rt_parse.c` | 1: rt_parse_fragment_message |
| `rt_msg/src/rt_msg_client/rt_msg_client.c` (Sony 3.2) | 1: FUN_01ec3288 (fills the msg-client interface table) |
| `StreamMedia/src/StreamMedia.c` | 1: NetStreamMediaGetChannelOwners |
| `dme_client/src/DmeLocal.c` | 1: NetUpdateAll |
| `dme_object/src/DmeObjectLocal.c` | 1: CheckFieldsForUpdate |

Module changes:

- rt_udp:
  - `rt_udp_mgr_find_channel_ref` declared `int`.
  - New `RT_UDP_CREATE_PARAMS`, `BCRYPT_IFACE`, `KM_Initialize`, and `rt_list_buf_create_pool` and
    `rt_list_buf_create` with their real argument order.
  - Rodata: FUN_01ec0fa8's jump table at 0x001975B0 to 0x001975E8.
- rt_parse: `RT_DATA_INFO` and `RT_DATA_VECTOR` above the function. The object is built with
  `-fno-optimize-sibling-calls` (`MEDIUS_NO_SIBCALL_OBJECTS`).
- rt_msg_client: `gMsgClientInterfacePtr`, `RT_MSGC_IFTBL` and prototypes for the 30 table
  functions. The table lives at 0x001B69D8 (0x78 bytes), which retail addresses as
  `mediusMsgClientMutex + 0x18`; the code reaches it the same way through `MSGC_IF_TBL`. It is
  probably a separate static and could get its own symbol.
- StreamMedia: `NetStreamMediaGetChannelOwners` takes `unsigned int ChannelNum`.
- DmeLocal: `medius_UDPInterface` gains `pf60`..`pf68` and `STREAM_MEDIA_INTERFACE` gains `pf00`
  in place of padding; new `NetUpdateErrors` (0x28 bytes) and `rt_comm_update`.
- DmeObjectLocal: new `CffField`, `CffStruct`, `CffMask`; `NetTypeObjectData` gains `Mask24`,
  `Mask28` and `pTimes` (0x3C) and moves above `MediusObjectLocals`, whose `MaxStructures` (0xF8)
  and `Structures` (0x16C) are cut out of padding. `NetBitMaskSet` takes two arguments.
- Workaround-looking statements:
  - `if (0) { label: ...; goto fail; }` blocks before the loops in rt_udp_create and
    FUN_01ec0fa8 (MEDIUS_PATTERNS 13.14).
  - FUN_01ec0fa8: 13 identical case bodies, `RT_U4BYTE Ref[1]`, a cast call to `rt_time_start`,
    and `*(void **)&` field views (13.15).
  - rt_udp_create stores `Field2C`..`Field38` through `*(void **)&` views (13.1).
  - NetUpdateAll: `int n = sizeof(NetUpdateErrors);` and casts of the `char[]`
    `mediusNetUpdateErrors` (13.15).

Near misses:

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| rt_udp_send | about 2 instructions | `b63A_usQ.c` | retail keeps `xori v1,v1,0` from a late if-conversion |
| OnReceivedLANFindReply | 2 | `b61B_grA.c` | `lw a1,20(s0)` before `addiu a2,s0,24` |
| NetStreamMediaRecordVideo | 2 | `b61B_hrvA.c` | only `li s6,4` goes above the `jal` |
| FUN_01ec7368 | 3 | `b56B_73C.c` | `andi t5` vs `move` |
| rt_udp_process_message | about 6 instructions | `b63A_pmK.c` | loop alignment nop; constants hoisted; s5/s6 |
| FUN_01ec6770 | 8 | `b63A_m67A.c` | switch range check scheduled early |
| NetJoin2 | 9 | `b63B_xnjD_2103.c` | needs three casts; callback load/store order |
| NetCreateP2PInfo | 10 | `b63B_cpP.c` | `xor` with a reused register |
| NetIHostPeerToPeer | 23 | `b63B_hpE.c` | callback-copy store block |
| FUN_01ec7e20 | 25 | `b63A_m7eA.c` | t5/t6/t7 order |

`SendGroupedFieldUpdate` uses `mediusClientTable + 0x208`; DmeObjectLocal also uses +0x8, +0x408 and
+0x608, so 0x001B6C58 is probably a separate 0x200-byte buffer.

## Medius batch 62 (2026-12-11)

**1,302 Medius functions now compile from C to exact retail bytes** (1,298 after batch 61), plus
the 24 inline-asm functions. 73 non-padding functions are still `INCLUDE_ASM`. The Medius load
segment has 0 differing bytes of 647,072; check_medius reports 1,329 PASS lines.

| Module | Added |
| --- | --- |
| `rt_ssl/src/SSLLib.c` | 1: SSL_Callback |
| `rt_libnet/ee/src/libnetb.c` | 1: sceBInetRecvFrom |
| `dme_client/src/DmeGameFind.c` | 1: LANFindPacketHandler |
| `dme_client/src/DmeLocal.c` | 1: MsgClientConnectCallback |

Module changes:

- SSLLib:
  - New `SCB_UE` enum and `SSL_CALLBACK_INFO`. The two size resets are stored through
    `*(SCB_UE *)&` views (MEDIUS_PATTERNS 13.1).
  - Rodata: SSL_Callback's jump table at 0x00199FC0 to 0x0019A06C (cases 9 to 0x33).
  - SSLLib declares `CreateChangeCipherSpecMsg` and `CreateClientFinishedMsg` with a third `nSize`
    argument because retail passes one; ClientMsg.c defines them with two. Both files build and
    match, but the prototypes disagree between the two files.
- libnetb: `int n = 0;` in sceBInetRecvFrom (13.13).
- DmeGameFind: `D_167F18`, a second name `D_167F24_a` for `D_167F24` (13.3), and declarations of
  `SendLANFindResultsOnExchange`, `NetGetConnInfo`, `NetIsPeerToPeerHost` and an unprototyped
  `OnReceivedLANFindRequest`.
- DmeLocal: `rt_comm_linkaddress_isequal` and an `MCCStatusMsg` view of the status message.
- Workaround-looking statements:
  - LANFindPacketHandler re-reads `m.size` through a `volatile` view (13.13), casts the loop
    counter to `unsigned int`, and orders its tail tests for retail's cross-jumped send.
  - MsgClientConnectCallback stores through `int` views of four fields (13.8), copies `ci` into
    `p` and `q`, and sets `port = 0;` before the null test.

Near misses:

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| OnReceivedLANFindReply | 2 | `b61B_grA.c` | `lw a1,20(s0)` before `addiu a2,s0,24` |
| NetStreamMediaRecordVideo | 2 | `b61B_hrvA.c` | only one of `li s6,4` / `li s5,504` goes above the `jal` |
| NetStreamMediaGetChannelOwners | 3 | `b62B_coA.c` | `b` slot: retail `ld s0`, ours `move v0,zero` |
| sceBInetSendEcho | 3 | `b59A_sea.c` | `a0 = m` before the `addr_count = 1` store |
| FUN_01ec7368 | 3 | `b56B_73C.c` | `andi t5` vs `move` |
| SendLANFindReply | 6 | `b62B_slA.c` | retail builds `&b` in a0 and copies it to s0 |
| rt_token_list_release_ownership | 6 | `b60A_tkl.c` | `id`/`pList+byte` s1/s2 |
| rt_p2p_process_grid_data | 8 | `b62A_pgdN.c` | seq/pSeq/cur registers; needs `RT_P2P.pGridCallback` |
| rt_pack_cstring | 12 | `b62A_pcD.c` | return value kept in v0; argument order |
| MediusUpdateUniverseInformation | 23 | `b59B_huuF.c` | retail presets v0 before the `D_169D2C` test |
| FUN_01ec3288 | 30 | `b50A_3288c.c` | only a `volatile` version gets this close |
| PingPacketHandler | 46 | `b62B_pgY.c` | `addu a3; move v1,a3` copy; Latency/IpAddress s0/s1 |

`FUN_01ec3288` addresses a table at 0x001B69D8 as `mediusMsgClientMutex + 0x18`; it is probably a
separate static that needs its own symbol when the function is matched.

## Medius batch 61 (2026-12-11)

**1,298 Medius functions now compile from C to exact retail bytes** (1,287 after batch 60), plus
the 24 inline-asm functions. 77 non-padding functions are still `INCLUDE_ASM`. The Medius load
segment has 0 differing bytes of 647,072; check_medius reports 1,325 PASS lines.

| Module | Added |
| --- | --- |
| `dme_client/src/DmeToken.c` | 2: TokenEvent, TokenHostEvent |
| `rt_ssl/src/ClientMsg.c` | 2: CreateClientHelloMsg, CreateClientKeyExchangeMsg |
| `rt_msg/src/rt_msg_client/rt_msg_client.c` (Sony 3.2) | 2: FUN_01ec4ab8, FUN_01ec4e30 |
| `rt_libnet/common/src/dma_pump.c` | 1: dma_pump_update |
| `rt_udp/src/rt_p2p.c` | 1: rt_p2p_generate_grid_add_peer |
| `rt_udp/src/rt_udp.c` | 1: rt_udp_process_version_exchange |
| `StreamMedia/src/StreamMedia.c` | 1: NetStreamMediaAudioEncodeAndSend |
| `dme_object/src/DmeObjectLocal.c` | 1: CreateGlobalObjectInfo |

Module changes:

- DmeToken: `NetTokenCallbackData` and a padded `NetTokenConnInfo` view of the connection (token
  list at 0x40C, connection type 0x468, `pP2P` 0x474, token callback and user data 0x498/0x49C,
  `bUseToken` 0x4A0), plus the rt_token callees.
- ClientMsg: both builders are `unsigned int F(SSL *, unsigned char *pMsg, unsigned int nSize)`;
  `nSize` is unused (SSL_Callback passes 0x800). New `SSL_RAND16`, `SSL_PREMASTER_BLOCK`,
  `md5Init`, `SHAInit`, `GetCertificatePubKeyLen`, `EncryptByCertificate` and `D_199E40`, the
  assert string `"NULL != pSSL->pServerCert"`. The rodata asm files it under
  `mediusClientMsgSourceFile`; it should get its own name.
- dma_pump: `SIF_DMA` and `sceSifSetDma` move above dma_pump_update; new `sceSifDmaData` (Sony's
  all-`unsigned int` layout) and `sceSifDmaStat`.
- rt_msg_client: `FUN_01ec4e30` takes `unsigned int` arguments; `FUN_01ec4d48`, `FUN_01ec7d38` and
  `rt_timebase_is_query_ready` declared.
- rt_udp has a local `RT_CRYPT_FN3` pointer type for the crypt call.
- No rodata entries.
- Workaround-looking statements:
  - `goto out;` to one `return 0` in rt_p2p_generate_grid_add_peer and
    rt_udp_process_version_exchange (MEDIUS_PATTERNS 13.11), the version-exchange state tests as a
    fallthrough `switch`, and a `do { } while (0);` after its `0x4A` check.
  - `__asm__("" ::: "$2");` in CreateClientKeyExchangeMsg's empty-key return (13.12), a
    `volatile` half-word read in CreateClientHelloMsg (13.13).
  - `dma[n]` with a live `n` in dma_pump_update (13.13).
  - TokenEvent/TokenHostEvent: a 2-case `switch` for the P2P calls and a null test after the
    dereference, as in retail.
  - rt_msg_client: a redundant `else i = 0;` and enum-typed stores (12.9e).

Near misses:

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| SSL_Callback | 2 | `b61B_scbctxE_e0_t2_p0.c` | `eState` loaded after `time`; needs jtbl 0x00199FC0 to 0x0019A06C |
| OnReceivedLANFindReply | 2 | `b61B_grA.c` | `lw a1,20(s0)` before `addiu a2,s0,24` |
| NetStreamMediaRecordVideo | 2 | `b61B_hrvA.c` | `li s6,4` in the `jal` slot |
| NetStreamMediaGetChannelOwners | 3 | `b61B_hcoP.c` | `beqzl` vs `beqz` |
| FUN_01ec7368 | 3 | `b56B_73C.c` | `andi` vs `move` |
| rt_token_list_release_ownership | 6 | `b60A_tkl.c` | `id`/`pList+byte` s1/s2 |
| StreamMediaBufferRequestHandler | 8 | `b61B_hbrJ.c` | needs GetChannelOwners compiled above it |
| rt_p2p_process_grid_data | 9 | `b61A_pgdR.c` | `(short)seq >= 0` return; needs `RT_P2P.pGridCallback` at 0x1EC |
| CheckFieldsForUpdate | 10 | `b61B_hcfG.c` | |
| FUN_01ec6770 | 17 | `b50B_6770m.c` | needs crypt-IF slots, jtbl 0x00197AC4 and strings |
| FUN_01ec4d48 | 19 | `b50A_4d48a.c` | last `bnez` becomes `bnezl` |
| NetICreateObject | 21 | `b61B_hncG.c` | |
| NetJoin2 | 24 | `b61B_hnjC.c` | |
| rt_comm_platform_create | about 47 | `b61A_cpcJ.c` | size 0x370 vs 0x380; s7/s8 and loop registers |

## Medius batch 60 (2026-12-11)

**1,287 Medius functions now compile from C to exact retail bytes** (1,278 after batch 59), plus
the 24 inline-asm functions. 88 non-padding functions are still `INCLUDE_ASM`. The Medius load
segment has 0 differing bytes of 647,072; check_medius reports 1,314 PASS lines.

| Module | Added |
| --- | --- |
| `rt_msg/src/rt_msg_client/rt_msg_client.c` (Sony 3.2) | 5: FUN_01ec4318, FUN_01ec8aa8, FUN_01ec77c0, FUN_01ec8290, FUN_01ec7140 |
| `rt_crypt/src/LargeInt.c` | 2: EMOD, EMODM |
| `dme_client/src/DmeLocal.c` | 1: NetIsPeerToPeerHost |
| `rt_comm/src/ps2/scei/rt_comm_platform.c` | 1: rt_comm_platform_wait_for_interface_startup |

Module and config changes:

- New symbol `mediusCommPlatformInterfaceList = 0x001B2640` in `config/symbols_core.text.txt`.
  Retail addresses it as `gCryptInterface + 0x80`; it is the 32-word interface list that ends at
  `mediusCommInetClient` (0x001B26C0), filled by `sceInetGetInterfaceList(..., 0x20)`.
- rt_msg_client:
  - `RT_MSGC_CRYPT_IF` gains `fn14` `(id, x)` and `fn18` `(id, x, y)`.
  - `FUN_01ec4318(int *handle, void *req)`; its caller casts.
  - New `RT_MSGC_OPTS`, `RT_MSGC_TYPE`, `RT_MSGC_CREQ`, `RT_MSGC_CONN`, the rt_comm and rt_circ_buf
    callees, `FUN_01ec4e30`, `printf`, `strlen` and `D_16953C`.
  - Rodata: FUN_01ec8aa8's `printf` string at 0x00197B78 to 0x00197BB8.
- LargeInt declares MULT, XMOD, MontPro, `__assert`, `D_196608`, `D_196670` and `D_1693C8`.
  EMOD and EMODM matched on statement order alone: `nBits--` first, `n = nBits` after the mask
  shift, `w = n / 32` before `if (n)`, and in EMODM `inv = -inv` above MODIP.
- Workaround-looking statements:
  - rt_comm_platform_wait_for_interface_startup: the `ret`/`goto out` shape (MEDIUS_PATTERNS 13.9).
  - NetIsPeerToPeerHost: `__asm__("");` in the null-pointer return and a `goto host;` into the
    final `if` (13.10).
  - rt_msg_client: `__builtin_expect` in FUN_01ec77c0, a local pointer to `D_169544` in
    FUN_01ec4318, a local `0xF9` mask and a `D_16953C` copy for `strlen` in FUN_01ec8290, the
    callback argument order in FUN_01ec8aa8, and `recvd = 0;` at the top of FUN_01ec7140's loop
    (MEDIUS_PATTERNS 12.9e).

Near misses:

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| OnReceivedLANFindReply | 2 | `b59B_grctx3.c` | f14 load priority (anti-dependences on the f1C/f20 stores) |
| NetStreamMediaRecordVideo | 2 | `b60B_hrvD.c` | `li s6,4` in the `jal` slot, retail `li s5,504` |
| NetStreamMediaGetChannelOwners | 3 | `b59B_hcoO.c` | `beqzl` vs `beqz; move v0,zero` |
| sceBInetRecvFrom | 3 | `b60A_rfm.c` | retail moves the guard load to s0; ours reloads |
| sceBInetSendEcho | 3 | `b59A_sea.c` | `a0 = m` before the `addr_count = 1` store |
| FUN_01ec7368 | 3 | `b56B_73C.c` | `andi t5` vs `move` |
| FUN_01ec4ab8 | 4 | `b50A_4ab8a.c` | prologue store/load order |
| rt_token_list_release_ownership | 6 | `b60A_tkl.c` | `pList+byte` and `id` s1/s2 |
| SendLANFindReply | 6 | `b60B_gslA.c` | `addiu a0; jal; move s1,a0` |
| GetFreeNetObjectBlock | 6 | `b53B_gfA.c` | `c`/`start` v1/a0 |
| rt_udp_connect | 8 | `b60A_cnbase_c0_t0010_20134.c` | m1C load after the address copy |
| rt_p2p_connect | 8 | `b59A_h_pcd.c` | pAltConnection/VirtualPort load order |
| dma_pump_get_block | 9 | `b59A_dga.c` | `rd+8` register priority |
| NetCreateP2PInfo | 12 | `b59B_cpctx3_B2t0.c` | `xor` vs `xori` |
| RSA2048Encrypt | 12 | `b58A_r2kT.c` | pMod/nData s1/s2 |
| rt_pack_cstring | 13 | `b60A_pcm.c` | argument order and lastError register |
| PingPacketHandler | 52 | `b60B_pgC.c` | reply path matches; echo-path copy and s0/s1 |

## Medius batch 59 (2026-12-11)

**1,278 Medius functions now compile from C to exact retail bytes** (1,268 after batch 58), plus
the 24 inline-asm functions. 97 non-padding functions are still `INCLUDE_ASM`. The Medius load
segment has 0 differing bytes of 647,072; check_medius reports 1,305 PASS lines.

| Module | Added |
| --- | --- |
| `rt_util/rt_token.c` | 3: rt_token_update_ownership, rt_token_release_ownership, rt_token_create_table |
| `dme_client/src/DmeLocal.c` | 2: MyClientConnectsPeerToPeer, NetIResolveAddr |
| `rt_ssl/src/SSLLib.c` | 2: ParseHandshake, ParseServerHello |
| `rt_util/ps2/rt_time_platform.c` | 1: rt_time_platform_update_base |
| `dme_client/src/DmeGameFind.c` | 1: InitLANFindReply |
| `StreamMedia/src/sequence.c` | 1: GetSequenceData |

Module changes:

- DmeLocal:
  - `rt_comm_linkaddress_toint` returns `int`.
  - `DmeGlobals.f14` is `void *`; `medius_UDPInterface.pfSendTo` takes `void *` first and
    `pfEnable` takes `void **`.
  - New `NetClientStatus` enum for `NetTypeClientInfo.ClientStatus`; `Field14` is typed
    `NetConnectStatus` as a stand-in (the same enum for both is 5 words off).
  - NetIResolveAddr has its own parameter and UDP-resolve types above it, and reads the NAT
    address through `mediusNatServiceAddr_b` (MEDIUS_PATTERNS 13.3).
- DmeGameFind: `LFPeerDesc`, `LFReplyBuf`, `LFExtra`, `LFConn` and the `LFE` enum above
  InitLANFindReply; `D_167F24`, `D_167F28`; `NetIGetValidClientCount` declared with `LFConn *`
  (DmeLocal's definition takes `NetTypeConnectionInfo *`).
- SSLLib declares `D_19A110`, `D_19A128`, `D_19A1B8`, `D_19A200`, `D_19A218`. Rodata:
  ParseHandshake's jump table at 0x0019A140 to 0x0019A194.
- rt_time_platform_update_base is the old `tp8.c` body; it was 31 words off outside the module
  and matches inside it.
- New symbols defined only in `undefined_syms_auto.txt`: `D_167F24`, `D_167F28` and the five SSLLib
  labels.
- The DmeLocal and DmeGameFind field types were picked by compiling every `int`/`void *`/enum
  combination (MEDIUS_PATTERNS 13.8), so they are guesses that fit the schedule, not recovered
  types.
- Workaround-looking statements:
  - `__asm__("");` after each `rt_token_add_ownership` call in rt_token_update_ownership, and
    before the error assignment in rt_token_release_ownership and rt_token_create_table
    (MEDIUS_PATTERNS 13.7).
  - `do { } while (0);` at the top of GetSequenceData's `for(;;)`, with gotos.
  - ParseServerHello builds its byte count in steps; ParseHandshake keeps a separate `type` for
    the switch.
  - MyClientConnectsPeerToPeer stores a `NetConnectStatus` value in a `NetErrorCode`.

Near misses:

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| rt_comm_platform_wait_for_interface_startup | 1 | `b57A_wwd.c` | `blezl s3`: `li v0,0xC350` taken from the return block |
| OnReceivedLANFindReply | 2 | `b59B_grctx3.c` | `lw a1,20(s0)` before `addiu a2,s0,24` |
| NetStreamMediaGetChannelOwners | 3 | `b59B_hcoO.c` | extra `move v0,zero`; needs `unsigned int ChannelNum` |
| sceBInetSendEcho | 3 | `b59A_sea.c` | `a0 = m` set before the `addr_count = 1` store |
| NetStreamMediaRecordVideo | 5 | `b59B_hrvI.c` | `sb`/`sw` order, `li s6,4` |
| sceBInetRecvFrom | 6 | `b59A_rfh.c` | `d->s1` in v1, `slt` operand |
| SendLANFindReply | 6 | `b55A_gslC.c` | retail sets a0 then `move s1,a0` |
| rt_p2p_connect | 8 | `b59A_h_pcd.c` | `pAltConnection` and VirtualPort load order |
| dma_pump_get_block | 9 | `b59A_dga.c` | `rd+8` hoisted above the early return |
| rt_udp_connect | 9 | `b59A_h_cne_v1.c` | VirtualPort against the address copy |
| NetCreateP2PInfo | 12 | `b59B_cpctx3_B2t0.c` | `xor` vs `xori`; `p` store order |
| AddVSequence | 13 | `b59B_havA.c` | seq in a0, retail a3 |
| rt_pack_cstring | 13 | `b54B_pcA.c` | `lastError = 2` crossjumped into the final store |
| rt_parse_fragment_message | 23 | `b59A_pfe.c` (24) | divide trap and store schedule |
| MediusUpdateUniverseInformation | 23 | `b59B_huuE.c` | hoisted `move v0,zero` |

Tools added in `build/medius-work/claude/`: `b59B_var.py` compiles every variant a generator
yields and scores it against retail (`b59B_g*.py` are the generators); `b59A_cc.sh` compiles a
file with RTL dumps.

## Medius batch 58 (2026-12-10)

**1,268 Medius functions now compile from C to exact retail bytes** (1,260 after batch 57), plus
the 24 inline-asm functions. 107 non-padding functions are still `INCLUDE_ASM`. The Medius load
segment has 0 differing bytes of 647,072; check_medius reports 1,295 PASS lines.

| Module | Added |
| --- | --- |
| `dme_object/src/DmeObjectLocal.c` | 2: AddToObjectUpdateList, NetILeave |
| `dme_client/src/DmeMetrics.c` | 1: MetricsEvent (new integrated module) |
| `MediusClientLibrary/src/MediusClient.c` | 1: MediusDisconnect |
| `rt_msg/src/rt_msg_client/rt_msg_client.c` (Sony 3.2) | 1: FUN_01ec8930 |
| `rt_ssl/src/SSLLib.c` | 1: CreateNetMsg |
| `rt_crypt/src/rt_crypt.c` | 1: KM_Decrypt2 |
| `rt_ssl/src/master_secret.c` | 1: CalcKeysFromMaster |

Module changes:

- DmeObjectLocal: `MediusObjectLocals.pfJoinCallback` is `void (*)(int *)` (the caller passes an
  `int` array). As `void (*)(void *)` it shared an alias set with `pfSMCallback` and NetILeave's
  stores came out in the wrong order (MEDIUS_PATTERNS 13.1).
- MediusClient: `ConnectionHandle` in `NetDisconnectParams` and `MediusDisconnectParams` is
  `void *`.
- DmeMetrics: new `NetLatencyMetrics`, `NetLatencyMetricsDataArgs` and
  `NetLatencyMetricsCallback`; `D_167F80` is the callback. MetricsEvent is 0xC4 bytes; the word
  before `func_01EA6250` is alignment.
- rt_msg_client: `D_197B38` and `FUN_0011d6c8` declared; FUN_01ec8930 calls FUN_01ec78e8 with four
  arguments through a `VERCHK` cast, because retail passes one more than the module's definition
  takes. `ver` is `unsigned short`.
- SSLLib declares `D_19A380`; master_secret declares `D_19A4A0`, `D_19A4A8`, `D_19A4F8` and
  `__assert`. These labels exist only in the rodata asm and `undefined_syms_auto.txt`.
  CalcKeysFromMaster takes `unsigned char *pSSL` and uses raw offsets, as the module has no SSL
  struct yet.
- Workaround-looking statements:
  - `__asm__("");` before AddToObjectUpdateList's loop (MEDIUS_PATTERNS 13.7).
  - KM_Decrypt2 keeps an inner `(nSignature & 0xE0000000) == 0x80000000` branch that cannot run;
    it gives the unused `RSA_KEYPAIR` in the frame.
  - `(int)` casts in MetricsEvent.

Near misses:

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| FUN_01ec7368 | 3 | `b56B_73C.c` | `andi t5,s4,0xff` for retail's `move`; `li t5,1` order |
| FUN_01ec4318 | 4 | `b58A_4318a.c` | `*handle = D_169544 + 1` t6/t7; needs crypt-IF slots fn14/fn18 |
| FUN_01ec8aa8 | 4 | `b56B_8aC.c` | `lhu a1` before `lw a0` in the callback block |
| FUN_01ec4ab8 | 4 | `b50A_4ab8a.c` | `sb 0xA5` before the two `sw zero` |
| InitLANFindReply | 4 | `b58B_ginA.c` | first four `desc` loads; all 5,040 store orders tried |
| FUN_01ec77c0 | 5 | `b50B_77c0o.c` | buf/sent s1/s2 |
| GetFreeNetObjectBlock | 6 | `b53B_gfA.c` | `c`/`start` in v1/a0 |
| NetStreamMediaRecordVideo | 7 | `b57B_rvF.c` | data-message loads; `li s6,4` in the `jal` slot |
| MyClientConnectsPeerToPeer | 8 | `b57B_mccB.c` | all 40,320 store orders tried; likely field types |
| NetIResolveAddr | 8 | `b58B_rsvC.c` | gUDP/gDmeGlobals load order |
| FUN_01ec8290 | 9 | `b50B_8290w.c` | `andi 0xf9` vs `li -7; and` |
| NetStreamMediaGetChannelOwners | 10 | `b58B_coU.c` | null-owners exit `beqzl` vs `bnel; b` |
| RSA2048Encrypt | 12 | `b58A_r2kT.c` | pMod/nData s1/s2 |
| EMOD | 15 | `b58A_lemN.c` | `nBits` and `n` share a register |
| EMODM | 21 | `b58A_lmmE.c` | same, plus pBase/nBits s1/s2 |

Tools added in `build/medius-work/claude/`: `b58B_perm2.py` tries every order of a set of
statements (about 0.15 s each); `b58B_norm.py` normalises gcc `-S` output against the retail `.s`.
The rt_msg_client probe needs `b58A_p32.sh`, because `b38_ctx.py` rewrites
`#include "medius_asm.h"` to the module directory.

## Medius batch 57 (2026-12-10)

**1,260 Medius functions now compile from C to exact retail bytes** (1,251 after batch 56), and
**24 hand-written functions are inline asm** (DECISIONS D22, counted separately). No hand-written
Medius code is left in `INCLUDE_ASM`; what remains there is C still to recover plus the `func_*`
padding. The Medius load segment at 0x01E9A000 has 0 differing bytes of 647,072.

C matches:

| Module | Added |
| --- | --- |
| `rt_udp/src/rt_p2p.c` | 3: rt_p2p_send, rt_p2p_determine_new_host, rt_p2p_process_token_data |
| `rt_comm/src/rt_comm.c` | 1: rt_comm_skip_query_section |
| `rt_crypt/src/rt_crypt_client.c` | 1: KM_GetMediusPublicKey (new integrated module) |
| `rt_udp/src/rt_udp.c` | 1: rt_udp_send_list |
| `rt_udp/src/rt_udp_mgr.c` | 1: rt_udp_mgr_get_channel_ref |
| `dme_object/src/ClientMgr.c` | 1: NetISendMyClientUpdate |
| `dme_object/src/DmeObjectLocal.c` | 1: NetIRequestCreateRemoteNamedObject |

Hand-written functions as inline asm:

| Module | Functions |
| --- | --- |
| `rt_crypt/src/ps2/LargeInt_platform.c` | 11: lintGetBits, IsGreater, IsNotSmaller, ShiftRight, ShiftLeft, lintAddIP, lintSubIP, MODIP, MULT, XMOD, MontPro |
| `rt_crypt/src/ps2/RC_platform.c` | 4: RCInitialize, RCSaltyInitialize, RCEncrypt, RCDecrypt |
| `rt_crypt/src/ps2/SHA1_platform.c` | 3: SHSTransform, longReverse, SHAtoByte |
| `rt_crypt/src/ps2/md5_platform.c` | 2: md5Transform, md5Encode |
| `rt_util/ps2/rt_mtrandgen_platform.c` | 2: ScrambleSeed, setNewSeed_platform |
| `rt_util/ps2/rt_time_platform.c` | 1: rt_time_platform_timer_getcount |
| `rt_msg/src/rt_msg_client/rt_msg_client.c` (Sony 3.2) | 1: func_01EC8E00 |

Inline-asm conversion:

- Each function keeps its real prototype (from the headers; MULT, XMOD, MontPro, IsGreater and
  ScrambleSeed take theirs from the registers the asm reads). The body is the retail instructions
  from the function's start to its end label, with retail's labels, in
  `__asm__ volatile(".set noreorder\n.set noat\n" ... ".set at\n.set reorder\n" MEDIUS_ASM_TAIL(name) : : : "memory")`.
- `MEDIUS_ASM_TAIL` (`code/include/medius_asm.h`) closes the function with `.end` where its code
  ends, so the symbol keeps its retail size, then moves the `j $31` the compiler appends into
  `.discard_medius_<name>` under a local `.ent`; the linker's `/DISCARD/` drops it. GAME_ASM_TAIL's
  plain section switch left a size of 8 and `.begin/.bend` warnings with the 2.96 assembler.
- Padding `nop`s after a function's end label stay outside it: the slot fills them.
- Splat wrote two RC constants as fake symbols (`%hi(D_FCFDFEFF)`); the bodies use the
  immediates from the encodings.
- The five `*_platform` modules and rt_crypt_client are newly integrated (slot blocks, Makefile
  objects, check ranges). `build/medius-work/hand_asm.py` generates the bodies.

Module changes for the C matches:

- `rt_p2p_send` has a full prototype in rt_p2p.c.
- KM_GetMediusPublicKey copies `D_16AC28`, defined only in `undefined_syms_auto.txt`.
- Rodata: rt_p2p_process_token_data's jump table at 0x00197460 to 0x00197498.
- Shapes:
  - NetISendMyClientUpdate and NetIRequestCreateRemoteNamedObject read `MaxClients` into a local
    before storing `MessageType`, then store `max_id`.
  - rt_p2p_process_token_data tests the callback in each arm, so the two 9-argument blocks stay
    apart.
  - rt_udp_send_list uses two `RT_U2BYTE` locals instead of a 16-byte-padded struct, with dead
    pointers to them fixing the stack order.
- Workaround-looking statements:
  - `do { } while (0);` barriers: two in rt_comm_skip_query_section and one in
    KM_GetMediusPublicKey.
  - A copy of the counter in rt_udp_mgr_get_channel_ref.

Near misses (best files in `build/medius-work/claude/`):

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| rt_comm_platform_wait_for_interface_startup | 1 | `b57A_wwd.c` | `blezl s3` where retail has `blez` |
| AddToObjectUpdateList | 1 | `b55B_atuB.c` | `bnez` threaded past the loop guard |
| MetricsEvent | 2 | `b54B_dmetM.c` | `lw pUserData` before `lw m.LatencyMin` |
| NetILeave | 2 | `b51B_lvF.c` | final store order |
| rt_token_create_table | 5 | `b55B_tcA.c` | `beqzl; lw; b exit; li` layout |
| NetIResolveAddr | 6 | `b57B_rsvD.c` | gUDP/gDmeGlobals load order; Port in v1 |
| NetStreamMediaRecordVideo | 7 | `b57B_rvF.c` | data-message load order; `li s6,4` in the `jal` slot |
| MyClientConnectsPeerToPeer | 8 | `b57B_mccB.c` | store placement against the pCI reloads |
| rt_udp_connect | 11 | `b57A_cnq_best.c` | param-copy load order |
| rt_p2p_connect | 14 | `b57A_p2pcng.c` | `VirtualPort` load against the `sh` store |
| KM_Decrypt2 | 17 | `b57A_kdm.c` | `li v0,-1` placement; `li a3` before the second KM_SHA1 |
| process_nat_resolution_timeslice | 17 | `b57A_una.c` | port/nRead store order |
| rt_parse_fragment_message | 23 | `b43a_pfm_f.c` | `(max-23)+Length` reassociated |
| rt_token_update_ownership | 32 | `b57A_tua.c` | the three `rt_token_add_ownership` tails crossjumped |
| rt_p2p_get_peer_address | 37 | `b57A_p2pgpf.c` | `pIP` allocation priority |

## Medius batch 56 (2026-12-10)

**1,251 Medius functions now compile to exact retail bytes** (1,236 after batch 55). The Medius
load segment at 0x01E9A000 has 0 differing bytes of 647,072.

| Module | Added |
| --- | --- |
| `rt_libnet/ee/src/libnetb.c` | 4: sceBInetRecv, sceBInetRecvEcho, process_data_block, process_control_block |
| `StreamMedia/src/StreamMedia.c` | 3: NetStreamMediaRecordAudio, NetStreamMediaPlayAudio, NetStreamMediaPlayVideo |
| `rt_msg/src/rt_msg_client/rt_msg_client.c` (Sony 3.2) | 2: FUN_01ec63c0, FUN_01ec7920 |
| `MediusDList/src/MediusDType.c` | 2: getFieldId___dupe2, createMask |
| `rt_crypt/src/LargeInt.c` | 2: lintIncrement, QRMOD |
| `rt_cert/src/x509.c` | 1: ParseCertificate |
| `rt_ssl/src/ClientMsg.c` | 1: CreateClientFinishedMsg |

Module changes:

- No existing prototype changed.
- libnetb: new address views `BIP4`, `BPORT`, `BSOCKADDR` and `BINET_ADDR_BLOCK`.
  sceBInetRecvEcho copies the port with `__builtin_memcpy`; the receive functions load
  `cid->p_sync_buf` before the `b_sync_outstanding` test so it fills the delay slot.
- StreamMedia: padding in `NetTypeStreamMediaInfo` and `VCODEC_JPEG_INTERFACE` becomes named
  fields at the same offsets.
- MediusDType: createMask reads its variable arguments through a `char *` pointer built from
  `__builtin_next_arg`/`__builtin_args_info` and a statement-expression `VARG` macro; stdarg's
  `va_arg` does not match.
- x509 and ClientMsg reach existing assert strings through `D_19AA70` (0x0019AA70) and
  `D_199E68` (0x00199E68). Both, like `D_19A380`, exist only in `undefined_syms_auto.txt`.
- No new rodata. lintIncrement keeps retail's `.align 3`.
- rt_msg_client shapes:
  - FUN_01ec63c0 starts with `char *d = p;` so `d` stays in a2.
  - FUN_01ec7920 computes the memset size in a block before the call.
- Workaround-looking statements:
  - `do { } while (0);` in process_control_block and twice in ParseCertificate.
  - ParseCertificate wraps its `ASN1ITEM` in a padded struct (`#define item item_.it`).
  - lintIncrement jumps into its loop test with `goto`.
  - CreateClientFinishedMsg passes the literal `0x24` instead of `len`.

Near misses (best files in `build/medius-work/claude/`):

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| FUN_01ec8930 (3.2) | 2 | `b47E_8930.c` | retail passes `ver % 100` from a second `mfhi`, unmasked |
| FUN_01ec7368 (3.2) | 3 | `b56B_73C.c` | `andi t5,s4,0xff` where retail moves; `li t5,1`/`lbu` order |
| sceBInetSendEcho | 3 | `b56B_seeA.c` | constant 1 in a1 (retail a0); one store swap |
| FUN_01ec8aa8 (3.2) | 4 | `b56B_8aC.c` | `lhu` order; needs D_197B78 as rodata |
| FUN_01ec4ab8 (3.2) | 4 | `b50A_4ab8a.c` | `sb 0xA5` after the two `sw zero` |
| FUN_01ec77c0 (3.2) | 5 | `b50B_77c0o.c` | buf/sent in s1/s2 |
| sceBInetRecvFrom | 6 | `b56B_rfR.c` | second min copy uses `movz` where retail reloads and uses `movn` |
| CreateNetMsg | 6 | `b54B_cnA.c` | `total` in s2, retail s4 |
| FUN_01ec8290 (3.2) | 9 | `b50B_8290w.c` | flags AND narrowed to QImode; s0/s1 swap |
| NetStreamMediaGetChannelOwners | 10 | `b56A_coL.c` | needs `ChannelNum` as `unsigned int` |
| rt_pack_cstring | 13 | `b54B_pcA.c` | `lastError = 2` cross-jumps into the final store |
| FUN_01ec4d48 (3.2) | 19 | `b50A_4d48a.c` | last `bnez` filled from the target |
| sceBInetVSendTo | 21 | `b56B_vstA.c` | `m`/cid_b in s0/s1 |
| FUN_01ec8ba8 (3.2) | 23 | `b50B_8ba8m.c` | p and `&A[ci]` in s2/s3 |
| MediusUpdateUniverseInformation | 23 | `b56A_uuK.c` | result in a1 |
| sceBInetSendTo | 28 | `b56B_stoA.c` | `pk`/count in s0/s1 |
| ParseX509Name | 41 | `b56A_xpnE.c` | unscheduled loop tail; needs `jtbl_0019AC50` (0x0019AC50 to 0x0019AC68) |
| CreateClientKeyExchangeMsg | 112 | `b56A_ckA.c` | s-registers rotated; random-loop shifts |

## Medius batch 55 (2026-12-10)

**1,236 Medius functions now compile to exact retail bytes** (1,216 after batch 54). The Medius
load segment at 0x01E9A000 has 0 differing bytes of 647,072. All 20 are ee-gcc 2.96 modules.

| Module | Added |
| --- | --- |
| `dme_client/src/DmeLocal.c` | 6: NetISendTo, NetSendMessageByTCP, NetIDisconnect, NetGetClientPingInfo, NetCheckForPingTimeouts, udp_resolve_cb |
| `rt_udp/src/rt_p2p.c` | 4: rt_p2p_quit_overlay, rt_p2p_process_join_overlay, rt_p2p_generate_grid_fill_empties, rt_p2p_process_game_session_key |
| `rt_util/rt_circ_buf.c` | 2: rt_circ_buf_free, rt_circ_buf_use |
| `dme_object/src/DmeObjectRegister.c` | 2: NetIRegisterStructure, NetIRegisterObjectFilter |
| `dme_object/src/DmeObjectLocal.c` | 2: LocalObjectName2Index, SendCloseDataStream |
| `rt_udp/src/rt_udp.c` | 1: rt_udp_broadcast |
| `rt_comm/src/rt_comm.c` | 1: rt_comm_get_host_by_name_nb |
| `rt_util/rt_parse.c` | 1: rt_parse_register |
| `dme_client/src/DmeGameFind.c` | 1: OnReceivedLANFindRequest |

Module changes:

- DmeLocal:
  - `rt_time_get_local` and `rt_comm_linkaddress_toext` return `int`.
  - `pfSendTo` takes `unsigned int Port`.
  - `rt_p2p_disconnect` is `void (*)(void *)`.
  - Each change keeps every function in the module matching. Declaring a callee `int` fixed most
    of the `v0`/`v1` swaps (MEDIUS_PATTERNS 13.1).
  - udp_resolve_cb calls through `mediusNatServiceAddr_b + 0x18`, a second C name for
    `mediusNatServiceAddr` (13.3).
- rt_udp: `rt_udp_broadcast` has a full prototype; rt_p2p.c keeps its own declaration.
- DmeObjectRegister: `RFH.Flags` must be `char *`; with `void *` the store moves.
- No new rodata.
- New shapes are in MEDIUS_PATTERNS section 13. Its "Unsolved patterns" list now names only
  functions that are still assembly.
- Workaround-looking statements:
  - `do { } while (0);` is a scheduling barrier in rt_circ_buf_free, rt_circ_buf_use,
    rt_p2p_quit_overlay and rt_udp_broadcast; the original may have had an empty debug macro there.
  - Dead zero initialisers give retail's extra register copy in rt_parse_register,
    rt_p2p_process_join_overlay and rt_p2p_generate_grid_fill_empties.
  - rt_comm_get_host_by_name_nb uses a shared `ret:` label.
- rt_parse.c still needs `-fno-optimize-sibling-calls` (`MEDIUS_NO_SIBCALL_OBJECTS`).

Near misses (best files in `build/medius-work/claude/`):

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| AddToObjectUpdateList | 1 | `b55B_atuB.c` | gcc threads the `bnez` past a redundant loop guard |
| rt_comm_skip_query_section | 2 | `b54B_sqA.c` | `li v0,0xC35A` before `addiu v1,5` |
| rt_p2p_determine_new_host | 2 | `b51A_dha.c` | `li 0xFFFE`/`li 0xFFFF` order |
| NetISendMyClientUpdate | 2 | `b54B_dsmcG.c` | MessageData/MessageLength store order |
| MetricsEvent | 2 | `b54B_dmetM.c` | load order |
| NetILeave | 2 | `b51B_lvF.c` | final store order |
| rt_p2p_send | 4 | `b51A_snf.c` | constant 2 and the entry address in v1/a0 |
| InitLANFindReply | 4 | `b55A_ginD.c` | first desc load order |
| rt_token_create_table | 5 | `b55B_tcA.c` | retail keeps `beqzl; lw; b exit; li 0xDAC4`; the delay-slot pass predicts the branch the other way |
| SendLANFindReply | 6 | `b55A_gslC.c` | `&a` built in a0 and copied to s1; one delay slot |
| NetIResolveAddr | 11 | `b55A_rsvF.c` | `lhu Port` scheduled early; needs `rt_comm_linkaddress_toint` returning `int` |
| MyClientConnectsPeerToPeer | 12 | `b51B_mccC.c` | pCI reload and store order |
| OnReceivedLANFindReply | 13 | `b55A_grpA.c` | registers after sprintf |
| rt_token_release_ownership | 13 | `b55B_trP.c` | as rt_token_create_table |
| NetIRequestCreateRemoteNamedObject | 18 | `b39b_ncrno3.c` | delay-slot fill |
| rt_udp_calculate_rto | 20 | `b55B_ucrE.c` | srtt/rttvar in t3/t2 |
| NetIsPeerToPeerHost | 48 | `b55A_hostA.c` | retail keeps `bnez; b exit; li 0x17` |
| NetIReleaseObjectPrivateOwnership | 58 | `b55B_ropC.c` | s-registers rotated |

## Medius batch 54 (2026-12-10)

**1,216 Medius functions now compile to exact retail bytes** (1,174 after batch 53). The Medius
load segment at 0x01E9A000 has 0 differing bytes of 647,072. All 42 are ee-gcc 2.96 modules.

| Module | Added |
| --- | --- |
| `MediusDList/src/MediusDArgList.c` | 6: popField, popFieldData, pushField, pushRowData, FlushField_, MediusDArgList_popRowData |
| `MediusDList/src/MediusDList.c` | 5: SendSubscription_, subscribe, SendDRequest_, UpdateDList_, ParseMsg_ |
| `MediusDList/src/MediusDField.c` | 3: copy, get, set |
| `rt_libnet/common/src/dma_pump.c` | 3: dma_pump_startup, dma_pump_request_block, dma_pump_release_block |
| `rt_util/rt_circ_buf.c` | 2: rt_circ_buf_copy, rt_circ_buf_normalize_with_buf |
| `rt_util/ps2/rt_ac_util.c` | 2: rt_ac_get_thread_info, rt_ac_iop_query |
| `dme_client/src/DmeList.c` | 2: NetGenerateClientList, NetGenerateJoinedClientList |
| `dme_client/src/DmeAddress.c` | 2: StringAddressToNetAddress, NetIAddressToStringAddress |
| `dme_client/src/DmeMessage.c` | 2: RequestServersPacketHandler, UpdateClientStatusPacketHandler |
| `MediusClientLibrary/src/MediusFileServices.c` | 2: MediusFileUpload, MediusFileInitAttributes |
| `StreamMedia/src/vsequence.c` | 2: GetVDataBytes, GetVSequenceData |
| `rt_comm/src/ps2/scei/rt_comm_platform.c` | 1: rt_comm_platform_resolve_interface |
| `dme_object/src/ClientMgr.c` | 1: NetFreeClient |
| `dme_object/src/DmeObjectRegister.c` | 1: NetIRegisterObjectStart |
| `dme_object/src/DmeObject.c` | 1: NetRegisterStructure |
| `dme_client/src/DmeToken.c` | 1: HostProcessTokenMessage |
| `MediusDList/src/MediusDList_shared.c` | 1: MediusDListSubscribePack |
| `MediusDList/src/MediusDType.c` | 1: create___dupe2 |
| `MediusClientLibrary/src/register.c` | 1: RegisterPackets (new integrated module) |
| `MediusClientLibrary/src/callback.c` | 1: MediusUniqueCallbackUniverseVariableInfoHandler |
| `MediusMessage/src/MediusMessage.c` | 1: send |
| `StreamMedia/src/codec.c` | 1: CreateCodec |

Module changes:

- register.c is newly integrated (integrate.py, Makefile object list, slot block). Its segment ends at
  0x01EDEB28, one `nop` past `func_01EDEAB8`'s end label, which stays assembly.
- Prototype changes:
  - `ParseMsg_` returns `int`.
  - `rt_comm_platform_resolve_interface` returns `void *` (it returns the interface in v0).
  - `GetVDataBytes` returns `unsigned int`.
  - `MediusDFieldDef.check`/`pack` are typed function pointers.
- MediusDList: `MediusMessageInterface` and `MediusDTypeInterface` gain the slots the new
  functions call. DArgList reaches the DField table through `D_199018`, the table base (MediusDField_I
  is its +0x18 slot); going through an offset from MediusDField_I schedules differently.
  `D_199018` and `D_1994A8` only exist in `undefined_syms_auto.txt`.
- Rodata:
  - ParseMsg_'s jump table at 0x00199140 to 0x00199154.
  - CreateCodec's two tables at 0x00197D20 to 0x00197D34 and 0x00197D40 to 0x00197D54
    (`.rodata` and `.rodata.1`).
  - Jump tables for StringAddressToNetAddress (0x00195BA0 to 0x00195BC4),
    NetIAddressToStringAddress (0x00195C00 to 0x00195C24), UpdateClientStatusPacketHandler
    (0x00195FA0 to 0x00195FB8) and HostProcessTokenMessage (0x00196090 to 0x001960A8).
- C shapes:
  - ParseMsg_ uses `for` loops, loop exits that `break` out of the switch, and
    `case 1: default: if (state != 1) return -0x15; break;` before one `return 0`; otherwise gcc
    emits `movz`.
  - UpdateDList_ indexes the flag array at each use (`((int *)p)[id]`); a pointer local swaps
    the `addu` operands.
  - pushField computes the mask before the `0xFFFF` check, which fixes the `li v1,-1` hoist.
  - callback.c copies with `__builtin_memcpy`; struct assignment lets the header copies reorder.
  - Three matches rely on statements that look like workarounds: `gObjectInterfacePtr =
    gObjectInterfacePtr;` in NetFreeClient and `mediusStubCodecHandle = mediusStubCodecHandle;`
    in NetIRegisterObjectStart, both to stop a sibling call; and a `volatile` reread of
    `pump->wr` in dma_pump_request_block.
- Probing: probe.py picks the wrong `.s` for names that exist in several modules (copy, get,
  set, send). `claude/b54A_probe.py` and `b54A_pr.sh` prefer the Medius file and compare
  relocation symbols. `claude/b54B_pr.sh` adds the module directory as an include path.
- Platform assembly, skipped: rt_time_platform_timer_getcount, ScrambleSeed, setNewSeed_platform
  (COP0).

Near misses (best files in `build/medius-work/claude/`):

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| rt_comm_platform_get_host_by_name_nb | 2 | `b54B_ghA.c` | `&mediusCommLookupData` in `lui a0` (retail `lui v0`) |
| rt_comm_skip_query_section | 2 | `b54B_sqA.c` | order of `addiu v1,5` and `li v0,0xC35A` |
| NetISendMyClientUpdate | 2 | `b54B_dsmcG.c` | store order of 108/104 |
| MetricsEvent | 2 | `b54B_dmetM.c` | load order |
| rt_circ_buf_free | 4 | `b54B_frQ.c` | `move a0,s0; move a1,zero` around the nUsed update |
| NetIRegisterObjectFilter | 4 | `b54B_dfltH.c` | Flags=0 store order |
| CreateNetMsg | 6 | `b54B_cnA.c` | total in s2 (retail reuses s4); string D_19A380 not in config |
| dma_pump_get_block | 9 | `b54B_dgI.c` | registers only |
| getFieldId___dupe2 | 12 | `b54A_gfa.c` | 0xFFFF result in v1, compare temps in v0 (retail reversed) |
| AddVSequence | 13 | `b54A_avb.c` | seq in a0 instead of a3 |
| rt_circ_buf_use | 13 | `b54B_usL.c` | the rt_circ_buf_free shape not tried yet |
| rt_pack_cstring | 13 | `b54B_pcA.c` | two-path store crossjumped |
| rt_token_release_ownership | 19 | `b54B_trC.c` | retail keeps `bnezl; b exit; li 0xDAC2` |
| rt_parse_register | 20 | `b54B_prD.c` | register copies |
| createMask | 27 | `b54A_cmm.c` | EABI `va_start`; extra register copies in the loop |
| rt_comm_platform_wait_for_interface_startup | 36 | `b54B_wwD.c` | block layout after the return |
| PingPacketHandler | 50 | `b54B_dpingC.c` | not narrowed down |
| dma_pump_update | 70 | `b54B_duA.c` | `dma[n]` addressed through `(sp+8)+n*16`; `beqzl` |
| GetSequenceData | 72 | `b54A_gsb.c` | `cbBuffer -= n` hoisted above the memcpy |
| DecodeData | 218 | `b54A_ddb.c` | retail keeps `count` at 0(sp), ours `nEnc` |

## Medius batch 53 (2026-12-09)

**1,174 Medius functions now compile to exact retail bytes** (1,149 after batch 52). The Medius
load segment at 0x01E9A000 has 0 differing bytes of 647,072. All 25 are ee-gcc 2.96 modules.

| Module | Added |
| --- | --- |
| `dme_object/src/DmeObjectMessage.c` | 6: ArbitrateJoinPacketHandler, RequestOwnershipPacketHandler, ClientUpdatePacketHandler, ReleaseOwnershipPacketHandler, AcceptClientIntoGame, ElectSessionMaster |
| `rt_cert/src/x509.c` | 6: GetASN1Item, AuthenticateCertificate, DeleteCertificate, ParseUTCTime, ParseGENTime, VerifySignature |
| `rt_libnet/ee/src/libnet.c` | 5: MemcpyD, MemcpyS, sceInetName2Address, sceLibnetInitialize, sceLibnetTerminate |
| `rt_libnet/ee/src/libnetb.c` | 3: sceBInetCreate, sceBInetUpdate, sceBLibnetInitialize |
| `MediusClientLibrary/src/MediusBilling.c` | 2: MediusBillingLogInCallback, MediusBillingAccountLogin |
| `dme_client/src/DmeGameFind.c` | 2: LANFindResultsPacketHandler, LANFindGetMyPeerDesc |
| `dme_client/src/Dme.c` | 1: NetInitialize |

Module changes:

- DmeObjectMessage:
  - `AcceptClientIntoGame` is `void`; DmeObjectLocal still declares it `int`, and its one caller
    ignores the result.
  - `NetTypeOwnershipData.pConnInfo` is `HDME`.
  - Padding in `NetTypeClientInfo`, `NetConnInfo`, `MediusObjectLocals`, `NetTypeClient` and
    `NetTypeObjectInfo` becomes named fields. New message and send-parameter types, and
    `NetClientStatusE` as in DmeObjectLocal.
- x509: `VerifySignature(pCert, pIssuer)` returns `unsigned int`; `GetOID` is declared
  `unsigned int` here (OID.c returns the `OID` enum).
- libnet: `memcpy`, `sceSifMUnBindRpc` and `sceSifMBindRpcParam` are declared.
- libnetb:
  - Prototypes for the dma_pump and `process_*_block` helpers.
  - `BCREATE_PARAMS`, `LNB_PROC_INFO` and `LNB_PUMP_PARAM` types.
  - `D_001AF2C0_b` is a second C name for `D_001AF2C0` (via `__asm__`). It stops gcc deriving
    +0x240 from +0x200, so retail's two `lui`s come out.
- Dme: `NetIInitialize` and `rt_mutex_create` prototypes.
- Rodata:
  - sceBInetUpdate's 17-entry jump table at 0x00195A30 to 0x00195A74.
  - sceBLibnetInitialize's version strings at 0x00195A78 to 0x00195A99.
  - MediusBillingLogInCallback's version string at 0x00197EF8 to 0x00197F1E. A slot boundary
    must not fall inside a data line, so the string's odd end 0x00197F1D is rounded up.
- C shapes:
  - Type-based aliasing decides load/store order. An enum view of `ClientStatus` and `HDME`
    instead of `void *` fixed both 2-word pins in DmeObjectMessage; libnetb's `sceBInetCreate`
    needs one store through a pointer type.
  - `__builtin_memcpy` for an unaligned 4-byte IP copy stops the scheduler moving loads above
    it; it is allowed under `-fno-builtin`.
  - sceInetName2Address reads its variadic argument with `__builtin_next_arg` instead of
    `va_arg`.
  - The libnet delay loops are `e = -1; i = 0xFFFF; do { i -= 4; 5 x nop; } while (i != e);`.
- The `func_*` entries left in libnet.c, Dme.c and MediusBilling.c are `addiu sp`/`nop` padding.

Near misses (best files in `build/medius-work/claude/`):

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| process_control_block | 1 instruction | `b33l_libnetb_c.c` | retail loads len into v0 then `move a2,v0` before the `slt` |
| sceBInetSendEcho | 3 | `b53A_seE.c` | constant 1 in a1 instead of a0; one store swap |
| ParseCertificate | 6 | `b53B_xpcF.c` | `li v1,9` after GetOID; `move a0,sp` after the assert |
| GetFreeNetObjectBlock | 6 | `b53B_gfA.c` | `c` and `start` in v1/a0 (retail a0/v1) |
| InitLANFindReply | 8 | `b53B_ginK.c` | first desc load order; copy register |
| OnReceivedLANFindRequest | 9 | `b53B_greqI.c` | alignment `andi` placed after the 16-byte copy |
| process_data_block | 10 | `b53A_pdG.c` | list-append loop registers and `beql` slot |
| FieldUpdatePacketHandler | 12 | `b53B_fuL.c` | retail keeps a redundant `n = 0` store; one swap |
| OnReceivedLANFindReply | 14 | `b53B_grpQ.c` | registers of the first loads |
| sceBInetVSendTo | 21 | `b53A_vsD.c` | s0/s1 swap of `&msg` and cid |
| sceBInetSendTo | 28 | `b53A_stA.c` | as VSendTo |
| sceBInetRecvEcho | 30 | `b53A_reC.c` | `d` in v1 (retail a1); one delay slot |
| SendLANFindReply | 46 | `b53B_gslF.c` | `&a`/`&b` built in s1/s0 instead of copied from a0 |
| LANFindPacketHandler | 53 | `b53B_gphE.c` | p/n in s1/s0; the shared send block |
| ParseX509Name | 53 | `b53B_xpnF.c` | pName/oid in s5/s6; needs `jtbl_0019AC50` (0x0019AC50 to 0x0019AC68) |

## Medius batch 52 (2026-12-09)

**1,149 Medius functions now compile to exact retail bytes** (1,131 after batch 51). The Medius
load segment at 0x01E9A000 has 0 differing bytes of 647,072. All 18 are ee-gcc 2.96 modules.

| Module | Added |
| --- | --- |
| `StreamMedia/src/StreamMedia.c` | 7: NetIStreamMediaEndRecording, NetStreamMediaUpdate, NetStreamMediaRequestBuffer, NetStreamMediaEnableOnConnection, NetStreamMediaSendMyIndexInfo, NetStreamMediaSendAddressInfo, StreamMediaSendHostQuery |
| `rt_udp/src/rt_udp.c` | 7: rt_udp_find_connection, rt_udp_pre_accept, rt_udp_send_unconnected, rt_udp_process_data, rt_udp_send_broadcasts, rt_udp_buffer_ack, rt_udp_send_version_exchange |
| `rt_udp/src/rt_p2p.c` | 2: rt_p2p_get_peer_grid_edges, rt_p2p_update_grid |
| `MediusClientLibrary/src/MediusClient.c` | 2: MediusSessionBegin, MediusGetUniverseInformation |

Module changes:

- StreamMedia:
  - `StreamMediaSendHostQuery` takes `unsigned short` and `rt_time_start` returns `int`, as
    its definition in rt_time.c does.
  - New views and externs for the send list, the end-recording message, the NAT resolve
    parameters and the stream-media create call.
  - NetStreamMediaUpdate only matches with NetIStreamMediaEndRecording compiled above it
    (entry 2.2).
- rt_udp:
  - `rt_udp_pre_accept` and `rt_udp_send_unconnected` have full prototypes.
  - `rt_list_buf_set_new_head` is declared; it was implicit.
- rt_p2p:
  - rt_p2p_get_peer_grid_edges is a 33-case switch whose cases 1 to 32 return one of 32 grid
    tables, D_196B70 to D_1971B0, declared `extern signed char D_xxxxxx[][3];`. The tables stay in
    the rodata asm. The jump table is mapped at 0x001973D0 to 0x00197454.
  - rt_p2p_update_grid matches once get_peer_grid_edges is compiled above it.
- MediusClient: request and callback typedefs for session begin and universe information;
  `G_MCL_uiRequestInfoType`, `G_MCL_uiCurInfoType` and `D_169D2C`. MediusSessionBegin's two
  pointer stores need `(int)` casts to keep retail's store order.
- C shapes:
  - Copying a field through `RT_U4BYTE` instead of its declared type changes the load order
    (rt_udp_pre_accept's UserData).
  - A 6-byte struct local takes a 16-byte stack slot; separate `RT_U2BYTE` locals keep
    retail's packed layout (rt_udp_process_data).
  - A shared `ret:` label for `return result` stops gcc reusing v0 for the call result
    (rt_udp_process_data).
  - In an append to a list, store `.p` before `.len` (StreamMedia).
  - rt_udp_buffer_ack's loop `nop`s come out right once the C shape is right; the earlier
    "assembler-inserted nops" note was wrong.
- The 15 `func_*` entries left in MediusClient.c are `addiu sp; nop` leftovers (batch 11), not
  C functions.

Near misses (best files in `build/medius-work/claude/`):

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| rt_udp_broadcast | 3 | `b52A_bc_10.c` | retail keeps `if (result) return result; return 0;` as two exits; gcc cross-jumps |
| NetStreamMediaPlayVideo | 4 | `b52B_pvB.c` | 0x94 and 0x74 loads swapped; 120 store orders tried |
| NetStreamMediaRecordAudio | 7 | `b52B_raC.c` | retail loads `pRecordData` before `pfRecord`; 720 orders tried |
| MediusDisconnect | 7 | `b52B_dcA.c` | params-block store scheduling |
| NetStreamMediaGetChannelOwners | 13 | `b52B_coD.c` | null-list exit through `bnel` + `b` with v0 already 0 |
| rt_udp_calculate_rto | 22 | `b52A_crp.c` | srtt/rttvar in t3/t2; divide check scheduled later |
| NetStreamMediaPlayAudio | 22 | `b52B_paA.c` | callback pointer loaded last, as in RecordAudio |
| MediusUpdateUniverseInformation | 26 | `b52B_uuD.c` | the preset result lands in a0 |
| rt_udp_send_list | 29 | `b44_slj.c` | frame 208 vs 192 bytes |
| rt_udp_connect | 39 | `b52A_cnk.c` | crypt-call registers, `bnel`, copy-block order |
| StreamMediaBufferRequestHandler | 61 | `b52B_brB.c` | `while (i-- != 0)` becomes a compare with -1 |
| rt_udp_process_version_exchange | ~101 | `b52A_pvf.c` | three `if (r) return r; return 0;` tails folded (out-value in v0) |

## Medius batch 51 (2026-12-09)

**1,131 Medius functions now compile to exact retail bytes** (1,116 after batch 50). The Medius
load segment at 0x01E9A000 has 0 differing bytes of 647,072. All 15 are ee-gcc 2.96 modules.

| Module | Added |
| --- | --- |
| `rt_udp/src/rt_p2p.c` | 9: rt_p2p_process_internal_message, rt_p2p_handle_connect_event, rt_p2p_process_quit_overlay, rt_p2p_process_join_response, rt_p2p_isend_list, rt_p2p_send_token_msg, rt_p2p_send_token_list_msg, FUN_01ebc970, rt_p2p_process_timebase_data |
| `dme_object/src/DmeObjectLocal.c` | 5: NetIGetDataStream, MyClientJoins, NetFindNextSessionMaster, DestroyGlobalObjectInfo, GlobalFieldErrorExceedsThreshold |
| `dme_client/src/DmeLocal.c` | 1: RemoteClientDisconnectEvent |

Module changes:

- rt_p2p prototypes:
  - `rt_p2p_update_grid` takes a third argument, `RT_PEER_INDEX myIndex`.
  - `rt_p2p_isend_list` takes `unsigned short flags`.
  - `rt_timebase_update_globaltime(roundTrip, serverTime)` returns `int`.
  - `rt_p2p_send_token_msg`, `rt_p2p_send_token_list_msg` and FUN_01ebc970 (the token event
    notify) have full prototypes.
  - New externs: `rt_token_build_token_msg` and `rt_token_build_token_list_msg`.
- rt_p2p_process_internal_message's 19-entry jump table is mapped at 0x00197350 to
  0x0019739C.
- DmeObjectLocal:
  - `NetClientStatusE` is an enum view of `ClientStatus`. Storing through it lets gcc load
    `*pNewMaster` before the store, as retail does, so the field was probably an enum.
  - `DmeObjectLocalsView`/`DmeStructSlot` give the callback and structure tables at
    0x158 to 0x17C.
  - Local `NetTypeFieldDesc`/`NetTypeStruct`/`NetTypeObjectData` views serve
    GlobalFieldErrorExceedsThreshold.
- C shapes:
  - RemoteClientDisconnectEvent: the cross-jump target is fixed by a shared `goto chk;` between
    its first and third blocks, plus a call-site cast of `RemoteClientDisconnects` to `void`.
  - MyClientJoins blocks the tail call by casting `ReserveNetObjectsAndDataStreamsForClient` to
    return `short`; its early exit is a bare `return;`.
  - NetIGetDataStream blocks it with the self-assignment of pattern 8.4.

Near misses (best files in `build/medius-work/claude/`):

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| rt_p2p_update_grid | 1 | `b51A_ugk.c` | `bnel` vs `bne`; matches once rt_p2p_get_peer_grid_edges is compiled C above it |
| rt_p2p_process_join_overlay | 1 short | `b51A_job.c` | the `move t0,v0` overlay-pointer copy |
| NetILeave | 2 | `b51B_lvF.c` | last stores: retail L144, L120, G154, L140; ~1,100 orders tried |
| rt_p2p_quit_overlay | 2 | `b51A_qoa.c` | `lw v1,476(s0)` before `move v0,zero` |
| rt_p2p_determine_new_host | 2 | `b51A_dha.c` | `li 0xFFFE`/`li 0xFFFF` order |
| rt_p2p_send | 4 | `b51A_snf.c` | vec append: a0/v1 swap |
| NetSendMessageByTCP | 8 | `b51B_tcpC.c` | a1/v1 swap in the 0x100 branch |
| NetGetClientPingInfo | 9 | `b51B_ngcI.c` | prologue order; zero path skips `move v0,v1` |
| NetCheckForPingTimeouts | 9 | `b51B_ncpA.c` | v0/v1 swap of the hoisted `lui`s |
| udp_resolve_cb | ~10 | `b51B_urcC.c` | v0/v1 swap in the copy loop |
| MyClientConnectsPeerToPeer | 12 | `b51B_mccC.c` | store/reload order of `pCI` |
| SendCloseDataStream | 12 | `b51B_scdD.c` | argument store order, `beqzl`; 19 with NetIGetDataStream compiled above |
| LocalObjectName2Index | 26 | `b51B_lonC.c` | `bnezl`+`b` vs `beqz` with `li v0,-1` |
| AddToObjectUpdateList | 26 | `b51B_atuB.c` | 4 assembler-inserted loop `nop`s |
| rt_p2p_generate_grid_fill_empties | 27 | `b51A_feb.c` | missing `move t1,t0` row-pointer copy |
| rt_p2p_process_game_session_key | 27 | `b51A_gka.c` | crypt-pointer `lui` in v1 (retail a1) |
| rt_p2p_get_peer_address | 37 | `b51A_gpc.c` | retail copies the outputs to t1/a2/a3 at entry |
| rt_p2p_connect | 49 | `b51A_cnd.c` | `bnez` vs `bnezl`; connect-params store order |
| rt_p2p_generate_grid_add_peer | 71 | `b51A_gaa.c` | registers and `blezl` from the first branch |

## Medius batch 50 (2026-12-08)

**1,116 Medius functions now compile to exact retail bytes** (1,108 after batch 49). The Medius
load segment at 0x01E9A000 has 0 differing bytes of 647,072.

| Module | Added |
| --- | --- |
| `rt_msg/src/rt_msg_client/rt_msg_client.c` | 8: FUN_01ec4290, FUN_01ec47a8, FUN_01ec49f0, FUN_01ec5618, FUN_01ec57d8, FUN_01ec5d90, FUN_01ec6008, FUN_01ec85b8 |

Module changes:

- `RT_MSGC_CRYPT_IF` gains `fn58` (void, `(id, key)`), called by FUN_01ec5d90.
- FUN_01ec5d90's 7-entry jump table is mapped at 0x00197A5C to 0x00197A78
  (`.medius_msgc_FUN_01ec5d90.rodata`).
- New prototypes: `rt_comm_is_connected`, `rt_comm_get_interface_data`,
  `rt_circ_buf_get_avail_nowrap`, `rt_timebase_start`, `rt_msg_get_ubyte`, and forward
  declarations of FUN_01ec4898, FUN_01ec7018, FUN_01ec7368 (`char *q`) and FUN_01ec87e8.

Not applied yet:

- FUN_01ec6770 needs four more void slots in `RT_MSGC_CRYPT_IF`: 0x64 `(u32, u32, void *, int)`,
  0x68 `(u32, u32, void *)`, 0x6C `(u8 *, u32, u32, u32, void *, int)`, 0x70
  `(u8 *, u32, u32, u32, void *)`.
- FUN_01ec4318 is 4 words closer with real pointer parameters (`int *handle`, a request
  struct) instead of `int`; its caller FUN_01ec36a8 would need casts.
- FUN_01ec3288 (the interface-table init) gets to 30 words only with `volatile` stores, which is
  probably not the original source; `gMsgClientInterfacePtr` is at 0x00167F2C.

Near misses (best files in `build/medius-work/claude/`):

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| FUN_01ec63c0 | 1 (8 bytes long) | `b50B_63c0c.c` | retail leaves p in a2 on the type 0xA path; ours adds `b; move a2,s0` |
| FUN_01ec7920 | 2 | `b50B_7920u.c` | `memset(p + len, 0, r - len)`: retail computes a0 before a2 |
| FUN_01ec8930 | 2 | `b47E_8930.c` | `ver % 100` unmasked from a second `mfhi` |
| FUN_01ec4ab8 | 4 | `b50A_4ab8a.c` | the 0xA5 `sb` and `li 8` scheduled later than retail |
| FUN_01ec4318 | 4 | `b48B_4318_best.c` | `D_169544 + 1`: `%hi` and value in swapped t6/t7 (see above for the prototype) |
| FUN_01ec7368 | 5 | `b50B_7368a.c` | the `memset` order as in 7920; `li t5,1`/`lbu` swap; an extra `andi 0xff` |
| FUN_01ec77c0 | 5 | `b50B_77c0o.c` | buf and sent swapped in s1/s2 |
| FUN_01ec8aa8 | 7 | `b50B_8aa8n.c` | `lw a0,160(s2)` loaded too early; its string D_197B78 needs rodata |
| FUN_01ec8290 | 9 | `b50B_8290w.c` | `andi 0xf9` vs `li -7; and`; strlen result and `%hi` swapped |
| FUN_01ec6770 | 17 | `b50B_6770m.c` | prologue temporaries; case 13 argument order; rodata as in batch 48 |
| FUN_01ec4d48 | 19 | `b50A_4d48a.c` | retail fills a `bnez` slot from the fallthrough; ours uses `bnezl` |
| FUN_01ec8ba8 | 23 | `b50B_8ba8m.c` | p and `&A[ci]` swapped in s2/s3 |
| FUN_01ec61f0 | 24 | `b47F_61f0k.c` | result in t6 (retail t5); p and len swapped |
| FUN_01ec7140 | 30 | `b50B_7140m.c` | result in t6 (retail t7); q and n swapped |
| FUN_01ec3288 | 30 | `b50A_3288c.c` | see above |
| FUN_01ec7e20 | 38 | `b48B_7e20_best.c` | result in t5 (retail t6); callback argument load order |
| FUN_01ec4e30 | ~12 | `b47F_4e30e.c` | `D_169544` loaded into t7, tested twice, then `move t5,t7` |

## Medius batch 49 (2026-12-08)

**1,108 Medius functions now compile to exact retail bytes** (1,099 after batch 48). The Medius
load segment at 0x01E9A000 has 0 differing bytes of 647,072.

| Module | Added |
| --- | --- |
| `rt_msg/src/rt_msg_client/rt_msg_client.c` | 9: FUN_01ec34d8, FUN_01ec3580, FUN_01ec38d0, FUN_01ec39f0, FUN_01ec3ba8, FUN_01ec3d50, FUN_01ec3f58, FUN_01ec3ff8, FUN_01ec83f8 |

**Split slots.** Four retail slots held more than one function; their inner labels were only
referenced as data (by FUN_01ec3288's interface table), so the splitter named them `D_`. Each
is now a function of its own:

- `config/symbols_net.text.txt`: `FUN_01ec3580`, `FUN_01ec39f0`, `FUN_01ec3ba8`,
  `FUN_01ec3d50`, `FUN_01ec3ff8` and `FUN_01ec83f8` as `type:func`.
- `config/decompiled_functions.yaml`: the slots of FUN_01ec34d8, FUN_01ec38d0, FUN_01ec3f58
  and FUN_01ec8290 end at the first inner function, and each inner function has its own slot.
- The module needs an `INCLUDE_ASM` (or a definition) for each new name. Splat writes a
  function's `.s` to `asm/nonmatchings` only when the C file includes it; otherwise it goes
  to `asm/matchings`.

Module changes:

- `RT_MSGC_CRYPT_IF` gains `fn60` (void, one argument), called by the deinit FUN_01ec3580.
- New declarations: `D_169540` (init count), `RT_MSGC_METRIC`/`RT_MSGC_METRIC_DATA` (the
  `rt_comm_get_metrics` output), `rt_comm_startup`, `rt_comm_shutdown`,
  `rt_comm_get_local_ip`, `rt_mutex_create`, `rt_mutex_destroy`, `KM_Initialize`.
  `D_169550` moves up with the other globals.

Near misses after this batch: FUN_01ec8290 is 26 words off (`b49B_8290d.c`): retail masks
with `andi 0xf9` where ours does `li -7; and` in byte mode, and the `flags & 1` block has an
s0/s1 swap. The batch 48 table is otherwise unchanged.

## Medius batch 48 (2026-12-08)

**1,099 Medius functions now compile to exact retail bytes** (1,096 after batch 47). The Medius
load segment at 0x01E9A000 has 0 differing bytes of 647,072.

| Module | Added |
| --- | --- |
| `rt_msg/src/rt_msg_client/rt_msg_client.c` | 3: FUN_01ec54f8, FUN_01ec5a10, FUN_01ec72e0 |

**The `uld` adapter (the batch 47 assembler question).** rt_msg_client keeps the 2.96
assembler; `tools/uld_order.py` runs on its compiler output first and rewrites each `uld` as
`ldr` then `ldl`, the 3.2 assembler's order. The Makefile enables it per object with
`MEDIUS_ULD = 1`. It refuses forms it cannot expand safely (destination equal to base, a
symbolic offset). `tools/test_uld_order.py` covers it. Probe with `pr32u.sh`/`run32u.sh`, the
adapter versions of `pr32.sh`/`run32.sh`.

Module changes:

- `RT_MSGC_CRYPT_IF` gains `fn24` (int, `(id, c[0], data)`) and `fn40` (int, 5 arguments,
  decrypt).
- `FUN_01ec5a10` takes a signed `int type`; the shift of the encrypted bit is `sra`.
- `FUN_01ec72e0` returns `int`. `FUN_01ec49f0` is declared without a prototype: it takes the
  connection pointer, but its matched caller passes nothing.
- FUN_01ec5a10's switch has a 53-entry jump table at 0x00197988 to 0x00197A5C, mapped as
  `.medius_msgc_FUN_01ec5a10.rodata` in `config/decompiled_functions.yaml`.

Facts from the probes, not applied yet:

- `gCryptInterfacePtr` slots: 0x3C `int (id, 0xFFFF, p, len)`; 0x64 void, 4 arguments
  `(a, size, out, 16)`; 0x68 void, 3 arguments; 0x6C void, 6 arguments; 0x70 void, 5 arguments.
- `rt_ac_get_thread_info(addr, out, 0x1F3, &count)` and `rt_ac_iop_query(key, arg, out)`.
- `FUN_01ec4e30(int *id, type, f24, f28)`; `FUN_01ec5248` returns the connection pointer;
  `rt_comm_create(void *cid, RT_LINKADDRESS addr, int port, opts *)`.
- `FUN_01ec7d38(c, q)`, `FUN_01ec7018(q)`, and `FUN_01ec7368(q)` returns 0xCB2C when the buffer
  is full.
- func_01EC8E00 is hand-written: a nop delay loop that reads `$15` without setting it. It
  stays assembly.

Near misses (best files in `build/medius-work/claude/`):

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| FUN_01ec8930 | 2 | `b47E_8930.c` | retail passes `ver % 100` unmasked from a second `mfhi`; a dozen type variants tried |
| FUN_01ec49f0 | 4 | `b48_49f0a.c` | result in t5; retail has t7 (pattern 12.9) |
| FUN_01ec4318 | 4 | `b48B_4318_best.c` | `*handle = D_169544 + 1`: `%hi` and value in swapped t6/t7 |
| FUN_01ec4ab8 | 4 | `b48B_4ab8_best.c` | first block: the 0xA5 `sb` and `li 8` scheduled later than retail |
| FUN_01ec7368 | 5 | `b48A_01ec7368.c` | `li t5,1`/`lbu a1` swapped, `memset` a0/a2 order, an extra `andi` |
| FUN_01ec6770 | 17 | `b48A_01ec6770.c` | prologue temporaries; case 13 argument order. 29-entry table `jtbl_00197AC4` and six one-character strings at 0x00197A98 to 0x00197AC0 need rodata |
| FUN_01ec7e20 | 38 | `b48B_7e20_best.c` | temporary registers in the 0x8/0x10 blocks; the 9-argument callback's load order |

FUN_01ec38d0's retail slot (0x4C4 bytes) holds four functions: FUN_01ec38d0 and labels
D_01EC39F0, D_01EC3BA8 and D_01EC3D50. `b48B_38d0_best.c` matches the first exactly
(`int FUN_01ec38d0(int a, int dst, int flags, void *data, unsigned int len, int x)`); the slot
needs splitting before it can be compiled, as for FUN_01ec3f58.

The full build also shows 726 differing bytes in the main game's core.text at 0x001579F0
(`GetBootOptionsFromSettings`, `code/game/boot.cpp`). It is outside the Medius segment and not
caused by these changes.

## Medius batch 47 (2026-12-07)

**1,096 Medius functions now compile to exact retail bytes** (1,093 after batch 46). The Medius
load segment at 0x01E9A000 has 0 differing bytes of 647,072.

| Module | Added |
| --- | --- |
| `rt_msg/src/rt_msg_client/rt_msg_client.c` | 3: FUN_01ec5328, FUN_01ec5888, FUN_01ec7018 |

Declarations:

- `rt_memory_allocate_init_zero` now takes `unsigned long size`, as rt_udp and DmeLocal
  declare it. Retail zero-extends a computed size with `dsll32`/`dsrl32`.
- `RT_MSGC_CRYPT_IF` gains `fn48` (sign) and `fn78` (get the local key pair).
- New prototypes: the `rt_circ_buf` helpers, `rt_comm_linkaddress_toext`, `GetSoftwareID`,
  and a local `RT_LINKADDRESS` typedef.

**The assembler question (resolved in batch 48 with an `.s` adapter).** Sony 3.2's own assembler expands the unaligned
load macro `uld` as `ldr` then `ldl`, which is retail's order; 2.96's assembler emits `ldl`
then `ldr`. So rt_msg_client was most likely assembled with the 3.2 assembler too.

- **What it blocks:** FUN_01ec54f8 (`claude/b47E_54f8.c`) matches with the 3.2 assembler but
  not with 2.96's. FUN_01ec7140 needs the same.
- **Why the build still uses 2.96's assembler:** the 3.2 assembler gives every section 8-byte
  alignment and pads its size to a multiple of 8 (0x34 becomes 0x38). There is no option to
  turn this off, and `-no-pad-sections` is accepted but ignored. The linker script places
  each function at its retail address, so the padding fails the link ("cannot move location
  counter backwards").
- **Options:**
  1. An `.s` adapter for this object, like the 989snd one, that expands `uld` into
     `ldr`/`ldl` before the 2.96 assembler runs.
  2. Assemble with 3.2 and drop the section padding afterwards.

Prototype findings, not applied yet:

- `FUN_01ec72e0` returns `int`: FUN_01ec4e30 tests its result. The module declares it `void`.
- `FUN_01ec78e8` is called with a fourth argument (0) by FUN_01ec8930.
- `RT_MSGC_CRYPT_IF` also has slots at 0x18, 0x50, 0x58 and 0x60 (FUN_01ec61f0,
  FUN_01ec5d90, FUN_01ec34d8's second function).

Near misses (best files in `build/medius-work/claude/`):

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| FUN_01ec54f8 | 0 with 3.2 `as` | `b47E_54f8.c` | the `uld` order (above) |
| FUN_01ec8930 | 2 | `b47E_8930.c` | `ver % 100` gets an `andi 0xff`; uses string D_197B38 |
| FUN_01ec5d90 | 7 | `b47F_5d90d.c` | one `lbu` scheduled first instead of third; 7-entry jump table at 0x00197A5C needs a rodata entry |
| FUN_01ec4e30 | ~12 | `b47F_4e30e.c` | 8 bytes short; table-scan copy to t5 |
| FUN_01ec61f0 | 24 | `b47F_61f0k.c` | s0/s1 swap, t5/t6 swap |
| FUN_01ec7140 | 30 | `b47E_7140.c` | s0/s1 swap; needs the 3.2 `as` |
| FUN_01ec5618 | 84 | `b47E_5618.c` | 4 bytes short; flag and result share t6 in retail |
| FUN_01ec85b8 | rotation | `b47F_85b8c.c` | right layout; s1/s2/s3 rotated |
| FUN_01ec8ba8 | 90 | `b47F_8ba8b.c` | retail spills `kind` and uses s8 for `j*8` |
| FUN_01ec3288 | 94 | `b47E_3288.c` | right size; retail interleaves `lui`/`addiu`/`sw` of the interface table |

FUN_01ec34d8 and FUN_01ec8290 also hold two functions per retail slot, as FUN_01ec3f58 does:

- the deinit at 0x01EC3580;
- a lock wrapper at 0x01EC83F8.

Their first halves are 11 and 81 words off (`b47F_34d8e.c`, `b47F_8290b.c`).

## Medius batch 46 (2026-12-07)

**1,093 Medius functions now compile to exact retail bytes** (1,083 after batch 45). The Medius
load segment at 0x01E9A000 has 0 differing bytes of 647,072. All 10 are in rt_msg_client
(Sony ee-gcc 3.2). Five of them were batch 45 near misses.

| Module | Added |
| --- | --- |
| `rt_msg/src/rt_msg_client/rt_msg_client.c` | 10: func_01EC34B8, func_01EC34C8, FUN_01ec3828, FUN_01ec4630, FUN_01ec4898, FUN_01ec6150, FUN_01ec64c8, FUN_01ec6650, FUN_01ec7bd0, FUN_01ec87e8 |

Tools and declarations:

- `probe.py` now takes a function's address from its retail `.s` when no symbol names it, so
  the `func_` stubs can be probed.
- `claude/b46_merge.py <out.c> <matches.txt> <decls.h> <anchor>` is the batch 45 merge script,
  generalised to take the match list and declaration file as arguments.
- rt_msg_client.c declares `RT_MSG_PROTOCOL_COMPATIBLE_VERSIONS` and
  `RT_MSG_PROTOCOL_ENCRYPT_COMPATIBLE_VERSIONS` as `RT_MSGC_VER_ENTRY` arrays (a u16 version
  per 4-byte entry). FUN_01ec87e8 checks a peer's version against them.
- FUN_01ec64c8's switch has an 8-entry jump table at 0x00197A78. It is its own rodata section
  (`.medius_msgc_FUN_01ec64c8.rodata`, 0x00197A78 to 0x00197A98, in
  `config/decompiled_functions.yaml`). Without the mapping the link fails on a discarded
  section.
- It also declares `D_16954C`/`D_169550` (a shared receive buffer and its size, grown by
  FUN_01ec72e0), `D_169538` and `D_197970`.

New 3.2 shapes (added to [MEDIUS_PATTERNS.md](MEDIUS_PATTERNS.md) section 12):

- Retail branches where 3.2 would if-convert to `movn`/`movz` (FUN_01ec6150, FUN_01ec64c8):
  - Initialise `ret` at the top.
  - Put the other value inside the test with a `goto end`.
  - Make the shared `ret = 0` a label with two predecessors.
- `li 17; sltu t7,t7,len` comes from comparing against a local
  (`unsigned int lim = 0x11; if (len <= lim)`). A literal gives `sltiu 18`.
- Declaring a local inside the block that uses it can swap its s register
  (FUN_01ec7bd0's `n`).

Near misses after this batch (best files in `build/medius-work/claude/`):

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| FUN_01ec54f8 | 2 | `b46D_54f8.c` | the 8-byte address argument loads `ldl` then `ldr`; retail has `ldr` first |
| FUN_01ec49f0 | 4 | `b46C_a2.c` | result in t5 instead of t7 |
| FUN_01ec72e0 | 9 | `b46C_d1.c` | ret in v0; retail keeps it in t7 and moves it to v0 at the epilogue |
| FUN_01ec4290 | 17 | `b46C_b1.c` | retail moves the q-null call out of line after the epilogue |
| FUN_01ec4d48 | 19 | `b46C_i1.c` | both create failures share one reload label; ours uses `bnezl` |
| FUN_01ec57d8 | 22 | `b46C_e5.c` | ret in v0 instead of t6 |
| FUN_01ec47a8 | 23 | `b46C_n1.c` | `ret` and `r` share one s register; retail keeps them apart |
| FUN_01ec63c0 | 25 | `b46C_p5.c` | s0/s1 swap; `p+2` built straight into a2 |
| FUN_01ec77c0 | 28 | `b46C_k2.c` | ret in v0; buf and sent in swapped s registers |
| FUN_01ec8aa8 | 38 | `b46D_8aa8.c` | 4 bytes short; retail builds `p+1`/`p+5`/`p+7` in t6 then moves them. Its `printf` string (D_197B78) needs a rodata entry |
| FUN_01ec6008 | 66 | `b46D_6008.c` | 20 bytes short; result in t5, the `li t7,3; sltu` compare |
| FUN_01ec7920 | 85 | `b46D_7920.c` | 16 bytes short; retail keeps the message pointer in a register |

- The common blocker is the same in all of these: a result assigned straight from a call is
  kept in v0. Retail keeps it in a temporary (t5 to t7) and moves it to v0 at the epilogue.
- FUN_01ec3f58's retail slot holds two functions: FUN_01ec3f58 (0xA0 bytes) and a lock
  wrapper at 0x01EC3FF8 (label `D_01EC3FF8`, 0xD0 bytes) that copies `rt_comm_get_metrics`
  into a caller's struct.
  - `b46D_3f58.c` matches the first function exactly.
  - Both must be compiled before the slot can be. The splitter would first have to split the
    slot in two, or both functions would go into one section.
  - The second function's best try is `b46D_3ff8d.c`, which differs only in branch layout.
- Not tried yet: FUN_01ec7018, FUN_01ec8930, FUN_01ec3288, FUN_01ec5888, FUN_01ec7140,
  FUN_01ec5328, FUN_01ec5618, and the 15 functions of 460 bytes and over.

## Medius batch 45 (2026-12-07)

**1,083 Medius functions now compile to exact retail bytes** (1,044 after batch 44). The Medius
load segment at 0x01E9A000 has 0 differing bytes of 647,072. All 39 new matches are in
`rt_msg/src/rt_msg_client/rt_msg_client.c`, the first batch built with Sony ee-gcc 3.2 (see
batch 44). The 60 smallest of its 84 retained functions were tried, and 39 matched.

| Module | Added |
| --- | --- |
| `rt_msg/src/rt_msg_client/rt_msg_client.c` | 39: FUN_01ec3408, FUN_01ec3430, FUN_01ec3460, FUN_01ec36a8, FUN_01ec3700, FUN_01ec3758, FUN_01ec37d0, FUN_01ec3d98, FUN_01ec3de0, FUN_01ec3e48, FUN_01ec3ec8, FUN_01ec40c8, FUN_01ec4150, FUN_01ec41e8, FUN_01ec4250, FUN_01ec4df0, FUN_01ec5070, FUN_01ec5150, FUN_01ec51f8, FUN_01ec5248, FUN_01ec5280, FUN_01ec52b8, FUN_01ec52e0, FUN_01ec54e0, FUN_01ec6498, FUN_01ec6588, FUN_01ec6728, FUN_01ec6f00, FUN_01ec6f70, FUN_01ec76f8, FUN_01ec7878, FUN_01ec78e8, FUN_01ec7a98, FUN_01ec7b30, FUN_01ec7cd0, FUN_01ec7d38, FUN_01ec7dc0, FUN_01ec81a8, FUN_01ec84a8 |

Probing for this module:

- `build/medius-work/run32.sh <module> <function> <candidate> <tag>` is `run.sh` with the
  3.2 compiler and the 2.96 assembler. `pr32.sh <file.c>` probes a whole file the same way.
- `claude/b45_merge.py <out.c>` merges the candidates listed in `claude/b45_matches.txt` into
  the module. It applies one shared declaration block (`claude/b45_decls.h`) and the few casts
  that block needs. The candidates were written separately and declared the same callees with
  different pointer and integer types. Only the declarations changed; every function still
  matched after merging.

Types and declarations (in rt_msg_client.c):

- `D_169548` is the client table (`char **`), `D_169544` its count, and `D_169554` the
  initialised flag that the lock helper FUN_01ec3460 checks.
- `RT_MSGC_CRYPT_IF` is rt_msg_client's view of `gCryptInterfacePtr`, with call slots at
  0x2C, 0x3C and 0x5C.
- The client record that FUN_01ec5248, FUN_01ec5280 and FUN_01ec5150 return or check:

  | Offset | Contents |
  | --- | --- |
  | 0x00 | id |
  | 0x08 | state; 8 when connected |
  | 0x38 | owned buffer |
  | 0x54, 0x6C | circular buffers |
  | 0x80, 0x84 | a data pair |
  | 0x94 | two connection pointers |
  | 0x9C | channel |
  | 0xA0 | user data |
  | 0xA4 to 0xB4 | callbacks |

- FUN_01ec5618(channel, type, 0xFFFF, buf, len, flags) sends a message.
- FUN_01ec5280(id) returns the client only if FUN_01ec5150 accepts it.

What 3.2 needs, compared with 2.96 (more in [MEDIUS_PATTERNS.md](MEDIUS_PATTERNS.md) section 12):

- Lock wrappers: `int ret = FUN_01ec3460(); if (ret != 0) return ret;`, then a separate
  result variable, the unlock, and `return r;`. Reusing `ret` costs an extra s register.
- Two-entry loops need an `unsigned` counter. A signed counter is fully unrolled or gives
  `bgezl`.
- `x = A; if (f()) x = B;` becomes `movn`/`movz`.

Near misses (best tries in `build/medius-work/claude/`):

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| FUN_01ec49f0 | 4 | `b45A_m1.c` | result in t5 instead of t7 |
| FUN_01ec87e8 | 8 | `b45A_q1.c` | s0/s1 swap in the encrypt tail |
| FUN_01ec72e0 | 9 | `b45B_d2.c` | retail keeps ret in t7 with one epilogue |
| FUN_01ec7bd0 | 13 | `b45A_j5.c` | s4/s5 and one `sb` before `movz`; try FUN_01ec84a8's parameter shape |
| FUN_01ec4290 | 19 | `b45B_b4.c` | retail moves a call out of line after the epilogue (`bnezl`) |
| FUN_01ec4d48 | 19 | `b45A_i1.c` | the null path skips the reload of p |
| FUN_01ec57d8 | 20 | `b45B_e1.c` | ret copies in t6 and one shared `ret = 0` |
| FUN_01ec6150 | 23 | `b45B_d4.c` | retail branches where 3.2 gives `movn` for `ret = 0xCB23; if (f()) ret = 0;` |
| FUN_01ec77c0 | 29 | `b45A_m3.c` | s1/s2 order; `if (ret) return ret; return 0;` folds away |
| FUN_01ec6650 | 30 | `b45A_j1.c` | `len > 0x11` compiles to `sltiu 18` before the call; retail has `li 17; sltu` after it |
| FUN_01ec64c8 | 38 | `b45B_e3.c` | the same `movn` problem; 32-byte frame instead of 16 |

- func_01EC34B8 (`return D_169538;`) and func_01EC34C8 (`return D_197970;`) are probably
  right, but the probe cannot check them: they have no retail symbol, so it reports "no retail
  address".
- func_01EC8E00 is a 16-iteration `nop` delay loop and is probably inline asm.
- Not tried yet: FUN_01ec7018, FUN_01ec63c0, FUN_01ec47a8, FUN_01ec8aa8, FUN_01ec54f8,
  FUN_01ec6008, FUN_01ec4898, FUN_01ec3828, and the 24 functions above 324 bytes.

## Medius batch 44 (2026-12-07)

No new matches: **1,044 Medius functions** still compile to exact retail bytes. This batch looked
for the compiler of rt_msg_client, retried the two largest rt_udp/rt_p2p near misses, and
collected the C shapes that already match into [MEDIUS_PATTERNS.md](MEDIUS_PATTERNS.md) (77
patterns in 11 groups, each with an asm signature, the C that produces it and real examples).

### rt_msg_client compiler

- The CVS `$Header` in rt_msg_client puts it at revision 1.240.2.3 (2005/05/11), and its
  `__FILE__` paths are under `/usr/local/PS/dev/scert_2.10_insomniac_branch`, like the rest of
  the library. So it was built with the library, and no file in this tree points to another
  makefile or set of flags.
- It is GCC: jump tables, `movz`/`movn` and 68 branch-likely instructions. The batch 15 note
  that it never uses branch-likely was wrong.
- What separates it from ee-gcc 2.96:
  - Temporaries are allocated t7, t6, t5 downward.
  - s registers are reused differently.
  - It never makes tail calls (a pre-sibcall, 2.95-era compiler would not).
  - It leaves `jal; nop` unfilled after the prologue.
- Patching ee-gcc 2.96's `reg_alloc_order` (and disabling `mips_order_regs_for_local_alloc`)
  reproduces the temporary order, but not the other three differences:
  - `build/medius-work/cc/mkcc1.py <cc1> <outdir> <order>` builds the patched cc1.
  - `cc/pv.sh` and `cc/pv2.sh` probe with it (`probe.py` takes the compiler from `PROBE_CC`).
  - `cc/sweep.sh` ran ee-gcc 2.96, 3.2.3, 2.9-990721, 2.9-991111 and Sony 2.95.3-136 at -O1/-O2/-O3/-Os
    on `cc/t1.c` and `cc/t2.c`; none match.
- decomp.me's compiler archives (`values.yaml` in github.com/decompme/compilers) have the
  Sony EE builds. Seven of them were tried on `cc/t1.c` and `cc/t2.c` (7 rt_msg_client
  functions, C written against 2.96). They were unpacked under `/opt/sony` in `ryno-claude`
  (not part of the image), and `cc/run2.sh` and `cc/pv3.sh` probe with them.

  | Compiler | Temporaries | Exact matches at -O2 |
  | --- | --- | --- |
  | Sony 2.95.2-273a, 2.95.2-274, 2.95.3-107, 2.95.3-114, 2.95.3-136 | v0/v1/a3, like 2.96 | not probed |
  | Sony 3.2-ee-030926 | t7, t6, t5 down, like retail | 3 of 7 |
  | Sony 3.2-ee-040921 | t7, t6, t5 down, like retail | 3 of 7 |
  | ee-gcc 2.96 (current build) | v0/v1/a3 | 0 of 7 |

- **rt_msg_client was built with Sony ee-gcc 3.2.** The two 3.2 builds give identical results
  here. 040921 is the later of the two, and earlier probes used it.
- The remaining differences are scheduling. In FUN_01ec41e8, retail keeps the stores in source
  order and 3.2 `-O2` reorders them. `-O2 -fno-schedule-insns` and `-O1 -fschedule-insns2`
  each match FUN_01ec41e8, but lose FUN_01ec4df0, so each still matches 3 of 7. The exact
  flags need more functions to decide.
- `rt_msg_client.o` is now compiled with Sony ee-gcc 3.2-ee-040921, and still assembled with
  the 2.96 assembler:
  - The Makefile pins the archive's URL and SHA-256 (`EEGCC32_*`). `make ee-gcc32` installs it
    into `/opt/ee-gcc3.2-040921`.
  - A target-specific `MEDIUS_CC` selects it for this one object; every other Medius object
    keeps 2.96.
  - Compiled with 3.2 and assembled with 2.96's `as`, all 90 sections of the object are
    byte-identical to the 2.96 build. That covers its 3 compiled functions and the
    INCLUDE_ASM parts. With 3.2's own `as`, 84 sections differ.
  - New rt_msg_client candidates should be probed with `cc/pv3.sh ee-gcc3.2-040921`.

### Large near misses

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| rt_udp_send_list | 29 | `b44_slj.c` | every opcode and register matches; only the frame differs (208 instead of 192, so every stack offset from 0x64 up moves). Retail puts the Seed spill at 0x64 and the hoisted `Flags & 0x4000` spill at 0x68, directly after the 4-byte `Info` at 0x60. Our 2.96 always starts its spill slots 16-aligned (0x70), even when `Info` or Seed is removed, and no slot uses 0x64 to 0x6F. Making Seed `volatile`, an `int`, or part of a struct with `Info` (`b44_sljL.c`), or `Info` an array, does not fix it. The permuter with `--stack-diffs` (20 minutes) only got closer by dropping `SubHeader`, which changes behaviour |
| rt_p2p_process_new_peer | 175 | `b44_f2.c` | 16 bytes short (alignment padding). Remaining: the status-check register, the source/mask registers of the host peer copy (retail: source in a1, mask in a2, `move v1,a1`), and the `connId == dstConnId` block. The permuter (25 minutes) only moved `params.Port` after `params.Address` |

Shapes that got these close:

- Copy an unaligned packet header into a packed local struct (`msg = *(PKT *)pData;`) to get
  retail's trailing `lwl`/`lwr` pair.
- `RT_RESULT r = f(...); if (r != 0) return r;` in a nested block keeps `r` out of the outer
  result register.
- Count a fixed two-pass loop down (`for (i = 2; i != 0; i--)`).
- rt_udp_send_list: separate early returns for each NULL argument, then one combined
  `pVector` check. Reuse the copy loop's counter `j` for the connection loop: a separate `i`
  rotates the loop's four s registers (s4/s1/s2/s3 instead of s1/s2/s3/s4). The permuter
  found this. Call the crypt interface through its 0x3C slot as a cast function
  pointer.

rt_udp.c declares `rt_udp_send_list` with its real prototype
(`RT_RESULT (RT_UDP_ICHANNEL *, RT_UDP_ICONNECTION **, int, RT_U2BYTE, RT_DATA_VECTOR *)`).
The generated assembly is unchanged.

decomp-permuter in a recreated container: there was no network for pip, so `pycparser` 3.00 was
copied from the host into `/opt/permdeps`. A `toml.py` there wraps `tomllib`. A `.pth` file adds
the directory to Python's path.

## Medius batch 43 (2026-12-04)

**1,044 Medius functions now compile to exact retail bytes** (1,042 after batch 42). The Medius
load segment at 0x01E9A000 has 0 differing bytes of 647,072. Of the 8 functions tried, 2 matched.

| Module | Added |
| --- | --- |
| `rt_ssl/src/SSLLib.c` | ParseServerMsg |
| `MediusClientLibrary/src/MediusClient.c` | MediusAccountLogout |

Globals named (in `config/symbols_core.text.txt` and `DOCS/symbols/MEDIUS_GLOBALS.csv`):

- mediusSSLAssertCopySize (0x0019A070), mediusSSLAssertVerMajor (0x0019A0C8) and
  mediusSSLAssertVerMinor (0x0019A0E8): the `__assert` texts of ParseServerMsg.
- MediusAccountLogout's two `printf` strings are its own rodata section
  (`.medius_client_MediusAccountLogout.rodata`, 0x001984A0 to 0x001984F8, in
  `config/decompiled_functions.yaml`). Without the mapping the link fails on a discarded section.

Types and prototypes:

- `SSL` field 0x30 is `int nError` (it was `void *pField30`) in SSLLib.c and ClientMsg.c.
- SSLLib.c declares VerifyServerMAC (as ClientMsg.c defines it), ParseChangeCipherSpec,
  ParseAlertMsg, ParseHandshake, ParseAppData and `memmove`.
- MediusClient.c declares MediusBillingAccountLogout.

Shapes that worked:

- ParseServerMsg: read the record length as `nLength = *pMsg++; nLength <<= 8; nLength += *pMsg++;`.
  Check the version with one `if (verMajor != 3 || verMinor != 0)` block that sets the error and
  then asserts each half. Switch on the cipher, then switch on the record type only `if (!nError)`.
- MediusAccountLogout: put `return MediusSendMessage(...) ? ... : ...;` both inside the
  `mediusBillingEnabled == 1` block (after the billing call) and after it. With one shared
  return, gcc hoists the billing call's arguments above the branch (9 words). Store
  `gMediusFunctionPointers[5]` before `gUserArguments[5]`.

Near misses (best tries in `build/medius-work/claude/`; words include relocation lines):

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| rt_parse_fragment_message | 23 | `b43a_pfm_f.c` | divide and header store scheduling |
| rt_udp_create | 152 | `b43_udpB.c` | s0/s1 swap; `ret = 100` block placement; t0 copy of pChannel |
| OnReceivedLANFindReply | 103 | `b43s_olfr3.c` | 4 bytes long; load and copy scheduling |
| MediusGetUniverseInformation | 2 | `mc2_uv_a.c` | the ternary return does not change it |

rt_udp.c now has the declarations rt_udp_create needs (they change no compiled byte):

- `rt_udp_create` is declared `extern RT_RESULT rt_udp_create();`.
- `RT_CRYPT_INTERFACE` (rt_udp.c's partial copy) has `fn14` at 0x14.
- `RT_UDP_ICHANNEL.ChannelId` is `RT_U4BYTE` at 0x78 (retail stores it with `sw`).
- 0xA0 to 0xAC are four `RT_U4BYTE` fields (`Field2C` to `Field38`) copied from the create params 0x2C to 0x38.
- rt_udp.c's prototype of `rt_memory_allocate_init_zero` takes `unsigned long size`, as
  rt_memory.c defines it. Retail zero-extends the computed size with `dsll32`/`dsrl32`.

Still not attempted: rt_comm_platform_create, rt_p2p_create, rt_udp_send_list,
rt_p2p_process_new_peer and the larger rt_udp/rt_p2p functions. They are all 200+ instructions.

## Medius batch 42 (2026-12-04)

**1,042 Medius functions now compile to exact retail bytes** (1,029 after batch 41). The Medius
load segment at 0x01E9A000 has 0 differing bytes of 647,072. 16 never-attempted functions in
rt_crypt, rt_parse and rt_lanmessage got a first attempt; 13 matched.

| Module | Added |
| --- | --- |
| `rt_crypt/src/rt_crypt.c` | 8: rt_crypt_resolve_interface, KM_Create, KM_GetSymmetricKey, KM_CopyKeys, KM_Cleanup, KM_Encrypt, KM_Encrypt2, KM_Decrypt |
| `rt_util/rt_parse.c` | 3: rt_parse_initialize, rt_parse_execute, rt_parse_find_frag_msg |
| `dme_client/src/rt_lanmessage.c` (new compiled module, complete) | 2: LANTextMessageHandler, LANRawMessageHandler |

Globals named (in `config/symbols_core.text.txt` and `DOCS/symbols/MEDIUS_GLOBALS.csv`):

- gCryptInterface (0x001B25C0): the 0x7C-byte crypt function table in core.bss, directly after
  rtTimebaseQueryTimer (the retail `.s` files still say `rtTimebaseQueryTimer + 0x8`).
- gLANMessage (0x0021D9A0) gained its CSV row: text and raw handlers, each with user data.

Types and prototypes:

- rt_crypt: `RT_CRYPT_INTERFACE` (31 typed slots, in slot order) is local to rt_crypt.c, because
  rt_p2p.c has its own partial type of that name. `rt_crypt.h` now declares KM_DigiSign,
  KM_DigiVerify, KM_Encrypt, KM_Encrypt2, KM_Decrypt and KM_Decrypt2.
- rt_parse: externs for rtParseMaxMessageSize, rtParsePreExecuteCallback and rtParseFragmentId, and
  a prototype for rt_parse_reg_parser (it was implicitly declared).
- rt_lanmessage: `LAN_MESSAGE` (0xB0: user data at 0xA8/0xAC), the packed `LAN_WIRE_MESSAGE` (a
  size word, then the message) and `LAN_MESSAGE_HANDLERS`. The size word is a packed
  `LAN_UNALIGNED_INT`; a plain `int` local does not give retail's `swl`/`swr`.

Shapes that worked:

- KM_Encrypt/KM_Encrypt2: one `else if` chain over the key types with a single `return nResult`.
  Early returns let gcc fold the result to 0 and merge the two RC paths differently. KM_Encrypt
  handles its special IDs 0xFFFE/0xFFFD with early returns first, and wraps the rest in
  `if (pKeyChain || nID == 0xFFFF)`. Test the server flag with `!(nMasterID & 0x80000000)`, not
  `(int)nMasterID >= 0`.
- KM_Decrypt: a `switch` on `nSignature & 0xE0000000` with the case bodies in retail block order
  (0xE0, 0x80, 0x60, 0x20, 0x40). KM_Decrypt2 is a copy of it that keeps an unused second
  `RSA_KEYPAIR`; that unused local is why its frame is 0x150.
- KM_Create/KM_GetSymmetricKey: put the branch that falls through first in source (`if (gpKeyMaster)
  { link } else { first }`; `if (!pKeyChain || IsNull) { clear; return -1; }`).
- rt_crypt_resolve_interface: fill all 31 slots first, then set `gCryptInterfacePtr`.

`run.sh`/`pr.sh` mask relocations, so two orders of stores to different globals can both probe as
0 words. rt_parse_initialize probed exact with the wrong order and failed the full build.
`build/medius-work/claude/b42_relorder.py` tries every order of a group of statements and
compares the relocation symbols against the retail `.s`. Check orders of global stores that way.

Near misses (best tries in `build/medius-work/claude/`; words include relocation lines):

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| KM_Decrypt2 | 21 | `b42a_kd2c.c` | `pKeyMaster`/`pBuffer` swap s1/s2 |
| rt_parse_register | 32 | `b42s_reg.c` | register copies; batch 19's `r2.c` (20) is still the better start |
| KM_GetMediusPublicKey | 37 | `b42a_gmpk2.c` | scratch registers of the unaligned 64-byte copy |

## Medius batch 41 (2026-12-04)

**1,029 Medius functions now compile to exact retail bytes** (1,028 after batch 40). The Medius
load segment at 0x01E9A000 has 0 differing bytes of 647,072. All 20 targets got a first attempt;
one matched.

| Module | Added |
| --- | --- |
| `rt_ssl/src/SSLLib.c` | 1: CreateFinishedMsg |

Globals named (in `config/symbols_core.text.txt` and `DOCS/symbols/MEDIUS_GLOBALS.csv`):

- mediusSSLSenderClient (0x00199EA0, "CLNT") and mediusSSLSenderServer (0x00199EA8, "SRVR"): the
  SSL 3.0 sender tags.
- mediusSSLPad1 (0x00199EB0, 0x36 bytes) and mediusSSLPad2 (0x00199EE0, 0x5C bytes): the SSL 3.0
  pads; MD5 hashes 0x30 bytes of each, SHA 0x28.
- mediusSSLAssertFinishedMsgSize (0x0019A350): CreateFinishedMsg's size assert string.

Types and prototypes:

- SSLLib: prototypes for md5Init, md5Final, SHAInit, SHAFinal and CreateAlertMsg (the last was
  implicitly declared; its callers compile the same with the prototype). `SSL_HASHCTX` is the
  0x60-byte hash context.

Shapes that worked:

- CreateFinishedMsg: copy `pSSL->md5Ctx` into a local at its declaration, and copy
  `pSSL->shaCtx` only just before the SHA half.

Near misses (best tries in `build/medius-work/claude/`; words include relocation lines):

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| rt_p2p_process_token_data | 45 | `b41r_ptd4.c` | GCC merges the two identical 9-argument callback blocks retail keeps apart |
| CreateClientHelloMsg | 45 | `b41r_cch5.c` | shift/store scheduling in the random loops |
| rt_p2p_send_new_peer_info | 71 | `b41r_snpi6.c` | `peer` and the word base swap s7/s8 |
| rt_p2p_incoming_peer | 74 | `b41r_rip6.c` | `p` and `&idx` swap s1/s2 |
| MsgClientConnectCallback | 85 | `b41a_mcc4.c` | ci/p copy registers |
| ParseCertificate | 86 | `b41r_pc6.c` | order after the hash switch |
| NetIInitialize | 102 | `b41a_nii2.c` | shared constant 1 takes s0; retail keeps pIn there |
| rt_udp_process_version_exchange | 116 | `b41r_pve2.c` | 7 words short; SubHeader bytes read once in retail |
| NetISendObjectFullUpdate | 117 | `b41a_fu7.c` | register allocation in the filter branch and field loop |
| NetConnect_PeerToPeerUDP | 150 | `b41a_pup3.c` | callback-field store order and registers |
| rt_udp_process_data | 152 | `b41r_upd2.c` | s6/s7 swap; SubHeader byte load order |
| rt_udp_send | 155 | `b41r_usnd3.c` | locals layout and early-return structure |
| ParseX509Name | 168 | `b41r_pxn6.c` | pName/oid swap s5/s6 |
| VerifySignature | 170 | `b41r_vs2.c` | odd-key test exit shape |
| NetStreamMediaCreateInfo | 201 | `b41a_smci8.c` | goto layout fixes the size, not the registers |
| rt_p2p_complete_connection | 203 | `b41r_pcc2.c` | retail spills `my*4` (frame 0xD0 vs 0xC0) |
| NetIHostPeerToPeer | 167 | `b41a_ihp2.c` | register allocation and store order; error code is literal 0x26 |
| NetConnect_ClientServerTCP | 302 | `b41a_cst1.c` | first try; needs the NetConnectionInfo and NetConnectInParams layouts |
| ElementErrorExceedsThreshold | 374 | `b41a_eet4.c` | soft-float double arithmetic not reproduced |

Jump tables seen: ParseX509Name `jtbl_0019AC50` (6 entries), rt_p2p_process_token_data
`jtbl_00197460` (14), rt_p2p_complete_connection `jtbl_001973A0` (10).

## Medius batch 40 (2026-12-04)

**1,028 Medius functions now compile to exact retail bytes** (1,027 after batch 39). The Medius
load segment at 0x01E9A000 has 0 differing bytes of 647,072. This batch tried 33 functions, most
never attempted before. One matched; the rest are mid-sized functions that stop on register
allocation.

| Module | Added |
| --- | --- |
| `dme_client/src/DmeLocal.c` | 1: RemoteClientConnects |

Types and prototypes:

- DmeLocal: `NetTypeClientInfo` (0x2C) now has IP (0x0), Port (0x8), ClientStatus (0xC),
  Field10 to Field18, SMMigrateOrder (0x1C), bConnected (0x20), Field24 and Field28, matching the
  views in DmeObjectLocal and DmeObjectMessage.
- DmeLocal: `NetSystemStatusCallbackParams` (0x10: pConnInfo, SystemStatus, Field8, pUserData) and
  `NetRemoteClientConnectParams` (0x18: pConnInfo, ClientIndex, pAddress, ClientStatus, Field10,
  pUserData) are the records passed to the system-status and remote-connect callbacks.
- DmeLocal: prototypes for `NetCreateClientInfo` and `KM_GetLocalPublicKey`.

Findings:

- rt_circ_buf_normalize_with_buf matches (`build/medius-work/claude/b40r_n2.c`) as soon as
  rt_circ_buf_copy is compiled C above it: with the copy kept as assembly, the `force == 1` test
  becomes `bnel`. It is blocked only on rt_circ_buf_copy (batch 37's branch-likely rule).
- rt_circ_buf_copy: the closest shape (`b40c_copy3.c`) nests everything under
  `if (dest && buffer && size)` with `result = RT_INVALID_PARAM` preset, but GCC keeps the
  `used < size` test in v1 where retail reuses v0 and annuls `li v0,200`.
- RemoteClientDisconnectEvent returns `int` (the module declares it `void`).

Near misses (best tries in `build/medius-work/claude/`):

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| rt_circ_buf_normalize_with_buf | 1 | `b40r_n2.c` | needs rt_circ_buf_copy compiled above it |
| RemoteClientDisconnectEvent | 1 real | `b40a_rcde2.c` | after `jal RemoteClientDisconnects`, `&gStreamMediaInterfacePtr` is built in v1, retail v0 |
| process_nat_resolution_timeslice | 17 with relocations | `b40r_u6.c` | `sw nRead` / `sh port` order and `li 0xd6d9` placement |
| sceBInetCreate | 23 | `b40r_c6.c` | `cid` copy in t0, retail a3 |
| rt_comm_platform_resolve_interface | 24 | `b40r_r3.c` | s-register order of the hoisted `lui`s; returns the interface pointer |
| sceBInetVSendTo | ~39 | `b40r_v3.c` | s0/s1 swapped; ip `lwl/lwr` hoisted above the CID_DATA copy |
| RCSaltyInitialize | ~59 | `b40r_s4.c` | ctx copied to t3; retail keeps a0 |
| sceBInetRecvFrom, sceBInetRecv | 116, 142 | `b40r_rf1.c`, `b40r_rv1.c` | `total`/`n` merged; `cid`/`lb` registers swapped |
| DmeObjectResolveInterface | first try | `b40a_droi2.c` | ~60 handler stores in a scheduled order source order does not give |
| MsgClientConnectCallback, NetStreamMediaRecordVideo, StreamMediaBufferRequestHandler, NetStreamMediaRequestBuffer, EncodeData, NetICreateObject, NetIHostPeerToPeer, NetObjectFullUpdatePacketHandler | - | `b40a_mcc5.c`, `b40a_rv5.c`, `b40a_brh6.c`, `b40a_rb2.c`, `b40a_ed.c`, `b40a_nco.c`, `b40a_ihp2.c`, `b40a_nofu.c` | register allocation (a2/a3), reloads of address-taken locals |

Not attempted yet: rt_p2p_send_new_peer_info, ParseX509Name, ParseCertificate, rt_udp_send,
VerifySignature, rt_p2p_incoming_peer, rt_p2p_process_token_data, CreateClientHelloMsg,
CreateFinishedMsg, rt_udp_process_version_exchange, rt_p2p_complete_connection,
rt_udp_process_data, NetISendObjectFullUpdate, NetStreamMediaCreateInfo.

## Medius batch 39 (2026-12-04)

**1,027 Medius functions now compile to exact retail bytes** (1,021 after batch 38). The Medius
load segment at 0x01E9A000 has 0 differing bytes of 647,072. This batch tried functions nobody
had attempted before: 34 of the 46 targets got a first attempt.

| Module | Added |
| --- | --- |
| `rt_ssl/src/master_secret.c` | new module; 1: CalcMasterSecret (CalcKeysFromMaster stays assembly) |
| `rt_libnet/ee/src/libnetb.c` | 2: sceBInetClose, init_vblock_trans |
| `MediusClientLibrary/src/MediusClient.c` | 2: FUN_01ed5528 (returns ghMyConnection), FUN_01ed5538 (returns GlobalInitFlag) |
| `dme_object/src/DmeObjectMessage.c` | 1: DataStreamUpdatePacketHandler |

Globals named (in `config/symbols_core.text.txt` and `DOCS/symbols/MEDIUS_GLOBALS.csv`):

- mediusLibnetbCidTail (0x00167EF0): the last node of the CID list.
- mediusSSLMasterLabelA, mediusSSLMasterLabelBB, mediusSSLMasterLabelCCC (0x0019A488,
  0x0019A490, 0x0019A498): the SSL 3.0 master-secret labels "A", "BB", "CCC".

Types and prototypes:

- DmeObjectMessage: `NetTypeDataStream` has Field1 (0x1) and Field1C to Field28 as in
  DmeObjectLocal; `MediusObjectLocals` 0x170 is `DataStreamUpdateCallbacks`, indexed by the
  stream type.
- master_secret: the MD5 and SHA contexts are 0x60-byte blobs (`CMS_MD5_CTX`, `CMS_SHA_CTX`).

Shapes that worked:

- DataStreamUpdatePacketHandler: the stream set-up stores go Field14, Type, bFlag5, Field18,
  Field1C, Field1, bHasBuffer, Field20, BufferComplete, Field28. The circular-buffer copy reads
  `ds->CircBuf.pBuf` and `ds->CircBuf.nSize` through the stream, not through a local.
- init_vblock_trans: the copy block is written out twice (message, then each vector entry), and
  `cnt -= chunk` comes before `n -= chunk`.
- CalcMasterSecret: one MD5 context over the pre-master secret, copied by struct assignment
  before each of the three rounds.
- A `switch` with only two real cases becomes an if-chain; listing the empty cases
  (UpdateClientStatusPacketHandler: `case 0: case 1: case 2: case 4:`) gives retail's jump table.

Probe tools: `build/medius-work/run.sh <module> <function> <candidate> <short>` wraps
`b39a_ctx2.py`, which also inserts a candidate's own type and prototype lines into the module
copy before probing.

Near misses (best tries in `build/medius-work/claude/`):

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| NetIRequestCreateRemoteNamedObject | 18 with relocations | `b39b_ncrno3.c` | ConnInfo in a3 vs v1; tail store order |
| UpdateClientStatusPacketHandler | 19 with relocations | `b39b_ucsp6.c` | switch value in a0, retail a1 |
| AcceptClientIntoGame | 40 | `b39b_acig2.c` | loop counter reuses s0 in retail |
| OnReceivedLANFindRequest | 42 | `b39a_lfreq4.c` | `in+0x1C` load placement around the block copy |
| InitLANFindReply | 70 | `b39b_ilfr2.c` | one word short; `desc` copy temporaries |
| SendGroupedFieldUpdate | 72 | `b39b_sgfu.c` | GCC keeps base+4 in s0; retail keeps the base |
| CreateGlobalObjectInfo | 106 | `b39b_cgoi.c` | extra `err == 0` compare in the loop |
| LANFindResultsPacketHandler, LANFindPacketHandler | 91, 115 | `b39b_lfrp6.c`, `b39b_lfph2.c` | reply-buffer address hoisted into s3 |
| MediusDArgList_popRowData | ~90 | `b39a_pop3.c` | nine saved registers vs retail's eight |
| CalculateMAC | 127 | `b39r_mac.c` | structure; 0x29C vs 0x2A8 |
| sceBInetRecvEcho, process_data_block, rt_udp_connect, ParseHandshake, CreateClientKeyExchangeMsg | 10 to 80 | `b39r_recvecho.c`, `b39r_pdb.c`, `b39r_conn.c`, `b39r_ph.c`, `b39r_ckx.c` | register assignment |

Not attempted yet: sceBInetRecvFrom, sceBInetRecv, process_nat_resolution_timeslice,
rt_p2p_send_new_peer_info, rt_udp_send, rt_p2p_incoming_peer, ParseX509Name, ParseCertificate,
VerifySignature, and the rest of the DME/StreamMedia list after CreateGlobalObjectInfo.

## Medius batch 38 (2026-12-03)

**1,021 Medius functions now compile to exact retail bytes** (1,008 after batch 37). The Medius
load segment at 0x01E9A000 has 0 differing bytes of 647,072. This batch re-probed 82 near misses
inside a copy of their own module (`build/medius-work/b38_ctx.py <module> <function> <candidate>
<out>`), so the compiler sees the same compiled callees as the real build.

| Module | Added |
| --- | --- |
| `MediusMessage/src/MediusMessage.c` | 8: _getTransactionId, _packMessage, constructIn, constructOut, sendResponse, sendRequest, sendResult, sendException |
| `MediusClientLibrary/src/MediusClient.c` | 2: MediusResolveAddrCallback, MediusAccountLogin |
| `rt_crypt/src/rt_crypt.c` | 1: KM_GetGameSessionKey |
| `rt_util/rt_timebase.c` | 1: rt_timebase_update_globaltime |
| `rt_util/rt_circ_buf.c` | 1: rt_circ_buf_is_wrapped |

Module context alone fixed none of the 82: every re-probed candidate kept its word count. All 13
matches came from body changes.

MediusAccountLogin's strings (0x001983F0 to 0x00198478) have their own rodata slot.

Globals named (in `config/symbols_core.text.txt` and `DOCS/symbols/MEDIUS_GLOBALS.csv`):

- mediusMessageLastTransactionId (0x0016A078): the last id handed out by _getTransactionId.

Types and prototypes:

- MediusMessage: `MediusMessageInterface` with `constructIn` (0x0), `constructOut` (0x4) and
  `getObjectSize` (0x1C); `MediusMessage_I` is the instance at 0x001995E8.
- MediusClient: `MediusBillingLoginParams` (0x1B0: LoginValue, AccountName[0x100] at 0x8,
  Password[0x40] at 0x108, Extra[0x68] at 0x148) and `MediusResolveAddrData` (Status, Error,
  NetAddressList).

Shapes that worked:

- MediusMessage null checks: two separate `if (x == 0) return -0x15;` lines, then `return f(...);`.
  This gives both the hoisted `-21` load and the tail-call `j` that batch 13 could not combine.
  Stores go transactionId, clientContextId, then transactionState.
- `_getTransactionId`: `if (id < 0xFFFFFFFF) return id; if (last == 0xFFFFFFFF) last = 0; return ++last;`.
- constructOut: `unsigned int rest = size - 0x4C;` first, `p = (char *)msg + 0x4C` after the
  memset, then `rt_init_pack_buffer(&msg->buffer, p, p + rest)`.
- sendResult/sendException: load `MediusMessage_I.getObjectSize` into a local once and call it
  twice (the alloca size and the constructOut argument).
- KM_GetGameSessionKey: everything nested under `if (pKey) { ... }` with one `return 0xFFFFFFFF`
  at the end.
- rt_timebase_update_globaltime: the `rtTimebaseStarted` test comes before `half = roundTrip >> 1`.
- rt_circ_buf_is_wrapped: `int one = (buffer != 0);` at the top, then `*wrapped = one` in the
  else branch.
- MediusAccountLogin: the billing branch ends with `if (ret != 0) return
  MediusErrorSendingMessage; return MediusErrorNone;`; the other branch keeps the ternary.
- MediusResolveAddrCallback ends with the no-op `mediusProcessingState = mediusProcessingState;`.
  It emits no code but stops GCC from tail-calling the final MediusSetProcessingState, as retail
  does. No cleaner form was found; the original probably had a statement there that compiled away.

Near misses (best tries in `build/medius-work/claude/`, or `build/medius-work/` for older files):

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| rt_comm_skip_query_section | 2 | `b34s_near_rt_comm_skip.c` | `addiu v1,v1,5` before `li v0,0xc35a` |
| rt_comm_get_host_by_name_nb | 2 | `b34s_near_rt_comm_ghbn.c` | `lui a0` vs retail `lui v0` |
| rt_p2p_quit_overlay | 2 | `near_rt_p2p_quit_overlay.c` | `move v0,zero` before `lw v1,476(s0)` |
| rt_p2p_determine_new_host | 2 | `p28_d4.c` | order of `li 0xFFFE` and `li 0xFFFF` |
| ArbitrateJoinPacketHandler | 2 | `b37r_ara_1.c` | `lbu pVoid[0]` before `lw s2` |
| RequestOwnershipPacketHandler | 2 | `b36d_om_ro.c` | 0x90/0x94 stores swapped; needs NetConnInfo and NetTypeObjectInfo fields |
| MediusGetUniverseInformation | 2 | `mc2_uv_a.c` | UA[56], `jal`, FP[56] in the slot; 12 more orders |
| rt_udp_find_connection | 3 | `b36n_udp_fc6.c` | unchanged in context |
| MediusSessionBegin | 3 | `mc2_sb1.c` | store order sb, UA[1], FP[1] |
| NetStreamMediaPlayVideo | 4 | `b37r_pva_best.c` | 148/116 load and store order |
| NetFindNextSessionMaster | 4 | `b31o_l8.c` | `li v0,256`/`beql` vs `li v1`/`beq` |
| GetFreeNetObjectBlock | 6 | `b31o_m3.c` | `c` and `start` registers swapped |
| NetGetClientPingInfo | 8 | `b38a_ngc_b.c` | prologue: `sll` first, `sltiu` result in a0 |
| rt_p2p_update_grid | 9 | `near_rt_p2p_update_grid.c` | `k` and `myIndex` registers swapped; module prototype lacks the third argument |
| MediusAccountLogout | 9 | `b32m_MediusClient_al.c` | scheduling around the printfs |
| NetSendMessageByTCP | 11 | `b31c_s15.c` | `movz t3,s0,v1` and `move a1,zero` order |
| rt_p2p_process_join_overlay | 56 in context | `p4_body.c` | missing `move t0,v0` element-pointer copy |

Not retried or not ported this batch: candidates whose preludes conflict with their module's
types (NetCheckForPingTimeouts, NetIDisconnect, NetInitialize, ElectSessionMaster, NetJoin2,
pushField, createMask and others), and rt_ac_iop_query, dma_pump_get_block,
rt_p2p_process_game_session_key, KM_GetMediusPublicKey (undeclared names in their module).
In rt_p2p.c, the placeholder prototypes of rt_p2p_update_grid, rt_p2p_send and
rt_udp_send_unconnected need real signatures before those can be placed.

## Medius batch 37 (2026-12-03)

**1,008 Medius functions now compile to exact retail bytes** (995 after batch 36). The Medius load
segment at 0x01E9A000 has 0 differing bytes of 647,072. This batch went back to the closest near
misses instead of untried functions.

| Module | Added |
| --- | --- |
| `MediusDList/src/MediusDField.c` | 3: getFieldId, getTypeId, print |
| `dme_object/src/DmeObjectLocal.c` | 2: NetIFreeAllObjects, NetGetDataStreamPacket |
| `dme_client/src/DmeLocal.c` | 1: NetProcessEchoRequests |
| `StreamMedia/src/sequence.c` | 1: AddSequence |
| `dme_object/src/DmeObjectMessage.c` | 1: DataStreamEndPacketHandler |
| `rt_util/rt_token.c` | 1: rt_token_list_grant_ownership |
| `rt_comm/src/ps2/scei/rt_comm_platform.c` | 1: rt_comm_platform_get_dns_servers |
| `rt_util/ps2/rt_time_platform.c` | 1: rt_time_platform_get_date_time |
| `rt_udp/src/rt_udp.c` | 1: rt_udp_is_duplicate_packet |
| `MediusClientLibrary/src/MediusClient.c` | 1: MediusCheckRequestQueue |

The eight `bnezl`/`beqzl` near misses (rt_token_list_grant_ownership, get_dns_servers,
MediusCheckRequestQueue, NetGetDataStreamPacket, NetIFreeAllObjects, get_date_time,
is_duplicate_packet, DataStreamEndPacketHandler) all match. Seven of them only needed their
compiled callees above them, which the modules already have; see "Branch-likely depends on which
callees are compiled above the caller" under "Pinned for later". DataStreamEndPacketHandler has a
different cause: it matches as `if (ds == 0) return 1; if (ds->Status == 2) { ... } return 1;`.

NetProcessEchoRequests' jump table (0x00195EB0, 5 entries) has its own rodata slot.

Globals named (in `config/symbols_core.text.txt` and `DOCS/symbols/MEDIUS_GLOBALS.csv`):

- rtTimePlatformDateValid (0x00168BA2): set once rt_time_platform_get_date_time has read the date.

Types and prototypes:

- MediusDField: `MediusDFieldDef.numElem` (0x18) is unsigned, as in MediusDArgList and
  MediusDMetaType; print compares it with `sltiu`.
- sequence.h: `AddSequence(CSequence *, NetStreamMediaAudioType, unsigned int nSequence,
  unsigned char *pBuffer, unsigned int cbSize)`; `THRESHOLD` has NORMAL (0), LOW (1), HIGH (2).
- DmeLocal: `rt_time_get_time_stamp` returns `int` (with `void`, `li v1,2` lands in the wrong
  register).

Shapes that worked:

- getFieldId/getTypeId: `if (!f) return 0; d = f->def; return d->fieldId;`.
- print: two early returns for the null field and null data, then both `numElem` branches.
- AddSequence: the memcpy destination is `(char *)(index * sizeof(SEQBLOCK) + 24) +
  (unsigned int)pSequence`; everything else indexes `m_Blocks[index]`.

Near misses (best tries in `build/medius-work/claude/`, or `build/medius-work/` for older files):

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| rt_p2p_process_join_overlay | 1 short | `b37r_jo0.c` | missing `move t0,v0` for the element pointer; 14 shapes |
| rt_comm_skip_query_section | 2 | `b34s_near_rt_comm_skip.c` | exit block order; about 11 tail shapes |
| rt_comm_get_host_by_name_nb | 2 | `b34s_near_rt_comm_ghbn.c` | `lui` of `&mediusCommLookupData` in a0, retail v0 |
| rt_p2p_quit_overlay | 2 | `near_rt_p2p_quit_overlay.c` | retail `lw v1,476(s0)` before `move v0,zero`; 6 tails |
| ArbitrateJoinPacketHandler | 2 | `b37r_ara_1.c` | retail `lbu pVoid[0]` before `lw s2` |
| MediusGetUniverseInformation | 2 | `mc2_uv_a.c` | UA[56], `jal`, FP[56] in the slot; 4 more orders |
| rt_udp_find_connection | 3 | `b36n_udp_fc6.c` | `ld a0,0(sp)` before the `ldl`/`ldr` |
| sceInetName2Address | 3 | `b37r_n2a_b_0.c` | MemcpyS argument order |
| MediusAccountLogin | 3 | `b37r_ala_*.c` | retail duplicates `li v1,-5`/`movz` in the billing branch |
| MediusSessionBegin | 3 | `mc2_sb1.c` | store order sb, UA[1], FP[1] |
| NetStreamMediaPlayVideo | 4 | `b37r_pva_best.c` | load order 148/116 before stores; all 120 store orders |
| rt_udp_pre_accept | 4 | `b37r_pa0.c` | `36(s2)` before `12(s2)`; all 24 load and store orders |
| MediusResolveAddrCallback | 4 | `b32m_MediusClient_s2.c` | retail `jal` without a tail call |
| NetFindNextSessionMaster | 4 | `b31o_l8.c` | prototype flips do not help |
| NetGetClientPingInfo | 8 | `dl2_r3.c` | `sll`/`sltiu` before the `addiu sp` |

Not retried this batch: MemcpyD, MemcpyS, rt_token_create_table, StreamMediaClientInfoPacketHandler,
rt_p2p_update_grid, MediusAccountLogout, GetFreeNetObjectBlock. Several near misses above were
probed stand-alone; with the batch 37 rule they may behave differently inside their module.

## Medius batch 36 (2026-12-03)

**995 Medius functions now compile to exact retail bytes** (990 after batch 35). The Medius load
segment at 0x01E9A000 has 0 differing bytes of 647,072.

| Module | Added |
| --- | --- |
| `rt_util/rt_token.c` | 3: rt_token_list_check_ownership, rt_token_build_token_list_msg, rt_token_list_update_ownership |
| `dme_object/src/DmeObjectLocal.c` | 1: NetClientLeaves |
| `StreamMedia/src/StreamMedia.c` | 1: p2p_overlay_data_cb |

rt_p2p_process_internal_message is 2 words off (see near misses), so it stays assembly; its jump
table is at 0x00197350 (19 entries, case 12 is the default) and the cases are in source order
0, 1, 16, 2, 3, 13, 4-11, 14, 15, 17, 18.

Types and prototypes:

- rt_p2p: every `rt_p2p_process_*` handler takes `(RT_P2P *, RT_PEER_INDEX, RT_U1BYTE *pData,
  RT_U4BYTE size)`. The handlers matched earlier with fewer parameters now carry the unused ones,
  and connection_detached/broadcast_disconnect read their message through `pData`.
  rt_p2p_process_internal_message takes `RT_U4BYTE size`. `RT_P2P` 0x200 is
  `pMsgCallback(peerIndex, pData + 2, size - 2, pArg, pUserData)` for message type 10.
- DmeObjectLocal: `MediusObjectLocals` 0x120 `nObjects`, 0x124 `bAccepted`, 0x13C `State`;
  `NetConnInfo` 0x45C and 0x480/0x484 (request callback and data).
- StreamMedia: `sequence.h` declares `AddSequence` and `AddVSequence`.
- rt_token_list_check_ownership and NetClientLeaves return void.

Shapes that worked:

- Token bitmaps: `byte * 8 + firstID` (operand order matters), an `unsigned char mask = 1 << bit`
  local, and the token id as `unsigned int` cast to `unsigned short` where used.
- rt_token_list_update_ownership: `owner = 0` at the top, `t = id` before the `mode >= 2` test,
  and `else if (owner == RT_TOKEN_NO_OWNER) remove; else store`.
- NetClientLeaves stores `Field14`, `Field10`, then `ClientStatus`.
- p2p_overlay_data_cb's audio loop bounds on `info->MaxIncomingAudioStreams` directly; the video
  branch needs a local sequence pointer.

Facts from the helpers not yet in the module C:

- DmeObjectLocal: `NetConnInfo` 0x454 `ConnectStatus`, 0x468 `ConnectionType`;
  `MediusObjectLocals` 0x134 (NetJoin2 clears it); `NetTypeClient` has `char Name[0xC]` at 0x18.
  `NetJoinInParams` is 0x48 bytes: bDefaultSet, pConnInfo, Name[0xC], NumObjects,
  NumDataStreams, State, then join, client-join, SM, ownership and request callbacks with data.
- RequestOwnershipPacketHandler uses a 0x10-byte `NetTypeOwnershipRequestData` {pConnInfo,
  ClientIndex, ObjectIndex, pUserData}; the reply is {client, pad, object (u16), status}.
- DmeLocal: `mediusNetUpdateErrors` is {Size; {conn, err} Conn[4]; Error at 0x24};
  `medius_UDPInterface` 0x64/0x68 are `int (*)(int)`.
- StreamMedia: `NetTypeStreamMediaInfo` 0x40/0x44 record callback and data, 0x50/0x54,
  0x60/0x64 and 0x70/0x74; `VCODEC_JPEG_INTERFACE` 0x04 and 0x18. The helper's candidate declared MaxClients signed; the
  matched functions compare it unsigned, so it stays unsigned.
- rt_p2p `RT_P2P` 0x210 is a second callback (rt_p2p_send_peer_info).

Near misses (best tries in `build/medius-work/claude/`):

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| rt_token_list_grant_ownership | 1 | `b36d_rt_token_grant.c` | `bnezl` where retail has `bnez` with `sll v0,s5,3` in the slot |
| rt_p2p_process_internal_message | 2 | `b36n_matches_rt_p2p.c` | case 10 loads `pMsgCallback` (0x200) before `pUserData` (0x218); retail loads 0x218 first. Locals for either, both, and `(*p->pMsgCallback)()` tried |
| RequestOwnershipPacketHandler | 2 | `b36d_om_ro.c` | two stores (0x90/0x94) swapped; all 120 orders of the five assignments tried |
| rt_udp_find_connection | 3 | `b36n_udp_fc6.c` | registers |
| NetStreamMediaPlayVideo | 4 | `b36n_sm_pvA.c` | register swap in the tail |
| NetStreamMediaPlayAudio | 22 | `b36n_sm_pa4.c` | buffer loop registers and scheduling |
| ElectSessionMaster | 28 | `b36d_om_esm.c` | s4/s5/s6 numbering, `jd[0]`/`jd[1]` store order |
| NetStreamMediaRecordAudio | ~28 | `b36n_sm_ra2.c` | scheduling |
| rt_parse_register | 32 | `b36d_rt_parse_reg2.c` | retail does not copy a1 and uses t3 for a0 |
| rt_p2p_send_token_list_msg | 33 | `b36n_p2p_tlm.c` | stack slots of the message and vector |
| NetJoin2 | 34 | `b36d_ol_nj2.c` | registers and load order of the parameter copies |
| rt_p2p_connect | 49 | `b36n_p2p_conn2.c` | registers |
| rt_p2p_send_list | ~60 | `b36n_p2p_sl4.c` | loop shape |
| rt_token_list_release_ownership | 63 | `b36d_rt_token_rel.c` | bit/id registers swapped, rotated loop |
| rt_p2p_generate_grid_add_peer | ~71 | `b36n_p2p_gap3.c` | registers |
| NetStreamMediaAudioEncodeAndSend | ~107 | `b36n_sm_ae2.c` | structure |
| rt_p2p_send_overlay | ~119 | `b36n_p2p_so2.c` | stack and registers |
| rt_p2p_process_grid_data | ~136 | `b36n_p2p_pgd2.c` | |
| rt_p2p_send_peer_info | ~137 | `b36n_p2p_spi2.c` | 0x2A8 vs 0x294; flow decoded |
| NetUpdateAll | 141 | `b36d_dl_nua.c` | callback load order |

SendClientDataStreams uses soft-float `dp*` helpers and a double at 0x00197C20.

Not attempted yet: DmeGameFind, the large DmeLocal connect/initialise functions, most of
DmeObjectMessage, rt_udp create/connect/send/process_*, the remaining rt_p2p functions, StreamMedia
record/buffer/create functions, codec, and the libnetb, SSL and x509 functions.

## Medius batch 35 (2026-12-03)

**990 Medius functions now compile to exact retail bytes** (980 after batch 34). The Medius load
segment at 0x01E9A000 has 0 differing bytes of 647,072.

| Module | Added |
| --- | --- |
| `rt_udp/src/rt_p2p.c` | 4: rt_p2p_get_peer_buffer_stats, rt_p2p_get_buffer_stats, rt_p2p_join_overlay, rt_p2p_fill_new_peer_struct |
| `rt_util/rt_parse.c` | 2: rt_parse_timeout_frag_msg, rt_parse_fragment_handler |
| `rt_udp/src/rt_udp.c` | 1: rt_udp_process_acknowlege |
| `rt_util/rt_time.c` | 1: rt_time_calc_diff |
| `rt_util/rt_token.c` | 1: rt_token_grant_ownership |
| `rt_upnp/src/rt_upnp.c` | 1: rt_upnp_set_memory_ceiling |

Types and prototypes:

- rt_parse: `RT_PARSE_FRAG_MSG` is the full 0x34-byte reassembly slot (inUse, Count, Id,
  TotalSize, Received, nReceived, the handler's three leading arguments, a time stamp, message
  class/type and the buffer). `RT_PARSE_FRAG_HDR` is the 0x14-byte fragment header. The handler
  copies the header through a packed wrapper (`RT_PARSE_FRAG_PK`); that gives the retail
  `lwl`/`lwr` tail of the 20-byte copy.
- rt_p2p: `RT_P2P` 0x190 is `RT_P2P_PEER **pPeerList`; `rt_p2p_isend_list(p, list, n, flags,
  vec)`; new `RT_P2P_NEW_PEER_MSG` (0x24).
- rt_udp: rt_udp_process_acknowlege tests `ProtocolFlags & 0x8800` with a 32-bit `lw` and
  `& 0x2000` with `lhu`, so the first test reads the field through an `RT_U4BYTE` cast.
- rt_upnp_set_memory_ceiling returns `long` (retail clears v0 with `daddu`).
- rt_token_grant_ownership tests `max_tokens`, not `num_tokens`, for the empty table.

Shapes that worked:

- A pre-set `RT_RESULT r = 2;` returned early hoists `li v0,2` to the top (rt_time_calc_diff).
- A `goto` into the loop test avoids strength reduction and gives the retail loop layout.
- Vector append: `n = vec->nCount; if (n < 8) { vec->e[n].nLength = L; vec->e[n].pData = &msg;
  vec->nTotal += L; vec->nCount++; }` gives the retail `addu; sw; move; sw` sequence.

Near misses (best tries in `build/medius-work/claude/`):

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| rt_udp_is_duplicate_packet | 3 | `b35n_udp_dup*.c` | retail `beqz`/`bgez` with `move v0,zero` in the slot; gcc emits branch-likely |
| rt_p2p_send | 17 | `b35n_p2p_snd*.c` | one register choice (`li a0,2; addu v1,s0,v0`) |
| rt_circ_buf_is_wrapped | 18 | `b35s_w2.c` | `sltu a2,zero,a0` store of `buffer != 0` |
| rt_token_release_ownership | 21 | `b35s_tok6.c` | shared epilogue with `ori v0,0xDAC2` in every slot |
| rt_circ_buf_free, rt_circ_buf_use | 24 | `b35s_cb2.c` | gcc if-converts to `movz`; retail `beql` and one store after the join |
| rt_p2p_generate_grid_fill_empties | 27 | `b35n_p2p_fe2.c` | register numbering only |
| rt_p2p_process_game_session_key | 27 | `b35n_p2p_gsk.c` | `gCryptInterfacePtr` in v1, retail a1 |
| rt_p2p_send_token_msg | 29 | `b35n_p2p_mp.c` | registers |
| KM_GetMediusPublicKey | 37 | `b35s_kmp.c` | global address in a3, `nop` in the first `beqz` slot |
| rt_token_update_ownership | 45 | `b35s_tu3.c` | shared `daddu v0,zero` exit block |
| sceBInetSendEcho | 47 | `b35s_lnb5.c` | signed `lb` vs `lbu`, address-byte load hoisted |
| rt_parse_find_frag_msg | 59 | `b35s_pf6.c` | retail rematerialises `lui v0` at the join; gcc reuses s7 |
| NetIStreamMediaEndRecording | 68 | `b35n_sm_er2.c` | |
| rt_udp_broadcast | ~98 | `b35n_udp_bc*.c` | early-check branch layout |

Hand-written, skipped: md5Encode (in-place `dsrl` chain, branch back to the entry),
RCInitialize (`nop` in every slot), rt_time_platform_timer_getcount (`mfc0 Count`).

The one-instruction `func_XXXXXXXX` fragments and rt_msg_client (another compiler) were left
out of the lists. `build/medius-work/b35_all.txt` has every remaining function with its size and
whether this file mentions it.

Not attempted yet: most of rt_udp (connect, create, send, process_*, event_check), the larger
rt_p2p functions, StreamMedia play/record/buffer functions, codec Encode/DecodeData,
rt_parse_fragment_message, the rt_token list functions, the rest of libnetb, RSA2048Encrypt,
rt_comm_platform create/resolve, rt_ssl and x509.

## Medius batch 34 (2026-12-03)

**980 Medius functions now compile to exact retail bytes** (971 after batch 33). The Medius load
segment at 0x01E9A000 has 0 differing bytes of 647,072.

| Module | Added |
| --- | --- |
| `rt_crypt/src/rt_crypt.c` | 3: KM_DigiSign, KM_DigiVerify, GetSoftwareKeyPair |
| `rt_comm/src/rt_comm.c` | 1: rt_isdigit |
| `rt_comm/src/ps2/scei/rt_comm_platform.c` | 1: rt_comm_platform_startup |
| `dme_object/src/DmeObjectRegister.c` | 1: RegisterChildStructure |
| `dme_object/src/DmeObjectLocal.c` | 1: NetIOpenDataStream |
| `dme_client/src/DmeLocal.c` | 1: NetSetIncomingClient |
| `dme_client/src/DmeMessage.c` | 1: RegisterDMEmessages |

NetSetIncomingClient's jump table (0x00195E90, 8 entries) has its own rodata slot.

Types and prototypes:

- DmeObjectRegister: `RField` (0x20: Offset, ElemSize, Count, Type, Interval, bUpdate, Bits at
  0x1C) and `RStruct` (0x30: nFields at 4, Name[0x20], Fields at 0x28, Offsets at 0x2C).
  `MediusObjectLocals` 0x168 is the field array and 0x16C the structure array; a field Type of
  0x10 or more names the child structure `Structs[Type - 0x10]`. `nFields` is compared signed.
- DmeObjectLocal: `NetTypeDataStream` fields 0x01, 0x08 and 0x1C-0x28 are named;
  `MediusObjectLocals.nDataStreamTypes` (0x11C). `NetIOpenDataStream` takes nine scalar
  arguments, not a struct by value.
- DmeLocal: `NetIncomingClientInParams`, `NetIncomingClientOutParams`, `NetIncomingPeerParams`.
- DmeMessage: `NetIRegParseMessage` returns `int` (with `void` the registers differ); the
  object and stream-media interfaces are views with the parse-handler slots only (0xAC-0xD4,
  0xE8/0xEC and 0x48-0x60, 0x68/0x6C).

Unused facts from the helpers, not yet in the module C: `DmeGlobals` 0x3C is `int Mode` (2 is
UDP), `medius_UDPInterface` 0x90, `NetConnInfo` 0x480/0x484 (request callback and data),
`MediusObjectLocals` 0x120/0x124/0x164 and 0x180 (temporary fields, after `Objects`), and
`D_169B38` is the temporary field count.

The Makefile's Medius object list had literal `\n` text in place of line continuations (from
an earlier batch); make warned "target '\n' doesn't match the target pattern". They are now real
continuations.

Near misses (best tries in `build/medius-work/claude/`):

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| rt_comm_platform_get_dns_servers | 1 | `b34s_near_rt_comm_platform_dns.c` | `move v0,zero` in a delay slot |
| rt_comm_skip_query_section | 2 | `b34s_near_rt_comm_skip.c` | `addiu v1,5` / `li v0,0xC35A` order in the exit block |
| rt_comm_get_host_by_name_nb | 2 | `b34s_near_rt_comm_ghbn.c` | `&mediusCommLookupData` in v0, mine in a0 |
| dma_pump_get_block | 9 | `b34s_near_dma_get_block.c` | registers; `end - data` folds to `end - rd - 8` |
| DestroyGlobalObjectInfo | 10 | `b34d_ol_dgoi.c` | retail reuses a0 as the element pointer |
| NetILeave | 11 | `b34d_ol_leave.c` | order of the final independent stores |
| dma_pump_startup | 18 | `b34s_near_dma_startup.c` | `ctrl`/`size` load order, semaphore store order |
| AuthenticateCertificate | 29 | `b34s_near_x509_auth.c` | registers (`status` in t0) |
| rt_comm_platform_wait_for_interface_startup | 49 | `b34s_near_rt_comm_platform_wait.c` | loop shape, registers |
| sceBInetSendTo | 52 | `b34s_near_libnetb_sendto.c` | registers only |
| dma_pump_request_block | 67 | `b34s_near_dma_request_block.c` | s-registers only |
| NetIRegisterStructure | 74 | `b34d_reg_b.c` | extra copy of `hi(mediusObjectLocals+0x180)` |
| KM_Encrypt2 | 81 | `b34s_near_rt_crypt_enc2dec2.c` | header and pData registers swapped |
| LANFindGetMyPeerDesc | 83 | `b34d_gf_a.c` | block-copy scheduling |
| CheckFieldsForUpdate | 92 | `b34d_ol_cffu.c` | callee-saved register assignment only |
| SendLANFindReply | 99 | `b34d_gf_slr.c` | send-list append registers |
| NetCreateP2PInfo | 103 | `b34d_dl_cp2p.c` | retail spills local `t`, mine `a2` |
| KM_Decrypt2 | 112 | `b34s_near_rt_crypt_enc2dec2.c` | retail frame 0x150 with an unused RSA_KEYPAIR at sp+0x80 |
| NetIRequestObjectPrivateOwnership | 115 | `b34d_ol_ropo.c` | shared `-1` and `0xB` constants |
| FieldUpdatePacketHandler | 129 | `b34d_om_fup.c` | loop counter in `0(sp)` |

dma_pump_release_block hoists `li s0,16` across a memset call; no source reproduced it.
RCEncrypt/RCDecrypt and the LargeInt/SHA1 platform functions (MMI, 128-bit `lq`/`sq`, 64-bit
spills) look hand-written.

Not attempted yet: the larger DmeLocal, DmeObjectLocal, DmeObjectMessage and DmeGameFind
functions (see `build/medius-work/b34_dme.txt`), dma_pump_update, most of libnetb, SSLLib and
x509 parsing.

## Medius batch 33 (2026-12-03)

**971 Medius functions now compile to exact retail bytes** (945 after batch 32). The Medius load
segment at 0x01E9A000 has 0 differing bytes of 647,072.

| Module | Added |
| --- | --- |
| `rt_util/ps2/rt_ac_util.c` (new) | 8: my_intc_handler, rt_ac_free_iop_data, get_n_intc, rt_ac_iop_relocatable_tweak, rt_ac_get_active_thread_count, rt_ac_get_remenant_thread_count, rt_ac_get_total_interrupt_handlers, rt_ac_iop_memory_request |
| `rt_libnet/common/src/dma_pump.c` (new) | 4: dma_pump_send_block, dma_pump_get_local_proc_info, dma_pump_set_remote_proc_info, dma_pump_shutdown |
| `rt_ssl/src/SSLLib.c` | 4: SSL_AddRootCertificate, SSL_Create, ParseChangeCipherSpec, ParseCertificateMsg |
| `MediusDList/src/MediusDField.c` (new) | 2: getSize, PrintValueByTypeId_ |
| `rt_ssl/src/ClientMsg.c` (new) | 2: CreateChangeCipherSpecMsg, VerifyServerMAC |
| `rt_libnet/ee/src/libnet.c` | 2: sceInetRecv, GetInterfaceID |
| `rt_libnet/ee/src/platform.c` | 2: libnetb_mem_alloc, libnetb_mem_align_alloc |
| `rt_libnet/ee/src/libnetb.c` | 1: sceBLibnetTerminate |
| `rt_cert/src/x509.c` | 1: CreateCertificate |

The four new modules are on the Makefile's Medius object list. rt_ac_iop_relocatable_tweak's
jump table (0x00197790, 20 entries) has its own rodata slot.

Globals named (in `config/symbols_core.text.txt` and `DOCS/symbols/MEDIUS_GLOBALS.csv`):

- mediusLibnetbRecvPump (0x00167EF4) and mediusLibnetbSendPump (0x00167EF8): the two DMA pumps
  sceBLibnetInitialize starts; sceBInetUpdate reads blocks from the receive pump.
- Assert strings, following the existing `__assert(file, line, expr)` pattern:
  mediusClientMsgSourceFile, mediusClientMsgAssertZero, mediusSSLAssertRootCertStatus,
  mediusSSLAssertMallocFunc, mediusSSLAssertZero, mediusSSLAssertChangeCipherSize,
  mediusSSLAssertChangeCipherByte, mediusSSLAssertCertMsgSize, mediusSSLAssertCertParsed,
  mediusX509AssertRootCALen, mediusX509AssertRootStatus. The strings stay in the retail rodata;
  one `__FILE__` string is shared by every function of a file, so they are not per-function
  literals.

Types and prototypes:

- SSL: the region 0x20-0x414 is named: client/server sequence numbers (0x20-0x2C), timeNow
  (0x3C), the malloc/free/random callbacks (0x40-0x48), the session id (0x4C/0x50), client and
  server randoms (0x70/0x90), pre-master and master secrets (0xB0/0xE0), keys (0x130/0x140), the
  SHA-1 and MD5 contexts (0x150/0x1B0) and both RC4 states (0x210/0x312). The cipher fields are
  compared unsigned.
- `LibnetClient.server` (0x24). platform.c takes `RT_MEMORY_ALIGNED` and the allocator prototypes
  from `rt_memory.h`.
- `my_intc_handler(int cause)` has the SDK's interrupt handler signature.
- `libnetb_mem_alloc`/`libnetb_mem_align_alloc` only match as `return f(...) == 0 ? 0 : -1;`.

Near misses (best tries in `build/medius-work/claude/`):

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| getFieldId, getTypeId (MediusDField) | 2 each | `b33x_MediusDField_2.c` | `def` pointer in v1, result in v0 |
| copy, get, set, print (MediusDField) | 1-10 | `b33x_MediusDField_2.c`, `b33x_t5.c` | `-0x15` lands in v1 and is moved; retail keeps it in v0 |
| sceInetName2Address | 3 | `b33l_libnet_g.c` | MemcpyS argument setup order (varargs after `nretry`) |
| dma_pump_startup | 6 | `b33l_dma_d.c` | |
| CreateNetMsg | 6 | `b33l_ssl_c.c` | s2/s4 swap for `total` |
| dma_pump_get_block | 9 | `b33l_dma_d.c` | registers only |
| GetASN1Item | 16 | `b33l_x509_b.c` | n in t0, length in v0 |
| rt_ac_iop_query | 17 | `b33x_u10.c` | registers for the two `lui`s and s1/s2 |
| MemcpyD, MemcpyS | 17 | `b33l_libnet_c.c` | offset*4 into the dead `cd` register; inverted `slt`/`beqzl` |
| sceLibnetTerminate | 18 | `b33l_libnet_e.c` | delay loop placed before the test |
| process_control_block | 21 | `b33l_libnetb_c.c` | |
| dma_pump_release_block | 29 | `b33l_dma_d.c` | 0x10 kept in s0 across memset |
| createMask | 30 | `b33x_w1.c` | varargs loop shape |
| sceLibnetInitialize | 32 | `b33l_libnet_i.c` | delay loop placement |
| DeleteCertificate | 37 | `b33l_x509_a.c` | gcc uses `xor`/`movz`; retail keeps branches |
| pushField | 39 | `b33x_v3.c` | `li v0,-21` hoisting, mask-test load order |
| ParseUTCTime, ParseGENTime | 44 | `b33l_x509_t.c` | gcc folds the -36525 adjust into the constant |
| rt_ac_get_thread_info | ~56 | `b33x_rt_ac_util_3.c` | `li v0,2` up front, `move v0,zero` in a delay slot |
| ParseServerHello | 95 | `b33l_ssl_c.c` | gcc simplifies n to `idLen + 35`; frame 0x30 vs 0x40 |
| CreateClientFinishedMsg | 96 | `b33l_ssl_g.c` | `*p++` stores folded into offsets |

`MediusDType_I` (0x1994D0) is the middle of one function table based at 0x1994A8
(create___dupe2 at +0x00 through getMetaType at +0x34); pushRowData loads through that base.

`probe.py`'s `retail_size()` takes the first `<name>.s` it finds, so for names that exist in
several modules (copy, get, set, print) the size it prints is wrong; the word diff is correct.

Not attempted yet: rt_crypt, DmeGameFind, the remaining MediusClient functions, the libnetb
inet send/receive functions and most of SSLLib/x509 parsing (see `build/medius-work/b33_libs.txt`
and `b33_misc.txt`).

## Medius batch 32 (2026-12-03)

**945 Medius functions now compile to exact retail bytes** (918 after batch 31). The Medius load
segment at 0x01E9A000 has 0 differing bytes of 647,072.

| Module | Added |
| --- | --- |
| `MediusClientLibrary/src/MediusClient.c` | 7: BillingLoginCallback, BillingLogoutCallback, MediusConnect, MediusDisconnectCB, MediusAccountLoginInternal, MediusJoinGame, MediusCreateMessageID |
| `rt_udp/src/rt_udp.c` | 7: rt_udp_get_pool_used, rt_udp_process_unconnected_data, rt_udp_destroy, rt_udp_event_process, rt_udp_disconnect, rt_udp_buffer_data_for_send, rt_udp_resolve_interface |
| `StreamMedia/src/StreamMedia.c` | 6: StreamMediaClientInfoPacketHandler, StreamMediaBufferGrantedHandler, StreamMediaBufferReleaseHandler, NetStreamMediaDestroyInfo, NetStreamMediaRemoteClientDisconnects, StreamMediaHostQueryHandler |
| `rt_udp/src/rt_p2p.c` | 6: rt_p2p_process_overlay_type, rt_p2p_ignore_peer_in_overlay, rt_p2p_handle_timeout_event, rt_p2p_process_peer_host_query, rt_p2p_destroy, rt_p2p_resolve_interface |
| `dme_client/src/DmeToken.c` (new) | 1: TokenNotifyEvent |

DmeToken.o is now in the Makefile's Medius object list.

Rodata slots in `config/decompiled_functions.yaml`:

- BillingLoginCallback: `.rodata` (its 15 printf strings, 0x001981E8-0x0019836A) and `.rodata.1`
  (the 11-entry jump table, 0x00198370-0x0019839C). A function with both strings and a switch
  gets two sections.
- BillingLogoutCallback (0x001983A0-0x001983BE) and MediusAccountLoginInternal
  (0x00198478-0x0019849C): one string each. Slot ends must fall on a split data line (2 bytes),
  so an odd string end is rounded up to include its padding byte.

Global named: mediusBillingLoginRequest (0x001B7878, a `MediusAccountLoginRequest`, 0x66 bytes),
the login counterpart of mediusBillingLogoutRequest.

Types and prototypes:

- rt_udp: `RT_UDP_ICONNECTION` names ConnectTime (0x34), LastSendTime (0x3C), RecvSeqA/B (0x66,
  0x68); `RT_UDP_INTERFACE` is the 0x94-byte function table rt_udp_resolve_interface fills.
  `rt_udp_setup_packet_sub_header` is `void` (it has no return; declaring it `RT_RESULT` costs
  rt_udp_disconnect 4 bytes). `rt_list_buf_get_pool_used` returns `short`, which keeps
  rt_udp_get_pool_used from tail-calling it.
- rt_p2p: `RT_P2P` names nCurrentOverlay (0x18C), pSendList (0x194), nSendBufSize/nRecvBufSize
  (0x1D0/0x1D4), DefaultOverlayType (0x1DC), bTimebaseSynced (0x1E8) and pErrorCallback (0x1F0).
  `RT_P2P_INTERFACE` slot 0x84 is token_event_notify, filled with the still-unnamed
  `FUN_01ebc970`.
- MediusClient: `NetConnectInParams` names ConnectCallback (0xA4); MediusCreateMessageID returns
  `int`; MediusDisconnectCB takes `NetTypeConnectCallbackData *`; the resolve callback takes a
  `void *`.
- StreamMedia: `NetTypeStreamMediaInfo` names pfCallback/pCallbackData (0x48/0x4C), aPeers (0x90),
  pCodec (0x9C), pJpeg[4] and aVSeq (0xB0); the callback returns `int`. NetStreamMediaDestroyInfo
  returns `int`. The module now includes `sequence.h`.
- Every prototype of a function the module defines now matches its definition
  (`build/medius-work/b32_fixproto.py`).

Near misses (best tries in `build/medius-work/claude/`):

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| rt_p2p_process_join_overlay | ~1 | `p4_body.c` | retail copies the element pointer (`move t0,v0`) |
| MediusCheckRequestQueue | 1 | `b32m_MediusClient_s4.c` | `bne` vs `bnel` on the unknown-type branch |
| rt_p2p_quit_overlay | 2 | `near_rt_p2p_quit_overlay.c` | result register |
| MediusAccountLogin | 3 | `b32m_MediusClient_al.c` | `movz` and tail scheduling in the billing branch |
| rt_udp_pre_accept | 4 | `near_rt_udp_pre_accept.c` | load order |
| MediusResolveAddrCallback | 4 | `b32m_MediusClient_s2.c` | retail does not tail-call MediusSetProcessingState |
| rt_p2p_update_grid | 9 | `near_rt_p2p_update_grid.c` | |
| MediusAccountLogout | 9 | `b32m_MediusClient_al.c` | scheduling around the printfs and struct copy |
| NetStreamMediaGetChannelOwners | 13 | `b32m_StreamMedia_s2.c` | null-owners exit (`b` + `ld s0`) |
| rt_udp_send_unconnected | 14 | `near_rt_udp_send_unconnected.c` | |
| NetStreamMediaEnableOnConnection | 28 | `b32m_StreamMedia_e1.c` | NetGetNatService tail |
| NetStreamMediaSendMyIndexInfo | 44 | `b32m_StreamMedia_m1.c` | send list count/total kept in memory |
| NetStreamMediaSendAddressInfo | 46 | `b32m_StreamMedia_a2.c` | s0/s1 swapped |
| rt_p2p_process_timebase_data | 58 | `near_rt_p2p_process_timebase_data.c` | |
| rt_p2p_isend_list | 68 | `near_rt_p2p_isend_list.c` | |
| StreamMediaResolveInterface | 83 | `b32m_StreamMedia_ri.c` | store scheduling |
| rt_p2p_handle_connect_event | - | `near_rt_p2p_handle_connect_event.c` | registers only |
| rt_udp_send_version_exchange | - | `near_rt_udp_send_version_exchange.c` | frame 0x1CC vs 0x1EC |

Not attempted yet: DmeGameFind (7), TokenEvent, TokenHostEvent, and the larger rt_p2p, rt_udp
and StreamMedia functions (see `build/medius-work/b32_net.txt` and `b32_client.txt`).

## Medius batch 31 (2026-12-03)

**918 Medius functions now compile to exact retail bytes** (897 after batch 30). The Medius load
segment at 0x01E9A000 has 0 differing bytes of 647,072.

| Module | Added |
| --- | --- |
| `dme_client/src/DmeLocal.c` | 12: NetFragSendCB, NetIUpdate, SendMyClientStatus, RemoteClientEvent, NetIConnect, MapMsgClientFailureReason, NetMapRtError, NetIEnableUDP, NetSendMessageByUDP, NetIClose, p2p_connect_cb, p2p_peer_update_cb |
| `dme_object/src/DmeObjectLocal.c` | 4: NetGetStreamChannel, NetFreeRemoteObject, SendClientNetObjectUpdates, NetCompleteJoin |
| `dme_object/src/DmeObject.c` | 2: NetObjectField, NetCreateObject |
| `dme_object/src/DmeObjectMessage.c` | 2: GrantOwnershipPacketHandler, AcceptClientPacketHandler |
| `dme_client/src/DmeMessage.c` | 1: ServerResponsePacketHandler |

MapMsgClientFailureReason's jump table (0x00195E40, 10 entries) has its own rodata slot in
`config/decompiled_functions.yaml`.

Types:

- DmeObjectLocal: `MediusObjectLocals.ConnInfo` is a `NetConnInfo *` (MyClientIndex 0x404,
  SessionMasterClientIndex 0x408, MaxClients 0x460, the ownership callback and its data at
  0x478/0x47C); the raw `+0x404`/`+0x408` reads use those fields. Also named: bJoined (0x128),
  the join and session-master callbacks (0x140/0x144, 0x150/0x154), DataStreamCallbacks2
  (0x178). `NetTypeObjectInfo` has FullUpdateInterval (0x38) and LastFullUpdate (0x3C).
- DmeObjectLocal and DmeObjectMessage share one `NetTypeDataStream`: bHasBuffer (0x2), Type
  (0x3), BufferComplete (0x4), OwnerClientIndex (0xC), pBuffer (0x10), Field14/Field18.
- DmeLocal: `medius_UDPInterface` gains pfSendTo (0x4C), pfEnable (0x6C) and pfDisable (0x70);
  `DmeGlobals` names HostIP (0x4), HostPort (0xC) and the UDP channel at 0x14;
  `NetTypePingIP` names Arg, TS and Latency; `NetFragSendData.TransportFlags` is signed (`lb`).
  `STREAM_MEDIA_INTERFACE` and `medius_ObjectInterface` gained the function pointers the new
  functions call, named by offset.

Source shapes:

- Prototypes matter: `MyClientConnectsPeerToPeer` called without one gives `lui v1` instead of
  `lui v0` in p2p_connect_cb. DmeLocal now declares every function its compiled code calls.
- A call through a function pointer whose result is ignored allocates like retail only when the
  pointer returns `int`, not `void`.
- `(x & 1) != 0` folds to `and`; retail's `andi` + `sltu` comes from `if (x & 1) b = 1; else b = 0;`.
- NetMapRtError: an unsigned `switch`; the `0xCB21`/`0xCB22` case group puts the root at 0xC35C.

Not integrated:

- NetIGetDataStream and MyClientJoins match only without sibling calls (retail keeps `jal` +
  `jr`). DmeObjectLocal cannot take `-fno-optimize-sibling-calls`, because NetISendFieldUpdates
  tail-calls. NetIGetDataStream matches when declared to return `long` (a 64-bit return blocks
  the sibcall), but that would change its matched callers (`build/medius-work/claude/b31s_B.c`).
- NetIObjectField uses `mtlo1`/`madd1`/`mflo1` (pipeline 1), which this compiler does not emit.

Near misses (best tries in `build/medius-work/claude/`):

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| NetGetDataStreamPacket | 1 | `b31o_l10b.c` | `blezl` vs `blez` |
| NetIFreeAllObjects | 1 | `b31o_f2.c` | `beqz` vs `beqzl` |
| NetProcessEchoRequests | 2 | `b31c_s16.c` | `li v1,2` vs `li v0,2` |
| ArbitrateJoinPacketHandler | 2 | `b31o_m1.c` | `lw`/`lbu` order |
| DataStreamEndPacketHandler | 4 | `b31o_m5.c` | branch-likely vs `bne` with `li v0,1` in the slot |
| NetFindNextSessionMaster | 4 | `b31o_l8.c` | |
| GetFreeNetObjectBlock | 6 | `b31o_m3.c` | registers for the client and `start` |
| NetSendMessageByTCP | 8 | `b31c_s15.c` | order in the 0x100-target branch |
| NetCheckForPingTimeouts | 9 | `b31c_s3.c` | register for the table `lui` |
| NetGetClientPingInfo | 13 | `b31c_s2.c` | block layout |
| SendCloseDataStream | 15 | `b31o_l6.c` | stack slot order (0x70/0x74) |
| MyClientConnectsPeerToPeer | 15 | `b31c_s22.c` | scheduling in the connect block |
| NetIDisconnect | 16 | `b31c_s21.c` | registers around the p2p disconnect call |
| RequestServersPacketHandler | 18 | `b31c_s10.c` | registers for gDmeGlobals and HostPort |
| NetInitialize | 21 | `b31c_d1.c` | stores to mediusNetOpen/mediusNetOpenCount |
| GlobalFieldErrorExceedsThreshold | 24 | `b31o_l2.c` | s-register numbering |
| AddToObjectUpdateList | 24 | `b31o_b1.c` | |
| PingPacketHandler | 39 | `b31c_s20.c` | early-return layout |
| NetISendMyClientUpdate | 41 | `b31o_c1.c` | s0/s1 swapped |
| NetISendTo | 43 | `b31c_s8.c` | |
| NetIsPeerToPeerHost | 48 | `b31c_s3.c` | |
| NetIReleaseObjectPrivateOwnership | ~58 | `b31o_l7.c` | retail hoists `li v0,8` to the top |
| NetIResolveAddr | 82 | `b31c_s19.c` | s-register assignment |

Not attempted yet: the larger DmeLocal connect/host/update functions, DmeGameFind (7), DmeToken
events, and most of the bigger DmeObjectLocal/DmeObjectMessage functions (see
`build/medius-work/b31_dme_client.txt` and `b31_dme_object.txt`).

## Medius batch 30 (2026-12-03)

**897 Medius functions now compile to exact retail bytes** (850 after batch 29). The Medius load
segment at 0x01E9A000 has 0 differing bytes of 647,072.

| Module | Added |
| --- | --- |
| `dme_object/src/ClientMgr.c` (new) | 7: NetInitializeClients, NetIGetClient, NetIGetClientStatus, NetCreateClient, NetFreeClients, NetFreeAllClients, NetFreeClientPointers |
| `dme_object/src/DmeObjectRegister.c` (new) | 2: NetIRegisterRemoteObjectCallback, NetIRegisterDataStream |
| `rt_upnp/src/rt_upnp.c` (new) | 9: rt_upnp_create, rt_upnp_destroy, rt_upnp_resolve_external_address, rt_upnp_get_external_address, rt_upnp_disable_natservice_heartbeat, rt_upnp_uber_resolve, rt_upnp_update, upnp_iresolve_cb, process_heartbeat_timeslice |
| `dme_client/src/DmeGameFind.c` (new) | 1: SendLANFindResultsOnExchange |
| `MediusClientLibrary/src/MediusClient.c` | 5: MediusLocalConnectCallback, MediusInitializeBare, MediusGetPolicy, MediusSetDefaultConnectInParams, vLocalSetLobbyWorldFilter |
| `rt_udp/src/rt_p2p.c` | 5: rt_p2p_send_peer_updates, rt_p2p_get_peer_by_address, rt_udp_event_cb, rt_p2p_set_overlay_type, rt_p2p_disconnect |
| `rt_udp/src/rt_udp.c` | 5: rt_udp_get_buffer_stats, rt_udp_resolve_address, rt_udp_setup_packet_sub_header, rt_udp_process_disconnect, rt_udp_create_shared_channel_data |
| `StreamMedia/src/StreamMedia.c` | 5: NetIStreamMediaQuitChannel, NetIStreamMediaGetClientInfo, NetIStreamMediaGetCurrentChannelState, NetIStreamMediaSetIgnoreState, StreamMediaHostInfoPacketHandler |
| `dme_object/src/DmeObjectLocal.c` | 2: NetClientJoins, NetIAddToDataStream |
| `dme_client/src/DmeLocal.c` | 2: NetISendMessage, NetDisablePingIPs |
| `dme_object/src/DmeObjectMessage.c` | 1: FindFreeDataStreamBlock |
| `dme_client/src/DmeMessage.c` | 1: ClientConnectsPacketHandler |
| `dme_client/src/Dme.c` | 1: NetClose |
| `rt_udp/src/rt_udp_mgr.c` | 1: rt_udp_mgr_destroy |

Globals named (in `config/symbols_core.text.txt` and `DOCS/symbols/MEDIUS_GLOBALS.csv`):
mediusNetOpen (0x00167F00), mediusNetOpenCount (0x00167F04), mediusLANFindCallback (0x00167F1C),
mediusLANFindReplyValue (0x00167F20), mediusPingEchoActive (0x00167F6C), mediusPingIPs
(0x001AFDA8), mediusClientTable (0x001B6A50), mediusBillingLoginValue (0x00169D54).

Types:

- `gObjectInterfacePtr` is a `MediusObjectLocals *` in DmeObjectLocal and DmeObjectMessage.
  Named: MaxFields (0xFC), MaxObjects (0x100), MaxDataStreams (0x10C), UpdateList (0x12C),
  ConnInfo (0x138), the client-join callback and its data (0x148, 0x14C), the creation, update
  and deletion callbacks (0x158-0x160) and Objects (0x17C). `NetTypeObjectInfo` has
  pClientUpdate at 0x40.
- rt_udp.c: `RT_UDP_ICONNECTION` names RttVar, Rto, SendSeq and ConnectionId (0x5E);
  `rt_udp_send_reset` takes the channel and the connection (`RT_UDP3_CONN` is gone).
- rt_p2p.c: `RT_OVERLAY_INFO` has `pNeighbors[3]` at 0x4.
- MediusClient.c: `MyFilterMaskInfo` is a `MediusFilterMaskState`; `MEDIUS_FUNCTION_POINTER`
  is a struct view of `gMediusFunctionPointers`.

Source shapes:

- rt_udp_event_cb: `case 4` (closed) is written before `case 3` (reset). The jump table
  (0x00197330, 6 entries) has its own rodata slot in `config/decompiled_functions.yaml`.
- NetISendMessage: an `if/else` assignment, not `|=`.

Open declaration mismatches: rt_udp.c declares `rt_upnp_get_external_address` with one
argument (retail takes three) and `rt_upnp_destroy` with `void *`; DmeLocal types
`rt_p2p_disconnect` (void) as `int (*)()`.

Near misses (best tries in `build/medius-work/claude/`):

| Function | Words |
| --- | --- |
| NetStreamMediaUpdate | 1 |
| NetFreeClient | 2 |
| NetIRegisterObjectStart | 5 |
| NetIRegisterObjectFilter | 5 |
| ClientUpdatePacketHandler | 5 |
| StreamMediaSendHostQuery | 6 |
| udp_resolve_cb | 7 |
| MediusDisconnect | 7 |
| ReleaseOwnershipPacketHandler | 8 |
| rt_p2p_process_quit_overlay | 20 |
| LocalObjectName2Index | 22 |
| MediusUpdateUniverseInformation | 26 |
| generate_grid_fill_empties | 27 |
| process_game_session_key | 27 |
| send_token_msg | 29 |
| send_token_list_msg | 35 |
| rt_udp_send_broadcasts | 53 |
| rt_udp_calculate_rto | 53 |

## Medius batch 29 (2026-12-03)

**850 Medius functions now compile to exact retail bytes** (848 after batch 28).

| Module | Added |
| --- | --- |
| `rt_udp/src/rt_p2p.c` | 2: rt_p2p_set_peer_update_bit, rt_p2p_quit_all_overlays |

- rt_p2p_set_peer_update_bit: one `if (!(m & mask[idx])) { ... }` with a shared `return 0`,
  the bit in a local `m` and the word index in a local `idx = (bit >> 5) + 1`. `m & mask[idx]`
  (in that order) keeps the test in v0; an early `if (...) return 0;` gives a `beqzl`.
- rt_p2p_quit_all_overlays: nested null checks (`if (p != 0) { if (p->OverlayInfo != 0) {
  ... } return 0; } return 2;`), `status` declared before `idx`, one combined
  `idx >= p->MaxPeers || idx == 0xFFFE` test and a loop that enters at its test (`goto`).

Still open in rt_p2p:

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| rt_p2p_determine_new_host | 2 | `p28_d4.c` | retail loads 0xFFFE (minId) before 0xFFFF (best). Declaring or assigning minId first puts the right order but swaps minId and the MaxPeers copy (a3/t0, 5 words); all 120 declaration orders, derived constants (`best = minId + 1`) and other types tried |
| rt_p2p_process_join_response | 13 | `nm1_j.c` | `me` in a2, `pPeers` in a1, slot pointer in t1 and the `peerIndex*80` offset in t2; locals, casts and `asm` register pins (worse) tried |
| rt_p2p_get_peer_address | 37 | `nm2_qe_c.c` | retail moves type to t1 and pIP/pPort into a2/a3 at entry, so the call needs no moves; also `addu v0,v0,v1` operand order |

## Medius batch 28 (2026-12-03)

**848 Medius functions now compile to exact retail bytes** (816 after batch 27). The Medius load
segment at 0x01E9A000 has 0 differing bytes of 647,072.

| Module | Added |
| --- | --- |
| `rt_udp/src/rt_p2p.c` | 21: rt_p2p_host, rt_p2p_update, rt_p2p_receive_broadcasts, rt_udp_data_cb, rt_p2p_handle_connected_event, rt_p2p_find_free_peer_index, rt_p2p_process_coordinate_data, rt_p2p_process_connect_complete, rt_p2p_process_connection_detached, rt_p2p_process_ignore_update, rt_p2p_send_local_broadcast_tests, rt_p2p_send_my_broadcast_flag, rt_p2p_send_connection_detached_to_host, rt_p2p_send_broadcast_disconnect, rt_p2p_notify_peers_disconnect_forwarding, rt_p2p_notify_peers_disconnect, rt_p2p_find_backlog_connection, rt_p2p_timeout_backlog_connection, rt_p2p_timebase_query, rt_p2p_set_host_invactivity_timeout_session, rt_p2p_reset_peer_info |
| `rt_udp/src/rt_udp.c` | 5: rt_udp_get_address, rt_udp_remove_non_delivery_critical_packets, rt_udp_set_packet_seed, rt_udp_get_packet_seed, rt_udp_append_data_to_packet |
| `dme_object/src/DmeObjectLocal.c` | 4: NetIDataStreamBytesFree, NetFreeAllDataStreams, NetFreeLocalObject, NetGetMyPersistantObjectCount |
| `StreamMedia/src/StreamMedia.c` | 2: NetIStreamMediaJoinChannel, NetStreamMediaRemoteClientConnects |

**One view each of the P2P object and its peer.** rt_p2p.c had three partial views of the
P2P object (`RT_IP2P`, `RT_P2P3`, `RT_P2P3_BACKLOG`) and three of the 0x50 peer record
(`RT_PEER_INFO`, `RT_P2P3_PEER`, `RT_OVERLAY_PEER`). They are merged into `RT_P2P` and
`RT_P2P_PEER`; the offsets agreed everywhere and the existing functions still match.

- `RT_P2P`: `Backlog[32]` at 0x4 (`RT_P2P_BACKLOG_ENTRY`: pConnection, StartTime[2]), so
  `rt_p2p_save_backlog_connection` takes the P2P object itself. Also named: nConnected (0x19E),
  nPendingCoordinate (0x1A0), nLocalBroadcastTests (0x1A8), LocalBroadcastTime (0x1AC),
  bReceiveBroadcasts (0x1B8), bLocalBroadcastTest (0x1BC), bCoordinated (0x1C4),
  nSessionConnId (0x1E0), the connect and coordinate callbacks (0x1FC, 0x214) and pUserData
  (0x218, shared by the callbacks).
- `RT_P2P_PEER`: bConnectComplete (0x1C), bCoordinateDone (0x20), Address (0x28), Port (0x30),
  bIgnore (0x48), pMask (0x4C: a word count, then one bit per peer).
- `RT_OVERLAY_INFO` (0x18): pPeers, nPeers (0x10), Type (0x14).
- `rt_p2p_isend(p, peer, unsigned short flags, RT_VEC *vec)`: the third argument is the send
  flags (0xF000), the fourth a message vector (`RT_VEC`: 8 {pData, nLength} entries, then
  nTotal, nCount). `rt_p2p_get_my_peer_status` takes an `RT_PEER_INDEX *`.

rt_udp.c's `RT_LIST_BUF` now uses rt_list_buf.h's names (nBufSize, nBufUsed, pBuf, pHead).
DmeObjectLocal's `NetTypeDataStream` has its `RT_CIRC_BUF` at 0x2C, and
`NetTypeStreamMediaInfo` names RecordNoDataTimeout, bOwnAudioBuffer and LastSendTime.

Source shapes:

- Message vectors are filled as `vec.nCount = 0; vec.nTotal = 0; vec.e[vec.nCount] = ...;
  vec.nTotal += n; vec.nCount++;`.
- A 2-byte message must be a struct (`RT_P2P_MSG2`), not a bare `RT_U2BYTE`, or the stack
  slots swap. The 12-byte ignore message is a byte-array union.
- rt_p2p_update: `result = ready; if (result != 0)` for the query-ready test.
- rt_p2p_host: the gCryptInterfacePtr slots return `int`.

Near misses (best tries in `build/medius-work/claude/`):

| Function | Words | Best | Blocker |
| --- | --- | --- | --- |
| rt_p2p_determine_new_host | 2 | `p28_d4.c` | order of the first two `li` (0xFFFE before 0xFFFF) |
| rt_p2p_process_join_response | 13 | `p28_j6.c` | register numbering, `addu a3,v0,a3` operand order |
| rt_p2p_set_peer_update_bit | 20 | `p28_pb2.c` | retail keeps `((bit>>5)+1)*4` unfolded and the bit test in v0 |
| rt_p2p_get_peer_address | 38 | `p28_g2.c` | retail copies the arguments at entry |
| rt_p2p_quit_all_overlays | 46 | `p28_f.c` | loop enters at the test, no strength reduction; `p28_qa.c` (a `goto` loop) not probed |

rt_udp_buffer_ack, NetStreamMediaGetChannelOwners, AddToObjectUpdateList and the other
`u28_*` tries did not match; their files are in `build/medius-work/claude/`.

Tooling: `build/medius-work/b28_merge.py` brings a candidate's typedefs and externs into a
module (lists the types both define differently), and `b28_promote.py` promotes a list of
matched functions with `add_one.py`, taking each address and size from the retail `.s`.

## Medius batch 27 (2026-11-24)

**816 Medius functions now compile to exact retail bytes** (801 after batch 26).

| Module | Added |
| --- | --- |
| `dme_client/src/DmeLocal.c` | 14: NetIGetMyIntIP, NetIGetMyExtIP, NetIGetMyNetAddress, IncomingMessageFunc, MsgClientDisconnectCallback, NetSetDefaultConnectParams, NetCleanupConnInfo, NetCreateConnInfo, NetCreateClientInfo, NetProcessP2PDisconnect, p2p_disconnect_cb, p2p_host_change_cb, p2p_incoming_data_cb, udp_unconnected_data_cb |
| `dme_client/src/Dme.c` | 1: NetSetDefaultStreamMediaParams |

The static at 0x001AF8F8 is the prototype `NetIAddressList` (two 0x10 `NetIAddress` entries:
external, then internal). It is named `mediusMyAddressList` in `symbols_core.text.txt` and
`MEDIUS_GLOBALS.csv`.

DmeLocal now declares the whole prototype `NetTypeConnectionInfo` (0x4AC), plus
`NetTypeConnectCallbackData`, `NetConnectInParams`, `NetConnectionInfo`, `NetAddress`,
`NetPeerToPeerHostChangeData` and the `NetConnectStatus`, `NetConnectionType` and
`NetAddressType` enums. `gP2PInterfacePtr` is typed as the prototype `P2P_INTERFACE` (0x8C)
instead of a byte pointer. The existing callers through it still match.
`gStreamMediaInterfacePtr` uses the two `STREAM_MEDIA_INTERFACE` slots that
`p2p_host_change_cb` calls.

**`ConnectStatus` must be the enum.** `MsgClientDisconnectCallback` and `p2p_disconnect_cb`
store `ConnectStatusNeedDisconnect` into both the stack callback data and the connection.
With plain `int` fields gcc keeps the two stores in the wrong order whatever the source order.
With the prototype `NetConnectStatus` type they match, writing the connection before the
callback data.

`NetSetDefaultConnectParams` stores `SendBufferSize` before `RecvBufferSize`, like
`NetSetDefaultHostPeerToPeerParams`. `NetSetDefaultStreamMediaParams` needed the prototype
`NetStreamMediaParams` with the nested `NetAudioDataCharacteristics` and the
`NetStreamMediaGridType` enum, with `bDefaultSet` set last. A hill-climb over store orders
(`build/medius-work/claude/permclimb.py`) narrowed it from 10 words to 2. The final
`bDefaultSet`/`NumChannels` swap was found by hand.

Still open in DmeLocal:

- `NetGetClientPingInfo` (13 to 15): retail computes the slot address before the range check.
- `NetCheckForPingTimeouts`: walks a 127-entry `NetTypePingInfo` table that the split labels
  `sdkMRpcPool + 0x18`. It needs that table named first.
- `MapMsgClientFailureReason`: a jump table in `.rodata`.

## Medius batch 26 (2026-11-24)

**801 Medius functions now compile to exact retail bytes** (799 after batch 25).

| Module | Added |
| --- | --- |
| `dme_client/src/DmeLocal.c` | 2: NetISetSendAggregationInterval, NetIGetAverageDelayToClient |

DmeLocal declares the prototype `NetTypeClientPingInfo` (0x1A0); `NetGetClientPingInfo` returns it.
`NetIGetAverageDelayToClient` copies `PingHistory` through the struct member (a bare
`unsigned int *` swaps the `addu` operands), bubble-sorts with `Pings[j] > Pings[j + 1]` and
returns the median sample.

Skipped: `NetIGetMyExtIP` reads an unnamed DmeLocal static at 0x001AF8F8 (split as
`D_001AF2C0 + 0x638`; named in batch 27).

## Medius batch 25 (2026-11-24)

**799 Medius functions now compile to exact retail bytes** (792 after batch 24).

| Module | Added |
| --- | --- |
| `dme_client/src/DmeLocal.c` | 3: NetDestroyConnInfo, NetISetMyClientReceiveBroadcast, NetSetDefaultHostPeerToPeerParams |
| `MediusClientLibrary/src/MediusClient.c` | 4: MediusUpdate, MediusUpdateBare, MediusSetDefaultDisconnectParams, MediusCloseBare |

DmeLocal's `NetTypeConnectionInfo` now has the prototype fields `ConnectionType` (0x468),
`nDmeConnectionID` (0x46C), `nMsgConnectionID` (0x470) and `pP2P` (0x474). DmeLocal declares the
prototype `NetHostPeerToPeerInParams` (0xC0) and `NetTokenParams`; MediusClient declares
`MediusDisconnectParams`, and `MediusRequests.h` gains `MediusErrorGeneral` (-10).

`MediusCheckRequestQueue` returns `int`: `MediusUpdate` tests it, and `MediusUpdateBare` matches as
an `int` function that calls it last with no `return` (retail does not tail-call it).

Not attempted or left: `MediusDisconnectCB` and `MediusCreateMessageID` (argument structs and the
globals at 0x00169D44/0x00169D4C/0x00169D58 are unidentified), `MediusResolveAddrCallback` (its
payload is `NetResolveAddrOutParams` followed by a `NetAddressList`, with no prototype type),
`BillingLogoutCallback` (needs its `printf` string placed in a rodata slot) and `NetFragSendCB`.

## Medius batch 24 (2026-11-24)

**792 Medius functions now compile to exact retail bytes** (778 after batch 23).

| Module | Added |
| --- | --- |
| `rt_comm/src/ps2/scei/rt_comm_platform.c` | 14: send, send_to, vsend, vsend_to, send_echo, receive, receive_from, receive_echo, get_avail_bytes_to_read, get_host_by_name, get_remote_ip, is_connected, get_local_ip_from_stack, get_broadcast_ip_from_stack |

rt_comm_platform.c now has 29 compiled functions; `startup`, `get_dns_servers`,
`wait_for_interface_startup`, `resolve_interface` and `create` remain.

`get_remote_ip` reads Sony libinet's `sceInetInfo` (0x4C, `remote_adr` at 0x24) through
`sceBInetControl` code 1; the struct is declared in the module. `RT_COMM_CHANNEL_CLOSED` (50006) is
returned for libnetb's closed-connection flag (bit 2) and the -510..-508 error range.

Source-shape findings:

- Read a by-value `RT_LINKADDRESS`'s word into a local at the top
  (`RT_IP ip = TargetIP.Addr[0];`) so retail loads it straight into the argument register
  (`send_echo`, `send_to`, `vsend_to`).
- Clamp a receive size in place (`if (nBufferSize > 0x1000) nBufferSize = 0x1000;`) with an
  unsigned size; a ternary in the call schedules the constant differently.

Pinned: `rt_comm_platform_get_dns_servers` (1 word, `blez` vs `blezl` on the loop guard) and
`rt_comm_platform_startup` (2 words, temporary register for `&mediusCommInetClient`); candidates
in `build/medius-work/claude/cp6.c`.

## Re-probed near misses (2026-11-24)

Every saved candidate in `build/medius-work` was re-run with the corrected (`-g`) probe. Best
remaining results, in differing words (candidate file in brackets):

| Words | Function | Remaining difference |
| --- | --- | --- |
| 0 | MyClientJoins, NetIGetDataStream (`tc_objl.c`) | match only with `short` callees; blocked, see batch 23 |
| 1 | AddSequence (`aseq2.c`) | `addu a0,s0,a0` vs `addu a0,a0,s0` for the memcpy destination; `&...data[0]` and a block pointer do not change it |
| 1 | NetIFreeAllObjects (`ol_d.c`) | retail `beqz` where we emit `beqzl` on the object test; `!= 0`, `while`, `continue` tried |
| 1 | libnetb_mem_alloc, libnetb_mem_align_alloc (`pfv2.c`) | retail has `move a1,a1` in the `jal` delay slot; `unsigned long`/`long`/`long long` sizes on either side are worse |
| 1 | rt_time_platform_get_date_time (`gd3.c`) | `bnez` vs `bnezl` on `!rtTimePlatformDateValid` |
| 2 | MediusGetUniverseInformation (`mc2_uv_a.c`), rt_comm_get_host_by_name_nb (`claude/g2.c`) | store order; one temporary register |
| 3 | MediusSessionBegin (`mc2_sb1.c`) | struct-copy load order |
| 5 to 9 | rt_token_create_table (`tk5.c`), rt_udp_get_pool_used, MemcpyD/MemcpyS (`ln_a.c`), rt_p2p_process_overlay_type, NetGetClientPingInfo (`dl2_r3.c`), StreamMediaClientInfoPacketHandler (`sx2_b.c`) | |

`rt_msg_client` helpers (`mc_a.c`) are 2 to 15 words off. The full list is reproducible with
`build/medius-work/claude/sweep2.sh`.

## Medius batch 23 (2026-11-24)

**778 Medius functions now compile to exact retail bytes** (769 after batch 22).

| Module | Added |
| --- | --- |
| `rt_comm/src/rt_comm.c` | 3: check_for_query_response, linkaddress_isequal, metric_update_single |
| `rt_udp/src/rt_p2p.c` | 3: handle_closed_event, handle_reset_event, handle_error_event |
| `rt_udp/src/rt_udp.c` | 1: receive_messages |
| `rt_util/rt_list_buf.c` | 1: pool_free |
| `StreamMedia/src/StreamMedia.c` | 1: NetStreamMediaGetMyPeerIndex |

**The "legacy assembler" was a probe bug.** The functions pinned in batches 20 to 22 for
assembler `nop`s and unfilled delay slots match as written once the probe assembles with
`-g` like the Makefile. No Makefile change is needed. A sweep of every saved candidate in
`build/medius-work` with the corrected probe found five matches: the three rt_comm functions
above, `pool_free` (`pfD.c`) and `rt_udp_receive_messages` (`up3_h.c`).

**Tail calls through a `short` callee.** Retail calls without a tail call where the wrapper
returns another function's result. Declaring the callee to return `short` stops gcc 2.96
making the sibling call without adding an extension. This is applied, with a comment on each
declaration, for `rt_p2p_generic_disconnect` (the three event handlers) and `NetMapRtError`
(`NetStreamMediaGetMyPeerIndex`). Their real return types are `RT_RESULT`/`int`; nothing else in
those modules uses the result, and both modules still match completely.

Not applied: `MyClientJoins` returns `ReserveNetObjectsAndDataStreamsForClient`, which is
defined `void` in the same file, and `NetIGetDataStream` would need `NetGetStreamChannel`
declared `short` although compiled code there uses it as a pointer.

`rt_udp_buffer_ack` and `rt_comm_skip_query_section` are still open: they differ in code
shape, not in assembler padding.

## Medius batch 22 (2026-11-23)

**769 Medius functions now compile to exact retail bytes** (768 after batch 21).

| Module | Added |
| --- | --- |
| `rt_udp/src/rt_p2p.c` | 1: unpack_type |

Pinned:

- `rt_p2p_process_overlay_type` (7 words): retail loads `OverlayInfo` after copying the
  8-byte `RT_P2P_OVERLAY_TYPE` message to the stack; every variant hoists the load
  (struct copy, pointer cast, local `pInfo`).
- `rt_udp_buffer_ack`: assembler-inserted `nop`s in its search loop, like
  `rt_comm_metric_update_single` (batch 20).
- `rt_udp_get_packet_seed`/`rt_udp_set_packet_seed`: select a header pointer with
  `movn` between `p + 0x18` and a constant 0x10; the header type is not identified.

## Medius batch 21 (2026-11-23)

**768 Medius functions now compile to exact retail bytes** (762 after batch 20).

| Module | Added |
| --- | --- |
| `rt_comm/src/rt_comm.c` | 3: generate_lookup_query, process_response_header, process_rr |
| `rt_udp/src/rt_udp.c` | 3: ack_list_flush, find_free_connection, process_heartbeat |

New globals complete rt_comm's bss: `mediusCommLookupRecvBuffer` (0x001B1EC0, 512 bytes),
`mediusCommLookupResponse` (0x001B20C0, `RT_COMM_LOOKUP_RESPONSE`, ending at
`mediusCommMetrics`) and `mediusCommLookupQueryId` (0x00167F90, data u2byte).

`rt_comm_receive_from`'s parameters are `(CID, pSourceAddr, pSourcePort, pBuffer,
nBufferSize, pnBytesRead)`; batch 20 had the names in the wrong order (same bytes). Its null
check is on `pBuffer`.

`RT_UDP_ICHANNEL` now follows the prototype from 0x00 to 0x70 (`iChannel`, `Security`,
`iConnection`, `pConnList`, `igd`, `BufferPool`, `UnconnectedRecvBuf`, `BroadcastSendBuf`,
`LastBroadcastTime`, `pScratchBuf`, `pRecvBuf`, `nConnections`, buffer sizes).
`RT_UDP_ICONNECTION` gains `nKeyIndex` (0x74), `pAckList` (0x84, `RT_UDP_ACK_LIST`) and
`UserData` (0x88). The duplicate `RT_UDP3_LINKADDRESS` view was merged into
`RT_LINKADDRESS`. All 70 rt_udp functions still probe exact.

Source-shape findings:

- `generate_lookup_query`: the name loop is a `do { } while (i < 256)` (a `for` adds a
  jump to the test), and the label length is a full-width counter masked when passed.
- `process_rr`: zero the locals in the order `nType, nClass, nDataLen, nLabelLen`.
- `process_heartbeat`: `result = 0` at the top with one `return result`, and `Empty = 0`
  written after the null check (otherwise the store moves into the branch delay slot).

Pinned:

- `rt_comm_check_for_query_response` (33 words, one-word shift): the `LinkAddressIsEqual`
  call has an unfilled delay slot in retail, the same as `rt_comm_linkaddress_isequal`. An
  unprototyped pointer type does not change it. Candidate: `build/medius-work/claude/cl2.c`.
- `rt_udp_remove_non_delivery_critical_packets`: walks 8-byte records with an `int` count
  at +0x44 and clears +0x40/+0x44; the record type is not in the prototype types.

## Medius batch 20 (2026-11-23)

**762 Medius functions now compile to exact retail bytes** (752 after batch 19).

| Module | Added |
| --- | --- |
| `rt_comm/src/rt_comm.c` | 9: create, send, send_to, vsend_to, send_echo, receive, receive_from, receive_echo, resend_lookup_query |
| `rt_udp/src/rt_udp.c` | 1: del_conn_from_list |

rt_comm.c now has 37 compiled functions. Nine real functions stay in assembly, plus three
one-instruction fragments.

The platform interface is now named from 0x00 to 0x30 after the prototype
`COMM_PLATFORM_INTERFACE` (`Create`, `Send`, `SendTo`, `VSend`, `VSendTo`, `SendEcho`,
`Receive`, `ReceiveFrom`, `ReceiveEcho`, `GetAvailBytesToRead`). The send and receive
wrappers matched on the first try once the slots had prototypes. 64-bit `RT_LINKADDRESS`
arguments need a real prototype to be passed in one register.

New global: `mediusCommLookupTimeoutResponse` (0x001B1E38), an `RT_COMM_LOOKUP_RESPONSE`
(0x88). The splitter showed it as `mediusParseResult + 0x10`, but only rt_comm uses it.
`rt_comm_check_for_query_response` also reads `mediusParseResult + 0x98` and `+ 0x298`, which
are probably more rt_comm statics. Name them before decompiling that function.

`rt_udp_del_conn_from_list`: compare as `pConnection == pCurrent->next` and read
`piChannel->pConnList` again in the `else` (7 to 8 words off otherwise).

Pinned:

- `rt_comm_metric_update_single`: same instructions, but retail has assembler hazard
  `nop`s (two after `mtc1`/before each `div.s`, one after each `b`) that our ee-gcc 2.96
  `as` does not emit. Likely needs the legacy assembler profile used for 989snd.
- `rt_comm_skip_query_section` (20): retail has a `nop` before the loop head, probably the
  same assembler issue; best shape is a `result` set inside the `!nLabelLen` branch.
- `rt_udp_get_address`: retail tests `&piChannel->field2C != 0` (`li v0,-0x2C; bne a0,v0`)
  before reading +0x38; the struct at +0x2C is unknown. Batch 21 identifies it as
  `UnconnectedRecvBuf` (+0x38 is its `pHead`).

## Medius batch 19 (2026-11-23)

**752 Medius functions now compile to exact retail bytes** (746 after batch 18).

| Module | Added |
| --- | --- |
| `rt_util/rt_circ_buf.c` | 4: store, get_avail_nowrap, get_start_used_ptr, get_start_avail_ptr |
| `rt_util/rt_parse.c` | 2: reg_parser, get_callback |

**The rt_circ_buf v0-compare pattern is partly solved.** Test the getter's out-value
positively and put the failure return last:

- `store`: `if (avail >= size) { ...; return 0; } return RT_CIRC_BUF_ERROR;`
- Pointer getters: `if (used) { *pointer = &buffer->pBuf[buffer->nStartPos]; } else { return
  RT_CIRC_BUF_ERROR; } return 0;`. The early `if (!used) return ...` form was 8 words off.
- `get_avail_nowrap`: `else if (buffer->nEndPos >= buffer->nStartPos)` with the `nSize` case
  first; `<`/`>` orders leave 6 words.

`rt_parse_get_callback` and `rt_parse_reg_parser` match as straightforward code once
`rtParseMaxTypes`/`rtParseMaxClasses` are declared `unsigned int` and the callback table as
`int (**)()`. The earlier 32 to 58-word drafts were not a v0 problem.

## Medius batch 18 (2026-11-23)

16 more functions compile to exact retail bytes (746 after batch 17's 730).

| Module | Added |
| --- | --- |
| `rt_comm/src/rt_comm.c` | 14: startup, shutdown, update, destroy, get_interface_data, get_local_port, is_connected, is_valid_channel, metric_init, metric_add_data, metric_update, echo_send, echo_update, echo_shutdown |
| `rt_udp/src/rt_udp.c` | 2: get_sequence_id, get_buffer_size |

Types: `mediusCommMetrics` is now the debug-info `RT_COMM_METRIC_DATA` (`StartTime` plus four
`RT_COMM_METRIC` counters). `rt_comm_metric_update` takes no arguments: `metric_add_data`
tail-calls it with a garbage `a0`, and `rt_comm_get_metrics` still matches with the `void`
prototype. The platform interface gained `Destroy` (0x0C) and `IsConnected` (0x48).

Source-shape findings:

- **`&&` chain, then `return 1; return 0;`** gives retail's per-test `move v0,zero` delay
  slots in `rt_comm_is_valid_channel`; separate early returns fold into one `sltiu`.
  Nested `if`s match too. Worth trying on the v0-compare functions.
- A channel type range check is `(RT_U4BYTE)Type < MAX_RT_COMM_CHANNEL_TYPE` (`sltiu`).
- `rt_comm_is_connected`: the call sits inside `if (!CID->bConnected)`, sharing the
  `*pbConnected = CID->bConnected; return 0;` tail.
- `rt_udp_get_sequence_id`: write the two bytes of a local `RT_U2BYTE` in index order
  `[0]`, `[1]`; gcc emits them in reverse, matching retail. A union shifts and ORs instead.
- `rt_udp_get_buffer_size`: a store and `return 0` in each `which` branch, not one shared store.
- **`rt_comm_echo_update` solves a v0-compare case.** Retail loads the `bReceived` out-value
  into `v0`. An early `if (!bReceived) return 0;` puts it in `v1` (8 words off). Testing it
  only as `if (bReceived) { callback }` inside `do { } while (bReceived)` matches; so do
  `if (!bReceived) break;` and `if (bReceived && callback)`. `SeqNum` is initialised before
  `bReceived` (retail stores 0x14 before 0x10). Try this on the rt_circ_buf getters.

New globals. None has a debug-info name; the two structs use the prototype `dltypes.txt` types,
whose sizes match the `memset` lengths in startup/shutdown:

| Name | Address | Type |
| --- | --- | --- |
| `mediusCommStartupCount` | 0x00167F8C | core.data word, startup reference count |
| `mediusCommMetricsResetTime` | 0x001B2180 | `RT_TIME_STAMP`, written only by `rt_comm_metric_init` |
| `mediusCommLookupData` | 0x001B2188 | `RT_COMM_LOOKUP_DATA` (0x224) |
| `mediusCommEchoInfo` | 0x001B23B0 | `RT_COMM_CLIENT_ECHO_INFO` (0xC) |

The platform interface now also names `Startup` (0x00), `Shutdown` (0x04) and `Update` (0x4C).

Not integrated:

- `rt_comm_get_host_by_name_nb` (2 words): right size and layout; only the `lui` temporary
  for `&mediusCommLookupData` is `a0` instead of retail's `v0`. Tried a local pointer,
  `!= 0` tests, a preset result and reordered locals. Candidate: `build/medius-work/claude/g2.c`.
- `rt_comm_linkaddress_isequal` (5 words): retail leaves `ld a1` before `jalr` and a `nop`
  in its delay slot.
- `rt_udp_get_pool_used` (6): retail does not tail-call `rt_list_buf_get_pool_used`.

## Medius batch 17 (2026-10-29)

**730 Medius functions now compile to exact retail bytes** (663 after batch 16).

Medius inventory: 730 of 1,462 INCLUDE_ASM entries replaced (49.93%).

| Module | Added |
| --- | --- |
| `dme_client/src/Dme.c` | 18: lock/call/unlock wrappers, NetJoin/NetLeave, StreamMedia channel calls, NetConnect/NetHostPeerToPeer, send-message builders |
| `StreamMedia/src/codec.c` | 9: DestroyCodec, InitCodec, getters, stub codec |
| `rt_udp/src/rt_p2p.c` | 5 |
| `MediusDList/src/MediusDPlayerList.c` (complete) | 5 |
| `MediusClientLibrary/src/MediusClient.c` | 4: queued-request set/get, MediusSendMessage, MediusGetMySessionKey |
| `rt_udp/src/rt_udp.c` | 4 |
| `rt_udp/src/rt_udp_mgr.c` | 3: create, release/find channel ref |
| `dme_client/src/DmeLocal.c` | 3: NetIGetConnectStatus, NetBitMaskToSendMask, NetGetServerIpAddress |
| `rt_util/rt_time.c` | 3: delay, timestamp_to_msecs, timestamp_to_usecs |
| `MediusDList/src/MediusDMetaType.c` (complete) | 2: create, getThisField |
| `MediusDList/src/MediusDArgList.c` | 2: FindFirstFieldId_, flush |
| `rt_libnet/ee/src/platform.c` | 2: libnetb_mem_free, libnetb_mem_align_free |
| `StreamMedia/src/StreamMedia.c` | 2 |
| `rt_ssl/src/SSLLib.c` | 1: ParseAlertMsg |
| `dme_object/src/DmeObjectMessage.c` | 1: SMMigrateOrderPacketHandler |
| `dme_client/src/DmeMessage.c` | 1: ServerVersionPacketHandler |
| `rt_crypt/src/rt_crypt.c` | 1: KM_DeleteSymmetricKey (`int`, no `return`; `rt_crypt.h` now declares it `int`) |
| `MediusDList/src/MediusDList.c` | 1: print___dupe2 |

Tooling: `build/medius-work/addfuncs.py` + `addmod.sh` rebuild an integrated module's
candidate from its current `.c` file plus a file of new matches, probe the whole module and
re-integrate it. DmeLocal now uses the debug-info `RT_LINKADDRESS` (`unsigned int Addr[2]`)
and has `ServerIP`/`ConnectStatus` in its `NetTypeConnectionInfo`.

Source-shape findings:

- **Separate early returns per pointer check** (`if (!a) return 2; if (!b) return 2;`).
  This solved the "result in v0 across the arithmetic" case of `rt_time_timestamp_to_*`.
- `rt_time_delay` jumps into the middle of its loop: `goto check;` into a `do { } while`.
- A store written in both branches can match where one shared store does not
  (ParseAlertMsg, InitCodec).
- Calls through interface structs (`MediusDMetaType_I.destroy`) appear as `lw` + `jalr`.
  Their return type matters: `void` matched where `int` did not.
- Loop counters typed `unsigned` give retail's `sltiu`.

New globals:

- MediusDPlayerList: `mediusDPlayerListFields`, `mediusDPlayerListMetaType`.
- MediusClient: `mediusQueuedJoinGameRequest`, `mediusQueuedCreateGameOnSelfRequest`.
- rt_udp_mgr: `mediusUdpMgr`.
- codec: `mediusStubCodecHandle`.
- SSLLib: `mediusSSLAssertAlertMsgSize`.

**Not integrated (needs a decision).** NetIGetDataStream, MyClientJoins,
NetStreamMediaGetMyPeerIndex and the three rt_p2p `handle_*_event` functions match only when
the called function is declared to return `short`. Their real return types are pointer, int
and void. The narrower return type stops gcc 2.96 from making the final call a sibling call.
That would be a fake prototype in the module, so they stay assembly.

Not matchable from C: SHA1_platform, md5_platform and RC_platform are hand-written MMI
assembly (`pextlb`/`prevh`/`ppacb`).

Pinned:

- `rt_udp_mgr_get_channel_ref` (registers)
- `ArbitrateJoinPacketHandler`, `DeleteCertificate`
- `rt_p2p_set_peer_update_bit`, `rt_p2p_notify_peers_disconnect_forwarding`
- `rt_udp_receive_messages` (unfilled `jal` delay slot)
- `libnetb_mem_alloc`/`libnetb_mem_align_alloc` (size argument widening)
- rt_circ_buf `get_avail_nowrap` (6), `get_start_used_ptr` (8), `is_wrapped` (16)

## Medius batch 16 (2026-10-29)

**663 Medius functions now compile to exact retail bytes** (643 after batch 15).

Medius inventory: 663 of 1,462 INCLUDE_ASM entries replaced (45.35%).

| Module | Added |
| --- | --- |
| `MediusClientLibrary/src/MediusClient.c` | 12: NAT service address, processing state, client address list, queued request type, connect callback set/get/clear, MUISDisconnectCB |
| `dme_client/src/DmeLocal.c` | 5: RemoteClientDisconnects, NetIGetValidClientCount, NetConvertTransportFlags, udp_event_cb, p2p_broadcast_update_cb |
| `rt_comm/src/ps2/scei/rt_comm_platform.c` | 2: rt_comm_platform_destroy, rt_comm_platform_shutdown |
| `rt_libnet/ee/src/libnet.c` | 1: CallRpc. Its two `scePrintf` strings are placed by one slot, 0x00195858 to 0x001958B9. |

**Keeping `jal` + `jr` before the return.** Some functions end in a call that retail does
not tail-call, while other functions in the same file do. They match when declared `int` and
falling off the end with no `return`. Without a return value, gcc does not make the last
call a sibling call. Ghidra calls these functions `void`:

- `RemoteClientDisconnects`
- `rt_comm_platform_destroy`

Try this on the other pinned tail-call functions (rt_p2p `handle_*_event`, DmeObjectLocal
`NetIGetDataStream`/`MyClientJoins`, `MediusSetQueuedRequest`/`MediusGetQueuedRequest`).

**Mid-word slot ends, revised.** A section that starts mid-word may still hold relocated
words further on (CallRpc's case). The splitter now writes `.align 0` after such a
`.section`, which turns off gas's automatic `.word` alignment for that section, instead of
rewriting words as bytes.

Globals: `mediusCommInetBuffer`, `mediusCommPlatformInterfaceId`, `mediusNatServiceAddress`,
`mediusClientAddrList`, `mediusProcessingState`, `mediusQueuedRequestType`,
`mediusClientConnectCallback` and `mediusClientConnectCallbackArg`. For the two queued
request functions, use `mediusQueuedJoinGameRequest` (0x001B76C0) and
`mediusQueuedCreateGameOnSelfRequest` (0x001B7788).

Pinned:

- rt_comm `rt_isdigit` (gcc folds the two compares)
- DmeLocal `NetGetClientPingInfo` (registers)
- MediusClient `MediusSetQueuedRequest`/`MediusGetQueuedRequest` (6, the 0x12 `memcpy` is a
  `jal` in retail)

## Medius batch 15 (2026-10-29)

**643 Medius functions now compile to exact retail bytes** (503 after batch 14).

Medius inventory: 643 of 1,462 INCLUDE_ASM entries replaced (43.98%).

| Module | Compiled (exact) |
| --- | --- |
| `rt_udp/src/rt_p2p.c` | 19 (getters/setters, overlay and peer queries, send_to, latency info) |
| `rt_udp/src/rt_udp.c` | 22 (version/timeouts, connection list, listen, deny, ack, resolve callback, first sub-header) |
| `rt_libnet/ee/src/libnet.c` | 18 (sceInet* RPC wrappers, handler registration, address waits) |
| `rt_libnet/ee/src/libnetb.c` | 10 (sceBInet* open/send/control, block processing) |
| `dme_object/src/DmeObjectLocal.c` | 15 (object table, callbacks, joins, update list) |
| `rt_comm/src/ps2/scei/rt_comm_platform.c` | 13 (link-address helpers, IP conversion, local/broadcast IP) |
| `dme_client/src/Dme.c` | 11 (default params, time, version, disconnect, errors) |
| `StreamMedia/src/StreamMedia.c` | 10 (enable/disable, host, peer index, response handlers) |
| `rt_ssl/src/SSLLib.c` | 10 (init/cleanup, memory hooks, alert, server hello done/finished, app data) |
| `rt_cert/src/x509.c` | 7 (certificate list, lookup, pub-key length, encrypt) |
| `rt_msg/src/rt_msg_client/rt_msg_client.c` | 3 |
| `dme_object/src/DmeObjectMessage.c` | 2 |

**Mid-word slot ends.** `NetGetClientVersion`'s `"%d.%02d.%04d"` (0x00195B58) ends in the
middle of a word that is followed by 0xCD padding. The slot ends at 0x00195B65 and the
splitter already cuts literal words there. It now also writes every literal `.word` of a
section that starts mid-word as `.byte`. gas aligns `.word` to 4, which would otherwise
move that section. Relocated words in such a section are refused.

**rt_msg_client looks like another compiler.**

- It allocates temporaries from t7/t6/t5 down. 75 Medius files with `$15` are in this
  directory, and at most 2 in any other.
- It keeps copies that 2.96 drops. (Batch 44: it does use branch-likely, 68 times.)
- None of ee-gcc 2.96/3.2.3, 2.9-990721, 2.9-991111 or Sony 2.95.3-136 reproduces it at any
  level tried. (Batch 44: Sony ee-gcc 3.2 does; see there.)
- Only 3 functions match. The other 84 need the right compiler first.

**Tail calls are mixed within files.** Retail sometimes keeps `jal` + `jr` where 2.96
emits a tail `j`, and other functions in the same file do tail-call. Examples:

- rt_comm_platform: `destroy` vs `linkaddress_setnull`.
- rt_p2p: the `handle_*_event` functions.
- DmeObjectLocal: `NetIGetDataStream` and `MyClientJoins`.
- StreamMedia: `NetStreamMediaGetMyPeerIndex`.

In libnet, `sceLibnetWaitGetAddress` matches when both calls assign a result variable that is
returned once. Try that shape on the others.

Globals (see MEDIUS_GLOBALS.csv):

- rt_comm_platform: `mediusCommPlatformInitialized`, `gLocalIP` (debug-info name),
  `mediusCommBroadcastIP`, `mediusCommInetClient`.
- rt_udp: `mediusUdpInactivityTimeout`, `mediusUdpVersionString`,
  `mediusUdpUnexpectedPortEnabled`.
- rt_msg_client: `mediusMsgClientMutex`.
- DmeObjectLocal: `mediusObjectLocals`.
- libnetb: `mediusLibnetbCidList`.
- `__assert` strings referenced by name: `mediusSSLLibSourceFile`, `mediusSSLAssert*`,
  `mediusX509SourceFile`, `mediusX509AssertPubKeyLen`.

Source-shape findings:

- Index arrays in the expression (`p->PeerInfo[i].field`). A pointer local reverses the
  `addu` operands, as in AddSequence.
- Ports passed as 4-byte unsigned avoid an extra `andi 0xffff`.
- Write separate early returns in each branch instead of one shared check.
- Store order is usually the natural or struct order (RTIP2Address).

Pinned (best attempts in `build/medius-work`):

- libnet: `CallRpc` (matches with its two `scePrintf` strings as externs). The strings end
  mid-word, so they can now become literals.
- libnet: `MemcpyD`/`MemcpyS` (7), `sceLibnetTerminate` (delay loop).
- rt_udp: `get_pool_used`, `get_buffer_size`, `del_conn_from_list`, `get_address`.
- rt_p2p: `process_ignore_update`/`process_overlay_type` (12-byte `ldl`/`lwl` copy order),
  `unpack_type`, `find_free_peer_index`.
- SSLLib: `ParseAlertMsg` (1, `bnezl`).
- DmeObjectMessage: `SMMigrateOrderPacketHandler`, `ArbitrateJoinPacketHandler`.
- x509: `DeleteCertificate`.
- DmeObjectLocal: `NetIFreeAllObjects` (1, `beqzl`), `AddToObjectUpdateList`,
  `NetIDataStreamBytesFree`.
- StreamMedia: `GetChannelOwners`, `ClientInfoPacketHandler`.

## Medius batch 14 (2026-10-27)

**503 Medius functions now compile to exact retail bytes** (435 after batch 13).

Medius inventory: 503 of 1,462 INCLUDE_ASM entries replaced (34.40%).

| Module | Compiled (exact) | Retained assembly |
| --- | --- | --- |
| `dme_client/src/DmeLocal.c` | 34 small functions (getters/setters, mutex and memory wrappers, NetUseDme, udp_data_cb, ParseMessageList, ...) | the larger functions |
| `MediusDList/src/MediusDList.c` | 20 (init/cleanup, subscriptions, action checks, callbacks, refresh/unsubscribe, setLevel) | SendDRequest_, SendSubscription_, subscribe, ParseMsg_, UpdateDList_ |
| `rt_comm/src/rt_comm.c` | 14 (channel ids, link-address helpers, platform-interface wrappers, metrics) | the rest |

**String literals follow their user.** gcc does not always write a literal next to the
function that uses it. DMEmalloc's `"rt_memory_allocate failed 
"` (0x00195DF0) came out
inside NetResetTime's section. `svo3_rodata_sections.py` now gives each Medius `.rdata`
block of `$LC` literals to the one function that references its labels.

Globals (see MEDIUS_GLOBALS.csv):

- DmeLocal: `mediusHeartbeatInterval`, `mediusNatServiceAddr`, `mediusConnInfoTable`,
  `mediusClientPingInfo`, `mediusNetUpdateErrors` and `mediusParseResult`.
- rt_comm: `mediusCommMetrics`.
- MediusDList: `mediusDListInterestIds`, `mediusDListMetaTypes`,
  `mediusDListPlayerInterestCallback` and `mediusDListSubscriptions`, which sit after the
  logout request copy at 0x001B78E0.
- `MediusDType_I` (0x001994D0) is named like `MediusMessage_I`. The debug information has
  its type but no symbol.

Source-shape findings:

- `ActionValid_` and `ActionValidI_` match only as a `switch` that jumps to a shared
  `fail:` label.
- `ServiceTransaction_` writes `pendingRequestId = 0` in both branches.
- `DMEmalloc` takes `unsigned int` and passes it to the `unsigned long` size parameter.
  That gives retail's `dsll32`/`dsrl32` zero-extension.
- rt_comm passes `RT_LINKADDRESS` by value.
- Retail DmeLocal mixes tail calls (DmeFree, NetMutexLock, ...) with one `jal` + `jr`
  (RemoteClientDisconnects), so one per-file flag cannot match both kinds.

Pinned:

- DmeLocal: RemoteClientDisconnects (sibling call), udp_event_cb (`Event` is copied to v1),
  NetGetClientPingInfo (slot address computed before the range check).
- rt_comm: rt_comm_linkaddress_isequal (unfilled `jalr` delay slot), rt_isdigit,
  rt_comm_is_valid_channel.

## Medius batch 13 (2026-10-27)

**435 Medius functions now compile to exact retail bytes** (251 after batch 12).

Medius inventory: 435 of 1,462 INCLUDE_ASM entries replaced (29.75%).

| Module | Compiled (exact) | Retained assembly |
| --- | --- | --- |
| `MediusClientLibrary/src/callback.c` | 137 of 138: 117 dispatchers, 11 size-only handlers, 9 written-out handlers | MediusUniqueCallbackUniverseVariableInfoHandler |
| `MediusDList/src/MediusDType.c` | 19 (mask builders, field lookup, type/meta getters, print) | getFieldId___dupe2, createMask, create___dupe2 |
| `MediusDList/src/MediusDArgList.c` | 9 (construct, destruct, top-field getters, getNumArguments, getObjectSize, print, rewindMask) | see "Pinned for later" |
| `dme_object/src/DmeObject.c` | 9 lock/forward wrappers (NetRegisterObjectStart to NetGetSessionMasterClientIndex) | NetRegisterStructure, NetCreateObject, NetObjectField |
| `MediusMessage/src/MediusMessage.c` | MediusMessageDestCreate, _packTransaction, getObjectSize___dupe3 | see "Pinned for later" |
| `MediusClientLibrary/src/MediusBilling.c` | +5: MediusBillingServerVersion, Update, IsLoaded, AccountLogout, ClientVersion | MediusBillingAccountLogin, MediusBillingLogInCallback |
| `MediusClientLibrary/src/MediusFileServices.c` | +1: MediusFileListFiles | Upload, InitAttributes |
| `MediusClientLibrary/src/MediusClient.c` | +1: MediusAccountLogoutInternal | see "Pinned for later" |

**String literals in rodata slots.** gcc writes a function's string literals to `.rdata`
just before the function's section directive. `svo3_rodata_sections.py` now moves such a
block into the following Medius function's `.rodata` section. Register it like a jump
table, with the retail string address and the end of the string, including its NUL:

- `MediusBillingClientVersion`: its `sprintf` format is at 0x00197DF8.
- `MediusAccountLogoutInternal`: its trace string is at 0x001984F8.

The net segment then has no differing bytes.

**Callback dispatchers.** Each dispatcher has the debug-info prototype
`(int nNotUsed, int WorldID, int SourceClientIndex, T *ThisPacket)`. It calls
`gMediusFunctionPointers[i](ThisPacket, gUserArguments[i])` when the pointer is set, then
returns a constant, which looks like the size of the incoming packet. `cb_gen.py` writes
them from the asm, taking the index from the `%lo` offset and the constant from the asm.
The `FUN_` dispatchers keep their names, because nothing but the table index and packet
size ties them to a message type.

Globals:

- `mediusBillingState` (0x00169BBC)
- `mediusBillingServerVersion` (0x00169C48)
- `mediusBillingLogoutEcho` (0x00169C88)
- `mediusBillingLogoutCallback` (0x00169C94)
- `mediusBillingLoaded` (0x001B7648)
- `mediusBillingLogoutRequest` (0x001B78E0)
- `mediusPostDebugInfoFlag` (0x00169CF4)
- `mediusUniverseSvoURL` (0x0016A080)
- `mediusFileUploadDataSize` (0x0021D998)

See MEDIUS_GLOBALS.csv for what each holds.

Source-shape findings:

- `FileUploadResponse` matches only with `StatusCode` typed as the enum
  `MediusCallbackStatus`. With `int`, the loads are scheduled differently.
- Functions returning a `MediusDField` struct need `MediusDField f = {def, data}; return f;`.
- Popcount helpers keep the masked input in its own variable. `0xFFFFFFFF >> (31 - id)`
  gives retail's `nor` + `srlv`.
- Store order does not always follow source order. `construct` matches only with the
  `fieldMask` store first, and `NetSetDefaultNetUseObjectsInParams` only with the stores
  in struct order.

## Medius batch 12 (2026-10-27)

**251 Medius functions now compile to exact retail bytes** (215 after batch 11).

Medius inventory: 251 of 1,462 INCLUDE_ASM entries replaced (17.17%).

| Module | Compiled (exact) | Retained assembly |
| --- | --- | --- |
| `MediusClientLibrary/src/MediusBilling.c` | 22 clan request wrappers (MediusCreateClan to MediusGetClanTeamChallengeHistory) | the MediusBilling* functions, leftover fragments |
| `MediusClientLibrary/src/MediusClans.c` (complete) | MediusUpdateClanStats, MediusClanLadderList, MediusClanLadderPosition, MediusGetClanMemberList_ExtraInfo | fragment `func_01ED53A0` |
| `MediusClientLibrary/src/MediusFileServices.c` | MediusFileCreate, MediusFileClose, MediusFileDownload, MediusFileDelete | see "Pinned for later" |
| `MediusClientLibrary/src/MediusClient.c` | +6: MediusLadderList_ExtraInfo, MediusLadderPosition_ExtraInfo, MediusSessionEnd, MediusUpdateClientState, MediusSetLobbyWorldFilter, MediusAccountDelete | see "Pinned for later" |
| `dme_client/src/DmeAddress.c` | +1: BinaryAddressToNetAddress (jump table 0x00195B70) | StringAddressToNetAddress, NetIAddressToStringAddress |

**Clan wrapper names are inferred.** The retail debug information has no function at
0x01ED4818 to 0x01ED54A8, so the names are not from DWARF. Evidence for each:

- the `MediusSendMessage` size equals the size of exactly one `Medius*Request` type in the
  debug information;
- the extra `sb $0` stores land on the last byte of that type's string fields;
- a matching `MediusType<Name>Callback` typedef exists;
- the message types follow the Medius request numbering, ending at MediusUpdateClanStats = 0x84.

Pairs of the same size were separated by message type. The weakest calls are:

- CheckMyClanInvitations, GetClanInvitationsSent, GetMyClans and GetAllClanMessages, which
  are all 0x30 and were ordered by message type alone;
- ClanLadderPosition and GetClanMemberList_ExtraInfo, which are both 0x24.

Split fixes: `MediusCreateClan` starts at 0x01ED4818, not at 0x01ED47B0 as batch 11 had it.
The 0x68 bytes before it are leftover pairs (see below). Its symbol replaces `func_01ED47B0`.

**Leftover pairs between functions.** Splat starts a new `func_` right after each
`jr ra` delay slot. Retail often has dead `<instruction>; nop` pairs there: stack restores
(`addiu sp,sp,N`), single loads and stores, and `move`s. Alignment `nop`s follow. They look
like stale copies of delay-slot instructions from the build. They are not
copies of the neighbouring function's slots, and nothing branches to them. When a real
function follows them in the same file, its start is wrong.

`build/medius-work/misal4.py <area>` lists files that start with such pairs and still
contain code afterwards:

- Medius: 0 left of 59 leftover-first files. The 10 noted in batch 11 are pure leftovers.
- game: 6 of 486, with likely real functions in `guber/Hero/func_00526518`,
  `guber/Vehicle/func_0053E118` and `projectgui/menu/menucheats/func_004D0828`.
- sdk: 3 of 33, all short `addiu sp`/return tails in `kernel/libkernel` (and their
  `game/lib` duplicates).

Globals: `mediusBillingEnabled` (0x00169D50). When it is 1, MediusAccountDelete returns
MediusErrorFeatureNotEnabled (-20) and MediusAccountLogout takes the billing path.
`MediusRequests.h` gained the clan, file-service and lobby-filter request types
(`MediusFile`, `MediusFileAttributes`, `MediusFilterMaskInfo`).

Source-shape findings:

- **Clamped indexes.** The ladder wrappers end the stores with
  `if (req->StatIndex >= 100) req->StatIndex = 0;` (`sltiu 0x64`).
- **SessionEnd** tests `if (req == 0 || req->SessionKey[0] == 0)` before anything else.
- **BinaryAddressToNetAddress** copies the link address into a local first
  (`addr = *(RT_LINKADDRESS *)pAddress;`) and passes it by value to
  `rt_comm_linkaddress_toext`.

Tooling: `funclist.py` now takes the module end from the next split segment rather than
the last function's size. This caused the 4-byte DmeAddress link error in batch 11.
`unintegrate.py` and `stubs.py` remove an integrated module so it can be redone with more
functions.

## Medius batch 11 (2026-10-27)

**215 Medius functions now compile to exact retail bytes** (158 after batch 10).

Medius inventory: 215 of 1,462 INCLUDE_ASM entries replaced (14.71%).

| Module | Compiled (exact) | Retained assembly |
| --- | --- | --- |
| `rt_util/rt_parse.c` | rt_parse_shutdown, rt_parse_update | see "Pinned for later" |
| `dme_client/src/DmeRegister.c` (complete) | NetIRegisterApplicationMessage | - |
| `dme_client/src/DmeList.c` | NetBitMaskIsSet, NetBitMaskSet | NetGenerateClientList, NetGenerateJoinedClientList |
| `MediusDList/src/MediusDList_shared.c` | MediusDListUpdatePack, MediusDListRequestPack | MediusDListSubscribePack |
| `StreamMedia/src/sequence.c` | CreateSequence, DestroySequence, InitSequence | AddSequence, GetSequenceData |
| `StreamMedia/src/vsequence.c` | CreateVSequence, DestroyVSequence | AddVSequence, GetVDataBytes, GetVSequenceData |
| `MediusClientLibrary/src/MediusClans.c` | MediusUpdateClanStats | func_01ED53A8, func_01ED5428, func_01ED54A8 |
| `dme_client/src/DmeAddress.c` | NetAddressToBinaryAddress (switch, jump table at 0x00195BD0) | the other three switch functions (one more in batch 12) |
| `MediusClientLibrary/src/MediusClient.c` | 43 request wrappers: MediusGetServerTime, MediusDnasSignature, MediusAccountRegistration, MediusAccountUpdateStats, MediusAnonymousLogin, MediusCreateGame, MediusTextFilter, MediusCreateChannel, MediusJoinChannel, MediusGetGamePlayers, MediusGetPlayerInfo, MediusGetGameInfo, MediusGetChannelInfo, MediusFindPlayer, MediusSendGenericChatMessage, MediusSendBinaryMessage, MediusAddToBuddyList, MediusRemoveFromBuddyList, MediusGetIgnoreList, MediusAddToIgnoreList, MediusRemoveFromIgnoreList, MediusSendPlayerReport, MediusSendWorldReport, MediusSendEndGameReport, MediusGetAnnouncements, MediusGetAllAnnouncements, MediusSetGameListFilter, MediusClearGameListFilter, MediusGetGameListFilter, MediusGetMyIP, MediusAccountGetID, MediusGetLocations, MediusGenericChatSetFilter, MediusSetLocalizationParams, MediusGetBuddyList_ExtraInfo, MediusGetTotalRankings, MediusGetLobbyPlayerNames_ExtraInfo, MediusGetGames_ExtraInfo, MediusGetChannels_ExtraInfo, MediusUpdateLadderStatsWide, MediusGetLadderStatsWide, MediusToken, MediusSetAutoChatHistory | the rest of the module |

Types: `MediusRequests.h` holds the request layouts from the debug information. Callback
signatures are not recovered yet, so each `MediusType...Callback` is a generic function
pointer. `sequence.h` holds `CSequence`/`SEQBLOCK` (0x4010) and `CVSequence`/`VSEQBLOCK`
(0x800C). `NetBitMask` (0x28) is in `DmeList.c`. The `rt_parse` statics are named in
`symbols_core.text.txt` (`rtParse...`, plus the debug-info name `gaTypeCount`).

Jump tables: Medius objects now go through `svo3_rodata_sections.py`, like SVO3 and
iksemel. A `switch` table compiled inside `.medius_<module>_<fn>` moves to
`.medius_<module>_<fn>.rodata` (later tables in the same function get `.rodata.1`, ...).
Register each table under `rodata:` in `decompiled_functions.yaml`: object, function,
section, and the retail table start and end in `core.data/091E80.rodata`. Use the end of
the table entries, not the padding after them. The linker places the compiled table at
that address, and an unregistered table fails the link. For `.medius_` sections the
script writes the table load with the destination register (`lui v1; addu v1,v1,v0;
lw v1`), as retail does. SVO3 and iksemel keep the `$at` form. Verified: `core.rdata` and
`net.text` have no differences, and the jump table in the map comes from `DmeAddress.o`.

Split fix: MediusClans and MediusBilling had three functions whose split started on a
leftover `addiu sp,sp,N; nop` pair. The symbols `func_01ED47B0`, `func_01ED5220` and
`func_01ED53A8` in `symbols_net.text.txt` now start them at the real first instruction.
The leftover pairs stay as their own fragments.

Source-shape findings:

- **`switch` range.** List the out-of-range enum values (`NetAddressNone`,
  `NetAddressTypeBinaryNATServices`) as cases next to `default`. Retail indexes the table
  from 0 without subtracting. Every case ends in `break`, and the result is copied once
  after the `switch`.
- **No sibling calls in `rt_parse` and `DmeRegister`.** Retail keeps `jal` + `jr` where
  gcc would tail-call. Every function in both files matches with
  `-fno-optimize-sibling-calls`, set per object in the Makefile
  (`MEDIUS_NO_SIBCALL_OBJECTS`). Other Medius files do tail-call.
- **Request wrappers.** Terminate the string fields first, then
  `if (GlobalInitFlag != 1) return MediusErrorNotInitialized;`, the other tests as early
  returns, store the callback into `gMediusFunctionPointers[type]` **before** the user
  data into `gUserArguments[type]`, and end with
  `if (MediusSendMessage(...) != 0) return MediusErrorSendingMessage; return MediusErrorNone;`.
  Storing the user data first leaves 2 words different. The candidates were generated
  from Ghidra's debug-info decompile.
- **Create/Destroy pairs.** `Create...` sets the pointer to 0, allocates through its
  address, and runs the body under `if (p)`. `Destroy...` is
  `if (p) rt_memory_free((void **)&p);`.

## Medius batch 10 (2026-10-27)

**158 Medius functions now compile to exact retail bytes** (143 after batch 9).

Medius inventory: 158 of 1,462 INCLUDE_ASM entries replaced (10.81%).

| Module | Compiled (exact) | Retained assembly |
| --- | --- | --- |
| `rt_crypt/src/RSA.c` (complete) | RSAEncryptBlock, RSADecryptBlock, RSAEncrypt, RSADecrypt | - |
| `rt_crypt/src/LargeInt.c` | lintSetSmallValue, IsEven, IsZero, lintSetBit, MOD | lintIncrement, QRMOD, EMOD, EMODM; fragments |
| `rt_cert/src/OID.c` (complete) | GetOID | fragment `func_01EE15D0` |
| `dme_client/src/DmeInterfaceManager.c` (complete) | ClearInterfacePointers | - |
| `MediusClientLibrary/src/stringmanager.c` (complete) | iCreateAndAllocateMessageID | - |
| `dme_client/src/DmeRegister.c` | NetIRegisterMessage, NetIRegParseMessage | NetIRegisterApplicationMessage |
| `MediusDList/src/MediusDMetaType.c` | destroy | create, getThisField |

Types: `lint` (0x200, 128 words, least significant first) and `RSA_BLOCK` (0x40), both
from the debug information, in the new `LargeInt.h`/`RSA.h`. `OIDDATA` (0x18): the
prototype names the type, and the field names are ours. RSA is 512-bit: keys and blocks
are zero-extended into `lint` and run through `EMODM`. The public exponent is 17.

Globals: `mediusACodecGSMInterfacePtr` (0x00167F44) has no debug-info name. It sits
between `gUDPInterfacePtr` and `gACodecLPCInterfacePtr`, and `CreateCodec` uses it for
320-byte frames encoded to 33 bytes, which is GSM 06.10. `mediusMessageIdFormat` is the
`"%s.%d"` string at 0x00199AF8.

Source-shape findings:

- `lintSetBit` is `data[nBit >> 5] |= 1 << nBit`; MIPS `sllv` masks the shift itself,
  so retail has no `& 0x1F`.
- `RSAEncrypt` loops on a signed `int cbBytes`, `RSADecrypt` on an unsigned one.

## rt_crypt batch 9 (2026-10-27)

**143 Medius functions now compile to exact retail bytes** (117 after batch 8).

Medius inventory: 143 of 1,462 INCLUDE_ASM entries replaced (9.78%).

| Module | Compiled (exact) | Retained assembly |
| --- | --- | --- |
| `rt_crypt_public.c` (complete) | KM_Initialize, IsNullRSAKey, KM_GetLocalPublicKey, GetKeyMaster | - |
| `rt_crypt.c` | NetUseCrypt, IsNullRCKey, NewKeyChain, DeleteKeyChain, AppendKeyChain, GetKeyChain, RemoveKeyChain, KM_GetVersionStringPtr, KM_SHA1, KM_Salted_SHA1, KM_SetLocalClientID, KM_SetPublicKey, KM_GetPublicKey, KM_SetLocalKeyPair, KM_SetGameSessionKey, KM_AddSymmetricKey, KM_CompareSymmetricKey, KM_DeleteKeys, KM_Destroy, InitializePRNG, KM_CreateRandomRCKey, KM_RSAAdjust (22 of 36) | see "Pinned for later"; fragment `func_01EB30B0` |

Types: the new shared `rt_crypt.h` holds the key-master types from the debug information
(`RSA_KEY`, `RSA_KEYPAIR`, `RC_KEY`, `RCDATA`, `KEY_CHAIN`, `KEY_MASTER`), plus
`CRYPT_DME_BASE_GLOBALS` from the prototype. `gCryptGlobals` points to it, and
GLOBAL_VARIABLES.csv already records that type. Its key pairs are `gServerKeyPair`
(flag 0x80000000), `gClientKeyPair` (any other flag), `gUDPKeyPair` (0xFFFFFFFF) and
`gAppKeyPair`. New globals: `rtCryptVersionString` (0x00196B38, `"rt_crypt version:
2.10.2"`) and `rtCryptPrngSeeded` (0x001694F8).

Source-shape findings:

- **Setters return early; getters keep the success path first.** `KM_SetGameSessionKey` and
  `KM_AddSymmetricKey` need `if (!pKeyMaster) return -1; if (IsNullRCKey(pKey)) return -1;`.
  `KM_SetPublicKey` and `KM_SetLocalKeyPair` put the clear branch first
  (`if (IsNull...) { clear } else { allocate, copy }`). `KM_GetPublicKey` tests the
  success chain with `&&` and falls through to the clear/-1 tail.
- **Address-taken locals.** A pointer whose address goes to `rt_memory_allocate` or
  `rt_memory_free` is reloaded from the stack after every store. Retail allocates into
  a separate `void *` and copies it (`NewKeyChain`). It frees through a copy assigned
  before the null check (`DeleteKeyChain`) or just before the free (`KM_Destroy`).
- `AppendKeyChain` reads `last` into a local once. `GetKeyChain` masks `nID &= 0x1FFFFFFF`
  before the walk. `KM_CompareSymmetricKey` is a `do { } while (i-- > 0)` comparing
  `pKey` first.
- `KM_DeleteSymmetricKey` (still assembly) calls `memset` on `pDecrypt` only when it is
  NULL, an inverted test in the original. A C version must keep that bug.

## rt_crypt batch 8 (2026-10-27)

**117 Medius functions now compile to exact retail bytes** (94 after batch 7). Five
`rt_crypt/src` modules are complete and byte-identical to retail. Most of the code is
public reference code with small Medius changes. All matched within one or two probes.

Medius inventory: 117 of 1,462 INCLUDE_ASM entries replaced (8.00%).

| Module | Functions (all exact) | Origin |
| --- | --- | --- |
| `md5.c` | KM_MD5, KM_Salted_MD5, md5Init, md5Update, md5Final | RFC 1321 with a byte count; transform/encode are PS2 assembly in `ps2/md5_platform` |
| `md4.c` | KM_MD4, md4Init, md4Update, md4Final, md4Transform, Encode, Decode | RFC 1320 nearly verbatim; transform takes the context |
| `md2.c` | KM_MD2, md2Init, md2Update, md2Final, md2Transform | RFC 1319; state and checksum live in the context |
| `SHA1.c` | SHAInit, SHAUpdate, SHAFinal, endianTest | Peter Gutmann's public-domain SHS code; `longReverse`/`SHSTransform`/`SHAtoByte` are PS2 assembly in `ps2/SHA1_platform` |
| `RC4.c` | RC4Init, RC4Code | RC4 with an add/subtract swap |

Types (RECOVERED_TYPES.json): `MD5_CTX` (0x60, debug info, with an 8-byte `padding`
tail), `MD4_CTX` (0x58), `MD2_CTX` (0x34), `SHA_CTX` (0x60, debug info) and `RC4_CTX`
(0x102, debug info). The debug information gives `MD2_CTX`/`MD4_CTX` no usable members
(OpenSSL-style labels for other code), so those use RFC member names at the retail
offsets.

Globals (MEDIUS_GLOBALS.csv): `rtCryptMd2Padding` (0x00169430, pad-string pointer
table), `rtCryptMd4Padding` (0x00169478), `rtCryptMd5Padding` (0x001694B8),
`rtCryptMd2Sbox` (0x00196820, debug-info `gS`), `rtCryptShaInitState` (0x001693D0) and
`rtCryptShaEndianProbe` (0x00196760, the `"#S"` literal). They stay in retail data and
the C code references them by symbol.

Source-shape findings:

- 64- and 16-byte block copies (`ldl/ldr/sdl/sdr` runs) are struct assignments through
  a byte-array block type (`MD5_BLOCK`, `MD2_BLOCK`, `SHA_BLOCK`). `SHAInit` is one
  `*shsInfo = rtCryptShaInitState`.
- `md5Update` sets `index = 0` right after the first `memcpy`, so `index` stays live in
  a saved register. Setting it after the loop, as RFC 1321 does, lets 2.96 fold it.
- `SHAFinal` loads `countLo` into `count` before `(count >> 3) & 0x3F` (signed shift).
- `RC4Code` computes `t = (a + state[y]) & 0xFF` once and stores `t - a` and
  `t - state[y]`; `RC4Init` is `j = (j + (t + key[k])) & 0xFF` with `k = 0` set before `j`.

Next in `rt_crypt`: `RSA.c`, `rt_crypt.c` (key chain and KM_* wrappers),
`rt_crypt_public.c`, `LargeInt.c`, and the `ps2/*_platform` assembly files.

## rt_util batch 7 (2026-10-22)

**94 Medius functions now compile to exact retail bytes** (69 after batch 6). Four new
modules are byte-identical to retail including retained assembly. All shapes started
from Ghidra's debug-info decompile.

Medius inventory: 94 of 1,462 INCLUDE_ASM entries replaced (6.43%).

| Module | Compiled (exact) | Retained assembly |
| --- | --- | --- |
| `rt_mtrandgen.c` | seedMT, seedMTUsingArray, reloadMT, randomMT, setNewSeed | fragment `func_01EA9BC0` |
| `ps2/rt_mutex_platform.c` | create, destroy, lock, unlock, get_thread_id | fragment `func_01EAA058` |
| `ps2/rt_time_platform.c` | get_time_stamp, update_date_time, get_gmtime, fast_elapsed_msecs, init | get_date_time, timer_getcount (COP0 `mfc0 Count`), update_base; fragment `func_01EABA68` |
| `rt_token.c` | start, shutdown, is_valid, free_owner, check_ownership, expand_table, destroy_table, add_ownership, remove_ownership, build_token_msg | grant/release/update_ownership, the four `list_*` functions, create_table, build_token_list_msg; fragments `func_01EABFE0`, `func_01EACE98` |

Not attempted: `ps2/rt_mtrandgen_platform.c` (`ScrambleSeed` reads COP0 Count/Random
with inline asm; `setNewSeed_platform` reads the RCNT hardware counters).

Types and globals:

- `rt_mtrandgen` is Shawn Cokus's `cokus.c` Mersenne Twister with an index instead of a
  pointer and a Medius output mixer. `RT_MT {state[625], left}` sits at `gMT`
  (0x001681B0, debug-info label). The mixer words are `rtMtMixA` (0x00168B78) and
  `rtMtMixB` (0x00168B7C), plus `mediusMtLastOutput` (0x00168B80, named `y` in the debug
  information; renamed so a one-letter global cannot clash in the whole-game link).
- `rt_mutex.h` now uses the debug-info `RT_MUTEX_DATA {bInitialized, nLockCount,
  ThreadID, PlatformVal, pPlatformData}` (0x14), replacing the batch 2 `RT_MUTEX`
  guess. `rt_mutex.c` still matches. RT_MUTEX_ERROR is 900. The kernel calls
  come from PS2SDK's `kernel.h` (`ee_sema_t` has the same layout as Sony's `SemaParam`);
  see "PS2 declarations" under "Pinned for later".
- `rt_time.h` gains the debug-info `RT_TIME_DATE` (0x24) and `RT_TIME_PLATFORM_BASE
  {Secs, Ticks, USecs, LastCount}`, a COP0 Count time base at 294,912,000 ticks per
  second. New globals: `rtTimePlatformInitialized` (0x00168BA1), `rtTimePlatformBase`
  (0x001B23E8), `rtTimePlatformDate` (0x001B23F8) and `rtTimeCdromDevice`
  (0x001965C8, `"cdrom0:"`). The string stays in retail rodata and the C code
  references it by symbol.
- `rt_token.h` has the debug-info `RT_TOKEN_SYSTEM_INFO {num_tokens, max_tokens,
  p_token_info_array}` and `RT_TOKEN_DATA {ownerID, state}`, plus RT_TOKEN_* results
  (56001..56007).
- All new globals are in MEDIUS_GLOBALS.csv and checked by `check_medius.py`.

Source-shape findings:

- **Prototypes matter for register choice.** `rt_token_build_token_msg` was 1 word off
  until `rt_msg_set_u2byte` was declared `int` (its real return type) instead of `void`.
- The store-order rotation rule held again: `SemaParam.maxCount` before `initCount`,
  `RT_TIME_DATE` copy-out with `MSecsWhenAquired` last, `destroy_table` clearing
  `p_token_info_array, max_tokens, num_tokens`, and the `rtMtMixB`/`rtMtMixA` updates.
- `rt_token_remove_ownership` indexes `pTokenSystem->p_token_info_array[tokenID]` in
  place for every access. A local `RT_TOKEN_DATA *` (via `&array[tokenID]`,
  `array + tokenID`, a `char *` offset, an `int` index or a copied base pointer)
  swaps the `addu` operands; only hand-written `(tokenID << 2) + base` arithmetic also
  matches.
- `rt_token_is_valid` is `if (tokenID >= 0xFFFF) return 0; return 1;` (`sltiu`, not `xori`).
- `rt_token_create_table` rounds with `tokenCount / 16 * 16 + 16` (srl/sll).

Open shapes:

- `rt_time_platform_get_date_time`: 1 word. Retail fills the first-time check's delay
  slot with a plain `bnez`, and we get `bnezl`. Tried `== 0`, a result variable,
  `!= 0` and braces.
- `rt_time_platform_update_base` (31 words): the unsigned-to-float conversion leaves
  retail's `b` delay slot empty, and ours fills it with `cvt.s.w`. Tried a float
  temporary, implicit and explicit casts, and the constant as `1e6 / ticks`.
- `create_table` (5), `release_ownership` (22), `grant_ownership` (31) and
  `update_ownership` (51) are the rt_circ_buf v0-compare pattern (MEDIUS_OPEN_PATTERN.md).
  `rt_token_start` matched with a positive test and the failure return last; the same
  shape does not finish the others. Declaring the result as an `RT_RESULT` enum does not
  change it.

## rt_util batch 6 (2026-10-20)

**69 Medius functions now compile to exact retail bytes** (58 after batch 5).
`rt_time.c` (0x01EAB210..0x01EAB6A8) is byte-identical to retail including retained
assembly, with 11 of its 15 real functions compiled. Shapes were taken from Ghidra's
debug-info decompile (see batch 5).

Medius inventory: 69 of 1,462 INCLUDE_ASM entries replaced (4.72%).

| Compiled (exact) | Retained assembly |
| --- | --- |
| get_local, get_msecs, start, get_time_stamp, elapsed, elapsed_msecs, elapsed_usecs, initialize, get_base_diff, elapsed_timestamp, get_gmtime | delay, calc_diff, timestamp_to_msecs, timestamp_to_usecs; fragments `func_01EAB2B8`, `func_01EAB418`, `func_01EAB670` |

New globals (in MEDIUS_GLOBALS.csv, checked by `check_medius.py`): `rtTimeInitialized`
(0x00168BA0, byte) and `rtTimeBaseStamp` (0x001B23E0, RT_TIME_STAMP). `rt_time.h` now
declares the module and RT_TIME_ERROR (1600) / RT_TIME_OVERFLOW (1601).

Source-shape findings:

- `elapsed_msecs`, `elapsed_usecs`, `get_base_diff` and `elapsed_timestamp` use one
  `result` preset to RT_INVALID_PARAM with nested `if`s (`if (result == 0) result = ...`).
  `get_msecs` uses early returns instead. `get_base_diff` tests
  `if (rtTimeInitialized || (result = rt_time_initialize()) == 0)`.
- `initialize` returns RT_TIME_ERROR early when already initialised.

Open shapes:

- `delay` (12 words) is the rt_circ_buf v0-compare pattern (MEDIUS_OPEN_PATTERN.md):
  retail keeps the result in `v0`, loads `elapsed` into `v0` for the compare, and
  returns a separate `0` on normal exit.
- `timestamp_to_msecs` (26) and `timestamp_to_usecs` (13) keep the result in `v0`
  across the arithmetic; `msecs` divides `USecs` unsigned (Ghidra's `(int)` cast is
  wrong). `calc_diff` (47) has not been worked on yet.

## rt_util batch 5 (2026-10-20)

**58 Medius functions now compile to exact retail bytes** (46 after batch 4). The branch
was rebased onto `origin/master` d1808b7 (SDK DMA/multitap, SVO3 98.1%) before this batch.
`rt_list_buf.c` (0x01EB5FB0..0x01EB6914) is byte-identical to retail including retained
assembly, with 12 of its 14 functions compiled.

Medius inventory: 58 of 1,462 INCLUDE_ASM entries replaced (3.97%).

| Compiled (exact) | Retained assembly |
| --- | --- |
| create_pool, destroy_pool, get_pool_used, create, destroy, clear, insert, set_new_head, remove, append_data, get_tail, resize_buffer | pool_alloc, pool_free |

**The retail ELF carries debug information for Medius.** Ghidra's program
`Retail_scus_974.65.elf.moose` has the original source path
(`/public/work/210/rt_util/rt_list_buf.c`), struct and field names, parameter names and
return types (`RT_RESULT`, and `void` for `destroy`/`clear`). Use it for every Medius
module. The bridge's dynamic tools may not reach the client; the GUI's HTTP API answers
directly, for example
`curl "http://127.0.0.1:8089/force_decompile?program=Retail_scus_974.65.elf.moose&function=0x01eb6788"`
and `/get_struct_layout?program=...&struct_name=RT_LIST_BUF`.

`rt_list_buf.h` uses those names (all in RECOVERED_TYPES.json):
`RT_LIST_BUF_POOL {nBufRefCnt, nBufSize, nBlkSize, nBlks, pBuf, pTbl}` (0x18),
`RT_LIST_BUF {nBufSize, nBufUsed, pBuf (the pool), pHead}` (0x10),
`RT_LIST_NODE {nDataSize, next}` (8-byte header, payload follows) and the scatter
descriptor `RT_DATA_VECTOR {aData[8] RT_DATA_INFO {pData, nSize}, nTotalSize, nLength}`
(0x48). RT_LIST_BUF_ERROR (300) is "node not in list" and RT_LIST_BUF_FULL (301) is "no
room or no pool blocks". The pool is a block allocator: `pTbl` holds one byte per block
after the block data, and the first block of a run stores `0x80 | runLength`.

Source-shape findings:

- **Allocation pointer reused as cursor.** `insert` keeps the `pool_alloc` result in
  one `unsigned char *` and copies it to the node pointer before advancing it past the
  header (`move s3,s2`). Using a typed node pointer from the start loses that move.
- `create_pool` writes the block count straight into `pBufPool->nBlks` and adjusts it
  in place (`pBufPool->nBlks -= (pBufPool->nBlks - nPoolSize % nBlockSize) / nBlockSize`). With
  locals, the store moves into the branch delay slot.
- `get_tail` keeps one result variable, preset to NULL, behind a combined guard.
- Retail product order is `count * nBlkSize` and `nBlks * nBlkSize`.
- **Duplicated tails are cross-jumped.** `remove` and `append_data` repeat the
  `pool_free`/update/`return 0` tail in the head branch and inside the search loop; 2.96
  merges them into one call. Writing a single shared tail (break or goto) loads the pool
  argument after the stores and costs 9 words. `append_data` also compares
  `*ppListNode == pPrev->next` in that operand order.
- The four `nop`s inside the `get_tail` and `remove` loops are R5900 short-loop padding
  from Sony `as`, not source.

Open shapes:

- `pool_free` (13 words): retail schedules `mflo` (quotient) before the remainder
  `bnez` and leaves the delay slot empty. Every tried shape puts `mflo` in the delay
  slot: early return, nested `if`, separate remainder variable, signed/char types,
  integer pointer casts.
- `pool_alloc` (about 60 words): retail peels the first scan iteration behind a
  `blez nBlks` guard and hoists `pTbl`. `0x80 | i` and `found * nBlkSize` are
  settled; `for`, `while`, `continue` and ternary scan loops all keep the jump-to-body
  form.
  Ghidra shows a byte-sized mark counter, and the scan index reused as the run end;
  neither closes the gap.

## rt_util batch 4 (2026-10-19)

**46 Medius functions now compile to exact retail bytes** (37 after batch 3). The branch
was fast-forwarded onto `origin/master` 437dd3a (989snd, newlib/libm and SVO3 progress)
before this batch. This batch adds two modules, both byte-identical to retail including
retained assembly:

- `rt_circ_buf.c`: 7 of its 16 real functions (0x01EA6C60..0x01EA7408).
- `rt_ip.c`: both functions (0x01EA9140..0x01EA926C). `rt_ip_string2ip` parses a
  dotted quad into `(ip >> 8) + (octet << 24)` per octet, ignoring non-digits; the
  first octet ends up in the low byte. `rt_ip_ip2string` reverses it. An octet of 100
  or more always prints its tens digit, which retail shares with the 10..99 path. In C
  that is a `goto` into the tens branch. Octet times ten is written
  `octet <<= 1; octet += octet << 2; octet += c - '0';` to match retail's add order.

Medius inventory: 46 of 1,462 INCLUDE_ASM entries replaced (3.15%).

| Compiled (exact) | Retained assembly |
| --- | --- |
| create, destroy, clear, normalize, get_used, get_used_nowrap, get_avail | free, use, store, copy, normalize_with_buf, get_avail_nowrap, get_start_used_ptr, get_start_avail_ptr, is_wrapped; `func_01EA73F8` (fragment) |

`rt_circ_buf.h` has the prototype `RT_CIRC_BUF {nStartPos, nEndPos, nSize, nUsed, pBuf,
pScratchBuf}` (0x18; in RECOVERED_TYPES.json), RT_CIRC_BUF_ERROR (200) and
RT_CIRC_BUF_NO_SCRATCH_BUF (201). `rt_circ_buf_copy` takes a third `size` argument:
`normalize_with_buf` passes `used` in a2.

Source-shape findings:

- **Zero-store rotation.** When a run of fields is set to 0, 2.96 emits the last store
  first. Retail `clear` stores nUsed, nStartPos, nEndPos, so the source order is
  `nStartPos, nEndPos, nUsed`. `destroy` and `create` follow the same rule.
- `get_used_nowrap` tests `if (buffer->nUsed)` positively. `normalize` returns
  RT_CIRC_BUF_NO_SCRATCH_BUF when forced without a scratch buffer, otherwise it
  tail-calls `normalize_with_buf`.

Open shapes: seven of the nine retained functions share one unsolved compiler pattern.
Retail compares a getter's out-value in `v0` and keeps `if (result) return result;
return 0;` unfolded. Retail evidence, every tried shape, untried ideas and the best
candidates (`store` is down to 2 words) are in
[MEDIUS_OPEN_PATTERN.md](MEDIUS_OPEN_PATTERN.md).

Build note: `origin/master` added `tools/drop_unused_rodata.py` (newlib/libm), which
imports pyelftools without a pin in `src/games/requirements.txt`, so a fresh image
failed `make elf`. This batch adds `pyelftools==0.33` (the version verified). Rebuild
the image (`docker compose build projectryno`) to pick it up.

Next: `rt_mtrandgen.c` is Shawn Cokus's Mersenne Twister (`seedMT` with 69069,
`reloadMT`, `randomMT`), modified by SCE. It uses an index at state+0x9C4 instead of
`left`/`next`, and a custom tempering that rotates by 7/25 and XORs three extra words
(0x00168B78..0x00168B80). Its statics (state at 0x001681B0) need names first, as for
rt_timebase. `func_01EA9BC0` is another 4-byte fragment.

Validation: serial split, forced build, `verify.py dl --split` exit 0. Every suite
passes, including upstream's libm and sound exact checks. `check_medius.py` reports
all 46 functions exact and all nine modules byte-identical. The placement audit
reports 2,172 changed bytes project-wide, all in registered slots. Snapshot: 7,462
assembly, 1,139 compiled, 1,109 matching and 30 nonmatching slots.

```sh
O=build/code/medius/rt_util
python3 TESTS/check_medius.py ../assets/dl/boot.elf build/boot_elf.elf $O/rt_memory.o \
  $O/rt_constraint.o $O/rt_string.o $O/rt_mutex.o $O/rt_pack.o $O/rt_msg_util.o \
  $O/rt_timebase.o $O/rt_circ_buf.o $O/rt_ip.o
```


## rt_util batch 3 (2026-10-14)

**37 Medius functions now compile to exact retail bytes** (30 after batch 2). This
batch adds `rt_timebase.c`: 7 of its 8 functions are exact, and the whole
0x01EABC10..0x01EABF38 module matches retail, including the retained assembly.
Medius inventory: 37 of 1,462 INCLUDE_ASM entries replaced (2.53%).

rt_timebase is the Medius clock synchroniser. `update_globaltime` records half of each
round trip in a 100-entry history. `get_percentiledelay` bubble-sorts a copy and
returns entry `count / 20` (at least entry 1), roughly the 5th percentile. When that
value is at least the new half-delay, the global time is reset to server time plus the
half-delay. `get_globaltime` advances the global time by local-time deltas, and
`is_query_ready` gates queries on `rtTimebaseQueryInterval` (3000 ms in retail data).

Globals: the prototype dlglobals.txt lists none for rt_timebase.c (file statics), so
the six names describe their retail use. Each is mapped in `symbols_core.text.txt`,
with evidence in the new [MEDIUS_GLOBALS.csv](../symbols/MEDIUS_GLOBALS.csv), and
verified by `check_medius.py`:

| Name | Address | Section | Role |
| --- | --- | --- | --- |
| rtTimebaseLastLocalTime | 0x00168BA4 | core.data | last rt_time_get_local value |
| rtTimebaseGlobalTime | 0x00168BA8 | core.data | synchronised global time |
| rtTimebaseStarted | 0x00168BAC | core.data | set by rt_timebase_start |
| rtTimebaseQueryInterval | 0x00168BB0 | core.data | 3000 ms query gate |
| rtTimebaseDelays | 0x001B2420 | core.bss | RT_TIMEBASE_DELAYS (0x198) |
| rtTimebaseQueryTimer | 0x001B25B8 | core.bss | RT_TIME_STAMP query timer |

Types: `rt_time.h` holds the prototype `RT_TIME_VAL` and `RT_TIME_STAMP {Secs, USecs}`
and the rt_time prototypes used here. `rt_timebase.h` holds `RT_TIMEBASE_DELAYS
{delay[100], count 0x190, index 0x194}`, recovered from retail accesses. Both are in
RECOVERED_TYPES.json.

Source-shape findings: `get_globaltime` computes `delta = now - last`, stores `last`,
then adds the delta. The bubble sort compares `sorted[j] > sorted[j + 1]`. `restart`
clears `rtTimebaseLastLocalTime` before `rtTimebaseGlobalTime`.

**Probe limitation found.** `probe.py` masks the low 16 bits of HI16/LO16 relocations.
Two globals that share a `%hi` (0x168BA4/0x168BA8) can therefore be swapped without the
probe noticing. The first rt_timebase_restart build swapped them; the real link and
`check_medius.py` caught it. Always confirm with the linked ELF.

`rt_timebase_update_globaltime` (0x01EABCE0, 0xBC) remains assembly. The best
candidate is 4 bytes short: retail copies `roundTrip` (`move v1,a0`) before halving
it, and none of the tried shapes reproduces that (separate `half`, reassigning the
parameter, nested start check). Candidates are under `build/medius-work/` (ignored).

Validation: `check_medius.py` reports all 37 functions exact and all seven modules
byte-identical, with 6 globals at retail addresses. The placement audit passes with
13,749 changed bytes, all in other libraries' slots. `verify.py dl --split` exits 0.

```sh
O=build/code/medius/rt_util
python3 TESTS/check_medius.py ../assets/dl/boot.elf build/boot_elf.elf $O/rt_memory.o \
  $O/rt_constraint.o $O/rt_string.o $O/rt_mutex.o $O/rt_pack.o $O/rt_msg_util.o $O/rt_timebase.o
```

Next: rt_circ_buf (17), rt_list_buf (14), rt_parse (11), rt_token (21), rt_time (18).


## rt_util batch 2 (2026-10-14)

**30 Medius functions now compile to exact retail bytes** (14 after batch 1, 3 before).
Three more `rt_util` modules join the first three. All six match retail byte-for-byte,
including retained assembly:

| Module | Exact | Retail range | Retained assembly |
| --- | ---: | --- | --- |
| rt_memory.c | 9/9 | 0x01EA94D0..0x01EA97D8 | `func_01EA9548` (fragment) |
| rt_msg_util.c | 8/8 | 0x01EA97E0..0x01EA9984 | none |
| rt_mutex.c | 4/4 | 0x01EA9D98..0x01EA9F7C | `func_01EA9ED0` (fragment) |
| rt_pack.c | 4/5 | 0x01EAA0D0..0x01EAA4BC | `rt_pack_cstring` (real function, unmatched) |
| rt_constraint.c | 4/4 | 0x01EA8DF0..0x01EA8EC8 | `func_01EA8E68` (fragment) |
| rt_string.c | 1/1 | 0x01EAB1B8..0x01EAB210 | none |

Medius source inventory: 30 of 1,462 INCLUDE_ASM entries replaced (2.05%).

Source-shape findings (same toolchain and `MEDIUS_COMPILE_FLAGS` as batch 1):

- rt_pack's guards are separate `if`s that each set `lastError`. The first is written
  `buffer->end <= buffer->cursor`, so `end` loads before `cursor`. Merging them with
  `||` changes the branch layout. The space check is `(unsigned)(end - cursor) < n`;
  for n == 1 the compiler turns it into the retail `end != cursor` test.
- `rt_pack_cu2byte` (compressed u16: values >= 0x80 use two bytes with bit 7 set;
  >= 0x7FFF is RT_INVALID_PARAM) and `rt_pack_anything` re-read `cursor` after the
  pack/unpack branch. An unknown mode only advances the cursor.
- `rt_mutex_lock` increments `lockCount` separately in the owned and newly-locked
  branches, so `*count` re-reads it after the join. Unlock returns
  RT_MUTEX_NOT_OWNED (901) and RT_MUTEX_NOT_LOCKED (902).
- rt_msg_util setters use `result = RT_INVALID_PARAM; if (buffer) {...; result = 0;}`.
  Getters keep `result` but return early for each null pointer. Two-byte setters store
  `buffer[0]` first in source; the scheduler emits the high byte first. The u4
  accessors walk the buffer with post-increments.

Types: `rt_pack.h` has the prototype `RT_PACK_BUFFER {begin, end, cursor, bitOffset,
lastError}`. `rt_mutex.h` has `RT_MUTEX`. The prototype names no mutex type, so its
fields (created byte 0x0, lockCount 0x4, ownerThread 0x8, platform semaphore 0xC)
come from retail accesses. Its 0x10 size is the highest observed offset, not a
verified sizeof (recorded in RECOVERED_TYPES.json).

`rt_pack_cstring` (0x01EAA3B8, 0x104) remains assembly. The best candidate is the
same size with 13 differing words: register allocation in its rollback tail, and the
ordering of the null-string error. The retail length is `(short)strnlen + 1`, formed
by `length = rt_strnlen(string, 0x7FFF); length++;`. The tail re-tests
`cursor[-1]` after restoring `cursor = start`. Candidate:
`build/medius-work/p_ax.c` (ignored).

`check_medius.py` now takes every compiled Medius object and merges only *defined*
symbols. A first version let an undefined reference in rt_pack.o shadow rt_strnlen's
definition. It requires all 30 functions exact and all six modules byte-identical.

Validation: serial split, forced build and `verify.py dl --split` exit 0. Every suite
passes; the placement audit reports 13,749 changed bytes, all in registered slots of
other libraries. Snapshot: 7,538 assembly, 1,086 compiled, 978 matching and 108
nonmatching slots. No ISO, emulator or gameplay test.

```sh
python3 TESTS/check_medius.py ../assets/dl/boot.elf build/boot_elf.elf \
  build/code/medius/rt_util/rt_memory.o build/code/medius/rt_util/rt_constraint.o \
  build/code/medius/rt_util/rt_string.o build/code/medius/rt_util/rt_mutex.o \
  build/code/medius/rt_util/rt_pack.o build/code/medius/rt_util/rt_msg_util.o
```

Next: rt_timebase (8; first map its globals at 0x00168BA4/0x00168BA8/0x00168BB0 and
the 0x001B2420 history block from dlglobals), then rt_circ_buf and rt_list_buf.


## rt_util batch 1 (2026-10-14)

**14 Medius functions compile to exact retail bytes (3 before this batch).** Three
`rt_util` modules are fully decompiled; only splitter fragments remain in assembly:

| Module | Functions | Retail range | Retained assembly |
| --- | ---: | --- | --- |
| rt_memory.c | 9/9 exact | 0x01EA94D0..0x01EA97D8 | `func_01EA9548` (4-byte fragment) |
| rt_constraint.c | 4/4 exact | 0x01EA8DF0..0x01EA8EC8 | `func_01EA8E68` (12-byte fragment + padding) |
| rt_string.c | 1/1 exact | 0x01EAB1B8..0x01EAB210 | none |

The two fragments sit between functions and contain stray delay-slot copies, like
the two retained SDK fragments; they are not functions. Medius source inventory:
14 of 1,462 INCLUDE_ASM entries replaced (0.96%).

**Compiler flags changed.** `MEDIUS_COMPILE_FLAGS` drops the `-falign-*` options and
uses SCE 2.96 default alignment (now identical to the SDK profile). Retail pads labels
that follow an unconditional branch to 8 bytes with a `nop` (`rt_memory_allocate`,
`rt_memory_allocate_init_zero`, `rt_memory_align_alloc`); `-falign-jumps=1` removes
that padding. The three previously matched functions also match with default
alignment. `rt_strnlen` and its 4-`nop` short loop, unmatched in the original probe,
now match with default alignment too.

Source-shape findings:

- Size types follow the widening instructions. `rt_memory_allocate(_init_zero)` take a
  64-bit `unsigned long` size; `malloc`/`memset` and the aligned functions use 32-bit
  sizes, so callers truncate with `dsll32`/`dsra32` and widen with `dsrl32`.
- `rt_memory_allocate` tests `!gpfMallocCallback` first, like `rt_memory_free`.
- `rt_memory_align_alloc` returns through one `result`
  (`if (!result) result = rt_memory_get_aligned_address(...)`); a direct `return`
  becomes a tail call that retail does not have.
- `rt_memory_align_alloc_init_zero` uses `result = RT_MEMORY_ALLOC_ERROR` and
  `if (memory && size) {...}`; `rt_memory_allocate_init_zero` uses plain early returns.
- `rt_strnlen` initialises `end = s + n` in its declaration; retail computes it in the
  null check's delay slot.

Types and globals (prototype names from dltypes.txt/dlglobals.txt, offsets confirmed
by retail accesses; EE layout checks added to RECOVERED_TYPES.json):

- `rt_memory.h`: `RT_MEMORY_ALIGNED { pAlloc; pUse; }`, `RT_MEMORY_ALLOC_ERROR` (100).
- `rt_constraint.h`: `RT_U1BYTE_CONSTRAINT`, `RT_4BYTE_CONSTRAINT`,
  `RT_U4BYTE_CONSTRAINT` (`lowVal`, `highVal`), `RT_CSTRING_CONSTRAINT`
  (`minSize`, `maxSize`).
- `rt_string.h`: `rt_strnlen`.
- `gpfReallocCallback` = 0x001681A8 (mapped in GLOBAL_VARIABLES.csv): the prototype
  declares it between the malloc (0x1681A4) and free (0x1681AC) callbacks, and
  retail `rt_memory_register_another_callback` stores its argument there.

Placement: `decompiled_functions.yaml` registers object bounds and slots for
rt_constraint and rt_string and all 14 entry addresses; both objects joined
`MEDIUS_OBJECTS`. Since D09, unregistered code sections are discarded, so a missing
slot fails the link (observed and fixed during this batch).

Validation (serial split, forced build, `verify.py dl --split`, exit 0):
`check_medius.py` (all 14 functions exact at their addresses; rt_memory,
rt_constraint and rt_string modules byte-identical including retained assembly),
placement/outside-slot audit (13,749 changed bytes, all in registered slots), 807
global addresses, 1,974 layout checks across 222 types, and every other suite pass.
Strict comparison is NONMATCH only from other libraries' registered nonmatching
replacements. Project snapshot: 7,554 assembly, 1,070 compiled, 962 matching and
108 nonmatching slots. No ISO, emulator or gameplay test.

```sh
python3 TESTS/check_medius.py ../assets/dl/boot.elf build/boot_elf.elf \
  build/code/medius/rt_util/rt_memory.o build/code/medius/rt_util/rt_constraint.o \
  build/code/medius/rt_util/rt_string.o
```

Next candidates in rt_util: rt_pack (5), rt_mutex (5), rt_msg_util (8), rt_timebase (8).

## Compiler investigation

## Result (2026-10-13)

The strongest **tested** candidate is Sony SCE `ee-gcc 2.96-ee-001003-1`
with its bundled `GNU assembler 2.10-ee-001003-1`. Three recovered memory
functions now compile to all 184 original bytes, including relocated calls and
global references. This establishes a useful Medius toolchain, not the historical
compiler identity or a guarantee that every Medius component uses the same build.

Target: `src/games/dl`, USA retail `SCUS_974.65`, reference
`src/games/assets/dl/boot.elf`, SHA-256
`ffbdb083ed3682c20dede63219a5d228c3b0fd9c9d236f0864b2faee334f05c7`.
The initial Medius source inventory was 84 C files / 1,462 INCLUDE_ASM entries.
This batch replaces three; 1,459 remain. **Function progress: 3/1,462 = 0.21% decompiled and byte-matching.** Count only actual INCLUDE_ASM invocations, excluding macro definitions. Retained original assembly is not counted as decompiled progress.

## Controlled comparison

The same four C bodies were compiled at `-O1`, `-O2`, `-Os`, and `-O3`, with
`-G0`, no builtin substitution, four-byte function alignment, and one-byte
loop/jump/label alignment. Each compiler used its bundled assembler. Objects
were linked at retail addresses and compared to the original ELF's PT_LOAD
bytes without relocation masks. The fourth probe, `rt_strnlen`, remains
unmatched and is not integrated.

| Compiler | O1 | O2 | Os | O3 |
| --- | ---: | ---: | ---: | ---: |
| SCE 2.96-ee-001003-1 | 0/4 | **3/4** | **3/4** | **3/4** |
| SCE 3.2-ee-040921 | 0/4 | 0/4 | 0/4 | 0/4 |
| ps2dev GCC 3.2.3 | 0/4 | 1/4 | 1/4 | 0/4 |

The ps2dev match is only callback registration. The probes do not distinguish
O2 from Os/O3 for the three matching functions; O2 is the working selection.
Other Sony versions and SN/ProDG were not tested. SVO3's compiler findings
motivated the comparison, but Medius was measured independently.

Use default split-address optimization. SVO3's `-mno-split-addresses` failed to
reproduce the Medius memory probes during the initial comparison. The dedicated
`MEDIUS_COMPILE_FLAGS` preserve the winning settings:

```text
-G0 -O2 -fno-builtin -fno-common -ffunction-sections
-falign-functions=4 -falign-loops=1 -falign-jumps=1 -falign-labels=1
```

Assembler flags are `-EL -G0 -g -Icode/include`. The existing `ee-gcc296`
installation/stat shim is reused. Only `medius/rt_util/rt_memory.o` currently
uses the Medius rule; add further objects after their replacements are verified.
Other libraries' compiler rules are preserved.

## Integrated functions

| Function | Retail entry | Exact bytes |
| --- | --- | ---: |
| rt_memory_free | 0x01EA95C0 | 88 |
| rt_memory_register_callbacks | 0x01EA9768 | 24 |
| rt_memory_get_aligned_address | 0x01EA9790 | 72 |

Source ownership is `code/medius/rt_util/rt_memory.c`. Retail Ghidra and split
instructions were used together. Existing callback storage stays at its mapped
retail addresses; no duplicate globals are allocated. Null handling, callback
store order, unsigned-short alignment, and the retail error return (100) are
preserved. `rt_memory_free` expects a valid pointer-to-pointer, as retail does.

The manifest places both retained assembly and compiled functions at their
original addresses. The two existing trailing nops around 0x01EA9544 and
0x01EA954C are retained within their assembly slots. No original instructions
are substituted into the C implementations.

## Verification and limits

An isolated source snapshot in `projectryno-medius-probe` at
`/tmp/medius-integration` was split and built separately from the active SVO3
checkout. Its existing `RTCommSock.cpp` included `DnsCache.h` while the file was
`DNSCache.h`; a snapshot-only symlink supplied that spelling for the Linux build.
No SVO3 source fix was applied to the user's checkout. Absolute source paths were
rewritten only in the snapshot to keep INCLUDE_ASM reads isolated.

- `check_medius.py`: all three are real compiled function definitions at their
  retail addresses, with exact sizes and bytes. All 776 bytes of the containing
  rt_memory module match retail, including retained assembly.
- `check_main_elf.py`: placement/runtime-header/outside-slot audit passes.
- Strict comparison against the pre-Medius baseline: zero changed loaded bytes
  and identical runtime headers.
- Strict comparison against retail: **NONMATCH**, with 34,164 pre-existing
  differences (5,130 main + 29,034 network) in this isolated snapshot. The Medius
  additions introduce none. This is not a matching whole game.
- No ISO packaging, emulator, gameplay, or separate runtime behavior test was run.

Concurrent SVO3 work can change whole-project totals. These counts describe the
saved snapshot, not later builds. The main FUNCTIONS.csv/SUMMARY.json are not
regenerated from this older snapshot over concurrent work; Medius progress and
per-function research notes are recorded separately here.

## Reproduce

The fixed probe source is `dl/TESTS/medius_compiler_probes.c`; the script is
`tools/medius_compiler_probe.py`. Full results, executable SHA-256 fingerprints,
compiler/assembler version output, and source/reference hashes are preserved in
[MEDIUS_COMPILER_RESULTS.json](MEDIUS_COMPILER_RESULTS.json).

Inside the Linux build environment:

```sh
python3 /ProjectRYNO/tools/medius_compiler_probe.py \
  --output /ProjectRYNO/dl/build/medius-compiler-results \
  --shim /opt/ee-gcc2.96/ee296_statshim.so \
  --compiler sony296 /opt/ee-gcc2.96/bin/ee-gcc /opt/ee-gcc2.96/ee/bin/as \
  --compiler ps2dev323 /opt/ps2dev/ee/bin/ee-gcc /opt/ps2dev/ee/bin/ee-as
```

Add `--compiler sony32 PATH/bin/ee-gcc PATH/ee/bin/as` for the archived Sony
3.2 toolchain. Compiler archives are local tools and are not committed. The
working experiment has that toolchain at `/probe/sony32` in the probe container.
After splitting and rebuilding the game, run from `dl`:

```sh
python3 TESTS/check_medius.py ../assets/dl/boot.elf build/boot_elf.elf \
  build/code/medius/rt_util/rt_memory.o
python3 TESTS/check_main_elf.py ../assets/dl/boot.elf build/boot_elf.elf \
  build/code/game/boot.o
python3 ../tools/compare_elf.py ../assets/dl/boot.elf build/boot_elf.elf
```

Ignored experiment artifacts and integration logs are under
`dl/build/medius_compiler_probe/`. The next useful work is to recover the remaining
memory functions and improve the strnlen probe, then test another Medius component
before expanding the compiler rule across the library.

## Type recovery

See [Medius type placement](../types/MEDIUS_TYPES.md) and its 85-header inventory
for dltypes.txt ownership, proposed header locations, and validation requirements.
