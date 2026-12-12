#ifndef TUNING_H
#define TUNING_H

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

#endif
