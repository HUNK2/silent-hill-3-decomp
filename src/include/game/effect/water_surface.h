#ifndef SH3_GAME_EFFECT_WATER_SURFACE_H
#define SH3_GAME_EFFECT_WATER_SURFACE_H

/* Functions of game/effect/water_surface.c. */
void water_mist_init(unsigned char *arg0, unsigned char *arg1);
void water_mist_create(void);
int water_mist_begin(void);
int water_mist_end(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   water_mist_init_particles,
   water_mist_move,
   water_mist_draw,
   water_mist_step. */

#endif
