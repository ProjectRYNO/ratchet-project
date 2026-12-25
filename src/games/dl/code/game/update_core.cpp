#include "common.h"
#include "game_section.h"
#include "globals.h"
#include "gameglobals.h"
#include "sound.h"
#include "wad.h"
#include "draw.h"
#include "memcard.h"
struct UberSound;

typedef struct restartData {
	/* 0x00 */ int flag;
	/* 0x04 */ char unk04[0x100];
} restartData_t;

extern restartData_t restartData __asm__("D_171B2C");
void *mpeg_malloc(unsigned int size, unsigned int align) __asm__("mpeg_malloc");
extern SpaceDef Space __asm__("Space");
extern int g_easyAbort __asm__("g_easyAbort");
void SwitchToLevel(int, int, int) __asm__("SwitchToLevel");
extern void (*SceneEndFunc)(void *) __asm__("SceneEndFunc");
void RestartGame() __asm__("RestartGame");
void *mpeg_a_buff __asm__("D_2206C0") GAME_GP_DATA = 0;
void *mpeg_b_buff __asm__("D_2206C4") GAME_GP_DATA = 0;
void *mpeg_c_buff __asm__("D_2206C8") GAME_GP_DATA = 0;
unsigned int mpeg_a_size __asm__("D_2206CC") GAME_GP_DATA = 0;
unsigned int mpeg_b_size __asm__("D_2206D0") GAME_GP_DATA = 0;
unsigned int mpeg_c_size __asm__("D_2206D4") GAME_GP_DATA = 0;
unsigned int mpeg_a_allocated __asm__("D_2206D8") GAME_GP_DATA = 0;
unsigned int mpeg_b_allocated __asm__("D_2206DC") GAME_GP_DATA = 0;
unsigned int mpeg_c_allocated __asm__("D_2206E0") GAME_GP_DATA = 0;
void FastMemZero(void *, int) __asm__("FastMemZero");
void mpeg_malloc_reset(void *a, unsigned int size_a, void *b, unsigned int size_b, void *c, unsigned int size_c) __asm__("mpeg_malloc_reset");
extern SoundGlobals Sound __asm__("Sound");
extern MovieQueue gMovieQueue __asm__("gMovieQueue");
extern int gFadeVolumes[6] __asm__("gFadeVolumes");
extern int pendingGameMode __asm__("pendingGameMode");
extern void *SceneEndParam __asm__("SceneEndParam");
extern int movie_track __asm__("movie_track");
void FadeToBlack(int, int) __asm__("FadeToBlack");
void FastMemSet(void *, int, int) __asm__("FastMemSet");
void music_StartTrack(int, int, int) __asm__("music_StartTrack");
void music_Unpause() __asm__("music_Unpause");
void VU1_initChain() __asm__("VU1_initChain");
void mode_movieUnInit() __asm__("mode_movieUnInit");


extern musicStartView musicStart __asm__("musicStart");
extern int g_movie_lsn __asm__("g_movie_lsn");
extern int g_movie_size __asm__("g_movie_size");
extern binblock *g_movie_subtitles __asm__("g_movie_subtitles");
extern int g_movie_language __asm__("g_movie_language");
extern int g_fullscreen __asm__("g_fullscreen");
extern "C" int snd_SetReverbEx(int, int, int, int, int);
extern "C" void FlushCache(int);
void UberSound_Stop(unsigned int) __asm__("Stop___dupe2");
void Help_Kill() __asm__("Help_Kill");
void mode_movieInit(int lsn, int size, binblock *subtitles, int language, bool fullscreen) __asm__("mode_movieInit___dupe2");
extern MEMSLOTS MemSlots __asm__("D_0023AB00");
extern int vu1_bufSize __asm__("vu1_bufSize");
extern memcard_globals g_memcard __asm__("D_171948");
extern wadinfo g_wad __asm__("D_001C2040");
extern SceneDef Scene __asm__("Scene");
extern EffectTex EffectTexs[128] __asm__("EffectTexs");
extern unsigned char g_spinSpeed __asm__("g_spinSpeed");
void Abort(MovieQueue *) __asm__("Abort___dupe2");
int DeQueueMovie(MovieQueue *, int &, int &) __asm__("DeQueueMovie");
int mode_pop(int, int) __asm__("mode_pop");
void mode_requestChange(int, int, int, int, char *) __asm__("mode_requestChange");
void VU1_syncChain(int) __asm__("VU1_syncChain");
void VU1_sendChain() __asm__("VU1_sendChain");
void LoadFontToGs() __asm__("LoadFontToGs");
void memcard_Update() __asm__("memcard_Update");
int GetMovieOffset(int) __asm__("GetMovieOffset");
int movie(int, int, void *(*)(unsigned int, unsigned int), int, int) __asm__("movie");
void ResetTieLightingCache() __asm__("ResetTieLightingCache");
void RebuildMobyJointCache() __asm__("RebuildMobyJointCache");
void PIB_RefreshAll() __asm__("PIB_RefreshAll");
void vsync_callback(int) __asm__("vsync_callback");
void UpdateModeMovie(void *pMemA_, unsigned int SizeA_, void *pMemB_, unsigned int SizeB_, void *pMemC_, unsigned int SizeC_) __asm__("UpdateModeMovie");
extern "C" {
	int snd_StreamSafeCdSync(int);
	int snd_StreamSafeCdRead(unsigned int, unsigned int, void *, sceCdRMode *);
	int sceGsSyncVCallback(void (*)(int));
	int sceGsSyncPath(int, unsigned short);
}













GAME_SECTION(mpeg_malloc_reset) void mpeg_malloc_reset(void *a, unsigned int size_a, void *b, unsigned int size_b, void *c, unsigned int size_c)
{
	mpeg_b_buff = b;
	mpeg_b_size = size_b;
	mpeg_c_buff = c;
	mpeg_c_size = size_c;
	mpeg_a_buff = a;
	mpeg_a_size = size_a;
	mpeg_c_allocated = 0;
	mpeg_b_allocated = 0;
	mpeg_a_allocated = 0;
	FastMemZero(a, size_a);
	FastMemZero(mpeg_b_buff, mpeg_b_size);
	FastMemZero(mpeg_c_buff, mpeg_c_size);
}

GAME_SECTION(mpeg_malloc) void *mpeg_malloc(unsigned int size, unsigned int align)
{
	char *p;
	char *t;
	t = (char *)mpeg_a_buff + mpeg_a_allocated - 1;
	p = (char *)((unsigned int)(t + align) & -align);
	if (p + size < (char *)mpeg_a_buff + mpeg_a_size) {
		mpeg_a_allocated = p + size - (char *)mpeg_a_buff;
	} else {
		t = (char *)mpeg_b_buff + mpeg_b_allocated - 1;
		p = (char *)((unsigned int)(t + align) & -align);
		if (p + size < (char *)mpeg_b_buff + mpeg_b_size) {
			mpeg_b_allocated = p + size - (char *)mpeg_b_buff;
		} else {
			t = (char *)mpeg_c_buff + mpeg_c_allocated - 1;
			p = (char *)((unsigned int)(t + align) & -align);
			if (p + size < (char *)mpeg_c_buff + mpeg_c_size) {
				mpeg_c_allocated = p + size - (char *)mpeg_c_buff;
			}
		}
	}
	return p;
}

extern unsigned int MoviesPlayedRecord[] __asm__("MoviesPlayedRecord");
extern wadinfo g_wad __asm__("D_001C2040");
extern unsigned char SettingsLanguage __asm__("D_171DF5");
int GetMovieOffset(int id) __asm__("GetMovieOffset");
void TagMoviesAsPlayed(MovieQueue *) __asm__("TagMoviesAsPlayed");
void mode_movieInit(int absolute_idx) __asm__("mode_movieInit");
/* Not byte-exact yet: 16 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(mode_movieInit) void mode_movieInit(int absolute_idx)
{
	int idx;
	int language;
	int lsn;
	int size;
	binblock *subs;
	int full;
	if (absolute_idx < 0) {
		g_movie_size = 0;
		return;
	}
	idx = GetMovieOffset(absolute_idx);
	MoviesPlayedRecord[(unsigned int)absolute_idx >> 5] |= 1 << (absolute_idx & 0x1f);
	TagMoviesAsPlayed(&gMovieQueue);
	language = SettingsLanguage;
	size = g_wad.mpeg.story[idx * 2 + 1].length;
	lsn = g_wad.mpeg.story[idx * 2 + 1].offset + g_wad.mpeg.sector;
	full = idx == 0x18;
	subs = &g_wad.mpeg.story[idx * 2];
	if (gMovieQueue.intro) language = 0;
	mode_movieInit(lsn, size, subs, language, full);
}

GAME_SECTION(mode_movieInit___dupe2) void mode_movieInit(int lsn, int size, binblock *subtitles, int language, bool fullscreen)
{
	Sound.reverb_changed |= 8;
	snd_SetReverbEx(2, 0, 0, 0, 0);
	FlushCache(0);
	g_movie_lsn = lsn;
	g_movie_size = size;
	g_movie_subtitles = subtitles;
	g_movie_language = language;
	g_fullscreen = fullscreen;
	FadeToBlack(4, 1);
	movie_track = musicStart.play.track;
	UberSound_Stop(1);
	FastMemSet(gFadeVolumes, 0x400, 0x18);
	Help_Kill();
}

GAME_SECTION(mode_movieUnInit) void mode_movieUnInit()
{
	if (g_easyAbort == 0) g_easyAbort = 1;
	FadeToBlack(4, 0);
	FastMemSet(gFadeVolumes, 0x400, 0x18);
	music_StartTrack(movie_track, 1, 0x400);
	music_Unpause();
	Sound.reverb_changed |= 0x10;
	VU1_initChain();
	if (SceneEndFunc && gMovieQueue.mItemCount == 0 && pendingGameMode != 2 && pendingGameMode != 1) {
		SceneEndFunc(SceneEndParam);
		SceneEndFunc = 0;
		SceneEndParam = 0;
	}
}

static inline void setAborted(MovieQueue *q, bool b)
{
	if (b) q->mAborted = 1;
}

GAME_SECTION(UpdateModeMovie) void UpdateModeMovie(void *pMemA_, unsigned int SizeA_, void *pMemB_, unsigned int SizeB_, void *pMemC_, unsigned int SizeC_)
{
	void *movie_mem_chunk_a;
	unsigned int movie_mem_size_a;
	void *movie_mem_chunk_b;
	unsigned int movie_mem_size_b;
	void *movie_mem_chunk_c;
	unsigned int movie_mem_size_c;
	Subtitle *buf;
	int aborted;
	int absolute_nextMovie;
	int nextType;
	int off;
	bool donePlayingMpegs;
	sceCdRMode mode;

	FastMemSet(gFadeVolumes, 0x400, 0x18);
	if (g_movie_size == 0) {
		Abort(&gMovieQueue);
		mode_pop(0, 0);
		return;
	}
	movie_mem_size_c = vu1_bufSize << 1;
	movie_mem_chunk_a = MemSlots.tie_cache;
	movie_mem_size_a = 0xf8000;
	movie_mem_chunk_b = MemSlots.moby_joint_cache;
	movie_mem_size_b = 0xc0000;
	movie_mem_chunk_c = MemSlots.vu1_chain[0];
	if (pMemA_) {
		movie_mem_chunk_a = pMemA_;
		movie_mem_size_a = SizeA_;
	}
	if (pMemB_) {
		movie_mem_chunk_b = pMemB_;
		movie_mem_size_b = SizeB_;
	}
	if (pMemC_) {
		movie_mem_chunk_c = pMemC_;
		movie_mem_size_c = SizeC_;
	}
	buf = (Subtitle *)((char *)MemSlots.tie_cache + 0xf8000);
	VU1_syncChain(1);
	LoadFontToGs();
	VU1_sendChain();
	VU1_syncChain(1);
	FlushCache(0);
	UberSound_Stop(1);
	while (g_memcard.stage > 2 || g_memcard.nextstage >= 0) memcard_Update();
	nextType = -1;
	absolute_nextMovie = 0;
	donePlayingMpegs = false;
	do {
		if (g_movie_subtitles && g_movie_subtitles->offset) {
			mode.trycount = 100;
			mode.spindlctrl = g_spinSpeed;
			mode.datapattern = 0;
			snd_StreamSafeCdSync(0);
			snd_StreamSafeCdRead(g_movie_subtitles->offset + g_wad.mpeg.sector, 0x10, buf, &mode);
			snd_StreamSafeCdSync(0);
			Scene.subtitles = buf;
		} else {
			Scene.subtitles = 0;
		}
		Scene.iframe = 0;
		mpeg_malloc_reset(movie_mem_chunk_a, movie_mem_size_a, movie_mem_chunk_b, movie_mem_size_b, movie_mem_chunk_c, movie_mem_size_c);
		aborted = movie(g_movie_lsn, g_movie_size, mpeg_malloc, g_movie_language, g_fullscreen);
		setAborted(&gMovieQueue, aborted == 1);
		if (aborted && !(g_easyAbort & 0x40)) {
			gMovieQueue.mAborted = 1;
			Abort(&gMovieQueue);
		}
		if (gMovieQueue.intro) {
			switch (++gMovieQueue.intro) {
			case 2:
				g_fullscreen = 0;
				g_easyAbort = 1;
				off = GetMovieOffset(0);
				break;
			case 3:
				if ((bootSettings.Wide & 0xff) == 0) {
					g_fullscreen = 1;
					g_easyAbort = 0;
					off = GetMovieOffset(1);
} else {
					g_fullscreen = 0;
					g_easyAbort = 1;
					off = GetMovieOffset(0);
				}
				gMovieQueue.intro = 1;
				break;
			default:
				g_fullscreen = 0;
				g_easyAbort = 1;
				off = GetMovieOffset(0);
				gMovieQueue.intro = 1;
				break;
			}
			g_movie_subtitles = &g_wad.mpeg.story[off * 2];
			g_movie_lsn = g_wad.mpeg.story[off * 2 + 1].offset + g_wad.mpeg.sector;
			g_movie_size = g_wad.mpeg.story[off * 2 + 1].length;
		} else if (gMovieQueue.mItemCount == 0) {
			donePlayingMpegs = true;
		} else {
			DeQueueMovie(&gMovieQueue, absolute_nextMovie, nextType);
			if (nextType == 0) {
				g_fullscreen = absolute_nextMovie == 0x18;
				off = GetMovieOffset(absolute_nextMovie);
				g_movie_subtitles = &g_wad.mpeg.story[off * 2];
				g_movie_lsn = g_wad.mpeg.story[off * 2 + 1].offset + g_wad.mpeg.sector;
				g_movie_size = g_wad.mpeg.story[off * 2 + 1].length;
			} else if (nextType == 1) {
				donePlayingMpegs = true;
			}
		}
	} while (!donePlayingMpegs);
	snd_StreamSafeCdSync(0);
	sceGsSyncVCallback(vsync_callback);
	sceGsSyncPath(0, 0);
	ResetTieLightingCache();
	EffectTexs[1].tex0 = 0;
	RebuildMobyJointCache();
	VU1_initChain();
	if (aborted == 0 && nextType == 1) {
		mode_requestChange(2, 2, absolute_nextMovie, 0, 0);
	} else {
		mode_pop(0, 0);
		if (pendingGameMode == 3) PIB_RefreshAll();
	}
}

JUNK_ASM(func_004E5548,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(RestartGame) void RestartGame()
{
	int one = 1;
	Space.first_entry = one;
	restartData.flag = one;
	g_easyAbort = one;
	SwitchToLevel(1, 1, -1);
}
