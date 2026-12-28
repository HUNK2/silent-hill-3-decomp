/* player/player_control_camera_relative: 0x001436b0 to 0x001454a0. The grouping is well supported. */

#include "character.h"
#include "ps2-helpers/ee-unary-v1.h"
#include "game/player/player_control_camera_relative.h"
#include "game/camera/camera_modes.h"
#include "game/combat/battle_attack_queue.h"
#include "game/player/player_access.h"
#include "game/player/player_action_requests.h"
#include "game/player/player_actions.h"
#include "game/player/player_main.h"
#include "game/save/game_data.h"

typedef struct Obj Obj;
typedef struct Control Control;

/* Direct callee included to check floating register allocation. */
/* Likely combines actor speed and heading into displacement. State names
   and callback signatures are inferred from observed field accesses. */
struct Obj {
    float data[13];
    float angle;
    float other[46];
    float dx;
    float dy;
    float dz;
    float dw;
    float params[2];
    float speed;
    float vertical;
    float heading;
};
typedef struct {
    char pad0[0x2F];
    signed char aim_held;
    char pad30[0xC];
    float move_strength;
} Sub;
/* Camera-relative movement heading and direction selection. Field names inferred. */
struct Control {
    char reserved00[0x24];
    unsigned char dpad_is_idle;
    char reserved25[0x2];
    signed char turn;
    signed char buttons[5];
    signed char run_on;
    char view_held[0x1];
    signed char aim_held;
    char reserved30[0x8];
    float move_angle;
    float move_strength;
};
/* Provisional animation state and rate fields. */
/* Advance the current motion phase, keeping the field above its phase-zero floor. */

typedef struct { char reserved[4]; short scale; } Details;
typedef struct { float data[13],angle,other[54],heading; } Entity;

extern void player_turn_to_move_angle(Obj *o);
extern void player_update_move_angle_relative(Entity *e);
extern void player_lower_look_end(void *);
extern void player_lower_aim(void *);
extern void player_upper_walk_forward(void *);
extern void player_upper_run_slow(void *);
extern void player_upper_run(void *);
extern void player_upper_run_fast(void *);
extern void player_upper_armed_forward(void *);
extern void player_lower_ledge_balance(void *);
extern void player_lower_ledge_recover(void *);
extern void player_lower_wall_hit_front(void *);
extern void player_lower_special_idle(void *);
extern float math_wrap_angle(float);
extern float math_atan2_xy(float,float);
extern float math_sin(float);
extern float math_cos(float);
extern void camera_get_aim_point(float *);
extern void camera_get_eye_position(float *);
extern void character_move_by(Obj *,float *);
extern void character_set_slot_animation_speed(Character *, int, int);
extern void character_set_slot_blend_speed(Character *, int, int);
extern void *character_get_slot_animation_entry(Character *, int);
extern void (*player_lower_relative_action_handlers[])(Obj *);
extern void (*player_upper_relative_action_handlers[])(Obj *);
extern float player_held_stick_angle;
extern float player_relative_stick_angle;
extern float player_relative_move_heading;
extern int player_frame_step;
extern float player_frame_seconds;
extern float player_frame_seconds;
extern Sub *player_current_input_alt;
extern float player_camera_headings[2];
extern unsigned char player_camera_heading_index;
extern unsigned char player_camera_heading_index;
extern signed char player_camera_heading_hold_state;
extern signed char player_camera_heading_hold_state;
extern float player_target_speed;
extern float player_target_speed;
extern float player_walk_speed_scale;
extern float player_walk_speed_scale;
extern float player_armed_speed_scale;
extern float player_run_speed_scale;
extern float player_run_speed_scale;
extern float player_quick_turn_speed_scale;
extern unsigned char player_lower_action_step;
extern unsigned char player_lower_action_step;
extern int player_upper_action;
extern int player_upper_action;
extern int player_lower_action;
extern int player_previous_lower_action;
extern short player_animation_speed_change;
extern unsigned short player_attack_id;
extern unsigned char player_is_aiming_at_target;
extern unsigned char player_beam_weapon_is_readying;
extern unsigned char player_armed_move_direction;
extern unsigned char player_armed_move_direction;
extern Control *player_current_input;

void player_turn_to_move_angle(Obj *o) {
    float diff;
    float step;

    diff = math_wrap_angle(o->angle - o->heading);
    step = (diff / 3.1415927f) * ((20.0f * player_quick_turn_speed_scale) * player_frame_seconds);
    if (diff >= 0.0f) {
        if (diff - step <= 0.0f) {
            o->angle = o->heading;
        } else {
            o->angle -= step;
        }
    } else {
        if (diff - step >= 0.0f) {
            o->angle = o->heading;
        } else {
            o->angle -= step;
        }
    }
    o->angle = math_wrap_angle(o->angle);
}

int player_try_move_forward_relative(void)
{
    Sub *sub = player_current_input_alt;

    if (sub->aim_held || player_upper_action == 0x25) {
        float value = sub->move_strength;
        float zero = 0.0f;

        if (value != zero && player_armed_move_direction < 2 && player_try_armed_forward())
            return 1;
    } else {
        float value = sub->move_strength;
        float zero = 0.0f;

        if (value != zero && player_try_move_forward())
            return 1;
    }
    return 0;
}

int player_try_armed_backward_relative(void)
{
    Control *state = player_current_input;
    if (state->aim_held || player_upper_action == 0x25) {
        float value = state->move_strength;
        float zero = 0.0f;
        if (value != zero && player_armed_move_direction == 2 && player_try_armed_backward() != 0)
            return 1;
    }
    return 0;
}

int player_try_armed_left_relative(void)
{
    Control *state = player_current_input;
    if (state->aim_held || player_upper_action == 0x25) {
        float value = state->move_strength;
        float zero = 0.0f;
        if (value != zero && player_armed_move_direction == 4 && player_try_armed_left() != 0)
            return 1;
    }
    return 0;
}

int player_try_armed_right_relative(void)
{
    Control *state = player_current_input;
    if (state->aim_held || player_upper_action == 0x25) {
        float value = state->move_strength;
        float zero = 0.0f;
        if (value != zero && player_armed_move_direction == 3 && player_try_armed_right() != 0)
            return 1;
    }
    return 0;
}

 void player_lower_idle_relative(void *x) { player_lower_idle(x); }

 void player_upper_idle_relative(void *x) { player_upper_idle(x); }

 void player_lower_long_idle_relative(int x) { player_lower_long_idle(x); }

 void player_upper_long_idle_relative(int x) { player_upper_long_idle(x); }

 void player_lower_look_relative(void *x) { player_lower_look(x); }

 void player_upper_look_relative(int x) { player_upper_look(x); }

 void player_lower_look_end_relative(void *x) { player_lower_look_end(x); }

 void player_upper_look_end_relative(int x) { player_upper_look_end(x); }

 void player_lower_tired_idle_relative(void *x) { player_lower_tired_idle(x); }

 void player_upper_tired_idle_relative(int x) { player_upper_tired_idle(x); }

 void player_lower_ready_weapon_relative(void *x) { player_lower_ready_weapon(x); }

 void player_upper_ready_weapon_relative(void *x) { player_upper_ready_weapon(x); }

 void player_lower_aim_relative(void *x) { player_lower_aim(x); }

 void player_upper_aim_relative(int x) { player_upper_aim(x); }

 void player_lower_put_down_weapon_relative(void *x) { player_lower_put_down_weapon(x); }

 void player_upper_put_down_weapon_relative(void *x) { player_upper_put_down_weapon(x); }

void player_lower_walk_forward_relative(Character *motion)
{
    int phase = player_lower_action_step;

    switch (phase) {
    case 0:
        player_target_speed = 1.4f * player_walk_speed_scale;
        player_lower_action_step = phase + 1;
    case 1:
        switch (player_current_input->dpad_is_idle) {
        case 0:
            if (motion->speed > player_target_speed) {
                motion->speed -= 5.0f * player_frame_seconds;
                motion->speed = motion->speed > player_target_speed ? motion->speed : player_target_speed;
            } else {
                motion->speed += 5.0f * player_frame_seconds;
                motion->speed = motion->speed > player_target_speed ? player_target_speed : motion->speed;
            }
            break;
        case 1: {
            Details *details = character_get_slot_animation_entry(motion, 2);
            float limit;
            motion->speed = player_target_speed * player_current_input->move_strength;
            limit = 0.6f * player_walk_speed_scale;
            motion->speed = limit > motion->speed ? limit : motion->speed;
            player_animation_speed_change = (short)(-((float)details->scale * (player_target_speed - motion->speed)) / player_target_speed);
            break;
        }
        }
        motion->applied_speed = motion->speed;
        break;
    }
}

 void player_upper_walk_forward_relative(void *x) { player_upper_walk_forward(x); }

/* Ghidra draft. Types, field offsets and prototypes are provisional. */

void player_lower_sidestep_right_relative(void)
{
}

void player_upper_sidestep_right_relative(void) {}

void player_lower_sidestep_left_relative(void) {}

void player_upper_sidestep_left_relative(void) {}

void player_update_run_speed_relative(Character *actor)
{
    switch (player_current_input->dpad_is_idle) {
    case 0:
        if (actor->speed > player_target_speed) {
            actor->speed -= 3.0f * player_frame_seconds;
            actor->speed = actor->speed > player_target_speed ? actor->speed : player_target_speed;
        } else {
            actor->speed += 1.5f * player_frame_seconds;
            actor->speed = actor->speed > player_target_speed ? player_target_speed : actor->speed;
        }
        break;
    case 1: {
        float target = player_target_speed * player_current_input->move_strength;
        if (actor->speed > target) {
            actor->speed -= 1.5f * player_frame_seconds;
            actor->speed = actor->speed > target ? actor->speed : target;
        } else {
            actor->speed += 1.5f * player_frame_seconds;
            actor->speed = actor->speed > target ? target : actor->speed;
        }
        switch (player_lower_action) {
        case 13: actor->speed = 1.8f * player_run_speed_scale > actor->speed ? 1.8f * player_run_speed_scale : actor->speed; break;
        case 14: actor->speed = 2.8f * player_run_speed_scale > actor->speed ? 2.8f * player_run_speed_scale : actor->speed; break;
        case 15: actor->speed = 3.5f * player_run_speed_scale > actor->speed ? 3.5f * player_run_speed_scale : actor->speed; break;
        }
        break;
    }
    }
    actor->applied_speed = actor->speed;
    if (!player_previous_lower_action) character_set_slot_blend_speed(actor, 2, 0x100);
}

void player_lower_run_slow_relative(char *a0) {
    float v;

    switch (player_lower_action_step) {
    case 0:
        v = 1.4f * player_walk_speed_scale;
        *(float *)(a0 + 0x104) = (*(float *)(a0 + 0x104) > v) ? *(float *)(a0 + 0x104) : v;
        player_target_speed = 2.8f * player_run_speed_scale;
        player_lower_action_step++;
    case 1:
        player_update_run_speed_relative((Character *)a0);
        break;
    }
}

 void player_upper_run_slow_relative(void *x) { player_upper_run_slow(x); }

void player_lower_run_relative(Character *motion)
{
    float floor;
    switch (player_lower_action_step) {
    case 0:
        floor = 1.4f * player_walk_speed_scale;
        motion->speed = (motion->speed > floor) ? motion->speed : floor;
        player_target_speed = 3.5f * player_run_speed_scale;
        ++player_lower_action_step;
    case 1:
        player_update_run_speed_relative(motion);
        break;
    }
}

 void player_upper_run_relative(void *x) { player_upper_run(x); }

void player_lower_run_fast_relative(Character *motion)
{
    float floor;
    switch (player_lower_action_step) {
    case 0:
        floor = 1.4f * player_walk_speed_scale;
        motion->speed = (motion->speed > floor) ? motion->speed : floor;
        player_target_speed = 4.0f * player_run_speed_scale;
        ++player_lower_action_step;
    case 1:
        player_update_run_speed_relative(motion);
        break;
    }
}

 void player_upper_run_fast_relative(void *x) { player_upper_run_fast(x); }

void player_lower_armed_forward_relative(Character *actor)
{
    short *anim = character_get_slot_animation_entry(actor, 2);
    switch (player_lower_action_step) {
    case 0:
        player_target_speed = 1.2f * player_armed_speed_scale;
        player_lower_action_step++;
    case 1:
        switch (player_current_input->dpad_is_idle) {
        case 0:
            if (actor->speed > player_target_speed) {
                actor->speed -= 5.0f * player_frame_seconds;
                actor->speed = actor->speed > player_target_speed ? actor->speed : player_target_speed;
            } else {
                actor->speed += 5.0f * player_frame_seconds;
                actor->speed = actor->speed > player_target_speed ? player_target_speed : actor->speed;
            }
            break;
        case 1:
            actor->speed = player_target_speed * player_current_input->move_strength;
            actor->speed = 0.5f * player_armed_speed_scale > actor->speed ? 0.5f * player_armed_speed_scale : actor->speed;
            break;
        }
        actor->applied_speed = actor->speed;
        if (player_current_input->run_on) {
            actor->applied_speed = 1.5f * actor->applied_speed > 1.5f * player_target_speed ? 1.5f * player_target_speed : 1.5f * actor->applied_speed;
        }
        player_animation_speed_change = -(anim[2] * (player_target_speed - actor->applied_speed)) / player_target_speed;
        character_set_slot_animation_speed(actor, 2, player_animation_speed_change);
        break;
    }
}

 void player_upper_armed_forward_relative(void *x) { player_upper_armed_forward(x); }

 void player_lower_armed_right_relative(void *a) { player_lower_armed_sidestep_camera(a,0x1); }

 void player_upper_armed_right_relative(void *a) { player_upper_armed_sidestep(a,0x1); }

void player_lower_armed_left_relative(void *arg0)
{
    player_lower_armed_sidestep_camera(arg0, -1);
}

void player_upper_armed_left_relative(void *arg0)
{
    player_upper_armed_sidestep(arg0, -1);
}

/* Ghidra draft. Types, field offsets and prototypes are provisional. */

void player_lower_walk_backward_relative(void)
{
}

void player_upper_walk_backward_relative(void) {}

void player_lower_run_backward_relative(void) {}

void player_upper_run_backward_relative(void) {}

void player_lower_armed_backward_relative(Character *actor)
{
    short *anim = character_get_slot_animation_entry(actor, 2);
    switch (player_lower_action_step) {
    case 0:
        player_target_speed = player_armed_speed_scale;
        player_lower_action_step++;
    case 1:
        switch (player_current_input->dpad_is_idle) {
        case 0:
            if (actor->speed > player_target_speed) {
                actor->speed -= 5.0f * player_frame_seconds;
                actor->speed = actor->speed > player_target_speed ? actor->speed : player_target_speed;
            } else {
                actor->speed += 3.8f * player_frame_seconds;
                actor->speed = actor->speed > player_target_speed ? player_target_speed : actor->speed;
            }
            break;
        case 1:
            actor->speed = player_target_speed * player_current_input->move_strength;
            actor->speed = 0.4f * player_armed_speed_scale > actor->speed ? 0.4f * player_armed_speed_scale : actor->speed;
            player_animation_speed_change = -(anim[2] * (player_target_speed - actor->speed)) / player_target_speed;
            character_set_slot_animation_speed(actor, 2, player_animation_speed_change);
            break;
        }
        actor->applied_speed = actor->speed;
        if (player_current_input->run_on) {
            actor->applied_speed = 1.5f * actor->applied_speed > 1.5f * player_target_speed ? 1.5f * player_target_speed : 1.5f * actor->applied_speed;
        }
        player_animation_speed_change = -(anim[2] * (player_target_speed - actor->applied_speed)) / player_target_speed;
        character_set_slot_animation_speed(actor, 2, player_animation_speed_change);
        break;
    }
}

 void player_upper_armed_backward_relative(void *x) { player_upper_armed_backward(x); }

 void player_lower_ledge_balance_relative(void *x) { player_lower_ledge_balance(x); }

 void player_upper_ledge_balance_relative(int x) { player_upper_ledge_balance(x); }

 void player_lower_ledge_recover_relative(void *x) { player_lower_ledge_recover(x); }

 void player_upper_ledge_recover_relative(int x) { player_upper_ledge_recover(x); }

 void player_lower_ledge_drop_relative(void *x) { player_lower_ledge_drop(x); }

 void player_upper_ledge_drop_relative(int x) { player_upper_ledge_drop(x); }

 void player_lower_fatal_fall_relative(void *x) { player_lower_fatal_fall(x); }

 void player_upper_fatal_fall_relative(int x) { player_upper_fatal_fall(x); }

 void player_lower_wall_hit_front_relative(void *x) { player_lower_wall_hit_front(x); }

 void player_upper_wall_hit_front_relative(int x) { player_upper_wall_hit_front(x); }

 void player_lower_damage_relative(void *x) { player_lower_damage(x); }

 void player_upper_damage_relative(void *x) { player_upper_damage(x); }

 void player_lower_death_relative(void *x) { player_lower_death(x); }

 void player_upper_death_relative(void *x) { player_upper_death(x); }

 void player_lower_attack_relative(void *x) { player_lower_attack(x); }

/* The first conditional callee reads the context already in a0. */
void player_upper_attack_relative(int p) { if(player_weapon_can_cycle_targets()) player_cycle_target_buttons(); player_upper_attack((void *)p); }

 void player_lower_guard_hit_relative(void *x) { player_lower_guard_hit(x); }

 void player_upper_guard_hit_relative(int x) { player_upper_guard_hit(x); }

 void player_lower_place_bait_relative(void *x) { player_lower_place_bait(x); }

 void player_upper_place_bait_relative(int x) { player_upper_place_bait(x); }

 void player_lower_event_action_relative(void *x) { player_lower_event_action(x); }

 void player_upper_event_action_relative(int x) { player_upper_event_action(x); }

 void player_lower_special_idle_relative(void *x) { player_lower_special_idle(x); }

 void player_upper_special_idle_relative(int x) { player_upper_special_idle(x); }

 void player_lower_guard_raise_relative(void *x) { player_lower_guard_raise(x); }

 void player_upper_guard_raise_relative(int x) { player_upper_guard_raise(x); }

 void player_lower_guard_lower_relative(void *x) { player_lower_guard_lower(x); }

 void player_upper_guard_lower_relative(int x) { player_upper_guard_lower(x); }

 void player_lower_guard_hold_relative(void *x) { player_lower_guard_hold(x); }

 void player_upper_guard_hold_relative(void *x) { player_upper_guard_hold(x); }

 void player_lower_downed_attack_relative(void *x) { player_lower_downed_attack(x); }

 void player_upper_downed_attack_relative(int x) { player_upper_downed_attack(x); }

void player_choose_lower_action_relative(void)
{
    if (player_try_event_action()) return;
    if (player_try_ledge_fall()) return;
    if (player_try_death()) return;
    if (player_try_ledge_recover()) return;
    if (player_try_ledge_balance()) return;
    if (player_try_guard_hit()) return;
    if (player_try_damage()) return;
    if (player_try_wall_hit()) return;
    if (player_try_place_bait()) return;
    if (player_try_downed_attack()) return;
    if (player_try_move_forward_relative()) return;
    if (player_try_armed_backward_relative()) return;
    if (player_try_armed_left_relative()) return;
    if (player_try_armed_right_relative()) return;
    if (player_try_look_at_focus()) return;
    if (player_try_look_end()) return;
    if (player_try_tired_idle()) return;
    if (player_try_long_idle()) return;
    player_try_idle();
}

void player_update_move_angle_relative(Entity *e)
{
    extern float player_held_camera_heading_seconds;
    float start[4],end[4];
    float diff = 0.0f;
    int reset=0;
    Control *in=player_current_input;
    camera_get_eye_position(start);
    camera_get_aim_point(end);
    if(player_camera_heading_hold_state==-1) {
        player_camera_headings[0]=player_camera_headings[1]=math_atan2_xy(end[2]-start[2],end[0]-start[0]);
        player_camera_heading_hold_state=0;
    }
    if((!camera_is_last_motion_continuous() || player_is_view_button_held()) && !player_camera_heading_hold_state) {
        player_camera_heading_hold_state=1;
        player_camera_heading_index=!player_camera_heading_index;
        player_held_stick_angle=in->move_angle;
        player_held_camera_heading_seconds=0;
    } else {
        diff = math_wrap_angle(in->move_angle - player_held_stick_angle);
    }
    if(player_camera_heading_hold_state) {
        float time=player_held_camera_heading_seconds+player_frame_seconds;
        time=1.0f>time?time:1.0f;
        player_held_camera_heading_seconds=time;
        diff = sh3_unary_abs(diff);
        if (!(diff < 0.34906587f - 3.1415927f * time / 15.0f)) {
            reset = 1;
            player_camera_heading_hold_state = 0;
        }
    }
    if(!player_is_view_button_held() || !player_current_input->move_strength || reset)
        player_camera_headings[player_camera_heading_index]=math_atan2_xy(end[2]-start[2],end[0]-start[0]);
    switch(player_upper_action) {
    case 2: case 3: case 32: case 28: case 30: case 26: case 27: case 36: case 35: case 39:
        player_relative_move_heading=e->angle;
        return;
    case 40: case 42: case 44: case 38:
        player_relative_move_heading=e->heading=e->angle;
        return;
    }
    switch(player_upper_action) {
    case 7:
        if(player_beam_weapon_is_readying==1)return;
        break;
    case 45: case 37:
        if(!battle_attack_allows_movement(player_attack_id)) {
            player_relative_move_heading=e->angle;
            return;
        }
        break;
    }
    if(player_current_input->move_strength) player_relative_stick_angle=in->move_angle;
    if(player_is_aiming_at_target) {
        if(player_current_input->move_strength) {
            int i=player_camera_heading_hold_state?1-player_camera_heading_index:player_camera_heading_index;
            float heading=player_camera_headings[i];
            e->heading=math_wrap_angle(heading+player_relative_stick_angle);
        }
        else {
            e->heading=e->angle;
            player_camera_heading_hold_state=0;
        }
        player_relative_move_heading=e->angle;
        {
            float turn=math_wrap_angle(e->heading-e->angle);
            if(turn>=2.3561945f || turn< -2.3561945f)player_armed_move_direction=2;
            else if(turn>=0.7853982f)player_armed_move_direction=3;
            else if(turn>= -0.7853982f)player_armed_move_direction=1;
            else player_armed_move_direction=4;
        }
    } else {
        if(player_current_input->move_strength) {
            int i=player_camera_heading_hold_state?1-player_camera_heading_index:player_camera_heading_index;
            float heading=player_camera_headings[i];
            player_relative_move_heading=math_wrap_angle(heading+player_relative_stick_angle);
        }
        else player_camera_heading_hold_state=0;
        e->heading=player_relative_move_heading;
        player_armed_move_direction=0;
    }
}

static inline float bounded(float value, float lower)
{
    return lower > value ? lower : value;
}
static inline float turn_speed(float speed, float one, float angle, float divisor)
{
    return bounded(speed * (one - angle / divisor), 0.0f);
}
void player_run_actions_relative(Obj *e)
{
    float v[4],x,z;
    player_lower_relative_action_handlers[player_lower_action](e);
    player_upper_relative_action_handlers[player_upper_action](e);
    player_scale_move_animation();
    player_slow_in_water();
    switch(player_lower_action){
    case 28: case 30: case 26: case 27: case 36: case 35: case 38: case 39:
        x=e->dx=e->speed*player_frame_seconds*math_sin(math_wrap_angle(e->angle+e->heading));
        z=e->dz=e->speed*player_frame_seconds*math_cos(math_wrap_angle(e->angle+e->heading));
        break;
    case 32: case 40: case 2:
        x=e->dx=e->speed*player_frame_seconds*math_sin(math_wrap_angle(e->angle));
        z=e->dz=e->speed*player_frame_seconds*math_cos(math_wrap_angle(e->angle));
        break;
    case 45: case 37:
        if(!battle_attack_allows_movement(player_attack_id)){
            x=e->dx=e->speed*player_frame_seconds*math_sin(math_wrap_angle(e->angle+e->heading));
            z=e->dz=e->speed*player_frame_seconds*math_cos(math_wrap_angle(e->angle+e->heading));
            break;
        }
    default:
        if(player_is_aiming_at_target){
            x=e->dx=e->speed*player_frame_seconds*math_sin(math_wrap_angle(e->heading));
            z=e->dz=e->speed*player_frame_seconds*math_cos(math_wrap_angle(e->heading));
        }else{
            float one, divisor;
            float delta = sh3_unary_abs(math_wrap_angle(e->heading-e->angle));
            e->speed = turn_speed(e->speed, one = 1.0f, delta, divisor = 3.1415927f);
            player_turn_to_move_angle(e);
            x=e->dx=e->speed*player_frame_seconds*math_sin(math_wrap_angle(e->angle));
            z=e->dz=e->speed*player_frame_seconds*math_cos(math_wrap_angle(e->angle));
        }
    }
    e->dy=player_frame_step?e->vertical:0;
    player_slow_on_slope(&x,&z);
    v[0]=500*e->dx;
    v[1]=500*e->dy;
    v[2]=500*e->dz;
    character_move_by(e,v);
}

void player_choose_actions_relative(int arg0)
{
    player_choose_lower_action_relative();
    player_choose_upper_action((void *)arg0);
    player_match_lower_to_upper_action((void *)arg0);
    player_update_move_angle_relative((Entity *)arg0);
}

void player_reset_relative_control(unsigned char *arg0) {
    extern int player_held_camera_heading_seconds;
    float val;
    if (option_get_control_type() == 1) {
        val = *(float *)(arg0 + 0x34);
        *(float *)(arg0 + 0x110) = val;
        player_camera_heading_hold_state = -1;
        player_held_stick_angle = val;
        player_relative_stick_angle = val;
        player_relative_move_heading = val;
        player_held_camera_heading_seconds = 0;
        player_camera_heading_index = 0;
    }
}
