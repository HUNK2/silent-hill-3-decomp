#ifndef SH3_GAME_SOUND_RADIO_NOISE_H
#define SH3_GAME_SOUND_RADIO_NOISE_H

/* Functions of game/sound/radio_noise.c. */
void radio_noise_update(void);
void radio_noise_reset(void);
int radio_noise_is_enemy_audible(unsigned char *object0);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   radio_noise_get_angle. */

#endif
