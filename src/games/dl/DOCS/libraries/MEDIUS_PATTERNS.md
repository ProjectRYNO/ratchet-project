# Medius C-shape cookbook

Maps retail MIPS signatures to the C shape that makes ee-gcc 2.96 (`-O2 -G0`) emit them.
Every example is an exact match in `code/medius/` unless marked otherwise. Retail asm for a
function is `code/asm/nonmatchings/medius/<module path>/<function>.s`. Background and the
history of each find is in [MEDIUS.md](MEDIUS.md); the one unsolved family with its own note is
[MEDIUS_OPEN_PATTERN.md](MEDIUS_OPEN_PATTERN.md).

## How to use

1. Read the retail `.s` and find the signature that looks like your problem (a branch shape,
   a register that is off, a store order).
2. Find the entry below with the same signature and copy its C shape.
3. Try shapes one at a time and compare words. Do not combine five changes at once.
4. Check the real link, not only the probe: the probe masks relocations, so two stores to
   different globals can swap unnoticed. `build/medius-work/claude/b42_relorder.py` tries every
   order of a group of statements against the relocation symbols.
5. Probe inside the module, with the already-matched callees above the function. Branch-likely
   choices depend on that (see entry 13).

Reading the `.s` files: `daddu rd,rs,$0` is `move`. `addiu rd,$0,N` is `li`. A `nonmatching`
header line is only the splitter's marker. Delay-slot instructions are indented one space less.
Paths below are relative to `code/medius/`.

Entry format: asm signature, then the C shape, then the shape that does not work, then examples.

## 1. Control flow and returns

### 1.1 One result variable, one return, `else if` chain
- Asm: every branch of the chain jumps to one shared epilogue (`beqz s1,.Lend` repeated, result
  kept in an s register, `or s5,v0,a0` in the delay slot).
- C: `nResult` set in each arm of an `else if` chain; a single `return nResult;`.
- Not: early `return` in each arm. gcc folds the result to a constant 0 and merges the two RC
  paths differently.
- Example: `rt_crypt/src/rt_crypt.c:KM_Encrypt` (special ids 0xFFFE/0xFFFD return early first,
  the rest sits under `if (pKeyChain || nID == 0xFFFF)`).

### 1.2 Server flag test: `!(x & 0x80000000)`
- Asm: `lw a0,0x10(s0)` then `bltz a0,.Lskip`.
- C: `if (id == 0xFFFFFFFF || !(id & 0x80000000))`.
- Not: `(int)id >= 0`.
- Example: `rt_crypt/src/rt_crypt.c:KM_Encrypt` (`bltz $4` after `lw $4,0x10($16)`).

### 1.3 Separate early return per null check
- Asm: the error constant is loaded once before the first branch (`addiu v0,zero,-0x15` in a
  prologue slot); the second null test is `beql` with `ld s0` in its slot; the last call is a
  tail `j`.
- C: two lines, `if (msg == 0) return -0x15;` and `if (req == 0) return -0x15;`, then
  `return send(msg, req);`.
- Not: `if (!a || !b) return -0x15;` (loses the hoisted load or the tail call).
- Example: `MediusMessage/src/MediusMessage.c:sendRequest`.

### 1.4 Preset result, nested ifs, one return
- Asm: `li v0,2` sits in the delay slot of the first `beqz` (or above it) and survives to the
  exit.
- C: `int result = RT_INVALID_PARAM; if (a) { ... result = ...; } return result;`.
  A zero result is set last inside the success path.
- Not: `return 2;` in an else branch.
- Examples: `rt_util/rt_time.c:rt_time_calc_diff` (`int result = 2;`, early `return 0` inside the
  nest), `rt_util/rt_time.c:rt_time_get_base_diff`
  (`if (rtTimeInitialized || (result = rt_time_initialize()) == 0)`).

### 1.5 Success path first, failure return last
- Asm: the out-value is loaded into `v0` and compared there (`lw v0,0(sp); sltu v0,v0,a2;
  bnez v0,.Lfail`).
- C: `if (avail >= size) { ...; return 0; } return RT_CIRC_BUF_ERROR;`. Test getters positively,
  put the error return last.
- Not: `if (avail < size) return ERROR;` first (the compare lands in `v1`).
- Examples: `rt_util/rt_circ_buf.c:rt_circ_buf_store`, `rt_circ_buf_get_used_nowrap`
  (`if (buffer->nUsed) { ... } else { *used = 0; }`).

### 1.6 Out-value compared in v0: test it only positively
- Asm: `lw v0,0x10(sp); beql v0,zero,.Lret; move v0,zero` (the `bReceived` flag lives in `v0`).
- C: `do { r = f(&bReceived); if (r) return r; if (bReceived) { if (cb) cb(...); } } while (bReceived);`.
  `if (!bReceived) break;` also works.
- Not: `if (!bReceived) return 0;` (the flag goes to `v1`, 8 words off).
- Example: `rt_comm/src/rt_comm.c:rt_comm_echo_update` (`SeqNum` is cleared before `bReceived`).

### 1.7 `&&` chain, then `return 1; return 0;`
- Asm: every test has its own `move v0,zero` delay slot, ending with `li v0,1` in the last slot.
- C: `if (a && a->x && a->y && (unsigned)a->t < MAX) { return 1; } return 0;`.
- Not: separate early returns (they fold into one `sltiu`).
- Example: `rt_comm/src/rt_comm.c:rt_comm_is_valid_channel`.

### 1.8 Put the fall-through branch first in source
- Asm: the "usual" case is the straight-line code after the first branch.
- C: `if (!pKeyChain || IsNullRCKey(pKeyChain->pPeerKey)) { clear; return -1; }` before the
  success code; `if (gpKeyMaster) { link } else { first }`.
- Example: `rt_crypt/src/rt_crypt.c:KM_GetSymmetricKey` (`beqz s0` then `beql s1,zero`).

### 1.9 Nested null checks with a repeated `return 0`
- Asm: several `beqz ... daddu v0,zero,zero` exits, not one shared exit.
- C: `if (p != 0) { if (p->X != 0) { ... return 0; } return 0; } return 2;`. One combined range
  test `idx >= p->MaxPeers || idx == 0xFFFE`.
- Example: `rt_udp/src/rt_p2p.c:rt_p2p_quit_all_overlays`.

### 1.10 Guards that each set an error
- Asm: one `lw` per guard, in the order written (`end` before `cursor`).
- C: separate `if`s that each assign `lastError`; write `buffer->end <= buffer->cursor` in that
  operand order.
- Not: merging the guards with `||` (changes branch layout).
- Example: `rt_util/rt_pack.c:rt_pack_1byte`.

### 1.11 Store in both branches
- Asm: the same `sw` appears in the taken and the fall-through block.
- C: `if (c) { f(); pSSL->eState = 0x31; } else { pSSL->eState = 0x31; }`.
- Not: one shared store after the `if`.
- Example: `rt_ssl/src/SSLLib.c:ParseAlertMsg`. Same idea: `ServiceTransaction_` writes
  `pendingRequestId = 0` in both branches.

### 1.12 `if/else` assignment instead of `|=`, and `if/else` flag set
- Asm: `andi` plus `sltu` for a flag, or separate `li` in each arm.
- C: `if (x & 1) b = 1; else b = 0;`. `(x & 1) != 0` folds to a bare `and`.
- Example: documented for `NetISendMessage` and the flag tests in `dme_client/src/DmeLocal.c`.

## 2. Branch-likely and delay slots

### 2.1 Annulled slot holds the first instruction of the target
- Asm: `beql v0,zero,.Lelse` with `sw zero,0(a1)` in the slot; the target block starts right
  after it.
- C: nothing special; this is the normal result of `if (x) {...} else { *used = 0; }` when the
  `else` block starts with a simple store.
- Example: `rt_util/rt_circ_buf.c:rt_circ_buf_get_used_nowrap` (`beql ...; sw $0,0x0($5)`).

### 2.2 Retail has a plain `bnez` where your build has `bnezl`
- Asm: plain `beqz`/`bnez` with the work in the slot.
- Cause: gcc treats `v0`/`v1` as live across a `jal` to a function it has not compiled yet in
  that file. A slot that needs `v0`/`v1` is then annulled and the branch turns likely.
- C: compile (or paste above the function) the callees that retail's module already has.
  A callee kept as `INCLUDE_ASM` counts as not compiled.
- Examples: `rt_udp/src/rt_udp.c:rt_udp_is_duplicate_packet`,
  `rt_util/rt_token.c:rt_token_list_grant_ownership`, `rt_comm/src/ps2/scei/rt_comm_platform.c:rt_comm_platform_get_dns_servers`.
  `rt_circ_buf_normalize_with_buf` (unmatched) needs `rt_circ_buf_copy` compiled first.

### 2.3 `bnel`/`beql` forced by an early return in the middle
- Asm: `bnel v0,zero,.Lret` with `ld s0,0(sp)` (an epilogue load) in the slot.
- Meaning: gcc moved the first epilogue instruction into the slot of the early-exit branch.
  It is how `if (!ptr) return X;` looks in a function with saved registers.
- Example: `MediusMessage/src/MediusMessage.c:sendRequest`.

## 3. Loops

### 3.1 `do { } while (cond)` for a loop with no entry test
- Asm: the loop body is entered directly; the test is at the bottom (`sltiu v0,s4,0x100;
  bnez v0,.Lbody`).
- C: `i = 1; do { ... i++; pName++; } while (i < 256);`. Use a full-width counter that is
  masked only where it is passed.
- Not: `for (i = 1; i < 256; i++)` (adds a jump to the test).
- Example: `rt_comm/src/rt_comm.c:rt_comm_generate_lookup_query`.

### 3.2 `goto` into the loop test
- Asm: a `b .Ltest` before the loop; the test sits after the body; no rotated copy of the test.
- C: `i = 0; goto test; loop: ...; i++; test: if (i < n) goto loop;`.
- Not: `for`/`while`, which gcc 2.96 rotates or strength-reduces.
- Example: `rt_udp/src/rt_p2p.c:rt_p2p_quit_all_overlays` (`b .L01EB89B8` into the test).

### 3.3 Index arrays inside the expression
- Asm: `sll`, then `addu base,idx` (operands in that order), no separate element pointer.
- C: `pTokenSystem->p_token_info_array[tokenID].ownerID` written out at every use.
- Not: a local `RT_TOKEN_DATA *` (via `&a[i]`, `a + i` or a copied base). It swaps the `addu`
  operands. Only hand-written `(tokenID << 2) + base` also matches.
- Example: `rt_util/rt_token.c:rt_token_remove_ownership`.

### 3.4 Post-increment byte reads
- Asm: `lbu t,0(s0); addiu s0,s0,1` repeated, with the shift and add after the last read.
- C: `nLength = *pMsg++; nLength <<= 8; nLength += *pMsg++;`.
- Not: `(pMsg[0] << 8) | pMsg[1]` with one pointer bump.
- Example: `rt_ssl/src/SSLLib.c:ParseServerMsg` (`sll $6,$6,8` then `addu $6,$6,$2`).

### 3.5 Multiply by ten as shift and add
- Asm: `sll r,r,1; sll t,r,2; addu r,r,t; addu r,r,digit`.
- C: `octet <<= 1; octet += octet << 2; octet += c - '0';`.
- Not: `octet * 10 + c - '0'` (gcc emits a different add order).
- Example: `rt_util/rt_ip.c:rt_ip_string2ip`.

### 3.6 Duplicated tails get cross-jumped
- Asm: one `pool_free` call reached from two branches (`b .Lcommon`).
- C: write the whole tail (`unlink; nBufUsed -= ...; pool_free(...); return 0;`) in the head
  branch and again inside the search loop. gcc merges them.
- Not: one shared tail through `break` or `goto` (the pool argument loads after the stores,
  9 words off).
- Example: `rt_util/rt_list_buf.c:rt_list_buf_remove`.

### 3.7 Two-byte values written byte by byte
- Asm: `lbu a,3(a0); lbu b,2(a0); sb a,1(sp); sb b,0(sp); lhu v0,0(sp)`.
- C: `((RT_U1BYTE *)&SeqId)[0] = hdr->Seq.b[0]; ((RT_U1BYTE *)&SeqId)[1] = hdr->Seq.b[1];`.
  gcc emits the stores in reverse; source order is index order.
- Not: a union (shifts and ors).
- Examples: `rt_udp/src/rt_udp.c:rt_udp_get_sequence_id`; the same local-copy trick with a
  `volatile` cast in `rt_udp_is_duplicate_packet`.

### 3.8 Loop counter type decides the compare
- Asm: `sltiu` for the bound.
- C: declare the counter `unsigned` (or cast to `RT_U4BYTE`).
- Examples: `rt_comm/src/rt_comm.c:rt_comm_generate_lookup_query` (`sltiu v0,s4,0x100`),
  `rt_comm/src/rt_comm.c:rt_comm_is_valid_channel` (`sltiu v1,v1,4`).

### 3.9 Reuse one counter for two loops
- Asm: a later loop keeps its counter, pointer walkers and a local's address in s registers
  rotated by one from retail (s4/s1/s2/s3 for retail s1/s2/s3/s4), while every opcode matches.
- C: use the earlier loop's counter variable again instead of declaring a new one.
- Does not work: a second `int i` for the second loop.
- Example (near miss, frame still off): `build/medius-work/claude/b44_slj.c`,
  rt_udp_send_list (copy loop and connection loop both use `j`).

## 4. Switch and jump tables

### 4.1 Switch on an unsigned value
- Asm: `sltiu v0,a1,N; beqz v0,.Ldefault; sll v0,a1,2; lui v1,%hi(jtbl); addu; lw; jr`.
- C: `switch (Reason)` with `unsigned int Reason`. A signed switch adds a lower-bound test.
- Examples: `dme_client/src/DmeLocal.c:MapMsgClientFailureReason`,
  `rt_udp/src/rt_p2p.c:rt_udp_event_cb` (`sltiu v0,s2,6`).

### 4.2 Case bodies in retail block order, not numeric order
- Asm: the blocks follow the jump-table targets in memory order.
- C: write the case bodies in the order retail lays them out: `case 0xE0, 0x80, 0x60, 0x20,
  0x40, 0x0, default` in KM_Decrypt; `case 4` before `case 3` in rt_udp_event_cb; `case 1` last
  in MapMsgClientFailureReason.
- Examples: `rt_crypt/src/rt_crypt.c:KM_Decrypt`, `rt_udp/src/rt_p2p.c:rt_udp_event_cb`,
  `dme_client/src/DmeLocal.c:MapMsgClientFailureReason`.

### 4.3 Sparse switch compiles to a decision tree
- Asm: `ori v0,zero,0xC35C; beq a0,v0,...; sltu; bnez` binary-search tree, no table.
- C: a `switch` on the value cast to `unsigned int`, every case ending in `break`, the result
  stored once after the switch. A group such as `case 0xCB21: case 0xCB22:` moves the root.
- Example: `dme_client/src/DmeLocal.c:NetMapRtError` (root at 0xC35C).

### 4.4 Switch that jumps to one failure label
- Asm: two or three tiny exit blocks with `jr ra; daddu v0,zero,zero`, not one shared exit.
- C: `switch (a) { case 3: case 6: break; case 4: case 5: if (level < 2) goto fail; break;
  default: goto fail; } return 1; fail: return 0;`.
- Not: `return 0;` written in each arm.
- Example: `MediusDList/src/MediusDList.c:ActionValid_`.

### 4.5 A switch with two real cases collapses; list the empty cases
- Asm: a jump table where most entries point at the same exit.
- C: list the empty cases (`case 0: case 1: case 2: case 4:`) next to the real ones. Without
  them gcc builds an if-chain.
- Example: documented for `dme_client/src/DmeMessage.c:UpdateClientStatusPacketHandler`
  (still unmatched); `rt_udp/src/rt_p2p.c:rt_udp_event_cb` lists every case.

### 4.6 Out-of-range enum values as cases
- Asm: the table is indexed from 0 with no subtract.
- C: add the out-of-range enum values (`NetAddressNone`, `NetAddressTypeBinaryNATServices`) as
  cases beside `default`.
- Example: `dme_client/src/DmeAddress.c` (the address-type switches).

### 4.7 Second switch only on success
- Asm: `bnez nError,.Lend` between the two jump tables.
- C: `switch (nCipher) { ... } if (!nError) { switch (cType) { ... } }`.
- Example: `rt_ssl/src/SSLLib.c:ParseServerMsg`.

## 5. Register allocation

### 5.1 Which parameter gets which s register
- Asm: prologue `sd s0..sN` ascending; copies `daddu sX,aY,$0` in an order set by priority.
- Rule: gcc ranks by use count and live range. On a tie the lower pseudo number wins, which is
  the earlier declared variable or earlier parameter. So the declaration order of locals and the
  order they are first assigned decides s0/s1 swaps.
- Example: `rt_util/rt_circ_buf.c:rt_circ_buf_store` (`s0=buffer, s3=source, s2=size`).
  `dme_client/src/DmeAddress.c:StringAddressToNetAddress` shows the tie it cannot yet break.

### 5.2 Parameters not copied when no call crosses their live range
- Asm: parameters stay in `a0..a2`; no `sd s0` at all.
- C: keep the function call-free on the hot path, or make the call a tail call.
- Example: `rt_udp/src/rt_p2p.c:rt_p2p_set_peer_update_bit` (only `andi a1,a1,0xFFFF`).

### 5.3 Address-taken local is reloaded after every store
- Asm: `jal rt_memory_allocate` with `daddu a0,sp,$0`, then `lw a0,0(sp)`.
- C: allocate into a separate `void *pMem` and copy it into a typed pointer (`pKeyChain = pMem;`).
  Free through a copy assigned before the null check.
- Not: passing `&pKeyChain` directly (reloaded after each store).
- Examples: `rt_crypt/src/rt_crypt.c:NewKeyChain`, `DeleteKeyChain`.

### 5.4 Read a field into a local once
- Asm: one `lw` feeds several uses.
- C: `last = pKeyMaster->pLast;` once (`AppendKeyChain`); `ip = TargetIP.Addr[0];` at the top for a
  by-value 64-bit link address (`rt_comm_platform_send_to`: `RT_IP ip = DestAddr.Addr[0];`).
- Example: `rt_crypt/src/rt_crypt.c:AppendKeyChain`.

### 5.5 Load a function pointer once, call it twice
- Asm: `lw s1,0x1C(s0)` before the first `jalr s1`, reused for the second.
- C: `gos = MediusMessage_I.getObjectSize; gos(0); ... gos(0);`.
- Example: `MediusMessage/src/MediusMessage.c:sendResult`.

### 5.6 Interface call result must have the right type
- Asm: `lw v0,0x14(v1); jalr v0` and the result consumed (or not) by the next instruction.
- C: declare the slot `int (*)()` when retail uses the result; `void (*)()` when it does not.
  A `void` slot where retail returns `int` shifts temporaries.
- Examples: `StreamMedia/src/StreamMedia.c:NetStreamMediaGetMyPeerIndex`,
  `dme_client/src/DmeLocal.c:p2p_peer_update_cb`.

### 5.7 Prototypes change register choice
- Asm: `lui v1` where retail has `lui v0`, or an extra copy.
- C: declare each callee with its real return type (`rt_msg_set_u2byte` returns `int`,
  `rt_time_get_time_stamp` returns `int`, `NetIRegParseMessage` returns `int`). Declare every
  function the module calls; an implicit declaration changes the temporaries.
- Example: `rt_util/rt_token.c:rt_token_build_token_msg`.

## 6. Constants and globals

### 6.1 Store order of consecutive global stores
- Asm: `lui a,%hi(g+0x188); lui b,%hi(g2+0x188); sw a1,%lo(g)(a); ...; sw a2,%lo(g2)(b)` with
  the second store in a delay slot.
- C: for request wrappers, store the callback (`gMediusFunctionPointers[i]`) first, then the
  user data (`gUserArguments[i]`). The reverse leaves 2 words different.
- Examples: `MediusClientLibrary/src/MediusClans.c:MediusClanLadderList`,
  `MediusClientLibrary/src/MediusClient.c:MediusAccountLogout`.

### 6.2 Zero stores rotate
- Asm: `sw zero,0xC(a0); ...; sw zero,0(a0); sw zero,4(a0)` (last field first).
- C: write the stores in struct order `nStartPos, nEndPos, nUsed`; gcc emits `nUsed` first.
  `destroy` and `create` follow the same rule.
- Example: `rt_util/rt_circ_buf.c:rt_circ_buf_clear`.

### 6.3 Store order follows struct order, or an exact permutation
- Asm: stores are in an order that is neither source nor reverse.
- C: try struct (offset) order first. Examples of orders that matched: `SendBufferSize` then
  `RecvBufferSize`; `maxCount` then `initCount`; `MSecsWhenAquired` last; `bDefaultSet` last;
  `construct` with `fieldMask` first. Use a permutation search for the rest.
- Examples: `dme_client/src/DmeLocal.c:NetSetDefaultConnectParams`,
  `dme_client/src/DmeObjectMessage.c:DataStreamUpdatePacketHandler` (`Field14, Type, bFlag5,
  Field18, Field1C, Field1, bHasBuffer, Field20, BufferComplete, Field28`).

### 6.4 Hoisted `lui` held in an s register
- Asm: `lui s2,%hi(str); lui s5,%hi(flag)` above the first `jal printf`; the `%lo` half is used
  after each call.
- Meaning: a global or string used before and after a call gets its `lui` hoisted. No source
  change is needed; it tells you the source reads the global on both sides of the call.
- Example: `MediusClientLibrary/src/MediusClient.c:MediusAccountLogout`.

### 6.5 Enum type controls store order
- Asm: `sw v0,0x454(s0)` (connection) before `sw v0,4(sp)` (callback data) or the other way.
- C: the field must be the real enum (`NetConnectStatus`), not `int`, or gcc keeps the two stores
  in the wrong order whatever the source order.
- Example: `dme_client/src/DmeLocal.c:MsgClientDisconnectCallback`.

### 6.6 Shift counts are masked by hardware
- Asm: `sllv v0,v0,a1` with no `andi 0x1F`.
- C: `pI->data[nBit >> 5] |= 1 << nBit;` with no explicit `& 31`.
- Example: `rt_crypt/src/LargeInt.c:lintSetBit`.

### 6.7 `nor` + `srlv` mask
- Asm: `nor v1,zero,a1; addiu v0,zero,-1; srlv v0,v0,v1`.
- C: `0xFFFFFFFF >> (31 - fieldId)` with the masked input kept in its own variable.
- Example: `MediusDList/src/MediusDType.c:_findFieldIndex`.

### 6.8 Clamp written as a compare plus store
- Asm: `sltiu v0,v0,0x64; bnez v0,.L; sw zero,0x18(a3)`.
- C: `if ((unsigned int)req->StatIndex >= 100) req->StatIndex = 0;`.
- Example: `MediusClientLibrary/src/MediusClans.c:MediusClanLadderList`.

### 6.9 Jump tables and strings need their own rodata slot
- Asm: link fails on a discarded `.rodata` section, or the table moves.
- Action: register each table or string block in `config/decompiled_functions.yaml`
  (object, function, section, start, end of the entries, not the padding).
- Example: `dme_client/src/DmeLocal.c:MapMsgClientFailureReason` (`jtbl_00195E40`).

## 7. Struct copies and unaligned access

### 7.1 Struct assignment: alignment test, `ld`/`sd` loop, `ldl`/`ldr` loop
- Asm: `or v0,a0,a1; andi v0,v0,7; beqz v0,.Laligned` then runs of `ldl/ldr` and `sdl/sdr`.
- C: `*shsInfo = rtCryptShaInitState;` with a plain struct (or a byte-array block type such as
  `MD5_BLOCK`) so gcc inlines the copy. 16- and 64-byte copies are struct assignments.
- Example: `rt_crypt/src/SHA1.c:SHAInit`.

### 7.2 Copy a hash context into a local at its declaration
- Asm: the copy happens at function entry (md5), and later (sha) only just before use.
- C: `SSL_HASHCTX md5 = *(SSL_HASHCTX *)pSSL->md5Ctx;` at the declaration; `sha = ...` just before
  the SHA half.
- Example: `rt_ssl/src/SSLLib.c:CreateFinishedMsg`.

### 7.3 Packed wrapper gives `lwl/lwr` + `swl/swr`
- Asm: `lwl v0,3(a3); lwr v0,0(a3); swl v0,0xB3(sp); swr v0,0xB0(sp)`.
- C: read a 4-byte field through a packed one-member struct (`LAN_UNALIGNED_INT`); the wire struct
  is packed as well.
- Not: a plain `int` local (aligned `lw`/`sw`).
- Examples: `dme_client/src/rt_lanmessage.c:LANTextMessageHandler`,
  `rt_util/rt_parse.c:rt_parse_fragment_handler` (20-byte header copy ends in `lwl/lwr`).

### 7.4 Struct return by value
- Asm: two words stored into the hidden return buffer.
- C: `MediusDField f = { def, data }; return f;`.
- Example: `MediusDList/src/MediusDType.c:getField`.

### 7.5 Copy a by-value link address into a local first
- Asm: `ld` of the 8-byte address before the call, passed in one register.
- C: `addr = *(RT_LINKADDRESS *)pAddress;` then pass `addr`. The type needs a real prototype
  (64-bit arguments).
- Example: `rt_comm/src/ps2/scei/rt_comm_platform.c:rt_comm_platform_send_to` (`RT_IP ip = DestAddr.Addr[0];`).

### 7.6 Counted fields are set in place
- Asm: `lw`, `subu`, `sw` on the struct field, no register copy.
- C: `pool->nBlks -= (pool->nBlks - nPoolSize % nBlockSize) / nBlockSize;` on the member.
  With locals, the store moves into a branch delay slot.
- Example: `rt_util/rt_list_buf.c:create_pool`.

## 8. Calls

### 8.1 `int` function ending in a call keeps `jal` + `jr`
- Asm: `jal f; nop; ld ra,0(sp); jr ra; addiu sp,sp,N`, not `j f`.
- C: declare the function `int` and fall off the end with no `return` (Ghidra shows `void`).
  A function returning a value would tail-call with `j`.
- Not: a `void` function (gcc makes the sibling call).
- Examples: `dme_client/src/DmeLocal.c:RemoteClientDisconnects`,
  `rt_comm/src/ps2/scei/rt_comm_platform.c:rt_comm_platform_destroy`,
  `MediusClientLibrary/src/MediusClient.c:MediusUpdateBare`.

### 8.2 A `short` callee blocks the tail call
- Asm: `jal callee; ... jal next; ... jr ra`, with the result passed through unextended.
- C: declare the callee as returning `short`. It stops gcc 2.96 making the sibling call without
  adding an extension. The real type is `int`; nothing in the module uses the result.
- Example: `StreamMedia/src/StreamMedia.c:NetStreamMediaGetMyPeerIndex` (`jal NetMapRtError` then
  `jr ra`), `rt_comm/src/rt_comm.c` callers.

### 8.3 A 64-bit return also blocks it
- C: declaring the callee `long` blocks the sibcall as well. It was not applied where the callee's
  real type is a pointer; `NetIGetDataStream` and `MyClientJoins` remain assembly because of that.

### 8.4 No-op self assignment stops a tail call
- Asm: `jal MediusSetProcessingState` for the last call, `jr ra` after it.
- C: end with `mediusProcessingState = mediusProcessingState;`. It emits nothing.
- Example: `MediusClientLibrary/src/MediusClient.c:MediusResolveAddrCallback`.

### 8.5 Per-file switch: no sibling calls
- Asm: `jal` + `jr` for every ending call in the file.
- Action: add the object to `MEDIUS_NO_SIBCALL_OBJECTS` in the Makefile.
- Examples: `rt_util/rt_parse.c`, `dme_client/src/DmeRegister.c`. Other Medius files do
  tail-call.

### 8.6 Tail `j` when the call result is returned
- Asm: `ld ra; ld s1,8(sp); j send; addiu sp,sp,0x20`.
- C: `return send(msg, req);`.
- Example: `MediusMessage/src/MediusMessage.c:sendRequest`.

### 8.7 `?:` on a call result becomes `movz`
- Asm: `addiu v1,zero,-1; movz v1,zero,v0; daddu v0,v1,zero`.
- C: `return f(...) == 0 ? 0 : -1;` or `if (f()) return -5; return 0;` (request wrappers).
- Examples: `rt_libnet/ee/src/platform.c:libnetb_mem_alloc`,
  `MediusClientLibrary/src/MediusClans.c:MediusClanLadderList` (`addiu v1,zero,-5; movz v1,zero,v0`).

### 8.8 Repeat `return f(...) ? a : b;` inside the `if` block
- Asm: the first call's arguments are set after the branch, not hoisted above it.
- C: put `return MediusSendMessage(...) != 0 ? Err : None;` both inside the billing `if` (after
  the billing call) and after it. One shared return hoists the billing call's arguments above the
  branch (9 words).
- Example: `MediusClientLibrary/src/MediusClient.c:MediusAccountLogout`.

### 8.9 Arguments of a later call set before an early `beqz`
- Asm: `daddu a1,zero,zero; ori a3,zero,0xF000; daddu a0,s0,0` appear above `beqz s0,.Lret`.
- Meaning: the scheduler fills the guard's delay slot and the gap with argument setup for the
  later call. Do not move the null check; the layout comes from `if (p == 0) return 2;` placed
  after the message is built.
- Example: `rt_udp/src/rt_p2p.c:rt_p2p_receive_broadcasts`.

### 8.10 Message vector append
- Asm: `sw ptr,0(sp); sw len,4(sp); lw n,0x40(sp); lw c,0x44(sp); addiu n,n,len;
  addiu c,c,1; sw n,0x40(sp); sw c,0x44(sp)`.
- C: `vec.nCount = 0; vec.nTotal = 0; vec.e[vec.nCount].pData = &msg; vec.e[vec.nCount].nLength = 4;
  vec.nTotal += 4; vec.nCount++;`. A guarded append reads `n = vec->nCount; if (n < 8) {...}`.
- Example: `rt_udp/src/rt_p2p.c:rt_p2p_receive_broadcasts`, the pattern used by the other
  `rt_p2p_send_*` functions.

## 9. Stack frame and locals

### 9.1 Every declared struct local takes frame space, used or not
- Asm: `addiu sp,sp,-0x150` with two `RSA_KEYPAIR` slots.
- C: keep the unused second local. KM_Decrypt uses both; the copy KM_Decrypt2 needs an unused
  second `RSA_KEYPAIR` to reach 0x150.
- Example: `rt_crypt/src/rt_crypt.c:KM_Decrypt` (frame `-0x150`, `keyPair` at 0x40, `localKeyPair`
  further up). KM_Decrypt2 is still unmatched; compare it with KM_Decrypt.

### 9.2 Declare locals in retail order; sizes follow the types
- Asm: slots at fixed offsets (`nSalt` at 0x100(sp), key pairs below it).
- C: declare the struct locals in the order retail places them. The key pairs come before the
  scalar locals in KM_Encrypt.
- Example: `rt_crypt/src/rt_crypt.c:KM_Encrypt`.

### 9.3 A 2-byte message must be a struct
- Asm: the local sits at a different `sp` offset when it is a bare `RT_U2BYTE`.
- C: use a struct (`RT_P2P_MSG2`, `RT_P2P_MSG4`) for wire messages, not a scalar. The 12-byte
  ignore message is a byte-array union.
- Example: `rt_udp/src/rt_p2p.c:rt_p2p_receive_broadcasts` (`RT_P2P_MSG4`, frame `-0x80`).

### 9.4 `memset` of a callback record, then the field stores
- Asm: `jal memset` with `addiu a2,zero,0x14`, then `sw` stores in field order interleaved with
  the copy of the user data.
- C: `memset(&Data, 0, sizeof(Data));` then the member assignments.
- Example: `dme_client/src/DmeLocal.c:MsgClientDisconnectCallback`.

### 9.5 alloca
- Asm: `addiu v0,v0,0xF; srl; sll; subu sp,sp,v0` and a frame-pointer save (`sd s8`).
- C: `m = __builtin_alloca(gos(0));`.
- Example: `MediusMessage/src/MediusMessage.c:sendResult`.

## 10. Types

### 10.1 `unsigned short` parameter
- Asm: `andi a1,a1,0xFFFF` on entry for each 16-bit parameter.
- C: `RT_U2BYTE` / `unsigned short` in the signature. Ports passed as 4-byte unsigned avoid an
  extra `andi 0xFFFF`.
- Example: `rt_udp/src/rt_p2p.c:rt_p2p_set_peer_update_bit`.

### 10.2 64-bit `unsigned long` parameter: `dsll32`/`dsrl32`
- Asm: `dsll32 a1,a0,0; dsrl32 a1,a1,0` at the call.
- C: the callee takes `unsigned long size`; the caller passes an `unsigned int`. A signed
  callee argument gives `dsra32` instead.
- Examples: `dme_client/src/DmeLocal.c:DMEmalloc` (`rt_memory_allocate_init_zero` takes
  `unsigned long`), `rt_util/rt_memory.c:rt_memory_allocate` (`dsll32 a0,a1,0; dsra32 a0,a0,0`
  for `malloc`'s `int`). The caller's prototype must say `unsigned long`.

### 10.3 `long` return from a trivial function
- Asm: `jr ra; daddu v0,zero,zero`.
- C: `long f(...) { return 0; }`. An `int` function clears v0 with `move` as well; `long` is what
  retail used here.
- Example: `rt_upnp/src/rt_upnp.c:rt_upnp_set_memory_ceiling`.

### 10.4 Unsigned compare and the `sltiu`
- Asm: `sltiu v1,v1,4` instead of two signed compares.
- C: `(RT_U4BYTE)CID->Options.Info.Type < MAX_RT_COMM_CHANNEL_TYPE`; `(unsigned)x >= 100`.
  `rt_token_is_valid` is `if (id >= 0xFFFF) return 0; return 1;` (`sltiu`, not `xori`).
- Examples: `rt_comm/src/rt_comm.c:rt_comm_is_valid_channel`,
  `MediusClientLibrary/src/MediusClans.c:MediusClanLadderList`.

### 10.5 Signedness of a char or short field
- Asm: `lbu`/`lhu` against `lb`/`lh`.
- C: match the field type to the load. `NetFragSendData.TransportFlags` is signed (`lb`);
  `ParseServerMsg` reads through `unsigned char` (`lbu`). The helper's guess is often wrong.
- Example: `rt_ssl/src/SSLLib.c:ParseServerMsg`.

### 10.6 Enum-typed arguments and fields
- Asm: loads scheduled differently when the field is `int`.
- C: type the field with the enum (`MediusCallbackStatus` in `FileUploadResponse`,
  `NetConnectStatus`).
- Example: `dme_client/src/DmeLocal.c:MsgClientDisconnectCallback`.

### 10.7 Result type of a wrapper: `int` against `void`
- Asm: the return value is used by the caller (`jal` + `move`) or ignored.
- C: `RemoteClientDisconnectEvent` and `MediusCheckRequestQueue` return `int`; `rt_circ_buf`
  checks and `NetClientLeaves` return `void`. A wrong choice gives an extra `li v0` or a
  different tail call.
- Examples: `MediusClientLibrary/src/MediusClient.c:MediusUpdateBare`,
  `rt_util/rt_token.c:rt_token_list_check_ownership`.

## 11. Library idioms

### 11.1 Memory wrapper with one result variable
- Asm: one `jal`, `movz`/`beql` on the result, no tail call.
- C: `if (!result) result = rt_memory_get_aligned_address(...); return result;`. A direct
  `return` becomes a tail call retail does not have.
- Example: `rt_util/rt_memory.c:rt_memory_align_alloc`.

### 11.2 Create/destroy pairs
- Asm: `jal rt_memory_allocate` with `daddu a0,sp,$0`, then the body under `bnez`.
- C: set the pointer to 0, allocate through its address, run the body under `if (p)`. Destroy is
  `if (p) rt_memory_free((void **)&p);`.
- Examples: `rt_crypt/src/rt_crypt.c:NewKeyChain`, `DeleteKeyChain`.

### 11.3 Callback dispatchers
- Asm: `lw v0,%lo(gMediusFunctionPointers+i)(v1); beqz v0,...; jalr v0` then `li v0,<size>`.
- C: `if (gMediusFunctionPointers[i]) gMediusFunctionPointers[i](ThisPacket, gUserArguments[i]);
  return <packet size>;` with the debug-info prototype.
- Example: the dispatchers at the top of `MediusClientLibrary/src/callback.c`.

## 12. Sony ee-gcc 3.2 (rt_msg_client only)

rt_msg_client is built with Sony ee-gcc 3.2-ee-040921 (MEDIUS.md, batches 44 and 45). The
entries above are for 2.96; these are what 3.2 needs. Probe with `run32.sh`.

### 12.1 Lock wrapper: early return, then a new result variable
- Asm: `jal FUN_01ec3460`; `bnez v0` with `move t7,v0` in the delay slot to a shared
  epilogue; the body's result in its own register, then `jal rt_msg_mutex_unlock`.
- C: `int ret = FUN_01ec3460(); if (ret != 0) return ret;`, then `int r = ...;` for the
  body, the unlock, and `return r;`. With a constant result, unlock and `return 0;`.
- Does not work: `if (ret == 0) { ret = f(); unlock(); } return ret;` (the 2.96 shape). It
  takes an extra s register.
- Examples: FUN_01ec3d98, FUN_01ec37d0, FUN_01ec3700, FUN_01ec7cd0.

### 12.2 Two-entry loops need an unsigned counter
- Asm: `sltiu v0,s2,2` with `bnezl`, or a `do`/`while` that walks a pointer.
- C: `unsigned int i;` with `for (i = 0; i < 2; i++)`, or `i = 0; pp = ...; do { ... i++; }
  while (i < 2);`. Set `i` before the pointer to get `move s2,zero` first.
- Does not work: a signed `int i`. 3.2 unrolls the loop or emits `bgezl`.
- Examples: FUN_01ec40c8, FUN_01ec5150, FUN_01ec5070.

### 12.3 Conditional constants become movn/movz
- Asm: `li` of both values, then `movn`/`movz`.
- C: `int ret = 1; if (f() != 0) ret = 2;` and `p = f(); if (!g(p)) p = 0;`.
- Unsolved: when retail branches instead (a `li` in the delay slot, as for
  `0xCB23`/`0`), no if/else form tried gets it (FUN_01ec6150, FUN_01ec64c8).
- Examples: FUN_01ec3430, FUN_01ec5280.

### 12.4 A void function pointer is loaded into t7
- Asm: `lw t7,0x5C(v0)`; `jalr t7`.
- C: declare the slot's return type `void`. With an `int` return type that is used, the
  pointer is loaded into v0.
- Example: FUN_01ec5070 (`gCryptInterfacePtr->fn5C`).

### 12.5 Pointer bump as the last call argument
- Asm: `addiu t2,t2,4` in the `jalr` delay slot.
- C: write the bump in the call itself (`fn(..., d - 4, c += 4)`). With `c + 4` the add is
  hoisted above the call.
- Example: FUN_01ec6728.

### 12.6 Store order mostly follows the source
- 3.2 keeps plain store sequences in source order. For FUN_01ec41e8, use a real struct and
  try a nearby order (0x28 is stored before 0x24 there).
- Unsigned versus `unsigned char` locals and parameters change the allocation. A value
  that retail keeps in an argument register usually is a parameter (FUN_01ec84a8).

### 12.7 Keep a branch where 3.2 would emit movn
- Asm: a branch with the constant `li` in its delay slot, and one `ret = 0` block reached
  from two places.
- C: initialise `ret` at the top; inside the test write the other value and `goto end;`;
  label the shared `ret = 0;` so it has two predecessors. if-conversion then does not fire.
  In a `switch`, the default needs its own `ret = ...; goto end;`.
- Does not work: `ret = 0xCB23; if (f()) ret = 0;`, which gives `movn`.
- Examples: FUN_01ec6150, FUN_01ec64c8.

### 12.8 A constant in a register for a compare
- Asm: `li t7,17` then `sltu t7,t7,len`.
- C: `unsigned int lim = 0x11; if (len <= lim) ...`. The literal `len <= 0x11` gives
  `sltiu 18`.
- Example: FUN_01ec6650.

### 12.9 A call result kept in a temporary
- Asm: `move t7,v0` (or t5/t6) in a `bnez` delay slot, and `move v0,t7` at the epilogue.
- C: give each call result its own block-local variable and return it at once:
  `{ int r = f(...); if (r != 0) return r; }`. Write the other exits as plain `return X;`
  rather than `ret = X; goto end;`.
- Does not work: one function-wide `ret` assigned from each call. 3.2 keeps it in v0.
- Examples: FUN_01ec72e0, FUN_01ec7368's near miss.
- Still open: which temporary is used. FUN_01ec49f0 gets t5 where retail has t7, whatever the
  scope of `r`; FUN_01ec57d8 and FUN_01ec77c0 do not improve.

### 12.9a A result that shares a parameter's register
- Asm: `bnez s0,...` with `li s0,4` in the delay slot, and `move s0,zero` on the other path,
  where s0 held a parameter.
- C: declare `int r;` without an initialiser and set it on both paths:
  `if (a == 0) { ...; r = 0; ... } else r = 4;`. `r` is then not live before the test, so it
  can take the parameter's register.
- Does not work: `int r = 4; if (a == 0) ...` (separate registers), or reusing the
  parameter itself (`a = 0` is dropped as redundant).
- Example: FUN_01ec3ff8. Its struct copy is written field by field to get retail's
  `lw`/`lwc1`/`sw`/`swc1` sequence; `*out = m` gives `ldl`/`ldr` block moves.

### 12.9b A byte header with an optional flag bit
- Asm: `ori t7,n,0x80` then `movz t7,n,lo` and `sb`.
- C: `{ unsigned int c = n | 0x80; if (lo == 0) c = n; *q++ = c; }` with `n` an
  `unsigned int`. A ternary, or an `unsigned char n`, gives `li -128`/`or`.
- Example: FUN_01ec39f0.

### 12.9c One shared `return 0` block
- Asm: every zero exit branches to one `move t7,zero` block before the epilogue.
- C: nest the last piece of work (`if (st == 2) { ...; }`) and end with a single
  `return 0;`, instead of an early `if (st != 2) return 0;`. An early exit that should share
  it is `goto zero;` to a label on that `return 0;`.
- This is what fixed "result in t5 instead of t7" for FUN_01ec49f0.
- Examples: FUN_01ec49f0, FUN_01ec5618, FUN_01ec77c0's near miss.

### 12.9d Blocks placed after the epilogue
- Asm: code after `jr ra` that ends with `b` back into the body, with a store in the delay
  slot.
- C: write those blocks after the final `return` as labels reached by `goto`, each ending
  in `goto` back (`m1: merge = 1; goto test;`). A plain if/else keeps them inline.
- Examples: FUN_01ec4290, FUN_01ec5618.

### 12.9e Smaller 3.2 shapes
- A constant used in a compare and later stored (`li s3,7`): a block-local
  `unsigned int seven = 7;` declared where it is first used (FUN_01ec6008).
- Copy bytes into the stack message buffer first, then store from it, to get retail's load
  and store order (FUN_01ec5d90).
- A read pointer bumped in a call's delay slot: `unsigned char *q = p;` at the declaration
  and `f(q++, ...)` (FUN_01ec85b8).
- Pointer parameters declared `int` change alias analysis: loads through them no longer move
  above stack stores. Use real pointer types when retail loads early (FUN_01ec4318).
- A second, unmasked `mfhi` for `x % 100` after `x / 100`: declare `x` `unsigned short`, not
  `unsigned int` (FUN_01ec8930).
- A call with more arguments than the callee's definition takes goes through a function-pointer
  cast, `((VERCHK)FUN_01ec78e8)(a, b, c, 0)` (FUN_01ec8930).
- A global loaded in another register order: read it through a local pointer,
  `unsigned int *pc = &D_169544; *handle = *pc + 1;` (FUN_01ec4318).
- `andi 0xf9` instead of `li -7; and`: a block-local `unsigned char m = 0xF9;` (FUN_01ec8290).
- Loading a value into a variable before a test lets the later argument load move into the
  branch delay slot, and a variable that holds a constant changes which temporary the constant
  gets (FUN_01ec7e20: `k = cnt;` before the callback test, and `ext = have;` after a dead
  `have = 1;`).
- With no branch-probability notes, reorg fills a `bnez` as `bnezl`. A branch from inside a loop
  to a label outside it is predicted not taken and stays `bnez` (FUN_01ec4d48: a
  `for (;;) { ...; break; }` shape). `__builtin_expect(x == 1, 0)` does the same for one test
  (FUN_01ec8ba8).
- Fill a function table field by field, then store the table pointer last; the first scheduling
  pass moves that store to retail's second slot (FUN_01ec3288).
- A redundant `else i = 0;` turns a `beqzl` into retail's `beqz` (FUN_01ec4ab8). Enum-typed
  accesses through `(RT_MSGC_TYPE *)` move stores (FUN_01ec4e30).
- A branch laid out as the likely path: `else if (__builtin_expect(x == 1, 1))` (FUN_01ec77c0).

### 12.10 Switch case order follows the jump-table layout
- Asm: the case bodies after a `jr` through a jump table appear in a fixed order.
- C: write the cases in that order, including `default:` in the middle if retail places it
  there; 3.2 lays the bodies out in source order.
- Example: FUN_01ec5a10 (53-entry table, `default` before the last group of cases).

### 12.11 Unaligned 64-bit loads go through `uld_order.py`
- Copying an 8-byte struct from an unaligned offset (`*(RT_LINKADDRESS *)(a + 0x10)` passed by
  value) makes 3.2 emit the `uld` macro. The build rewrites it as `ldr` then `ldl`
  (`tools/uld_order.py`), the order of the 3.2 assembler; the 2.96 assembler alone gives
  `ldl` first.
- Example: FUN_01ec54f8.

## 13. 2.96 shapes from batches 53 to 78

### 13.1 Field and callee types decide the schedule
- Asm: a load scheduled above or below a store differently from our build, or `v0`/`v1` swapped
  around a call.
- C: type-based aliasing lets gcc move a load past a store only when the types differ. Store
  through an enum view (`*(NetClientStatusE *)&info->ClientStatus = x;`), type a field `HDME`
  instead of `void *`, or store through a typed pointer (`*(CID **)&cid->remote_ip = ...`).
  Declaring a callee `int` instead of `void` fixes many `v0`/`v1` swaps after the call.
- The schedulers keep a load or store behind an earlier store of the same alias set even when
  the bases differ (stack against a pointer, or a reloaded global). Giving one of the two fields
  another type, such as `int` against `void *`, or `void (*)(int *)` against `void (*)(void *)`,
  frees it.
- Examples: `ArbitrateJoinPacketHandler`, `RequestOwnershipPacketHandler`, `sceBInetCreate`,
  `NetISendTo`, `NetCheckForPingTimeouts`, `MetricsEvent`, `NetILeave`, `MediusDisconnect`.

### 13.2 Unaligned copies with `__builtin_memcpy`
- Asm: `lwl`/`lwr` or byte copies the scheduler does not cross.
- C: `__builtin_memcpy(&dst, &src, n)`; it is allowed under `-fno-builtin`. Struct assignment
  lets loads move above the copy.
- Examples: `MediusUniqueCallbackUniverseVariableInfoHandler`, `OnReceivedLANFindRequest`,
  `rt_p2p_process_game_session_key`.

### 13.3 Second C name for one symbol
- Asm: two separate `lui`s for addresses gcc would derive from one base.
- C: `extern char D_001AF2C0_b[] __asm__("D_001AF2C0");` and use the alias for the second address.
- Examples: `sceBLibnetInitialize`, `udp_resolve_cb` (`mediusNatServiceAddr_b`).

### 13.4 An empty loop as a scheduling barrier
- Asm: a block retail left unscheduled, or two exits retail did not cross-jump.
- C: `do { } while (0);` after the statement. gcc 2.96 emits loop notes, which stop scheduling
  and cross-jumping. It can change the block layout around the preceding branch.
- Examples: `rt_circ_buf_free`, `rt_circ_buf_use`, `rt_p2p_quit_overlay`, `rt_udp_broadcast`.

### 13.5 A zero initialiser for an extra register copy
- Asm: a `move` of a value into a second register that seems redundant.
- C: initialise the local to 0 at its declaration (`unsigned int nType = 0;`).
- Examples: `rt_parse_register`, `rt_p2p_process_join_overlay`,
  `rt_p2p_generate_grid_fill_empties`.

### 13.6 Switch with breaks out of loops
- Asm: branches where gcc emits `movz`.
- C: `for` loops whose exits `break` out of the switch, and
  `case 1: default: if (state != 1) return -0x15; break;` before one `return 0`.
- Example: `MediusDList/src/MediusDList.c:ParseMsg_`.

### 13.7 An empty asm against jump threading
- Asm: retail's `bnez` before a loop targets the duplicated loop-entry test; ours jumps past it.
- C: `__asm__("");` between the preceding `if` block and the loop. gcc's jump threading after the
  first CSE pass moves the branch past the test; the asm statement stops it. Casts fold away
  before that pass and do not help.
- The same statement keeps gcc from cross-jumping identical tails (after each of three
  `rt_token_add_ownership` calls in `rt_token_update_ownership`; `do { } while (0);` does not
  work there), and from hoisting an error constant above its branch, which gives retail's
  `beqzl/bnezl; b exit; li` (`if (bad) { __asm__(""); result = ERR; } else { ...; result = 0; }`,
  asm before the assignment). Examples: `rt_token_release_ownership`, `rt_token_create_table`.
- Example: `AddToObjectUpdateList`.

### 13.8 Sweep field types against the schedule
- Asm: loads and stores in another order than ours, with no statement order fixing it.
- C: try `int`, `void *` and an enum for each field in the block, compile every combination
  (`claude/b59B_var.py` with a generator), then turn the winner into real field types. Two
  fields may need two different enums.
- Examples: `MyClientConnectsPeerToPeer`, `NetIResolveAddr` (`DmeGlobals.f14` as `void *`,
  `NetTypeClientInfo.ClientStatus` as an enum), `InitLANFindReply`.

### 13.9 A result variable set before the guard
- Asm: `blezl`/`beqzl` where retail has a plain branch, because the delay-slot pass annuls a
  `li v0,ERR` it took from the return block.
- C: `ret = ERR;` right after the call that feeds the guard, every exit in the block sets `ret`
  and does `goto out;`, success is `ok: ret = 0; out: return ret;`. Initialising `ret` at its
  declaration or returning directly does not work.
- Example: `rt_comm_platform_wait_for_interface_startup`.

### 13.10 Shared tail through a goto
- Asm: one store block reached from a loop exit and from the final test.
- C: `goto host;` from the loop to a label inside the final `if (...) { host: *pIsHost = 1; }`,
  with `__asm__("");` in the early error return (13.7).
- Example: `NetIsPeerToPeerHost`.

### 13.11 A shared `return 0` label
- Asm: `blez`/`beqz ...; move v0,zero` before a shared exit, with later temporaries in `v0`;
  ours drops the `move` and pushes temporaries to `v1`.
- C: after `if (r) return r;` gcc 2.96 drops the `v0 = 0` of a following `return 0` and keeps
  `v0` live. Send the zero exits to one label, `if (r <= 0) goto out; ... out: return 0;`.
- Examples: `rt_p2p_generate_grid_add_peer`, `rt_udp_process_version_exchange`.

### 13.12 Keeping a `move v0,zero` with a clobber
- Asm: retail sets `v0 = 0` in an early `return 0` that ours folds into the shared exit.
- C: `if (!n) { __asm__("" ::: "$2"); return 0; }`. The clobber makes gcc set `v0` after it.
- Example: `CreateClientKeyExchangeMsg`.

### 13.13 Smaller shapes from batch 61
- `lhu` of one half of a word field: `((volatile unsigned short *)&p->field)[1]`
  (`CreateClientHelloMsg`).
- Stack-array stores addressed as `(sp+8)+n*16`: write every `dma[0]`/`dma[1]` as `dma[n]` with
  `n` live (`dma_pump_update`). Sony's all-`unsigned int` `sceSifDmaData` fields give retail's
  store order (13.1).
- State tests as a `switch` with fallthrough cases (`rt_udp_process_version_exchange`).
- A dead `int n = 0;` before `n = p->len;` makes `n` the head of cse's register class, so a
  later `n = len` copy survives and gives retail's `move s0,a2; slt; movn` min (`sceBInetRecvFrom`).
- A second `lhu` of a field retail reloads: read it once more through
  `*(volatile unsigned short *)&m.size` (`LANFindPacketHandler`).

### 13.14 Error blocks placed before a loop
- Asm: an error block (`li v0,100; b fail`) sits between the setup and a loop, ahead of the
  loop head; ours puts it after the loop.
- C: `if (0) { nomem: ret = 100; goto fail; }` written before the loop and reached by
  `goto nomem;`. The loop condition can carry the call: `while (memcpy(...), (p = find()) != 0)`.
- Examples: `rt_udp_create`, `FUN_01ec0fa8`.

### 13.15 Smaller shapes from batch 63
- One `||` chain with a shared `return 0` gives retail's `bnezl; b` layout where separate early
  returns give `beqzl` (`NetStreamMediaGetChannelOwners`).
- A size constant held across a call: `int n = sizeof(T);` used for both the `memset` and the
  stored size (`NetUpdateAll`).
- A divide-by-zero trap is a scheduling barrier: stores written before the divide stay above it
  (`rt_parse_fragment_message`).
- A switch whose cases do the same thing still needs one body per case for gcc to build the
  jump table retail has (`FUN_01ec0fa8`).
- An out parameter declared `RT_U4BYTE Ref[1]` instead of a scalar changes gcc's alias guess for
  it (`FUN_01ec0fa8`).

### 13.16 A loop-alignment nop without a loop
- Asm: a `nop` before a backward-branch target that gcc only emits for a real loop, but a real
  loop lets loop.c hoist constants retail reloads.
- C: keep the `goto`-built loop and put `__asm__(".p2align 3");` before its label. This depends
  on the function's retail address being 8-aligned.
- Example: `rt_udp_process_message`.

### 13.17 Smaller shapes from batch 64
- Array sizes written `n * sizeof(void *)` instead of `n * 4`; the plain constant gives `dsll`
  (`rt_p2p_create`).
- Callback fields typed as distinct function-pointer types, so their loads and stores schedule
  as retail's (13.1; `rt_p2p_create`).
- A local struct reached through `#define item item_.it` inside a larger padded struct keeps the
  frame size (`ParseTBSCertificate`).

### 13.18 Smaller shapes from batch 65
- `while (c) { }` and `do { } while (c);` schedule constants differently: in
  `NetStreamMediaRecordVideo` one of two otherwise identical send loops must be a plain `while`
  for retail's `li` before the `jal`.
- Interface-table fills follow field order except where retail does not; the out-of-order
  store is real and must be kept (`StreamMediaResolveInterface`: `Disconnect` after
  `OverlayDataCb`).
- Two `return 0` tests folded into one `||` condition, as in 13.15, also replace an older
  `goto out` with `__asm__("")` (`rt_p2p_process_grid_data`).
- An `__asm__("")` left over from an earlier near miss can itself be the last difference; try
  removing each one (`rt_p2p_process_new_peer`).

### 13.19 Stack-slot order of address-taken locals
- 2.96 places address-taken locals by mode, not by declaration order:
  - HImode and QImode scalars (`RT_U2BYTE`, `RT_PEER_INDEX`) are promoted and get no
    ADDRESSOF; their slot is allocated at the first `&x` in the source.
  - SImode scalars and one-field HImode structs go through ADDRESSOF and get slots afterwards,
    at purge, in the order of first use in the instruction stream.
  - BLKmode objects (arrays, and multi-field structs aligned below 4) get a 16-aligned slot at
    their declaration.
- So to move a local in the frame, change its kind: a `u2` scalar, a one-field struct
  (`typedef struct { RT_U2BYTE Flags; } RT_UDP_PACKET_HEADER;`) or a one-element array.
- Examples: `rt_udp_send_messages`, `rt_p2p_generic_disconnect` (near misses).

### 13.20 Smaller shapes from batch 66
- A plain `for (k = 0; k < n; k++) { c = f(k); if (c) ... }` swaps two registers compared
  with the same loop written with `k++` after the call (`GetFreeNetObjectBlock`).
- An error tail written `if (!result) return 0; Last = result; return Err;` with no result
  local gives retail's early `move v0,zero` (`MediusUpdateUniverseInformation`).
- Switch cases that only `break` still need listing (`case 0: case 1: case 11: break;`) so the
  jump table covers the full range (`rt_udp_event_check`).

### 13.21 Smaller shapes from batch 67
- A success exit written `goto one;` to a final `one: return 1;`, with the error store inside
  the last test (`if (c) { bad: lastError = 9; return 0; }`), gives retail's `beqzl`/`li v0,1`
  without the older `__asm__("" ::: "$2")` (`rt_pack_cstring`).
- Bytes written through `p = buf; *p++ = ...;` and passed as length `p - buf` give retail's
  `subu a2,s6,sp` (`CalculateMAC`).
- A carry test that re-reads the field just stored (`if (s->lo == 0)`) instead of `lo + 1 == 0`
  (`CalculateMAC`).
- A second pointer copy (`m = pMod;`) driving the first loop gives retail's s-register priority
  (`RSA2048Encrypt`).
- A `void *` field typed `unsigned int *` in a local view struct (13.1) fixed an allocation
  difference (`NetICreateObject`).

### 13.22 Duplicated tails for allocation priority
- Asm: retail copies incoming arguments into other registers at entry (`move t1,a2` and so on),
  which ours does not, because a different value outranks them in global allocation.
- C: give each branch its own full copy of the shared tail. The extra uses raise the arguments'
  priority, and gcc merges the identical tails again after allocation, so no extra code is
  emitted.
- Example: `rt_p2p_get_peer_address`, stuck since batch 28.

### 13.23 A union view against strict aliasing
- Zeroing a small struct with `*(int *)&hdr = 0;` lets gcc move a later half-word store above
  the zero store, because the two do not alias. Writing it through a union of the struct and an
  `int` (`((GFUHdrU *)&hdr)->w = 0;`) keeps retail's order.
- Example: `SendGroupedFieldUpdate`.

### 13.24 Empty asm operands to steer cse and allocation
- An empty `__asm__` with register operands emits nothing but changes how a value is seen:
  - `__asm__ volatile("" : "+r"(slot));` on one of two copies of a value hides it from cse, so
    the other copy becomes the canonical one (`StreamMediaBufferRequestHandler`: the loop test and
    decrement use `i`, as in retail).
  - `__asm__ volatile("" :: "r"(p));` adds one use, raising `p`'s allocation priority just enough
    to take a different s-register (`rt_token_list_release_ownership`). A `"+r"` operand counts
    as a use and a def and can overshoot.
- These are workarounds: they reproduce retail's registers, not anything in Sony's source.

### 13.25 One pointer variable reused for two roles
- Asm: two unrelated pointers (a struct entry and a later `memcpy` source) both live in `a1`.
- C: declare one `char *p`, assign it the first pointer (cast where it is used as a struct),
  then reassign it the second. Separate variables get separate registers.
- Example: `NetISendObjectFullUpdate`.

### 13.26 Compute a value inside the only branch that uses it
- Asm: retail keeps a pointer and a derived value in the same register, because the derived value
  is computed only on one path.
- C: compute it inside that branch (`if (end < blkend) { left = end - *pdata; ... }`) instead of
  before the test. This replaced an empty-asm register steer with plain C.
- Example: `dma_pump_get_block`.

### 13.27 A return constant hoisted above its test
- Asm: retail loads `-1` into `v0` for a compare and returns `0xB` from a separate path; ours
  loads `v0 = 11` before the compare, because gcc's jump pass moves the `return 0xB` constant up.
- C: put the success path inside the test (`if (x == -1) { ...; return 0; } return 0xB;`), or
  jump to a `busy: return 0xB;` at the end. Drop any `none = -1` variable, so both paths load
  `-1` into the same register and the delay-slot pass merges them.
- Example: `NetIRequestObjectPrivateOwnership` (114 to 26 words with this alone).

### 13.28 Register order of single-block constants
- Values used inside one basic block are placed by the local allocator. At equal priority the
  first one created after the first scheduling pass gets the lowest free register (`v0`, then
  `v1`, then `a3`). Writing first the statement whose constant retail keeps in `v0` fixes the
  order. A stack address keeps the register of the place cse first needed it, so moving its own
  statement does not move it.

### 13.29 Empty-asm census
- Across all compiled Medius C there are only 11 scheduling or allocation `asm` statements
  (seven `__asm__("")`, one clobber, one `"r"`, one `"+r"`, one `.p2align`). Sony's source almost
  never needed them, so a near miss that only matches with one is more likely missing a plain-C
  shape (13.26, 13.27, 13.28) than needing the asm.
- Scanners for retail shapes across matched functions: `build/medius-work/claude/b73A_scan.py`
  and `b73B_scan.py` (regex over instruction windows, `-c` prints the matched C).

### 13.30 Smaller shapes from batch 73
- `x | 0x80U` on an unsigned byte table entry; plain `| 0x80` gives `li -128; or`
  (`pool_alloc`).
- A scan loop that retail peels behind a guard: keep a separate run-end variable (`end`) apart
  from the scan index, test both against the count, and reuse the index as the counter of the
  following fill loop (`pool_alloc`).
- Two callback fields with the same type get scheduled as aliases; giving one a distinct
  function-pointer type (13.1) frees retail's store order (`NetJoin2`: `NetConnInfo.pfCallback`).

### 13.31 Shapes from batch 74
- A list-building loop written like an already-matched sibling matches where a fresh rewrite did
  not: `p->pPeerList[nPeers] = peer; nPeers++;` as in `rt_p2p_send` fixed `rt_p2p_send_list`.
  Before polishing a near miss, look for a matched function in the same module with the same
  loop and copy its exact statement shape.
- Spell out every invalid-argument exit in full instead of sharing a `goto bad` tail when retail
  keeps two arguments in different s registers on those paths (`NetConnect_ClientServerTCP`:
  315 to 139 words).

### 13.32 Re-read a field instead of caching it in a local
- Asm: retail's first load of a struct field sits in the loop preheader, after the loop guard's
  `beqz`, and the field is loaded again after a call.
- C: write `peer->pMask` at every use instead of keeping it in a local. gcse then puts the first
  load after the guard and reloads it after the call, as retail does. A cached local is loaded
  before the guard and kept in an s register.
- Example: `rt_p2p_send_new_peer_info` (11 words to a match; this also removed the temporary
  pointer block batch 74 used against its s7/s8 swap).

### 13.33 Empty asm that changes issue cycles
- An empty `"+r"` asm costs an issue slot in sched2 even when it emits nothing, and the slot can
  move argument setups around a nearby call. In `NetIReleaseObjectPrivateOwnership` the asm makes
  memset's `a0 = sp` issue before `a1 = 0`; without it memset is right but other code is wrong.
  When removing such an asm breaks a different spot, compare the sched2 dumps (`-dS`) cycle by
  cycle rather than the source order.

### 13.34 Declaration order decides spill slots and allocation ties
- Locals declared first get the lowest pseudo numbers. At an exact global-allocation priority tie
  the lower pseudo wins the s register, and spill slots are assigned in pseudo order.
- Reordering only the declarations (no statements) took `rt_p2p_complete_connection` from 74 to
  13 words: `myState, nConn, rank` before `peers, my, ...` gives retail's slots 100 to 112 and
  `my` in s8.
- A permutation search over declaration lines is cheap: `claude/b78A_perm.py` and
  `b78A_permrun.sh`.
- Every `case` label retail's jump table covers must be written out (`case 0:` and `case 9:`
  even when they share a body); otherwise gcc builds a shorter table or a compare chain.

### 13.35 Register pinning (D27 fake matches)
- `register T x __asm__("$N") = expr;` keeps `x` in register N for its whole life in 2.96, for
  s registers, temporaries and addresses alike. Mark it `// fake match: register pinning`.
- Combine folds the whole of `expr` into that register, so every intermediate whose register
  matters needs its own pinned variable (`AddVSequence` needs 7).
- A pinned register can be reused once its value is dead (`e` and `es` both in `$2` in
  `NetObjectFullUpdatePacketHandler`), which mirrors retail's own reuse of v0.
- Declare without a value and assign where retail sets the register; a value at the
  declaration is hoisted (`sceBInetSendEcho`: 51 words with the initializer, 0 without).
- Pinning to a callee-saved register that retail uses for a long-lived value disturbs the
  whole function (105 words for `WorldID` in s5); pin short-lived values.
- CSE or combine can drop a pin silently when the value is a frame address, a constant
  equivalent, or has a single use that folds into its user.
- Pins barely affect scheduling: they do not settle memset argument order, a lw/addiu swap or
  store order. They do add hard-register dependencies, so after pinning every value of a copy
  block the rest is a statement-order search (`NetConnect_PeerToPeerUDP` 17 to 13).
- The Sony 3.2 compiler does not respond usefully: pinning any long-lived local changed 80 to
  480 words in rt_msg_client.

### 13.36 Code that depends on earlier functions in the same file
- A function's output can depend on compiler state left by the functions compiled before it in
  the same file, not only on its own code. `rt_p2p_get_peer_grid_edges` (a 33-case switch)
  changes with any function or statement added before it, in steps, and the state that matches
  retail has not been found (see batch 78 in MEDIUS.md). When a correct body breaks a later
  function in the module, check this first by moving the body to the end of the file.
- The state is not only gcc's label counter. In batch 82 a broken
  `rt_p2p_get_peer_grid_edges` had the same label numbers at its start; what changed was the
  code (a `la` split into `%hi`/`%lo`, an extra cross-jump). Replacing one INCLUDE_ASM line
  with top-level asm text of different lengths made grid_edges match or break by length alone,
  so the likely cause is gcc 2.96 hashing rtx by pointer address: the size and order of earlier
  allocations changes later code. Label counts move along with it.
- Removing only `rt_p2p_connect`'s or only `rt_p2p_incoming_peer`'s INCLUDE_ASM breaks
  grid_edges; removing both matches again. Replace those two together, or keep the
  declarations at the INCLUDE_ASM spot and put the body at the end of the file.
- Position rarely changes the moved function itself. Across 13 near misses in batch 82 only
  `NetConnect_ClientServerTCP` (2 words before `NetMapRtError`, 4 after) and `rt_p2p_connect`
  (`bnezl` becomes `bnez` at some positions) moved, and never to 0.
- Fix: every Medius function has its own section placed by `decompiled_functions.yaml`, so a
  body can move anywhere in its file without changing the link. Putting the new body after the
  sensitive function (here `rt_p2p_complete_connection` at the end of rt_p2p.c) leaves the
  earlier state untouched.

## Unsolved patterns

Recurring blockers where no shape has fixed the difference yet. Function names are the ones
the docs list as still assembly.

- **s-register swaps (priority tie).** `rt_p2p_incoming_peer` (`p` and `&idx` s1/s2),
  `NetIInitialize` (shared constant 1 takes s0), `NetIObjectField`, `sceBInetSendTo`,
  `sceBInetVSendTo`, `NetIReleaseObjectPrivateOwnership`.
- **Store or load order not reproduced.** `DmeObjectResolveInterface`
  (about 60 scheduled handler stores),
  `rt_udp_connect`, `rt_p2p_connect`, `NetCreateP2PInfo`,
  `OnReceivedLANFindReply` (one load pair).
- **Spill or frame size off.** `rt_p2p_complete_connection` (retail spills `my*4`, 0xD0 vs 0xC0),
  `rt_p2p_send_peer_info` (0x2A8 vs 0x294),
  `rt_p2p_send_overlay`, `DecodeData`, `EncodeData` (retail keeps `count` at 0(sp)).
- **Early-return structure or branch layout.** `rt_udp_send`.
- **Redundant store retail keeps.** `FieldUpdatePacketHandler` (`n = 0` twice).
- **Compiler or hardware limits.** `ElementErrorExceedsThreshold` and `SendClientDataStreams`
  (soft-float double), `NetIObjectField` (`madd1`/`mflo1`). The hand-written `*_platform`
  functions and `func_01EC8E00` are inline asm (D22, batch 57).
