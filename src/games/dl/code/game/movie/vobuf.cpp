#include "common.h"
#include "game_section.h"
#include "movie.h"

extern "C" {
	void DIntr();
	void EIntr();
}

GAME_SECTION(voBufCreate) void voBufCreate(VoBuf *f, VoData *data, VoTag *tag, int size)
{
	register int i __asm__("$8");
	volatile VoBuf *vf = f;
	vf->count = 0;
	i = 0;
	vf->data = data;
	vf->tag = tag;
	vf->size = size;
	vf->write = 0;
	if (size > 0) {
		int offset = 0;
		do {
			((VoTag *)(offset + (int)f->tag))->status = 0;
			((VoTag *)(offset + (int)f->tag))->buffer = i;
			i++;
			offset += sizeof(VoTag);
		} while (i < size);
	}
}

GAME_SECTION(voBufDelete) void voBufDelete(VoBuf *f)
{
}

GAME_SECTION(voBufReset) void voBufReset(VoBuf *f)
{
	volatile VoBuf *vf = f;
	vf->count = 0;
	vf->write = 0;
}

GAME_SECTION(voBufIsFull) int voBufIsFull(VoBuf *f)
{
	return f->count == f->size;
}

GAME_SECTION(voBufIncCount) void voBufIncCount(VoBuf *f)
{
	DIntr();
	f->tag[f->write].status = 2;
	int count = f->count;
	int size = f->size;
	((volatile VoBuf *)f)->count = count + 1;
	((volatile VoBuf *)f)->write = (((volatile VoBuf *)f)->write + 1) % size;
	EIntr();
}

GAME_SECTION(voBufGetData) VoData *voBufGetData(VoBuf *f)
{
	if (voBufIsFull(f)) return 0;
	return f->data + f->write;
}

GAME_SECTION(voBufIsEmpty) int voBufIsEmpty(VoBuf *f)
{
	return f->count == 0;
}

GAME_SECTION(voBufGetTag) VoTag *voBufGetTag(VoBuf *f)
{
	if (voBufIsEmpty(f)) return 0;
	int write = ((volatile VoBuf *)f)->write;
	int count = ((volatile VoBuf *)f)->count;
	int size = f->size;
	return f->tag + ((write - count) + size) % size;
}

GAME_SECTION(voBufDecCount) void voBufDecCount(VoBuf *f)
{
	if (0 < ((volatile VoBuf *)f)->count) {
		f->count = ((volatile VoBuf *)f)->count - 1;
	}
}
