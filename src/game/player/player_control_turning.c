/* player/player_control_turning: 0x00145510 to 0x00148020. The grouping is well supported. */

#include "character.h"
#include "vector.h"
#include "game/player/player_control_turning.h"
#include "game/player/player_action_requests.h"
#include "game/player/player_actions.h"
#include "game/player/player_main.h"
#include "game/player/player_status.h"
#include "game/player/player_value_helpers.h"

typedef struct Input Input;

/* Actor fields tested by this predicate, with provisional names. */
typedef struct {
    signed char dpad_up;
    unsigned char padding[0x17];
    float left_stick_y;
    unsigned char data[0x13];
    signed char aim_held;
} Actor;
/* Input and alternate-mode fields share the actor state layout. */
typedef struct {
    signed char dpad_up;
    unsigned char prefix[7];
    signed char sidestep_right_button, sidestep_left_button;
    unsigned char padding[0xe];
    float left_stick_y;
    unsigned char data[0x11];
    signed char run_on, view_held, aim_held;
} Actor_1458a0;
typedef struct {
    char reserved[0x100];
    float offset;
} Motion;
typedef struct {
    char reserved0[0x14];
    float left_stick_x;
    char reserved1[0xc];
    unsigned char dpad_is_idle;
    char reserved2[2];
    signed char turn;
} Control;
typedef struct {
    char reserved0[0x14];
    float left_stick_x;
    char reserved1[0xc];
    unsigned char dpad_is_idle;
    char reserved2[2];
    signed char turn;
    char reserved3[5];
    signed char run_on;
} Control_145b60;
/* Provisional animation state and rate fields. */
/* Inferred movement update. Input mode must be 0 or 1, the two cases
 * defining the angular offset before it is stored. */

typedef struct { float data[9]; unsigned char dpad_is_idle, flags[2]; signed char turn, buttons[5]; signed char run_on; float state[3], move_strength; } Control_145ce0;
typedef struct { char pad00[0x24]; unsigned char dpad_is_idle; } St;
struct Input {
    int data[5];
    float left_stick_x;
    float left_stick_y;
    int misc[2];
    unsigned char dpad_is_idle;
    unsigned char sidestep;
    unsigned char quick_turn;
    signed char turn;
    signed char buttons[8];
};

typedef struct Obj {
    char pad0[0x34];
    float f34;
    char pad1[0xb8];
    float ff0;
    float ff4;
    float ff8;
    float ffc;
    float f100;
    float f104;
    float f108;
    float f10c;
    float f110;
} Obj;

extern void player_lower_look_end(void *);
extern void player_lower_aim(Motion *);
extern void player_upper_walk_forward(void *);
extern void player_upper_sidestep(void *, int);
extern void player_upper_run_slow(void *);
extern void player_upper_run(void *);
extern void player_upper_run_fast(void *);
extern void player_upper_run_sideways(void *, int);
extern void player_upper_armed_forward(void *);
extern void player_upper_walk_backward(void *);
extern void player_upper_run_backward(void *);
extern void player_lower_quick_turn(void *, int);
extern void player_lower_ledge_balance(void *);
extern void player_lower_ledge_recover(void *);
extern void player_lower_wall_hit_front(void *);
extern void player_lower_wall_hit_right(void *);
extern void player_lower_wall_hit_left(void *);
extern void player_lower_special_idle(void *);
extern int player_lower_can_start_late_action(unsigned long long);
extern float math_wrap_angle(float);
extern float math_sin(float);
extern float math_cos(float);
extern void character_move_by(Obj *, Vec4 *);
extern void character_set_slot_animation_speed(void *, int, short);
extern void character_set_slot_blend_speed(Character *, int, int);
extern short *character_get_slot_animation_entry(Character *, int);
extern void (*player_lower_turning_handlers[])(Obj *);
extern void (*player_upper_turning_handlers[])(Obj *);
extern int player_frame_step;
extern float player_frame_seconds;
extern float player_run_turn_speed;
extern float player_target_speed;
extern float player_walk_speed_scale;
extern float player_armed_speed_scale;
extern float player_run_speed_scale;
extern float player_turn_speed_scale;
extern unsigned char player_lower_action_step;
extern int player_upper_action;
extern int player_lower_action;
extern int player_previous_lower_action;
extern short player_animation_speed_change;
extern unsigned char player_is_aiming_at_target;
extern unsigned char player_beam_weapon_is_readying;
extern Control_145ce0 *player_current_input;

int player_try_turn_turning(void)
{
    int lVar1;

    if (*(signed char *)(((unsigned char *)player_current_input) + 0x2f) == '\0') {
        if ((*(signed char *)(((unsigned char *)player_current_input) + 3) != '\0') || (*(float *)(((unsigned char *)player_current_input) + 0x14) < 0.0f)) {
            lVar1 = player_lower_can_start_action(0x40);
            if ((lVar1 != 0) || (lVar1 = player_lower_can_start_late_action(0x40), lVar1 != 0)) {
                player_lower_set_action(6);
                player_lower_load_action_masks(6);
            }
            if (player_lower_action == 6) {
                return 1;
            }
        }
        if ((*(signed char *)(((unsigned char *)player_current_input) + 2) != '\0') || (*(float *)(((unsigned char *)player_current_input) + 0x14) > 0.0f)) {
            lVar1 = player_lower_can_start_action(0x20);
            if ((lVar1 != 0) || (lVar1 = player_lower_can_start_late_action(0x20), lVar1 != 0)) {
                player_lower_set_action(5);
                player_lower_load_action_masks(5);
            }
            if (player_lower_action == 5) {
                return 1;
            }
        }
    }
    return 0;
}

int player_try_quick_turn(void)
{
    int lVar1;

    if (*(signed char *)(((int)player_current_input) + 0x2f) == '\0') {
        if (*(signed char *)(((int)player_current_input) + 0x26) == -1) {
            lVar1 = player_lower_can_start_action(0x2000000);
            if ((lVar1 != 0) || (lVar1 = player_lower_can_start_late_action(0x2000000), lVar1 != 0)) {
                player_lower_set_action(0x19);
                player_lower_load_action_masks(0x19);
                player_upper_set_action(0x19);
                player_upper_load_action_masks(0x19);
            }
            if (player_lower_action == 0x19) {
                return 1;
            }
        }
        if (*(signed char *)(((int)player_current_input) + 0x26) == '\x01') {
            lVar1 = player_lower_can_start_action(0x1000000);
            if ((lVar1 != 0) || (lVar1 = player_lower_can_start_late_action(0x1000000), lVar1 != 0)) {
                player_lower_set_action(0x18);
                player_lower_load_action_masks(0x18);
                player_upper_set_action(0x18);
                player_upper_load_action_masks(0x18);
            }
            if (player_lower_action == 0x18) {
                return 1;
            }
        }
    }
    return 0;
}

int player_try_forward_turning(void)
{
    Actor *actor = ((Actor *)player_current_input);
    int result;
    if (actor->dpad_up != 0 || actor->left_stick_y < 0.0f) {
        if (actor->aim_held != 0 || player_upper_action == 0x25) {
            result = player_try_armed_forward();
            if (result != 0)
                return 1;
        } else {
            result = player_try_move_forward();
            if (result != 0)
                return 1;
        }
    }
    return 0;
}

int player_try_backward_turning(void)
{
    int lVar1;

    if ((*(signed char *)(((int)player_current_input) + 1) != '\0') || (*(float *)(((int)player_current_input) + 0x18) > 0.0f)) {
        if ((*(signed char *)(((int)player_current_input) + 0x2f) != '\0') || (player_upper_action == 0x25)) {
            lVar1 = player_try_armed_backward();
            if (lVar1 != 0) {
                return 1;
            }
        }
        else {
            lVar1 = player_try_move_backward();
            if (lVar1 != 0) {
                return 1;
            }
        }
    }
    return 0;
}

int player_try_sidestep_left_turning(void)
{
    if (((Actor_1458a0 *)player_current_input)->sidestep_left_button && !((Actor_1458a0 *)player_current_input)->sidestep_right_button) {
        if (((Actor_1458a0 *)player_current_input)->aim_held || player_upper_action == 0x25) {
            if (player_try_armed_left()) return 1;
        } else if (player_try_move_left()) {
            return 1;
        }
    }
    return 0;
}

int player_try_sidestep_right_turning(void)
{
    if (((Actor_1458a0 *)player_current_input)->sidestep_right_button && !((Actor_1458a0 *)player_current_input)->sidestep_left_button) {
        if (((Actor_1458a0 *)player_current_input)->aim_held || player_upper_action == 0x25) {
            if (player_try_armed_right()) return 1;
        } else if (player_try_move_right()) {
            return 1;
        }
    }
    return 0;
}

void player_lower_idle_turning(void *actor) { player_lower_idle(actor); }

void player_upper_idle_turning(void *actor) { player_upper_idle(actor); }

void player_lower_long_idle_turning(int x) { player_lower_long_idle(x); }

void player_upper_long_idle_turning(int x) { player_upper_long_idle(x); }

void player_lower_look_turning(void *actor) { player_lower_look(actor); }

void player_upper_look_turning(int x) { player_upper_look(x); }

void player_lower_look_end_turning(void *actor) { player_lower_look_end(actor); }

void player_upper_look_end_turning(int x) { player_upper_look_end(x); }

void player_lower_tired_idle_turning(void *actor) { player_lower_tired_idle(actor); }

void player_upper_tired_idle_turning(int x) { player_upper_tired_idle(x); }

void player_lower_turn_right_turning(void *actor) { player_lower_turn(actor); }

void player_upper_turn_right_turning(int x) { player_upper_turn(x); }

void player_lower_turn_left_turning(void *actor) { player_lower_turn(actor); }

void player_upper_turn_left_turning(int x) { player_upper_turn(x); }

void player_lower_ready_weapon_turning(Motion *motion)
{
    player_lower_ready_weapon(motion);
    if (player_is_aiming_at_target == 0 && player_beam_weapon_is_readying == 0) {
        float scale = 2.2f * player_turn_speed_scale;
        Control *control = ((Control *)player_current_input);
        /* The control producer supplies mode 0 or mode 1 here. */
        float offset;
        switch (control->dpad_is_idle) {
        case 0:
            offset = (float)control->turn * scale;
            break;
        case 1:
            offset = control->left_stick_x * scale;
            break;
        }
        motion->offset = offset;
    }
}

void player_upper_ready_weapon_turning(void *actor) { player_upper_ready_weapon(actor); }

void player_lower_aim_turning(Motion *motion)
{
    player_lower_aim(motion);
    if (player_is_aiming_at_target == 0) {
        float scale = 2.2f * player_turn_speed_scale;
        Control_145b60 *control = ((Control_145b60 *)player_current_input);
        /* The control producer supplies mode 0 or mode 1 here. */
        float offset;
        switch (control->dpad_is_idle) {
        case 0:
            offset = (float)control->turn * scale;
            break;
        case 1:
            offset = control->left_stick_x * scale;
            break;
        }
        if (control->run_on)
            offset *= 1.5f;
        motion->offset = offset;
    }
}

void player_upper_aim_turning(int x) { player_upper_aim(x); }

void player_lower_put_down_weapon_turning(Motion *motion)
{
    player_lower_put_down_weapon(motion);
    if (player_is_aiming_at_target == 0) {
        float scale = 2.2f * player_turn_speed_scale;
        Control_145b60 *control = ((Control_145b60 *)player_current_input);
        /* The control producer supplies mode 0 or mode 1 here. */
        float offset;
        switch (control->dpad_is_idle) {
        case 0:
            offset = (float)control->turn * scale;
            break;
        case 1:
            offset = control->left_stick_x * scale;
            break;
        }
        if (control->run_on)
            offset *= 1.5f;
        motion->offset = offset;
    }
}

void player_upper_put_down_weapon_turning(void *actor) { player_upper_put_down_weapon(actor); }

void player_lower_walk_forward_turning(Character *actor)
{
    short *anim;
    switch (player_lower_action_step) {
    case 0:
        if (-3.14159265f == actor->move_angle) actor->speed = 0.0f;
        switch (player_previous_lower_action) {
        case 11: case 12: case 16: case 17: case 19: case 20: break;
        default: actor->move_angle = 0.0f; break;
        }
        player_target_speed = 1.4f * player_walk_speed_scale;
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
            anim = character_get_slot_animation_entry(actor, 2);
            actor->speed = player_target_speed * __s_abs(player_current_input->data[6]);
            actor->speed = 0.6f * player_walk_speed_scale > actor->speed ? 0.6f * player_walk_speed_scale : actor->speed;
            player_animation_speed_change = -(anim[2] * (player_target_speed - actor->speed)) / player_target_speed;
            break;
        }
        actor->applied_speed = actor->speed;
        if (0.0f != actor->move_angle) player_step_angle(&actor->move_angle, 0.0f, 3.0f * player_frame_seconds);
        if (!player_is_aiming_at_target) {
            float scale = 2.2f * player_turn_speed_scale;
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

void player_upper_walk_forward_turning(void *actor) { player_upper_walk_forward(actor); }

void player_lower_sidestep_right_turning(void *actor) { player_lower_sidestep(actor, 1); }

void player_upper_sidestep_right_turning(void *actor) { player_upper_sidestep(actor, 1); }

void player_lower_sidestep_left_turning(void *actor)
{
    player_lower_sidestep(actor, -1);
}

void player_upper_sidestep_left_turning(void *actor)
{
    player_upper_sidestep(actor, -1);
}

void player_lower_run_common_turning(Character *actor)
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
        float target = player_target_speed * __s_abs(player_current_input->data[6]);
        if (actor->speed > target) {
            actor->speed -= 3.0f * player_frame_seconds;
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
    if (0.0f != actor->move_angle) player_step_value(&actor->move_angle, 0.0f, 3.0f * player_frame_seconds);
    if (!player_is_aiming_at_target) {
        float scale = 2.7f * player_turn_speed_scale;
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
    if (!player_previous_lower_action) character_set_slot_blend_speed(actor, 2, 0x100);
}

void player_lower_run_slow_turning(float *p)
{
    switch(player_lower_action_step){
    case 0:
        if(-3.1415927f==p[0x110/4]) p[0x104/4]=0.0f;
        switch(player_previous_lower_action){
        case 0xb: case 0xc: case 0x10: case 0x11: case 0x13: case 0x14:
            break;
        default:
            p[0x110/4]=0.0f;
            break;
        }
        if(player_is_below_half_tiredness()){
            float scale=player_run_speed_scale*1.8f;
            float current=p[0x104/4];
            p[0x104/4]=current > scale ? current : scale;
        } else {
            float scale=player_walk_speed_scale*1.4f;
            float current=p[0x104/4];
            p[0x104/4]=current > scale ? current : scale;
        }
        player_target_speed=player_run_speed_scale*2.8f;
        ++player_lower_action_step;
    case 1:
        player_lower_run_common_turning((Character *)p);
        break;
    }
}

 void player_upper_run_slow_turning(void *x) { player_upper_run_slow(x); }

void player_lower_run_turning(float *p)
{
    switch(player_lower_action_step){
    case 0:
        if(-3.1415927f==p[0x110/4]) p[0x104/4]=0.0f;
        switch(player_previous_lower_action){
        case 0xb: case 0xc: case 0x10: case 0x11: case 0x13: case 0x14:
            break;
        default:
            p[0x110/4]=0.0f;
            break;
        }
        if(player_is_below_half_tiredness()){
            float scale=player_run_speed_scale*2.8f;
            float current=p[0x104/4];
            p[0x104/4]=current > scale ? current : scale;
        } else {
            float scale=player_walk_speed_scale*1.4f;
            float current=p[0x104/4];
            p[0x104/4]=current > scale ? current : scale;
        }
        player_target_speed=player_run_speed_scale*3.5f;
        ++player_lower_action_step;
    case 1:
        player_lower_run_common_turning((Character *)p);
        break;
    }
}

 void player_upper_run_turning(void *x) { player_upper_run(x); }

void player_lower_run_fast_turning(float *p)
{
    switch(player_lower_action_step){
    case 0:
        if(-3.1415927f==p[0x110/4]) p[0x104/4]=0.0f;
        switch(player_previous_lower_action){
        case 0xb: case 0xc: case 0x10: case 0x11: case 0x13: case 0x14:
            break;
        default:
            p[0x110/4]=0.0f;
            break;
        }
        if(player_is_below_half_tiredness()){
            float scale=player_run_speed_scale*3.5f;
            float current=p[0x104/4];
            p[0x104/4]=current > scale ? current : scale;
        } else {
            float scale=player_walk_speed_scale*1.4f;
            float current=p[0x104/4];
            p[0x104/4]=current > scale ? current : scale;
        }
        player_target_speed=player_run_speed_scale*4.0f;
        ++player_lower_action_step;
    case 1:
        player_lower_run_common_turning((Character *)p);
        break;
    }
}

 void player_upper_run_fast_turning(void *x) { player_upper_run_fast(x); }

void player_lower_run_right_turning(void *actor) { player_lower_run_sideways(actor, 1); }

void player_upper_run_right_turning(void *actor) { player_upper_run_sideways(actor, 1); }

void player_lower_run_left_turning(void *actor)
{
    player_lower_run_sideways(actor, -1);
}

void player_upper_run_left_turning(void *actor)
{
    player_upper_run_sideways(actor, -1);
}

void player_lower_armed_forward_turning(Character *actor)
{
    short *anim = character_get_slot_animation_entry(actor, 2);
    switch (player_lower_action_step) {
    case 0:
        if (-3.14159265f == actor->move_angle) actor->speed = 0.0f;
        switch (player_previous_lower_action) {
        case 11: case 12: case 16: case 17: case 19: case 20: break;
        default: actor->move_angle = 0.0f; break;
        }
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
            actor->speed = player_target_speed * __s_abs(player_current_input->data[6]);
            actor->speed = 0.5f * player_armed_speed_scale > actor->speed ? 0.5f * player_armed_speed_scale : actor->speed;
            break;
        }
        actor->applied_speed = actor->speed;
        if (player_current_input->run_on) {
            actor->applied_speed = 1.5f * actor->applied_speed > 1.5f * player_target_speed ? 1.5f * player_target_speed : 1.5f * actor->applied_speed;
        }
        player_animation_speed_change = -(anim[2] * (player_target_speed - actor->applied_speed)) / player_target_speed;
        character_set_slot_animation_speed(actor, 2, player_animation_speed_change);
        if (0.0f != actor->move_angle) player_step_angle(&actor->move_angle, 0.0f, 3.0f * player_frame_seconds);
        if (!player_is_aiming_at_target) {
            float scale = 2.2f * player_turn_speed_scale;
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

void player_upper_armed_forward_turning(void *actor) { player_upper_armed_forward(actor); }

void player_lower_armed_right_turning(void *actor) { player_lower_armed_sidestep(actor, 1); }

void player_upper_armed_right_turning(void *actor) { player_upper_armed_sidestep(actor, 1); }

void player_lower_armed_left_turning(void *actor)
{
    player_lower_armed_sidestep(actor, -1);
}

void player_upper_armed_left_turning(void *actor)
{
    player_upper_armed_sidestep(actor, -1);
}

void player_lower_walk_backward_turning(Character *actor)
{
    short *anim;
    switch (player_lower_action_step) {
    case 0:
        if (0.0f == actor->move_angle) actor->speed = 0.0f;
        switch (player_previous_lower_action) {
        case 11: case 12: case 16: case 17: case 19: case 20: break;
        default: actor->move_angle = -3.14159265f; break;
        }
        player_target_speed = 1.2f * player_walk_speed_scale;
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
            anim = character_get_slot_animation_entry(actor, 2);
            actor->speed = player_target_speed * __s_abs(player_current_input->data[6]);
            actor->speed = 0.6f * player_walk_speed_scale > actor->speed ? 0.6f * player_walk_speed_scale : actor->speed;
            player_animation_speed_change = -(anim[2] * (player_target_speed - actor->speed)) / player_target_speed;
            character_set_slot_animation_speed(actor, 2, player_animation_speed_change);
            break;
        }
        actor->applied_speed = actor->speed;
        if (actor->move_angle >= 0.0f) {
            if (3.14159265f != actor->move_angle) player_step_angle(&actor->move_angle, 3.14159265f, 3.0f * player_frame_seconds);
        } else if (-3.14159265f != actor->move_angle) player_step_angle(&actor->move_angle, -3.14159265f, 3.0f * player_frame_seconds);
        if (!player_is_aiming_at_target) {
            float scale = 1.8f * player_turn_speed_scale;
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

void player_upper_walk_backward_turning(void *a0) {
    switch (((St *)player_current_input)->dpad_is_idle) {
    case 0:
        break;
    case 1:
        character_set_slot_animation_speed(a0, 1, player_animation_speed_change);
        break;
    }
    player_upper_walk_backward(a0);
}

void player_lower_run_backward_turning(Character *e)
{
    switch(player_lower_action_step){
    case 0:
        if(e->move_angle==0)e->speed=0;
        switch(player_previous_lower_action){
        case 11: case 12: case 16: case 17: case 19: case 20: break;
        default: e->move_angle=-3.1415927f;
        }
        e->speed=e->speed>1.2f*player_walk_speed_scale?e->speed:1.2f*player_walk_speed_scale;
        player_target_speed=1.5f*player_walk_speed_scale;
        player_lower_action_step++;
    case 1:
        switch(((Input *)player_current_input)->dpad_is_idle){
        case 0:
            if(e->speed>player_target_speed){
                e->speed-=3.0f*player_frame_seconds;
                e->speed=e->speed>player_target_speed?e->speed:player_target_speed;
            }else{
                e->speed+=1.5f*player_frame_seconds;
                e->speed=e->speed>player_target_speed?player_target_speed:e->speed;
            }
            break;
        case 1:{
            short *anim=character_get_slot_animation_entry(e,2);
            e->speed=player_target_speed*__s_abs(((Input *)player_current_input)->left_stick_y);
            e->speed=1.2f*player_walk_speed_scale>e->speed?1.2f*player_walk_speed_scale:e->speed;
            player_animation_speed_change=-(anim[2]*(player_target_speed-e->speed))/player_target_speed;
            character_set_slot_animation_speed(e,2,player_animation_speed_change);
            break;
        }
        }
        e->applied_speed=e->speed;
        if(e->move_angle>=0){
            if(e->move_angle!=3.1415927f)player_step_value(&e->move_angle,3.1415927f,3.0f*player_frame_seconds);
        }else if(e->move_angle!=-3.1415927f)player_step_value(&e->move_angle,-3.1415927f,3.0f*player_frame_seconds);
        if(!player_is_aiming_at_target){
            float scale=2.0f*player_turn_speed_scale;
            float offset,strength;
            switch(((Input *)player_current_input)->dpad_is_idle){
            case 0: offset=((Input *)player_current_input)->turn*scale; break;
            case 1:{
                float sign=((Input *)player_current_input)->turn;
                strength=((Input *)player_current_input)->left_stick_x;
                strength=__s_abs(strength);
                offset=scale*(sign*strength);
                break;
            }
            }
            e->turn_speed=offset;
        }
        break;
    }
    player_lower_run_backward(e);
}

void player_upper_run_backward_turning(void *a0) {
    switch (((St *)player_current_input)->dpad_is_idle) {
    case 0:
        break;
    case 1:
        character_set_slot_animation_speed(a0, 1, player_animation_speed_change);
        break;
    }
    player_upper_run_backward(a0);
}

void player_lower_armed_backward_turning(Character *e)
{
    short *anim=character_get_slot_animation_entry(e,2);
    switch(player_lower_action_step){
    case 0:
        if(e->move_angle==0)e->speed=0;
        switch(player_previous_lower_action){
        case 11: case 12: case 16: case 17: case 19: case 20: break;
        default: e->move_angle=-3.1415927f;
        }
        player_target_speed=player_armed_speed_scale;
        player_lower_action_step++;
    case 1:
        switch(((Input *)player_current_input)->dpad_is_idle){
        case 0:
            if(e->speed>player_target_speed){
                e->speed-=5.0f*player_frame_seconds;
                e->speed=e->speed>player_target_speed?e->speed:player_target_speed;
            }else{
                e->speed+=3.8f*player_frame_seconds;
                e->speed=e->speed>player_target_speed?player_target_speed:e->speed;
            }
            break;
        case 1:{
            e->speed=player_target_speed*__s_abs(((Input *)player_current_input)->left_stick_y);
            e->speed=0.4f*player_armed_speed_scale>e->speed?0.4f*player_armed_speed_scale:e->speed;
            player_animation_speed_change=-(anim[2]*(player_target_speed-e->speed))/player_target_speed;
            character_set_slot_animation_speed(e,2,player_animation_speed_change);
            break;
        }
        }
        e->applied_speed=e->speed;
        if(((Input *)player_current_input)->buttons[5]){
            float rate=1.5f*e->applied_speed;
            float max=1.5f*player_target_speed;
            int exceeds=1;
            if(rate<=max)exceeds=0;
            e->applied_speed=exceeds?max:rate;
        }
        player_animation_speed_change=-(anim[2]*(player_target_speed-e->applied_speed))/player_target_speed;
        character_set_slot_animation_speed(e,2,player_animation_speed_change);
        if(e->move_angle>=0){
            if(e->move_angle!=3.1415927f)player_step_angle(&e->move_angle,3.1415927f,3.0f*player_frame_seconds);
        }else if(e->move_angle!=-3.1415927f)player_step_angle(&e->move_angle,-3.1415927f,3.0f*player_frame_seconds);
        if(!player_is_aiming_at_target){
            float scale=1.8f*player_turn_speed_scale;
            float offset,strength;
            switch(((Input *)player_current_input)->dpad_is_idle){
            case 0: offset=((Input *)player_current_input)->turn*scale; break;
            case 1:{
                float sign=((Input *)player_current_input)->turn;
                strength=((Input *)player_current_input)->left_stick_x;
                strength=__s_abs(strength);
                offset=scale*(sign*strength);
                break;
            }
            }
            e->turn_speed=offset;
        }
        break;
    }
}

void player_upper_armed_backward_turning(void *actor) { player_upper_armed_backward(actor); }

void player_lower_quick_turn_right_turning(void *actor) { player_lower_quick_turn(actor, 1); }

void player_upper_quick_turn_right_turning(void *actor) { player_upper_quick_turn(actor, 1); }

void player_lower_quick_turn_left_turning(void *actor)
{
    player_lower_quick_turn(actor, -1);
}

void player_upper_quick_turn_left_turning(void *actor)
{
    player_upper_quick_turn(actor, -1);
}

void player_lower_ledge_balance_turning(void *actor) { player_lower_ledge_balance(actor); }

void player_upper_ledge_balance_turning(int x) { player_upper_ledge_balance(x); }

void player_lower_ledge_recover_turning(void *actor) { player_lower_ledge_recover(actor); }

void player_upper_ledge_recover_turning(int x) { player_upper_ledge_recover(x); }

void player_lower_ledge_drop_turning(void *actor) { player_lower_ledge_drop(actor); }

void player_upper_ledge_drop_turning(int x) { player_upper_ledge_drop(x); }

void player_lower_fatal_fall_turning(void *actor) { player_lower_fatal_fall(actor); }

void player_upper_fatal_fall_turning(int x) { player_upper_fatal_fall(x); }

void player_lower_wall_hit_front_turning(void *actor) { player_lower_wall_hit_front(actor); }

void player_upper_wall_hit_front_turning(int x) { player_upper_wall_hit_front(x); }

void player_lower_wall_hit_right_turning(void *actor) { player_lower_wall_hit_right(actor); }

void player_upper_wall_hit_right_turning(int x) { player_upper_wall_hit_right(x); }

void player_lower_wall_hit_left_turning(void *actor) { player_lower_wall_hit_left(actor); }

void player_upper_wall_hit_left_turning(int x) { player_upper_wall_hit_left(x); }

void player_lower_damage_turning(void *actor) { player_lower_damage(actor); }

void player_upper_damage_turning(void *actor) { player_upper_damage(actor); }

 void player_lower_death_turning(void *x) { player_lower_death(x); }

void player_upper_death_turning(void *actor) { player_upper_death(actor); }

void player_lower_attack_turning(void *actor) { player_lower_attack(actor); }

/* The first conditional callee reads the context already in a0. */
void player_upper_attack_turning(void *actor) { if(player_weapon_can_cycle_targets()) player_cycle_target_directions(); player_upper_attack(actor); }

void player_lower_guard_hit_turning(void *actor) { player_lower_guard_hit(actor); }

void player_upper_guard_hit_turning(int x) { player_upper_guard_hit(x); }

void player_lower_place_bait_turning(void *actor) { player_lower_place_bait(actor); }

void player_upper_place_bait_turning(int x) { player_upper_place_bait(x); }

void player_lower_event_action_turning(void *actor) { player_lower_event_action(actor); }

void player_upper_event_action_turning(int x) { player_upper_event_action(x); }

void player_lower_special_idle_turning(void *actor) { player_lower_special_idle(actor); }

void player_upper_special_idle_turning(int x) { player_upper_special_idle(x); }

void player_lower_guard_raise_turning(void *actor) { player_lower_guard_raise(actor); }

void player_upper_guard_raise_turning(int x) { player_upper_guard_raise(x); }

void player_lower_guard_lower_turning(Motion *motion)
{
    player_lower_guard_lower(motion);
    if (player_is_aiming_at_target == 0) {

        Control *control = ((Control *)player_current_input);
        /* The control producer supplies mode 0 or mode 1 here. */
        float offset;
        switch (control->dpad_is_idle) {
        case 0:
            offset = 2.2f * (float)control->turn;
            break;
        case 1:
            offset = 2.2f * control->left_stick_x;
            break;
        }
        motion->offset = offset;
    }
}

void player_upper_guard_lower_turning(int x) { player_upper_guard_lower(x); }

void player_lower_guard_hold_turning(void *actor) { player_lower_guard_hold(actor); }

void player_upper_guard_hold_turning(void *actor) { player_upper_guard_hold(actor); }

void player_lower_downed_attack_turning(void *actor) { player_lower_downed_attack(actor); }

void player_upper_downed_attack_turning(int x) { player_upper_downed_attack(x); }

void player_choose_lower_action_turning(void)
{
    if (player_try_event_action()) return;
    if (player_try_ledge_fall()) return;
    if (player_try_death()) return;
    if (player_try_ledge_recover()) return;
    if (player_try_ledge_balance()) return;
    if (player_try_guard_hit()) return;
    if (player_try_damage()) return;
    if (player_try_wall_hit()) return;
    if (player_try_quick_turn()) return;
    if (player_try_place_bait()) return;
    if (player_try_downed_attack()) return;
    if (player_try_forward_turning()) return;
    if (player_try_backward_turning()) return;
    if (player_try_sidestep_left_turning()) return;
    if (player_try_sidestep_right_turning()) return;
    if (player_try_turn_turning()) return;
    if (player_try_look_at_focus()) return;
    if (player_try_look_end()) return;
    if (player_try_tired_idle()) return;
    if (player_try_long_idle()) return;
    player_try_idle();
}

void player_run_actions_turning(Obj *a0) {
    float x, z;
    Vec4 v;
    player_lower_turning_handlers[player_lower_action](a0);
    player_upper_turning_handlers[player_upper_action](a0);
    player_scale_move_animation();
    player_slow_in_water();
    a0->ff0 = a0->f108 * player_frame_seconds * math_sin(math_wrap_angle(a0->f34 + a0->f110));
    x = a0->ff0;
    a0->ff8 = a0->f108 * player_frame_seconds * math_cos(math_wrap_angle(a0->f34 + a0->f110));
    z = a0->ff8;
    a0->ff4 = player_frame_step ? a0->f10c : 0.0f;
    player_slow_on_slope(&x, &z);
    v.x = a0->ff0 * 500.0f;
    v.y = a0->ff4 * 500.0f;
    v.z = a0->ff8 * 500.0f;
    character_move_by(a0, &v);
    player_run_turn_speed = a0->f100;
    a0->f34 = math_wrap_angle(a0->f34 + a0->f100 * player_frame_seconds);
}

void player_choose_actions_turning(int arg0)
{
    player_choose_lower_action_turning();
    player_choose_upper_action((void *)arg0);
    player_match_lower_to_upper_action((void *)arg0);
}
