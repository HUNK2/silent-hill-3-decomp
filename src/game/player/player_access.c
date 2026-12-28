/* player/player_access: 0x0018fe10 to 0x00190d90. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "game/player/player_access.h"
#include "game/character/character_core.h"
#include "game/combat/difficulty_scale.h"
#include "game/event/event_main.h"
#include "game/input/pad_manager.h"
#include "game/input/player_input.h"
#include "game/main/frame_time.h"
#include "game/player/player_action_requests.h"
#include "game/player/player_actions.h"
#include "game/player/player_control_camera_relative.h"
#include "game/player/player_value_helpers.h"
#include "game/save/game_data.h"

typedef struct {
    unsigned char prefix[0x20];
    float point[4];
    unsigned char unknown[0xa0];
    float reference[4];
} PositionPair;
typedef struct {
    unsigned char prefix[0x34];
    float angle;
    unsigned char gap[0xac];
    float baseAngle;
} State;
typedef struct {
    unsigned char pad0[0x20];
    float f20;
    unsigned char pad24[0x4];
    float f28;
    unsigned char pad2c[0x8];
    float f34;
    unsigned char pad38[0xcc];
    float speed;
    float applied_speed;
    unsigned char vertical_speed[0x4];
    float move_angle;
} Player;

typedef struct Player_190530 {
    char pad0[0x20];
    Vec4 position;
} Player_190530;
typedef struct { char pad[0x20]; float a; int x; float b; } S;
typedef struct {
    char beforeCounter[0x10c];
    int counter;
    char beforeScale[0x8c];
    float scale;
    int unknown;
    float limit;
    char beforeFlags[0x18];
    unsigned flags;
} State_190c50;

typedef struct {
    char pad0[0x20];
    Quad position;
    Quad rotation;
    char pad40[0x90];
    Quad previous_position;
    Quad previous_rotation;
} State_190d20;

extern void *character_find(int, int);
extern float math_wrap_angle(float);
extern float math_atan2_xy(float, float);
extern void character_set_position(void *, void *);
extern int player_contact_history_bank;
extern void (*player_approach_function_table[])(Vec4 *);
extern float player_approach_distance;
extern unsigned char player_look_point_list[];
extern Player *player_character_alt;
extern int player_frame_step;
extern float player_frame_seconds;
extern unsigned char *player_current_input;
extern float player_attack_speed_scale;
extern float player_attack_speed_scale_weapon_1;
extern float player_attack_speed_scale_weapon_2;
extern float player_attack_speed_scale_weapon_8;
extern float player_attack_speed_scale_weapon_4;
extern float player_attack_speed_scale_weapon_5;
extern float player_attack_speed_scale_weapon_6;
extern float player_attack_speed_scale_weapon_7;
extern signed char player_lower_action_step;
extern unsigned char player_action_substep;
extern int player_upper_action;
extern int player_lower_action;
extern int player_lower_action;
extern unsigned char player_approach_mode;
extern unsigned char player_previous_approach_mode;
extern int player_upper_action_flags;
extern int player_lower_action_flags;
extern short player_is_over_water;
extern volatile unsigned char player_weapon_animation_group;
extern char player_ladder_rung_count;
extern int player_struggle_gauge;
extern int player_running_seconds;
extern float player_saved_max_health;
extern int player_tiredness;
extern float player_weapon_beam_extension;
extern int player_invulnerability_seconds;
extern int player_no_tiredness_seconds;
extern unsigned short player_event_action_alt;
extern unsigned char player_combat_action_is_active;
extern unsigned char player_ledge_state;
extern volatile unsigned char player_weapon_type;
extern signed char player_attack_target_state;
extern signed char player_death_scene_state;
extern unsigned char player_is_reacting_to_damage;
extern unsigned char player_was_reacting_to_damage;
extern unsigned char player_damage_reaction;
extern unsigned char player_is_damage_immune;

void player_approach_run(float *pos) {
    Player *p = player_character_alt;
    float ang;
    float speed;
    float clamped = p->speed > 1.4f ? p->speed : 1.4f;
    p->speed = clamped;
    speed = clamped + 1.5f * player_frame_seconds;
    p->speed = speed;
    if (!(speed <= 3.5f))
        speed = 3.5f;
    p->speed = speed;
    p->applied_speed = speed;
    ang = math_atan2_xy(pos[2] - p->f28, pos[0] - p->f20);
    player_turn_angle_in_range(&p->f34, ang, -3.1415927f, 3.1415927f, 8.0f);
    switch (option_get_control_type()) {
    case 0:
        p->move_angle = 0.0f;
        break;
    case 1:
        p->move_angle = ang;
        break;
    }
}

void player_reset_water_state(void) { player_is_over_water=0; player_contact_history_bank=-1; }

int player_is_view_button_held(void) { unsigned char *p=player_current_input; return p && *(signed char *)(p+0x2e); }

/* The source object and output vector are 16-byte aligned. */
void player_get_position(Vector *output)
{
    extern const Vector *player_character;
    sh3_copy_quad(output, &player_character[2]);
}

/* The source object and output vector are 16-byte aligned. */
void player_get_rotation(Vector *output)
{
    extern const Vector *player_character;
    sh3_copy_quad(output, &player_character[3]);
}

void player_get_speed(float *out)
{
    extern PositionPair *player_character;
    PositionPair *pair = player_character;
    float distance = sh3_fpu_distance_xz(pair->reference, pair->point);
    *out = (float)player_frame_step * distance;
}

void player_get_turn_speed(float *result)
{
    extern State *player_character;
    float delta = math_wrap_angle(player_character->angle - player_character->baseAngle);
    *result = (float)player_frame_step * delta;
}

void player_get_move_direction(float *heading)
{
    extern int player_character;
    float fVar1;

    fVar1 = math_atan2_xy(
                                              *(float *)(player_character + 0xd8) - *(float *)(player_character + 0x28),
                                              *(float *)(player_character + 0xd0) - *(float *)(player_character + 0x20));
    *heading = fVar1;
}

void player_get_ground_height(float *p) {
    extern float *player_character; *p = player_character[37]; }

void player_get_head_pitch(float *p) {
    extern float *player_character; *p = player_character[136]; }

void player_get_head_yaw(float *p) {
    extern float *player_character; *p = player_character[137]; }

void * player_get_look_point_buffer(void)
{
    return player_look_point_list;
}

void player_set_position_and_yaw(char *arg0, float arg1)
{
    extern int player_character;
    character_set_position((void *)player_character, (void *)arg0);
    character_set_heading((void *)player_character, arg1);
    player_reset_relative_control((void *)player_character);
}

int player_is_in_event_action(void) {
    extern unsigned short player_event_action; return player_event_action == 0 ? 0 : 1; }

/* SH3_RODATA 0x003bed90 */
/* SH3_RODATA 0x003bede0 */
int player_accepts_command_button(int a0) {
    extern unsigned char player_death_state;
    int ret = player_input_take_button_press(a0);
    switch (a0) {
    case 0:
    case 1:
    case 3:
        switch (player_lower_action) {
        case 0x12:
        case 0x13:
        case 0x14:
        case 0x17:
        case 0x1a:
        case 0x1b:
        case 0x1c:
        case 0x1e:
        case 0x20:
        case 0x21:
        case 0x22:
        case 0x07:
        case 0x08:
        case 0x09:
        case 0x25:
        case 0x26:
        case 0x2a:
        case 0x2b:
        case 0x2c:
        case 0x2d:
        case 0x27:
        case 0x24:
        case 0x23:
        case 0x28:
            return 0;
        }
        break;
    case 2:
    case 4:
        switch (player_upper_action) {
        case 0x1a:
        case 0x1b:
        case 0x1c:
        case 0x1e:
        case 0x20:
        case 0x21:
        case 0x22:
        case 0x23:
        case 0x24:
        case 0x25:
        case 0x26:
        case 0x27:
        case 0x28:
        case 0x2d:
            return 0;
        }
        break;
    case 5:
    case 6:
    case 7:
    case 8:
        break;
    }
    if (player_death_state != 0)
        return 0;
    return ret;
}

int player_is_death_finished(void) {
    extern unsigned char player_death_state; return player_death_state == 3; }

int player_is_dead(void) {
    extern void *player_character;
    extern unsigned char player_death_state;
    if (player_character != 0 && player_death_state != 0) {
        return 1;
    }
    return 0;
}

void player_approach_stop(void)
{
    extern int player_character;
    int value0;

    value0 = player_character;
    player_stop_movement((void *)value0);
}

void player_approach_walk(float *pos)
{
    Player *p = player_character_alt;
    float ang, limit;
    limit = 1.4f;

    /* Move the speed toward 1.4 at five units per second. */
    if (p->speed > limit) {
        p->speed -= 5.0f * frame_get_seconds();
        p->speed = p->speed > limit ? p->speed : limit;
    } else {
        p->speed += 5.0f * frame_get_seconds();
        p->speed = p->speed > limit ? limit : p->speed;
    }
    p->applied_speed = p->speed;
    ang = math_atan2_xy(pos[2] - p->f28, pos[0] - p->f20);
    player_turn_angle_in_range(&p->f34, ang, -3.1415927f, 3.1415927f, 12.0f);
    switch (option_get_control_type()) {
    case 0:
        p->move_angle = 0.0f;
        break;
    case 1:
        p->move_angle = ang;
        break;
    }
}

float player_move_to_point(char *address) {
    extern Player_190530 *player_character;
    Vec4 *a0 = (Vec4 *)address;
    float d = sh3_fpu_distance_xz(&a0->x, &player_character->position.x);
    player_approach_distance = d;
    if (player_approach_mode != 0) {
        if (d > 3500.0f) {
            if (player_approach_mode != 2) {
                player_previous_approach_mode = player_approach_mode;
                player_approach_mode = 2;
            }
        } else if (d > 87.5f) {
            if (player_approach_mode != 1) {
                player_previous_approach_mode = player_approach_mode;
                player_approach_mode = 1;
            }
        } else if (player_approach_mode != 0) {
            player_previous_approach_mode = player_approach_mode;
            player_approach_mode = 0;
        }
    }
    if (player_previous_approach_mode != player_approach_mode) {
        flags_set_bits(&player_lower_action_flags, 1);
        flags_set_bits(&player_upper_action_flags, 1);
    }
    player_approach_function_table[player_approach_mode](a0);
    return player_approach_distance;
}

int player_try_finish_move_to_point(void) {
    if (player_approach_mode == 0) {
        player_clear_move_to_point();
        return 1;
    }
    return 0;
}

int player_clear_move_to_point(void)
{
    player_tiredness = 0;
    player_running_seconds = 0;
    player_approach_mode = 0xff;
    player_previous_approach_mode = 0xff;
    return 1;
}

/* SH3_RODATA 0x003bee10 */
/* SH3_RODATA 0x003bee60 */
void player_set_weapon(int selection)
{
    player_weapon_type = selection;
    switch (player_weapon_type) {
    case 1: case 15: player_attack_speed_scale = player_attack_speed_scale_weapon_1; break;
    case 4: player_attack_speed_scale = player_attack_speed_scale_weapon_4; break;
    case 6: case 9: player_attack_speed_scale = player_attack_speed_scale_weapon_6; break;
    case 8: player_attack_speed_scale = player_attack_speed_scale_weapon_8; break;
    case 2: player_attack_speed_scale = player_attack_speed_scale_weapon_2; break;
    case 5: case 13: case 14: player_attack_speed_scale = player_attack_speed_scale_weapon_5; break;
    case 7: player_attack_speed_scale = player_attack_speed_scale_weapon_7; break;
    default: player_attack_speed_scale = 1.0f; break;
    }
    switch (player_weapon_type) {
    case 0: case 1: case 4: case 6: case 8: case 9: case 11: case 12: case 15:
        player_weapon_animation_group = 0;
        break;
    case 2: case 3: case 10: case 16: case 17: case 18:
        player_weapon_animation_group = 1;
        break;
    case 5: case 7: case 13: case 14:
        player_weapon_animation_group = 2;
        break;
    }
    player_attack_target_state = -1;
    if (player_weapon_type == 9) player_weapon_beam_extension = 0.0f;
    else player_weapon_beam_extension = 1.0f;
}

/* Signature and global addresses provisional. */ void player_set_supply_slot(char x) { *(char *)0x1d87fa3 = x; }

/* Signature and global addresses provisional. */ unsigned char player_get_weapon(void) { return *(unsigned char *)0x1d87fa2; }

/* Signature and global addresses provisional. */ float player_get_wall_distance(void) { return *(float *)0x1d879c4; }

/* Signature provisional. */ int player_mirror_can_reflect_light_never(void) { return 0; }

void player_get_position_xz(float *a,float *b) {
    extern S *player_character; S *p=player_character; *a=p->a; *b=p->b; }

void player_begin_cutscene(void)
{
    int result0;

    result0 = (int)character_find(0x100, -1);
    if (result0 != 0) {
        character_set_object_flag_2((void *)result0, 0);
    }
}

void player_end_cutscene(void)
{
    int lVar1;

    lVar1 = (int)character_find(0x100, -1);
    if (lVar1 != 0) {
        *(int *)((int)lVar1 + 8) = 0;
        character_set_object_flag_2((void *)lVar1, 1);
    }
}

/* Signature and global addresses provisional. */ int player_is_in_combat_action(void) { return *(unsigned char *)0x1d87f98; }

int player_is_fall_prevented(void)
{
    return player_combat_action_is_active == 1 || !difficulty_can_fall() || !game_data_is_fall_enabled();
}

 int player_is_combat_action_active(void) { return player_is_in_combat_action(); }

void player_set_event_action(int arg0)
{
    extern short player_event_action;
    extern signed char player_event_action_has_finished;
    player_event_action = (unsigned short)arg0;
    player_event_action_has_finished = 0;
    player_lower_action_step = 0;
    if (player_upper_action == 0x28) {
        player_lower_set_action(0x28);
        player_lower_load_action_masks(0x28);
        player_upper_set_action(0x28);
        player_upper_load_action_masks(0x28);
    }
}

int player_request_event_action(int arg)
{
    switch (player_upper_action) {
    case 0x1a:
    case 0x1b:
    case 0x1c:
    case 0x1e:
        break;
    case 0x24:
    case 0x23:
        if (!player_is_death_finished())
            break;
        player_set_event_action(arg);
        return 1;
    default:
        player_set_event_action(arg);
        return 1;
    }
    return 0;
}

 void *player_get_ladder_info(void) { return &player_ladder_rung_count; }

void player_clear_event_action(void) {
    extern short player_event_action; player_event_action=0; player_approach_mode=255; player_previous_approach_mode=255; }

void player_cancel_event_by_input(void) {
    if (player_lower_action == 0x28 && player_event_action_alt == 1) {
        if (pad_is_action_on(0, 1, 0x08) != 0 ||
            pad_is_action_on(0, 1, 0x10) != 0 ||
            pad_is_action_on(0, 1, 0x20) != 0 ||
            pad_is_action_on(0, 1, 0x40) != 0 ||
            pad_is_action_on(0, 1, 0x80) != 0 ||
            pad_is_action_on(0, 1, 0x100) != 0 ||
            pad_is_action_on(0, 1, 0x4000) != 0 ||
            player_input_is_stick_flicked(2) != 0 ||
            player_input_is_stick_flicked(4) != 0 ||
            player_input_is_stick_flicked(6) != 0 ||
            player_input_is_stick_flicked(8) != 0) {
            player_clear_event_action();
            event_request_cancel();
        }
    }
}

int player_is_event_action_done(void) {
    extern unsigned char player_event_action_has_finished;
    if (player_lower_action == 40 && player_event_action_has_finished != 0) {
        return 1;
    }
    return 0;
}

void player_force_death_finished(void)
{
    extern signed char player_death_state;
    player_death_state = 3;
}

void player_revive(void)
{
    extern unsigned char player_death_state;
    extern State_190c50 *volatile player_character;
    player_death_state = 0;
    player_damage_reaction = 0;
    player_is_damage_immune = 0;
    player_invulnerability_seconds = 0;
    player_struggle_gauge = 0;
    player_no_tiredness_seconds = 0;
    player_action_substep = 0;
    player_character->scale = player_saved_max_health;
    player_character->limit = 100.0f;
    player_character->flags &= ~8u;
    player_ledge_state = 0;
    player_character->counter = 0;
}

 int player_is_in_death_action(void) { return player_lower_action == 36 ? 1 : 0; }

/* Signature and global addresses provisional. */ unsigned char player_get_death_scene_state(void) { return *(unsigned char *)0x1d87fad; }

/* Signature and global addresses provisional. */ unsigned char player_get_facing_side(void) { return *(unsigned char *)0x1d87fa1; }

/* The two arguments and the four destination fields are quadword aligned. */
void player_set_position_and_angles(const Quad *first, const Quad *second)
{
    extern State_190d20 *player_character;
    sh3_copy_quad(&player_character->position, first);
    sh3_copy_quad(&player_character->previous_position, first);
    sh3_copy_quad(&player_character->rotation, second);
    sh3_copy_quad(&player_character->previous_rotation, second);
}

 int player_is_death_scene_finished(void) { return player_death_scene_state == 2 ? 1 : 0; }

static inline int isActive(void)
{
    return player_was_reacting_to_damage && !player_is_reacting_to_damage;
}
int player_has_damage_reaction_ended(void)
{
    return isActive() ? 1 : 0;
}
