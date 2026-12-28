#ifndef SH3_GAME_SOUND_STAGE_SOUND_CONTROL_H
#define SH3_GAME_SOUND_STAGE_SOUND_CONTROL_H

/* Functions of game/sound/stage_sound_control.c. */
void stage_sound_update(void);
void stage_sound_init(void);
void stage_sound_reset(void);
int stage_sound_load_stage_se(void);
int stage_sound_load_enemy_se(void);
int stage_sound_apply_reverb(void);
void stage_sound_stop_before_connect(void);
void stage_sound_fade_marked_streams(void);
void stage_sound_start_area_music(void);
int sound_is_disc_mode(void);
void sound_set_disc_mode(void);
int sound_is_adxi_only(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   stage_sound_get_enemy_se_set. */

#endif
