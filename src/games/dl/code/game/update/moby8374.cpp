#include "common.h"
#include "game_section.h"

#include "game_vu0.h"
#include "mathfunc_inline.h"
#include "guber/Hero.h"
#include "mobyutil.h"

typedef struct update8374 {
	/* 0x00 */ vec4 up;
	/* 0x10 */ vec4 vel;
	/* 0x20 */ s16 sTimer01;
	/* 0x22 */ s16 spad[1];
	/* 0x24 */ int randSeed;
	/* 0x28 */ int weaponSource;
	/* 0x2c */ Hero *pUser;
	/* 0x30 */ float damage;
} update8374_t;

extern "C" {
u8 M8374_BlobInitialized GAME_GP_DATA = 0;
/* Retail clears 25 words at 0x222380 and 0x2223e8. Keep the linker base and both addends. */
extern int blobTable0[] __asm__("misc_text_buffer+0x240");
extern int blobTable1[] __asm__("misc_text_buffer+0x2a8");
moby *CreateMoby(int, int);
void MB_setState(moby *, int, int);
}

extern "C"
moby *SpawnMoby_8374(vec4 vPos, vec4 vVel, vec4 vUp, Hero *pUser, int seed, float damage, int weaponSource);
/* SpawnMoby_8374 is built from moby8374Spawn.c. */

// D21: stranded delay-slot instructions and padding after a return. No incoming references.
JUNK_ASM(func_0041FD60,
	"\taddiu $29, $29, 0x130\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n"
	"\tsltu $2, $0, $2\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n");
