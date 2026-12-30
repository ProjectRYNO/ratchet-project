# Deadlocked documentation

See the [main Deadlocked README](../README.md#boot-elf-decompilation-progress) for
boot ELF decompilation and byte-matching progress by section. Level overlays are
tracked separately in [levels](levels/README.md).

| Folder | Documents and data |
| --- | --- |
| levels | [Level code images, names and split pipeline](levels/README.md) |
| progress | [Function tracker, byte status, and research notes](progress/README.md) |
| build | [ELF reconstruction and build history](build/ELF_REBUILD.md), [VU microcode (.vutext)](build/VU_MICROCODE.md) |
| sound | [989snd decompilation notes](sound/989SND_REUSE.md), [function inventory](sound/989SND_INVENTORY.csv) |
| libraries | [Boot ELF library/folder inventory](libraries/BOOT_LIBRARY_INVENTORY.md), [iksemel decompilation and validation](libraries/IKSEMEL.md), [SVO3](libraries/SVO3.md), [Medius compiler and exact matches](libraries/MEDIUS.md), [SDK compiler profile](libraries/SDK.md), [IGE GUI engine](libraries/IGE.md) |
| symbols | [Global mapping notes](symbols/GLOBAL_VARIABLES.md), [retail inventory](symbols/GLOBAL_VARIABLES.csv), [unmapped prototype globals](symbols/GLOBALS_UNMAPPED.csv) |
| types | [Recovered layouts](types/RECOVERED_TYPES.md), [machine-readable inventory](types/RECOVERED_TYPES.json), [style reference](types/STYLE.md) |

AI instructions and skills are grouped in [.agents](../../../../.agents/README.md).
The [Deadlocked AI guide](../../../../.agents/guides/DEADLOCKED.md) contains current
build and test commands. Shared technical documents start at
[docs/README.md](../../../../docs/README.md).

The CSV/JSON files under symbols and types are also inputs to verification tools.
When moving or renaming them, update the readers and clean-build copy paths.
