#include "common.h"
#include "game_section.h"

int lookCamDisabledBase __asm__("D_21E570") GAME_GP_DATA = 0;

extern "C" {
GAME_SECTION(Cam4_IsLookCamDisabled)
int Cam4_IsLookCamDisabled(int cameraIndex)
{
	return *(int *)((unsigned int)&lookCamDisabledBase + (unsigned int)cameraIndex * sizeof(int));
}
}
