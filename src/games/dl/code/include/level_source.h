#ifndef LEVEL_SOURCE_H
#define LEVEL_SOURCE_H

/*
 * Level sources (code/game/levels/<image>/<piece>.cpp, DOCS/levels/README.md "Level sources").
 *
 * SAME_AS_BOOT(name, boot_name) marks a function of the level image whose code is the boot
 * function boot_name, byte for byte with addresses masked. It emits nothing: tools/level_link.py
 * links boot's compiled function when it is byte-exact at the image address, and otherwise the
 * image's own split assembly. Decompile such a function in boot's source, not here.
 * tools/level_sources.py writes and updates these lines; make level-split warns when one is wrong.
 */
#define SAME_AS_BOOT(NAME, BOOT_NAME)

#endif /* LEVEL_SOURCE_H */
