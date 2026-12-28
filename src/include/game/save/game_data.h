#ifndef SH3_GAME_SAVE_GAME_DATA_H
#define SH3_GAME_SAVE_GAME_DATA_H

/* Functions of game/save/game_data.c. */
void game_data_init(void);
void game_data_reset_session(void);
void game_data_start_new_game(void);
void game_data_record_clear(void);
void game_data_restore_from_save(char *arg0);
void game_data_set_action_level_cleared(unsigned char i);
int game_data_is_action_level_cleared(unsigned char x);
unsigned char game_data_get_action_level(void);
void game_data_set_riddle_level_cleared(unsigned char x);
int game_data_is_riddle_level_cleared(unsigned char x);
unsigned char game_data_get_riddle_level(void);
void game_data_set_ending(unsigned char id);
void game_data_add_clear(void);
unsigned short game_data_get_save_count(void);
void game_data_add_save(void);
unsigned short game_data_get_continue_count(void);
void game_data_add_continue(void);
void game_data_add_time(int arg0);
float game_data_get_play_time(void);
float game_data_get_time(int i);
void game_data_reset_items_and_score(void);
unsigned short game_data_get_item_count(void);
unsigned short game_data_get_extra_weapon_count(void);
float game_data_get_total_damage(void);
void game_data_copy_clear_count(void);
unsigned char game_data_get_clear_number(void);
void game_data_set_extra_weapon_used(void);
unsigned char game_data_is_extra_weapon_used(void);
unsigned char game_data_get_section(void);
void game_data_set_costume(char x);
unsigned char game_data_get_costume(void);
void game_data_unlock_costume(int n);
unsigned char game_data_get_memo_index(void);
unsigned char game_data_get_seen_memo_count(void);
void game_data_set_extra_new_game(char x);
void game_data_set_extra_flag(int a0);
void game_data_clear_extra_flag(int i);
int game_data_is_extra_available(int a0);
unsigned char game_data_get_last_rank(void);
unsigned short game_data_get_kill_count(int type);
void game_data_add_total_kills(int delta);
unsigned char game_data_has_reached_kill_goal(void);
void game_data_clear_new_unlocks(void);
void game_data_add_new_unlock(unsigned char id);
short game_data_take_next_unlock(short *out);
void option_set_screen_position(int arg0, int arg1);
unsigned char option_get_language(void);
unsigned char option_get_subtitles(void);
unsigned char option_get_blood_color(void);
unsigned char option_get_blood_volume(void);
unsigned char option_get_walk_run_control(void);
unsigned char option_get_control_type(void);
void option_set_bullet_adjust(unsigned char x);
unsigned char option_get_bullet_adjust(void);
unsigned char option_get_map_zoom(void);
void game_data_set_fall_enabled(char x);
unsigned char game_data_is_fall_enabled(void);
void game_data_set_unarmed_attack(char x);
unsigned char game_data_get_unarmed_attack(void);
void game_data_set_unread_byte(char x);
void game_data_reset_unread_floats(void);
void game_data_set_found_save_flag(unsigned char a0);
void option_set_life_display(unsigned char x);
unsigned char option_get_life_display(void);
void game_data_set_god_killed_by_melee(char x);
void game_data_add_game_over_points(void);
int game_data_is_beginner_mode_used(void);
void game_data_clear_beginner_mode_used(void);
void option_set_display_mode(int x);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   game_data_copy_to_save,
   system_data_copy_to_save,
   system_data_restore_from_save,
   game_data_set_action_level,
   game_data_get_extreme_level,
   game_data_set_riddle_level,
   game_data_get_ending,
   game_data_get_clear_count,
   game_data_set_section,
   game_data_has_costume,
   game_data_set_memo_index,
   game_data_set_seen_memo_count,
   game_data_is_extra_new_game,
   game_data_set_last_rank,
   game_data_get_score,
   option_set_button_config,
   option_get_button_config,
   option_set_brightness,
   option_get_brightness,
   option_get_screen_x,
   option_get_screen_y,
   option_set_language,
   option_set_subtitles,
   option_set_vibration,
   option_get_vibration,
   option_set_sound_mode,
   option_get_sound_mode,
   option_set_bgm_volume,
   option_get_bgm_volume,
   option_set_se_volume,
   option_get_se_volume,
   option_set_blood_color,
   option_set_blood_volume,
   option_set_walk_run_control,
   option_set_control_type,
   option_set_map_zoom,
   option_set_noise_effect,
   option_get_noise_effect,
   game_data_get_game_over_points,
   option_set_beginner_mode,
   game_data_is_beginner_mode,
   option_get_display_mode. */

#endif
