#ifndef FXSPAWN_H
#define FXSPAWN_H

#include "vector.h"

struct Hero;
// Prototype FXSpawningInterface is an empty class: sizeof is 0x01 on the PS2 ABI.
typedef struct fxSpawningInterface {} fxSpawningInterface_t;
extern fxSpawningInterface_t FXSpawn;

s32 Teleport_VehiclePlayer(void *, Hero *, vec4, bool) __asm__("Teleport_VehiclePlayer");

#endif
