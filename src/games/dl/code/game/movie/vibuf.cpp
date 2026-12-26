#include "common.h"
#include "game_section.h"
#include "movie.h"

extern "C" {
	int CreateSema(SemaParam *);
	int DeleteSema(int);
	int SignalSema(int);
	int WaitSema(int);
	void DIntr();
	void EIntr();
}

#define REG_DMAC_ENABLER (*(volatile unsigned int *)0x1000F520)
#define REG_DMAC_ENABLEW (*(volatile unsigned int *)0x1000F590)
#define REG_DMAC_3_IPU_FROM_CHCR (*(volatile unsigned int *)0x1000B000)
#define REG_DMAC_4_IPU_TO_CHCR (*(volatile unsigned int *)0x1000B400)
#define REG_DMAC_4_IPU_TO_QWC (*(volatile unsigned int *)0x1000B420)
#define REG_DMAC_4_IPU_TO_MADR (*(volatile unsigned int *)0x1000B410)
#define REG_DMAC_4_IPU_TO_TADR (*(volatile unsigned int *)0x1000B430)
#define REG_IPU_BP (*(volatile unsigned int *)0x10002020)
#define REG_IPU_CMD (*(volatile unsigned int *)0x10002000)
#define REG_DMAC_3_IPU_FROM_MADR (*(volatile unsigned int *)0x1000B010)
#define REG_DMAC_3_IPU_FROM_TADR (*(volatile unsigned int *)0x1000B020)
#define REG_DMAC_3_IPU_FROM_QWC (*(volatile unsigned int *)0x1000B030)
#define REG_DMAC_3_IPU_FROM_CHCR (*(volatile unsigned int *)0x1000B000)
#define REG_IPU_CTRL (*(volatile unsigned int *)0x10002010)
#define REG_DMAC_4_IPU_TO_CHCR (*(volatile unsigned int *)0x1000B400)

extern char D_3D3218[] __asm__("D_3D3218");
void ErrMessage(char *) __asm__("ErrMessage");
void scTag2(QWORD *, void *, unsigned int, unsigned int) __asm__("scTag2");
int viBufReset(ViBuf *) __asm__("viBufReset");
void setD4_CHCR___dupe3(unsigned int) __asm__("setD4_CHCR___dupe3");

GAME_SECTION(getFIFOindex) int getFIFOindex(ViBuf *f, void *addr)
{
	if (addr == (void *)((unsigned int)(f->tag + (f->n + 1)) & 0xfffffff)) return 0;
	return ((unsigned int)addr - (unsigned int)f->data) >> 11;
}

GAME_SECTION(setD3_CHCR___dupe2) void setD3_CHCR___dupe2(unsigned int val)
{
	DIntr();
	REG_DMAC_ENABLEW = REG_DMAC_ENABLER | 0x10000;
	REG_DMAC_3_IPU_FROM_CHCR = val;
	REG_DMAC_ENABLEW = REG_DMAC_ENABLER & 0xfffeffff;
	EIntr();
}

GAME_SECTION(setD4_CHCR___dupe3) void setD4_CHCR___dupe3(unsigned int val)
{
	DIntr();
	REG_DMAC_ENABLEW = REG_DMAC_ENABLER | 0x10000;
	REG_DMAC_4_IPU_TO_CHCR = val;
	REG_DMAC_ENABLEW = REG_DMAC_ENABLER & 0xfffeffff;
	EIntr();
}

GAME_SECTION(scTag2) void scTag2(QWORD *q, void *addr, unsigned int id, unsigned int qwc)
{
	q->q[0] = ((unsigned long)(int)addr << 32) | (((unsigned long)(int)id << 32) >> 4) | (unsigned long)qwc;
}

GAME_SECTION(viBufCreate) int viBufCreate(ViBuf *f, u_long128 *data, u_long128 *tag, int size, TimeStamp *ts, int n_ts)
{
	SemaParam param;

	f->data = data;
	f->tag = (u_long128 *)(((unsigned int)tag & 0xfffffff) | 0x20000000);
	f->n = size;
	f->buffSize = size << 11;
	f->ts = ts;
	f->n_ts = n_ts;
	param.initCount = 1;
	param.maxCount = 1;
	f->sema = CreateSema(&param);
	viBufReset(f);
	f->totalBytes = 0;
	return 1;
}

GAME_SECTION(viBufReset) int viBufReset(ViBuf *f)
{
	int i;

	i = 0;
	f->isActive = 1;
	f->dmaStart = 0;
	f->dmaN = 0;
	f->readBytes = 0;
	f->count_ts = 0;
	f->wt_ts = 0;
	if (0 < f->n_ts) {
		do {
			f->ts[i].pts = -1;
			f->ts[i].dts = -1;
			f->ts[i].pos = 0;
			f->ts[i].len = 0;
			i++;
		} while (i < f->n_ts);
	}
	i = 0;
	if (0 < f->n) {
		do {
			scTag2((QWORD *)(f->tag + i), (void *)((unsigned int)(f->data + i * 0x80) & 0xfffffff), 3, 0x80);
			i++;
		} while (i < f->n);
	}
	scTag2((QWORD *)(f->tag + i), (void *)((unsigned int)f->tag & 0xfffffff), 2, 0);
	REG_DMAC_4_IPU_TO_QWC = 0;
	REG_DMAC_4_IPU_TO_MADR = (unsigned int)f->data & 0xfffffff;
	REG_DMAC_4_IPU_TO_TADR = (unsigned int)f->tag & 0xfffffff;
	setD4_CHCR___dupe3(5);
	return 1;
}

GAME_SECTION(viBufBeginPut) void viBufBeginPut(ViBuf *f, unsigned char **ptr0, int *len0, unsigned char **ptr1, int *len1)
{
	int en;
	int pos;

	WaitSema(f->sema);
	pos = ((f->dmaStart + f->dmaN) * 0x800 + f->readBytes) % f->buffSize;
	int dmaN2 = f->dmaN + 2;
	en = (f->n - dmaN2) * 0x800 - f->readBytes;
	if (en <= f->buffSize - pos) {
		*ptr0 = (unsigned char *)f->data + pos;
		*len0 = en;
		*ptr1 = 0;
		*len1 = 0;
	} else {
		*ptr0 = (unsigned char *)f->data + pos;
		*len0 = f->buffSize - pos;
		*ptr1 = (unsigned char *)f->data;
		*len1 = en - (f->buffSize - pos);
	}
	SignalSema(f->sema);
}

GAME_SECTION(viBufEndPut) void viBufEndPut(ViBuf *f, int size)
{
	WaitSema(f->sema);
	f->readBytes += size;
	f->totalBytes += size;
	SignalSema(f->sema);
}

namespace ns_viBufAddDMA {
typedef struct { int block_data; int tags; int block_count; int read_block; int queued_blocks; int pending_bytes; unsigned char p18[0x28]; int sema; int is_active; } ViBuf;
extern int WaitSema(int) __asm__("WaitSema");
extern int SignalSema(int) __asm__("SignalSema");
extern void setD4_CHCR___dupe3(unsigned int) __asm__("setD4_CHCR___dupe3");
extern int getFIFOindex_impl(int, int) __asm__("getFIFOindex");
extern void scTag2_impl(int, int, int, int) __asm__("scTag2");
extern void ErrMessage_impl(char *) __asm__("ErrMessage");
extern char D_3D3218[] __asm__("D_3D3218");

int viBufAddDMA(ViBuf *ring) __asm__("viBufAddDMA");
GAME_SECTION(viBufAddDMA) int viBufAddDMA(ViBuf *ring)
{
	int patched_last = 0;
	unsigned int chcr;
	int dma_block;
	int done_blocks;
	int new_blocks;
	int first_new;
	int i;

	WaitSema(ring->sema);
	if (ring->is_active == 0) {
		ErrMessage_impl(D_3D3218);
		return 0;
	}
	setD4_CHCR___dupe3(5);
	chcr = REG_DMAC_4_IPU_TO_CHCR;
	dma_block = getFIFOindex_impl((int)ring, REG_DMAC_4_IPU_TO_MADR);
	done_blocks = (dma_block + ring->block_count - ring->read_block) % ring->block_count;
	new_blocks = ring->pending_bytes / 0x800;
	ring->pending_bytes = ring->pending_bytes - new_blocks * 0x800;
	ring->read_block = (ring->read_block + done_blocks) % ring->block_count;
	ring->queued_blocks = ring->queued_blocks - done_blocks;
	first_new = (ring->read_block + ring->queued_blocks) % ring->block_count;
	if (new_blocks > 0) {
		int last_offset = ring->block_count - 1;
		int last_block = (ring->read_block + ring->queued_blocks + last_offset) % ring->block_count;
		scTag2_impl(ring->tags + last_block * 16, ring->block_data + last_block * 0x800, 3, 0x80);
		patched_last = 1;
	}
	{
		int block = first_new;
		for (i = 0; i < new_blocks; i++) {
			int tag_id = i != new_blocks - 1 ? 3 : 0;
			scTag2_impl(ring->tags + block * 16, ring->block_data + block * 0x800, tag_id, 0x80);
			block = (block + 1) % ring->block_count;
		}
	}
	ring->queued_blocks = ring->queued_blocks + new_blocks;
	if (ring->queued_blocks != 0) {
		if (patched_last) {
			chcr = (chcr & 0xFFFFFFF) | 0x30000000;
		}
		setD4_CHCR___dupe3(chcr | 0x100);
	}
	SignalSema(ring->sema);
	return 1;
}
} // ns_viBufAddDMA

GAME_SECTION(viBufStopDMA) int viBufStopDMA(ViBuf *f)
{
	WaitSema(f->sema);
	f->isActive = 0;
	setD4_CHCR___dupe3(5);
	f->env.d4madr = REG_DMAC_4_IPU_TO_MADR;
	f->env.d4tadr = REG_DMAC_4_IPU_TO_TADR;
	f->env.d4qwc = REG_DMAC_4_IPU_TO_QWC;
	f->env.d4chcr = REG_DMAC_4_IPU_TO_CHCR;
	while ((REG_IPU_CTRL & 0xF0) != 0) {
	}
	setD3_CHCR___dupe2(0);
	f->env.d3madr = REG_DMAC_3_IPU_FROM_MADR;
	f->env.d3qwc = REG_DMAC_3_IPU_FROM_TADR;
	f->env.d3chcr = REG_DMAC_3_IPU_FROM_CHCR;
	f->env.ipubp = REG_IPU_BP;
	f->env.ipuctrl = REG_IPU_CTRL;
	SignalSema(f->sema);
	return 1;
}

namespace ns_viBufRestartDMA {
typedef struct { unsigned int data; unsigned int tags; int block_count; int dma_start; int dma_count; int byte_count; int size; unsigned int madr; unsigned int tadr; unsigned int qwc; unsigned int chcr; unsigned int from_madr; unsigned int from_qwc; unsigned int from_chcr; unsigned int ipu_bp; unsigned int ipu_ctrl; int sema; int active; } ViBuf;
extern int WaitSema(int) __asm__("WaitSema");
extern int SignalSema(int) __asm__("SignalSema");
extern void setD4_CHCR___dupe3(unsigned int) __asm__("setD4_CHCR___dupe3");
extern void setD3_CHCR___dupe2(unsigned int) __asm__("setD3_CHCR___dupe2");
extern int getFIFOindex_impl(int, int) __asm__("getFIFOindex");

int viBufRestartDMA(ViBuf *vi_buf) __asm__("viBufRestartDMA");
GAME_SECTION(viBufRestartDMA) int viBufRestartDMA(ViBuf *vi_buf)
{
	unsigned int saved_bp = vi_buf->ipu_bp;
	unsigned int bit_position = saved_bp & 0x7F;
	unsigned int buffered_qwords = ((saved_bp >> 16) & 3) + ((saved_bp >> 8) & 0xF);
	unsigned int madr = vi_buf->madr - buffered_qwords * 16;
	unsigned int qwc = vi_buf->qwc + buffered_qwords;
	unsigned int chcr = vi_buf->chcr | 0x100;
	unsigned int tadr = vi_buf->tadr;
	WaitSema(vi_buf->sema);
	if (madr < vi_buf->data) {
		int tag;
		int m;
		qwc = (vi_buf->data - madr) >> 4;
		tadr = vi_buf->tags & 0xFFFFFFF;
		madr += vi_buf->block_count << 11;
		tag = 0;
		if (vi_buf->madr != vi_buf->data) {
			tag = vi_buf->madr == vi_buf->data + (vi_buf->block_count << 11) ? 0 : 3;
		}
		chcr = (vi_buf->chcr & 0xFFFFFFF) | (tag << 28) | 0x100;
		m = (vi_buf->block_count - vi_buf->dma_start) % vi_buf->block_count;
		if (m < 0 || m >= vi_buf->dma_count) {
			vi_buf->dma_start = vi_buf->block_count - 1;
			vi_buf->dma_count = vi_buf->dma_count + 1;
		}
	} else {
		int a = getFIFOindex_impl((int)vi_buf, vi_buf->madr);
		int b = getFIFOindex_impl((int)vi_buf, madr);
		if (a != b) {
			int tag;
			int m;
			tadr = (vi_buf->tags + a * 16) & 0xFFFFFFF;
			qwc = (vi_buf->data + (a << 11) - madr) >> 4;
			tag = vi_buf->data + (vi_buf->madr - vi_buf->data) % (unsigned int)(vi_buf->block_count << 11) == vi_buf->data + (((vi_buf->dma_start + vi_buf->dma_count) % vi_buf->block_count) << 11) ? 0 : 3;
			chcr = (vi_buf->chcr & 0xFFFFFFF) | (tag << 28) | 0x100;
			m = (b + vi_buf->block_count - vi_buf->dma_start) % vi_buf->block_count;
			if (m < 0 || m >= vi_buf->dma_count) {
				vi_buf->dma_start = b;
				vi_buf->dma_count = vi_buf->dma_count + 1;
			}
		}
	}
	if (vi_buf->from_madr != 0 && vi_buf->from_qwc != 0) {
		*(volatile unsigned int *)0x1000B010 = vi_buf->from_madr;
		*(volatile unsigned int *)0x1000B020 = vi_buf->from_qwc;
		setD3_CHCR___dupe2(vi_buf->from_chcr | 0x100);
	}
	if (vi_buf->dma_count != 0) {
		if (*(volatile int *)0x10002010 < 0) { do {} while (*(volatile int *)0x10002010 < 0); }
		*(volatile unsigned int *)0x10002000 = bit_position;
		if (*(volatile int *)0x10002010 < 0) { do {} while (*(volatile int *)0x10002010 < 0); }
	}
	*(volatile unsigned int *)0x1000B410 = madr;
	*(volatile unsigned int *)0x1000B430 = tadr;
	*(volatile unsigned int *)0x1000B420 = qwc;
	if (vi_buf->dma_count != 0) {
		setD4_CHCR___dupe3(chcr);
	}
	*(volatile unsigned int *)0x10002010 = vi_buf->ipu_ctrl;
	vi_buf->active = 1;
	SignalSema(vi_buf->sema);
	return 1;
}
} // ns_viBufRestartDMA

GAME_SECTION(viBufDelete) int viBufDelete(ViBuf *f)
{
	setD4_CHCR___dupe3(5);
	REG_DMAC_4_IPU_TO_QWC = 0;
	REG_DMAC_4_IPU_TO_MADR = 0;
	REG_DMAC_4_IPU_TO_TADR = 0;
	DeleteSema(f->sema);
	return 1;
}

GAME_SECTION(viBufCount) int viBufCount(ViBuf *f)
{
	int ret;
	WaitSema(f->sema);
	ret = (f->dmaN << 11) + f->readBytes;
	SignalSema(f->sema);
	return ret;
}

GAME_SECTION(viBufFlush) void viBufFlush(ViBuf *f)
{
	WaitSema(f->sema);
	f->readBytes = ((f->readBytes + 0x7ff) / 0x800) * 0x800;
	SignalSema(f->sema);
}

GAME_SECTION(viBufModifyPts) int viBufModifyPts(ViBuf *f, TimeStamp *new_ts)
{
	register long neg64 asm("$12");
	register int neg asm("$15");
	int rd = ((f->wt_ts - f->count_ts) + f->n_ts) % f->n_ts;
	int datasize = f->n * 0x800;
	int loop = 1;

	if (0 < f->count_ts) {
		TimeStamp *ts = f->ts + rd;
		if (ts->len != 0 && new_ts->len != 0) {
			neg64 = -1;
			neg = -1;
			do {
				int pos = ts->pos;
				int tgt = new_ts->pos;
				if ((((pos + datasize) - tgt) % datasize) < new_ts->len) {
					int size = ts->len;
					int overlap = (tgt + new_ts->len) - pos;
					if (size < overlap) overlap = size;
					ts->pos = (pos + overlap) % datasize;
					ts->len = size - overlap;
					if (ts->len == 0) {
						if (ts->pts >= 0) {
							ts->pts = neg64;
							ts->dts = neg64;
							ts->pos = 0;
							ts->len = 0;
						}
						int c = f->count_ts - 1;
						if (c <= neg) c = 0;
						f->count_ts = c;
					}
				} else {
					loop = 0;
				}
				rd = (rd + 1) % f->n_ts;
				if (!loop) break;
				{
					register int off asm("$2");
					register TimeStamp *base asm("$3");
					register int tlen asm("$4");
					off = rd * 0x18;
					base = f->ts;
					ts = (TimeStamp *)((char *)base + off);
					tlen = ts->len;
					if (tlen == 0) break;
				}
			} while (new_ts->len != 0);
		}
	}
	return 0;
}

GAME_SECTION(viBufPutTs) int viBufPutTs(ViBuf *f, TimeStamp *ts)
{
	int ret = 0;

	WaitSema(f->sema);
	if (f->count_ts < f->n_ts) {
		viBufModifyPts(f, ts);
		if (ts->pts >= 0 || ts->dts >= 0) {
			f->ts[f->wt_ts].pts = ts->pts;
			f->ts[f->wt_ts].dts = ts->dts;
			f->ts[f->wt_ts].pos = ts->pos;
			f->ts[f->wt_ts].len = ts->len;
			f->count_ts++;
			f->wt_ts = (f->wt_ts + 1) % f->n_ts;
		}
		ret = 1;
	}
	SignalSema(f->sema);
	return ret;
}

GAME_SECTION(viBufGetTs) int viBufGetTs(ViBuf *f, TimeStamp *ts)
{
	int found = 0;
	unsigned int read_address;
	int buffer_size;
	int count, i, index;
	unsigned int ipu_bp;
	int bit_offset;
	int read_offset, write_index;

	read_address = REG_DMAC_4_IPU_TO_MADR;
	ipu_bp = REG_IPU_BP;
	bit_offset = f->env.ipubp & 0x7F;
	buffer_size = f->n << 11;
	read_address -= (((ipu_bp >> 16) & 3) + ((ipu_bp >> 8) & 0xF)) << 4;
	WaitSema(f->sema);
	ts->pts = -1;
	ts->dts = -1;
	read_offset = (read_address + (bit_offset >> 3) + buffer_size - (unsigned int)f->data) % buffer_size;
	count = f->count_ts;
	write_index = f->wt_ts;
	for (i = 0; i < count && !found; i++) {
		index = (write_index - count + f->n_ts + i) % f->n_ts;
		if ((read_offset + buffer_size - f->ts[index].pos) % buffer_size < f->ts[index].len) {
			found = 1;
			ts->pts = f->ts[index].pts;
			ts->dts = f->ts[index].dts;
			f->ts[index].pts = -1;
			f->ts[index].dts = -1;
			f->count_ts -= f->count_ts < 2 ? f->count_ts : 1;
		}
	}
	SignalSema(f->sema);
	return 1;
}
