// Level image mp, .text piece game/mcstate at 0x004f0240 (0x1460 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(MCSTATE_TransToState, MCSTATE_TransToState);
SAME_AS_BOOT(UpdateMCState, UpdateMCState);
SAME_AS_BOOT(csf_init, csf_init);
SAME_AS_BOOT(csf_good_save, csf_good_save);
SAME_AS_BOOT(csf_good_load, csf_good_load);
SAME_AS_BOOT(csf_prompt_warning__Fv, csf_prompt_autosave_warning);
SAME_AS_BOOT(csf_prompt_autosave_warning__Fv, csf_prompt_autosave_warning);
SAME_AS_BOOT(csf_nocard, csf_nocard);
SAME_AS_BOOT(csf_changed, csf_changed);
SAME_AS_BOOT(csf_wait_for_card, csf_wait_for_card);
SAME_AS_BOOT(csf_unformatted, csf_unformatted);
SAME_AS_BOOT(csf_prompt_format, csf_prompt_format);
SAME_AS_BOOT(csf_format_pending, csf_format_pending);
SAME_AS_BOOT(csf_formatting, csf_formatting);
SAME_AS_BOOT(csf_formatted, csf_formatted);
SAME_AS_BOOT(csf_check_save, csf_check_save);
SAME_AS_BOOT(csf_checking_save, csf_checking_save);
SAME_AS_BOOT(csf_nosave, csf_nosave);
SAME_AS_BOOT(csf_prompt_create_save, csf_prompt_create_save);
SAME_AS_BOOT(csf_create_save_pending, csf_create_save_pending);
SAME_AS_BOOT(csf_creating_save, csf_creating_save);
SAME_AS_BOOT(csf_init_save, csf_init_save);
SAME_AS_BOOT(csf_init_load, csf_init_load);
SAME_AS_BOOT(csf_newcard, csf_newcard);
SAME_AS_BOOT(csf_prompt_format_failed, csf_prompt_format_failed);
SAME_AS_BOOT(csf_prompt_create_failed, csf_prompt_create_failed);
SAME_AS_BOOT(csf_no_room, csf_no_room);
SAME_AS_BOOT(csf_prompt_load_failed, csf_prompt_load_failed);
SAME_AS_BOOT(csf_loading, csf_loading);
SAME_AS_BOOT(csf_prompt_save_failed, csf_prompt_save_failed);
SAME_AS_BOOT(csf_saving, csf_saving);
SAME_AS_BOOT(csf_auto_saving, csf_auto_saving);
SAME_AS_BOOT(csf_prompt_begin_unformatted, csf_prompt_begin_unformatted);
SAME_AS_BOOT(csf_prompt_begin_nosave, csf_prompt_begin_nosave);
SAME_AS_BOOT(csf_prompt_save_overwrite, csf_prompt_save_overwrite);
SAME_AS_BOOT(func_004F11E8, func_00465AA0);
SAME_AS_BOOT(MCSTATE_SetSaveSlotUponSaveCreationTo, MCSTATE_SetSaveSlotUponSaveCreationTo);
SAME_AS_BOOT(func_004F1220, func_00465AD8);
SAME_AS_BOOT(MCSTATE_LoadGame, MCSTATE_LoadGame);
SAME_AS_BOOT(MCSTATE_SaveGame, MCSTATE_SaveGame);
SAME_AS_BOOT(MCSTATE_GetState, GetLastFreezeDialogType);
SAME_AS_BOOT(MCSTATE_SetCommand, MCSTATE_SetCommand);
SAME_AS_BOOT(MCSTATE_ClearCommand, MCSTATE_ClearCommand);
SAME_AS_BOOT(MCSTATE_CommandIsSet, MCSTATE_CommandIsSet);
SAME_AS_BOOT(MCSTATE_SetResponse, SetPmMemory);
SAME_AS_BOOT(MCSTATE_ClearResponse, Boot_ResetTimeOutCounter);
SHARED(func_004F1668, func_004F1668);
