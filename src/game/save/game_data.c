/* save/game_data: 0x00198ee0 to 0x0019a7c0. The grouping is well supported. */

#include "ps2-helpers/ee-integer-v1.h"
#include "game/save/game_data.h"
#include "game/combat/difficulty_scale.h"
#include "game/effect/screen_fade_draw.h"
#include "game/graphics/gs_display.h"
#include "game/graphics/screen_tile_layer.h"
#include "game/input/pad_config.h"
#include "game/input/pad_manager.h"
#include "game/inventory/inventory.h"
#include "game/main/frame_time.h"
#include "game/main/result_statistics.h"
#include "game/main/system_config.h"
#include "game/sound/sd_sound_control.h"

typedef struct Info {
    short f0;
    char f2;
    char f3;
    char f4;
    char f5;
    char f6;
    char f7;
} Info;

extern int memcpy(int, void *, int);
extern void result_set_play_data(void *);
extern void game_data_set_action_level(char x);
extern void game_data_set_riddle_level(char x);
extern unsigned char game_data_get_ending(void);
extern unsigned char game_data_get_clear_count(void);
extern void game_data_set_memo_index(char x);
extern unsigned char game_data_is_extra_new_game(void);
extern void option_set_button_config(int arg0);
extern unsigned char option_get_button_config(void);
extern void option_set_brightness(int arg0);
extern unsigned char option_get_brightness(void);
extern signed char option_get_screen_x(void);
extern signed char option_get_screen_y(void);
extern void option_set_language(char x);
extern void option_set_subtitles(char x);
extern void option_set_vibration(int mode);
extern unsigned char option_get_vibration(void);
extern void option_set_sound_mode(int arg0);
extern unsigned char option_get_sound_mode(void);
extern void option_set_bgm_volume(int arg0);
extern unsigned char option_get_bgm_volume(void);
extern void option_set_se_volume(int arg0);
extern unsigned char option_get_se_volume(void);
extern void option_set_blood_color(char x);
extern void option_set_blood_volume(char x);
extern void option_set_walk_run_control(char x);
extern void option_set_control_type(char x);
extern void option_set_map_zoom(char x);
extern void option_set_noise_effect(int arg0);
extern unsigned char option_get_noise_effect(void);
extern void option_set_beginner_mode(signed char a0);
extern int game_data_is_beginner_mode(void);
extern unsigned char option_get_display_mode(void);
extern void memory_clear(void *, int);
extern void system_config_set_all(Info *);
extern unsigned int event_flags_832;
extern unsigned char game_data_god_was_killed_by_melee;
extern unsigned char play_record_action_level;
extern unsigned char play_record_found_save_flags[];
extern unsigned char play_record_extra_weapon_flags;
extern char play_record_extra_weapon_flags_alt;
extern unsigned char play_record_extra_weapon_was_used;
extern char play_record_extra_weapon_was_used_alt;
extern unsigned short play_record_save_count;
extern short play_record_save_count_alt;
extern unsigned short play_record_continue_count;
extern short play_record_continue_count_alt;
extern short play_record_item_count;
extern short play_record_item_count;
extern short play_record_shooting_kill_count_alt;
extern short play_record_fighting_kill_count_alt;
extern unsigned short play_record_special_attack_kill_count;
extern short play_record_special_attack_kill_count_alt;
extern int play_record_score;
extern int play_record_score;
extern int play_record_play_seconds;
extern int play_record_walk_distance;
extern int play_record_run_distance;
extern float play_record_total_damage;
extern int play_record_total_damage_alt;
extern int play_record_boss_fight_seconds_alt;
extern int play_record_apb_fight_seconds;
extern int play_record_hpb_fight_seconds;
extern int play_record_bhr_fight_seconds;
extern int play_record_shb_fight_seconds;
extern unsigned char option_bullet_adjust;
extern unsigned char option_life_display;
extern int D_01d88020;
extern int D_01d88024;
extern int D_01d88028;
extern int D_01d8802c;
extern int D_01d88030;
extern int D_01d88034;
extern int D_01d88038;
extern int D_01d8803c;
extern int D_01d88040;
extern int D_01d88044;
extern int D_01d88048;
extern int D_01d8804c;
extern int play_record_costume_unlocks;
extern unsigned short play_record_extra_flags_alt;
extern unsigned short play_record_total_kill_count;
extern unsigned short play_record_total_kill_count;
extern unsigned char play_record_ending;
extern unsigned char system_record_riddle_levels_cleared[];
extern unsigned char system_record_endings_seen[];
extern unsigned char system_record_clear_count;
extern signed char option_brightness;
extern signed char option_screen_x;
extern signed char option_screen_y;
extern unsigned char option_display_mode;
extern int system_record_costume_unlocks_alt;
extern unsigned short system_record_extra_flags_alt;
extern unsigned short system_record_total_kill_count;
extern unsigned short system_record_total_kill_count;
extern const unsigned int system_record_unlock_bits[8];
extern unsigned char system_record_game_over_points;
extern signed char option_button_config;
extern unsigned char option_vibration;
extern signed char option_sound_mode;
extern signed char option_bgm_volume;
extern signed char option_se_volume;
extern signed char option_noise_effect;

/* SH3_RODATA 0x003bf0a0 */
void game_data_init(void) {
    extern char system_record[];
    extern char play_record[];
    Info s;
    memory_clear(system_record, 0x30);
    memory_clear(play_record, 0xc4);
    result_set_play_data(play_record);
    option_set_button_config(1);
    option_set_brightness(3);
    option_set_screen_position(0, 0);
    s.f2 = system_config_get_aspect();
    s.f5 = system_config_get_spdif();
    s.f6 = system_config_get_summer_time();
    s.f7 = system_config_get_time_format();
    s.f0 = system_config_get_time_zone();
    s.f3 = system_config_get_date_format();
    s.f4 = 0;
    system_config_set_all(&s);
    switch (system_config_get_language()) {
    case 0:
        option_set_language(0);
        break;
    case 1:
    default:
        option_set_language(1);
        break;
    case 2:
        option_set_language(2);
        break;
    case 3:
        option_set_language(5);
        break;
    case 4:
        option_set_language(3);
        break;
    case 5:
        option_set_language(4);
        break;
    }
    option_set_subtitles(0);
    option_set_vibration(2);
    option_set_sound_mode(0);
    option_set_bgm_volume(0xf);
    option_set_se_volume(0xf);
    option_set_blood_color(0);
    option_set_blood_volume(1);
    option_set_walk_run_control(0);
    option_set_control_type(0);
    option_set_bullet_adjust(1);
    option_set_map_zoom(1);
    option_set_noise_effect(1);
    game_data_set_fall_enabled(1);
    option_set_life_display(0);
    game_data_set_unarmed_attack(1);
    game_data_set_unread_byte(0);
    game_data_reset_unread_floats();
}

void game_data_reset_session(void)
{
    extern signed char play_record_beginner_mode;
    extern int option_get_button_config(void);
    extern int option_get_brightness(void);
    extern int option_get_screen_x(void);
    extern int option_get_screen_y(void);
    extern int option_get_sound_mode(void);
    extern int option_get_bgm_volume(void);
    extern int option_get_se_volume(void);
    extern int option_get_noise_effect(void);
    extern int option_get_display_mode(void);
    int iVar1;
    int iVar2;
    unsigned uVar3;

    game_data_set_action_level(2);
    game_data_set_riddle_level(1);
    game_data_set_costume(1);
    option_set_bullet_adjust(1);
    play_record_beginner_mode = 0;
    iVar1 = option_get_button_config();
    option_set_button_config(iVar1);
    iVar1 = option_get_brightness();
    option_set_brightness(iVar1);
    iVar1 = option_get_screen_x();
    iVar2 = option_get_screen_y();
    option_set_screen_position(iVar1,iVar2);
    uVar3 = option_get_sound_mode();
    sound_set_mono((unsigned)((uVar3 & 0xff) == 2));
    iVar1 = option_get_bgm_volume();
    option_set_bgm_volume(iVar1);
    iVar1 = option_get_se_volume();
    option_set_se_volume(iVar1);
    iVar1 = option_get_noise_effect();
    option_set_noise_effect(iVar1);
    uVar3 = option_get_display_mode();
    option_set_display_mode(uVar3 & 0xff);
}

void game_data_start_new_game(void) {
    game_data_copy_clear_count();
    game_data_set_memo_index(0);
    play_record_costume_unlocks = system_record_costume_unlocks_alt;
    if (game_data_is_extra_available(10) != 0) {
        play_record_extra_flags_alt = system_record_extra_flags_alt;
        game_data_set_extra_flag(10);
    } else {
        play_record_extra_flags_alt = system_record_extra_flags_alt;
    }
    if (game_data_get_action_level() >= 3) {
        option_set_beginner_mode(0);
    }
    if (game_data_is_beginner_mode() == 0) {
        game_data_clear_beginner_mode_used();
    }
    option_set_life_display(0);
    play_record_extra_weapon_flags_alt = 0;
    play_record_extra_weapon_was_used_alt = 0;
    play_record_save_count_alt = 0;
    play_record_continue_count_alt = 0;
    play_record_item_count = 0;
    play_record_shooting_kill_count_alt = 0;
    play_record_fighting_kill_count_alt = 0;
    play_record_special_attack_kill_count_alt = 0;
    play_record_score = 0;
    play_record_play_seconds = 0;
    play_record_walk_distance = 0;
    play_record_run_distance = 0;
    play_record_total_damage_alt = 0;
    play_record_boss_fight_seconds_alt = 0;
    play_record_apb_fight_seconds = 0;
    play_record_hpb_fight_seconds = 0;
    play_record_bhr_fight_seconds = 0;
    play_record_shb_fight_seconds = 0;
    play_record_total_kill_count = system_record_total_kill_count;
}

void game_data_record_clear(void)
{
    extern int game_data_is_extra_new_game(void);
    extern int game_data_get_ending(void);
    extern unsigned short play_record_fighting_kill_count;
    extern unsigned short play_record_shooting_kill_count;
    extern unsigned short system_record_extra_flags[];
    int i;
    unsigned short *flags;
    game_data_clear_new_unlocks();
    game_data_set_action_level_cleared(game_data_get_action_level());
    game_data_set_riddle_level_cleared(game_data_get_riddle_level());
    game_data_add_clear();
    game_data_copy_clear_count();
    result_save_rank();
    game_data_add_new_unlock(1);
    game_data_add_new_unlock(6);
    game_data_add_new_unlock(8);
    if (game_data_is_extra_new_game()) game_data_add_new_unlock(7);
    if (game_data_get_last_rank() == 100) game_data_add_new_unlock(10);
    if (game_data_is_riddle_level_cleared(0) && game_data_is_riddle_level_cleared(1) && game_data_is_riddle_level_cleared(2)) game_data_add_new_unlock(9);
    if (game_data_is_action_level_cleared(13)) game_data_add_new_unlock(11);
    if (game_data_get_ending() == 1 && game_data_get_kill_count(0) < 11) game_data_add_new_unlock(12);
    flags = system_record_extra_flags;
    if (play_record_fighting_kill_count >= play_record_shooting_kill_count) {
        if ((flags[0] >> 1) & 1) {
            flags[0] |= 4;
            game_data_add_new_unlock(3);
        } else {
            flags[0] |= 2;
            game_data_add_new_unlock(2);
        }
    } else {
        if ((flags[0] >> 2) & 1) {
            flags[0] |= 2;
            game_data_add_new_unlock(2);
        } else {
            flags[0] |= 4;
            game_data_add_new_unlock(3);
        }
    }
    if (game_data_god_was_killed_by_melee) {
        flags[0] |= 32;
        game_data_add_new_unlock(4);
    }
    flags[0] |= 8;
    game_data_add_total_kills(game_data_get_kill_count(0));
    if (game_data_has_reached_kill_goal()) {
        game_data_add_new_unlock(5);
        flags[0] |= 16;
    }
    if (game_data_get_action_level() >= 3) {
        game_data_add_new_unlock(13);
        flags[0] |= 4096;
    }
    if (game_data_is_extra_available(6)) flags[0] |= 128;
    for (i = 3; i <= 12; ++i)
        if (game_data_get_action_level() >= i) game_data_add_new_unlock(i + 11);
}

void game_data_copy_to_save(char *arg0)
{
    extern unsigned char play_record[];
    memcpy((int)arg0, play_record, 0xc4);
}

void game_data_restore_from_save(char *arg0)
{
    extern unsigned short system_record_extra_flags;
    extern unsigned short play_record_extra_flags;
    extern unsigned char play_record[];
    memcpy((int)play_record,(void *)arg0,0xc4);
    option_set_bullet_adjust(option_bullet_adjust);
    option_set_life_display(option_life_display);
    if (((system_record_extra_flags >> 11) & 1) != 0) {
        unsigned flags=play_record_extra_flags;
        play_record_extra_flags = (unsigned short)(flags | 0x800u);
    }
}

void system_data_copy_to_save(char *arg0)
{
    extern unsigned char system_record[];
    memcpy((int)arg0, system_record, 0x30);
}

void system_data_restore_from_save(char *arg0)
{
    extern unsigned char system_record[];
    extern int option_get_button_config(void);
    extern int option_get_brightness(void);
    extern int option_get_screen_x(void);
    extern int option_get_screen_y(void);
    extern int option_get_vibration(void);
    extern int option_get_sound_mode(void);
    extern int option_get_bgm_volume(void);
    extern int option_get_se_volume(void);
    extern int option_get_noise_effect(void);
    extern int option_get_display_mode(void);
    unsigned char uVar1;
    int uVar2;
    int uVar3;

    memcpy((int)system_record,(void *)arg0,0x30);
    uVar2 = option_get_button_config();
    option_set_button_config(uVar2);
    uVar2 = option_get_brightness();
    option_set_brightness(uVar2);
    uVar2 = option_get_screen_x();
    uVar3 = option_get_screen_y();
    option_set_screen_position(uVar2,uVar3);
    uVar2 = option_get_vibration();
    option_set_vibration(uVar2);
    uVar2 = option_get_sound_mode();
    option_set_sound_mode(uVar2);
    uVar2 = option_get_bgm_volume();
    option_set_bgm_volume(uVar2);
    uVar2 = option_get_se_volume();
    option_set_se_volume(uVar2);
    uVar2 = option_get_noise_effect();
    option_set_noise_effect(uVar2);
    uVar1 = option_get_display_mode();
    option_set_display_mode(uVar1);
}

void game_data_set_action_level_cleared(unsigned char i) {
    extern unsigned short system_record[]; system_record[i >> 5] |= (unsigned short)(1 << (i & 31)); }

 int game_data_is_action_level_cleared(unsigned char x) {
    extern unsigned short system_record[]; return (system_record[x>>5] >> (x&31)) & 1; }

/* Signature and global addresses provisional. */ void game_data_set_action_level(char x) { *(char *)0x1d87fd6 = x; }

/* Signature and global addresses provisional. */ unsigned char game_data_get_action_level(void) { return *(unsigned char *)0x1d87fd6; }

unsigned int game_data_get_extreme_level(void)
{
    int value = play_record_action_level - 3;
    int zero;
    zero = sh3_int_max(value, zero = 0);
    return (unsigned int)zero & 0xffu;
}

void game_data_set_riddle_level_cleared(unsigned char x) {
    int i = x;
    system_record_riddle_levels_cleared[i >> 5] |= (1 << (i & 31)) & 0xff;
}

 int game_data_is_riddle_level_cleared(unsigned char x) { return (system_record_riddle_levels_cleared[x>>5] >> (x&31)) & 1; }

/* Signature and global addresses provisional. */ void game_data_set_riddle_level(char x) { *(char *)0x1d87fd7 = x; }

/* Signature and global addresses provisional. */ unsigned char game_data_get_riddle_level(void) { return *(unsigned char *)0x1d87fd7; }

/* Record the current id and set its bit in the seen-id bitmap. */
void game_data_set_ending(unsigned char id)
{
    unsigned char bit;

    play_record_ending = id;
    bit = 1 << (id & 31);
    system_record_endings_seen[id >> 5] |= bit;
}

/* Signature and global addresses provisional. */ unsigned char game_data_get_ending(void) { return *(unsigned char *)0x1d88058; }

void game_data_add_clear(void)
{
    if (system_record_clear_count < 100) {
        system_record_clear_count = system_record_clear_count + 1;
    }
}

/* Signature and global addresses provisional. */ unsigned char game_data_get_clear_count(void) { return *(unsigned char *)0x1d880a4; }

/* Signature and global addresses provisional. */ unsigned short game_data_get_save_count(void) { return *(unsigned short *)0x1d87fdc; }

void game_data_add_save(void)
{
    int value, limit;
    play_record_save_count = sh3_int_min(value = play_record_save_count + 1, limit = 9999);
}

/* Signature and global addresses provisional. */ unsigned short game_data_get_continue_count(void) { return *(unsigned short *)0x1d87fde; }

void game_data_add_continue(void)
{
    int value, limit;
    play_record_continue_count = sh3_int_min(value = play_record_continue_count + 1, limit = 9999);
}

void game_data_add_time(int arg0)
{
    extern unsigned char play_record_boss_fight_seconds[];
    float result1;
    float value2;

    result1 = frame_get_seconds();
    value2 = *(float *)((play_record_boss_fight_seconds + ((unsigned)arg0 * 4)));
    *(float *)((play_record_boss_fight_seconds + ((unsigned)arg0 * 4))) = (value2 + result1);
}

/* Signature and global addresses provisional. */ float game_data_get_play_time(void) { return *(float *)0x1d87fec; }

float game_data_get_time(int i) {
    extern float play_record_boss_fight_seconds[]; return play_record_boss_fight_seconds[i]; }

void game_data_reset_items_and_score(void)
{
    play_record_item_count = 0;
    play_record_score = 0;
}

/* Signature and global addresses provisional. */ unsigned short game_data_get_item_count(void) { return *(unsigned short *)0x1d87fe0; }

unsigned short game_data_get_extra_weapon_count(void)
{
    unsigned int flags = play_record_extra_weapon_flags;
    unsigned short total = 0;
    if (flags & 1) ++total;
    if (flags & 2) ++total;
    if (flags & 4) ++total;
    if (flags & 8) ++total;
    if (flags & 16) ++total;
    return total;
}

/* Signature and global addresses provisional. */ float game_data_get_total_damage(void) { return *(float *)0x1d87ff8; }

void game_data_copy_clear_count(void)
{
    extern signed char play_record;
    extern int game_data_get_clear_count(void);
    int result0;

    result0 = game_data_get_clear_count();
    play_record = result0;
}

/* Signature and global addresses provisional. */ unsigned char game_data_get_clear_number(void) { return *(unsigned char *)0x1d87fd0; }

void game_data_set_extra_weapon_used(void) { play_record_extra_weapon_was_used = 1; }

/* Signature and global addresses provisional. */ unsigned char game_data_is_extra_weapon_used(void) { return *(unsigned char *)0x1d87fda; }

/* Signature and global addresses provisional. */ void game_data_set_section(char x) { *(char *)0x1d87fd1 = x; }

/* Signature and global addresses provisional. */ unsigned char game_data_get_section(void) { return *(unsigned char *)0x1d87fd1; }

/* Signature and global addresses provisional. */ void game_data_set_costume(char x) { *(char *)0x1d87fd2 = x; }

/* Signature and global addresses provisional. */ unsigned char game_data_get_costume(void) { return *(unsigned char *)0x1d87fd2; }

 void game_data_unlock_costume(int n) {
    extern unsigned int system_record_costume_unlocks[]; system_record_costume_unlocks[n>>5] |= 1u << (n&31); }

unsigned game_data_has_costume(unsigned arg0)
{
    extern unsigned char system_record_costume_unlocks[];
    return *(unsigned *)(((int)arg0 >> 5) * 4 + (int)system_record_costume_unlocks) >> (arg0 & 0x1f) & 1;
}

/* Signature and global addresses provisional. */ void game_data_set_memo_index(char x) { *(char *)0x1d87fd3 = x; }

/* Signature and global addresses provisional. */ unsigned char game_data_get_memo_index(void) { return *(unsigned char *)0x1d87fd3; }

/* Signature and global addresses provisional. */ void game_data_set_seen_memo_count(char x) { *(char *)0x1d87fd4 = x; }

/* Signature and global addresses provisional. */ unsigned char game_data_get_seen_memo_count(void) { return *(unsigned char *)0x1d87fd4; }

/* Signature and global addresses provisional. */ void game_data_set_extra_new_game(char x) { *(char *)0x1d87fd5 = x; }

/* Signature and global addresses provisional. */ unsigned char game_data_is_extra_new_game(void) { return *(unsigned char *)0x1d87fd5; }

void game_data_set_extra_flag(int a0) {
    extern unsigned short system_record_extra_flags[];
    extern unsigned short play_record_extra_flags[];
    if (a0 == 0xb) {
        system_record_extra_flags[a0 >> 5] |= (unsigned short)(1 << (a0 & 0x1f));
    }
    play_record_extra_flags[a0 >> 5] |= (unsigned short)(1 << (a0 & 0x1f));
}

void game_data_clear_extra_flag(int i) {
    extern unsigned short play_record_extra_flags[]; play_record_extra_flags[i >> 5] &= (unsigned short)~(1 << (i & 31)); }

/* SH3_RODATA 0x003bf0c0 */
int game_data_is_extra_available(int a0) {
    extern unsigned short play_record_extra_flags[];
    extern unsigned short system_record_extra_flags[];
    extern int game_data_is_extra_new_game(void);
    switch (a0) {
    case 6:
        return (play_record_extra_flags[a0 >> 5] >> (a0 & 0x1f)) & 1;
    case 0xb:
        return (system_record_extra_flags[a0 >> 5] >> (a0 & 0x1f)) & 1;
    }
    if (game_data_is_extra_new_game() == 0) {
        return 0;
    }
    switch (a0) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 10:
    case 12:
        return (play_record_extra_flags[a0 >> 5] >> (a0 & 0x1f)) & 1;
    case 7:
        return (play_record_extra_flags[0] >> 6) & 1;
    case 8:
        a0 = (int)play_record_total_damage;
        a0 += (unsigned short)game_data_get_kill_count(0) * 10;
        if ((event_flags_832 >> 3) & 1) {
            a0 += 1000;
        }
        if (a0 < 4000)
            goto no;
        return 1;
    case 9:
        if ((unsigned short)game_data_get_kill_count(3) <= 30)
            goto no;
        if (inventory_get_weapon())
            goto no;
        return 1;
    default:
        break;
    }
no:
    return 0;
}

/* Signature and global addresses provisional. */ void game_data_set_last_rank(char x) { *(char *)0x1d880a5 = x; }

/* Signature and global addresses provisional. */ unsigned char game_data_get_last_rank(void) { return *(unsigned char *)0x1d880a5; }

unsigned short game_data_get_kill_count(int type)
{
    extern short play_record_shooting_kill_count;
    extern short play_record_fighting_kill_count;
    switch (type) {
    case 0: return play_record_shooting_kill_count + play_record_fighting_kill_count;
    case 1: return play_record_shooting_kill_count;
    case 2: return play_record_fighting_kill_count;
    case 3: return play_record_special_attack_kill_count;
    default: return 0;
    }
}

void game_data_add_total_kills(int delta)
{
    int value;
    value = sh3_int_min(333, value = play_record_total_kill_count + delta);
    system_record_total_kill_count = sh3_int_max(value, delta = system_record_total_kill_count);
}

unsigned char game_data_has_reached_kill_goal(void) { return system_record_total_kill_count >= 333; }

/* Signature and global addresses provisional. */ void game_data_clear_new_unlocks(void) { *(int *)0x1d87fc8 = 0; }

void game_data_add_new_unlock(unsigned char id)
{
    extern int game_data_new_unlock_bits[8];
    int word = id >> 5;
    int bit = id & 31;
    if (!((system_record_unlock_bits[word] >> bit) & 1))
        game_data_new_unlock_bits[word] |= 1u << bit;
}

/* SH3_RODATA 0x003bf100 */
short game_data_take_next_unlock(short *out)
{
    extern unsigned game_data_new_unlock_bits[];
    extern struct { unsigned state[6], bits[1]; } system_record;
    int i;
    out[3] = out[2] = out[1] = out[0] = -1;
    for (i = 0; i < 24; ++i) {
        if ((game_data_new_unlock_bits[i >> 5] >> (i & 31)) & 1) {
            system_record.bits[i >> 5] |= 1u << (i & 31);
            game_data_new_unlock_bits[i >> 5] &= ~(1u << (i & 31));
            switch (i) {
            case 1: out[0] = 60; out[1] = 61; out[2] = 62; return 1;
            case 6: out[0] = 63; out[1] = 64; return 1;
            case 2: out[0] = 66; return 1;
            case 3: out[0] = 67; return 1;
            case 4: out[0] = 68; return 1;
            case 5: out[0] = 69; out[1] = 70; return 1;
            case 7: out[0] = 65; out[1] = 83; return 1;
            case 8: out[0] = 65; out[1] = 84; return 1;
            case 9: out[0] = 65; out[1] = 88; return 1;
            case 10: out[0] = 65; out[1] = 86; return 1;
            case 11: out[0] = 65; out[1] = 85; return 1;
            case 12: out[0] = 65; out[1] = 87; return 1;
            case 13: out[0] = 71; out[1] = 72; return 1;
            case 14: out[0] = 73; return 1;
            case 15: out[0] = 74; return 1;
            case 16: out[0] = 75; return 1;
            case 17: out[0] = 76; return 1;
            case 18: out[0] = 77; return 1;
            case 19: out[0] = 78; return 1;
            case 20: out[0] = 79; return 1;
            case 21: out[0] = 80; return 1;
            case 22: out[0] = 81; return 1;
            case 23: out[0] = 82; return 1;
            case 0: default: break;
            }
        }
    }
    return 0;
}

/* Signature and global addresses provisional. */ int game_data_get_score(void) { return *(int *)0x1d87fe8; }

void option_set_button_config(int arg0)
{
    option_button_config = arg0;
    pad_config_set_layout((arg0 & 0xff));
}

/* Signature and global addresses provisional. */ unsigned char option_get_button_config(void) { return *(unsigned char *)0x1d880bd; }

void option_set_brightness(int arg0)
{
    option_brightness = arg0;
    screen_set_brightness((arg0 & 0xff));
}

/* Signature and global addresses provisional. */ unsigned char option_get_brightness(void) { return *(unsigned char *)0x1d880a6; }

void option_set_screen_position(int arg0,int arg1)
{
    option_screen_x = (signed char)arg0;
    option_screen_y = (signed char)arg1;
    gs_display_set_screen_position((int)(signed char)arg0, (int)(signed char)arg1);
}

/* Signature and global addresses provisional. */ signed char option_get_screen_x(void) { return *(signed char *)0x1d880a7; }

/* Signature and global addresses provisional. */ signed char option_get_screen_y(void) { return *(signed char *)0x1d880a8; }

/* Signature and global addresses provisional. */ void option_set_language(char x) { *(char *)0x1d880a9 = x; }

/* Signature and global addresses provisional. */ unsigned char option_get_language(void) { return *(unsigned char *)0x1d880a9; }

/* Signature and global addresses provisional. */ void option_set_subtitles(char x) { *(char *)0x1d880aa = x; }

/* Signature and global addresses provisional. */ unsigned char option_get_subtitles(void) { return *(unsigned char *)0x1d880aa; }

void option_set_vibration(int mode)
{
    float secondary;
    float primary;

    option_vibration = (unsigned char)mode;
    switch ((unsigned char)mode) {
    default:
        secondary = 0.0f;
        primary = secondary;
        break;
    case 1:
        secondary = 0.4f;
        primary = 1.0f;
        break;
    case 2:
        secondary = 0.7f;
        primary = 1.0f;
        break;
    case 3:
        secondary = 1.0f;
        primary = secondary;
        break;
    }
    pad_set_vibration_scale(0, 0, primary);
    pad_set_vibration_scale(0, 1, secondary);
}

/* Signature and global addresses provisional. */ unsigned char option_get_vibration(void) { return *(unsigned char *)0x1d880be; }

void option_set_sound_mode(int arg0)
{
    option_sound_mode = arg0;
    sound_set_mono(((unsigned)((arg0 & 0xff) ^ 2) < 1));
}

/* Signature and global addresses provisional. */ unsigned char option_get_sound_mode(void) { return *(unsigned char *)0x1d880bf; }

void option_set_bgm_volume(int arg0)
{
    option_bgm_volume = (unsigned char)arg0;
    sound_set_bgm_volume((float)(arg0 & 0xff) / 15.0f);
}

/* Signature and global addresses provisional. */ unsigned char option_get_bgm_volume(void) { return *(unsigned char *)0x1d880c0; }

void option_set_se_volume(int arg0)
{
    option_se_volume = (unsigned char)arg0;
    sound_set_se_volume((float)(arg0 & 0xff) / 15.0f);
}

/* Signature and global addresses provisional. */ unsigned char option_get_se_volume(void) { return *(unsigned char *)0x1d880c1; }

/* Signature and global addresses provisional. */ void option_set_blood_color(char x) { *(char *)0x1d880c2 = x; }

/* Signature and global addresses provisional. */ unsigned char option_get_blood_color(void) { return *(unsigned char *)0x1d880c2; }

/* Signature and global addresses provisional. */ void option_set_blood_volume(char x) { *(char *)0x1d880c3 = x; }

/* Signature and global addresses provisional. */ unsigned char option_get_blood_volume(void) { return *(unsigned char *)0x1d880c3; }

/* Signature and global addresses provisional. */ void option_set_walk_run_control(char x) { *(char *)0x1d880c4 = x; }

/* Signature and global addresses provisional. */ unsigned char option_get_walk_run_control(void) { return *(unsigned char *)0x1d880c4; }

/* Signature and global addresses provisional. */ void option_set_control_type(char x) { *(char *)0x1d880c5 = x; }

/* Signature and global addresses provisional. */ unsigned char option_get_control_type(void) { return *(unsigned char *)0x1d880c5; }

/* Signature and global addresses provisional. */ void option_set_bullet_adjust(unsigned char x) { *(unsigned char *)0x1d88019 = x; }

/* Signature and global addresses provisional. */ unsigned char option_get_bullet_adjust(void) { return *(unsigned char *)0x1d88019; }

/* Signature and global addresses provisional. */ void option_set_map_zoom(char x) { *(char *)0x1d880c6 = x; }

/* Signature and global addresses provisional. */ unsigned char option_get_map_zoom(void) { return *(unsigned char *)0x1d880c6; }

void option_set_noise_effect(int arg0)
{
    option_noise_effect = arg0;
    screen_tile_set_grain_option((arg0 & 0xff));
}

/* Signature and global addresses provisional. */ unsigned char option_get_noise_effect(void) { return *(unsigned char *)0x1d880c7; }

/* Signature and global addresses provisional. */ void game_data_set_fall_enabled(char x) { *(char *)0x1d8801d = x; }

/* Signature and global addresses provisional. */ unsigned char game_data_is_fall_enabled(void) { return *(unsigned char *)0x1d8801d; }

/* Signature and global addresses provisional. */ void game_data_set_unarmed_attack(char x) { *(char *)0x1d8801e = x; }

/* Signature and global addresses provisional. */ unsigned char game_data_get_unarmed_attack(void) { return *(unsigned char *)0x1d8801e; }

/* Signature and global addresses provisional. */ void game_data_set_unread_byte(char x) { *(char *)0x1d8801f = x; }

void game_data_reset_unread_floats(void)
{
    D_01d88020 = 0x3f800000;
    D_01d88024 = 0x3f800000;
    D_01d88028 = 0x3f800000;
    D_01d8802c = 0x3f800000;
    D_01d88030 = 0x3f800000;
    D_01d88034 = 0x3f800000;
    D_01d88038 = 0x3f800000;
    D_01d8803c = 0x3f800000;
    D_01d88040 = 0x3f800000;
    D_01d88044 = 0x3f800000;
    D_01d88048 = 0x3f800000;
    D_01d8804c = 0x3f800000;
}

void game_data_set_found_save_flag(unsigned char a0) {
    extern unsigned short system_record_extra_flags;
    extern unsigned short play_record_extra_flags;
    play_record_found_save_flags[a0 >> 5] |= (unsigned char)(1 << (a0 & 0x1f));
    if (a0 == 0) {
        system_record_extra_flags |= 0x40;
        play_record_extra_flags |= 0x40;
    }
}

/* Signature and global addresses provisional. */ void option_set_life_display(unsigned char x) { *(unsigned char *)0x1d8801c = x; }

/* Signature and global addresses provisional. */ unsigned char option_get_life_display(void) { return *(unsigned char *)0x1d8801c; }

/* Signature and global addresses provisional. */ void game_data_set_god_killed_by_melee(char x) { *(char *)0x1d87fcc = x; }

void game_data_add_game_over_points(void)
{
    int uVar1;

    uVar1 = game_data_get_action_level();
    if ((uVar1 & 0xff) < 2) {
        system_record_game_over_points += 4;
    }
    uVar1 = game_data_get_action_level();
    if ((uVar1 & 0xff) == 2) {
        ++system_record_game_over_points;
    }
}

/* Signature and global addresses provisional. */ unsigned char game_data_get_game_over_points(void) { return *(unsigned char *)0x1d880bc; }

void option_set_beginner_mode(signed char a0) {
    extern signed char play_record_beginner_mode;
    extern signed char play_record_beginner_mode_was_used;
    play_record_beginner_mode = a0;
    if (a0) {
        play_record_beginner_mode_was_used = 1;
    }
    if (a0) {
        difficulty_set_beginner_damage_rates();
    } else {
        difficulty_set_standard_damage_rates();
    }
}

int game_data_is_beginner_mode(void) {
    extern unsigned char play_record_beginner_mode; if (2 < (unsigned char)game_data_get_action_level()) return 0; return play_record_beginner_mode; }

int game_data_is_beginner_mode_used(void) {
    extern unsigned char play_record_beginner_mode_was_used;
    if (game_data_get_action_level() > 2) {
        return 0;
    }
    return play_record_beginner_mode_was_used;
}

/* Signature and global addresses provisional. */ void game_data_clear_beginner_mode_used(void) { *(char *)0x1d8805a = 0; }

void option_set_display_mode(int x) { option_display_mode=x; if (x) screen_output_set_point_filter(); else screen_output_clear_point_filter(); }

/* Signature and global addresses provisional. */ unsigned char option_get_display_mode(void) { return *(unsigned char *)0x1d880ab; }
