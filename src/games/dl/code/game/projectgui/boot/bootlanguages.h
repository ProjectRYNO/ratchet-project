#ifndef BOOTLANGUAGES_H
#define BOOTLANGUAGES_H

typedef void (*bootLanguageCommand_t)(void *);

// MenuButton_s in dltypes.txt, 32-bit EE layout.
typedef struct bootLanguageButton {
	/* 0x00 */ bool bEnabled;
	/* 0x04 */ char *zText;
	/* 0x08 */ bootLanguageCommand_t fcCommand;
} bootLanguageButton_t;

#endif
