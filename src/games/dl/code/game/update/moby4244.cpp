// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf14
#include "common.h"
#include "game_section.h"
#include "game_vu0.h"
#include "mathfunc_inline.h"
#include "guber/Hero.h"
#include "guber/GadgetBox.h"
#include "update/moby4244.h"

s32 GetActivePostFXMod(GadgetBox *box, s32 rootID) __asm__("GetActivePostFXMod");

static inline void m4244CopyXYZ(vec3 &dst, s128 src)
{
	float y = vecYFloat(src);
	dst.x = vecXFloat(src);
	dst.y = y;
	dst.z = vecZFloat(src);
}

void M4244_UpdateShotTargeting(MobyInstance *pMoby, tNW_GadgetEventMessage *pEvent) __asm__("M4244_UpdateShotTargeting");
GAME_SECTION(M4244_UpdateShotTargeting)
void M4244_UpdateShotTargeting(MobyInstance *pMoby, tNW_GadgetEventMessage *pEvent)
{
	if (pEvent->gadgetEventType != 8)
		return;

	update4244_t *pVar = (update4244_t *)pMoby->pVar;
	m4244CopyXYZ(pEvent->firingLoc, pVar->barrelPosTop.v);
	if (pMoby->subState) {
		m4244CopyXYZ(pEvent->targetDir, pVar->fireDir.v);
	} else {
		update4244_t *pOtherGunVars = (update4244_t *)pVar->pOtherGun->pVar;
		m4244CopyXYZ(pEvent->targetDir, pOtherGunVars->fireDir.v);
	}
	pEvent->extraData += 10 * GetActivePostFXMod(pVar->pUser->pGadgetBox, 2);
	pEvent->targetUID = pVar->targetUid;
	MobyInstance *target = pVar->pTarget;
	if (target) {
		s128 pos = vecLoadFree(target->pos.v);
		m4244CopyXYZ(pEvent->firingLoc, vecSub3Free(pVar->targetPos.v, pos));
	}
}

JUNK_ASM(func_004151E8,
	"\tsw $3, 0($6)\n"
	"\tnop\n");

void M4244_SetSoftAim(Weapon_ThirdPerson *settings) __asm__("M4244_SetSoftAim");
GAME_SECTION(M4244_SetSoftAim)
void M4244_SetSoftAim(Weapon_ThirdPerson *settings)
{
}

void M4244_GetSoftAim(Weapon_ThirdPerson *settings) __asm__("M4244_GetSoftAim");
GAME_SECTION(M4244_GetSoftAim)
void M4244_GetSoftAim(Weapon_ThirdPerson *settings)
{
}
