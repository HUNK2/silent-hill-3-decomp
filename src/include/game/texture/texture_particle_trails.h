#ifndef SH3_GAME_TEXTURE_TEXTURE_PARTICLE_TRAILS_H
#define SH3_GAME_TEXTURE_TEXTURE_PARTICLE_TRAILS_H

/* Functions of game/texture/texture_particle_trails.c. */
void texture_trail_init(void);
void texture_trail_setup(int count, int maximum, unsigned char mode);
void texture_trail_clear(void);
void texture_trail_add_point(short x, short y, unsigned char type, int channel);
void texture_trail_stop(unsigned arg0, int arg1);
unsigned int texture_trail_get_length(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   texture_trail_get_group,
   texture_trail_get_count,
   texture_trail_get. */

#endif
