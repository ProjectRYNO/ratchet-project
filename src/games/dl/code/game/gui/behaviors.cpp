#include "common.h"
#include "game_section.h"
#include "gui.h"

extern void *D_3D3070[] __asm__("D_3D3070");
extern void *D_3D3040[] __asm__("D_3D3040");
extern void *D_3D3058[] __asm__("D_3D3058");
extern void *D_3D2FF8[] __asm__("D_3D2FF8");
extern void *D_3D2FE0[] __asm__("D_3D2FE0");
extern void *D_3D2FC8[] __asm__("D_3D2FC8");
extern char D_3D2FB0[] __asm__("D_3D2FB0");
extern char D_2208E0[] __asm__("D_2208E0");
void __assert(char *, int, char *) __asm__("__assert");
void __builtin_delete(void *) __asm__("__builtin_delete");
int FastTweenColor(int, int, float) __asm__("FastTweenColor");
float Hermite1f(float, float, float, float, float) __asm__("Hermite1f");

void iBehavior_Destroy(iBehavior *, int) __asm__("_iBehavior");
void iInterpolator3f_Destroy(iInterpolator3f *, int) __asm__("_iInterpolator3f");
void Free___dupe2(ConstantBlockSizeMemoryManager *, void **) __asm__("Free___dupe2");

GAME_SECTION(_iBehavior) void iBehavior_Destroy(iBehavior *behavior, int flags)
{
	behavior->__vtable = D_3D3070;
	if (flags & 1) {
		__builtin_delete(behavior);
	}
}

void TestKeyFramer_UpdateChannel(TestKeyFramer *framer, Channel4f *p, float parametricTime) __asm__("UpdateChannel");
GAME_SECTION(UpdateChannel) void TestKeyFramer_UpdateChannel(TestKeyFramer *framer, Channel4f *p, float parametricTime)
{
	if (p == 0) {
		__assert(D_3D2FB0, 0x3D, D_2208E0);
	}
	p->x = parametricTime;
	p->z = 1.0f - parametricTime;
	p->y = parametricTime * 0.5f;
	p->w = (1.0f - parametricTime) * 0.5f;
}

JUNK_ASM(func_004EE790,
	"\tsw $0,0x118($4)\n"
	"\tnop\n"
	"\taddiu $29,$29,0x10\n"
	"\tnop\n"
	"\taddiu $29,$29,0x30\n"
	"\tnop\n"
	"\taddiu $29,$29,0x20\n"
);

void KeyFrameDataParser_Destroy(KeyFrameDataParser *parser, int flags) __asm__("_KeyFrameDataParser");
GAME_SECTION(_KeyFrameDataParser) void KeyFrameDataParser_Destroy(KeyFrameDataParser *parser, int flags)
{
	parser->__vtable = D_3D3040;
	iBehavior_Destroy(parser, flags);
}

void KeyFrameDataParser_UpdateChannel(KeyFrameDataParser *parser, Channel4f *p, float parametricTime) __asm__("UpdateChannel___dupe2");
GAME_SECTION(UpdateChannel___dupe2) void KeyFrameDataParser_UpdateChannel(KeyFrameDataParser *parser, Channel4f *p, float parametricTime)
{
	KeyFrameDataNode *pFirstKey;
	KeyFrameDataNode *pSecondKey;
	unsigned int i;
	float fraction;

	if (parser->mKeyFrameData->mNumberOfKeys == 0) {
		return;
	}
	if (parser->mKeyFrameData->mNumberOfKeys == 1) {
		p->x = parser->mKeyFrameData->mpFirstKeyFrameDataNode->x;
		p->y = parser->mKeyFrameData->mpFirstKeyFrameDataNode->y;
		p->z = parser->mKeyFrameData->mpFirstKeyFrameDataNode->z;
		p->w = parser->mKeyFrameData->mpFirstKeyFrameDataNode->w;
		return;
	}
	pSecondKey = parser->mKeyFrameData->mpFirstKeyFrameDataNode;
	pFirstKey = pSecondKey;
	for (i = 0; i < parser->mKeyFrameData->mNumberOfKeys; i++) {
		if (pSecondKey->pNextKeyFrameDataNode != 0 && pSecondKey->keyTime <= parametricTime) {
			pFirstKey = pSecondKey;
			pSecondKey = pSecondKey->pNextKeyFrameDataNode;
		} else {
			break;
		}
	}
	fraction = (parametricTime - pFirstKey->keyTime) / (pSecondKey->keyTime - pFirstKey->keyTime);
	switch (parser->mKeyFrameData->InterpolationType) {
	case LINEAR:
	case SLERP:
		p->x = (1.0f - fraction) * pFirstKey->x + fraction * pSecondKey->x;
		p->y = (1.0f - fraction) * pFirstKey->y + fraction * pSecondKey->y;
		p->z = (1.0f - fraction) * pFirstKey->z + fraction * pSecondKey->z;
		p->w = (1.0f - fraction) * pFirstKey->w + fraction * pSecondKey->w;
		break;
	case DISCRETE:
		break;
	}
}

JUNK_ASM(func_004EE940,
	"\tsw $3,0($4)\n"
);

GAME_SECTION(_iInterpolator3f) void iInterpolator3f_Destroy(iInterpolator3f *interpolator, int flags)
{
	interpolator->__vtable = D_3D3058;
	if (flags & 1) {
		__builtin_delete(interpolator);
	}
}

void LinearInterpolator3f_UpdateChannel(LinearInterpolator3f *interpolator, Channel4f *p, Channel4f *key0, Channel4f *key1, float t) __asm__("UpdateChannel___dupe3");
GAME_SECTION(UpdateChannel___dupe3) void LinearInterpolator3f_UpdateChannel(LinearInterpolator3f *interpolator, Channel4f *p, Channel4f *key0, Channel4f *key1, float t)
{
	float s = 1.0f - t;
	p->x = s * key0->x + t * key1->x;
	p->y = s * key0->y + t * key1->y;
	p->z = s * key0->z + t * key1->z;
	p->w = s * key0->w + t * key1->w;
}

void LinearColorInterpolator3f_UpdateChannel(LinearColorInterpolator3f *interpolator, int *p, int *key0, int *key1, float t) __asm__("UpdateChannel___dupe4");
GAME_SECTION(UpdateChannel___dupe4) void LinearColorInterpolator3f_UpdateChannel(LinearColorInterpolator3f *interpolator, int *p, int *key0, int *key1, float t)
{
	p[0] = FastTweenColor(key0[0], key1[0], t);
	p[1] = FastTweenColor(key0[1], key1[1], t);
	p[2] = FastTweenColor(key0[2], key1[2], t);
	p[3] = FastTweenColor(key0[3], key1[3], t);
}

JUNK_ASM(func_004EEA78,
	"\taddiu $29,$29,0x10\n"
	"\tnop\n"
	"\tswc1 $f12,0x8($4)\n"
);

void HermiteTimeEnvelope_UpdateChannel(HermiteTimeEnvelope *envelope, Channel4f *p, float paramTime) __asm__("UpdateChannel___dupe5");
GAME_SECTION(UpdateChannel___dupe5) void HermiteTimeEnvelope_UpdateChannel(HermiteTimeEnvelope *envelope, Channel4f *p, float paramTime)
{
	p->x = Hermite1f(paramTime, 0.0f, envelope->mM0, envelope->mM1, 1.0f);
}

JUNK_ASM(func_004EEAC8,
	"\taddiu $29,$29,0x10\n"
	"\tnop\n"
	"\taddiu $29,$29,0x20\n"
);

void SimpleKeyFramer_Destroy(SimpleKeyFramer *framer, int flags) __asm__("_SimpleKeyFramer");
GAME_SECTION(_SimpleKeyFramer) void SimpleKeyFramer_Destroy(SimpleKeyFramer *framer, int flags)
{
	framer->__vtable = D_3D2FC8;
	Free___dupe2(framer->mpChannelPoolManager, (void **)framer->mTimeChannel);
	iBehavior_Destroy(framer, flags);
}

void SimpleKeyFramer_UpdateChannel(SimpleKeyFramer *framer, Channel4f *p, float paramTime) __asm__("UpdateChannel___dupe6");
GAME_SECTION(UpdateChannel___dupe6) void SimpleKeyFramer_UpdateChannel(SimpleKeyFramer *framer, Channel4f *p, float paramTime)
{
	float s = 1.0f - paramTime;
	p->x = s * framer->data[0][0] + paramTime * framer->data[0][1];
	p->y = s * framer->data[1][0] + paramTime * framer->data[1][1];
	p->z = s * framer->data[2][0] + paramTime * framer->data[2][1];
	p->w = s * framer->data[3][0] + paramTime * framer->data[3][1];
}

JUNK_ASM(func_004EEB98,
	"\tswc1 $f3,0xC($5)\n"
	"\tnop\n"
	"\taddiu $29,$29,0x20\n"
);

void TestKeyFramer_Destroy(TestKeyFramer *framer, int flags) __asm__("_TestKeyFramer");
GAME_SECTION(_TestKeyFramer) void TestKeyFramer_Destroy(TestKeyFramer *framer, int flags)
{
	iBehavior_Destroy(framer, flags);
}

void HermiteTimeEnvelope_Destroy(HermiteTimeEnvelope *envelope, int flags) __asm__("_HermiteTimeEnvelope");
GAME_SECTION(_HermiteTimeEnvelope) void HermiteTimeEnvelope_Destroy(HermiteTimeEnvelope *envelope, int flags)
{
	iBehavior_Destroy(envelope, flags);
}

JUNK_ASM(func_004EEBE8,
	"\taddiu $29,$29,0x10\n"
);

void LinearInterpolator3f_Destroy(LinearInterpolator3f *interpolator, int flags) __asm__("_LinearInterpolator3f");
GAME_SECTION(_LinearInterpolator3f) void LinearInterpolator3f_Destroy(LinearInterpolator3f *interpolator, int flags)
{
	interpolator->__vtable = D_3D2FF8;
	iInterpolator3f_Destroy(interpolator, flags);
}

JUNK_ASM(func_004EEC18,
	"\taddiu $29,$29,0x10\n"
);

void LinearColorInterpolator3f_Destroy(LinearColorInterpolator3f *interpolator, int flags) __asm__("_LinearColorInterpolator3f");
GAME_SECTION(_LinearColorInterpolator3f) void LinearColorInterpolator3f_Destroy(LinearColorInterpolator3f *interpolator, int flags)
{
	interpolator->__vtable = D_3D2FE0;
	iInterpolator3f_Destroy(interpolator, flags);
}

JUNK_ASM(func_004EEC48,
	"\taddiu      $29, $29, 0x20\n"
	"\tnop\n"
	"\tswc1       $f0, 0xC($3)\n"
	"\tnop\n"
	"\tswc1       $f15, 0xC($3)\n"
	"\tnop\n"
	"\tswc1       $f15, 0xC($3)\n"
	"\tnop\n"
	"\taddiu      $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu      $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu      $29, $29, 0x20\n"
	"\tnop\n"
	"\tswc1       $f15, 0xC($3)\n"
	"\tnop\n"
	"\tsw         $3, 0x24($4)\n"
	"\tnop\n"
	"\taddiu      $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu      $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu      $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu      $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu      $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu      $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu      $29, $29, 0x20\n"
	"\tnop\n"
	"\tswc1       $f12, 0x0($2)\n"
	"\tnop\n"
	"\taddiu      $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu      $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu      $29, $29, 0x30\n"
	"\tnop\n"
	"\tsw         $6, 0x4($3)\n"
	"\tnop\n"
	"\tsw         $6, 0xC($3)\n"
	"\tnop\n"
	"\tsw         $2, 0x4($5)\n"
	"\tnop\n"
	"\tsw         $2, 0xC($5)\n"
	"\tnop\n"
	"\taddiu      $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu      $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu      $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu      $29, $29, 0x20\n"
	"\tnop\n"
	"\tswc1       $f1, 0x4($2)\n"
	"\tnop\n"
	"\taddiu      $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu      $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu      $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu      $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu      $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu      $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu      $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu      $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu      $29, $29, 0x10\n"
);

