#ifndef IOPLOAD_H
#define IOPLOAD_H
#include "../sdk/i18n.h"

typedef struct { // 0x8
	/* 0x0 */ int offset;
	/* 0x4 */ int length;
} datablock;

struct bootwad { // 0x80
	/* 0x00 */ datablock english;
	/* 0x08 */ datablock french;
	/* 0x10 */ datablock german;
	/* 0x18 */ datablock spanish;
	/* 0x20 */ datablock italian;
	/* 0x28 */ datablock hudwad_c[6];
	/* 0x58 */ datablock boot_plates[4];
	/* 0x78 */ datablock sram;
};

enum IOPMODULEFUNCTIONSET {
	IOPMODULEFUNCTIONSET_NONE = 0,
	IOPMODULEFUNCTIONSET_SIO2MAN = 1,
	IOPMODULEFUNCTIONSET_MULTITAP_MANAGER = 2,
	IOPMODULEFUNCTIONSET_MCMAN = 3,
	IOPMODULEFUNCTIONSET_MCSERV = 4,
	IOPMODULEFUNCTIONSET_PADMAN = 5,
	IOPMODULEFUNCTIONSET_SOUND_DEVICE_LIBRARY = 6,
	IOPMODULEFUNCTIONSET_989SND_LIBRARY = 7,
	IOPMODULEFUNCTIONSET_STREAMER = 8,
	IOPMODULEFUNCTIONSET_ASTRM = 9,
	IOPMODULEFUNCTIONSET_DEV9 = 10,
	IOPMODULEFUNCTIONSET_IOP_MSIF_RPC_INTERFACE = 11,
	IOPMODULEFUNCTIONSET_NET_CONFIGURATION = 12,
	IOPMODULEFUNCTIONSET_EZNETCNF = 13,
	IOPMODULEFUNCTIONSET_INET_SERVICE = 14,
	IOPMODULEFUNCTIONSET_INET_CONTROL = 15,
	IOPMODULEFUNCTIONSET_INET_PPP = 16,
	IOPMODULEFUNCTIONSET_INET_PPPOE = 17,
	IOPMODULEFUNCTIONSET_LIBNET = 18,
	IOPMODULEFUNCTIONSET_INET_SMAP_DRIVER = 19,
	IOPMODULEFUNCTIONSET_USB_DRIVER = 20,
	IOPMODULEFUNCTIONSET_LGKBM = 21,
	IOPMODULEFUNCTIONSET_LGAUD = 22,
	IOPMODULEFUNCTIONSET_EZNETCTL_INET = 23
};

struct IOPMODULELOAD { // 0x168
	/* 0x000 */ int module_id;
	/* 0x004 */ int module_expected_size;
	/* 0x008 */ int module_load_size;
	/* 0x00c */ int module_unload_size;
	/* 0x010 */ int module_memory_leak;
	/* 0x014 */ int argument_size;
	/* 0x018 */ char arguments[256];
	/* 0x118 */ char name[64];
	/* 0x158 */ unsigned char loaded;
	/* 0x15c */ void *irx_data;
	/* 0x160 */ datablock *irx_module;
	/* 0x164 */ IOPMODULEFUNCTIONSET function_set;
};

struct IOPMODULELOADQUEUE { // 0x2338
	/* 0x0000 */ int num_iop_modules;
	/* 0x0004 */ int max_size;
	/* 0x0008 */ int actual_load_size;
	/* 0x000c */ int expected_load_size;
	/* 0x0010 */ IOPMODULELOAD iop_modules[25];
};

#endif
