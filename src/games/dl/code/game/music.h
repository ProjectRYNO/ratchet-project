#ifndef MUSIC_H
#define MUSIC_H

struct MobyInstance;

struct music_Playing { // 0x28
	/* 0x00 */ unsigned int handle;
	/* 0x04 */ short track;
	/* 0x06 */ short volume;
	/* 0x08 */ short flags;
	/* 0x0a */ short status;
	/* 0x0c */ short pause;
	/* 0x0e */ short unpause;
	/* 0x10 */ short transition;
	/* 0x12 */ short fade;
	/* 0x14 */ int queuelen;
	/* 0x18 */ int remain;
	/* 0x1c */ MobyInstance *pMoby;
	/* 0x20 */ int channel;
	/* 0x24 */ int timer;
};

#endif
