#ifndef SH3_GAME_EFFECT_MUZZLE_FLASH_H
#define SH3_GAME_EFFECT_MUZZLE_FLASH_H

#include "vector.h"

/* Functions of game/effect/muzzle_flash.c. */
void muzzle_flash_draw(char *address, void *unused2);
void muzzle_flash_request(Vec4 *a0, Vec4 *a1, int a2);
int muzzle_flash_begin(void);
int muzzle_flash_end(void);
int muzzle_flash_step(unsigned int address, void *a1);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   muzzle_flash_init_kind_1,
   muzzle_flash_setup,
   muzzle_flash_init_kind_0,
   muzzle_flash_init_kind_2,
   muzzle_flash_advance_particles. */

#endif
