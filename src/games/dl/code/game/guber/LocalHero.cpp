#include "common.h"
#include "game_section.h"
#include "LocalHero.h"

void UpdateCommand(LocalHero *) __asm__("UpdateCommand");

GAME_SECTION(UpdateCommand) void UpdateCommand(LocalHero *self)
{
}
