#include "common.h"

#include "game_section.h"
#include "Hero.h"
#include "HeroInitBodyState.h"
#include "../network/nwObjects.h"

extern s32 g_nethash;
extern u32 kInvalidUID;
Hero *GB_GetHeroFromUID(u32) __asm__("GB_GetHeroFromUID");
void GB_SetGunpointMobyIfTarget(Hero *) __asm__("GB_SetGunpointMobyIfTarget");

GAME_SECTION(GB_SetGunpointMobyIfTarget) void GB_SetGunpointMobyIfTarget(Hero *hero)
{
	register u8 connected __asm__("$4") = 0;
	if (hero && hero->state != HERO_STATE_DROPPED && hero->pNetPlayer) {
		register s32 valid __asm__("$2") = hero->pNetPlayer->pNetPlayerData != 0;
		connected = valid;
	}

	register s32 test __asm__("$2") = (u8)connected;
	if (test && !hero->isLocal) {
		u32 targetUid = hero->pNetPlayer->pNetPlayerData->remoteTarget ^ g_nethash;
		if (targetUid != kInvalidUID) {
			Hero *target = GB_GetHeroFromUID(targetUid);
			if (target)
				hero->attack.pGunPointMoby = target->pMoby;
		}
	}
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Targeting", func_0054AF48);
