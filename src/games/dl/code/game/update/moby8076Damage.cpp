// GAME_EXTRA_FLAGS: -mno-split-addresses -mvu0-use-vf0-vf5
#include "sphereDamage.h"

void M8076_DamageSphere(moby *pMoby, sphereInit_t *pst) __asm__("M8076_DamageSphere");
GAME_SECTION(M8076_DamageSphere)
void M8076_DamageSphere(moby *pMoby, sphereInit_t *pst)
{
	applySphereDamage(pMoby, pst);
}
