#ifndef SH3_GAME_EVENT_EVENT_COMMON_H
#define SH3_GAME_EVENT_EVENT_COMMON_H

/* Functions of game/event/event_common.c. */
void event_reset_common(void);
int event_wait_seconds(int arg0, float arg1);
void event_reset_background_dim(void);
void event_dim_background(int on);
void event_draw_picture(int arg0, int arg1, float arg2);
void event_draw_main_picture(void);
int event_show_picture_with_message(int data, int message);
int event_is_screen_mode_on(void);
void event_start_screen_mode(void);
void event_end_screen_mode(void);
int event_show_message(int a0);
void event_reset_message(void);
int event_play_faded_cutscene(void *a0, int a1, int a2, int a3);
int event_play_faded_cutscene_lit(void *arg0, int arg1, int arg2);
void event_reset_cutscene(void);
void event_clear_map_part_flags(void);
void event_set_map_part_flag(int n);
void event_clear_map_part_flag(int i);
void event_apply_map_part_flags(void);
void event_show_map_part(unsigned short i);
void event_hide_map_part(unsigned int index);
int event_get_message_choice(void);
void event_start_page_sounds(char *arg0);
void event_reset_page_sounds(void);
void event_clear_page_sounds(void);
void event_update_page_sounds(void);
int event_show_picture_with_sounds(int a0, int a1, void *a2);
void event_reset_voiced_scene(void);
int event_item_get_message(int code);
int event_sound_reset_loops(void);
void event_sound_stop_loop(int first, int second);
void event_sound_mute_loops(void);
void event_sound_restore_loops(void);
void event_reset_movie(void);
void event_start_movie(int arg0, int arg1, char *arg2);
void event_end_movie(void);
int event_get_movie(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   event_play_cutscene,
   event_get_locator_matrices,
   event_get_character_facing,
   event_play_voiced_scene,
   event_sound_update_loop,
   event_sound_start_loop. */

#endif
