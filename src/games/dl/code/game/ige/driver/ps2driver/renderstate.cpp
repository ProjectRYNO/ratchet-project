#include "common.h"
#include "game_section.h"

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/ige/driver/ps2driver/renderstate", TurnZBufferOff);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/ige/driver/ps2driver/renderstate", GetEngineReadyToRender);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/ige/driver/ps2driver/renderstate", PostEngineRender);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/ige/driver/ps2driver/renderstate", SetupTextureUploadTag);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/ige/driver/ps2driver/renderstate", DoTextureUploads);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/ige/driver/ps2driver/renderstate", func_00501980);
