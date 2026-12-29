// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf15
/* retail fonts was built with VU0 allocation limited to vf0-vf15 (matching retail's flags; FontPrintWindow and FontPrintWindowList match only with it) */
#include "common.h"
#include "game_section.h"
#include "gameglobals.h"
#include "fonts.h"


void FontEnableColors(int) __asm__("FontEnableColors");
unsigned char fontColorsEnabled __asm__("D_21ECEE") GAME_GP_DATA = 0;
extern int gsFrame __asm__("gsFrame");
int FontStringLength(const char *, int, float) __asm__("FontStringLength");
int FontGetMaxHeight() __asm__("FontGetMaxHeight");
void LoadFontToGS() __asm__("LoadFontToGS");
void FontClampScale(int) __asm__("FontClampScale");
int FontGetClampScale() __asm__("FontGetClampScale");
void FontForceInitialize() __asm__("FontForceInitialize");
int FontLen(const char *s, int len) __asm__("FontLen");
int FontLenScaled(const char *s, int len, float scale) __asm__("FontLenScaled");
int GetFontMaxHeight() __asm__("GetFontMaxHeight");
void LoadFontToGs() __asm__("LoadFontToGs");
void SetFontWindow(int a, int b, int c, int d, int e, int f, int g, int h, int i) __asm__("SetFontWindow");
void DisableFontColors() __asm__("DisableFontColors");
void EnableFontColors() __asm__("EnableFontColors");



typedef struct fontWindow {
	/* 0x00 */ short x;
	/* 0x02 */ short y;
	/* 0x04 */ short w;
	/* 0x06 */ short h;
	/* 0x08 */ short a;
	/* 0x0a */ short b;
	/* 0x0c */ short c;
	/* 0x0e */ short d;
	/* 0x10 */ short e;
	/* 0x12 */ short f;
	/* 0x14 */ short g;
	/* 0x16 */ short h2;
} fontWindow_t;
void FontSetWindowData(fontWindow_t *w, int a, int b, int c, int d, int e, int f, int g, int h) __asm__("FontSetWindow");
extern int *g_FontMetrics __asm__("g_FontMetrics");
int GetCharacterIndex(unsigned char *s, int pos, int *out) __asm__("GetCharacterIndex");
int FontGetCharacterCount() __asm__("FontGetCharacterCount");

extern int g_CurrentFontName __asm__("g_CurrentFontName");
extern unsigned int *g_FontMetricsArray[4] __asm__("D_21DEA8");
extern char *g_FontKerningArray[4] __asm__("D_21DEB8");
void FontPrint(float, float, unsigned long, char *, int, float, float, int, bool, unsigned long, float, float) __asm__("FontPrint");
void FontSet(int) __asm__("FontSet");
void FontPrintWindow(FontWindow *, unsigned long, char *, int, float, float, unsigned long) __asm__("FontPrintWindow");
void FontPrintWindowList(FontWindow *, unsigned long, char **, int, short, unsigned long, int &, int &, float) __asm__("FontPrintWindowList");
void FontPrintScaled(float, float, unsigned long, char *, int, float) __asm__("FontPrintScaled");
void FontPrintCenterScaledLarge(int, int, unsigned long, char *, int, float) __asm__("FontPrintCenterScaledLarge");
int FontPrintCenter(int, int, unsigned long, char *, int) __asm__("FontPrintCenter");
void FontPrintWindowSmall(FontWindow *, unsigned long, char *, int) __asm__("FontPrintWindowSmall");
void FontPrintWindowScaledGenericList(FontWindow *, unsigned long, char **, int, unsigned long, void *, short, unsigned long, int &, int &, float) __asm__("FontPrintWindowScaledGenericList");
void FontLoad(int, char *, char *) __asm__("FontLoad");

void FontPrintRightSmall(int, int, unsigned long, char *, int) __asm__("FontPrintRightSmall");
void FontPrintSmall(int, int, unsigned long, char *, int) __asm__("FontPrintSmall");
int FontPrintCenterSmall(int, int, unsigned long, char *, int) __asm__("FontPrintCenterSmall");
extern int Level __asm__("Level");
extern unsigned char InFrontEnd __asm__("InFrontEnd");
extern char *g_Font __asm__("g_Font");
extern char *g_FontKerning __asm__("D_21DE90");
extern char g_FontTableA[4][0x40] __asm__("D_3D7BC0");
extern char g_FontTableB[4][0x40] __asm__("D_3D7C80");
char *g_FontTableAPtr __asm__("D_21ECE4") GAME_GP_DATA = 0;
char *g_FontTableBPtr __asm__("D_21ECE8") GAME_GP_DATA = 0;

struct alFontMetric {
	/* 0x00 */ unsigned int w0;
	/* 0x04 */ unsigned int lo : 9;
	unsigned int height2 : 8;
	unsigned int height : 6;
	unsigned int hi : 9;
};
int FontStringHeight(char *s, int length, float scale) __asm__("FontStringHeight");

unsigned char fontClampScale __asm__("D_21ECD8") GAME_GP_DATA = 0;
int fontLastFrame __asm__("D_21ECE0") GAME_GP_DATA = 0;
int g_FontForceReload __asm__("g_FontForceReload") GAME_GP_DATA = 0;
int LoadPalToGs(void *, int) __asm__("LoadPalToGs");
int LoadTexToGs(void *, int, int, int) __asm__("LoadTexToGs");
struct alFontHeader {
	/* 0x00 */ unsigned char palCount;
	/* 0x01 */ unsigned char texCount;
	/* 0x02 */ char unk02[0x2e];
	/* 0x30 */ unsigned char palFormat[0x10];
	/* 0x40 */ unsigned char texFormat[0x10];
	/* 0x50 */ short texSize[0x10][2];
	/* 0x90 */ int palOffset[0x10];
	/* 0xd0 */ int texOffset[0x10];
};
short FontGetUnicodeCharacter(unsigned char *, int *) __asm__("FontGetUnicodeCharacter");
struct alFontMetric2 {
	/* 0x00 */ unsigned int index : 4;
	unsigned int kern : 12;
	unsigned int u : 9;
	unsigned int pre : 7;
	/* 0x04 */ unsigned int v : 9;
	unsigned int drop : 8;
	unsigned int h : 6;
	unsigned int w : 6;
	unsigned int post : 3;
};
struct alFontKerning {
	/* 0x00 */ short second;
	/* 0x02 */ signed char kern;
	/* 0x03 */ unsigned char end;
};

/* g_FontArray seen as a data-less struct so its address is an la macro (lui/addiu same register) */
struct fontArray { };
extern fontArray g_FontArray __asm__("D_21DE98");













/* the two font tables as ints, so that each address loads as one la, as in retail */
extern int g_FontMetricsArrayInt __asm__("D_21DEA8");
extern int g_FontKerningArrayInt __asm__("D_21DEB8");
GAME_SECTION(FontLoad) void FontLoad(int font, char *pages, char *metrics)
{
	int count = *(int *)metrics;
	int i;
	((char **)&g_FontArray)[font] = pages;
	((unsigned int **)&g_FontMetricsArrayInt)[font] = (unsigned int *)(metrics + 4);
	((char **)&g_FontKerningArrayInt)[font] = metrics + count * 8 + 4;
	for (i = 0; i < count; i++) {
		alFontMetric2 *metric = (alFontMetric2 *)((unsigned int **)&g_FontMetricsArrayInt)[font] + i;
		alFontKerning *kerning = (alFontKerning *)((char **)&g_FontKerningArrayInt)[font] + metric->kern;
		if (kerning && kerning->end) metric->kern = 0;
	}
}

GAME_SECTION(LoadFontToGS) void LoadFontToGS()
{
	int i;
	int j;

	if (fontLastFrame == gsFrame && g_FontTableAPtr && g_FontTableBPtr && !g_FontForceReload) {
		return;
	}
	fontLastFrame = gsFrame;
	g_FontForceReload = 0;
	for (i = 0; i < 3; i++) {
		if (Level >= 0 && !InFrontEnd && i == 2) {
			continue;
		}
		for (j = 0; j < ((alFontHeader *)((char **)&g_FontArray)[i])->palCount; j++) {
			((int *)g_FontTableB[i])[j] = LoadPalToGs(((char **)&g_FontArray)[i] + ((alFontHeader *)((char **)&g_FontArray)[i])->palOffset[j], ((alFontHeader *)((char **)&g_FontArray)[i])->palFormat[j]);
		}
		for (j = 0; j < ((alFontHeader *)((char **)&g_FontArray)[i])->texCount; j++) {
			((int *)g_FontTableA[i])[j] = LoadTexToGs(((char **)&g_FontArray)[i] + ((alFontHeader *)((char **)&g_FontArray)[i])->texOffset[j],
				((alFontHeader *)((char **)&g_FontArray)[i])->texSize[j][0] - 1, ((alFontHeader *)((char **)&g_FontArray)[i])->texSize[j][1] - 1,
				((alFontHeader *)((char **)&g_FontArray)[i])->texFormat[j] == 0x14 ? 2 : 0);
		}
	}
	FontSet(g_CurrentFontName);
}

GAME_SECTION(GetCharacterIndex) int GetCharacterIndex(unsigned char *s, int pos, int *out)
{
	int wide = 0;
	int c;
	s += pos;
	c = *s;
	*out = c;
	if (c & 0x80) {
		wide = 1;
		*out = (((c & 0x7f) << 8) | s[1]) + 0x7f;
	}
	return wide;
}

extern char dinmittelschrift_pages[] __asm__("D_1743C0");
extern char dinmittelschrift_metrics[] __asm__("D_173C00");
extern char dinmittelschrift_alternate_pages[] __asm__("D_17CF80");
extern char dinmittelschrift_alternate_metrics[] __asm__("D_17C740");
extern char bootfont_pages[] __asm__("D_3E5940");
extern char bootfont_metrics[] __asm__("D_3F0640");

void FontInitialize() __asm__("FontInitialize");
// Small views: retail stores each font table's third entry through a whole-address sw.
extern char *g_FontArrayHead __asm__("D_21DE98");
extern unsigned int *g_FontMetricsHead __asm__("D_21DEA8");
extern char *g_FontKerningHead __asm__("D_21DEB8");

GAME_SECTION(FontInitialize) void FontInitialize()
{
	FontLoad(0, dinmittelschrift_pages, dinmittelschrift_metrics);
	FontLoad(1, dinmittelschrift_alternate_pages, dinmittelschrift_alternate_metrics);
	if (Level < 0 || InFrontEnd) {
		FontLoad(2, bootfont_pages, bootfont_metrics);
	} else {
		(&g_FontArrayHead)[2] = 0;
		(&g_FontMetricsHead)[2] = 0;
		(&g_FontKerningHead)[2] = 0;
	}
	FontSet(0);
}

GAME_SECTION(FontForceInitialize) void FontForceInitialize()
{
	fontLastFrame = gsFrame - 1;
}

/* Not byte-exact yet: 21 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(FontSet) void FontSet(int font)
{
	if (Level < 0 || InFrontEnd || font != 2) {
		char *f = ((char **)&g_FontArray)[font];
		int *m = (int *)((unsigned int **)&g_FontMetricsArrayInt)[font];
		char *k = ((char **)&g_FontKerningArrayInt)[font];
		char *b = g_FontTableB[font];
		char *a = g_FontTableA[font];
		g_Font = f;
		g_FontMetrics = m;
		g_FontKerning = k;
		g_FontTableAPtr = a;
		g_FontTableBPtr = b;
		g_CurrentFontName = font;
	}
}

GAME_SECTION(FontGetCharacterCount) int FontGetCharacterCount()
{
	int count = -1;
	if (g_FontMetrics) count = g_FontMetrics[-1];
	return count;
}

int FontGetMaxHeight(float &, float &, bool) __asm__("FontGetMaxHeight");

GAME_SECTION(FontGetMaxHeight) int FontGetMaxHeight(float &max_font_height, float &max_height_char_drop, bool capital_a_only)
{
	bool result;
	int count;
	unsigned int max_height;
	int i;

	max_font_height = 0.0f;
	max_height_char_drop = 0.0f;
	result = false;
	if (g_FontMetrics != 0) {
		if (capital_a_only) {
			max_font_height = (float)((alFontMetric *)g_FontMetrics)[0x41].height;
			max_height_char_drop = (float)((alFontMetric *)g_FontMetrics)[0x41].height2 * 0.25f;
			result = true;
		} else {
			count = FontGetCharacterCount();
			max_height = 0;
			if (count > 0) {
				for (i = 0; i < count; i++) {
					if (max_height < ((alFontMetric *)g_FontMetrics)[i].height) {
						max_height = ((alFontMetric *)g_FontMetrics)[i].height;
						max_height_char_drop = (float)((alFontMetric *)g_FontMetrics)[i].height2 * 0.25f;
					}
				}
				max_font_height = (float)max_height;
				result = true;
			}
		}
	}
	return result;
}

GAME_SECTION(FontEnableColors) void FontEnableColors(int enable)
{
	fontColorsEnabled = enable;
}

GAME_SECTION(FontStringHeight) int FontStringHeight(char *s, int length, float scale)
{
	int character_index;
	bool search;
	float height;
	float max_height;
	int i;

	search = true;
	max_height = 0.0f;
	character_index = 0;
	for (i = 0; search && i != length; i++) {
		{
			if (((unsigned char *)s)[i] == 0) {
				search = false;
			} else {
				i += GetCharacterIndex((unsigned char *)s, i, &character_index);
				height = (float)((alFontMetric *)g_FontMetrics)[character_index].height * scale +
					(float)((alFontMetric *)g_FontMetrics)[character_index].height2 * scale * 0.25f;
				if (max_height < height) {
					max_height = height;
				}
			}
		}
	}
	return (int)max_height;
}

GAME_SECTION(FontStringLength) int FontStringLength(const char *s, int length, float scale)
{
	int character_index;
	int next_index;
	bool search;
	float kern;
	float end;
	float metrics_scale;
	int i;
	alFontMetric2 *metric;
	float pre;
	float ofs;
	int next;
	int last;
	float font_width;
	float pre2;
	float post;
	float start;

	search = true;
	metrics_scale = scale * 0.25f;
	character_index = 0;
	kern = 0.0f;
	next_index = 0;
	if (fontClampScale) {
		scale = (float)(int)(scale * 10.0f + 0.5f) / 10.0f;
	}
	end = kern;
	GetCharacterIndex((unsigned char *)s, 0, &character_index);
	i = 0;
	pre = (float)-(int)((alFontMetric2 *)g_FontMetrics)[character_index].pre * metrics_scale;
	if (length != 0) {
	last = length - 1;
	do {
		if (((unsigned char *)s)[i] == 0) {
			next = i + 1;
			search = false;
		} else {
			i += GetCharacterIndex((unsigned char *)s, i, &character_index);
			metric = &((alFontMetric2 *)g_FontMetrics)[character_index];
			font_width = (float)metric->w * scale;
			pre2 = (float)((int)(metric->pre + 2) & 0xfc) * metrics_scale;
			post = (float)((metric->post + 2) & 0xfc);
			next = i + 1;
			end += font_width - pre2;
			ofs = (kern + post) * metrics_scale;
			if (i != last) {
				GetCharacterIndex((unsigned char *)s, next, &next_index);
				if (next_index >= 0x10) {
					if (metric->kern != 0) {
						alFontKerning *kerning = (alFontKerning *)(g_FontKerning + metric->kern * 4);
						int k = 0;
						start = end + ofs;
						if (kerning) {
							alFontKerning *kerning2 = kerning;
							bool keep_searching = true;
							while (keep_searching) {
								if (kerning2->second == next_index) {
									k = kerning2->kern;
									keep_searching = false;
								}
								if (kerning2->end) {
									keep_searching = false;
								} else {
									kerning2++;
								}
							}
						}
						kern = k;
					} else {
						start = end + ofs;
						kern = 0.0f;
					}
					end = start;
				}
			}
		}
		i = next;
	} while (search && i != length);
	}
	return (int)(end - pre);
}

GAME_SECTION(FontGetClampScale) int FontGetClampScale()
{
	return fontClampScale;
}

GAME_SECTION(FontClampScale) void FontClampScale(int clamp)
{
	fontClampScale = clamp;
}

extern int gameMode __asm__("gameMode");
extern SCRN Scrn __asm__("Scrn");
unsigned char g_EnableOneToOne __asm__("D_21ECEC") GAME_GP_DATA = 0;
unsigned char s_FontRGBAWindow __asm__("D_21ECED") GAME_GP_DATA = 0;
unsigned char FPW_auto_accept __asm__("FPW_auto_accept") GAME_GP_DATA = 0;
int FPW_cache_mode __asm__("FPW_cache_mode") GAME_GP_DATA = 0;
extern int FPW_cache_line_cnt __asm__("FPW_cache_line_cnt");
extern short FPW_cache_line_begs[12] __asm__("FPW_cache_line_begs");
extern short FPW_cache_line_ends[12] __asm__("FPW_cache_line_ends");
extern short FPW_cache_line_rgbas[12] __asm__("FPW_cache_line_rgbas");
extern short FPW_cache_line_pixels[12] __asm__("FPW_cache_line_pixels");
extern unsigned int s_FontRGBATable[8] __asm__("D_3D7D40");
void VU1_setScissor(int, int, int, int) __asm__("VU1_setScissor");

/* the kerning adjustment list k gives for the following character, 0 when it has none */
static inline int fpwKerning(alFontKerning *k, int next)
{
	int value = 0;
	if (k) {
		int i = 0;
		int keep_searching = 1;
		while (keep_searching) {
			if (k[i].second == next) {
				value = k[i].kern;
				keep_searching = 0;
			}
			if (k[i].end) keep_searching = 0;
			else i++;
		}
	}
	return value;
}

struct FXRegistrySystemInternal;
void ZAddGSRegister(FXRegistrySystemInternal *, unsigned int, unsigned long, int) __asm__("ZAddGSRegister");
/* FXReg seen as a data-less struct so its address is an la macro (lui/addiu same register) */
struct fxRegistry { };
extern fxRegistry FXReg __asm__("FXReg");
unsigned long ConstructEffectTex0(int, int, int, int, int) __asm__("ConstructEffectTex0");
bool DrawSpriteFont(float, float, float, float, int, int, int, int, unsigned long, unsigned long, int) __asm__("DrawSpriteFont");
bool DrawSpriteFontWithShadow(float sc_x, float sc_y, float sc_w, float sc_h, float shd_x, float shd_y, int tx_u, int tx_v, int tx_w, int tx_h, unsigned long rgba, unsigned long shd_rgba, unsigned long tex0, int one_to_one) __asm__("DrawSpriteFontWithShadow");
extern u128 GIFtag_FontSprite __asm__("GIFtag_FontSprite");
extern unsigned char *vu1_bufPtr __asm__("vu1_bufPtr");

GAME_SECTION(FontPrint) void FontPrint(float x, float y, unsigned long rgba, char *s, int length, float scale_x, float scale_y, int alignment, bool enable_drop_shadow, unsigned long drop_shadow_color, float drop_shadow_x_offset, float drop_shadow_y_offset)
{
	unsigned char *text = (unsigned char *)s;
	int character_index;
	int next_index;
	int i;
	int keep_printing;
	int first_letter;
	int active_page;
	int sprite_cnt;
	int one_to_one;
	int active_rgba;
	int width;
	int height;
	unsigned long tex0;
	float metrics_scale_x;
	float metrics_scale_y;
	float kern;
	float advance;
	unsigned char *packet;
	unsigned int *metric;

	metrics_scale_x = scale_x * 0.25f;
	metrics_scale_y = scale_y * 0.25f;
	active_rgba = rgba;
	keep_printing = 1;
	first_letter = 1;
	kern = 0.0f;
	active_page = -1;
	tex0 = 0;
	one_to_one = 0;
	if (scale_x == 1.0f && scale_y == 1.0f && g_EnableOneToOne) {
		one_to_one = 1;
	} else if (fontClampScale) {
		scale_x = (float)(int)(scale_x * 10.0f + 0.5f) / 10.0f;
		scale_y = (float)(int)(scale_y * 10.0f + 0.5f) / 10.0f;
	}
	LoadFontToGS();
	ZAddGSRegister((FXRegistrySystemInternal *)&FXReg, 0x47, 0x33001, 0);
	if (s_FontRGBAWindow == 0) {
		s_FontRGBATable[0] = rgba;
	}
	switch (alignment) {
	case 0:
		break;
	case 1:
		x -= (float)(FontStringLength(s, length, scale_x) >> 1);
		break;
	case 2:
		x -= (float)FontStringLength(s, length, scale_x);
		break;
	case 3:
		y -= (float)(FontStringHeight(s, length, scale_y) >> 1);
		break;
	case 4:
		width = FontStringLength(s, length, scale_x);
		height = FontStringHeight(s, length, scale_y);
		x -= (float)(width >> 1);
		y -= (float)(height >> 1);
		break;
	case 5:
		width = FontStringLength(s, length, scale_x);
		height = FontStringHeight(s, length, scale_y);
		x -= (float)width;
		y -= (float)(height >> 1);
		break;
	case 6:
		y -= (float)FontStringHeight(s, length, scale_y);
		break;
	case 7:
		width = FontStringLength(s, length, scale_x);
		height = FontStringHeight(s, length, scale_y);
		y -= (float)height;
		x -= (float)(width >> 1);
		break;
	case 8:
		width = FontStringLength(s, length, scale_x);
		height = FontStringHeight(s, length, scale_y);
		x -= (float)width;
		y -= (float)height;
		break;
	}
	packet = vu1_bufPtr;
	sprite_cnt = 0;
	vu1_bufPtr = packet + 0x20;
	for (i = 0; keep_printing && i != length; i++) {
		if (text[i] == 0) {
			keep_printing = 0;
		} else if (text[i] >= 8 && text[i] < 16) {
			if (fontColorsEnabled) {
				active_rgba = (rgba & 0xff000000) | (s_FontRGBATable[text[i] - 8] & 0xffffff);
			}
		} else if (text[i] == 0x20) {
			x += (float)(((((unsigned int *)g_FontMetrics)[0x20 * 2 + 1] >> 29) + 2) & 0xfc) * metrics_scale_x
				+ (float)((((unsigned int *)g_FontMetrics)[0x20 * 2 + 1] >> 23) & 0x3f) * scale_x;
			kern = 0.0f;
		} else {
			float pre;
			float sc_w;
			float sc_h;
			float drop;
			int row;
			int drawn;
			int left;
			int top;

			i += GetCharacterIndex(text, i, &character_index);
			metric = (unsigned int *)g_FontMetrics + character_index * 2;
			if (metric[1] & 0x1f800000) {
				if (character_index < 0x20 && fontColorsEnabled) {
					int alpha = (unsigned int)active_rgba >> 24;

					if (alpha >= 0x41) {
						rgba = 0x80c0c0c0;
					} else if (alpha > 0x20) {
						alpha = (alpha - 0x20) * 3 + 0x20;
						rgba = (alpha << 24) | 0xc0c0c0;
					} else {
						rgba = (active_rgba & 0xff000000) | 0xc0c0c0;
					}
				} else {
					rgba = active_rgba;
				}
				if ((*(unsigned short *)metric & 0xf) != active_page) {
					FontFileHeader *font;
					int page;
					int palette;

					active_page = *(unsigned short *)metric & 0xf;
					font = (FontFileHeader *)g_Font;
					page = (unsigned char)font->page_palette_map[active_page][0];
					palette = (unsigned char)font->page_palette_map[active_page][1];
					tex0 = ConstructEffectTex0(((int *)g_FontTableAPtr)[page], ((int *)g_FontTableBPtr)[palette], font->page_sizes[page][0], font->page_sizes[page][1],
						(unsigned char)font->page_types[page]);
				}
				sc_w = (float)((metric[1] >> 23) & 0x3f) * scale_x;
				sc_h = (float)((metric[1] >> 17) & 0x3f) * scale_y;
				pre = (float)(int)(((metric[0] >> 25) + 2) & 0xfc) * metrics_scale_x;
				advance = (kern + (float)(((metric[1] >> 29) + 2) & 0xfc)) * metrics_scale_x + (float)((metric[1] >> 23) & 0x3f) * scale_x;
				row = metric[1] >> 9;
				row &= 0xff;
				if (row < 0x80) {
					drop = (float)row * metrics_scale_y;
				} else {
					drop = ((float)row - 256.0f) * metrics_scale_y;
				}
				if (first_letter == 0) {
					x -= pre;
				} else {
					first_letter = 0;
				}
				top = (int)(y + drop + 0.5f);
				left = (int)(x + kern * metrics_scale_x + 0.5f);
				if (character_index >= 0x21 && enable_drop_shadow) {
					drawn = DrawSpriteFontWithShadow((float)left, (float)top, sc_w, sc_h, drop_shadow_x_offset, drop_shadow_y_offset, (metric[0] >> 16) & 0x1ff, metric[1] & 0x1ff,
						(metric[1] >> 23) & 0x3f, (metric[1] >> 17) & 0x3f, rgba, drop_shadow_color, tex0, one_to_one);
					if (drawn) {
						sprite_cnt += 2;
					}
				} else {
					drawn = DrawSpriteFont((float)left, (float)top, sc_w, sc_h, (metric[0] >> 16) & 0x1ff, metric[1] & 0x1ff, (metric[1] >> 23) & 0x3f, (metric[1] >> 17) & 0x3f,
						rgba, tex0, one_to_one);
					if (drawn) {
						sprite_cnt += 1;
					}
				}
				x += advance;
				kern = 0.0f;
				if ((metric[0] & 0xfff0) && i != length) {
					GetCharacterIndex(text, i + 1, &next_index);
					if (next_index != 0) {
						kern = (float)fpwKerning((alFontKerning *)((unsigned int)g_FontKerning + ((metric[0] >> 2) & 0x3ffc)), next_index);
					}
				}
			}
		}
	}
	if (sprite_cnt != 0) {
		int size = ((vu1_bufPtr - packet) >> 4) - 1;

		((unsigned int *)packet)[1] = 0;
		((unsigned int *)packet)[2] = 0;
		((unsigned int *)packet)[0] = size | 0x10000000;
		((unsigned int *)packet)[3] = size | 0x50000000;
		*(u128 *)(packet + 0x10) = GIFtag_FontSprite;
		((unsigned int *)packet)[4] = sprite_cnt | 0x8000;
		ZAddGSRegister((FXRegistrySystemInternal *)&FXReg, 8, 5, 1);
	} else {
		vu1_bufPtr -= 0x20;
	}
}

bool DrawSpriteFontGouraud(float sc_x, float sc_y, float sc_w, float sc_h, int tx_u, int tx_v, int tx_w, int tx_h, unsigned long *rgba, unsigned long tex0, int one_to_one) __asm__("DrawSpriteFontGouraud");
extern u128 GIFtag_FontSpriteGr __asm__("GIFtag_FontSpriteGr");
void FontPrint(float x, float y, unsigned long *rgba, char *s, int length, float scale_x, float scale_y, int alignment, bool enable_drop_shadow, unsigned long drop_shadow_color, float drop_shadow_x_offset, float drop_shadow_y_offset) __asm__("FontPrint___dupe2");

/* the four corner colours of a gradient glyph */
typedef struct fpCorners {
	/* 0x00 */ int rgba[4];
} fpCorners_t;

/* Not byte-exact yet: 11 instruction words differ, retail stores enable_drop_shadow to the stack before copying the corner colours */
GAME_SECTION(FontPrint___dupe2) void FontPrint(float x, float y, unsigned long *rgba, char *s, int length, float scale_x, float scale_y, int alignment, bool enable_drop_shadow, unsigned long drop_shadow_color, float drop_shadow_x_offset, float drop_shadow_y_offset)
{
	unsigned char *text = (unsigned char *)s;
	fpCorners_t active_rgba;
	fpCorners_t base_rgba;
	unsigned long shd_rgba[4];
	int character_index;
	int next_index;
	int keep_printing;
	int first_letter;
	int active_page;
	unsigned long tex0;
	int one_to_one;
	int width;
	int height;
	int i;
	int sprite_cnt;
	unsigned char *packet;
	unsigned int *metric;
	float metrics_scale_x;
	float metrics_scale_y;
	float kern;
	float sc_w;
	float sc_h;
	float advance;
	float pre;
	float drop;

	metrics_scale_x = scale_x * 0.25f;
	metrics_scale_y = scale_y * 0.25f;
	base_rgba.rgba[0] = rgba[0];
	base_rgba.rgba[1] = rgba[1];
	base_rgba.rgba[2] = rgba[2];
	base_rgba.rgba[3] = rgba[3];
	active_rgba = base_rgba;
	keep_printing = 1;
	first_letter = 1;
	kern = 0.0f;
	active_page = -1;
	tex0 = 0;
	shd_rgba[0] = drop_shadow_color;
	shd_rgba[1] = drop_shadow_color;
	shd_rgba[2] = drop_shadow_color;
	shd_rgba[3] = drop_shadow_color;
	one_to_one = 0;
	if (scale_x == 1.0f && scale_y == 1.0f && g_EnableOneToOne) {
		one_to_one = 1;
	} else if (fontClampScale) {
		scale_x = (float)(int)(scale_x * 10.0f + 0.5f) / 10.0f;
		scale_y = (float)(int)(scale_y * 10.0f + 0.5f) / 10.0f;
	}
	LoadFontToGS();
	ZAddGSRegister((FXRegistrySystemInternal *)&FXReg, 0x47, 0x33001, 0);
	if (s_FontRGBAWindow == 0) {
		s_FontRGBATable[0] = rgba[0];
	}
	switch (alignment) {
	case 0:
		break;
	case 1:
		x -= (float)(FontStringLength(s, length, scale_x) >> 1);
		break;
	case 2:
		x -= (float)FontStringLength(s, length, scale_x);
		break;
	case 3:
		y -= (float)(FontStringHeight(s, length, scale_y) >> 1);
		break;
	case 4:
		width = FontStringLength(s, length, scale_x);
		height = FontStringHeight(s, length, scale_y);
		x -= (float)(width >> 1);
		y -= (float)(height >> 1);
		break;
	case 5:
		width = FontStringLength(s, length, scale_x);
		height = FontStringHeight(s, length, scale_y);
		x -= (float)width;
		y -= (float)(height >> 1);
		break;
	case 6:
		y -= (float)FontStringHeight(s, length, scale_y);
		break;
	case 7:
		width = FontStringLength(s, length, scale_x);
		height = FontStringHeight(s, length, scale_y);
		y -= (float)height;
		x -= (float)(width >> 1);
		break;
	case 8:
		width = FontStringLength(s, length, scale_x);
		height = FontStringHeight(s, length, scale_y);
		x -= (float)width;
		y -= (float)height;
		break;
	}
	packet = vu1_bufPtr;
	sprite_cnt = 0;
	vu1_bufPtr = packet + 0x20;
	for (i = 0; keep_printing && i != length; i++) {
		if (text[i] == 0) {
			keep_printing = 0;
		} else if (text[i] >= 8 && text[i] < 16) {
			if (fontColorsEnabled) {
				int k;

				for (k = 0; k < 4; k++) {
					active_rgba.rgba[k] = (int)(rgba[k] & 0xff000000) | (s_FontRGBATable[text[i] - 8] & 0xffffff);
				}
			}
		} else if (text[i] == 0x20) {
			x += (float)(((((unsigned int *)g_FontMetrics)[0x20 * 2 + 1] >> 29) + 2) & 0xfc) * metrics_scale_x
				+ (float)((((unsigned int *)g_FontMetrics)[0x20 * 2 + 1] >> 23) & 0x3f) * scale_x;
			kern = 0.0f;
		} else {
			i += GetCharacterIndex(text, i, &character_index);
			metric = (unsigned int *)g_FontMetrics + character_index * 2;
			if (metric[1] & 0x1f800000) {
				int row;
				float draw_x;
				float draw_y;
				int left;
				int top;
				int shd_left;
				int shd_top;

				if (character_index < 0x20) {
					int k;

					for (k = 0; k < 4; k++) {
						int alpha = (unsigned int)active_rgba.rgba[k] >> 24;

						if (alpha >= 0x41) {
							rgba[k] = 0x80c0c0c0;
						} else if (alpha >= 0x21) {
							alpha = (alpha - 0x20) * 3 + 0x20;
							rgba[k] = (int)((alpha << 24) | 0xc0c0c0);
						} else {
							rgba[k] = (unsigned int)((active_rgba.rgba[k] & 0xff000000) | 0xc0c0c0);
						}
					}
				} else {
					int k;

					for (k = 0; k < 4; k++) {
						rgba[k] = active_rgba.rgba[k];
					}
				}
				if ((*(unsigned short *)metric & 0xf) != active_page) {
					FontFileHeader *font;
					int page;
					int palette;

					active_page = *(unsigned short *)metric & 0xf;
					font = (FontFileHeader *)g_Font;
					page = (unsigned char)font->page_palette_map[active_page][0];
					palette = (unsigned char)font->page_palette_map[active_page][1];
					tex0 = ConstructEffectTex0(((int *)g_FontTableAPtr)[page], ((int *)g_FontTableBPtr)[palette], font->page_sizes[page][0], font->page_sizes[page][1],
						(unsigned char)font->page_types[page]);
				}
				sc_w = (float)((metric[1] >> 23) & 0x3f) * scale_x;
				sc_h = (float)((metric[1] >> 17) & 0x3f) * scale_y;
				pre = (float)(int)(((metric[0] >> 25) + 2) & 0xfc) * metrics_scale_x;
				advance = (kern + (float)(((metric[1] >> 29) + 2) & 0xfc)) * metrics_scale_x + (float)((metric[1] >> 23) & 0x3f) * scale_x;
				row = metric[1] >> 9;
				row &= 0xff;
				if (row < 0x80) {
					drop = (float)row * metrics_scale_y;
				} else {
					drop = ((float)row - 256.0f) * metrics_scale_y;
				}
				if (first_letter == 0) {
					x -= pre;
				} else {
					first_letter = 0;
				}
				draw_x = x + kern * metrics_scale_x;
				draw_y = y + drop;
				left = (int)(draw_x + 0.5f);
				top = (int)(draw_y + 0.5f);
				shd_left = (int)(draw_x + drop_shadow_x_offset + 0.5f);
				shd_top = (int)(draw_y + drop_shadow_y_offset + 0.5f);
				if (character_index >= 0x21 && enable_drop_shadow) {
					if (DrawSpriteFontGouraud((float)shd_left, (float)shd_top, sc_w, sc_h, (metric[0] >> 16) & 0x1ff, metric[1] & 0x1ff,
							(metric[1] >> 23) & 0x3f, (metric[1] >> 17) & 0x3f, shd_rgba, tex0, one_to_one)) {
						sprite_cnt++;
					}
				}
				x += advance;
				if (DrawSpriteFontGouraud((float)left, (float)top, sc_w, sc_h, (metric[0] >> 16) & 0x1ff, metric[1] & 0x1ff,
						(metric[1] >> 23) & 0x3f, (metric[1] >> 17) & 0x3f, rgba, tex0, one_to_one)) {
					sprite_cnt++;
				}
				kern = 0.0f;
				if ((metric[0] & 0xfff0) && i != length) {
					GetCharacterIndex(text, i + 1, &next_index);
					if (next_index != 0) {
						kern = (float)fpwKerning((alFontKerning *)((unsigned int)g_FontKerning + ((metric[0] >> 2) & 0x3ffc)), next_index);
					}
				}
			}
		}
	}
	if (sprite_cnt != 0) {
		((unsigned int *)packet)[0] = (sprite_cnt * 8 + 1) | 0x10000000;
		((unsigned int *)packet)[1] = 0;
		((unsigned int *)packet)[2] = 0;
		((unsigned int *)packet)[3] = (sprite_cnt * 8 + 1) | 0x50000000;
		*(u128 *)(packet + 0x10) = GIFtag_FontSpriteGr;
		((unsigned int *)packet)[4] = sprite_cnt | 0x8000;
		ZAddGSRegister((FXRegistrySystemInternal *)&FXReg, 8, 5, 0);
	} else {
		vu1_bufPtr -= 0x20;
	}
}

GAME_SECTION(FontSetWindow) void FontSetWindowData(fontWindow_t *w, int a, int b, int c, int d, int e, int f, int g, int h)
{
	w->x = a;
	w->y = b;
	w->w = c;
	w->h = d;
	w->a = e;
	w->b = f;
	w->e = g;
	w->f = h;
	w->c = 0;
	w->d = 0;
	w->g = 0;
	w->h2 = 0;
}

GAME_SECTION(FontPrintWindow) void FontPrintWindow(FontWindow *window, unsigned long rgba, char *s, int length, float scale_x, float scale_y, unsigned long drop_shadow_rgba)
{
	short line_begs[504];
	short line_ends[504];
	short line_rgbas[504];
	int index;
	int next_index;
	float metrics_scale_x;
	float kern;
	int line_len_max;
	int auto_accept_format;
	int ideal_line_cnt;
	int line_len_orig;
	int line_cnt;
	int active_rgba;
	float last_line_len;
	int again;
	int first_letter = 1;
	int iline;
	int i;
	int j;
	int line_pos_y;
	unsigned long alpha;

	const unsigned char *text = (const unsigned char *)s;

	metrics_scale_x = scale_x * 0.25f;
	kern = 0.0f;
	index = 0;
	if (gameMode != 1 && gameMode != 6 && !(window->flags & 0x10)) {
		int x_ofs = (int)((float)Scrn.center_x - (float)Scrn.size_x * 0.5f);
		int y_ofs = (int)((float)Scrn.center_y - (float)Scrn.size_y * 0.5f);
		VU1_setScissor(window->win_left + x_ofs, window->win_right - 1 + x_ofs, window->win_top + y_ofs, window->win_bot - 1 + y_ofs);
	}
	s_FontRGBAWindow = 1;
	if ((unsigned char)(window->flags ^ 1) & 1) {
		line_len_max = window->win_right - window->text_x;
	} else {
		int left = window->text_x - window->win_left;
		int right = window->win_right - window->text_x;
		if (left < right) right = left;
		line_len_max = right * 2;
	}
	auto_accept_format = FPW_auto_accept;
	ideal_line_cnt = 0;
	line_len_orig = line_len_max;
	line_cnt = 0;
	active_rgba = 0;
	last_line_len = 0.0f;
	while (FPW_cache_mode != 2) {
		int determine_lines;
		int pos;
		int space;

		line_cnt = 0;
		determine_lines = 1;
		first_letter = 1;
		for (pos = 0; determine_lines && pos != length; pos++) {
			/* the space character for the break tests; set here, inside the loop, as retail does */
			space = 0x20;
			if (text[pos] == 0) {
				determine_lines = 0;
			} else if (line_cnt >= 499) {
				determine_lines = 0;
			} else {
				float line_len;
				int space_marker;
				int no_carriage_return;
				int next_line;

				line_begs[line_cnt] = pos;
				next_line = line_cnt + 1;
				line_rgbas[line_cnt] = active_rgba;
				line_len = 0.0f;
				space_marker = pos;
				no_carriage_return = 1;
				while (line_len < (float)line_len_max) {
					unsigned char c;

					{
						unsigned char ch = text[pos];

						if (ch == space || ch < 0x10 || (gameMode == 9 && ch == 0x23)) space_marker = pos;
					}
					if (fontColorsEnabled && (unsigned char)(text[pos] - 8) < 8) active_rgba = text[pos] - 8;
					c = text[pos];
					if (c == 0) {
						determine_lines = 0;
						no_carriage_return = 0;
						pos--;
					} else if (c == 1 || (gameMode == 9 && c == 0x23)) {
						no_carriage_return = 0;
						pos--;
					} else {
						unsigned int *metric;

						pos += GetCharacterIndex((unsigned char *)s, pos, &index);
						metric = (unsigned int *)(index * 8 + (int)g_FontMetrics);
						if (metric[1] & 0x1f800000) {
							float pre = (float)(int)(((metric[0] >> 25) + 2) & 0xfc) * metrics_scale_x;
							float ofs1 = (kern + (float)(((metric[1] >> 29) + 2) & 0xfc)) * metrics_scale_x + (float)((metric[1] >> 23) & 0x3f) * scale_x;
							float ofs2 = (float)((metric[1] >> 23) & 0x3f) * scale_x;

							if (first_letter) first_letter = 0;
							else line_len -= pre;
							if (pos != length && (GetCharacterIndex((unsigned char *)s, pos + 1, &next_index), next_index != 0)) {
								line_len += ofs1 + kern;
								if (metric[0] & 0xfff0) {
									kern = (float)fpwKerning((alFontKerning *)((int)g_FontKerning + ((metric[0] >> 2) & 0x3ffc)), next_index);
									kern = kern * metrics_scale_x;
								} else {
									kern = 0.0f;
								}
							} else {
								line_len += ofs2;
							}
						}
					}
					pos++;
					if (!no_carriage_return) break;
				}
				if (fontColorsEnabled && (float)line_len_max <= line_len) {
					if (index >= 8) {
						if (index <= 15) active_rgba = index - 8;
					}
				}
				line_ends[line_cnt] = space_marker;
				if (line_ends[line_cnt] == line_begs[line_cnt]) {
					if (line_len < (float)line_len_max) line_ends[line_cnt] = pos;
					else if (line_ends[line_cnt] + 1 < pos) line_ends[line_cnt] = pos - 2;
					else if (line_ends[line_cnt] < pos) line_ends[line_cnt] = pos - 1;
					else line_ends[line_cnt] = pos;
				}
				pos = line_ends[line_cnt];
				{
					unsigned char ch = text[pos];

					if (ch == space || ch < 0x10 || (gameMode == 9 && ch == 0x23)) line_ends[line_cnt]--;
				}
				line_cnt = next_line;
				last_line_len = line_len;
			}
		}
		again = 0;
		if (auto_accept_format == 0 && line_cnt >= 2) {
			if (ideal_line_cnt == 0) {
				if (last_line_len < (float)(line_len_max >> 2)) {
					ideal_line_cnt = line_cnt;
					again = 1;
					line_len_max -= (line_len_max - (int)last_line_len) / (line_cnt + 1);
				}
			} else if (ideal_line_cnt < line_cnt) {
				again = 1;
				line_len_max = line_len_orig;
				auto_accept_format = 1;
			}
		}
		if (!again) break;
	}
	if (FPW_cache_mode) {
		if (FPW_cache_mode == 1) {
			FPW_cache_line_cnt = line_cnt;
			for (i = 0; i < line_cnt && i < 12; i++) {
				FPW_cache_line_begs[i] = line_begs[i];
				FPW_cache_line_ends[i] = line_ends[i];
				FPW_cache_line_rgbas[i] = line_rgbas[i];
			}
		} else {
			line_cnt = FPW_cache_line_cnt;
			for (j = 0; j < line_cnt && j < 12; j++) {
				line_begs[j] = FPW_cache_line_begs[j];
				line_ends[j] = FPW_cache_line_ends[j];
				line_rgbas[j] = FPW_cache_line_rgbas[j];
			}
		}
	}
	window->max_width = 0;
	window->max_height = line_cnt * window->line_spacing;
	line_pos_y = window->text_y;
	if (window->flags & 2) line_pos_y -= window->max_height >> 1;
	for (iline = 0; iline < line_cnt; iline++, line_pos_y += window->line_spacing) {
		int line_len;
		int pixel_len;
		int skip_this_line = 0;

		if (line_pos_y + window->line_spacing < window->win_top) skip_this_line = 1;
		else if (window->win_bot < line_pos_y) skip_this_line = 1;
		line_len = line_ends[iline] - line_begs[iline] + 1;
		if (length > 0 && length < line_len) line_len = length;
		pixel_len = 0;
		if (FPW_cache_mode != 2) pixel_len = FontStringLength(s + line_begs[iline], line_len, scale_x);
		if (FPW_cache_mode) {
			if (FPW_cache_mode == 1) FPW_cache_line_pixels[iline] = pixel_len;
			else pixel_len = FPW_cache_line_pixels[iline];
		}
		if (window->max_width < pixel_len) window->max_width = pixel_len;
		if (!skip_this_line) {
			if (!(window->flags & 4)) {
				float xp;
				float yp;
				unsigned short flags;
				unsigned char cache_one_to_one;

				s_FontRGBATable[0] = rgba;
				yp = (float)line_pos_y;
				flags = window->flags;
				xp = (float)window->text_x;
				if (flags & 1) xp -= (float)(pixel_len >> 1);
				cache_one_to_one = g_EnableOneToOne;
				if (flags & 8) {
					xp += (float)window->sub_pixel_x * 0.0625f;
					yp += (float)window->sub_pixel_y * 0.0625f;
					g_EnableOneToOne = 0;
				}
				alpha = rgba & 0xff000000;
				FontPrint(xp, yp, (s_FontRGBATable[line_rgbas[iline]] & 0xffffff) | alpha, s + line_begs[iline], line_len, scale_x, scale_y, 0, ((unsigned short)window->flags >> 5) & 1, drop_shadow_rgba, (float)window->drop_shadow_offset_x, (float)window->drop_shadow_offset_y);
				g_EnableOneToOne = cache_one_to_one;
			}
			if (length > 0) {
				length -= line_len;
				if (length <= 0) break;
			}
		}
	}
	s_FontRGBAWindow = 0;
	if (gameMode != 1 && gameMode != 6 && !(window->flags & 0x10)) {
		VU1_setScissor(Scrn.center_x - (Scrn.size_x >> 1), Scrn.center_x + (Scrn.size_x >> 1), Scrn.center_y - (Scrn.size_y >> 1), Scrn.center_y + (Scrn.size_y >> 1));
	}
	FPW_cache_mode = 0;
}

GAME_SECTION(FontPrintWindowList) void FontPrintWindowList(FontWindow *window, unsigned long rgba, char **strings, int count, short selected, unsigned long selected_rgba, int &selected_x, int &selected_y, float scale)
{
	short line_begs[500];
	short line_ends[500];
	short line_rgbas[500];
	unsigned char *line_strings[500];
	int index;
	int next_index;
	int length;
	int first_letter;
	int line_cnt;
	int j;
	float metrics_scale_x;
	float line_len_max;

	/* fake match (register allocation): retail allocates window before the line scan locals */
	__asm__("" : "+r"(window));
	if (gameMode != 1 && !(window->flags & 0x10)) {
		VU1_setScissor(window->win_left, window->win_right - 1, window->win_top, window->win_bot - 1);
	}
	first_letter = 1;
	s_FontRGBAWindow = 1;
	length = -1;
	metrics_scale_x = scale * 0.25f;
	if (!(*(unsigned char *)&window->flags & 1)) {
		line_len_max = (float)(window->win_right - window->text_x);
	} else {
		int left = window->text_x - window->win_left;
		int right = window->win_right - window->text_x;

		if (left < right) {
			right = left;
		}
		line_len_max = (float)right;
		line_len_max *= 2.0f;
	}
	j = 0;
	do {
		line_cnt = 0;
		for (; j < count; j++) {
			unsigned char *text = (unsigned char *)strings[j];
			int pos = 0;

			while (text[pos] != 0 && line_cnt < 499) {
				int line = line_cnt;
				int space_marker;
				float line_len;

				line_strings[line] = text;
				line_begs[line] = pos;
				{
					short *line_rgba = line_rgbas + line;

					if (selected < 0) {
						*line_rgba = 0;
					} else if (selected != j) {
						*line_rgba = 0;
					} else {
						*line_rgba = 5;
					}
				}
				line_len = 0.0f;
				space_marker = pos;
				while (line_len < line_len_max) {
					if (text[pos] == 0x20 || text[pos] < 0x10 || text[pos] == 0x2f) {
						space_marker = pos;
					}
					if (text[pos] < 2 || (gameMode == 9 && text[pos] == 0x23)) {
						break;
					}
					pos += GetCharacterIndex(text, pos, &index);
					if (((unsigned int *)g_FontMetrics)[index * 2 + 1] & 0x1f800000) {
						float pre = (float)(int)(((((unsigned int *)g_FontMetrics)[index * 2] >> 25) + 2) & 0xfc) * metrics_scale_x;

						if (first_letter) {
							first_letter = 0;
						} else {
							line_len -= pre;
						}
						line_len += (float)((((unsigned int *)g_FontMetrics)[index * 2 + 1] >> 23) & 0x3f) * scale;
						GetCharacterIndex(text, pos + 1, &next_index);
						if (next_index >= 0x10) {
							line_len += (float)(((((unsigned int *)g_FontMetrics)[index * 2 + 1] >> 29) + 2) & 0xfc) * 0.25f * scale;
						}
					}
					pos++;
				}
				line_ends[line] = space_marker;
				if ((short)space_marker == line_begs[line]) {
					line_ends[line] = pos;
				}
				pos = line_ends[line];
				if (text[pos] == 0x20 || text[pos] < 0x10) {
					line_ends[line]--;
				}
				line_cnt++;
				if (text[pos] == 0) {
					break;
				}
				pos++;
				if (pos == length) {
					break;
				}
			}
		}
	} while (0);
	{
		int y;
		int i;

		{
			int height = line_cnt * window->line_spacing;

			window->max_width = 0;
			window->max_height = height;
			y = window->text_y;
			if (window->flags & 2) {
				y -= height >> 1;
			}
		}
		for (i = 0; i < line_cnt; i++) {
			if (y + window->line_spacing >= window->win_top && window->win_bot >= y) {
				int line_len = line_ends[i] - line_begs[i] + 1;
				int pixel_len;

				if (length > 0 && length < line_len) {
					line_len = length;
				}
				pixel_len = FontStringLength((char *)line_strings[i] + line_begs[i], line_len, 1.0f);
				if (window->max_width < pixel_len) {
					window->max_width = pixel_len;
				}
				if (!(window->flags & 4)) {
					unsigned short flags;

					s_FontRGBATable[0] = rgba;
					s_FontRGBATable[5] = selected_rgba;
					flags = window->flags;
					if (flags & 8) {
						float xp;
						float yp;
						unsigned short middle;

						if (flags & 1) {
							xp = (float)(window->text_x - (pixel_len >> 1)) + (float)window->sub_pixel_x * 0.0625f;
							middle = window->text_x;
						} else {
							xp = (float)window->text_x + (float)window->sub_pixel_x * 0.0625f;
							middle = window->text_x;
						}
						yp = (float)y + (float)window->sub_pixel_y * 0.0625f;
						if (line_rgbas[i] == 5) {
							selected_x = (short)middle;
							selected_y = (int)yp + (int)((float)window->line_spacing * 0.5f - 0.5f);
						}
						FontPrint(xp, yp, s_FontRGBATable[line_rgbas[i]], (char *)line_strings[i] + line_begs[i], line_len, scale, scale, 0, 0, 0x80000000, 0.0f, 0.0f);
					} else {
						if (flags & 1) {
							FontPrint((float)(window->text_x - (pixel_len >> 1)), (float)y, s_FontRGBATable[line_rgbas[i]], (char *)line_strings[i] + line_begs[i], line_len, scale, scale, 0, 0, 0x80000000, 0.0f, 0.0f);
						} else {
							FontPrint((float)window->text_x, (float)y, s_FontRGBATable[line_rgbas[i]], (char *)line_strings[i] + line_begs[i], line_len, scale, scale, 0, 0, 0x80000000, 0.0f, 0.0f);
						}
						if (line_rgbas[i] == 5) {
							selected_x = window->text_x;
							selected_y = y + (int)((float)window->line_spacing * 0.5f - 0.5f);
						}
					}
				}
				if (length > 0) {
					length -= line_len;
					if (length <= 0) {
						break;
					}
				}
			}
			y += window->line_spacing;
		}
	}
	s_FontRGBAWindow = 0;
	if (gameMode != 1 && !(window->flags & 0x10)) {
		VU1_setScissor(Scrn.center_x - (Scrn.size_x >> 1), Scrn.center_x + (Scrn.size_x >> 1), Scrn.center_y - (Scrn.size_y >> 1), Scrn.center_y + (Scrn.size_y >> 1));
	}
}

GAME_SECTION(GetFontMaxHeight) int GetFontMaxHeight()
{
	return FontGetMaxHeight();
}

GAME_SECTION(EnableFontColors) void EnableFontColors()
{
	FontEnableColors(1);
}

GAME_SECTION(DisableFontColors) void DisableFontColors()
{
	FontEnableColors(0);
}

GAME_SECTION(FontLen) int FontLen(const char *s, int len)
{
	return FontStringLength(s, len, 1.0f);
}

JUNK_ASM(func_00457248,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(FontLenScaled) int FontLenScaled(const char *s, int len, float scale)
{
	return FontStringLength(s, len, scale);
}

JUNK_ASM(func_00457298,
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x70\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n");

GAME_SECTION(FontPrintCenter) int FontPrintCenter(int xpos, int ypos, unsigned long rgba, char *s, int len)
{
	FontPrint(xpos, ypos, rgba, s, len, 1.0f, 1.0f, 1, false, 0x80000000, 0.0f, 0.0f);
	return xpos - (FontStringLength(s, len, 1.0f) >> 1);
}

GAME_SECTION(FontPrintCenterSmall) int FontPrintCenterSmall(int xpos, int ypos, unsigned long rgba, char *s, int len)
{
	int font_name = g_CurrentFontName;
	int return_val;
	FontSet(0);
	FontPrint(xpos, ypos, rgba, s, len, 1.0f, 1.0f, 1, false, 0x80000000, 0.0f, 0.0f);
	return_val = xpos - (FontStringLength(s, len, 1.0f) >> 1);
	FontSet(font_name);
	return return_val;
}

JUNK_ASM(func_00457468,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(FontPrintCenterScaledLarge) void FontPrintCenterScaledLarge(int xpos, int ypos, unsigned long rgba, char *s, int len, float scale)
{
	FontPrint(xpos, ypos, rgba, s, len, scale, scale, 1, false, 0x80000000, 0.0f, 0.0f);
}

GAME_SECTION(FontPrintRightSmall) void FontPrintRightSmall(int xpos, int ypos, unsigned long rgba, char *s, int len)
{
	int font_name = g_CurrentFontName;
	FontSet(0);
	FontPrint(xpos, ypos, rgba, s, len, 1.0f, 1.0f, 2, false, 0x80000000, 0.0f, 0.0f);
	FontSet(font_name);
}

GAME_SECTION(FontPrintSmall) void FontPrintSmall(int xpos, int ypos, unsigned long rgba, char *s, int len)
{
	int font_name = g_CurrentFontName;
	FontSet(0);
	FontPrint(xpos, ypos, rgba, s, len, 1.0f, 1.0f, 0, false, 0x80000000, 0.0f, 0.0f);
	FontSet(font_name);
}

GAME_SECTION(FontPrintScaled) void FontPrintScaled(float xpos, float ypos, unsigned long color, char *s, int len, float scale)
{
	FontPrint(xpos, ypos, color, s, len, scale, scale, 0, false, 0x80000000, 0.0f, 0.0f);
}

JUNK_ASM(func_00457680,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(SetFontWindow) void SetFontWindow(int a, int b, int c, int d, int e, int f, int g, int h, int i)
{
	FontSetWindowData((fontWindow_t *)a, b, c, d, e, f, g, h, i);
}

JUNK_ASM(func_004576C0,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(FontPrintWindowSmall) void FontPrintWindowSmall(FontWindow *window, unsigned long rgba, char *s, int len)
{
	int font_name = g_CurrentFontName;
	FontSet(0);
	FontPrintWindow(window, rgba, s, len, 1.0f, 1.0f, 0x80000000);
	FontSet(font_name);
}

JUNK_ASM(func_00457770,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(FontPrintWindowScaledGenericList) void FontPrintWindowScaledGenericList(FontWindow *window, unsigned long rgba, char **ps, int sCnt, unsigned long tex0, void *font_table, short selectedIdx, unsigned long selectedRgba, int &selectedLineX, int &selectedLineY, float user_font_scale)
{
	FontPrintWindowList(window, rgba, ps, sCnt, selectedIdx, selectedRgba, selectedLineX, selectedLineY, user_font_scale);
}

GAME_SECTION(LoadFontToGs) void LoadFontToGs()
{
	LoadFontToGS();
}

JUNK_ASM(func_004577D0,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n");

GAME_SECTION(FontGetUnicodeCharacter) short FontGetUnicodeCharacter(unsigned char *UTF8, int *utf8_index)
{
	int code;
	int shift = 0;

	code = 0;
	while ((UTF8[*utf8_index] << shift) & 0x80) shift++;
	switch (shift) {
	case 0:
		code = UTF8[*utf8_index] & 0x7f;
		*utf8_index += 1;
		break;
	case 2:
		code = ((UTF8[*utf8_index] & 0x1f) << 6) | (UTF8[*utf8_index + 1] & 0x3f);
		*utf8_index += 2;
		break;
	case 3:
		code = ((UTF8[*utf8_index] & 0xf) << 12) | ((UTF8[*utf8_index + 1] & 0x3f) << 6) | (UTF8[*utf8_index + 2] & 0x3f);
		*utf8_index += 3;
		break;
	case 4:
		code = (((UTF8[*utf8_index] & 0xf) << 18) | ((UTF8[*utf8_index + 1] & 0x3f) << 12) | ((UTF8[*utf8_index + 2] & 0x3f) << 6) | (UTF8[*utf8_index + 3] & 0x3f)) & 0x1fffff;
		*utf8_index += 4;
		break;
	case 5:
		code = (((UTF8[*utf8_index] & 0xf) << 24) | ((UTF8[*utf8_index + 1] & 0x3f) << 18) | ((UTF8[*utf8_index + 2] & 0x3f) << 12) | ((UTF8[*utf8_index + 3] & 0x3f) << 6) | (UTF8[*utf8_index + 4] & 0x3f)) & 0x3ffffff;
		*utf8_index += 5;
		break;
	case 6:
		code = ((UTF8[*utf8_index] << 30) | ((UTF8[*utf8_index + 1] & 0x3f) << 24) | ((UTF8[*utf8_index + 2] & 0x3f) << 18) | ((UTF8[*utf8_index + 3] & 0x3f) << 12) | ((UTF8[*utf8_index + 4] & 0x3f) << 6) | (UTF8[*utf8_index + 5] & 0x3f)) & 0x7fffffff;
		*utf8_index += 6;
		break;
	case 1:
	case 7:
		code = 0x3f;
		*utf8_index += 1;
		break;
	}
	return code;
}

JUNK_ASM(func_00457A28,
	"\tsra $2, $2, 16\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x1020\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x1020\n"
	"\tnop\n");
