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

These real functions are set aside and stay as retained assembly (`INCLUDE_ASM`), so
every module is still byte-identical to retail. Numbers are differing words against
retail for the best candidate so far. Pick them up from here; the shapes already tried
are in the linked notes. One-instruction padding fragments (`func_XXXXXXXX`) are not
real functions and are not listed.

| Module | Function | Best | Blocker / notes |
| --- | --- | --- | --- |
| rt_circ_buf | free, use, copy, normalize_with_buf | 16 to 28 | free/use: right size with the batch 19 shape (16 words); retail stores the new position after a `beql`, gcc uses `movz` and hoists the `nUsed` load. See [MEDIUS_OPEN_PATTERN.md](MEDIUS_OPEN_PATTERN.md) |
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
| rt_crypt | KM_GetSymmetricKey, KM_CopyKeys, KM_Cleanup, KM_Create | 17, 32, 42, 57 | result-variable/branch layout; Ghidra's shapes and early returns tried |
| rt_crypt | rt_crypt_resolve_interface, KM_DigiSign, KM_DigiVerify, KM_Encrypt, KM_Encrypt2, KM_Decrypt, KM_Decrypt2, GetSoftwareKeyPair | - | not attempted |
| LargeInt | lintIncrement | 18 | retail jumps to the loop test first (no rotated copy); `for`, `while`, pointer and index forms tried (batch 10) |
| LargeInt | QRMOD | 46 | block order of the subtract/shift branches; both orders tried |
| LargeInt | EMOD, EMODM | - | not attempted: many PS2 assembly helpers (`MULT`, `XMOD`, `MontPro`) and `__assert` strings in rodata |
| DmeMetrics | MetricsEvent | 37 | retail keeps a `sltiu <2` range check before `== 1` (a `switch`?) and copies the 12-byte record with unaligned `ldl/lwl`. It builds `NetLatencyMetricsDataArgs` with `LatencyMin`/`LatencyMax` swapped and calls the `LatencyMetrics` pair at 0x00167F80 |
| rt_lanmessage | LANTextMessageHandler, LANRawMessageHandler | - | not attempted: 0xA8-byte message copy, then a `gLANMessage` callback |
| MediusDMetaType | create, getThisField | - | not attempted |
| rt_parse | rt_parse_initialize, register | 20 (register) | register: right size; retail copies the old count (`move a3,a0`) and stores `*pMessageType` after the `mult` (`build/medius-work/claude/r2.c`, batch 19) |
| rt_parse | rt_parse_execute, fragment handling, timeout, find_frag_msg | - | not attempted |
| DmeList | NetGenerateClientList, NetGenerateJoinedClientList | 12, ~33 | single exit (`result = NetErrorInvalidArg; if (h && list) { ... result = NetErrorNone; }`) leaves only a s0/s1 swap between the handle and the strength-reduced loop pointer (`build/medius-work/cl5.c`); an explicit pointer walk is worse (batch 13) |
| MediusDList_shared | MediusDListSubscribePack | 36 | `\|\|` chain and ternary tail both tried (batch 11) |
| DmeAddress | StringAddressToNetAddress, NetIAddressToStringAddress | 12, 32 | String: `pAddress` and `Type` swap s1/s2 (equal global-alloc priority; the lower pseudo wins). NetI: retail leaves `nop` in both `jal rt_comm_linkaddress_tostr` delay slots and keeps the error in v0 (batch 12; best tries in `build/medius-work/dad_best_partial.c`) |
| DmeToken | HostProcessTokenMessage; TokenNotifyEvent, TokenHostEvent, TokenEvent | 25; - | HostProcessTokenMessage: Ghidra's shared-tail shape (`build/medius-work/tk_hptm_best.c`) is the right size, only registers differ; `tk_h9.c` (74) has retail's global registers but case 1 is not cross-jumped. The others not attempted (batch 13) |
| sequence, vsequence | GetSequenceData; AddVSequence; GetVDataBytes, GetVSequenceData | 69; 37; - | AddVSequence does use a block pointer (`avseq2.c`): register choice and one unfilled delay slot remain. GetSequenceData is a first draft (batch 13) |
| MediusClient | MediusGetUniverseInformation, MediusSessionBegin | 2, 3 | GetUniverseInformation: retail stores UA[56] before FP[56] (FP in the `jal` delay slot); 240 more orderings and pointer temps tried. SessionBegin: the request byte store may alias the globals, so `sb` first lets GCC hoist the struct-copy loads (42+ words) (batch 13; `mc2_uv_a.c`, `mc2_sb1.c`) |
| MediusClient | MediusAccountLogout, MediusJoinGame, MediusAccountLoginInternal | - | not attempted: billing paths with `printf`, struct copies into 0x001B78E0, NetResolveAddr in JoinGame |
| MediusDType | getFieldId___dupe2; createMask, create___dupe2 | 12; - | retail keeps the 0xFFFF default in v0 and loads straight into it; createMask is varargs with qsort (batch 13) |
| MediusDArgList | FindFirstFieldId_; flush, pushRowData, FlushField_, popField, pushField, popRowData, popFieldData | 17; - | `li v1,-1` scheduled into an earlier delay slot (batch 13) |
| DmeObject | NetRegisterStructure; NetCreateObject, NetObjectField | 4; - | first two arguments land in s1/s0 instead of s0/s1 (batch 13) |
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
- It never uses branch-likely and keeps copies that 2.96 drops.
- None of ee-gcc 2.96/3.2.3, 2.9-990721, 2.9-991111 or SN 2.95.3 reproduces it at any level
  tried.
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
