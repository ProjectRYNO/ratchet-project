// GAME_EXTRA_FLAGS: @stackargs
#include "common.h"
#include "game_section.h"
#include "movie.h"

extern "C" {
	int snd_InitMovieSoundEx(int, int, int, int, int, int);
	void snd_CloseMovieSound();
	void snd_StartMovieSoundEx(int, int, int, unsigned int, int);
	void snd_ResetMovieSound();
	void snd_UpdateMovieADPCM(int, unsigned int);
	int snd_GetTransStatus();
	unsigned int snd_GetMovieNAX();
	int sceSifSetDma(sceSifDmaData *, int);
	int sceSifDmaStat(int);
	void FlushCache(int);
}

#define STACK_ARGS                              \
	__attribute__((register_precision(s0, 128))) \
	__attribute__((register_precision(s0, 128))) \
	__attribute__((register_precision(s1, 128))) \
	__attribute__((register_precision(s2, 128))) \
	__attribute__((register_precision(s3, 128))) \
	__attribute__((register_precision(s4, 128))) \
	__attribute__((register_precision(s5, 128))) \
	__attribute__((register_precision(s6, 128))) \
	__attribute__((register_precision(s7, 128))) \
	__attribute__((register_precision(fp, 128)))

void sendPCM(AudioDec *) __asm__("sendPCM");
void sendADPCM(AudioDec *) __asm__("sendADPCM");
void sendSPDIF(AudioDec *) __asm__("sendSPDIF");
int sendToIOP(AudioDec *, int, unsigned char *, int) __asm__("sendToIOP");

GAME_SECTION(audioDecCreate) int audioDecCreate(AudioDec *ad, unsigned char *buff, int buffSize, sceMpegStrType type)
{
	int ret;

	ad->data = buff;
	ad->size = buffSize;
	ad->state = 0;
	ad->type = type;
	ad->hdrCount = 0;
	ad->put = 0;
	ad->count = 0;
	ad->totalBytes = 0;
	ad->totalBytesSent = 0;
	ad->iopLastPos = 0;
	ad->iopPausePos = 0;
	if (type == sceMpegStrPCM) {
		ad->iopBuffSize = 0x6000;
	} else if (type == sceMpegStrADPCM) {
		ad->iopBuffSize = 0x400;
	} else {
		ad->iopBuffSize = 0xc000;
	}
	ret = snd_InitMovieSoundEx(ad->iopBuffSize, 0x1000, 0x400, 0, 5, ad->type);
	ad->iopBuff = ret;
	if (ret < 0) return 0;
	return 1;
}

GAME_SECTION(audioDecDelete) int audioDecDelete(AudioDec *ad)
{
	snd_CloseMovieSound();
	return 1;
}

JUNK_ASM(func_004EF788, "\taddiu $29,$29,0x10\n\tnop\n");

GAME_SECTION(audioDecStart) void audioDecStart(AudioDec *ad)
{
	if (ad->type != sceMpegStrADPCM) {
		snd_StartMovieSoundEx(ad->iopBuff, (ad->iopBuffSize / 0x400) * 0x400, ad->iopBuff + ad->iopPausePos, 0, 0);
	} else {
		snd_StartMovieSoundEx(ad->iopBuff, (ad->iopBuffSize / 0x400) * 0x400, ad->iopPausePos, ad->sshd.rate, ad->sshd.ch);
	}
	ad->state = 2;
}

GAME_SECTION(audioDecReset) void audioDecReset(AudioDec *ad)
{
	snd_ResetMovieSound();
	volatile AudioDec *vad = ad;
	vad->iopPausePos = 0;
	vad->state = 0;
	vad->hdrCount = 0;
	vad->put = 0;
	vad->count = 0;
	vad->totalBytes = 0;
	vad->totalBytesSent = 0;
	vad->iopLastPos = 0;
}

GAME_SECTION(audioDecBeginPut) void audioDecBeginPut(AudioDec *ad, unsigned char **ptr0, int *len0, unsigned char **ptr1, int *len1)
{
	int len;

	if (ad->state == 0) {
		if (ad->type != sceMpegStrDATA) {
			*ptr0 = (unsigned char *)ad->sshd.id + ad->hdrCount;
			*len0 = 0x28 - ad->hdrCount;
			*ptr1 = ad->data;
			*len1 = ad->size;
			return;
		}
		*ptr0 = ad->data;
		*len0 = ad->size;
		*ptr1 = 0;
		*len1 = 0;
	} else {
		len = ad->size - ad->count;
		if (len <= ad->size - ad->put) {
			*ptr0 = ad->data + ad->put;
			*len0 = len;
			*ptr1 = 0;
			*len1 = 0;
		} else {
			*ptr0 = ad->data + ad->put;
			*len0 = ad->size - ad->put;
			*ptr1 = ad->data;
			*len1 = len - (ad->size - ad->put);
		}
	}
}

GAME_SECTION(audioDecEndPut) void audioDecEndPut(AudioDec *ad, int size)
{
	int hdr_add;

	if (ad->state == 0) {
		if (ad->type != sceMpegStrDATA) {
			hdr_add = (size <= 0x28 - ad->hdrCount) ? size : 0x28 - ad->hdrCount;
			ad->hdrCount += hdr_add;
			if (0x27 < ad->hdrCount) {
				ad->state = 1;
			}
			size -= hdr_add;
		} else {
			ad->state = 1;
		}
	}
	if (ad->type == sceMpegStrADPCM) {
		ad->size = (ad->size / 0x100) * 0x100;
	}
	ad->count += size;
	ad->totalBytes += size;
	ad->put = (ad->put + size) % ad->size;
}

GAME_SECTION(audioDecIsPreset) int audioDecIsPreset(AudioDec *ad)
{
	switch (ad->type) {
	case sceMpegStrPCM:
	case sceMpegStrDATA:
		return (ad->totalBytesSent < ad->iopBuffSize) ^ 1;
	case sceMpegStrADPCM:
		return (ad->totalBytesSent < 0x1000) ^ 1;
	default:
		return 1;
	}
}

GAME_SECTION(audioDecSend) void audioDecSend(AudioDec *ad)
{
	if (ad->state != 0) {
		if (ad->type == sceMpegStrDATA) {
			sendSPDIF(ad);
		} else if (ad->type == sceMpegStrPCM) {
			sendPCM(ad);
		} else if (ad->type == sceMpegStrADPCM) {
			sendADPCM(ad);
		}
	}
}

GAME_SECTION(iopGetArea) void iopGetArea(int *pd0, int *d0, int *pd1, int *d1, AudioDec *ad, int pos)
{
	int len;
	int diff;

	len = (((pos + ad->iopBuffSize) - ad->iopLastPos) - 0x400) % ad->iopBuffSize;
	diff = pos - ad->iopLastPos;
	if ((unsigned int)diff < 0x400) {
		*pd0 = ad->iopBuff;
		*d0 = 0;
		*pd1 = ad->iopBuff;
		*d1 = 0;
		return;
	}
	len = (len / 0x400) * 0x400;
	if (len <= ad->iopBuffSize - ad->iopLastPos) {
		*pd0 = ad->iopBuff + ad->iopLastPos;
		*d0 = len;
		*pd1 = 0;
		*d1 = 0;
		return;
	}
	*pd0 = ad->iopBuff + ad->iopLastPos;
	*d0 = ad->iopBuffSize - ad->iopLastPos;
	*pd1 = ad->iopBuff;
	*d1 = len - (ad->iopBuffSize - ad->iopLastPos);
}

extern "C" {
extern void stack_args_callee(int);
__attribute__((section(".text.stack_args_front"))) void stack_args_front(void)
{
	stack_args_callee(0);
	__asm__("" : : : "$16", "$17", "$18", "$19", "$20", "$21", "$22", "$23", "$30");
}
}

int sendToIOP2area(AudioDec *ad, int pd0, int d0, int pd1, int d1, unsigned char *ps0, int s0, unsigned char *ps1, int s1) STACK_ARGS;
GAME_SECTION(sendToIOP2area) int sendToIOP2area(AudioDec *ad, int pd0, int d0, int pd1, int d1, unsigned char *ps0, int s0, unsigned char *ps1, int s1)
{
	int excess;
	int room_left;
	if (d0 + d1 < s0 + s1) {
		excess = s0 + s1 - (d0 + d1);
		if (s1 <= excess) {
			s0 -= excess - s1;
			s1 = 0;
		} else {
			s1 -= excess;
		}
	}
	if (d0 <= s0) {
		sendToIOP(ad, pd0, ps0, d0);
		sendToIOP(ad, pd1, ps0 + d0, s0 - d0);
		sendToIOP(ad, pd1 + s0 - d0, ps1, s1);
	} else if ((room_left = d0 - s0) <= s1) {
		sendToIOP(ad, pd0, ps0, s0);
		sendToIOP(ad, pd0 + s0, ps1, room_left);
		sendToIOP(ad, pd1, ps1 + d0 - s0, s1 - room_left);
	} else {
		sendToIOP(ad, pd0, ps0, s0);
		sendToIOP(ad, pd0 + s0, ps1, s1);
	}
	return s0 + s1;
}

GAME_SECTION(sendToIOP) int sendToIOP(AudioDec *ad, int dst, unsigned char *src, int size)
{
	sceSifDmaData transData;

	if (size <= 0) return 0;
	FlushCache(0);
	transData.data = (unsigned int)src;
	transData.addr = dst;
	transData.size = size;
	transData.mode = 0;
	int id;
	do {
		id = sceSifSetDma(&transData, 1);
	} while (id == 0);
	return size;
}

GAME_SECTION(sendToSPU) void sendToSPU(AudioDec *ad, unsigned char *src, int size, int spuAddr)
{
	sceSifDmaData transData;

	FlushCache(0);
	transData.data = (unsigned int)src;
	transData.addr = ad->iopBuff;
	transData.size = size;
	transData.mode = 0;
	int did;
	do {
		did = sceSifSetDma(&transData, 1);
	} while (did == 0);
	while (sceSifDmaStat(did) >= 0) {
	}
	snd_UpdateMovieADPCM(size, spuAddr);
}

GAME_SECTION(sendPCM) void sendPCM(AudioDec *ad)
{
	int pd0;
	int d0;
	int pd1;
	int d1;
	unsigned char *ps0;
	int s0;
	int s1;
	int count_sent = 0;

	switch (ad->state) {
	case 1:
		pd1 = 0;
		d1 = 0;
		pd0 = ad->iopBuff + ad->totalBytesSent % ad->iopBuffSize;
		d0 = ad->iopBuffSize - ad->totalBytesSent;
		break;
	case 2: {
		unsigned int trans = snd_GetTransStatus();
		iopGetArea(&pd0, &d0, &pd1, &d1, ad, (trans & 0xffffff) - ad->iopBuff);
		break;
	}
	case 3:
		return;
	}
	int count = ad->count;
	int size = ad->size;
	int aligned = (count / 0x400) * 0x400;
	int pos = ((ad->put - count) + size) % size;
	s0 = size - pos;
	if (aligned < s0) s0 = aligned;
	ps0 = ad->data + pos;
	s1 = aligned - s0;
	if (d0 + d1 >= 0x400) {
		if (s0 + s1 >= 0x400) {
			count_sent = sendToIOP2area(ad, pd0, d0, pd1, d1, ps0, s0, ad->data, s1);
		}
	}
	ad->count = ad->count - count_sent;
	ad->totalBytesSent = ad->totalBytesSent + count_sent;
	ad->iopLastPos = (ad->iopLastPos + count_sent) % ad->iopBuffSize;
}

namespace ns_sendADPCM {
typedef int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef struct {
	int state;
	u8 p4[0x14];
	int channel_count;
	int interleave_size;
	u8 p20[0x14];
	int ring_data;
	int write_position;
	int buffered_bytes;
	int capacity;
	u8 p44[0xC];
	int sent_bytes;
	u8 p54[0xC];
	int sound_write_position;
} AudioDecInterleavedView;

typedef struct {
	u8 pad[0x7F00];
	u8 buf[0x100];
} AudioStagingArea;

extern u8 audio_interleave_block_buffer[] __asm__("D_00328750");
extern AudioStagingArea audio_decoder_staging_area __asm__("D_00320850");
extern int snd_send_sync_command_5b(void) __asm__("snd_GetMovieNAX");
extern void audio_decoder_send_block(void *, int, int, int) __asm__("sendToSPU");

static __inline__ void set_flags(u8 *flags, s32 value) {
	*flags = value;
}

void sendADPCM(AudioDecInterleavedView *decoder_ptr) __asm__("sendADPCM");
GAME_SECTION(sendADPCM) void sendADPCM(AudioDecInterleavedView *decoder_ptr) {
	AudioDecInterleavedView *decoder = (AudioDecInterleavedView *)decoder_ptr;
	s32 pending = 0;
	s32 channel, byte_index, gathered;
	u8 *source;

	switch (decoder->state) {
	case 1:
		if (decoder->buffered_bytes < 0x1000) {
			return;
		}
		pending = 0x1000 - decoder->sent_bytes;
		break;
	case 2:
		pending = (snd_send_sync_command_5b() - decoder->sound_write_position) & 0xFFF;
		break;
	case 3:
		return;
	}
	while (pending >= 0x100 && decoder->buffered_bytes >= decoder->channel_count << 8) {
		s32 pending_after = pending - 0x100;

		for (channel = 0; channel < decoder->channel_count; channel++) {
			AudioStagingArea *staging = &audio_decoder_staging_area;
			u8 *block = staging->buf;
			u8 *dest = &audio_interleave_block_buffer[0];
			s32 size = 0x1000;

			gathered = 0;
			source = (u8 *)decoder->ring_data + (decoder->write_position - decoder->buffered_bytes + decoder->capacity) % decoder->capacity;
			source += channel * decoder->interleave_size;
			do {
				for (byte_index = 0; byte_index < decoder->interleave_size; byte_index++) {
					*dest++ = *source++;
					gathered++;
				}
				source += decoder->interleave_size * (decoder->channel_count - 1);
			} while (gathered < 0x100);
			if (decoder->sound_write_position + 0x100 == size) {
				set_flags(&staging->buf[0xF1], 3);
			}
			if (decoder->sound_write_position == 0) {
				set_flags(&block[1], 6);
				set_flags(&block[0x11], 2);
			}
			audio_decoder_send_block((u8 *)decoder, (s32)&audio_interleave_block_buffer[0], 0x100, (channel << 12) + decoder->sound_write_position);
		}
		decoder->sound_write_position = (decoder->sound_write_position + 0x100) % 0x1000;
		decoder->buffered_bytes -= decoder->channel_count << 8;
		decoder->sent_bytes += 0x100;
		pending = pending_after;
	}
}
} // ns_sendADPCM

GAME_SECTION(sendSPDIF) void sendSPDIF(AudioDec *ad)
{
}
