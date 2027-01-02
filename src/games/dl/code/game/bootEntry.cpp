#include "common.h"
#include "boot.h"
#include "game_section.h"

extern "C" {

int strncmp(const char *left, const char *right, unsigned int length);
int strcmp(const char *left, const char *right);
void InitializeLobbyControllerSettingsToDefaults(void);
void startlevel(void);

// Names recovered in Ghidra; these bind to the existing split data symbols.
extern unsigned char gParsedBootOptions;
extern int nwLobbyInitIntoScreen;
int g_SkipBootIntro GAME_GP_DATA = 0;
extern const char bootOptionsPrefix[]; // "BOPT="
extern const char gooeyOption[];       // "gooey"
extern const char multiOption[];       // "multi"
}

// Original: 0x00157C58. SN GCC supplies the initial call to __main.
int __attribute__((section(".boot_main"))) main(int argc, char **argv)
{
	gParsedBootOptions = 0;
	if (argc > 0) {
		do {
			if (strncmp(*argv, bootOptionsPrefix, 5) == 0) {
				ApplyBootOptionsToSettings(*argv + 5);
				++gParsedBootOptions;
			} else if (strcmp(*argv, gooeyOption) == 0) {
				nwLobbyInitIntoScreen = 2;
				++gParsedBootOptions;
			} else if (strcmp(*argv, multiOption) == 0) {
				g_SkipBootIntro = 1;
				++gParsedBootOptions;
			}
			++argv;
		} while (--argc);
	}

	InitializeLobbyControllerSettingsToDefaults();
	BootEntry nextEntry = startlevel;
	for (;;) {
		nextEntry();
		nextEntry = ParseBin();
		FlushCache(0);
		FlushCache(2);
	}
}
