#ifndef SH3_GAME_EFFECT_ROOM_DUST_PARTICLES_H
#define SH3_GAME_EFFECT_ROOM_DUST_PARTICLES_H

#include "vector.h"

/* Functions of game/effect/room_dust_particles.c. */
void room_insect_request(const Vector *pos, int value);
void room_insect_place_dead(void);
void room_insect_place_flying(void);
int room_insect_begin(void);
int room_insect_end(void);
int room_insect_step(unsigned int obj, unsigned int context);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   room_insect_init,
   room_insect_init_flying,
   room_insect_init_dead,
   room_insect_move,
   room_insect_draw_sprites,
   room_insect_draw_facing,
   room_insect_draw_flat. */

#endif
