#ifndef SH3_GAME_SOUND_AREA_SOUND_H
#define SH3_GAME_SOUND_AREA_SOUND_H

/* Functions of game/sound/area_sound.c. */
void area_sound_stop_seq(int arg0);
void area_sound_raise_state(int value, int flags);
int area_sound_choose_stream_channel(int value);
int area_sound_get_state(void);
void area_sound_update_spu_se(void);
void area_sound_clear_spu_se(void);
int area_sound_get_stage_seq(void);
void area_sound_start_room_stream(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   area_sound_play_stream,
   area_sound_play_spu_se,
   area_sound_stop_stream,
   area_sound_update_regions. */

#endif
