#include "common.h"
#include "game_section.h"
#include "movie.h"

int D_220910 __asm__("D_220910") GAME_GP_DATA = 0;
extern char D_3D31E8[] __asm__("D_3D31E8");
extern char D_3D3200[] __asm__("D_3D3200");

extern "C" {
	void snd_StreamSafeCdBreak();
	int snd_StreamSafeCdSync(int);
	int snd_StreamSafeCdRead(unsigned int, unsigned int, void *, sceCdRMode *);
	int sceCdGetError();
	int printf(const char *, ...);
}

GAME_SECTION(strFileOpen) int strFileOpen(StrFile *file, int lsn, int size)
{
	D_220910 = 0;
	file->pos = lsn;
	file->size = size;
	return 1;
}

GAME_SECTION(strFileClose) int strFileClose(StrFile *file)
{
	snd_StreamSafeCdBreak();
	snd_StreamSafeCdSync(0);
	return 1;
}

GAME_SECTION(strFileRead) int strFileRead(StrFile *file, void *buff, int size)
{
	int count = 0;
	sceCdRMode mode;
	if (D_220910 != 0) {
		FlushCache(2);
		if (snd_StreamSafeCdSync(1) == 0) {
			D_220910 = 0;
			if (sceCdGetError() == 0) {
				count = (size >> 11) << 11;
				file->pos += size >> 11;
			} else {
				printf(D_3D31E8);
			}
		}
	} else {
		mode.trycount = 100;
		mode.spindlctrl = 0;
		mode.datapattern = 0;
		snd_StreamSafeCdSync(0);
		if (snd_StreamSafeCdRead(file->pos, size >> 11, buff, &mode) != 0) {
			D_220910 = 1;
		} else {
			printf(D_3D3200);
		}
		count = 0;
	}
	return count;
}
