/* player/player_actions: 0x00148060 to 0x0014f3b0. The grouping is well supported. */

#include "character.h"
#include "vector.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-length-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-unary-v1.h"
#include "game/player/player_actions.h"
#include "game/camera/camera_control.h"
#include "game/combat/battle_attack_queue.h"
#include "game/combat/battle_targets.h"
#include "game/combat/difficulty_scale.h"
#include "game/effect/special_weapon_effects.h"
#include "game/input/pad_manager.h"
#include "game/input/player_input.h"
#include "game/inventory/inventory.h"
#include "game/item/bait_object.h"
#include "game/main/frame_time.h"
#include "game/main/result_statistics.h"
#include "game/player/player_access.h"
#include "game/player/player_action_requests.h"
#include "game/player/player_body_update.h"
#include "game/player/player_main.h"
#include "game/player/player_status.h"
#include "game/player/player_value_helpers.h"
#include "game/save/game_data.h"
#include "game/stage/scene_environment.h"

typedef struct Entity Entity;

typedef struct Info Info;
typedef struct Obj14b Obj14b;

#define PI 3.1415927f
#define TYPE player_weapon_type
#define STEP player_action_substep
#define QUEUE() { flags_set_bits(&player_upper_action_flags,1); if(player_lower_action==37) flags_set_bits(&player_lower_action_flags,1); }
#define STOP ((!player_current_input[47] && !difficulty_can_attack_without_ready()) || (!player_current_input[42] && !player_current_input[40] && !player_current_input[41]))

/* Movement and landing phases inferred from actor and animation fields.
   Keep the integer 60 Hz rate conversion after rounding to a short. */
/* Inferred falling motion. The original reads f20 without setting it on
   the case 94 path when player_lower_has_action_flags(2) is true. Assumes that combination
   is unreachable, as no other height value is evident in the caller ABI. */

struct Entity {
    char pad00[52];
    float yaw;
    unsigned char unknown[200];
    float turn_speed;
};

struct Info {
    char reserved00[0x4];
    short f4;
    unsigned short f6;
    unsigned short f8;
    char reserved0a[0x1];
    signed char f0b;
};
struct Obj14b {
    char reserved00[0x20];
    float f20;
    unsigned char pad24[4];
    float f28;
    unsigned char pad2c[8];
    float f34;
    char reserved38[0x58];
    float f90;
    unsigned char pad94[4];
    float f98;
    char reserved9c[0x54];
    float fF0;
    int padF4;
    float fF8;
    char padFC[12];
    float applied_speed;
    char vertical_speed[0x4];
    float move_angle;
    char reserved114[0xc];
    float f120;
    int pad124;
    float f128;
    char reserved12c[0x58];
    unsigned char f184;
};

typedef struct { short pad[2], base; } Animation;
#define ACCEPT(x) (player_lower_can_start_action(1ULL << (x)) || player_lower_can_start_late_action(1ULL << (x)))
#define SET_ACTION(x) do { player_lower_set_action(x); player_lower_load_action_masks(x); } while (0)
typedef struct {
    unsigned char pad0[0x2];
    signed char f2;
    signed char f3;
    unsigned char pad4[0x10];
    float f14;
    unsigned char pad18[0xc];
    unsigned char f24;
    unsigned char pad25[0x1d];
    signed char f42;
    signed char f43;
    unsigned char pad44[0x10];
    float f54;
} Info_149540;
typedef struct { char pad[0x34]; float f34; char pad2[0xd8]; float f110; } S1497;

typedef struct {
    char reserved0[0x14];
    float left_stick_x;
    char reserved18[12];
    unsigned char dpad_is_idle;
    char reserved25[2];
    signed char turn;
    char reserved28[5];
    signed char run_on;
} Config;
typedef struct {
    char reserved[4];
    short value;
} Track;
typedef struct { char reserved[0x24]; unsigned char dpad_is_idle; } Status;
/* Provisional animation state and rate fields. */

typedef struct { float data[9]; unsigned char dpad_is_idle, flags[2]; signed char turn, buttons[5]; signed char run_on; float state[3], move_strength; } Control;
typedef struct { union { float data[9]; signed char keys[36]; } input; unsigned char dpad_is_idle, flags[2]; signed char turn, buttons[5]; signed char run_on; float state[3], move_strength; } Control_14a5b0;
/* Provisional animation state and rate fields. */

typedef struct { unsigned char data[0x24], dpad_is_idle, flags[8]; signed char run_on; float state[3], move_strength; } Control_14ad70;
/* Inferred motion and direction checks. The facing flag must be 0 or 1
 * and the view index must select an available reference angle. */
typedef struct {
    int data[8];
    float position[4], rotation[4];
    int work[36];
    float previous_position[4], other[12], move_angle;
} Actor_14b250;
typedef struct {
    int data[14];
    float move_angle, move_strength;
} Input;
typedef struct { char data[11]; unsigned char mode; } Anim;
#define GRAVITY (9.8f*player_frame_seconds*player_frame_seconds)
typedef struct {
    char reserved[11];
    unsigned char parameter;
} Data;
typedef struct {
    unsigned char prefix[0x110];
    float angle;
} State;
/* Probable actor reaction phases. Field meanings, flags and helpers provisional.
   The table has 14 observed keys and three sets of 4 frame thresholds/modes. */
typedef unsigned char Byte;
typedef unsigned short Key;

typedef struct { Byte status[11]; signed char mode; } Anim_14c3d0;
typedef struct { Byte time[4]; signed char mode[4]; } Track_14c3d0;
typedef struct { Key id; Track_14c3d0 track[3]; } Item;
typedef struct { Item item[14]; } Table;
typedef unsigned short ID;
typedef unsigned long long Flags;
typedef struct { ID id; short field,speed; } Anim_14ca70;

typedef struct {
    char beforeMode[0xb];
    unsigned char mode;
} State_14d850;
typedef struct {
    unsigned char valid,kind;
    short reserved;
    int count;
    char beforePosition[8];
    float x,y,z;
    char beforeFloor[8];
    float floor;
    char beforeScale[4];
    float scale;
} Zone;
typedef union {
    Zone fields;
    __int128 quad[3];
} AlignedZone;
typedef struct {
    signed char dpad_up,dpad_down;
    char beforeAxis[0x16];
    float left_stick_y;
} Controls;
typedef struct Obj_14f000 {
    char pad0[0x20];
    float f20;
    float f24;
    float f28;
    float f2c;
    int f30;
    float f34;
} Obj_14f000;

extern void player_update_aim_pitch(void *);
extern short player_get_animation_blend_speed(int);
static void player_update_quick_turn(Entity *entity);
extern void player_upper_run_common(Entity *p);
extern int player_lower_can_start_late_action(unsigned long long);
extern void event_request_cancel(void);
extern const Vector *event_get_trigger_edge(void);
extern void player_select_attack_kind(void *,int);
extern void player_select_downed_attack(Obj14b *);
extern void player_get_position(Vector *);
extern float math_wrap_angle(float);
extern float math_atan2_xy(float,float);
extern float math_sin(float);
extern float math_cos(float);
extern int collision_add_body(Zone *,Zone *,Character *,void *,int);
extern int collision_body_overlaps_any(Character *,const Zone *);
extern int player_weapon_get_item_id(unsigned char);
extern unsigned char player_weapon_get_attack_id(int,int,int);
extern void camera_set_callback(void (*)(Vector *, int *, Vector *, int *, int *),int,int);
extern int character_get_slot_animation_speed(Character *, int);
extern void character_set_animation_speed(void *, short);
extern void character_set_slot_animation_speed(void *, int, short);
extern void character_set_slot_blend_speed(void *, int, short);
extern void character_pause_animation(Character *);
extern unsigned short character_get_animation_frame(void *);
extern short character_get_slot_animation_frame(void *, int);
extern void *character_get_animation_entry(void *);
extern short *character_get_slot_animation_entry(void *, int);
extern void battle_clear_hit(void *);
extern void battle_attack_clear(void *,int);
extern Table player_damage_clip_mode_table;
extern Vector player_grab_front_offset;
extern Vector player_grab_back_offset;
extern AlignedZone player_climb_push_cylinder;
extern AlignedZone player_climb_hit_cylinder;
extern int player_climb_hit_cylinder_radius;
extern int player_climb_has_room;
extern int player_ladder_rung;
extern float player_ladder_heading;
extern float player_ladder_climb_position;
extern float player_ladder_climb_position_z;
extern float player_ladder_hold_position;
extern float player_ladder_hold_position_y;
extern float player_ladder_hold_position_z;
extern float player_event_start_height;
extern Key player_damage_attack_id;
extern float player_ledge_drop_entry_speed;
extern unsigned short player_tired_idle_frame;
extern float player_fatal_fall_camera_height;
extern float player_frame_seconds;
extern float player_frame_seconds;
extern Info_149540 *player_current_input_alt;
extern float player_fatal_fall_position_x;
extern float player_fatal_fall_start_height;
extern float player_fatal_fall_position_z;
extern float player_camera_headings[];
extern unsigned char player_camera_heading_index;
extern float player_run_turn_speed;
extern float player_quick_turn_goal_heading;
extern float player_quick_turn_direction;
extern float player_quick_turn_turned_angle;
extern float player_low_wall_distance;
extern float player_target_speed;
extern float player_walk_speed_scale;
extern float player_armed_speed_scale;
extern float player_run_speed_scale;
extern float player_turn_speed_scale;
extern float player_quick_turn_speed_scale;
extern float player_attack_speed_scale;
extern unsigned char player_lower_action_step;
extern unsigned char player_upper_action_step;
extern unsigned char player_action_substep;
extern int player_upper_action;
extern int player_upper_action;
extern int player_lower_action;
extern int player_lower_action;
extern int player_previous_upper_action;
extern int player_previous_lower_action;
extern long player_upper_action_mask_alt;
extern long player_lower_action_mask_alt;
extern Flags player_upper_late_action_mask;
extern long player_upper_late_action_mask_alt;
extern long player_lower_late_action_mask_alt;
extern int player_upper_action_flags_alt;
extern int player_lower_action_flags_alt;
extern float player_floor_or_water_height;
extern short player_is_over_water;
extern short player_is_over_water;
extern signed char player_weapon_blade_is_underwater;
extern int player_room_number;
extern Key player_lower_clip_id;
extern short player_animation_speed_change;
extern short player_animation_speed_change;
extern unsigned char player_aim_level;
extern unsigned char player_previous_aim_level;
extern Byte player_was_hit_while_guarding;
extern float player_slope_speed_ratio;
extern int player_battle_target_alt;
extern int player_downed_enemy;
extern float player_downed_enemy_position;
extern float player_downed_enemy_position_z;
extern float player_ledge_edge_position;
extern float player_ledge_edge_position_z;
extern float player_ledge_heading;
extern int player_ladder_rung_count;
extern float player_ladder_info_heading;
extern float player_ladder_info_x;
extern float player_ladder_info_height;
extern float player_ladder_info_z;
extern float player_idle_seconds;
extern float player_struggle_gauge;
extern float player_struggle_gauge;
extern float player_tiredness;
extern float player_tiredness;
extern float player_max_tiredness;
extern float player_max_tiredness;
extern float player_knockback_strength;
extern float player_invulnerability_seconds;
extern ID player_weapon_loaded_rounds;
extern unsigned short player_attack_id;
extern unsigned short player_event_action;
extern unsigned char player_has_target_candidates;
extern unsigned char player_is_aiming_at_target_alt;
extern unsigned char player_ledge_state;
extern Byte player_weapon_was_empty_at_attack;
extern unsigned char player_has_back_to_ledge;
extern unsigned char player_weapon_type;
extern Byte player_attack_contact_state;
extern Byte player_attack_kind;
extern Byte player_queued_attack_kind;
extern Byte player_melee_chain_step;
extern Byte player_attack_tiredness_was_added;
extern unsigned char player_attack_tiredness_was_added;
extern signed char player_attack_target_state;
extern unsigned char player_attack_target_state_alt;
extern signed char player_melee_swing_side;
extern unsigned char player_death_scene_state;
extern Byte player_damage_reaction;
extern Byte player_is_damage_immune;
extern unsigned char player_is_damage_immune;
extern Byte player_attack_has_hit;
extern unsigned char player_beam_weapon_is_readying;
extern Byte player_is_held_by_attacker;
extern Byte player_special_weapon_mode;
extern void OVL_01f6eb70(Vector *);
extern float OVL_01f6eba0(void);
extern float __s_abs(float);
extern Obj14b *player_character_alt;
extern float *player_look_target_character;
extern float *player_look_point;

void player_align_to_attacker(Vec3 *a0, int a1, float f12) {
    extern Character * volatile player_character;
    float tx, ty, tz, ang;
    Character *s;
    (*(int *)&player_character->speed) = 0;
    (*(int *)&player_character->applied_speed) = 0;
    tx = a0->x * math_cos(player_character->damage.attacker->rotation.v[1]) + a0->z * math_sin(player_character->damage.attacker->rotation.v[1]);
    ty = a0->y;
    tz = -a0->x * math_sin(player_character->damage.attacker->rotation.v[1]) + a0->z * math_cos(player_character->damage.attacker->rotation.v[1]);
    s = player_character->damage.attacker;
    tx = s->position.v[0] + tx;
    ty = s->position.v[1] + ty;
    tz = s->position.v[2] + tz;
    if (a1 != 0) {
        ang = math_wrap_angle(3.1415927f + s->rotation.v[1]);
    } else {
        ang = s->rotation.v[1];
    }
    player_step_value(&player_character->position.v[0], tx, f12);
    player_step_value(&player_character->position.v[1], ty, f12);
    player_step_value(&player_character->position.v[2], tz, f12);
    player_turn_angle_in_range(&player_character->rotation.v[1], ang, -3.1415927f, 3.1415927f, 6.2831855f);
}

void player_slide_from_knockback(Character *obj, int threshold) {
    float value;

    if (obj->damage.force == 0.0f) {
        if (obj->speed < 2.0f) {
            value = obj->speed - 4.0f * player_frame_seconds;
            obj->speed = value > 0.0f ? value : 0.0f;
        } else {
            value = obj->speed - 16.0f * player_frame_seconds;
            obj->speed = value > 0.0f ? value : 0.0f;
        }
    } else {
        obj->speed += 0.5f * (player_knockback_strength * player_frame_seconds);
        value = obj->damage.force - (5.0f * player_knockback_strength) * player_frame_seconds;
            obj->damage.force = value > 0.0f ? value : 0.0f;
    }
    value = obj->speed;
    obj->applied_speed = value;
    if (value > 0.0f && character_get_animation_frame(obj) >= threshold) {
        player_animation_speed_change = -0x300;
        character_set_animation_speed(obj, -0x300);
    }
}

void player_turn_toward_angle(float arg0)
{
    extern int player_character;
    float fVar1;
    float fVar2;

    fVar2 = math_wrap_angle(*(float *)(player_character + 0x34) - arg0);
    fVar1 = player_frame_seconds * 15.0f * (fVar2 / 3.1415927f);
    if (!(fVar2 < 0.0f)) {
        if (fVar2 - fVar1 <= 0.0f) {
            *(float *)(player_character + 0x34) = arg0;
        }
        else {
            *(float *)(player_character + 0x34) = *(float *)(player_character + 0x34) - fVar1;
        }
    }
    else if (!(fVar2 - fVar1 < 0.0f)) {
        *(float *)(player_character + 0x34) = arg0;
    }
    else {
        *(float *)(player_character + 0x34) = *(float *)(player_character + 0x34) - fVar1;
    }
    fVar1 = math_wrap_angle(*(float *)(player_character + 0x34));
    *(float *)(player_character + 0x34) = fVar1;
}

static void player_update_quick_turn(Entity *entity)
{
    extern unsigned char player_is_aiming_at_target;
    if (player_is_aiming_at_target == 0 && 0.0f != player_quick_turn_direction) {
        float delta = player_run_turn_speed * player_frame_seconds;
        player_quick_turn_turned_angle += __s_abs(delta);
        if (player_quick_turn_turned_angle >= 3.1415927f) {
            entity->yaw = player_quick_turn_goal_heading;
            entity->turn_speed = 0.0f;
            player_quick_turn_direction = 0.0f;
        } else {
            entity->turn_speed = 6.9115043f * player_quick_turn_direction * player_quick_turn_speed_scale;
        }
    } else {
        player_quick_turn_direction = 0.0f;
        player_quick_turn_turned_angle = 3.1415927f;
    }
}

/* SH3_RODATA 0x003bdb20 */
void player_scale_move_animation(void)
{
    extern void *player_character;
    float rate;
    short base;
    short current;
    switch (player_lower_action) {
    case 10: case 11: case 12: case 21: case 22: rate = player_walk_speed_scale; break;
    case 18: case 19: case 20: case 23: rate = player_armed_speed_scale; break;
    case 13: case 14: case 15: case 16: case 17: rate = player_run_speed_scale; break;
    case 5: case 6: rate = player_turn_speed_scale; break;
    case 24: case 25: rate = player_quick_turn_speed_scale; break;
    default: return;
    }
    base = character_get_slot_animation_entry(player_character, 2)[2];
    current = base + player_animation_speed_change;
    player_animation_speed_change = (short)(current * rate) - base;
    character_set_slot_animation_speed((void *)player_character, 2, player_animation_speed_change);
    if (player_upper_action == player_lower_action) {
        void *object = player_character;
        short offset = player_animation_speed_change;
        character_set_slot_animation_speed((void *)object, 1, offset);
    }
}

void player_slow_on_slope(float *a0, float *a1) {
    extern void character_set_slot_animation_speed(void *, int, short);
    float c1;
    float c2;
    Info *inf;
    short n;

    c1 = math_cos(player_character_alt->f120);
    c2 = math_cos(player_character_alt->f128);
    player_character_alt->fF0 = c1 * (player_character_alt->fF0 * c1);
    player_character_alt->fF8 = c2 * (player_character_alt->fF8 * c2);
    if (player_character_alt->applied_speed != 0.0f && player_is_over_water == 0) {
        Obj14b *object = player_character_alt;
        float x, vx, vz, z;
        x = *a0;
        z = *a1;
        vx = object->fF0;
        vz = object->fF8;
        x = __s_abs(x);
        z = __s_abs(z);
        vx = __s_abs(vx);
        vz = __s_abs(vz);
        player_slope_speed_ratio = (vx + vz) / (x + z);
        inf = character_get_animation_entry(object);
        n = (short)((1.0f / player_slope_speed_ratio) * (float)(inf->f4 + player_animation_speed_change));
        character_set_slot_animation_speed((void *)player_character_alt, 2, (short)(n - inf->f4));
        if (player_upper_action == player_lower_action) {
            character_set_slot_animation_speed((void *)player_character_alt, 1, (short)(n - inf->f4));
        }
    } else {
        player_slope_speed_ratio = 1.0f;
    }
}

static inline float alignment_of(const float *forward, const float *direction)
{
    return sh3_fpu_dot3(direction, forward);
}
static inline int scale_frame(float factor, short frame)
{
    return sh3_fpu_to_int(frame * factor);
}
void player_slow_in_water(void)
{
    extern Character *player_character;
    extern unsigned char player_death_state;
    extern Animation *character_get_slot_animation_entry(Character *, int);
    extern void character_set_slot_animation_speed(void *, int, short);
    Character *actor;
    float height, factor, animationScale, playback;
    Vector direction, forward;
    Animation *animation;
    short frame, base, absoluteFrame;

    if (!player_is_over_water)
        return;
    if (player_death_state)
        return;

    actor = player_character;
    height = actor->position.v[1] - player_floor_or_water_height;
    if (!(height <= 0.0f)) {
        factor = 1.0f - 0.6f * (height / 500.0f);
        if (player_room_number == 0xbd) {
            float angle = math_wrap_angle(actor->rotation.v[1] + actor->move_angle);
            float alignment, extra;
            const float *from, *to;
            forward.v[0] = math_sin(angle);
            forward.v[2] = math_cos(angle);
            forward.v[1] = 0.0f;
            forward.v[3] = 0.0f;
            OVL_01f6eb70(&direction);
            alignment = alignment_of(to = forward.v, from = direction.v);
            extra = OVL_01f6eba0() / 500.0f;
            alignment = 0.1f * alignment;
            factor *= 1.0f + alignment * extra;
        }

        animationScale = (playback = 1.2f) * factor;
        (actor = player_character)->applied_speed *= factor;
        player_character->turn_speed *= factor;
        animationScale = 1.0f > animationScale ? animationScale : 1.0f;

        if (player_upper_action == 0x25 && player_lower_action == 0x25 && !player_weapon_blade_is_underwater)
            return;

        animation = character_get_slot_animation_entry(player_character, 2);
        frame = character_get_slot_animation_speed(player_character, 2);
        base = animation->base;
        frame = scale_frame(animationScale, absoluteFrame = (short)(base + frame));
        character_set_slot_animation_speed((void *)player_character, 2, (short)(frame - base));

        animation = character_get_slot_animation_entry(player_character, 1);
        frame = character_get_slot_animation_speed(player_character, 1);
        base = animation->base;
        frame = scale_frame(animationScale, absoluteFrame = (short)(base + frame));
        character_set_slot_animation_speed((void *)player_character, 1, (short)(frame - base));
    }
}

int player_struggle_free(void) {
    float f20 = player_frame_seconds;
    int s0 = 0;

    if (pad_is_action_on(0, 1, 0x200) != 0) s0++;
    if (pad_is_action_on(0, 1, 0x400) != 0) s0++;
    if (pad_is_action_on(0, 1, 0x08) != 0) s0++;
    if (pad_is_action_on(0, 1, 0x10) != 0) s0++;
    if (pad_is_action_on(0, 1, 0x20) != 0) s0++;
    if (pad_is_action_on(0, 1, 0x40) != 0) s0++;
    if (pad_is_action_on(0, 1, 0x80) != 0) s0++;
    if (pad_is_action_on(0, 1, 0x100) != 0) s0++;
    if (player_input_is_stick_flicked(2) != 0) s0++;
    if (player_input_is_stick_flicked(4) != 0) s0++;
    if (player_input_is_stick_flicked(6) != 0) s0++;
    if (player_input_is_stick_flicked(8) != 0) s0++;

    player_struggle_gauge -= 0.2f * player_frame_seconds;
    player_struggle_gauge -= (float)s0 * f20;
    if (player_struggle_gauge <= 0.0f) {
        player_struggle_gauge = 0.0f;
        return 1;
    }
    return 0;
}

void player_stop_movement(void *arg0)
{
    unsigned uVar1;

    *(int *)((int)arg0 + 0x104) = 0;
    *(int *)((int)arg0 + 0x108) = 0;
    uVar1 = option_get_control_type();
    if ((uVar1 & 0xff) == 0) {
        *(int *)((int)arg0 + 0x110) = 0;
    }
}

 void player_face_look_point(void){
    extern float *player_character;
    player_turn_toward_angle(math_atan2_xy(player_look_point[10]-player_character[10],player_look_point[8]-player_character[8]));}

 void player_face_look_target(void){
    extern float *player_character;
    extern float *player_look_target_character;player_turn_toward_angle(math_atan2_xy(player_look_target_character[38]-player_character[10],player_look_target_character[36]-player_character[8]));}

void player_face_battle_target(int flag)
{
    extern Obj14b *player_battle_target;
    float target, diff, step;

    if (player_battle_target == 0 || player_is_aiming_at_target_alt == 0)
        return;

    if (flag) {
        target = math_atan2_xy(player_downed_enemy_position_z - player_character_alt->f28, player_downed_enemy_position - player_character_alt->f20);
    } else {
        target = math_atan2_xy(player_battle_target->f98 - player_character_alt->f28, player_battle_target->f90 - player_character_alt->f20);
    }
    diff = math_wrap_angle(player_character_alt->f34 - target);
    step = 15.0f * player_frame_seconds * (diff / 3.1415927f);
    if (diff >= 0.0f) {
        if (diff - step <= 0.0f)
            player_character_alt->f34 = target;
        else
            player_character_alt->f34 -= step;
    } else {
        if (diff - step >= 0.0f)
            player_character_alt->f34 = target;
        else
            player_character_alt->f34 -= step;
    }
    player_character_alt->f34 = math_wrap_angle(player_character_alt->f34);
}

void player_choose_upper_action(void *obj)
{
    switch (player_lower_action) {
    case 26:
    case 27:
    case 28:
    case 30:
    case 32:
    case 33:
    case 34:
    case 39:
    case 40:
    case 45:
    case 35:
    case 36:
        return;
    }
    if (player_try_attack(player_lower_action)) return;
    if (player_lower_action == 38) return;
    if (player_try_guard_end(player_lower_action)) return;
    if (player_try_guard()) return;
    if (player_try_ready_weapon()) return;
    if (player_try_put_down_weapon()) return;

    switch (player_lower_action) {
    case 0:
    case 1:
    case 41:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 24:
    case 25:
    case 21:
    case 22:
    case 10:
    case 12:
    case 11:
    case 13:
    case 14:
    case 15:
    case 17:
    case 16:
    case 37:
        {
            unsigned long long mask = 1ULL << player_lower_action;
            if (player_upper_action == player_lower_action) return;
            if (player_upper_can_start_action(mask) || player_upper_can_start_late_action(mask)) {
                player_upper_set_action(player_lower_action);
                player_upper_load_action_masks(player_lower_action);
            }
        }
        break;
    }
}

void player_match_lower_to_upper_action(void *actor)
{
    extern unsigned short player_attack_id;
    unsigned long long mask;
    switch (player_upper_action) {
    case 7:
        mask = 1ULL << player_upper_action;
        if (player_lower_can_start_action(mask) || player_lower_can_start_late_action(mask)) {
            SET_ACTION(player_upper_action);
        }
        break;
    case 9:
        mask = 1ULL << player_upper_action;
        if (player_lower_can_start_action(mask) || player_lower_can_start_late_action(mask)) {
            if (player_lower_action == 7) {
                switch (player_previous_lower_action) {
                case 18: case 19: case 20: case 23:
                    SET_ACTION(0);
                    break;
                default:
                    SET_ACTION(player_upper_action);
                    break;
                }
            } else {
                SET_ACTION(player_upper_action);
            }
        }
        break;
    case 37:
        if (!battle_attack_allows_movement(player_attack_id)) {
            if (ACCEPT(37) || player_lower_action != 37) SET_ACTION(37);
        } else if (!player_lower_is_moving()) {
            if (ACCEPT(37)) SET_ACTION(37);
            else if (ACCEPT(7)) SET_ACTION(7);
        }
        break;
    case 8:
        if (ACCEPT(8)) SET_ACTION(8);
        else if (ACCEPT(7)) SET_ACTION(7);
        break;
    }
}

void player_cycle_target_buttons(void)
{
    extern int player_current_input;
    if (player_battle_target_alt != 0) {
        if ((*(signed char *)(player_current_input + 8) != '\0') && (*(signed char *)(player_current_input + 0x48) == '\0')) {
            player_select_next_target(1);
        }
        if ((*(signed char *)(player_current_input + 9) != '\0') && (*(signed char *)(player_current_input + 0x49) == '\0')) {
            player_select_next_target(-1);
        }
    }
}

void player_cycle_target_directions(void) {
    extern void *player_battle_target;
    Info_149540 *p;
    if (player_battle_target == 0) {
        return;
    }
    p = player_current_input_alt;
    switch ((int)p->f24) {
    case 0:
        if (p->f2 != 0 && p->f42 == 0) {
            player_select_next_target(1);
        }
        if (player_current_input_alt->f3 != 0 && player_current_input_alt->f43 == 0) {
            player_select_next_target(-1);
        }
        break;
    case 1:
        if (p->f14 > 0.0f && p->f54 == 0.0f) {
            player_select_next_target(1);
        }
        if (player_current_input_alt->f14 < 0.0f && player_current_input_alt->f54 == 0.0f) {
            player_select_next_target(-1);
        }
        break;
    }
}

void player_lower_idle(void *a0) {
    switch (player_lower_action_step) {
    case 0:
        player_lower_action_step++;
    case 1:
        player_stop_movement(a0);
        break;
    }
    character_set_slot_blend_speed((void *)a0, 2, (short)(-player_get_animation_blend_speed(2) + 0x100));
}

void player_upper_idle(void *object)
{
    extern int player_get_animation_blend_speed(int);
    int value = -(short)player_get_animation_blend_speed(1);
    value += 0x100;
    character_set_slot_blend_speed(object, 1, value);
}

void player_lower_long_idle(int unused1) {}

void player_upper_long_idle(int unused1) {}

void player_lower_look(void *a0) {
    extern unsigned char player_lower_action_step;
    extern Character *player_character;
    switch (player_lower_action_step) {
    case 0:
        (*(int *)&player_character->move_angle) = 0;
        player_lower_action_step++;
    case 1:
        player_stop_movement(a0);
        if (((signed char *)player_look_point) != 0 && *((signed char *)player_look_point) != 0) {
            player_face_look_point();
        }
        if (((int)player_look_target_character) != 0) {
            player_face_look_target();
        }
        break;
    }
}

void player_upper_look(int unused1) {}

void player_lower_look_end(S1497 *a0) {
    extern unsigned char player_lower_action_step;
    switch (player_lower_action_step) {
    case 0:
        a0->f110 = a0->f34;
        player_lower_action_step++;
        break;
    case 1:
        if (player_lower_has_action_flags(0x10)) {
            switch (option_get_control_type()) {
            case 1:
                a0->f110 = a0->f34;
                break;
            case 0:
                a0->f110 = 0.0f;
                break;
            }
        }
        break;
    }
}

void player_upper_look_end(int unused1) {}

void player_lower_tired_idle(void *obj)
{
    Info *info = character_get_animation_entry(obj);
    int phase = player_lower_action_step;
    switch (phase) {
    case 0:
        player_lower_action_step = phase + 1;
        break;
    case 1:
        player_stop_movement(obj);
        if (!player_lower_has_action_flags(2)) {
            float maximum = player_max_tiredness;
            float limit = 0.3f * maximum;
            if (player_tiredness > limit)
                player_animation_speed_change = (short)(512.0f * (player_tiredness - limit) / maximum);
            else
                player_animation_speed_change = 0;
            character_set_animation_speed(obj, player_animation_speed_change);
            player_tired_idle_frame = character_get_animation_frame(obj);
            if (player_tired_idle_frame < info->f8 - info->f6 - 1) {
                float floor = 0.3f * player_max_tiredness;
                if (player_tiredness <= floor)
                    player_tiredness = 0.01f + floor;
            }
        }
        break;
    }
}

void player_upper_tired_idle(int unused1) {}

void player_lower_turn(Character *actor)
{
    extern unsigned char player_lower_action_step;
    extern Config *player_current_input;
    extern Track *character_get_slot_animation_entry(Character *, int);
    extern void character_set_slot_animation_speed(void *, int, short);
    float amount;
    switch (player_lower_action_step) {
    case 0:
        ++player_lower_action_step;
    case 1: {
        Config *config;
        float scale, value;
        Track *track;

        player_stop_movement(actor);
        scale = 2.2f * player_turn_speed_scale;
        config = player_current_input;
        switch (config->dpad_is_idle) {
        case 0:
            amount = config->turn * scale;
            break;
        case 1:
            amount = config->left_stick_x * scale;
            break;
        }
        if (config->run_on)
            amount *= 1.5f;
        actor->turn_speed = amount;
        track = character_get_slot_animation_entry(actor, 2);
        amount = __s_abs(amount);
        value = track->value * (amount - 2.2f) / 2.2f;
        player_animation_speed_change = (int)value;
        character_set_slot_animation_speed((void *)actor, 2, player_animation_speed_change);
        break;
    }
    }
}

void player_upper_turn(int arg0)
{
    extern void character_set_slot_animation_speed(void *, int, short);
    short value0;

    value0 = player_animation_speed_change;
    character_set_slot_animation_speed((void *)arg0, 1, value0);
}

void player_update_aim_target(void *a0) {
    extern int player_battle_target;
    int s1;
    switch (option_get_control_type()) {
    case 0:
        player_cycle_target_directions();
        break;
    case 1:
        player_cycle_target_buttons();
        break;
    }
    switch (player_weapon_type) {
    case 0:
        player_attack_target_state_alt = 0;
        break;
    case 1:
    case 0xf:
        player_attack_target_state_alt = (player_battle_target != 0) ? 1 : 0;
        break;
    default:
        player_attack_target_state_alt = 1;
        break;
    }
    if (player_previous_aim_level != player_aim_level) {
        flags_set_bits(&player_upper_action_flags_alt, 1);
        if (player_lower_action != 7) {
            flags_set_bits(&player_lower_action_flags_alt, 1);
        }
    }
    s1 = player_is_aiming_at_target_alt;
    if (battle_can_keep_target() == 0) {
        player_battle_target = 0;
        player_is_aiming_at_target_alt = 0;
    }
    if (player_battle_target != 0) {
        player_is_aiming_at_target_alt = 1;
    } else if (s1 != 0) {
        flags_set_bits(&player_upper_action_flags_alt, 1);
        flags_set_bits(&player_lower_action_flags_alt, 1);
    }
    player_update_quick_turn((Entity *)a0);
    player_face_battle_target(0);
}

void player_lower_ready_weapon(void *a0) {
    extern Info *character_get_animation_entry(void *);
    switch (player_lower_action_step) {
    case 0:
        if (player_weapon_type == 9 && player_upper_action == 7 && player_upper_action_step == 0) {
            player_beam_weapon_is_readying = 1;
            player_lower_late_action_mask_alt = 0;
            player_lower_action_mask_alt = 0x1800000000L;
            player_upper_action_mask_alt = 0x1800000000L;
            player_upper_late_action_mask_alt = 0;
        }
        player_lower_action_step++;
        break;
    case 1:
        player_stop_movement(a0);
        character_set_slot_blend_speed(a0, 2, (short)(-player_get_animation_blend_speed(2) + 0x200));
        if (player_weapon_type == 9 && player_beam_weapon_is_readying == 1 && player_lower_has_action_flags(2) == 0) {
            short v = character_get_slot_animation_frame(a0, 2);
            if (v < 9) {
                character_get_animation_entry(a0)->f0b = 0;
            } else if (v < 0x20) {
                character_get_animation_entry(a0)->f0b = 4;
            } else {
                character_get_animation_entry(a0)->f0b = 1;
            }
            if (player_lower_has_action_flags(0x10) != 0) {
                player_beam_weapon_is_readying = 0;
                flags_set_bits_64((unsigned long long *)&player_lower_action_mask_alt, 0x300);
                flags_set_bits_64((unsigned long long *)&player_upper_action_mask_alt, 0x300);
            }
        }
        break;
    }
}

void player_upper_ready_weapon(void *a0) {
    extern int player_get_animation_blend_speed(int);
    switch (player_upper_action_step) {
    case 0: {
        switch (player_weapon_type) {
        case 0x11:
        case 0x12:
            break;
        default:
            if (difficulty_can_reload_on_ready())
                inventory_reload_weapon(player_weapon_get_item_id(player_weapon_type));
            break;
        }
        player_select_battle_target();
        if (player_weapon_type == 2) {
            player_update_aim_pitch(a0);
        }
        player_update_aim_target(a0);
        player_previous_aim_level = player_aim_level;
        player_upper_action_step++;
        break;
    }
    case 1:
        player_update_quick_turn((Entity *)a0);
        player_face_battle_target(0);
        break;
    }
    {
        int offset = (short)player_get_animation_blend_speed(1);
        offset = -offset;
        offset += 0x400;
        character_set_slot_blend_speed(a0, 1, (short)offset);
    }
}

void player_lower_aim(char *arg0)
{
    extern unsigned char player_lower_action_step;
    unsigned char value0;

    value0 = player_lower_action_step;
    switch (value0) {
    case 0:
        player_stop_movement(arg0);
        player_lower_action_step++;
        break;
    case 1:
        break;
    }
}

void player_upper_aim(int arg0)
{
    extern unsigned char player_upper_action_step;
    extern unsigned char player_upper_action_flags[];
    extern unsigned char player_lower_action_flags[];
    extern unsigned char player_lower_action_mask[];
    int state = player_upper_action_step;
    switch (state) {
    case 0:
        player_upper_action_step = state + 1;
        /* fall through */
    case 1:
        player_update_aim_target((void *)arg0);
        if (player_upper_has_action_flags(0x10) != 0) {
            flags_set_bits(player_upper_action_flags, 1);
            if (player_lower_action == 8)
                flags_set_bits(player_lower_action_flags, 1);
        }
        if (player_lower_action == 0x25)
            flags_set_bits_64((unsigned long long *)player_lower_action_mask, 0x100);
        break;
    }
}

/* Signature provisional. */ void player_lower_put_down_weapon(void *unused1) {}

void player_upper_put_down_weapon(void *unused1)
{
    extern unsigned char player_upper_action_step;
    extern unsigned char player_is_aiming_at_target;
    extern unsigned char player_lower_action_mask[];
    int phase = player_upper_action_step;
    switch (phase) {
    case 0:
        player_is_aiming_at_target = 0;
        player_upper_action_step = phase + 1;
        player_attack_target_state = -1;
        player_battle_target_alt = 0;
        /* fall through */
    case 1:
        if (player_lower_action == 0x25) flags_set_bits_64((unsigned long long *)player_lower_action_mask, 0x200);
        break;
    }
}

void player_upper_walk_forward(Entity *p)
{
    extern unsigned char player_upper_action_step;
    extern void character_set_slot_animation_speed(void *, int, short);
    extern Status *player_current_input;
    int step = player_upper_action_step;
    switch (step) {
    case 0:
        player_upper_action_step = step + 1;
        /* fall through */
    case 1:
        player_update_quick_turn(p);
        switch (player_current_input->dpad_is_idle) {
        case 1:
            character_set_slot_animation_speed((void *)p, 1, player_animation_speed_change);
            break;
        }
        break;
    }
}

void player_lower_sidestep(Character *actor, int direction)
{
    extern unsigned char player_is_aiming_at_target;
    extern Control *player_current_input;
    extern unsigned char player_lower_action_step;
    switch (player_lower_action_step) {
    case 0:
        if (-3.14159265f == actor->move_angle) actor->speed = 0.0f;
        switch (player_previous_lower_action) {
        case 10: case 13: case 14: case 15: case 18: case 21: case 22: case 23: break;
        default: actor->move_angle = 1.57079633f * direction; break;
        }
        player_target_speed = 1.2f * player_walk_speed_scale;
        player_lower_action_step++;
    case 1:
        if (actor->speed > player_target_speed) {
            actor->speed -= 5.0f * player_frame_seconds;
            actor->speed = actor->speed > player_target_speed ? actor->speed : player_target_speed;
        } else {
            actor->speed += 4.5f * player_frame_seconds;
            actor->speed = actor->speed > player_target_speed ? player_target_speed : actor->speed;
        }
        if (player_is_aiming_at_target && player_current_input->run_on) actor->applied_speed = 1.5f * actor->speed;
        else actor->applied_speed = actor->speed;
        if (actor->move_angle != 1.57079633f * direction) player_step_angle(&actor->move_angle, 1.57079633f * direction, 3.0f * player_frame_seconds);
        if (!player_is_aiming_at_target) {
            float scale = 1.9f * player_turn_speed_scale;
            float turn, input;
            /* The mode is assumed to be 0 or 1. */
            switch (player_current_input->dpad_is_idle) {
            case 0: turn = player_current_input->turn * scale; break;
            case 1: {
                float direction = player_current_input->turn;
                input = player_current_input->data[5];
                input = __s_abs(input);
                turn = scale * (direction * input);
                break;
            }
            }
            actor->turn_speed = turn;
        }
        break;
    }
}

void player_upper_sidestep(Entity *p, int unused2)
{
    extern unsigned char player_upper_action_step;
    int step = player_upper_action_step;
    switch (step) {
    case 0:
        player_upper_action_step = step + 1;
        /* fall through */
    case 1:
        player_update_quick_turn(p);
        break;
    }
}

void player_upper_run_common(Entity *p)
{
    extern unsigned char player_upper_action_step;
    int step = player_upper_action_step;
    switch (step) {
    case 0:
        player_upper_action_step = step + 1;
        /* fall through */
    case 1:
        player_update_quick_turn(p);
        break;
    }
    if (player_previous_upper_action == 0) character_set_slot_blend_speed(p, 1, 0x100);
}

void player_upper_run_slow(Entity *p) { player_upper_run_common(p); }

void player_upper_run(Entity *p) { player_upper_run_common(p); }

void player_upper_run_fast(Entity *p) { player_upper_run_common(p); }

void player_lower_run_sideways(Character *actor, int direction)
{
    extern unsigned char player_is_aiming_at_target;
    extern Control_14a5b0 *player_current_input;
    extern unsigned char player_lower_action_step;
    switch (player_lower_action_step) {
    case 0:
        if (-3.14159265f == actor->move_angle) actor->speed = 0.0f;
        switch (player_previous_lower_action) {
        case 10: case 13: case 14: case 15: case 18: case 21: case 22: case 23: break;
        default: actor->move_angle = 1.57079633f * direction; break;
        }
        if (player_is_below_half_tiredness()) actor->speed = actor->speed > 2.6f * player_run_speed_scale ? actor->speed : 2.6f * player_run_speed_scale;
        else actor->speed = actor->speed > 1.2f * player_walk_speed_scale ? actor->speed : 1.2f * player_walk_speed_scale;
        player_target_speed = 3.1f * player_run_speed_scale;
        player_lower_action_step++;
    case 1:
        if (player_current_input->input.keys[9] || player_current_input->input.keys[8]) {
            if (actor->speed > player_target_speed) {
                actor->speed -= 3.0f * player_frame_seconds;
                actor->speed = actor->speed > player_target_speed ? player_target_speed : actor->speed;
            } else {
                actor->speed += 1.5f * player_frame_seconds;
                actor->speed = actor->speed > player_target_speed ? player_target_speed : actor->speed;
            }
        } else player_stop_movement(actor);
        actor->applied_speed = actor->speed;
        if (actor->move_angle != 1.57079633f * direction) player_step_angle(&actor->move_angle, 1.57079633f * direction, 3.0f * player_frame_seconds);
        if (!player_is_aiming_at_target) {
            float scale = 2.4f * player_turn_speed_scale;
            float turn, input;
            /* The mode is assumed to be 0 or 1. */
            switch (player_current_input->dpad_is_idle) {
            case 0: turn = player_current_input->turn * scale; break;
            case 1: {
                float direction = player_current_input->turn;
                input = player_current_input->input.data[5];
                input = __s_abs(input);
                turn = scale * (direction * input);
                break;
            }
            }
            actor->turn_speed = turn;
        }
        break;
    }
}

void player_upper_run_sideways(Entity *p, int unused2)
{
    extern unsigned char player_upper_action_step;
    int step = player_upper_action_step;
    switch (step) {
    case 0:
        player_upper_action_step = step + 1;
        /* fall through */
    case 1:
        player_update_quick_turn(p);
        break;
    }
}

void player_upper_armed_forward(Entity *p)
{
    extern unsigned char player_upper_action_step;
    extern void character_set_slot_animation_speed(void *, int, short);
    int step = player_upper_action_step;
    switch (step) {
    case 0:
        player_upper_action_step = step + 1;
        /* fall through */
    case 1:
        player_update_aim_target((void *)p);
        player_update_quick_turn(p);
        character_set_slot_animation_speed((void *)p, 1, player_animation_speed_change);
        break;
    }
}

void player_lower_armed_sidestep(Character *actor, int direction)
{
    extern unsigned char player_is_aiming_at_target;
    extern Control *player_current_input;
    extern unsigned char player_lower_action_step;
    extern short *character_get_slot_animation_entry(Character *, int);
    extern void character_set_slot_animation_speed(void *, int, short);
    short *anim = character_get_slot_animation_entry(actor, 2);
    switch (player_lower_action_step) {
    case 0:
        if (-3.14159265f == actor->move_angle) actor->speed = 0.0f;
        switch (player_previous_lower_action) {
        case 10: case 13: case 14: case 15: case 18: case 21: case 22: case 23: break;
        default: actor->move_angle = 1.57079633f * direction; break;
        }
        player_target_speed = 1.1f * player_armed_speed_scale;
        player_lower_action_step++;
    case 1:
        if (actor->speed > player_target_speed) {
            actor->speed -= 5.0f * player_frame_seconds;
            actor->speed = actor->speed > player_target_speed ? actor->speed : player_target_speed;
        } else {
            actor->speed += 4.5f * player_frame_seconds;
            actor->speed = actor->speed > player_target_speed ? player_target_speed : actor->speed;
        }
        actor->applied_speed = actor->speed;
        if (player_current_input->run_on) {
            actor->applied_speed = 1.5f * actor->applied_speed > 1.5f * player_target_speed ? 1.5f * player_target_speed : 1.5f * actor->applied_speed;
        }
        player_animation_speed_change = -(anim[2] * (player_target_speed - actor->applied_speed)) / player_target_speed;
        character_set_slot_animation_speed((void *)actor, 2, player_animation_speed_change);
        if (actor->move_angle != 1.57079633f * direction) player_step_angle(&actor->move_angle, 1.57079633f * direction, 3.0f * player_frame_seconds);
        if (!player_is_aiming_at_target) {
            float scale = 1.9f * player_turn_speed_scale;
            float turn, input;
            /* The mode is assumed to be 0 or 1. */
            switch (player_current_input->dpad_is_idle) {
            case 0: turn = player_current_input->turn * scale; break;
            case 1: {
                float direction = player_current_input->turn;
                input = player_current_input->data[5];
                input = __s_abs(input);
                turn = scale * (direction * input);
                break;
            }
            }
            actor->turn_speed = turn;
        }
        break;
    }
}

void player_lower_armed_sidestep_camera(Character *actor, int unused2)
{
    extern Control_14ad70 *player_current_input;
    extern unsigned char player_lower_action_step;
    extern short *character_get_slot_animation_entry(Character *, int);
    extern void character_set_slot_animation_speed(void *, int, short);
    short *anim = character_get_slot_animation_entry(actor, 2);
    int phase = player_lower_action_step;
    switch (phase) {
    case 0:
        player_target_speed = 1.1f * player_armed_speed_scale;
        player_lower_action_step = phase + 1;
    case 1:
if (actor->speed > player_target_speed) {
                actor->speed -= 5.0f * player_frame_seconds;
                actor->speed = actor->speed > player_target_speed ? actor->speed : player_target_speed;
            } else {
                actor->speed += 4.5f * player_frame_seconds;
                actor->speed = actor->speed > player_target_speed ? player_target_speed : actor->speed;
            }
        actor->applied_speed = actor->speed;
        if (player_current_input->run_on) {
            actor->applied_speed = 1.5f * actor->applied_speed > 1.5f * player_target_speed ? 1.5f * player_target_speed : 1.5f * actor->applied_speed;
        }
        player_animation_speed_change = -(anim[2] * (player_target_speed - actor->applied_speed)) / player_target_speed;
        character_set_slot_animation_speed((void *)actor, 2, player_animation_speed_change);
        break;
    }
}

void player_upper_armed_sidestep(void *a0, int unused2) {
    extern unsigned char player_upper_action_step;
    switch (player_upper_action_step) {
    case 0:
        player_upper_action_step++;
    case 1:
        player_update_aim_target(a0);
        character_set_slot_animation_speed((void *)a0, 1, player_animation_speed_change);
        player_update_quick_turn((Entity *)a0);
        break;
    }
}

void player_upper_walk_backward(Entity *p)
{
    extern unsigned char player_upper_action_step;
    int step = player_upper_action_step;
    switch (step) {
    case 0:
        player_upper_action_step = step + 1;
        /* fall through */
    case 1:
        player_update_quick_turn(p);
        break;
    }
}

/* Signature provisional. */ void player_lower_run_backward(void *unused1) {}

void player_upper_run_backward(Entity *p)
{
    extern unsigned char player_upper_action_step;
    int step = player_upper_action_step;
    switch (step) {
    case 0:
        player_upper_action_step = step + 1;
        /* fall through */
    case 1:
        player_update_quick_turn(p);
        break;
    }
}

void player_upper_armed_backward(void *a0) {
    extern unsigned char player_upper_action_step;
    switch (player_upper_action_step) {
    case 0:
        player_upper_action_step++;
    case 1:
        player_update_aim_target(a0);
        character_set_slot_animation_speed((void *)a0, 1, player_animation_speed_change);
        player_update_quick_turn((Entity *)a0);
        break;
    }
}

void player_lower_quick_turn(Entity *a0, int a1) {
    extern unsigned char player_lower_action_step;
    extern char player_lower_action_mask[];
    switch (player_lower_action_step) {
    case 0:
        player_quick_turn_goal_heading = math_wrap_angle(a0->yaw - 3.1415927f);
        player_quick_turn_turned_angle = 0.0f;
        player_quick_turn_direction = (float)a1;
        player_lower_action_step++;
    case 1:
        player_stop_movement(a0);
        player_update_quick_turn(a0);
        if (player_quick_turn_turned_angle >= 3.1415927f) {
            flags_set_bits_64((unsigned long long *)player_lower_action_mask, 0x03fffce4);
            player_lower_action_step++;
        }
        break;
    case 2:
        break;
    }
}

void player_upper_quick_turn(void *unused1, int unused2)
{
    extern unsigned long long player_upper_action_mask;
    if (!(player_quick_turn_turned_angle < 3.1415927f)) {
        flags_set_bits_64(&player_upper_action_mask, 0x3fffce4);
    }
}

/* Turn toward the wanted view angle, relative to the actor's base heading. */
static inline void turnToView(Actor_14b250 *a)
{
    float angle = math_wrap_angle(player_ledge_heading - a->move_angle);
    float low = -3.1415927f;
    player_turn_angle_in_range(&a->rotation[1], angle, low, 3.1415927f, 10.0f);
}
void player_lower_ledge_balance(Actor_14b250 *a)
{
    extern unsigned long long player_upper_action_mask;
    extern Input *player_current_input;
    extern unsigned char player_lower_action_step;
    extern unsigned char player_action_substep;
    extern unsigned char player_is_reacting_to_damage;
    extern unsigned long long player_lower_action_mask;
    float heading;
    int action, phase;

    switch (player_lower_action_step) {
    case 0:
        player_reset_attack_state();
        if (!difficulty_can_be_hit_on_ledge()) player_set_invulnerable();
        player_stop_movement(a);
        if (!player_has_back_to_ledge) a->move_angle = 0;
        else a->move_angle = 3.1415927f;
        a->position[0] = player_ledge_edge_position;
        a->position[2] = player_ledge_edge_position_z;
        a->previous_position[0] = player_ledge_edge_position;
        a->previous_position[2] = player_ledge_edge_position_z;
        a->previous_position[1] = a->position[1];
        player_action_substep = 0;
        player_lower_action_step++;
        break;
    case 1:
        turnToView(a);
        if (!player_lower_has_action_flags(2)) {
            phase = player_action_substep;
            switch (phase) {
            case 0:
                player_action_substep = phase + 1;
                /* Continue with the first input check in the same frame. */
            case 1:
                action = 0;
                switch (option_get_control_type()) {
                case 0:
                    switch (player_has_back_to_ledge) {
                    case 0:
                        if (player_input_is_stick_flicked(8) || pad_is_action_on(0, 1, 8)) action = 1;
                        break;
                    case 1:
                        if (player_input_is_stick_flicked(2) || pad_is_action_on(0, 1, 16)) action = 1;
                        break;
                    }
                    break;
                case 1:
                    if (!(player_current_input->move_strength <= 0) &&
                        (pad_is_action_on(0, 1, 8) || pad_is_action_on(0, 1, 16) ||
                         pad_is_action_on(0, 1, 32) || pad_is_action_on(0, 1, 64) ||
                         player_input_is_stick_flicked(2) || player_input_is_stick_flicked(4) ||
                         player_input_is_stick_flicked(6) || player_input_is_stick_flicked(8))) {
                        switch (player_has_back_to_ledge) {
                        case 0:
                            heading = math_wrap_angle(a->rotation[1] - player_camera_headings[player_camera_heading_index]);
                            break;
                        case 1:
                            heading = math_wrap_angle((3.1415927f + a->rotation[1]) - player_camera_headings[player_camera_heading_index]);
                            break;
                        }
                        if (sh3_unary_abs(math_wrap_angle(player_current_input->move_angle - heading)) < 0.7853982f)
                            action = 1;
                    }
                    break;
                }
                if (player_is_reacting_to_damage) action = 2;
                if (action) {
                    player_action_substep = 0;
                    player_ledge_state = 5;
                    if (action == 2) {
                        flags_set_bits_64(&player_lower_action_mask, 0x40000000);
                        flags_set_bits_64(&player_upper_action_mask, 0x40000000);
                    }
                } else if (player_lower_has_action_flags(16)) {
                    player_action_substep = 0;
                    player_ledge_state = 4;
                } else {
                    return;
                }
                break;
            }
        }
        break;
    }
}

void player_upper_ledge_balance(int unused1) {}

void player_lower_ledge_recover(Obj14b *a0) {
    extern unsigned char player_lower_action_step;
    Info *s = character_get_animation_entry(a0);
    short f;
    switch (player_lower_action_step) {
    case 0:
        player_set_invulnerable();
        if (player_has_back_to_ledge == 0) {
            a0->move_angle = 3.1415927f;
        } else {
            a0->move_angle = 0.0f;
        }
        player_lower_action_step++;
        break;
    case 1:
        f = character_get_slot_animation_frame(a0, 2);
        if (player_lower_has_action_flags(2) == 0) {
            if (player_has_back_to_ledge == 0) {
                if (f < 4) s->f0b = 1;
                else s->f0b = 3;
            } else {
                if (f < 9) s->f0b = 1;
                else s->f0b = 3;
            }
            if (player_lower_has_action_flags(0x10)) {
                player_ledge_state = 0;
                switch (option_get_control_type()) {
                case 1: a0->move_angle = a0->f34; break;
                case 0: a0->move_angle = 0.0f; break;
                }
            }
        }
        break;
    }
}

void player_upper_ledge_recover(int unused1) {}

static inline void turn(float *yaw,float target,float rate,float lower,float upper)
{
    player_turn_angle_in_range(yaw,target,lower,upper,rate);
}
void player_lower_ledge_drop(Character *a)
{
    extern unsigned char player_lower_action_step;
    extern unsigned char player_action_substep;
    extern unsigned char player_weapon_animation_group;
    short frame;
    Anim *anim=character_get_animation_entry(a);
    switch(player_lower_action_step){
    case 0:
        player_reset_attack_state();
        player_set_invulnerable();
        player_ledge_drop_entry_speed=a->applied_speed;
        player_stop_movement(a);
        if(!player_has_back_to_ledge) a->move_angle=0;
        else a->move_angle=PI;
        a->position.v[0]=player_ledge_edge_position;
        a->position.v[2]=player_ledge_edge_position_z;
        a->previous_position.v[0]=player_ledge_edge_position;
        a->previous_position.v[2]=player_ledge_edge_position_z;
        a->previous_position.v[1]=a->position.v[1];
        player_action_substep=0;
        player_lower_action_step++;
        break;
    case 1:
        frame=character_get_slot_animation_frame(a,2);
        {
            float rate,lower;
            float angle=math_wrap_angle(player_ledge_heading-a->move_angle);
            turn(&a->rotation.v[1],angle,rate=10.0f,lower=-PI,PI);
        }
        if(player_room_number==105){
            if(frame>0) character_set_animation_speed(a,-360);
            if(frame>=6) character_pause_animation(a);
        }else{
            short limit=(player_has_back_to_ledge==0)?5:6;
            if(frame>=limit) character_set_animation_speed(a,-256);
        }
        if(a->position.v[1]>=a->ground_height-100.0f){
            short rate=(player_has_back_to_ledge==0)?640:512;
            character_set_animation_speed(a,rate);
        }
        if(!player_lower_has_action_flags(2)){
            switch(player_action_substep){
            case 0:
                if(frame<2){
                    character_set_animation_speed(a,(short)(384.0f*player_ledge_drop_entry_speed)*60/60);
                    a->speed=0;
                }else{
                    a->vertical_speed=-0.03f;
                    player_action_substep++;
                }
                break;
            case 1:
                if(frame<7 || a->position.v[1]<a->ground_height){
                    if(player_ledge_state){
                        if(player_room_number==105){
                            a->speed=0.4f+0.1f*player_ledge_drop_entry_speed;
                            a->vertical_speed+=0.7f*(9.8f*player_frame_seconds*player_frame_seconds);
                        }else{
                            a->speed=1.2f+0.3f*player_ledge_drop_entry_speed;
                            a->vertical_speed+=9.8f*player_frame_seconds*player_frame_seconds;
                        }
                    }
                }else{
                    if(!player_has_back_to_ledge) anim->mode=4;
                    else{
                        switch(player_weapon_animation_group){
                        case 0: case 2: anim->mode=1; break;
                        case 1: anim->mode=3; break;
                        }
                    }
                    player_ledge_state=0;
                    a->speed=0;
                    a->vertical_speed=0;
                }
                break;
            }
        }
        a->applied_speed=a->speed;
        break;
    }
}

void player_upper_ledge_drop(int unused1) {}

void player_fatal_fall_camera(Vector *target, int *target_id, Vector *position, int *mode, int *flags)
{
    Vector current, aim;

    player_get_position(&current);
    camera_get_eye_position(&aim);
    sh3_copy_quad(target, &aim);
    target->v[1] = player_fatal_fall_camera_height;
    *target_id = 0;
    sh3_copy_quad(position, &current);
    *mode = 0;
    *flags = 0;
}

#define clamp(value,lo,hi) ((value)<(lo)?(lo):((value)>(hi)?(hi):(value)))
void player_lower_fatal_fall(Character *a)
{
    extern unsigned char player_lower_action_step;
    extern unsigned char player_death_state;
    extern float player_no_tiredness_seconds;
    int landed;
    float height;
    short limit;
    switch(player_lower_action_step){
    case 0:
        player_death_state=2;
        if(!player_has_back_to_ledge){
            a->move_angle=0;
            player_fatal_fall_position_x=a->position.v[0]-250.0f*math_sin(a->rotation.v[1]);
            player_fatal_fall_start_height=a->position.v[1];
            player_fatal_fall_position_z=a->position.v[2]-250.0f*math_cos(a->rotation.v[1]);
            a->rotation.v[0]=-0.3f;
        }else{
            a->move_angle=PI;
            player_fatal_fall_position_x=a->position.v[0]+250.0f*math_sin(a->rotation.v[1]);
            player_fatal_fall_start_height=a->position.v[1];
            player_fatal_fall_position_z=a->position.v[2]+250.0f*math_cos(a->rotation.v[1]);
            a->rotation.v[0]=0.3f;
        }
        player_set_invulnerable();
        player_lower_action_step++;
        player_fatal_fall_camera_height=a->position.v[1]-1500.0f;
        camera_set_callback(player_fatal_fall_camera,(int)(5.0f*frame_time_get_rate()),0);
        break;
    case 1:
        landed=0;
        if(!player_has_back_to_ledge) a->rotation.v[0]-=1.5f*player_frame_seconds;
        else a->rotation.v[0]+=1.5f*player_frame_seconds;
        a->rotation.v[0]=clamp(a->rotation.v[0],-PI/2,PI/2);
        switch(player_room_number){
        case 94:
            if(!player_lower_has_action_flags(2)){
                if(!player_has_back_to_ledge){height=750;limit=5;}
                else{height=1000;limit=7;}
                if((short)character_get_animation_frame(a)>limit){
                    character_set_animation_speed(a,-768);
                    a->speed=0.1f;
                    a->applied_speed=0.1f;
                    a->vertical_speed=GRAVITY;
                }else{
                    a->speed=1;
                    a->applied_speed=1;
                    a->vertical_speed+=GRAVITY;
                }
            }
            if(a->position.v[1]>player_fatal_fall_start_height+height) landed=1;
            break;
        default:
            a->speed=0.5f;
            a->applied_speed=0.5f;
            a->vertical_speed+=GRAVITY;
            if(a->position.v[1]>15000.0f+player_fatal_fall_start_height) landed=1;
        }
        if(landed){
            result_add_damage(a->damage.health);
            a->damage.health=0;
            a->health_percent=0;
            player_death_state=3;
            player_struggle_gauge=0;
            player_no_tiredness_seconds=0;
            player_tiredness=player_max_tiredness;
        }
        break;
    }
}
#undef clamp

void player_upper_fatal_fall(int unused1) {}

void player_lower_wall_hit_common(void *object, unsigned parameter, unsigned threshold)
{
    extern unsigned char player_lower_action_step;
    extern Data *character_get_animation_entry(void *);
    short count;
    int phase = player_lower_action_step;
    switch (phase) {
    case 0:
        player_lower_action_step = phase + 1;
        break;
    case 1:
        if (player_low_wall_distance < 240.0f)
            player_stop_movement(object);
        if (!player_lower_has_action_flags(2)) {
            count = (short)character_get_animation_frame(object);
            if (7 < count)
                player_stop_movement(object);
            if ((unsigned short)threshold < count)
                character_get_animation_entry(object)->parameter = parameter;
            else
                character_get_animation_entry(object)->parameter = 0;
        } else {
            character_get_animation_entry(object)->parameter = 0;
        }
        break;
    }
}

void player_lower_wall_hit_front(State *state)
{
    float target = 0.0f;
    player_lower_wall_hit_common((void *)state, 3, 2);
    if (target != state->angle) {
        float multiplier = 3.0f;
        float step = player_frame_seconds;
        float speed = multiplier * step;
        player_step_angle(&state->angle, target, speed);
    }
}

void player_upper_wall_hit_front(int unused1) {}

void player_lower_wall_hit_right(State *state)
{
    float target = 1.5707964f;
    player_lower_wall_hit_common((void *)state, 3, 6);
    if (target != state->angle) {
        float multiplier = 3.0f;
        float step = player_frame_seconds;
        float speed = multiplier * step;
        player_step_angle(&state->angle, target, speed);
    }
}

void player_upper_wall_hit_right(int unused1) {}

void player_lower_wall_hit_left(State *state)
{
    float target = -1.5707964f;
    player_lower_wall_hit_common((void *)state, 1, 6);
    if (target != state->angle) {
        float multiplier = 3.0f;
        float step = player_frame_seconds;
        float speed = multiplier * step;
        player_step_angle(&state->angle, target, speed);
    }
}

void player_upper_wall_hit_left(int unused1) {}

/* SH3_RODATA 0x003bdb80 */
/* SH3_RODATA 0x003bdbe0 */
/* SH3_RODATA 0x003bdc10 */
void player_lower_damage(Character *a)
{
    extern Character *player_character;
    extern Byte player_lower_action_step;
    extern Byte player_action_substep;
    extern Byte player_death_state;
    extern Byte player_is_reacting_to_damage;
    extern Byte player_weapon_animation_group;
    extern int player_lower_action_flags;
    extern int player_upper_action_flags;
    extern int player_no_tiredness_seconds;
    extern unsigned long long player_lower_action_mask;
    extern unsigned long long player_upper_action_mask;
    extern Anim_14c3d0 *character_get_slot_animation_entry(Character *,int);
    short frame;
    switch(player_lower_action_step){
    case 0:
        if(player_death_state)player_set_invulnerable();
        player_reset_attack_state();
        player_damage_attack_id=player_character->damage.attack;
        player_is_reacting_to_damage=1;
        a->move_angle=math_wrap_angle(math_atan2_xy(a->damage.direction.v[2],a->damage.direction.v[0])-a->rotation.v[1]);
        if(player_damage_attack_id!=201){
            float length=sh3_length_xz(&a->damage.direction.v[0]);
            a->damage.force*=length;
        }
        player_action_substep=0;
        a->speed=0;
        a->applied_speed=0;
        player_lower_action_step++;
        break;
    case 1:
        if(!a->damage.hit_count)player_set_invulnerable();
        switch(player_damage_reaction){
        case 6: player_is_damage_immune=0; player_action_substep=5; break;
        case 5: case 12:
            player_action_substep=4;
            player_struggle_gauge=difficulty_get_struggle_gauge(player_damage_attack_id);
            player_slide_from_knockback((Character *)a,20);
            break;
        case 7:player_action_substep=6; break;
        case 9:player_struggle_gauge=difficulty_get_struggle_gauge(player_damage_attack_id); player_action_substep=1; break;
        case 10:player_action_substep=2; break;
        case 8:player_action_substep=7; break;
        case 11:player_action_substep=3; break;
        case 13: case 14:player_action_substep=8; break;
        case 1: case 3:player_slide_from_knockback((Character *)a,5);break;
        case 2: case 4:player_slide_from_knockback((Character *)a,3);break;
        case 0:case 15:case 16:case 17:break;
        }
        switch(player_action_substep){
        case 1: case 6:
            if(player_lower_has_action_flags(16)){
                flags_set_bits(&player_lower_action_flags,1);
                flags_set_bits(&player_upper_action_flags,1);
            }
            break;
        case 4:
            if(player_lower_has_action_flags(16)){
                flags_set_bits(&player_lower_action_flags,1);
                flags_set_bits(&player_upper_action_flags,1);
            }else (*(int *)&player_character->status_flags)|=16;
            break;
        case 2: case 5:
            if(player_is_reacting_to_damage && player_action_substep==5){
                flags_set_bits(&player_lower_action_flags,1);
                flags_set_bits(&player_upper_action_flags,1);
                player_struggle_gauge*=0.5f;
            }
            if(player_struggle_free()&&!player_is_held_by_attacker){
                (*(int *)&player_character->status_flags)&=~8;
                player_set_invulnerable();
                flags_set_bits(&player_lower_action_flags,1);
                flags_set_bits(&player_upper_action_flags,1);
            }
            flags_set_bits_64(&player_lower_action_mask,16LL<<32);
            flags_set_bits_64(&player_upper_action_mask,16LL<<32);
            break;
        case 8:
            if(player_lower_has_action_flags(16)){
                player_no_tiredness_seconds=0;
                player_death_state=3;
                player_is_reacting_to_damage=0;
                player_tiredness=player_max_tiredness;
            }
            break;
        case 0:case 3:case 7:case 9:break;
        }
        frame=character_get_slot_animation_frame(a,2);
        switch(player_lower_clip_id){
        case 504: case 505: case 506: case 507: case 509: case 510: case 511:
        case 516: case 522: case 523: case 524: case 525: case 526: case 527:{
            int i=0;
            Anim_14c3d0 *anim=character_get_slot_animation_entry(a,2);
            Table table=player_damage_clip_mode_table;

            while(player_lower_clip_id!=table.item[i].id)i++;

            if(frame<table.item[i].track[player_weapon_animation_group].time[0])anim->mode=table.item[i].track[player_weapon_animation_group].mode[0];
            else if(frame<table.item[i].track[player_weapon_animation_group].time[1])anim->mode=table.item[i].track[player_weapon_animation_group].mode[1];
            else if(frame<table.item[i].track[player_weapon_animation_group].time[2])anim->mode=table.item[i].track[player_weapon_animation_group].mode[2];
            else anim->mode=table.item[i].track[player_weapon_animation_group].mode[3];
            break;
        }
        case 518:case 520:{
            Vector v=player_grab_front_offset;
            player_align_to_attacker((Vec3 *)&v,1,10);
            break;
        }
        case 519:case 521:{
            Vector v=player_grab_back_offset;
            player_align_to_attacker((Vec3 *)&v,0,10);
            break;
        }
        }
        a->applied_speed=a->speed;
        return;
    }
}

void player_upper_damage(void *unused1) {}

void player_lower_death(Character *a) { player_lower_damage(a); }

void player_upper_death(void *x) { player_upper_damage(x); }

void player_lower_attack(void *motion)
{
    extern unsigned char player_lower_action_step;
    extern unsigned char player_action_substep;
    extern unsigned long long player_lower_late_action_mask;
    int phase = player_lower_action_step;
    switch (phase) {
    case 0:
        player_lower_action_step = phase + 1;
        break;
    case 1:
        player_stop_movement(motion);
        if (!player_lower_has_action_flags(2)) {
            switch (player_action_substep) {
            case 5:
            case 6:
            case 7:
            case 8:
                flags_set_bits_64(&player_lower_late_action_mask, 0x2000000300ULL);
                break;
            case 9:
                break;
            }
        }
        break;
    }
}

/* SH3_RODATA 0x003bdc60 */
/* SH3_RODATA 0x003bdca0 */
void player_upper_attack(void *actor)
{
    extern Byte player_upper_action_step;
    extern Byte player_action_substep;
    extern Byte player_weapon_type;
    extern Byte player_is_aiming_at_target;
    extern signed char *player_current_input;
    extern int player_upper_action_flags;
    extern int player_lower_action_flags;
    extern Flags player_lower_action_mask;
    extern Flags player_lower_late_action_mask;
    extern ID player_attack_id;
    extern Anim_14ca70 *character_get_slot_animation_entry(void *,int);
    Anim_14ca70 *anim=character_get_slot_animation_entry(actor,1);
    float speed, scale;
    short offset;
    switch(player_upper_action_step){
    case 0:
        player_weapon_was_empty_at_attack=0;
        player_was_hit_while_guarding=0;
        player_attack_tiredness_was_added=0;
        player_attack_contact_state=0;
        switch(TYPE){
        case 0: case 9: case 10: case 13: case 14: case 17: case 18:
            game_data_set_extra_weapon_used();
            break;
        }
        battle_clear_hit(actor);
        player_attack_has_hit=0;
        battle_reset_shot_count();
        if(!player_battle_target_alt) player_select_battle_target();
        STEP=0;
        player_attack_target_state=1;
        player_upper_action_step++;
        /* fall through */
    case 1:
        if(!battle_can_keep_target()){
            player_battle_target_alt=0;
            player_is_aiming_at_target=0;
        }
        player_face_battle_target(0);
        if(!STEP){
            battle_attack_clear(actor,0);
            battle_queue_attack(actor, TYPE, player_attack_id, 0);
            switch(TYPE){
            case 1: case 15: case 2: case 3: case 16: case 17: case 18:
                STEP=1;
                break;
            case 7:
                battle_queue_attack(actor, TYPE, (ID)(player_attack_id+3), 0);
                STEP=2;
                break;
            case 10: STEP=2; break;
            case 8:
                if(player_weapon_loaded_rounds) STEP=2;
                else STEP=1;
                break;
            case 0:
                STEP=10;
                player_weapon_loaded_rounds=1;
                break;
            default: STEP=2;
            }
            if(!player_weapon_loaded_rounds){
                player_weapon_was_empty_at_attack=1;
                player_attack_target_state=-1;
                STEP=4;
            }
        }else if(!player_upper_has_action_flags(2)){
            switch(STEP){
            case 1: case 4:
                battle_queue_attack(actor, TYPE, player_attack_id, 0);
                if(player_is_holding_fire() && STEP==1){
                    player_upper_action_step=0;
                    player_previous_upper_action=player_upper_action;
                    flags_set_bits(&player_upper_action_flags,1);
                    if(player_lower_action==37){
                        player_previous_lower_action=player_lower_action;
                        flags_set_bits(&player_lower_action_flags,1);
                    }
                }else if(player_upper_has_action_flags(16)){
                    player_attack_has_hit=0;
                    flags_set_bits_64(&player_upper_late_action_mask,0x2000000300ULL);
                    if(player_lower_action==37) flags_set_bits_64(&player_lower_action_mask,0x2000000300ULL);
                }
                break;
            case 3:
                player_attack_contact_state=0;
                player_attack_tiredness_was_added=0;
                battle_clear_hit(actor);
                player_attack_has_hit=0;
                STEP=2;
                /* fall through */
            case 2:
                if(player_is_attack_stopped_by_hit()){
                    player_attack_has_hit=0;
                    STEP=5;
                    QUEUE();
                }else{
                    battle_attack_clear(actor,0);
                    battle_queue_attack(actor, TYPE, player_attack_id, 0);
                    switch(TYPE){
                    case 7: battle_queue_attack(actor, TYPE, (ID)(player_attack_id+3), 0); break;
                    }
                }
                if(player_upper_has_action_flags(16)){
                    if(player_queued_attack_kind && player_melee_chain_step<2){
                        STEP=3;
                        player_melee_chain_step++;
                        if(player_melee_swing_side==1) player_melee_swing_side=-1;
                        else player_melee_swing_side=1;
                        player_attack_id=player_weapon_get_attack_id(TYPE,*(volatile Byte *)&player_queued_attack_kind,1);
                        player_queued_attack_kind=0;
                        QUEUE();
                    }else if(player_attack_kind!=4 || TYPE==7){
                        STEP=9;
                    }else{
                        STEP=6;
                        QUEUE();
                    }
                }else if(player_attack_kind==4 && TYPE!=7 && TYPE!=8 &&
                         (difficulty_can_attack_without_ready() || player_current_input[47])){
                    player_select_attack_kind(actor,1);
                }
                break;
            case 5: case 6:
                STEP+=2;
                /* fall through */
            case 9:
                player_attack_kind=0;
                player_queued_attack_kind=0;
                flags_set_bits_64(&player_upper_late_action_mask,0x2000000300ULL);
                if(player_lower_action==37) flags_set_bits_64(&player_lower_late_action_mask,0x2000000300ULL);
                /* fall through */
            case 8:
                if(TYPE==8){
                    ID id;
                    battle_attack_clear(actor,0);
                    id=(player_attack_id=39);
                    battle_queue_attack(actor, TYPE, id, 0);
                }
                break;
            case 10:
                if(player_upper_has_action_flags(16)){
                    STEP=11;
                    if(STOP) STEP=12;
                    QUEUE();
                }
                {
                    short frame=character_get_slot_animation_frame(actor,1),threshold=0;
                    switch(anim->id){
                    case 209: threshold=25; break;
                    case 210: threshold=22; break;
                    case 211: threshold=23; break;
                    }
                    if(frame>=threshold) special_weapon_start_attack(player_special_weapon_mode,player_attack_kind);
                }
                break;
            case 11:
                if(STOP){
                    STEP=12;
                    QUEUE();
                }
                break;
            case 12:
                if(player_upper_has_action_flags(16)) STEP=6;
                {
                    short frame=character_get_slot_animation_frame(actor,1),threshold=0;
                    switch(anim->id){
                    case 209: case 210: threshold=9; break;
                    case 211: threshold=8; break;
                    }
                    if(frame>=threshold) special_weapon_stop_attack();
                }
                break;
            }
        }
        break;
    }
    speed=scale=1.0f;
    if(STEP!=4) scale=player_attack_speed_scale;
    speed*=scale;
    if(player_tiredness>=0.9f*player_max_tiredness){
        switch(TYPE){
        case 1: case 15: speed*=0.95f; break;
        case 2: speed*=0.95f; break;
        case 4: speed*=0.85f; break;
        case 5: case 13: case 14: speed*=0.8f; break;
        case 6: case 9: speed*=0.85f; break;
        case 7: speed*=0.75f; break;
        case 8: speed*=0.95f; break;
        }
    }
    switch(player_attack_has_hit){
    case 0: break;
    default:
        switch(TYPE){
        case 8: case 4: speed*=0.45f; break;
        case 5: case 13: case 14: case 6: speed*=0.35f; break;
        case 7: speed*=0.25f; break;
        default: return;
        }
    }
    offset=-(int)(anim->speed*(1.0f-speed));
    character_set_slot_animation_speed((void *)actor, 1, offset);
    if(player_lower_action==37){
        player_animation_speed_change=offset;
        character_set_slot_animation_speed((void *)actor, 2, offset);
    }
}

void player_lower_guard_hit(char *a0) {
    switch (player_lower_action_step) {
    case 0:
        player_reset_attack_state();
        player_is_damage_immune = 1;
        player_invulnerability_seconds = 1.5f;
        *(float *)(a0 + 0x110) = math_wrap_angle(math_atan2_xy(*(float *)(a0 + 0x168), *(float *)(a0 + 0x160)) - *(float *)(a0 + 0x34));
        *(int *)(a0 + 0x104) = 0;
        *(int *)(a0 + 0x108) = 0;
        player_lower_action_step++;
        break;
    case 1:
        player_slide_from_knockback((Character *)a0, 2);
        break;
    }
}

void player_upper_guard_hit(int unused1) {}

void player_lower_place_bait(void *a0) {
    extern unsigned char player_lower_action_step;
    switch (player_lower_action_step) {
    case 0:
        player_clear_event_action();
        player_lower_action_step++;
        break;
    case 1:
        player_stop_movement(a0);
        if (character_get_animation_frame((void *)a0) >= 9) {
            bait_place_from_hand();
            inventory_consume_item(0x15);
            player_lower_action_step++;
        }
        break;
    case 2:
        break;
    }
}

void player_upper_place_bait(int unused1) {}

/* SH3_RODATA 0x003bdce0 */
/* SH3_RODATA 0x003bdd00 */
/* SH3_RODATA 0x003bdd20 */
static inline float landingHeight(void)
{
    return (player_ladder_info_height-114.0f)-150.0f*(player_ladder_rung_count-7);
}
static inline void approachHeight(Character *actor,float home,float offset,float speed)
{
    player_step_value(&actor->position.v[1],home-offset,speed*player_frame_seconds);
}
void player_lower_event_action(Character *actor)
{
    extern unsigned char player_lower_action_step;
    extern unsigned char player_action_substep;
    extern Controls *player_current_input;
    extern unsigned player_upper_action_flags;
    extern unsigned player_lower_action_flags;
    extern State_14d850 *character_get_animation_entry(Character *);
    State_14d850 *state=character_get_animation_entry(actor);
    int timer;
    float sine,cosine,xOffset,zOffset,startX,startZ,heading,baseX,baseZ,radius;
    const Vector *points;
    Vector pointA,pointB;
    Vector *secondPoint;
    float dx,dz,home,drop;

    switch (player_lower_action_step) {
    case 0:
        player_reset_attack_state();
        (*(int *)&actor->speed)=0;
        (*(int *)&actor->applied_speed)=0;
        player_input_clear();
        switch (player_event_action) {
        case 14:
            player_death_scene_state=1;
            if (player_has_back_to_ledge==0)
                actor->rotation.v[1]=math_wrap_angle(3.1415927f+actor->rotation.v[1]);
            break;
        case 7: {
            const AlignedZone *initial;
            AlignedZone *snapshot;
            player_climb_push_cylinder.fields.valid=1;
            player_climb_push_cylinder.fields.count=4;
            player_climb_push_cylinder.fields.kind=3;
            player_climb_push_cylinder.fields.x=actor->position.v[0]+300.0f*math_sin(actor->rotation.v[1]);
            player_climb_push_cylinder.fields.y=actor->position.v[1]-600.0f;
            player_climb_push_cylinder.fields.z=actor->position.v[2]+300.0f*math_cos(actor->rotation.v[1]);
            player_climb_push_cylinder.fields.floor=actor->position.v[1]-1100.0f;
            player_climb_push_cylinder.fields.scale=250.0f;
            initial=(const AlignedZone *)(unsigned)&player_climb_push_cylinder;
            snapshot=(AlignedZone *)(unsigned)&player_climb_hit_cylinder;
            *snapshot=*initial;
            player_climb_hit_cylinder_radius=0;
            if (collision_body_overlaps_any(actor,&initial->fields))
                player_climb_has_room=0;
            else
                player_climb_has_room=1;
            if (player_climb_has_room)
                player_set_invulnerable();
            player_event_start_height=actor->position.v[1];
            points=event_get_trigger_edge();
            sh3_copy_quad(&pointA,&points[0]);
            secondPoint=(Vector *)(unsigned)&pointB;
            sh3_copy_quad(secondPoint,&points[1]);
            dx=pointA.v[0]-secondPoint->v[0];
            dz=pointA.v[2]-pointB.v[2];
            actor->move_angle=math_wrap_angle(math_atan2_xy(dz,dx)-1.5707964f);
            break;
        }
        case 8:
            player_set_invulnerable();
            player_ledge_state=0;
            player_action_substep=0;
            sine=math_sin(player_ladder_info_heading);
            cosine=math_cos(player_ladder_info_heading);
            baseX=player_ladder_info_x;
            xOffset=20.0f*cosine;
            radius=151.25f;
            baseZ=player_ladder_info_z;
            zOffset=20.0f*sine;
            startX=(baseX+xOffset)+radius*sine;
            startZ=(baseZ-zOffset)+radius*cosine;
            player_ladder_climb_position=startX;
            player_ladder_climb_position_z=startZ;
            if (!(actor->position.v[1]<=player_ladder_info_height-150.0f*(player_ladder_rung_count/2))) {
                player_event_action=9;
                player_ladder_heading=math_wrap_angle(3.1415927f+player_ladder_info_heading);
                player_ladder_hold_position=211.25f*sine+(player_ladder_info_x+xOffset);
                player_ladder_hold_position_z=211.25f*cosine+(player_ladder_info_z-zOffset);
            } else {
                heading=*&player_ladder_info_heading;
                *(volatile unsigned short *)&player_event_action=10;
                baseX=player_ladder_info_x;
                radius=191.25f;
                startX=radius*sine+(baseX+xOffset);
                baseZ=player_ladder_info_z;
                startZ=radius*cosine+(baseZ-zOffset);
                player_ladder_heading=heading;
                player_ladder_hold_position=startX;
                player_ladder_hold_position_z=startZ;
            }
            player_event_start_height=actor->position.v[1];
            actor->scale_y=1.02f;
            break;
        }
        ++player_lower_action_step;
        break;
    case 1:
        switch (player_event_action) {
        case 14:
            player_death_scene_state=0;
            if (player_lower_has_action_flags(16))
                player_death_scene_state=2;
            break;
        case 7:
            if (player_climb_has_room) {
                collision_add_body(&player_climb_push_cylinder.fields,&player_climb_hit_cylinder.fields,actor,player_body_collision_noop,0);
                player_turn_angle_in_range(&actor->rotation.v[1],actor->move_angle,-3.1415927f,3.1415927f,10.0f);
                if (!player_lower_has_action_flags(2)) {
                    timer=(unsigned short)character_get_animation_frame(actor);
                    if (timer>=20)
                        character_get_animation_entry(actor)->mode=1;
                    else if (timer>=15)
                        character_get_animation_entry(actor)->mode=3;
                    else if (timer>=10) {
                        player_step_value(&actor->position.v[1],player_event_start_height-500.0f,100.0f*player_frame_seconds);
                        character_get_animation_entry(actor)->mode=1;
                    } else if (timer>=5) {
                        character_set_animation_speed(actor,-256);
                        if (timer>=9) {
                            player_step_value(&actor->position.v[1],player_event_start_height-500.0f,610.0f*player_frame_seconds);
                            character_get_animation_entry(actor)->mode=0;
                        } else if (timer>=8) {
                            approachHeight(actor,home=player_event_start_height,500.0f,730.0f);
                            character_get_animation_entry(actor)->mode=0;
                        } else {
                            approachHeight(actor,home=player_event_start_height,500.0f,40.0f);
                            character_get_animation_entry(actor)->mode=5;
                        }
                    } else if (timer>=3) {
                        approachHeight(actor,home=player_event_start_height,drop=500.0f,70.0f);
                        character_get_animation_entry(actor)->mode=0;
                    } else {
                        character_get_animation_entry(actor)->mode=3;
                    }
                    if (1<timer && 11>=timer) {
                        actor->position.v[0]+=3.75f*math_sin(actor->rotation.v[1]);
                        actor->position.v[2]+=3.75f*math_cos(actor->rotation.v[1]);
                    }
                }
            } else if (!player_lower_has_action_flags(2) && (unsigned short)character_get_animation_frame(actor)>=2) {
                player_clear_event_action();
                event_request_cancel();
            }
            /* fall through */
        case 4:
        case 6:
        case 11:
        case 15:
            if (player_lower_has_action_flags(16))
                player_clear_event_action();
            break;
        case 10:
            switch (player_action_substep) {
            case 0:
                if (player_lower_has_action_flags(16)) {
                    player_action_substep=1;
                    state->mode=0;
                    player_ladder_rung=player_ladder_rung_count-1;
                    actor->position.v[0]=player_ladder_climb_position;
                    actor->position.v[1]=landingHeight();
                    actor->position.v[2]=player_ladder_climb_position_z;
                    actor->rotation.v[1]=player_ladder_heading;
                    break;
                }

                timer=(unsigned short)character_get_animation_frame(actor);
                if (timer<2) {
                    character_set_animation_speed(actor,-64);
                    player_step_value(&actor->position.v[0],player_ladder_info_x,200.0f*player_frame_seconds);
                    player_step_value(&actor->position.v[2],player_ladder_info_z,200.0f*player_frame_seconds);
                    player_turn_angle_in_range(&actor->rotation.v[1],player_ladder_heading,-3.1415927f,3.1415927f,400.0f*player_frame_seconds);
                } else {
                    player_step_value(&actor->position.v[0],player_ladder_climb_position,120.0f*player_frame_seconds);
                    player_step_value(&actor->position.v[2],player_ladder_climb_position_z,120.0f*player_frame_seconds);
                    player_step_value(&actor->position.v[1],landingHeight(),20.0f*player_frame_seconds);
                }

                if (timer<2)
                    state->mode=0;
                else if (timer<11)
                    state->mode=0;
                else if (timer<14)
                    state->mode=8;
                else if (timer<16)
                    state->mode=6;
                else if (timer<17) {
                    player_step_value(&actor->position.v[1],landingHeight(),60.0f*player_frame_seconds);
                    state->mode=0;
                } else if (timer<19)
                    state->mode=8;
                else if (timer<22)
                    state->mode=6;
                else if (timer<23) {
                    player_step_value(&actor->position.v[1],landingHeight(),60.0f*player_frame_seconds);
                    state->mode=0;
                } else if (timer<26)
                    state->mode=8;
                else {
                    player_step_value(&actor->position.v[1],landingHeight(),50.0f*player_frame_seconds);
                    state->mode=6;
                }
                break;
            case 1:
                if (player_current_input->dpad_up || player_current_input->left_stick_y<-0.4f) {
                    flags_set_bits(&player_lower_action_flags,1);
                    flags_set_bits(&player_upper_action_flags,1);
                    if (player_ladder_rung==player_ladder_rung_count-1)
                        player_action_substep=5;
                    else
                        player_action_substep=3;
                    if (actor->rotation.v[1]==player_ladder_heading)
                        actor->rotation.v[1]=math_wrap_angle(3.1415927f+actor->rotation.v[1]);
                }

                if (player_current_input->dpad_down || !(player_current_input->left_stick_y<=0.4f)) {
                    flags_set_bits(&player_lower_action_flags,1);
                    flags_set_bits(&player_upper_action_flags,1);
                    if (player_ladder_rung==6)
                        player_action_substep=6;
                    else
                        player_action_substep=4;
                    if (actor->rotation.v[1]==player_ladder_heading)
                        actor->rotation.v[1]=math_wrap_angle(3.1415927f+actor->rotation.v[1]);
                }
                sh3_copy_quad(&player_ladder_hold_position,&actor->position.v[0]);
                break;
            case 3:
                timer=(unsigned short)character_get_animation_frame(actor);
                if (timer>=10 && timer<18)
                    state->mode=7;
                else if (timer<8)
                    state->mode=5;
                else
                    state->mode=0;
                if (player_lower_has_action_flags(16)) {
                    player_action_substep=1;
                    actor->position.v[1]=player_ladder_hold_position_y-300.0f;
                    player_ladder_rung+=2;
                }
                break;
            case 4:
                timer=(unsigned short)character_get_animation_frame(actor);
                if (timer>=9 && timer<18)
                    state->mode=6;
                else if (timer<8)
                    state->mode=8;
                else
                    state->mode=0;
                if (player_lower_has_action_flags(16)) {
                    player_action_substep=1;
                    actor->position.v[1]=300.0f+player_ladder_hold_position_y;
                    player_ladder_rung-=2;
                }
                break;
            case 5:
                player_step_value(&actor->scale_y,1.0f,player_frame_seconds);
                if (player_lower_has_action_flags(16)) {
                    actor->position.v[1]=player_ladder_info_height-150.0f*player_ladder_rung_count;
                    actor->scale_y=1.0f;
                    player_clear_event_action();
                    break;
                }
                timer=(unsigned short)character_get_animation_frame(actor);
                if (timer<4)
                    state->mode=5;
                else if (timer<10)
                    state->mode=7;
                else if (timer<14)
                    state->mode=5;
                else if (timer<18)
                    state->mode=7;
                else if (timer<22)
                    state->mode=5;
                else {
                    if (timer<24)
                        state->mode=1;
                    else
                        state->mode=3;
                    player_step_value(&actor->position.v[1],player_ladder_info_height-150.0f*player_ladder_rung_count,1000.0f*player_frame_seconds);
                }
                if (1<timer && 2>=timer) {
                    actor->position.v[0]+=-10.0f*math_sin(actor->rotation.v[1]);
                    actor->position.v[2]+=-10.0f*math_cos(actor->rotation.v[1]);
                    break;
                }
                if (8<timer && 14>=timer) {
                    actor->position.v[0]+=4.0f*math_sin(actor->rotation.v[1]);
                    actor->position.v[2]+=4.0f*math_cos(actor->rotation.v[1]);
                    break;
                }
                if (21<timer && 26>=timer) {
                    actor->position.v[0]+=12.0f*math_sin(actor->rotation.v[1]);
                    actor->position.v[2]+=12.0f*math_cos(actor->rotation.v[1]);
                }
                break;
            case 6:
                player_step_value(&actor->scale_y,1.0f,player_frame_seconds);
                if (player_lower_has_action_flags(16)) {
                    actor->position.v[1]=player_ladder_info_height;
                    actor->scale_y=1.0f;
                    player_clear_event_action();
                } else if ((unsigned short)character_get_animation_frame(actor)<8) {
                    state->mode=8;
                } else {
                    state->mode=2;
                }
                break;
            }
            break;
        case 9:
            switch (player_action_substep) {
            case 0:
                if (player_lower_has_action_flags(16)) {
                    player_action_substep=1;
                    player_ladder_rung=6;
                    actor->position.v[0]=player_ladder_climb_position;
                    actor->position.v[2]=player_ladder_climb_position_z;
                    actor->rotation.v[1]=player_ladder_heading;
                    break;
                }
                timer=(unsigned short)character_get_animation_frame(actor);
                if (timer<2) {
                    character_set_animation_speed(actor,-512);
                    player_step_value(&actor->position.v[0],player_ladder_hold_position,350.0f*player_frame_seconds);
                    player_step_value(&actor->position.v[2],player_ladder_hold_position_z,350.0f*player_frame_seconds);
                    player_turn_angle_in_range(&actor->rotation.v[1],player_ladder_heading,-3.1415927f,3.1415927f,400.0f*player_frame_seconds);
                    state->mode=0;
                } else {
                    if (timer<6)
                        state->mode=1;
                    else
                        state->mode=7;
                    player_step_value(&actor->position.v[0],player_ladder_climb_position,150.0f*player_frame_seconds);
                    player_step_value(&actor->position.v[2],player_ladder_climb_position_z,150.0f*player_frame_seconds);
                }
                if (player_room_number==98 && timer<6)
                    player_step_value(&actor->position.v[1],player_event_start_height-25.0f,70.0f*player_frame_seconds);
                break;
            case 1:
                if (player_current_input->dpad_up || player_current_input->left_stick_y<-0.4f) {
                    flags_set_bits(&player_lower_action_flags,1);
                    flags_set_bits(&player_upper_action_flags,1);
                    if (player_ladder_rung==player_ladder_rung_count-1)
                        player_action_substep=5;
                    else
                        player_action_substep=3;
                }

                if (player_current_input->dpad_down || !(player_current_input->left_stick_y<=0.4f)) {
                    flags_set_bits(&player_lower_action_flags,1);
                    flags_set_bits(&player_upper_action_flags,1);
                    if (player_ladder_rung==6)
                        player_action_substep=6;
                    else
                        player_action_substep=4;
                }
                sh3_copy_quad(&player_ladder_hold_position,&actor->position.v[0]);
                break;
            case 3:
                timer=(unsigned short)character_get_animation_frame(actor);
                if (timer>=10 && timer<18)
                    state->mode=7;
                else if (timer<8)
                    state->mode=5;
                else
                    state->mode=0;
                if (player_lower_has_action_flags(16)) {
                    player_action_substep=1;
                    actor->position.v[1]=player_ladder_hold_position_y-300.0f;
                    player_ladder_rung+=2;
                }
                break;
            case 4:
                timer=(unsigned short)character_get_animation_frame(actor);
                if (timer>=9 && timer<18)
                    state->mode=6;
                else if (timer<8)
                    state->mode=8;
                else
                    state->mode=0;
                if (player_lower_has_action_flags(16)) {
                    player_action_substep=1;
                    actor->position.v[1]=300.0f+player_ladder_hold_position_y;
                    player_ladder_rung-=2;
                }
                break;
            case 5:
                player_step_value(&actor->scale_y,1.0f,player_frame_seconds);
                if (player_lower_has_action_flags(16)) {
                    actor->position.v[1]=player_event_start_height-150.0f*player_ladder_rung_count;
                    actor->scale_y=1.0f;
                    player_clear_event_action();
                    break;
                }
                timer=(unsigned short)character_get_animation_frame(actor);
                if (timer<4)
                    state->mode=5;
                else if (timer<10)
                    state->mode=7;
                else if (timer<14)
                    state->mode=5;
                else if (timer<18)
                    state->mode=7;
                else if (timer<22)
                    state->mode=5;
                else {
                    if (timer<24)
                        state->mode=1;
                    else
                        state->mode=3;
                    player_step_value(&actor->position.v[1],player_event_start_height-150.0f*player_ladder_rung_count,1000.0f*player_frame_seconds);
                }
                if (1<timer && 2>=timer) {
                    actor->position.v[0]+=-10.0f*math_sin(actor->rotation.v[1]);
                    actor->position.v[2]+=-10.0f*math_cos(actor->rotation.v[1]);
                    break;
                }
                if (8<timer && 14>=timer) {
                    actor->position.v[0]+=4.0f*math_sin(actor->rotation.v[1]);
                    actor->position.v[2]+=4.0f*math_cos(actor->rotation.v[1]);
                    break;
                }
                if (21<timer && 26>=timer) {
                    actor->position.v[0]+=12.0f*math_sin(actor->rotation.v[1]);
                    actor->position.v[2]+=12.0f*math_cos(actor->rotation.v[1]);
                }
                break;
            case 6:
                player_step_value(&actor->scale_y,1.0f,player_frame_seconds);
                if (player_lower_has_action_flags(16)) {
                    actor->position.v[1]=player_ladder_info_height;
                    actor->scale_y=1.0f;
                    player_clear_event_action();
                } else if ((unsigned short)character_get_animation_frame(actor)<8) {
                    state->mode=8;
                } else {
                    state->mode=2;
                }
                break;
            }
            break;
        }
        break;
    }
}

void player_upper_event_action(int unused1) {}

void player_lower_special_idle(Obj_14f000 *a0) {
    extern unsigned char player_lower_action_step;
    extern unsigned char player_weapon_type;
    extern int player_lower_action_flags;
    extern int player_upper_action_flags;
    float pos[4];
    float angle, limit;
    switch (player_lower_action_step) {
    case 0:
        if (player_weapon_type == 0 && player_has_target_candidates == 0 && !(player_idle_seconds < 600.0f)) {
            scene_get_eye_position(pos);
            angle = math_wrap_angle(math_atan2_xy(a0->f28 - pos[2], a0->f20 - pos[0]) - a0->f34);
            limit = 0.31415927f;
            angle = sh3_unary_abs(angle);
            if (angle < limit) {
                flags_set_bits(&player_lower_action_flags, 1);
                flags_set_bits(&player_upper_action_flags, 1);
                player_lower_action_step++;
            }
        }
        break;
    case 1:
        if (player_lower_has_action_flags(0x10) != 0) {
            flags_set_bits(&player_lower_action_flags, 1);
            flags_set_bits(&player_upper_action_flags, 1);
            player_lower_action_step++;
        }
        break;
    case 2:
        break;
    }
}

void player_upper_special_idle(int unused1) {}

void player_lower_guard_raise(void *a0) {
    extern unsigned char player_lower_action_step;
    extern signed char player_is_aiming_at_target;
    switch (player_lower_action_step) {
    case 0:
        player_battle_target_alt = 0;
        player_lower_action_step++;
        player_attack_target_state = -1;
        player_is_aiming_at_target = 0;
    case 1:
        player_stop_movement(a0);
        break;
    }
}

void player_upper_guard_raise(int unused1) {}

 void player_lower_guard_lower(void *unused1){
    extern signed char *player_current_input;
    extern unsigned long long player_lower_action_mask;
    extern unsigned long long player_upper_action_mask;if(!player_current_input[0x2f]){flags_set_bits_64(&player_lower_action_mask,1);flags_set_bits_64(&player_upper_action_mask,1);}}

void player_upper_guard_lower(int unused1) {}

void player_lower_guard_hold(void *x) { player_stop_movement(x); }

/* Ghidra draft. Types, field offsets and prototypes are provisional. */

void player_upper_guard_hold(void *unused1)
{
}

void player_lower_downed_attack(void *a0)
{
    extern int player_battle_target;
    switch (player_lower_action_step) {
    case 0:
        battle_clear_hit(a0);
        player_select_downed_attack(player_character_alt);
        player_attack_tiredness_was_added = 0;
        player_battle_target = player_downed_enemy;
        player_is_aiming_at_target_alt = 1;
        player_stop_movement(a0);
        player_action_substep = 0;
        player_lower_action_step++;
        break;
    case 1:
        if (battle_can_keep_target() == 0) {
            player_battle_target = 0;
            player_is_aiming_at_target_alt = 0;
        }
        player_face_battle_target(1);
        if (player_lower_has_action_flags(2) == 0) {
            switch (player_action_substep) {
            case 0:
                battle_attack_clear(a0, 0);
                battle_queue_attack(a0, player_weapon_type, player_attack_id, 0);
                if (player_character_alt->f184 == 1) {
                    player_battle_target = 0;
                    player_is_aiming_at_target_alt = 0;
                }
                break;
            case 6:
                break;
            }
        }
        break;
    }
}

void player_upper_downed_attack(int unused1) {}
