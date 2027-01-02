#include "common.h"
#include "boot.h"
#include "gameglobals.h"

// Boot option wire format recovered from 0x1579F0 and 0x157B30.
// Eight little-endian bytes encoded as sixteen uppercase hexadecimal digits.
extern "C" {

#ifdef BOOT_RETAIL_OPTIONS
// SPDX-License-Identifier: GPL-3.0-only
// Adapted from OpenRAC/rac4-decomp src/core/boot_options_{pack,unpack}.c
// edeadfc0501c3dcebb85f47b45071e6ea7ea41cd. See drawCamera.LICENSE.
// Retail comparison only. The reserved nibble retains stack bits and the
// decoder requires exactly 16 uppercase hex digits followed by a NUL.
// Use BOOT_OPTIONS=safe for deterministic output or untrusted input.
extern u8 optionSettings[] __asm__("bootSettings");
extern const char bootByteFormat[] __asm__("D_0021DC88");
int sprintf(char *, const char *, ...);
char *strcpy(char *, const char *);

typedef struct bootPacket {
	/* 0x00:0 */ u64 wide : 1;
	/* 0x00:1 */ u64 progressive : 1;
	/* 0x00:2 */ u64 stereo : 1;
	/* 0x00:3 */ u64 music : 11;
	/* 0x01:6 */ u64 effects : 11;
	/* 0x03:1 */ u64 language : 3;
	/* 0x03:4 */ u64 reserved : 4;
	/* 0x08 */ u64 high;
} bootPacket_t;

void __attribute__((section(".boot_get_options"))) GetBootOptionsFromSettings(char *output)
{
	bootPacket_t code;
	char text[16];
	code.progressive = progressiveScan;
	code.wide = optionSettings[0xb3];
	code.stereo = *(u32 *)(optionSettings + 8);
	code.music = *(u32 *)(optionSettings + 0xc);
	code.effects = *(u32 *)(optionSettings + 0x10);
	code.language = optionSettings[0xbd];
	((u16 *)&code)[2] = *(u16 *)&displayX;
	((u16 *)&code)[3] = *(u16 *)&displayY;
	u8 *bytes = (u8 *)&code;
	for (u32 i = 0; i < 8; ++i) {
		sprintf(text, bootByteFormat, bytes[i]);
		strcpy(output, text);
		output += 2;
	}
}

void __attribute__((section(".boot_apply_options"))) ApplyBootOptionsToSettings(const char *input)
{
	union {
		u8 bytes[8];
		u64 bits;
		GameBootOptions flags;
		u16 half[4];
	} packed;
	const u8 *cursor = (const u8 *)input;
	u8 *out = packed.bytes;
	while (*cursor) {
		s32 hi = -1, lo = -1;
		if (*cursor >= '0' && *cursor <= '9')
			hi = *cursor - '0';
		else if (*cursor >= 'A' && *cursor <= 'F')
			hi = *cursor - 'A' + 10;
		if (cursor[1] >= '0' && cursor[1] <= '9')
			lo = cursor[1] - '0';
		else if (cursor[1] >= 'A' && cursor[1] <= 'F')
			lo = cursor[1] - 'A' + 10;
		cursor += 2;
		*out++ = (hi << 4) + lo;
	}
	s32 progressive = packed.bits >> 1;
	s32 stereo = packed.bits >> 2;
	s32 music = packed.bits >> 3;
	s32 effects = packed.bits >> 14;
	s32 language = packed.bits >> 25;
	progressiveScan = progressive & 1;
	bootSettings.Wide = packed.flags.wideScreen;
	bootSettings.Stereo = stereo & 1;
	bootSettings.MusicVolume = music & 0x7ff;
	bootSettings.EffectsVolume = effects & 0x7ff;
	bootSettings.Language = language & 7;
	displayX = packed.half[2];
	displayY = packed.half[3];
}
#else
void __attribute__((section(".boot_get_options"))) GetBootOptionsFromSettings(char *output)
{
    unsigned int words[2];
    words[0] = (bootSettings.Wide & 1)
             | ((progressiveScan & 1) << 1)
             | ((bootSettings.Stereo & 1) << 2)
             | ((bootSettings.MusicVolume & 0x7FF) << 3)
             | ((bootSettings.EffectsVolume & 0x7FF) << 14)
             | ((bootSettings.Language & 7) << 25);
    // Bits 28..31 were uninitialized stack padding in the original encoder.
    // They are ignored by the decoder; emit zero for a deterministic string.
    words[1] = (displayX & 0xFFFF) | (displayY << 16);
    for (unsigned int i = 0; i < 8; ++i) {
        unsigned int byte = (words[i >> 2] >> ((i & 3) * 8)) & 0xFF;
        unsigned int high = byte >> 4;
        unsigned int low = byte & 15;
        *output++ = high < 10 ? high + '0' : high + 'A' - 10;
        *output++ = low < 10 ? low + '0' : low + 'A' - 10;
    }
    *output = 0;
}

void __attribute__((section(".boot_apply_options"))) ApplyBootOptionsToSettings(const char *input)
{
    unsigned int words[2] = {0, 0};
    unsigned char *bytes = reinterpret_cast<unsigned char *>(words);
    // Valid game input contains exactly eight pairs. Bound malformed input
    // instead of reproducing the original stack overflow/uninitialized reads.
    for (unsigned int i = 0; i < 8 && input[0] && input[1]; ++i, input += 2) {
        unsigned int high = static_cast<unsigned char>(input[0]);
        unsigned int low = static_cast<unsigned char>(input[1]);
        high = high - '0' < 10 ? high - '0' : high - 'A' < 6 ? high - 'A' + 10 : ~0U;
        low = low - '0' < 10 ? low - '0' : low - 'A' < 6 ? low - 'A' + 10 : ~0U;
        bytes[i] = static_cast<unsigned char>((high << 4) + low);
    }
    unsigned int flags = words[0];
    progressiveScan = (flags >> 1) & 1;
    bootSettings.Wide = flags & 1;
    bootSettings.Language = (flags >> 25) & 7;
    bootSettings.Stereo = (flags >> 2) & 1;
    bootSettings.MusicVolume = (flags >> 3) & 0x7FF;
    bootSettings.EffectsVolume = (flags >> 14) & 0x7FF;
    displayX = words[1] & 0xFFFF;
    displayY = words[1] >> 16;
}
#endif
}
