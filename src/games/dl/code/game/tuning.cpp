#include "common.h"
#include "game_section.h"
#include "guber/LocalHero.h"


struct TN_Info { // 0x24
	/* 0x00 */ float heroDamageFactor;
	/* 0x04 */ float enemyDamageFactor;
	/* 0x08 */ float botThreatFactor;
	/* 0x0c */ float crateHealthFactor;
	/* 0x10 */ float crateAmmoPercent;
	/* 0x14 */ float ammoFromEnemyFactor;
	/* 0x18 */ float speedFactor;
	/* 0x1c */ float accuracyFactor;
	/* 0x20 */ float vehicleDamageFactor;
};

struct TN_Data { // 0xb8
	/* 0x00 */ float killedHp;
	/* 0x04 */ TN_Info info[5];
};
extern TN_Data TN_difficultyTuning __asm__("TN_difficultyTuning");
extern int TN_difficultyLevel __asm__("TN_difficultyLevel");
extern Hero *g_Hero[10] __asm__("g_Hero");
extern int Level __asm__("Level");
extern int mf_activeMissionIndex __asm__("mf_activeMissionIndex");
bool GB_VehicleHasPlayerLockedIn() __asm__("GB_VehicleHasPlayerLockedIn");
float MB_randRange(float min, float max) __asm__("MB_randRange");
int MB_rand(int max) __asm__("MB_rand");
int TN_CalculateAmmoFromEnemies(int killedHp) __asm__("TN_CalculateAmmoFromEnemies");


GAME_SECTION(TN_CalculateAmmoFromEnemies) int TN_CalculateAmmoFromEnemies(int killedHp)
{
	float heroMaxHp;
	int i;
	int ammoToSpawn;
	float spawnAmmoVariable;
	if (GB_VehicleHasPlayerLockedIn()) return 0;
	TN_difficultyTuning.killedHp += (float)killedHp;
	heroMaxHp = 0.0f;
	{
		Hero *pHero = g_Hero[0];
		for (i = 0; i < 10; i++, pHero = g_Hero[i]) {
			if (pHero) {
				float hp = pHero->maxHP;
				if (0.0f < hp && heroMaxHp < hp) heroMaxHp = hp;
			}
		}
	}
	ammoToSpawn = 0;
	{
		float factor = TN_difficultyTuning.info[TN_difficultyLevel].ammoFromEnemyFactor;
		float rnd = MB_randRange(1.0f, 2.0f);
		spawnAmmoVariable = heroMaxHp * factor * rnd;
	}
	if (Level == 0xf && mf_activeMissionIndex == 3 && MB_rand(4) == 0) spawnAmmoVariable = 0.0f;
	while (spawnAmmoVariable < TN_difficultyTuning.killedHp) {
		TN_difficultyTuning.killedHp -= spawnAmmoVariable;
		ammoToSpawn++;
		if (spawnAmmoVariable <= 0.0f) break;
	}
	return ammoToSpawn;
}

JUNK_ASM(func_004FBF38,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\tdaddu $2, $3, $0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x70\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x90\n"
	"\tnop\n");
