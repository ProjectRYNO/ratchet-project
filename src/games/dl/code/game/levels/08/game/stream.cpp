// Level image 08, .text piece game/stream at 0x00569d80 (0x11c8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(InitSoundDef, InitSoundDef);
SAME_AS_BOOT(func_00569DC0, func_0044D930);
SHARED(StopAllByType__15StreamInterface13STREAM_Type_eUiiPFPv_vPv, StopAllByType__15StreamInterface13STREAM_Type_eUiiPFPv_vPv);
SAME_AS_BOOT(StopAll___dupe2, StopAll___dupe2);
SAME_AS_BOOT(PauseAll, PauseAll);
SAME_AS_BOOT(UnPauseAll, UnPauseAll);
SAME_AS_BOOT(Play___dupe2, Play___dupe2);
SAME_AS_BOOT(Queue, Queue);
SAME_AS_BOOT(GetState, GetState);
SAME_AS_BOOT(func_0056A180, func_0044D930);
SHARED(func_0056A188, func_01_005B6FC8);
SAME_AS_BOOT(Start, Start);
SAME_AS_BOOT(Stop, Stop);
SAME_AS_BOOT(SetGain, SetGain);
SAME_AS_BOOT(SetMinMaxVolume, SetMinMaxVolume);
SAME_AS_BOOT(SetMinMaxRange, SetMinMaxRange);
SAME_AS_BOOT(func_0056A3D8, func_00448340);
SAME_AS_BOOT(Update___dupe54, Update___dupe54);
SAME_AS_BOOT(StreamsStopped, StreamsStopped);
SAME_AS_BOOT(WaitForStop, WaitForStop);
SAME_AS_BOOT(Alloc, Alloc);
SAME_AS_BOOT(Free, Free);
SAME_AS_BOOT(GetStreamFromHandle, GetStreamFromHandle);
SAME_AS_BOOT(CreateHandle, CreateHandle);
SAME_AS_BOOT(Initialize___dupe3, Initialize___dupe3);
SAME_AS_BOOT(AcquireResources, AcquireResources);
SAME_AS_BOOT(Start___dupe2, Start___dupe2);
SAME_AS_BOOT(SetGain___dupe2, SetGain___dupe2);
SAME_AS_BOOT(GetLocs, GetLocs);
SAME_AS_BOOT(Callback_PlayVAGStreamByLoc, Callback_PlayVAGStreamByLoc);
SAME_AS_BOOT(Callback_IsVAGStreamBuffered, Callback_IsVAGStreamBuffered);
SAME_AS_BOOT(Callback_SoundIsStillPlaying, Callback_SoundIsStillPlaying);
