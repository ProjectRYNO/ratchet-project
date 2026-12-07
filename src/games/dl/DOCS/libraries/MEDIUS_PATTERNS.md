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

### 12.9 Unsolved in 3.2: a call result kept in a temporary
- Retail often moves a call result into t5 to t7 (`move t7,v0` in a `bnez` delay slot) and
  back to v0 at the epilogue. When the C assigns the result straight from the call, our 3.2
  keeps it in v0. This blocks FUN_01ec49f0, FUN_01ec72e0, FUN_01ec57d8 and FUN_01ec77c0.

## Unsolved patterns

Recurring blockers where no shape has fixed the difference yet. Function names are the ones
the docs list as still assembly.

- **Out-value in `v0` plus shared exit.** Retail keeps `if (result) return result; return 0;`
  unfolded and loads the compare into `v0`. Entries 1.5 and 1.6 fix some functions, not these:
  `rt_circ_buf_free`, `rt_circ_buf_use`, `rt_circ_buf_copy`, `rt_time_delay`,
  `rt_time_timestamp_to_msecs`, `rt_time_timestamp_to_usecs`, `rt_token_create_table`,
  `rt_token_release_ownership` (retail reloads 0xDAC2 in every slot), `rt_token_update_ownership`,
  `rt_token_list_release_ownership`.
- **gcc if-converts to `movz` where retail branches.** `rt_circ_buf_free`, `rt_circ_buf_use`
  (retail stores the new position after a `beql`).
- **Scan loop peeled behind a `blez` guard.** `rt_list_buf_pool_alloc`; `pool_free` schedules
  `mflo` before the remainder `bnez` and leaves the slot empty.
- **Unfilled delay slot or a `nop` retail keeps.** `rt_comm_linkaddress_isequal`,
  `rt_comm_check_for_query_response`, `rt_time_platform_update_base` (`cvt.s.w` fills the slot
  in our build), `NetIAddressToStringAddress`, `rt_udp_buffer_ack` and
  `rt_comm_metric_update_single` (loop `nop`s), `rt_comm_skip_query_section`.
- **s-register swaps (priority tie).** `rt_udp_create` (s0/s1, plus a `t0` copy of `pChannel`),
  `KM_Decrypt2` (`pKeyMaster`/`pBuffer`), `rt_p2p_send_new_peer_info` (`peer` and word base
  s7/s8), `rt_p2p_incoming_peer` (`p` and `&idx` s1/s2), `ParseX509Name` (`pName`/`oid` s5/s6),
  `rt_udp_process_data` (s6/s7), `NetIInitialize` (shared constant 1 takes s0), `NetIObjectField`,
  `NetRegisterStructure`, `AcceptClientIntoGame` (loop counter reuses s0),
  `StringAddressToNetAddress`, `rt_parse_register`, `rt_token_list_release_ownership`.
- **Argument or temporary in the wrong scratch register.** `rt_comm_get_host_by_name_nb` (`lui a0`
  vs `lui v0`), `sceBInetCreate` (`cid` copy t0 vs a3), `RCSaltyInitialize` (ctx in t3),
  `KM_GetMediusPublicKey` (scratch registers of the unaligned 64-byte copy),
  `UpdateClientStatusPacketHandler` (switch value in a0, retail a1), `rt_p2p_process_game_session_key`
  (`gCryptInterfacePtr` in v1, retail a1), `NetGetClientPingInfo` (prologue `sll`/`sltiu`).
- **Store or load order not reproduced.** `MediusGetUniverseInformation` (UA[56] before `jal`,
  FP[56] in the slot), `MediusSessionBegin`, `RequestOwnershipPacketHandler` (0x90/0x94 swapped),
  `rt_p2p_process_internal_message` (case 10 loads 0x218 before 0x200), `NetStreamMediaPlayVideo`,
  `rt_udp_pre_accept` (`36(s2)` before `12(s2)`), `ArbitrateJoinPacketHandler` (`lbu` before `lw`),
  `rt_udp_find_connection` (`ld a0` before `ldl/ldr`), `DmeObjectResolveInterface` (about 60
  scheduled handler stores), `NetUpdateAll`, `NetSetDefaultStreamMediaParams` (hand search).
- **Cross-jumping differs from retail.** `RemoteClientDisconnectEvent` (shared block target),
  `rt_p2p_process_token_data` (gcc merges two identical 9-argument callback blocks retail keeps
  apart).
- **Spill or frame size off.** `rt_p2p_complete_connection` (retail spills `my*4`, 0xD0 vs 0xC0),
  `rt_p2p_send_peer_info` (0x2A8 vs 0x294), `CalculateMAC` (0x29C vs 0x2A8),
  `rt_p2p_send_token_list_msg` (message and vector slots), `rt_p2p_send_overlay`.
- **Missing element-pointer copy.** `rt_p2p_process_join_overlay` (`move t0,v0`), `rt_p2p_process_overlay_type`
  (retail loads `OverlayInfo` after the 8-byte message copy).
- **Retail does not tail-call; no legal prototype.** `NetIGetDataStream`, `MyClientJoins`
  (only a `long` callee fixes them, which would change matched callers),
  `KM_DeleteSymmetricKey` (last `memset` is a `jal`), `MediusSetQueuedRequest`,
  `MediusGetQueuedRequest`, `rt_udp_get_pool_used`.
- **Early-return structure or branch layout.** `rt_udp_send`, `rt_udp_broadcast`, `VerifySignature`
  (odd-key exit), `rt_udp_get_packet_seed`, `rt_udp_set_packet_seed` (`movn` between `p+0x18` and
  0x10).
- **Hoisting across a call.** `dma_pump_release_block` (`li s0,16` hoisted over `memset`),
  `SendGroupedFieldUpdate` (base+4 kept in s0), `NetISendObjectFullUpdate`.
- **Compiler or hardware limits.** `ElementErrorExceedsThreshold` and `SendClientDataStreams`
  (soft-float double), `NetIObjectField` (`madd1`/`mflo1`), `SHA1_platform`, `md5_platform`,
  `RC_platform`, `RCEncrypt`, `RCDecrypt` (MMI), `ScrambleSeed`, `setNewSeed_platform`
  (COP0), `rt_msg_client` helpers (another compiler).
