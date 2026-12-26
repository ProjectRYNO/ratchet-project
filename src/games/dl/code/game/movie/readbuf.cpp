#include "common.h"
#include "game_section.h"
#include "movie.h"

GAME_SECTION(readBufCreate) void readBufCreate(ReadBuf *b)
{
	b->size = sizeof(b->data);
	b->put = 0;
	b->count = 0;
}

GAME_SECTION(readBufDelete) void readBufDelete(ReadBuf *b)
{
}

GAME_SECTION(readBufBeginPut) int readBufBeginPut(ReadBuf *b, unsigned char **ptr)
{
	int size = b->size - b->count;

	if (size != 0) *ptr = b->data + b->put;
	return size;
}

GAME_SECTION(readBufEndPut) int readBufEndPut(ReadBuf *b, int size)
{
	int size_ok = b->size - b->count;
	if (size < size_ok) size_ok = size;
	b->put = (b->put + size_ok) % b->size;
	b->count += size_ok;
	return size_ok;
}

GAME_SECTION(readBufBeginGet) int readBufBeginGet(ReadBuf *b, unsigned char **ptr)
{
	if (b->count != 0)
		*ptr = b->data + ((b->put - b->count + b->size) % b->size);
	return b->count;
}

GAME_SECTION(readBufEndGet) int readBufEndGet(ReadBuf *b, int size)
{
	int size_ok = b->count;
	if (size < size_ok) size_ok = size;
	b->count -= size_ok;
	return size_ok;
}
