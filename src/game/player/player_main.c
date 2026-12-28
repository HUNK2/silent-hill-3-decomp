/* player/player_main: 0x00198100 to 0x00198a80. The grouping is likely. */

#include "game/player/player_main.h"
#include "game/combat/difficulty_scale.h"
#include "game/effect/special_weapon_effects.h"
#include "game/input/player_input.h"
#include "game/inventory/inventory.h"
#include "game/map/room_lookup.h"
#include "game/player/player_access.h"
#include "game/player/player_action_requests.h"
#include "game/player/player_animation.h"
#include "game/player/player_body_update.h"
#include "game/player/player_mirror.h"
#include "game/player/player_status.h"
#include "game/save/game_data.h"
#include "game/sound/sd_sound_control.h"

typedef struct S1982 S1982;

struct S1982 {
    char pool_index[0x4];
    int flags;
    int update_step;
};
typedef void (*Fn)(S1982 *);
typedef struct { char pad[0x19c]; float health; float max_health; } S198;
/* Initialization fields and flag meanings provisional. */
typedef struct { int words[6]; float scale; int field; float position[4], direction[4]; char other[196]; int a,b; } Object;
typedef struct { char pad0[0x200]; unsigned char upper_play_mode; char pad1[0x8f]; unsigned char body_play_mode; } S1988;

extern void player_update_before_actions(S1982 *);
extern void player_reset_relative_control(Object *);
extern void player_apply_damage(S1982 *);
extern int player_update_action_effects;
extern int player_sound_update;
extern int player_vibration_update;
extern void player_init_actor(S1982 *a0);
extern int player_update_alt;
extern int memory_clear(int, int);
extern void character_build_transform(Object *,float *,float *);
extern void character_set_object_flag_2(S1982 *, int);
extern void character_update_animation(Object *);
extern void character_set_update_callback(S198 *, void *);
extern void character_set_late_callback_1(S198 *, void *);
extern void character_set_late_callback_2(S198 *, void *);
extern void character_set_late_callback_3(S198 *, void *);
extern Fn player_choose_actions_handlers[];
extern Fn player_run_actions_handlers[];
extern unsigned event_flags_0;
extern unsigned event_flags_192;
extern int player_current_input;
extern int player_current_input;
extern int player_tracked_lower_action;
extern int player_run_button_held_seconds;
extern signed char player_camera_heading_index;
extern signed char player_camera_heading_hold_state;
extern int player_quick_turn_direction;
extern int player_walk_speed_scale;
extern int player_armed_speed_scale;
extern int player_run_speed_scale;
extern int player_turn_speed_scale;
extern int player_quick_turn_speed_scale;
extern int player_attack_speed_scale_weapon_1;
extern int player_attack_speed_scale_weapon_2;
extern int player_attack_speed_scale_weapon_8;
extern int player_attack_speed_scale_weapon_4;
extern int player_attack_speed_scale_weapon_5;
extern int player_attack_speed_scale_weapon_6;
extern int player_attack_speed_scale_weapon_7;
extern int player_upper_action;
extern int player_lower_action;
extern int player_previous_upper_action;
extern int player_previous_lower_action;
extern unsigned char player_approach_mode;
extern unsigned char player_previous_approach_mode;
extern long long player_upper_action_mask;
extern long long player_lower_action_mask;
extern long long player_upper_late_action_mask;
extern long long player_lower_late_action_mask;
extern int player_upper_action_flags;
extern int player_lower_action_flags;
extern float flashlight_horizontal_lamp_blend;
extern float flashlight_vertical_lamp_blend;
extern int player_room_number;
extern char player_center_wall_hit[];
extern char player_right_wall_hit[];
extern char player_left_wall_hit[];
extern char player_low_wall_hit[];
extern char player_joint_27_ground_hit[];
extern char player_joint_21_ground_hit[];
extern signed char player_push_cylinder;
extern signed char player_push_cylinder_shape_kind;
extern int player_push_cylinder_priority;
extern int player_push_cylinder_flags;
extern float player_push_cylinder_radius;
extern signed char player_hit_cylinder;
extern signed char player_hit_cylinder_shape_kind;
extern int player_hit_cylinder_priority;
extern int player_hit_cylinder_flags;
extern short player_weapon_10_sound_handle;
extern signed char player_was_hit_while_guarding;
extern char player_joint_27_offset[];
extern char player_joint_21_offset[];
extern int player_seconds_since_room_load;
extern int player_kill_streak_weapon_bonus;
extern int player_battle_target;
extern int player_idle_seconds;
extern int player_struggle_gauge;
extern int player_running_seconds;
extern float player_saved_health;
extern float player_saved_max_health;
extern int player_tiredness;
extern int player_auto_ready_delay_seconds;
extern float player_weapon_beam_extension;
extern int player_invulnerability_seconds;
extern signed char player_is_aiming_at_target;
extern unsigned char player_ledge_state;
extern unsigned char player_weapon_type;
extern unsigned char player_worn_item_flags;
extern signed char player_attack_kind;
extern signed char player_queued_attack_kind;
extern signed char player_attack_target_state;
extern unsigned char player_death_state;
extern unsigned char player_damage_reaction;
extern signed char player_is_damage_immune;
extern signed char player_attack_has_hit;
extern signed char player_beam_weapon_is_readying;
extern unsigned char player_is_held_by_attacker;
extern unsigned char player_special_weapon_mode;

int player_has_just_started_attack(void) {
    switch (player_weapon_type) {
    case 4:
    case 5:
    case 6:
    case 7:
    case 9:
    case 13:
    case 14:
        if (player_upper_action == 0x25 && player_previous_upper_action != 0x25)
            return 1;
        break;
    }
    return 0;
}

int player_weapon_can_cycle_targets(void)
{
    unsigned char value0;

    value0 = player_weapon_type;
    switch (value0) {
    case 0:
    case 3:
    case 16:
    case 17:
    case 18:
    case 10:
        return 0;
    default:
        return 1;
    }
}

void player_update_previous_lower_action(void)
{
    int value0;
    int value1;

    value0 = player_lower_action;
    value1 = player_tracked_lower_action;
    if (value0 != value1) {
        player_previous_lower_action = value1;
        player_tracked_lower_action = value0;
    }
}

void player_init_actor(S1982 *a0) {
    extern int player_start_animation_entry;
    void *s0;
    character_set_object_flag_2(a0, 1);
    player_reset_actions();
    player_is_aiming_at_target = 0;
    player_attack_target_state = -1;
    player_was_hit_while_guarding = 0;
    player_battle_target = 0;
    player_camera_heading_index = 0;
    player_camera_heading_hold_state = 0;
    if (a0->flags & 2) {
        s0 = &player_start_animation_entry;
    }
    player_start_whole_animation(s0, 0);
}

void player_update(S1982 *a0) {
    switch (a0->update_step) {
    case 0:
        player_init_actor(a0);
        player_update_visible_parts();
        a0->update_step++;
        break;
    case 1:
        player_input_update_flick_stick();
        player_cancel_event_by_input();
        player_update_before_actions(a0);
        player_apply_damage(a0);
        player_choose_actions_handlers[option_get_control_type()](a0);
        player_update_previous_lower_action();
        player_update_status();
        player_run_actions_handlers[option_get_control_type()](a0);
        player_update_after_actions(a0);
        player_update_animation();
        player_update_visible_parts();
        break;
    }
}

void player_reset_work(void)
{
    extern unsigned char player_character[];
    memory_clear((int)player_character,0x650);
    player_attack_speed_scale_weapon_7 = 0x3f800000;
    player_attack_speed_scale_weapon_6 = 0x3f800000;
    player_attack_speed_scale_weapon_5 = 0x3f800000;
    player_attack_speed_scale_weapon_4 = 0x3f800000;
    player_attack_speed_scale_weapon_8 = 0x3f800000;
    player_attack_speed_scale_weapon_2 = 0x3f800000;
    player_attack_speed_scale_weapon_1 = 0x3f800000;
    player_quick_turn_speed_scale = 0x3f800000;
    player_turn_speed_scale = 0x3f800000;
    player_run_speed_scale = 0x3f800000;
    player_armed_speed_scale = 0x3f800000;
    player_walk_speed_scale = 0x3f800000;
}

void player_init_new_game(void)
{
    unsigned char bVar1;

    difficulty_init_player_health();
    player_init_rank_bonus();
    difficulty_set_damage_rates();
    player_kill_streak_weapon_bonus = 0x41200000;
    bVar1 = game_data_get_action_level();
    if (bVar1 < 4) {
        player_attack_speed_scale_weapon_7 = 0x3f800000;
        player_attack_speed_scale_weapon_6 = 0x3f800000;
        player_attack_speed_scale_weapon_5 = 0x3f800000;
        player_attack_speed_scale_weapon_4 = 0x3f800000;
        player_attack_speed_scale_weapon_8 = 0x3f800000;
        player_attack_speed_scale_weapon_2 = 0x3f800000;
        player_attack_speed_scale_weapon_1 = 0x3f800000;
        player_quick_turn_speed_scale = 0x3f800000;
        player_turn_speed_scale = 0x3f800000;
        player_run_speed_scale = 0x3f800000;
        player_armed_speed_scale = 0x3f800000;
        player_walk_speed_scale = 0x3f800000;
    }
    player_init_common();
}

void player_init_common(void) {
    player_current_input = (int)player_input_get_current();
    flashlight_horizontal_lamp_blend = 0.5f;
    flashlight_vertical_lamp_blend = 0.5f;
    player_weapon_beam_extension = 1.0f;
    player_hit_cylinder = 1;
    player_push_cylinder = 1;
    player_hit_cylinder_priority = 2;
    player_push_cylinder_priority = 2;
    player_hit_cylinder_flags = 0;
    player_push_cylinder_flags = 0;
    player_hit_cylinder_shape_kind = 3;
    player_push_cylinder_radius = 175.0f;
    player_push_cylinder_shape_kind = 3;
    player_set_animation_table(2);
}

void player_attach_object(S198 *a0) {
    extern S198 *player_character;
    character_set_update_callback(a0, &player_update_alt);
    character_set_late_callback_1(a0, &player_update_action_effects);
    character_set_late_callback_2(a0, &player_sound_update);
    character_set_late_callback_3(a0, &player_vibration_update);
    player_character = a0;
    a0->health = player_saved_health;
    a0->max_health = player_saved_max_health;
}

void player_reset_on_room_load(void)
{
    extern int player_character;
    player_is_damage_immune = 1;
    player_invulnerability_seconds = 0x40000000;
    if (player_death_state == '\0') {
        player_tiredness = 0;
    }
    player_seconds_since_room_load = 0;
    player_weapon_10_sound_handle = 0;
    player_run_button_held_seconds = 0;
    player_reset_body_turns();
    *(int *)(player_character + 0x1c0) = 0x2000;
}

void player_setup_after_load(void)
{
    extern Object *player_character;
    extern char player_start_animation_entry[];
    player_current_input = (int)player_input_get_current();
    player_input_clear();
    player_character->b = 0;
    player_character->a = 0;
    player_character->scale = 1.0f;
    player_reset_actions();
    player_reset_relative_control(player_character);
    player_update_visible_parts();
    character_build_transform(player_character, player_character->direction, player_character->position);
    player_start_whole_animation(player_start_animation_entry, 0);
    character_update_animation(player_character);
    if (!player_weapon_type && game_data_is_extra_available(4)) {
        if (game_data_get_costume() == 3) player_special_weapon_mode = 2;
        else player_special_weapon_mode = 1;
    } else player_special_weapon_mode = 0;
    special_weapon_reset();
    player_room_number = map_get_room();
    player_mirror_setup_plane();
    player_set_room_class();
    player_reset_water_state();
    if (inventory_is_item_in_use(34)) player_worn_item_flags |= 1;
    else player_worn_item_flags &= ~1;
    if (inventory_is_item_in_use(22)) player_worn_item_flags |= 4;
    else player_worn_item_flags &= ~4;
    if (((event_flags_192 >> 7) & 1) && !((event_flags_0 >> 7) & 1)) player_worn_item_flags &= ~2;
    else if (inventory_is_item_in_use(31)) player_worn_item_flags |= 2;
    else player_worn_item_flags &= ~2;
    if (inventory_is_item_in_use(24)) player_worn_item_flags |= 8;
    else player_worn_item_flags &= ~8;
    sound_noise_fade_out(3);
}

void player_reset_actions(void) {
    extern float player_quick_turn_turned_angle;
    extern unsigned char player_is_reacting_to_damage;
    extern S1988 *player_character;
    extern void memory_clear(void *, int);
    player_upper_action_flags = 0;
    player_lower_action_flags = 0;
    player_approach_mode = 0xff;
    player_previous_approach_mode = 0xff;
    player_quick_turn_turned_angle = 3.1415927f;
    player_ledge_state = 0;
    player_is_held_by_attacker = 0;
    player_is_reacting_to_damage = 0;
    player_struggle_gauge = 0;
    player_damage_reaction = 0;
    player_idle_seconds = 0;
    player_auto_ready_delay_seconds = 0;
    player_quick_turn_direction = 0;
    player_running_seconds = 0;
    player_lower_action_mask = 0;
    player_upper_action_mask = 0;
    player_lower_late_action_mask = 0;
    player_upper_late_action_mask = 0;
    player_previous_upper_action = -1;
    player_previous_lower_action = -1;
    if (player_death_state == 0) {
        player_lower_set_action(0);
        player_lower_load_action_masks(0);
        player_upper_set_action(0);
        player_upper_load_action_masks(0);
    }
    player_character->body_play_mode = 0;
    player_character->upper_play_mode = 0;
    memory_clear(player_joint_27_ground_hit, 0x40);
    memory_clear(player_joint_21_ground_hit, 0x40);
    memory_clear(player_right_wall_hit, 0x40);
    memory_clear(player_left_wall_hit, 0x40);
    memory_clear(player_center_wall_hit, 0x40);
    memory_clear(player_low_wall_hit, 0x40);
    memory_clear(player_joint_27_offset, 0x10);
    memory_clear(player_joint_21_offset, 0x10);
}

void player_reset_attack_state(void)
{
    extern signed char player_is_reacting_to_damage;
    extern int player_quick_turn_turned_angle;
    player_battle_target = 0;
    player_is_aiming_at_target = 0;
    player_attack_target_state = 0xff;
    player_is_reacting_to_damage = 0;
    player_quick_turn_turned_angle = 0x40490fdb;
    player_beam_weapon_is_readying = 0;
    player_queued_attack_kind = 0;
    player_attack_kind = 0;
    player_attack_has_hit = 0;
    player_quick_turn_direction = 0;
}
