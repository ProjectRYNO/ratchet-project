# Identified boot SDK progress

**387/387 identified functions (100.00%) are decompiled, compiled and byte-matching**
(2026-12-28). This is a broader named-function inventory, not an exhaustive SDK census.
Every tracked entry is compiled in `code/sdk/`; unknown routines are not silently
counted as complete. The denominator can grow as ownership is recovered.

All eight previously assembly tracked functions (`_sceSnprintf`, `_sceFs_Rcv_Intr`,
`sceRead`, `sceWrite`, `sceCdInit`, `sceGsSetDefDispEnv`, `scePadPortOpen`,
`sceMpegDemuxPssRing`) are now byte-exact C. `_sceSnprintf` needed one small extra
kernel build step: the compiler emits the FP-compare hazard nop after `c.eq.s` as a
`#nop` annotation, which the 2.96 assembler drops; `tools/sdk_asm_compat.py` restores
that nop inside `_sceSnprintf` only. All 32 remaining C-implementable MPEG helper
functions were also recovered, giving 93 compiled functions in
`code/sdk/mpeg/libmpeg.c`; 18 handwritten MMI helpers and unnamed padding entries
remain retained assembly.

| Component | Identified functions | Decompiled | Byte-matching |
|---|---:|---:|---:|
| CD/DVD | 14 | 14 | 14 / 14 (100.00%) |
| DMA | 8 | 8 | 8 / 8 (100.00%) |
| IPU | 4 | 4 | 4 / 4 (100.00%) |
| MPEG | 11 | 11 | 11 / 11 (100.00%) |
| SIF | 50 | 50 | 50 / 50 (100.00%) |
| VU0 | 4 | 4 | 4 / 4 (100.00%) |
| configuration | 16 | 16 | 16 / 16 (100.00%) |
| file I/O | 18 | 18 | 18 / 18 (100.00%) |
| graphics | 15 | 15 | 15 / 15 (100.00%) |
| kernel/runtime | 180 | 180 | 180 / 180 (100.00%) |
| memory card | 17 | 17 | 17 / 17 (100.00%) |
| multitap | 8 | 8 | 8 / 8 (100.00%) |
| networking/localization | 20 | 20 | 20 / 20 (100.00%) |
| pad | 22 | 22 | 22 / 22 (100.00%) |
| **Total** | **387** | **387** | **387 / 387 (100.00%)** |

The machine-readable inventory is [SDK_BOOT.csv](../progress/SDK_BOOT.csv), with
addresses, current source ownership and selection evidence. It starts with the
named families in SDK_FINGERPRINTS.json, adds the verified C module helpers and
named INCLUDE_ASM entries in these identified ranges:

- Kernel, SIF and file I/O: `0x001267A0..0x0012EE30` (before compiler constructors).
- Memory card: `0x00139EC8..0x0013AE70`.
- Pad: `0x0013B1D0..0x0013C478`.
- Configuration: `0x00155510..0x00155AE0`.
- Additional SIF RPC: `0x00155AE0..0x00156390` (before SVO3 interface code).
- Named `sceMpeg*` APIs in the boot aggregate.

Unclassified `func_*` entries and unnamed MPEG/graphics helpers are excluded.
Kernel functions originally written in assembly remain counted as assembly;
this report measures recovered C/C++, not merely whether retained bytes match.
Newlib, compiler runtime, third-party libraries and overlays are excluded.

Matching claims for the 387 tracked functions come from the linked-ELF slot audit
and per-function section comparison, not from names or retained assembly;
`check_sdk.py` covers the initial networking/DMA/multitap modules. This inventory
does not change source ownership or split any additional functions. See
[multitap verification](SDK_MTAP.md).
