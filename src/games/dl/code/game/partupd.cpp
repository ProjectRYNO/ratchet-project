#include "common.h"
#include "game_section.h"
#include "mobyutil.h"
#include "guber/Hero.h"
#include "camera.h"
#include "mathfunc_inline.h"
#include "update/moby167.h"

struct part;
part *CreatePart(int) __asm__("CreatePart");
part *SpawnPart_097_Main(part *, vec4 &, vec4 &, int, int, int, int, int, float, float, float, int) __asm__("SpawnPart_097_Main") GAME_SAVE_GPR128;
part *SpawnPart_097(vec4 &pos, vec4 &vel, int frames, int rgb, int rotSp, int initAlpha, int endAlpha, float initScale, float endScale, float gravity, int texID) __asm__("SpawnPart_097");

void SpawnPart_002_Main(part *, vec4 &, vec4 &, vec4 &, int, int, int, int, int, int) __asm__("SpawnPart_002_Main");
part *SpawnPart_002(vec4 &pos, vec4 &initVel, vec4 &finalVel, int initRGBA, int finalRGBA, int shootTimer, int slowTimer, int fadeTimer, int textureType) __asm__("SpawnPart_002") GAME_SAVE_GPR128;
struct Part {
	/* 0x00 */ char unk00;
	/* 0x01 */ unsigned char type;
	/* 0x02 */ unsigned char tex;
	/* 0x03 */ unsigned char gs_alpha;
	/* 0x04 */ int rgba;
	/* 0x08 */ unsigned char rot;
	/* 0x09 */ unsigned char draw_dist;
	/* 0x0a */ short timer;
	/* 0x0c */ float scale;
	/* 0x10 */ s128 pos;
	/* 0x20 */ int update[8];
};
struct Part004 {
	/* 0x00 */ s128 vel;
	/* 0x10 */ int beginColor;
	/* 0x14 */ int endColor;
	/* 0x18 */ short maxScale;
	/* 0x1a */ short startScale;
	/* 0x1c */ int lifeSpan;
};
extern unsigned char *PartClassTexs[128] __asm__("PartClassTexs");
extern "C" int rand();
part *SpawnPart_004(vec4 &pos, vec4 &vel, int beginColor, int endColor, int lifeSpan, int startScale, int maxScale, int additive) __asm__("SpawnPart_004");
struct Part021 {
	/* 0x00 */ char unk00;
	/* 0x01 */ unsigned char b1;
	/* 0x02 */ unsigned char tex;
	/* 0x03 */ unsigned char flags;
	/* 0x04 */ int rgba;
	/* 0x08 */ unsigned char rot;
	/* 0x09 */ unsigned char b9;
	/* 0x0a */ short timer;
	/* 0x0c */ float scale;
	/* 0x10 */ s128 pos;
	/* 0x20 */ char vars[0x20];
};
struct Part021Vars {
	/* 0x00 */ s128 vel;
	/* 0x10 */ int beginRGBA;
	/* 0x14 */ int endRGBA;
	/* 0x18 */ short numFrames;
	/* 0x1a */ short master;
	/* 0x1c */ float maxScale;
};
part *SpawnPart_021(vec4 &pos, vec4 &vel, int beginRGBA, int endRGBA, float maxScale, int numFrames, int master) __asm__("SpawnPart_021");

struct Part035 {
	/* 0x00 */ s128 vel;
	/* 0x10 */ int type;
	/* 0x14 */ int lifespan;
	/* 0x18 */ float z;
	/* 0x1c */ float rate;
};
float MB_randRange(float, float) __asm__("MB_randRange");
int MB_rand(int) __asm__("MB_rand");
part *SpawnPart_035(vec4 &pos, vec4 &vel, int type, int lifespan) __asm__("SpawnPart_035");



















/* mathfunc_inline.h-style vec4::SetW, taking the bits of w: the word is moved into a VU register and merged with vmove.w */
static inline void partVecSetWBits(s128 &v, int wBits)
{
	register s128 t __asm__("$3");
	register int bits __asm__("$6");
	MMI_OP("lui %0, %1\n\tori %0, %0, %2" : "=r"(bits) : "i"((wBits >> 16) & 0xffff), "i"(wBits & 0xffff));
	MMI_OP("dsll32 %0, %1, 0\n\tpcpyld %0, %0, $0" : "=r"(t) : "r"(bits));
	s128 vv = v;
	VU0_OP("vmove.w %0, %1" : "+j"(vv) : "j"(t));
	v = vv;
}

/* mathfunc_inline.h-style vec4::SetW, taking w as a float: the bits are shifted into the w word, moved into a VU register and merged with vmove.w */
static inline void partVecSetW(s128 &v, float w_)
{
	int _tmp1 = *(int *)&w_;
	long _tmp2 = (long)_tmp1 << 32;
	s128 tmp;
	MMI_OP("pcpyld %0, %1, $0" : "=r"(tmp) : "r"(_tmp2));
	register s128 cur __asm__("vf1") = v;
	register s128 t __asm__("vf2") = vecFromBitsFree(tmp);
	cur = vecCopyWFree(cur, t);
	v = cur;
}
struct Part022Vars {
	/* 0x00 */ s128 vel;
	/* 0x10 */ int beginRGBA;
	/* 0x14 */ int endRGBA;
	/* 0x18 */ short numFrames;
	/* 0x1a */ short pad1a;
	/* 0x1c */ float scaleStep;
};
void SpawnPart_022(vec4 &pos, vec4 &vel, int beginRGBA, int endRGBA, float maxScale, int numFrames) __asm__("SpawnPart_022");

struct Part002 {
	/* 0x00 */ int vel1;
	/* 0x04 */ int vel2;
	/* 0x08 */ int rgba1;
	/* 0x0c */ int rgba2;
	/* 0x10 */ short shootTimer;
	/* 0x12 */ short slowTimer;
	/* 0x14 */ short fadeTimer;
	/* 0x16 */ short initScale;
	/* 0x18 */ short finalScale;
};
void MB_compressVector(s128 v, int &c) __asm__("MB_compressVector");
s128 MB_decompressVector(int &c) __asm__("MB_decompressVector");
void SpawnPart_002_Main(part *, vec4 &, vec4 &, vec4 &, int, int, int, int, int, int) __asm__("SpawnPart_002_Main") GAME_SAVE_GPR128;
/* SpawnPart_002_Main is built from partupd002.c. */

GAME_SAVE_GPR128_PRIMER(partupd_SaveGpr128Primer);

GAME_SECTION(SpawnPart_002) part *SpawnPart_002(vec4 &pos, vec4 &initVel, vec4 &finalVel, int initRGBA, int finalRGBA, int shootTimer, int slowTimer, int fadeTimer, int textureType)
{
	part *pPart = CreatePart(2);
	if (pPart) {
		SpawnPart_002_Main(pPart, pos, initVel, finalVel, initRGBA, finalRGBA, shootTimer, slowTimer, fadeTimer, textureType);
	}
	return pPart;
}

JUNK_ASM(func_00491B80,
	"\taddiu $29, $29, 0x60\n"
	"\tnop\n");

GAME_SECTION(SpawnPart_004) part *SpawnPart_004(vec4 &pos, vec4 &vel, int beginColor, int endColor, int lifeSpan, int startScale, int maxScale, int additive)
{
	Part *pPart = (Part *)CreatePart(4);
	if (pPart) {
		s128 tmp = pos.v;
		pPart->draw_dist = 0xa4;
		pPart->pos = tmp;
		pPart->rgba = beginColor;
		if (additive) pPart->gs_alpha = 0x48;
		else pPart->gs_alpha = 0x44;
		pPart->type = 0;
		pPart->tex = *PartClassTexs[4];
		pPart->rot = rand();
		pPart->scale = 0.0f;
		pPart->pos = pos.v;
		Part004 *pVar = (Part004 *)pPart->update;
		s128 tmp2 = vel.v;
		pPart->timer = lifeSpan;
		pVar->vel = tmp2;
		pVar->lifeSpan = lifeSpan;
		pVar->beginColor = beginColor;
		pVar->endColor = endColor;
		pVar->maxScale = maxScale;
		pVar->startScale = startScale;
	}
	return (part *)pPart;
}

JUNK_ASM(func_00491C88,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xd0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");

extern float gs_usage __asm__("gs_usage");
extern float cpu_usage __asm__("cpu_usage");
struct Part011 { // 0x20
	/* 0x00 */ vec4 vel;
	/* 0x10 */ int beginRGBA;
	/* 0x14 */ int endRGBA;
	/* 0x18 */ char totalTime;
	/* 0x19 */ char stateFlags;
	/* 0x1a */ char generationCount;
	/* 0x1b */ unsigned char lifeSpan;
	/* 0x1c */ float maxScale;
};
part *SpawnPart_011(vec4 &pos, vec4 &vel, int beginRGBA, int endRGBA, float maxScale, int numFrames, int totalTime, float randomVelSpeed, int generationCount, int state) __asm__("SpawnPart_011");
/* SpawnPart_011 is built from partupd011.c. */

JUNK_ASM(func_00491FA8,
	"\taddiu $29, $29, 0x80\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x70\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n");

struct Part015 {
	/* 0x00 */ s128 vel;
	/* 0x10 */ int beginRGBA;
	/* 0x14 */ int endRGBA;
	/* 0x18 */ short lifeSpan;
	/* 0x1a */ short master;
	/* 0x1c */ float maxScale;
};
part *SpawnPart_015(vec4 &pos, vec4 &vel, int beginRGBA, int endRGBA, float maxScale, int numFrames, int master, int useTex, int useGsAlpha, int heroAddExt) __asm__("SpawnPart_015") GAME_SAVE_GPR128;
/* SpawnPart_015 is built from partupd015.c. */

JUNK_ASM(func_00492130,
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x70\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xb0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");

GAME_SECTION(SpawnPart_021) part *SpawnPart_021(vec4 &pos, vec4 &vel, int beginRGBA, int endRGBA, float maxScale, int numFrames, int master)
{
	Part021 *pPart;
	if (numFrames == 0) return 0;
	pPart = (Part021 *)CreatePart(0x15);
	if (pPart) {
		s128 tmp = pos.v;
		pPart->rgba = beginRGBA;
		pPart->b1 = 0;
		pPart->scale = maxScale;
		pPart->b9 = 0xa4;
		pPart->flags = 0x48;
		pPart->pos = tmp;
		pPart->rot = rand();
		unsigned char tex = *PartClassTexs[0x15];
		pPart->timer = numFrames;
		pPart->tex = tex;
		Part021Vars *pVar = (Part021Vars *)pPart->vars;
		pVar->numFrames = numFrames;
		pVar->maxScale = maxScale;
		pVar->beginRGBA = beginRGBA;
		pVar->endRGBA = endRGBA;
		pVar->master = master;
		s128 tmp2 = vel.v;
		pVar->vel = tmp2;
	}
	return (part *)pPart;
}

JUNK_ASM(func_00492240,
	"\taddiu $29, $29, 0x80\n"
	"\tnop\n");

GAME_SECTION(SpawnPart_022) void SpawnPart_022(vec4 &pos, vec4 &vel, int beginRGBA, int endRGBA, float maxScale, int numFrames)
{
	Part *pPart = (Part *)CreatePart(0x16);
	if (pPart) {
		pPart->rgba = beginRGBA;
		pPart->type = 0;
		pPart->draw_dist = 0x74;
		pPart->gs_alpha = 0x44;
		pPart->scale = maxScale * 0.2f;
		pPart->rot = rand();
		Part022Vars *pVar = (Part022Vars *)pPart->update;
		unsigned char tex = *PartClassTexs[0x16];
		pPart->timer = numFrames;
		pPart->tex = tex;
		pVar->numFrames = numFrames;
		pVar->scaleStep = (maxScale - pPart->scale) / (float)numFrames;
		pVar->beginRGBA = beginRGBA;
		pVar->endRGBA = endRGBA;
		pVar->vel = vel.v;
		s128 p = pos.v;
		partVecSetWBits(pVar->vel, 0x39b4968d); /* 0.000344444f */
		pPart->pos = p;
	}
}

float MB_randRange2(float, float) __asm__("MB_randRange2");
struct Part023 { // 0x20
	/* 0x00 */ int rgb;
	/* 0x04 */ int state;
	/* 0x08 */ short rotDir;
	/* 0x0a */ u8 initAlpha;
	/* 0x0b */ u8 initTimer;
	/* 0x0c */ float scale;
	/* 0x10 */ s128 vel;
};
part *SpawnPart_023(vec4 &v, float maxDev, float scaleMin, float scaleMax, int rotSpeed, vec4 &vel, float initScale, int color, int addHeroExt) __asm__("SpawnPart_023");
/* SpawnPart_023 is built from partupd023.c. */

JUNK_ASM(func_00492530,
	"\taddiu $29, $29, 0x60\n"
	"\tnop\n");

struct Part025 {
	/* 0x00 */ s128 vel;
	/* 0x10 */ float r;
	/* 0x14 */ float g;
	/* 0x18 */ float b;
	/* 0x1c */ float alpha;
};
u32 Float_To_RGBA(float, float, float, float) __asm__("Float_To_RGBA");
void SpawnPart_025(vec4 &pos, vec4 &vel, int color, float scale, float grav) __asm__("SpawnPart_025");
GAME_SECTION(SpawnPart_025) void SpawnPart_025(vec4 &pos, vec4 &vel, int color, float scale, float grav)
{
	Part *pPart = (Part *)CreatePart(0x19);
	if (pPart) {
		Part025 *pVar;
		pPart->pos = pos.v;
		pVar = (Part025 *)pPart->update;
		if (color == 0) {
			pPart->rgba = Float_To_RGBA(1.0f, 1.0f, 1.0f, 0.6f);
			pVar->r = 1.0f;
			pVar->g = 1.0f;
			pVar->b = 1.0f;
		} else {
			pPart->rgba = Float_To_RGBA(1.0f, 1.0f, 1.0f, 0.6f);
			pVar->r = -1.0f;
			pVar->g = -1.0f;
			pVar->b = -1.0f;
		}
		pPart->draw_dist = 0x44;
		pPart->gs_alpha = 0x48;
		pPart->type = 0;
		if (scale < 0.0f)
			pPart->scale = MB_randRange(5000.0f, 30000.0f);
		else
			pPart->scale = scale;
		pPart->rot = 0;
		{
			int _tmp1 = *(int *)&grav;
			s128 _tmp2;
			s128 tmp;
			MMI_OP("dsll32 %0, %1, 0" : "=r"(_tmp2) : "r"(_tmp1));
			MMI_OP("pcpyld %0, %1, $0" : "=r"(tmp) : "r"(_tmp2));
			register s128 t __asm__("vf2") = vecFromBitsFree(tmp);
			pPart->tex = *PartClassTexs[0x19];
			pVar->alpha = 0.6f;
			pPart->timer = 0x50;
			register s128 cur __asm__("vf1") = vel.v;
			pVar->vel = cur;
			cur = vecCopyWFree(cur, t);
			pVar->vel = cur;
		}
	}
}

JUNK_ASM(func_004926C8,
	"\taddiu $29, $29, 0x70\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n");

struct LinePart {
	/* 0x00 */ char i_class;
	/* 0x01 */ char type;
	/* 0x02 */ char tex;
	/* 0x03 */ char gs_alpha;
	/* 0x04 */ int rgba;
	/* 0x08 */ char pad;
	/* 0x09 */ char draw_dist;
	/* 0x0a */ short timer;
	/* 0x0c */ int rgba2;
	/* 0x10 */ s128 pos;
	/* 0x20 */ s128 pos2;
	/* 0x30 */ int update[4];
};

/* A zero vector in partupd's data. */
extern vec4 D_21F420 __asm__("D_21F420");
struct Part028 { // 0x20
	/* 0x00 */ mtx3 *rotmatrix;
	/* 0x04 */ float alpha;
	/* 0x08 */ float rot;
	/* 0x0c */ float asign;
	/* 0x10 */ vec4 vel;
};


void SpawnPart_028(vec4 &pos, mtx3 *rotmat, float vel) __asm__("SpawnPart_028");
/* SpawnPart_028 is built from partupd028.c. */

extern int part029_styles[] __asm__("part029_styles");
LinePart *SpawnPart_029(vec4 &pos, vec4 &vel, u8 frames, float gravity, float speed, int rgba, u8 cStyle) __asm__("SpawnPart_029");
/* SpawnPart_029 is built from partupd029.c. */

JUNK_ASM(func_00492B70,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n");

struct Part034 {
	/* 0x00 */ vec3 vel;
	/* 0x0c */ float scale;
	/* 0x10 */ float waterHeight;
	/* 0x14 */ float rot;
	/* 0x18 */ float rotSpeed;
	/* 0x1c */ float rate;
};
int MB_randRangeInt(int, int) __asm__("MB_randRangeInt");
float MB_randRot() __asm__("MB_randRot");
int MB_rand(int) __asm__("MB_rand");
float CollWaterHeight(vec4 pos, moby *) __asm__("CollWaterHeight");
extern int g_gameType __asm__("g_gameType");
extern Hero *g_Hero[10] __asm__("g_Hero");
part *SpawnPart_034(vec4 &pos, vec3 &vel, int rgba, float scale, float waterHeight) __asm__("SpawnPart_034");
GAME_SECTION(SpawnPart_034) part *SpawnPart_034(vec4 &pos, vec3 &vel, int rgba, float scale, float waterHeight)
{
	Part *pPart = (Part *)CreatePart(0x22);
	if (pPart) {
		Part034 *pVar = (Part034 *)pPart->update;
		pPart->rgba = rgba;
		pPart->type = 0;
		pPart->draw_dist = 0x44;
		pPart->gs_alpha = 0x44;
		pVar->scale = MB_randRange(0.75f, 1.25f) * scale;
		pPart->scale = 5250.0f;
		pPart->rot = MB_randRangeInt(-10, 10) - 0x80;
		pPart->tex = *PartClassTexs[0x22];
		pPart->timer = MB_randRangeInt(70, 140);
		if (waterHeight == -1.0f) {
			if (g_gameType == 0) {
				// Retail loads the next slot at the loop bottom, including g_Hero[10] on the last pass.
				int i = 0;
				Hero *pHero = g_Hero[0];
				do {
					if (pHero) {
						if (pHero->state == 0x30) pVar->waterHeight = ((vec4f *)&pHero->pos)->z + 0.4f;
						else pVar->waterHeight = pHero->ground.waterHeight;
					}
					pHero = g_Hero[++i];
				} while (i < 10);
			} else {
				pVar->waterHeight = CollWaterHeight(pos, 0);
			}
		} else {
			pVar->waterHeight = waterHeight;
		}
		pVar->rot = MB_randRot();
		pVar->rotSpeed = MB_randRange(0.029088823f, 0.11635529f);
		pVar->rate = MB_randRange(0.008333334f, 0.023333333f);
		pVar->vel.x = vel.x;
		pVar->vel.y = vel.y;
		pVar->vel.z = vel.z;
		pPart->pos = pos.v;
	}
	return (part *)pPart;
}

JUNK_ASM(func_00492D78,
	"\taddiu $29, $29, 0x70\n"
	"\tnop\n");

GAME_SECTION(SpawnPart_035) part *SpawnPart_035(vec4 &pos, vec4 &vel, int type, int lifespan)
{
	Part *pPart = (Part *)CreatePart(0x23);
	if (pPart) {
		s128 tmp = pos.v;
		pPart->type = 0;
		pPart->pos = tmp;
		pPart->rgba = 0x80808080;
		pPart->draw_dist = 0x12;
		pPart->gs_alpha = 0x44;
		pPart->scale = MB_randRange(10500.0f, 16800.0f);
		Part035 *pVar = (Part035 *)pPart->update;
		pPart->tex = *PartClassTexs[0x23];
		s128 tmp2 = vel.v;
		pVar->vel = tmp2;
		pVar->lifespan = lifespan;
		pVar->type = type;
		pVar->z = ((float *)&pPart->pos)[2];
		if (type == 2) pVar->z = 0.0f;
		pVar->rate = MB_randRange(0.0029166667f, 0.005f);
	}
	return (part *)pPart;
}

JUNK_ASM(func_00492E88,
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x60\n"
	"\tnop\n");

static inline void part044Vec3Set(vec3 *t, vec4 &src)
{
	s128 p = src.v;
	t->x = vecXFloat(p);
	t->y = vecYFloat(p);
	t->z = vecZFloat(p);
}
struct Part044 {
	/* 0x00 */ vec3 vel;
	/* 0x0c */ float gravity;
	/* 0x10 */ char rotSpeed;
	/* 0x11 */ u8 r;
	/* 0x12 */ u8 g;
	/* 0x13 */ u8 b;
	/* 0x14 */ float scaleSpeed;
	/* 0x18 */ float damp;
	/* 0x1c */ short frames;
	/* 0x1e */ short alpha;
};
part *SpawnPart_044(vec4 &pos, vec4 &vel, int frames, int alpha, int rgb, int rot, float initScale, float scaleSpeed, float damp, float gravity, float heroExternalMovementMultiplier) __asm__("SpawnPart_044");
GAME_SECTION(SpawnPart_044) part *SpawnPart_044(vec4 &pos, vec4 &vel, int frames, int alpha, int rgb, int rot, float initScale, float scaleSpeed, float damp, float gravity, float heroExternalMovementMultiplier)
{
	Part *pPart = (Part *)CreatePart(0x2c);
	if (pPart) {
		Part044 *pVar;
		register s128 cur __asm__("vf1");
		s128 tmp;
		cur = pos.v;
		int _tmp1 = *(int *)&heroExternalMovementMultiplier;
		// Retail keeps the float bits in $4: the shift owns $2 and $3 stays free.
		register s128 _tmp2 __asm__("$2");
		pPart->scale = initScale;
		MMI_OP("dsll32 %0, %1, 0" : "=&r"(_tmp2) : "r"(_tmp1) : "$3");
		MMI_OP("pcpyld %0, %1, $0" : "=r"(tmp) : "r"(_tmp2));
		pPart->pos = cur;
		register s128 t __asm__("vf2") = vecFromBitsFree(tmp);
		cur = vecCopyWFree(cur, t);
		pPart->type = 0;
		pPart->pos = cur;
		pPart->rgba = (alpha << 24) | rgb;
		pPart->gs_alpha = 0x48;
		pPart->draw_dist = 0x44;
		pPart->rot = MB_rand(0xff);
		pVar = (Part044 *)pPart->update;
		pPart->tex = *PartClassTexs[0x2c];
		pPart->timer = frames;
		part044Vec3Set(&pVar->vel, vel);
		pVar->rotSpeed = rot;
		pVar->scaleSpeed = scaleSpeed;
		pVar->damp = damp;
		pVar->g = rgb >> 8;
		pVar->r = rgb;
		pVar->b = rgb >> 16;
		pVar->frames = frames;
		pVar->alpha = alpha;
		pVar->gravity = gravity;
	}
	return (part *)pPart;
}

JUNK_ASM(func_00493038,
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n");

struct Part045 { // 0x20
	/* 0x00 */ vec4 vel;
	/* 0x10 */ float expandSpeed;
	/* 0x14 */ float *zHeight;
};
part *SpawnPart_045(vec4 &pos, float size, float *zHeight, int useNewRGBA, float expandSpeed) __asm__("SpawnPart_045");
GAME_SECTION(SpawnPart_045) part *SpawnPart_045(vec4 &pos, float size, float *zHeight, int useNewRGBA, float expandSpeed)
{
	Part *pPart = (Part *)CreatePart(0x2d);
	if (pPart) {
		float rr;
		register float rs __asm__("$f0");
		Part045 *pVar;
		int rgba;
		pPart->pos = pos.v;
		rgba = (useNewRGBA == -1) ? ((MB_rand(6) + 0x14) << 24) | 0x808080 : useNewRGBA;
		pPart->rgba = rgba;
		pPart->draw_dist = 0x21;
		pPart->gs_alpha = 0x48;
		pPart->type = 1;
		pPart->tex = *PartClassTexs[0x2d];
		pVar = (Part045 *)pPart->update;
		pPart->rot = rand();
		pPart->scale = size * 210000.0f;
		pPart->timer = 4;
		rr = MB_randRot();
		rs = MB_randRange(0.0015f, 0.0025f);
		{
			register s128 a __asm__("vf15");
			s128 sc;
			s128 zw;
			register s128 xy __asm__("$2");
			register s128 v __asm__("$3");
			vec2 sincos;
			register s128 bits __asm__("$4"); FLOAT_BITS_REG(bits, rr);
			a = bits;
			MMI_OP("addiu $4, $0, 0\n\taddiu $2, $0, 0\n\tpextlw %0, $4, $2" : "=r"(zw) : : "$2", "$4");
			sc = vecSinCos(a);
			{
				s128 ry;
				register float sn __asm__("$f2");
				register float cs __asm__("$f3");
				float vx;
				float vy;
				sn = vecLowFloat(sc);
				ry = wordsYzx(sc);
				cs = vecLowFloat(ry);
				vy = cs * rs;
				vx = sn * rs;
				sincos.x = sn;
				sincos.y = cs;
				{
					register int bx __asm__("$7") = floatBits(vx);
					register int by __asm__("$6") = floatBits(vy);
					VU0_ASM("pextlw %0, %1, %2" : "=r"(xy) : "r"(by), "r"(bx));
				}
			}
			{
				s128 vel = pVar->vel.v;
				v = wordsJoinLow(zw, xy);
				VU0_OP("vmove.xyz %0, %1" : "+j"(vel) : "j"(v));
				pVar->vel.v = vel;
			}
		}
		pVar->expandSpeed = expandSpeed;
		pVar->zHeight = zHeight;
	}
	return (part *)pPart;
}

struct Part046 {
	/* 0x00 */ s128 vel;
	/* 0x10 */ float rot;
	/* 0x14 */ float rotSpeed;
	/* 0x18 */ int lifespan;
};
part *SpawnPart_046(vec4 &pos, vec4 &vel, int lifespan, float scale, float rotSpeed) __asm__("SpawnPart_046");
GAME_SECTION(SpawnPart_046) part *SpawnPart_046(vec4 &pos, vec4 &vel, int lifespan, float scale, float rotSpeed)
{
	Part *pPart = (Part *)CreatePart(0x2e);
	if (pPart) {
		Part046 *pVar = (Part046 *)pPart->update;
		pPart->pos = pos.v;
		pPart->rgba = ((MB_rand(10) + 0x26) << 24) | 0x808080;
		pPart->draw_dist = 0x21;
		pPart->gs_alpha = 0x48;
		pPart->type = 1;
		pPart->tex = *PartClassTexs[0x2e];
		pPart->timer = 5;
		pPart->scale = scale * 210000.0f;
		pVar->vel = vel.v;
		pVar->rot = MB_randRange(0.0f, 256.0f);
		pPart->rot = (int)pVar->rot;
		pVar->rotSpeed = rotSpeed;
		pVar->lifespan = lifespan;
	}
	return (part *)pPart;
}

JUNK_ASM(func_004932C8,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n");


struct Part053 { // 0x20
	/* 0x00 */ float initScale;
	/* 0x04 */ float finalScale;
	/* 0x08 */ short initTime;
	/* 0x0a */ char rotSpeed;
	/* 0x0b */ char initAlpha;
	/* 0x0c */ vec3 vel;
	/* 0x18 */ float gravity;
	/* 0x1c */ short alphaSub;
	/* 0x1e */ short pad;
};
part *SpawnPart_053(vec4 &pos, int lifeTime, float initScale, float finalScale, int initRGBA, int flags, int rotSpeed, vec4 vel, float gravity, int addHeroExt) __asm__("SpawnPart_053");
/* SpawnPart_053 is built from partupd053.c. */

JUNK_ASM(func_004934A8,
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x60\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x70\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x60\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n");

struct Part064 { // 0x20
	/* 0x00 */ s128 vel;
	/* 0x10 */ float height;
	/* 0x14 */ float gravity;
	/* 0x18 */ int endRGBA;
};
part *SpawnPart_064(vec4 &pos, vec4 &vel, int noFallTime, float scale, float height, int startRGBA, int endRGBA, int additive, float gravity) __asm__("SpawnPart_064");
GAME_SECTION(SpawnPart_064) part *SpawnPart_064(vec4 &pos, vec4 &vel, int noFallTime, float scale, float height, int startRGBA, int endRGBA, int additive, float gravity)
{
	Part *pPart = (Part *)CreatePart(0x40);
	if (pPart) {
		s128 p = pos.v;
		pPart->draw_dist = 0x21;
		pPart->pos = p;
		Part064 *pVar = (Part064 *)pPart->update;
		pPart->gs_alpha = additive ? 0x48 : 0x44;
		pPart->type = 0;
		pPart->tex = PartClassTexs[0x40][1];
		pPart->rgba = startRGBA;
		pPart->scale = scale * 210000.0f;
		pPart->rot = (int)MB_randRange(0.0f, 255.0f);
		pPart->timer = noFallTime;
		pVar->vel = vel.v;
		pVar->height = height;
		pVar->gravity = gravity;
		pVar->endRGBA = endRGBA;
	}
	return (part *)pPart;
}

JUNK_ASM(func_00493618,
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xa0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xb0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x60\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n");

part *SpawnPart_074(MobyInstance *pParent, vec4 &pos, vec4 &vel, Part074_fixed *fixed, int additive) __asm__("SpawnPart_074");

/* SpawnPart_074 is built from partupd074.c. */

JUNK_ASM(func_00493820,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x80\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x80\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xe0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n");

void SpawnPart_085(void) __asm__("SpawnPart_085");
GAME_SECTION(SpawnPart_085) void SpawnPart_085(void)
{
	__asm__ volatile(
		".set noreorder\n.set noat\n"
		"\taddiu $29, $29, -0x80\n"
		"\tsd $20, 0x28($29)\n"
		"\tsd $17, 0x18($29)\n"
		"\tdaddu $20, $4, $0\n"
		"\tsd $18, 0x20($29)\n"
		"\tdaddu $17, $11, $0\n"
		"\tsq $19, 0x0($29)\n"
		"\tdaddu $18, $9, $0\n"
		"\tsd $21, 0x30($29)\n"
		"\tdaddu $19, $6, $0\n"
		"\tsd $22, 0x38($29)\n"
		"\tdaddu $21, $7, $0\n"
		"\tsd $23, 0x40($29)\n"
		"\tdaddu $22, $10, $0\n"
		"\tsd $30, 0x48($29)\n"
		"\tdaddu $23, $5, $0\n"
		"\tswc1 $f22, 0x70($29)\n"
		"\tdaddu $30, $8, $0\n"
		"\tswc1 $f21, 0x68($29)\n"
		"\tmov.s $f22, $f14\n"
		"\tswc1 $f20, 0x60($29)\n"
		"\tmov.s $f21, $f13\n"
		"\tsd $16, 0x10($29)\n"
		"\tmov.s $f20, $f12\n"
		"\tsd $31, 0x50($29)\n"
		"\tjal CreatePart\n"
		"\taddiu $4, $0, 0x55\n"
		"\tdaddu $16, $2, $0\n"
		"\tbeqz $16, .L00493A34\n"
		"\taddiu $5, $0, 0x44\n"
		"\tmtc1 $17, $f0\n"
		"\tnop\n"
		"\tcvt.s.w $f0, $f0\n"
		"\tlqc2 $vf1, 0x0($20)\n"
		"\tsb $0, 0x1($16)\n"
		"\tswc1 $f20, 0xc($16)\n"
		"\tmfc1 $3, $f0\n"
		"\tdsll32 $2, $3, 0\n"
		"\tsqc2 $vf1, 0x10($16)\n"
		"\tpcpyld $2, $2, $0\n"
		"\tsll $3, $18, 24\n"
		"\tqmtc2.ni $2, $vf2\n"
		"\tor $3, $3, $21\n"
		"\tvmove.w $vf1, $vf2\n"
		"\taddiu $2, $0, 0x48\n"
		"\taddiu $4, $0, 0xff\n"
		"\tsw $3, 0x4($16)\n"
		"\tsb $5, 0x9($16)\n"
		"\tsqc2 $vf1, 0x10($16)\n"
		"\tjal MB_rand\n"
		"\tsb $2, 0x3($16)\n"
		"\tsubu $3, $22, $18\n"
		"\tmtc1 $19, $f1\n"
		"\tnop\n"
		"\tcvt.s.w $f1, $f1\n"
		"\tmtc1 $3, $f0\n"
		"\tnop\n"
		"\tcvt.s.w $f0, $f0\n"
		"\tsb $2, 0x8($16)\n"
		"\tlui $3, %%hi(PartClassTexs + 0x154)\n"
		"\tlui $1, (0x3d4ccccd >> 16)\n"
		"\tori $1, $1, (0x3d4ccccd & 0xffff)\n"
		"\tmtc1 $1, $f2\n"
		"\tlw $2, %%lo(PartClassTexs + 0x154)($3)\n"
		"\tsub.s $f4, $f21, $f20\n"
		"\tnop\n"
		"\tnop\n"
		"\tdiv.s $f0, $f0, $f1\n"
		"\tlui $1, (0x3f800000 >> 16)\n"
		"\tmtc1 $1, $f5\n"
		"\tlbu $4, 0x0($2)\n"
		"\tmtc1 $18, $f7\n"
		"\tnop\n"
		"\tcvt.s.w $f7, $f7\n"
		"\tlui $1, (0x46fffe00 >> 16)\n"
		"\tori $1, $1, (0x46fffe00 & 0xffff)\n"
		"\tmtc1 $1, $f6\n"
		"\tnop\n"
		"\tnop\n"
		"\tdiv.s $f4, $f4, $f1\n"
		"\tsb $4, 0x2($16)\n"
		"\taddiu $3, $16, 0x20\n"
		"\tblezl $19, .L004939D8\n"
		"\tneg $19, $19\n"
		".L004939D8:\n"
		"\tlui $5, %%hi(UpdatePart_085)\n"
		"\tlq $2, 0x0($23)\n"
		"\taddiu $5, $5, %%lo(UpdatePart_085)\n"
		"\tmul.s $f0, $f0, $f2\n"
		"\tpextuw $4, $0, $2\n"
		"\tmtc1 $4, $f3\n"
		"\tmtc1 $2, $f1\n"
		"\tprot3w $4, $2\n"
		"\tmtc1 $4, $f2\n"
		"\tswc1 $f1, 0x20($16)\n"
		"\tmin.s $f0, $f0, $f5\n"
		"\tswc1 $f2, 0x4($3)\n"
		"\tmul.s $f0, $f0, $f6\n"
		"\tswc1 $f3, 0x8($3)\n"
		"\tswc1 $f22, 0xc($3)\n"
		"\tsb $30, 0x15($3)\n"
		"\t.word 0x46000064 # cvt.w.s $f1, $f0 # 00000000 <InstrIdType: CPU_COP1_FPUS>\n"
		"\tmfc1 $2, $f1\n"
		"\tswc1 $f7, 0x18($3)\n"
		"\tswc1 $f4, 0x10($3)\n"
		"\tsh $2, 0x16($3)\n"
		"\tsh $19, 0xa($16)\n"
		"\tsw $5, 0x1c($3)\n"
		".L00493A34:\n"
		"\tdaddu $2, $16, $0\n"
		"\tld $17, 0x18($29)\n"
		"\tld $16, 0x10($29)\n"
		"\tld $18, 0x20($29)\n"
		"\tlq $19, 0x0($29)\n"
		"\tld $20, 0x28($29)\n"
		"\tld $21, 0x30($29)\n"
		"\tld $22, 0x38($29)\n"
		"\tld $23, 0x40($29)\n"
		"\tld $30, 0x48($29)\n"
		"\tld $31, 0x50($29)\n"
		"\tlwc1 $f22, 0x70($29)\n"
		"\tlwc1 $f21, 0x68($29)\n"
		"\tlwc1 $f20, 0x60($29)\n"
		"\tjr $31\n"
		"\taddiu $29, $29, 0x80\n"
		".set at\n.set reorder\n" GAME_ASM_TAIL(SpawnPart_085) : : : "memory");
}

struct Part085 {
	/* 0x00 */ vec3 vel;
	/* 0x0c */ float gravity;
	/* 0x10 */ float scaleDelt;
	/* 0x14 */ char padC;
	/* 0x15 */ char rotSp;
	/* 0x16 */ short alphaDelt;
	/* 0x18 */ float currAlpha;
	/* 0x1c */ void *pFunc;
};
int FastDecTimer(short &) __asm__("FastDecTimer___dupe2");
void DeletePart(part *) __asm__("DeletePart");
void WPN_AddHeroExternal_Pos(vec4 &, vec4 &, Hero *) __asm__("WPN_AddHeroExternal_Pos");
extern int D_21F4B8 __asm__("D_21F4B8");
void UpdatePart_085(part *pPart_) __asm__("UpdatePart_085");
/* UpdatePart_085 is built from partupd085.c. */

JUNK_ASM(func_00493BD0,
	"\taddiu $29, $29, 0x70\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x70\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xb0\n"
	"\tnop\n");

struct Part089 {
	/* 0x00 */ MobyInstance *pMoby;
	/* 0x04 */ int jointIdx;
	/* 0x08 */ float pushOfs;
	/* 0x0c */ u8 iUseNormal;
	/* 0x0d */ u8 rotSp;
	/* 0x0e */ u8 rotWithCam;
	/* 0x0f */ u8 useSetAlpha;
	/* 0x10 */ vec4 posOfs;
};
void GetMobyJointMatrix(MobyInstance *pMoby, int index, mtx4 &mtx) __asm__("GetMobyJointMatrix");
extern int screenMode __asm__("screenMode");
void UpdatePart_089(part *pPart_) __asm__("UpdatePart_089");



/* Particle stuck to a moby (or one of its joints) at a local offset; optionally fades by how edge-on its
   normal is to the camera, then is pushed toward the camera by pushOfs. */
/* UpdatePart_089 is built from partupd089.c. */

struct Part091 {
	/* 0x00 */ s128 vel;
	/* 0x10 */ int beginRGBA;
	/* 0x14 */ int endRGBA;
	/* 0x18 */ short lifeSpan;
	/* 0x1a */ short master;
	/* 0x1c */ float maxScale;
};
part *SpawnPart_091(vec4 &pos, vec4 &vel, int beginRGBA, int endRGBA, float maxScale, int numFrames, int master, float accel, int useTex, int useGsAlpha, int heroAddExt) __asm__("SpawnPart_091") GAME_SAVE_GPR128;
GAME_SAVE_GPR128_PRIMER(partupd_SaveGpr128Primer4);
GAME_SECTION(SpawnPart_091) part *SpawnPart_091(vec4 &pos, vec4 &vel, int beginRGBA, int endRGBA, float maxScale, int numFrames, int master, float accel, int useTex, int useGsAlpha, int heroAddExt)
{
	Part *pPart;
	if (numFrames == 0)
		return 0;
	pPart = (Part *)CreatePart(0x5b);
	if (pPart) {
		Part091 *pVar;
		{
			register s128 cur __asm__("vf1") = pos.v;
			pPart->rgba = beginRGBA;
			float w = (float)heroAddExt;
			s128 _tmp2;
			s128 tmp;
			MMI_OP("dsll32 %0, %1, 0" : "=r"(_tmp2) : "r"(w));
			pPart->pos = cur;
			MMI_OP("pcpyld %0, %1, $0" : "=r"(tmp) : "r"(_tmp2));
			register s128 t __asm__("vf2") = vecFromBitsFree(tmp);
			pPart->draw_dist = 0xa4;
			cur = vecCopyWFree(cur, t);
			pPart->pos = cur;
		}
		if (useGsAlpha != -1)
			pPart->gs_alpha = useGsAlpha;
		else
			pPart->gs_alpha = 0x48;
		pPart->type = 0;
		pPart->scale = maxScale;
		pPart->rot = rand();
		if (useTex == -1)
			pPart->tex = *PartClassTexs[0x5b];
		else
			pPart->tex = PartClassTexs[0x5b][useTex];
		pPart->timer = numFrames;
		pVar = (Part091 *)pPart->update;
		pVar->lifeSpan = numFrames;
		pVar->maxScale = maxScale;
		pVar->beginRGBA = beginRGBA;
		pVar->endRGBA = endRGBA;
		pVar->master = master;
		{
			register float w __asm__("$4") = accel * 0.00027777778f;
			s128 _tmp2;
			s128 tmp;
			register s128 cur __asm__("vf1") = vel.v;
			MMI_OP("dsll32 %0, %1, 0" : "=r"(_tmp2) : "r"(w));
			MMI_OP("pcpyld %0, %1, $0" : "=r"(tmp) : "r"(_tmp2));
			register s128 t __asm__("vf2") = vecFromBitsFree(tmp);
			pVar->vel = cur;
			cur = vecCopyWFree(cur, t);
			pVar->vel = cur;
			__asm__ volatile("" : : "f"(accel));
		}
	}
	return (part *)pPart;
}

JUNK_ASM(func_00494208,
	"\taddiu $29, $29, 0x80\n"
	"\tnop\n");

struct Part092 { // 0x20
	/* 0x00 */ float initScale;
	/* 0x04 */ float finalScale;
	/* 0x08 */ short initTime;
	/* 0x0a */ char rotSpeed;
	/* 0x0b */ char initAlpha;
	/* 0x0c */ vec3 vel;
	/* 0x18 */ int frameOfs;
	/* 0x1c */ short alphaSub;
	/* 0x1e */ short fastExpandFrames;
};
part *SpawnPart_092(vec4 &pos, int lifeTime, float initScale, float finalScale, int initRGBA, int flags, int rotSpeed, vec4 &vel, int frameOfs, int texID, short fastExpandFrames, int heroAddExt) __asm__("SpawnPart_092") GAME_SAVE_GPR128;
/* SpawnPart_092 is built from partupd092.c. */

JUNK_ASM(func_00494440,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

struct Part097 { // 0x20
	/* 0x00 */ vec3 vel;
	/* 0x0c */ float gravity;
	/* 0x10 */ float scaleDelt;
	/* 0x14 */ char alphaDelt;
	/* 0x15 */ char rotSp;
	/* 0x16 */ short padS;
	/* 0x18 */ int pad;
	/* 0x1c */ void *pFunc;
};
void UpdatePart_097(part *pPart) __asm__("UpdatePart_097");

GAME_SAVE_GPR128_PRIMER(partupd_SaveGpr128Primer2);

GAME_SECTION(SpawnPart_097_Main) part *SpawnPart_097_Main(part *pPart_, vec4 &pos, vec4 &vel, int frames, int rgb, int rotSp, int initAlpha, int endAlpha, float initScale, float endScale, float gravity, int texID)
{
	Part *pPart = (Part *)pPart_;
	Part097 *pVar;
	s128 v;

	if (pPart) {
		pPart->pos = pos.v;
		pPart->rgba = (initAlpha << 24) | (rgb & 0xffffff);
		pPart->draw_dist = 0x44;
		pPart->gs_alpha = 0x48;
		pPart->type = 0;
		pPart->scale = initScale;
		pPart->rot = MB_rand(0xff);
		pVar = (Part097 *)pPart->update;
		pPart->tex = PartClassTexs[0x61][texID];
		pPart->timer = frames;
		v = vel.v;
		pVar->vel.x = vecXFloat(v);
		pVar->pFunc = (void *)UpdatePart_097;
		pVar->vel.y = vecYFloat(v);
		pVar->vel.z = vecZFloat(v);
		pVar->gravity = gravity;
		pVar->rotSp = rotSp;
		pVar->scaleDelt = (endScale - initScale) / (float)frames;
		pVar->alphaDelt = (endAlpha - initAlpha) / frames;
	}
	return pPart_;
}

GAME_SECTION(SpawnPart_097) part *SpawnPart_097(vec4 &pos, vec4 &vel, int frames, int rgb, int rotSp, int initAlpha, int endAlpha, float initScale, float endScale, float gravity, int texID)
{
	part *pPart = CreatePart(0x61);
	if (pPart) SpawnPart_097_Main(pPart, pos, vel, frames, rgb, rotSp, initAlpha, endAlpha, initScale, endScale, gravity, texID);
	return pPart;
}

int FastDecTimer(short &) __asm__("FastDecTimer___dupe2");
void DeletePart(part *) __asm__("DeletePart");
void WPN_AddHeroExternal_Pos(vec4 &, vec4 &, Hero *) __asm__("WPN_AddHeroExternal_Pos");
void WPN_MP_GetUp(Hero *, vec4 &, vec4 &) __asm__("WPN_MP_GetUp");
extern int SphericalWorld __asm__("SphericalWorld");
extern const int D_21F4D4 __asm__("D_21F4D4");

/* UpdatePart_097 is built from partupd097.c. */

JUNK_ASM(func_00494820,
	"\taddiu $29, $29, 0x70\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");

struct Part099 {
	/* 0x00 */ s128 vel;
	/* 0x10 */ moby *pMoby;
	/* 0x14 */ short fadeTime;
	/* 0x16 */ short rotSpeed;
	/* 0x18 */ float endSize;
	/* 0x1c */ float driftOsc;
};
part *SpawnPart_099(vec4 &pos, vec4 &vel, int lifespan) __asm__("SpawnPart_099");
GAME_SECTION(SpawnPart_099) part *SpawnPart_099(vec4 &pos, vec4 &vel, int lifespan)
{
	Part *pPart = (Part *)CreatePart(99);
	if (pPart) {
		Part099 *pVar = (Part099 *)pPart->update;
		pPart->draw_dist = 0x42;
		pPart->gs_alpha = 0x44;
		pPart->type = 0;
		pPart->tex = *PartClassTexs[99];
		pPart->scale = MB_randRange(0.05f, 0.2f) * 210000.0f;
		pPart->rot = MB_rand(0xff);
		pPart->timer = lifespan;
		pPart->pos = pos.v;
		pVar->vel = vel.v;
		partVecSetW(pVar->vel, MB_randRange(0.6f, 2.6f) * 0.00027777778f);
		pVar->endSize = pPart->scale + pPart->scale;
		pVar->rotSpeed = MB_randRangeInt(0, 3);
		pVar->fadeTime = lifespan / 2;
		pVar->driftOsc = MB_randRot();
	}
	return (part *)pPart;
}

JUNK_ASM(func_00494980,
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n");

float GetGroundZ(s128, int, float, moby *, float) __asm__("GetGroundZ");
struct Part102 {
	/* 0x00 */ s128 vel;
	/* 0x10 */ float estimatedGroundZ;
	/* 0x14 */ short fadeTime;
	/* 0x16 */ short rotSpeed;
	/* 0x18 */ float endSize;
	/* 0x1c */ float driftOsc;
};
part *SpawnPart_102(vec4 &pos, vec4 &vel, int lifespan) __asm__("SpawnPart_102");
GAME_SECTION(SpawnPart_102) part *SpawnPart_102(vec4 &pos, vec4 &vel, int lifespan)
{
	Part *pPart = (Part *)CreatePart(0x66);
	if (pPart) {
		Part102 *pVar = (Part102 *)pPart->update;
		pPart->draw_dist = 0x42;
		pPart->gs_alpha = 0x44;
		pPart->type = 0;
		pPart->tex = *PartClassTexs[0x66];
		pPart->scale = MB_randRange(0.03f, 0.175f) * 210000.0f;
		pPart->rot = MB_rand(0xff);
		pPart->timer = lifespan;
		pPart->pos = pos.v;
		pVar->vel = vel.v;
		partVecSetW(pVar->vel, MB_randRange(4.6f, 8.6f) * 0.00027777778f);
		pVar->endSize = pPart->scale + pPart->scale;
		pVar->rotSpeed = MB_randRangeInt(0, 3);
		pVar->fadeTime = lifespan / 2;
		pVar->driftOsc = MB_randRot();
		pVar->estimatedGroundZ = GetGroundZ(pPart->pos, 0, 0.5f, 0, 32.0f);
	}
	return (part *)pPart;
}

JUNK_ASM(func_00494B08,
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x70\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n");

part *SpawnPart_111(vec4 &pos, vec4 &vel, int frames, float factor) __asm__("SpawnPart_111");
/* SpawnPart_111 is built from partupd111.c. */

JUNK_ASM(func_00494C68,
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xc0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x80\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x80\n"
	"\tnop\n");

struct Part121 {
	/* 0x00 */ s128 vel;
	/* 0x10 */ moby *pMoby;
	/* 0x14 */ short fadeTime;
	/* 0x16 */ short rotSpeed;
	/* 0x18 */ float endSize;
	/* 0x1c */ float driftOsc;
};
part *SpawnPart_121(vec4 &pos, vec4 &vel, int lifespan) __asm__("SpawnPart_121");
GAME_SECTION(SpawnPart_121) part *SpawnPart_121(vec4 &pos, vec4 &vel, int lifespan)
{
	Part *pPart = (Part *)CreatePart(0x79);
	if (pPart) {
		Part121 *pVar = (Part121 *)pPart->update;
		pPart->draw_dist = 0x42;
		pPart->gs_alpha = 0x44;
		pPart->type = 0;
		pPart->tex = *PartClassTexs[0x79];
		pPart->scale = MB_randRange(0.05f, 0.15f) * 210000.0f;
		pPart->rot = MB_rand(0xff);
		pPart->timer = lifespan;
		pPart->rgba = 0x7f204040;
		pPart->pos = pos.v;
		pVar->vel = vel.v;
		partVecSetW(pVar->vel, MB_randRange(0.6f, 2.6f) * 0.00027777778f);
		pVar->endSize = pPart->scale + pPart->scale;
		pVar->rotSpeed = MB_randRangeInt(0, 3);
		pVar->fadeTime = lifespan / 2;
		pVar->driftOsc = MB_randRot();
	}
	return (part *)pPart;
}

JUNK_ASM(func_00494E08,
	"\taddiu $29, $29, 0x130\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x80\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x70\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

struct Part126 {
	/* 0x00 */ s128 vel;
	/* 0x10 */ float invTime;
	/* 0x14 */ float zHeight;
	/* 0x18 */ float fpad;
	/* 0x1c */ char stage;
	/* 0x1d */ char emitDust;
	/* 0x1e */ char cpad[2];
};
part *SpawnPart_126(vec4 &pos, vec4 &vel, int lifespan, float sz, float zHeight, u8 bEmitDust) __asm__("SpawnPart_126");
GAME_SECTION(SpawnPart_126) part *SpawnPart_126(vec4 &pos, vec4 &vel, int lifespan, float sz, float zHeight, u8 bEmitDust)
{
	Part *pPart = (Part *)CreatePart(0x7e);
	Part126 *pVar;
	int randTex;
	if (pPart) {
		pPart->type = 0;
		pPart->draw_dist = 0x42;
		pPart->gs_alpha = 0x44;
		pVar = (Part126 *)pPart->update;
		randTex = MB_randRangeInt(0, 2);
		if (randTex == 0)
			pPart->tex = *PartClassTexs[0x66];
		else if (randTex == 1)
			pPart->tex = *PartClassTexs[0x17];
		else if (randTex == 2)
			pPart->tex = PartClassTexs[0x61][10];
		pPart->scale = sz * 210000.0f;
		pPart->rot = MB_rand(0xff);
		pPart->timer = MB_randRangeInt(100, 0x78);
		pVar->stage = 0;
		pVar->invTime = 1.0f / pPart->timer;
		pVar->zHeight = zHeight;
		pVar->emitDust = bEmitDust;
		pPart->pos = pos.v;
		pVar->vel = vel.v;
		partVecSetW(pVar->vel, MB_randRange(1.6f, 6.0f) * 0.00027777778f);
	}
	return (part *)pPart;
}

struct Part127 {
	/* 0x00 */ s128 vel;
	/* 0x10 */ float scaleDelt;
	/* 0x14 */ char rotSp;
	/* 0x15 */ char padc;
	/* 0x16 */ short grav;
	/* 0x18 */ int startRGBA;
	/* 0x1c */ int endRGBA;
};

part *SpawnPart_127(vec4 &pos, vec4 &vel, int frames, int rotSp, int startRGBA, int endRGBA, float initScale, float endScale, float gravity, int texID) __asm__("SpawnPart_127");
/* SpawnPart_127 is built from partupd127.c. */

int FastDecTimer(short &) __asm__("FastDecTimer___dupe2");
void DeletePart(Part *) __asm__("DeletePart");
int FastTweenColor(int, int, float) __asm__("FastTweenColor");
void WPN_AddHeroExternal_Pos(vec4 &, vec4 &, Hero *) __asm__("WPN_AddHeroExternal_Pos");
void WPN_MP_GetUp(Hero *, vec4 &, vec4 &) __asm__("WPN_MP_GetUp");
extern int SphericalWorld __asm__("SphericalWorld");
void UpdatePart_127(Part *pPart) __asm__("UpdatePart_127");
GAME_SECTION(UpdatePart_127) void UpdatePart_127(Part *pPart)
{
	if (FastDecTimer(pPart->timer)) {
		DeletePart(pPart);
		return;
	}
	Part127 *pVar = (Part127 *)pPart->update;
	vec4 &pos = *(vec4 *)&pPart->pos;
	float invTime;
	/* one-op load: retail schedules this lwc1 ahead of the pVar address */
	__asm__("lwc1 %0, %1" : "=f"(invTime) : "m"(pPart->update[3]));
	pPart->rgba = FastTweenColor(pVar->endRGBA, pVar->startRGBA, pPart->timer * invTime);
	register s128 p __asm__("vf1") = pPart->pos;
	register s128 v __asm__("vf2") = pVar->vel;
	VU0_OP("vadd.xyz %0, %0, %1" : "+j"(p) : "j"(v));
	pPart->pos = p;
	WPN_AddHeroExternal_Pos(pos, pos, 0);
	if (!SphericalWorld) {
		float g = pVar->grav * 0.0078125f * 0.00027777778f;
		register s128 vel __asm__("vf1") = pVar->vel;
		register long zero __asm__("$0");
		register s32 raw __asm__("$3");
		raw = floatBits(g);
		register long bits __asm__("$2") = raw + zero;
		register s128 s __asm__("vf2");
		VU0_OP("qmtc2.ni %1, %0" : "=j"(s) : "e"(bits));
		VU0_OP("vsubx.z %0, %0, %1x" : "+j"(vel) : "j"(s));
		pVar->vel = vel;
	} else {
		vec4 grav;
		s128 lenSq[1];
		/* frame slot of the inlined setLength result: retail reserves it but never stores to it */
		vec4 lenRet[1];
		WPN_MP_GetUp(0, pos, grav);
		int g = pVar->grav;
		register s128 tmp1 __asm__("vf2") = vecOneFree();
		/* pinned constants and the volatile VU ops keep retail's FP/VU interleave */
		register float c1 __asm__("$f1") = 0.0078125f;
		float a0 = (float)g;
		register s128 gv __asm__("vf4") = vecLoad(grav.v);
		register float c2 __asm__("$f2") = 0.00027777778f;
		float a1 = a0 * c1;
		register s128 vA_ __asm__("vf3");
		VU0_ASM("vmove.xyzw %0, %1" : "=j"(vA_) : "j"(gv));
		register s128 tmp2 __asm__("vf1") = vecSquareNewFree(vA_);
		s128 acc;
		VU0_ASM("vadday.x ACC, %1, %1y" : "=j"(acc) : "j"(tmp2));
		float a2 = a1 * c2;
		VU0_OP("vmaddz.x %0, %0, %1z" : "+j"(tmp1) : "j"(tmp2), "j"(acc));
		int itmp = vecBitsFree(tmp1);
		lenSq[0] = tmp1;
		float amount = -a2;
		/* keep on one line: with -g the line notes change the schedule */
		register s128 tmp __asm__("vf1"); int ab; FLOAT_BITS_REG(ab, amount); VU0_OP("qmtc2.ni %1, %0" : "=j"(tmp) : "r"(ab)); VU0_OP("vrsqrt Q, %0x, %1x" : : "j"(tmp), "j"(tmp1));
		register s128 ret __asm__("vf3");
		if (itmp) {
			qWait();
			ret = gv;
			ret = qScale3(ret);
		} else {
			ret = vecZero3Free();
		}
		register s128 pp __asm__("vf1") = pPart->pos;
		VU0_OP("vadd.xyz %0, %0, %1" : "+j"(pp) : "j"(ret));
		grav.v = ret;
		pPart->pos = pp;
	}
	pPart->rot += pVar->rotSp;
	pPart->scale += pVar->scaleDelt;
}

struct Part128 {
	/* 0x00 */ s128 vel;
	/* 0x10 */ float invTime;
	/* 0x14 */ float zHeight;
	/* 0x18 */ float fpad;
	/* 0x1c */ char stage;
	/* 0x1d */ char emitDust;
	/* 0x1e */ char cpad[2];
};
part *SpawnPart_128(vec4 &pos, vec4 &vel, int lifespan, float sz, float zHeight, u8 bEmitDust) __asm__("SpawnPart_128");
GAME_SECTION(SpawnPart_128) part *SpawnPart_128(vec4 &pos, vec4 &vel, int lifespan, float sz, float zHeight, u8 bEmitDust)
{
	Part *pPart = (Part *)CreatePart(0x80);
	Part128 *pVar;
	int randTex;
	if (pPart) {
		pPart->type = 0;
		pPart->draw_dist = 0x42;
		pPart->gs_alpha = 0x48;
		pVar = (Part128 *)pPart->update;
		randTex = MB_randRangeInt(0, 3);
		if (randTex == 0)
			pPart->tex = PartClassTexs[0x80][0];
		else if (randTex == 1)
			pPart->tex = PartClassTexs[0x80][1];
		else if (randTex >= 2)
			pPart->tex = PartClassTexs[0x80][2];
		pPart->scale = sz * 210000.0f;
		pPart->rot = MB_rand(0xff);
		pPart->timer = MB_randRangeInt(100, 0x78);
		pVar->stage = 0;
		pVar->invTime = 1.0f / pPart->timer;
		pVar->zHeight = zHeight;
		pVar->emitDust = bEmitDust;
		pPart->pos = pos.v;
		pVar->vel = vel.v;
		partVecSetW(pVar->vel, MB_randRange(1.6f, 6.0f) * 0.00027777778f);
	}
	return (part *)pPart;
}
