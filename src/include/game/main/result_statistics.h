#ifndef SH3_GAME_MAIN_RESULT_STATISTICS_H
#define SH3_GAME_MAIN_RESULT_STATISTICS_H

/* Functions of game/main/result_statistics.c. */
void game_data_add_play_time(void);
void result_add_move_distance(int mode);
void game_data_count_enemy_kill(unsigned short a0, unsigned short a1);
void result_record_item(int a0, int unused2);
void result_add_damage(float x);
int result_rate_saves(void);
int result_rate_clear_number(void);
int result_rate_action_level(void);
int result_rate_riddle_level(void);
int result_rate_items(void);
int result_rate_extra_weapons(void);
int result_rate_shooting_kills(void);
int result_rate_fighting_kills(void);
int result_rate_play_time(void);
int result_rate_time_smb(void);
int result_rate_time_apb(void);
int result_rate_time_hpb(void);
int result_rate_time_bhr(void);
int result_rate_time_shb(void);
int result_rate_damage(void);
int result_rate_extra_weapon_penalty(void);
int result_rate_beginner_penalty(void);
int result_get_rank_score(void);
void result_add_score(unsigned int x);
void result_add_item_score(unsigned kind);
void result_add_hit_score(unsigned short a0, unsigned char a1);
void result_save_rank(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   result_set_play_data,
   result_add_kill_score. */

#endif
