/* input/player_input: 0x0012dcd0 to 0x0012ed00. The grouping is well supported. */

#include "ps2-helpers/ee-unary-v1.h"
#include "game/input/player_input.h"
#include "game/input/pad_manager.h"
#include "game/main/frame_time.h"
#include "game/player/player_status.h"

typedef struct { signed char b[64]; } Input;
typedef struct {
    signed char pending;
    char pad01[0x17];
    float wait;
    char pad1c[0xc];
    signed char edge;
    char pad29[0x13];
    float timeout;
} State;
typedef struct {
    char reserved[2];
    signed char enabled, blocked;
    char extra[16];
    float timer;
} State_12e240;
typedef struct { char pad[0x1c]; float right_stick_x,right_stick_y; } Input_12e2d0;
typedef struct {
    signed char f0;
    signed char f1;
    signed char f2;
    signed char f3;
    char pad4[0x10];
    float f14;
    float f18;
    char pad1C[0x8];
    unsigned char dpad_is_idle;
} Input_12e340;
typedef struct { char pad[0x14]; float x,y; } Input_12e3c0;
/* Inferred controller history and input thresholds. Needs static 0012e0e0 to preserve a1 during the combined byte computation. */
typedef struct { signed char b[20]; float axis[4]; unsigned char flags[12]; float values[4]; } Input_12e450;

extern unsigned char player_input_is_aim_held(void);
static int player_input_get_left_sidestep(void);
static int player_input_is_right_sidestep_joined(const unsigned char *arg);
static int player_input_is_left_sidestep_joined(void);
extern int player_get_weapon(void);
extern unsigned char option_get_walk_run_control(void);
extern int option_get_control_type(void);
extern float math_atan2_xy(float, float);
extern int memory_clear(void *, int);
extern float player_input_attack_hold_seconds;
extern float player_input_flick_stick_y;
extern float player_input_previous_flick_stick_y;
extern float player_input_flick_stick_x;
extern float player_input_previous_flick_stick_x;
extern Input_12e340 player_input_history_alt;
extern signed char player_input_attack_button;
extern signed char player_input_attack_button;
extern signed char player_input_run_button;
extern signed char player_input_sidestep_right_button;
extern signed char player_input_sidestep_left_button;
extern signed char player_input_zoom_press;
extern signed char player_input_check_press;
extern signed char player_input_item_menu_press;
extern signed char player_input_flashlight_press;
extern signed char player_input_map_press;
extern signed char player_input_supply_press;
extern signed char player_input_action_0_press;
extern signed char player_input_action_1_press;
extern signed char player_input_action_2_press;
extern signed char player_input_action_15_press;
extern float player_input_right_stick_x;
extern float player_input_right_stick_y;
extern unsigned char player_input_dpad_is_idle;
extern signed char player_input_previous_run_button;
extern signed char player_input_previous_attack_held;
extern signed char player_input_previous_forward_attack;
extern float sqrtf(float);

static int player_input_is_right_sidestep_joined(const unsigned char *arg)
{
    extern unsigned char player_input_history[];
    unsigned char *p = player_input_history;
    if (player_input_sidestep_left_button) {
        unsigned char mode = p[0x25];
        if ((mode & 12) >= 4 && (mode & 3) == 2)
            return 1;
    }
    return 0;
}

static int player_input_is_left_sidestep_joined(void)
{
    extern unsigned char player_input_history[];
    unsigned char *p = player_input_history;
    if (player_input_sidestep_right_button) {
        unsigned char mode = p[0x25];
        if ((mode & 3) > 0 && (mode & 12) == 8)
            return 1;
    }
    return 0;
}

int player_input_get_quick_turn(void)
{
    extern unsigned char player_input_history[];
    const unsigned char *state = player_input_history;
    int first = (signed char)player_input_is_right_sidestep_joined(state);
    int second = (signed char)player_input_is_left_sidestep_joined();
    if (first == 0 && second == 0)
        return 0;
    switch ((signed char)state[0x27]) {
    case -1:
        return -1;
    case 1:
        return 1;
    default:
        return first != 0 ? -1 : 1;
    }
}

int player_input_is_attack_long_held(void) {
    if (player_input_attack_button != 0) {
        player_input_attack_hold_seconds += frame_get_seconds();
    } else {
        player_input_attack_hold_seconds = 0.0f;
    }
    if (player_input_attack_hold_seconds >= 0.3f) {
        return 1;
    }
    return 0;
}

int player_input_is_attack_held(void) { return player_input_attack_button != 0; }

int player_input_is_attack_tapped(void) {
    extern signed char player_input_history[];
    signed char *p = player_input_history;
    if (player_input_previous_forward_attack == 0 && p[0x68] == 0 && p[4] == 0 && p[0x44] != 0) {
        return 1;
    }
    return 0;
}

int player_input_is_attack_pressed(void) {
    extern Input player_input_history[]; Input *p=player_input_history; if(!player_input_previous_attack_held && p->b[4]) { if(!p[1].b[4]) return 1; } return 0; }

int player_input_take_forward_attack(void)
{
    extern State player_input_history;
    State *state = &player_input_history;
    int ready;
    if ((unsigned char)option_get_control_type() == 0) {
        ready = state->pending != 0 || state->wait < 0.0f;
    } else {
        if (state->timeout > 0.0f)
            ready = 1;
        else
            ready = 0;
    }
    if (ready) {
        if (state->edge) {
            state->edge = 0;
            return 1;
        }
    }
    return 0;
}

signed char player_input_is_attack_started(void) { return (player_input_is_attack_pressed() != 0 || player_input_is_attack_long_held() != 0); }

int player_input_is_dpad_idle(void)
{
    extern signed char player_input_history[4];
    signed char *p = player_input_history;
    if (p[0] || p[1] || p[2] || p[3])
        return 0;
    return 1;
}

unsigned char player_input_is_run_on(void) {
    unsigned char v = player_input_run_button ? 1 : 0;
    if (option_get_walk_run_control() == 0) {
        return player_input_run_button;
    }
    return !v;
}

int player_input_is_run_pressed(void) {
    if (player_input_run_button != 0 && player_input_previous_run_button == 0) {
        return 1;
    }
    return 0;
}

/* Signature and global addresses provisional. */ unsigned char player_input_is_view_held(void) { return *(unsigned char *)0x3d46c6; }

/* Signature and global addresses provisional. */ unsigned char player_input_is_aim_held(void) { return *(unsigned char *)0x3d46c7; }

static inline float clamp(float value, float low, float high)
{
    return value < low ? low : value > high ? high : value;
}
float player_input_scale_axis(float axis)
{
    float value = clamp(sh3_unary_abs(axis), 0.0f, 0.875f);

    if (axis >= 0.0f)
        return value / 0.875f;
    return -(value / 0.875f);
}

int player_input_get_right_sidestep(void) {
    extern Input player_input_history[]; Input *p=player_input_history; if(p->b[8]) return p[1].b[8]?1:2; return 0; }

static int player_input_get_left_sidestep(void) {
    extern Input player_input_history[]; Input *p=player_input_history; if(p->b[9]) return p[1].b[9]?4:8; return 0; }

int player_input_get_turn(void) {
    extern State_12e240 player_input_history;
    State_12e240 *state = &player_input_history;
    if (state->blocked || state->timer < 0.0f) {
        return -1;
    }
    if (state->enabled || state->timer > 0.0f) {
        return 1;
    }
    return 0;
}

float player_input_get_right_stick_angle(void)
{
    float value0;
    float value1;

    value0 = player_input_right_stick_y;
    value1 = player_input_right_stick_x;
    return math_atan2_xy(-(value0), value1);
}

static inline float clamp01(float r)
{
    return r < 0.0f ? 0.0f : r > 1.0f ? 1.0f : r;
}
float player_input_get_right_stick_tilt(void)
{
    extern Input_12e2d0 player_input_history;
    float dx = player_input_history.right_stick_x, dy = player_input_history.right_stick_y;
    float r = sqrtf(dx*dx + dy*dy);
    return clamp01(r);
}

float player_input_get_move_angle(void) {
    Input_12e340 *in = &player_input_history_alt;
    float x;
    float y;

    if (in->dpad_is_idle == 1) {
        x = in->f18;
        y = in->f14;
    } else {
        x = 0.0f;
        y = 0.0f;
        if (in->f0 != 0) {
            x = -1.0f;
        }
        if (in->f1 != 0) {
            x = 1.0f;
        }
        if (in->f3 != 0) {
            y = -1.0f;
        }
        if (in->f2 != 0) {
            y = 1.0f;
        }
    }
    return math_atan2_xy(-x, y);
}

float player_input_get_move_strength(void)
{
    extern Input_12e3c0 player_input_history;
    Input_12e3c0 *input = &player_input_history;
    if (player_input_dpad_is_idle == 1) {
        float dx = input->x, dy = input->y;
        float r = sqrtf(dx*dx + dy*dy);
        return clamp01(r);
    }
    return 1.0f;
}

/* SH3_RODATA 0x003bd590 */
void player_input_update(void)
{
    extern Input_12e450 player_input_history[];
    extern int player_input_is_aim_held(void);
    int i;
    Input_12e450 *p=player_input_history;
    for(i=9;i>0;i--) p[i]=p[i-1];
    p->axis[0]=pad_get_stick_axis(0,18);
    p->axis[1]=pad_get_stick_axis(0,19);
    p->axis[2]=pad_get_stick_axis(0,16);
    p->axis[3]=pad_get_stick_axis(0,17);
    if(p->axis[0]<0.0f) p->axis[0]=0.5f;
    if(p->axis[1]<0.0f) p->axis[1]=0.5f;
    if(p->axis[2]<0.0f) p->axis[2]=0.5f;
    if(p->axis[3]<0.0f) p->axis[3]=0.5f;
    p->b[0]=pad_is_action_on(0,0,0x8);
    p->b[1]=pad_is_action_on(0,0,0x10);
    p->b[2]=pad_is_action_on(0,0,0x20);
    p->b[3]=pad_is_action_on(0,0,0x40);
    p->b[4]=pad_is_action_on(0,0,0x200);
    if(pad_is_action_on(0,1,1024)) p->b[5]=2;
    else if(pad_is_action_on(0,0,1024)) p->b[5]=1;
    else p->b[5]=0;
    p->b[6]=pad_is_action_on(0,0,0x2000);
    p->b[7]=pad_is_action_on(0,0,0x4000);
    p->b[8]=pad_is_action_on(0,0,0x80);
    p->b[9]=pad_is_action_on(0,0,0x100);
    p->b[12]=pad_is_action_on(0,1,0x1000);
    p->b[13]=pad_is_action_on(0,1,0x800);
    p->b[14]=pad_is_action_on(0,1,0x10000);
    p->b[16]=pad_is_action_on(0,1,0x1);
    p->b[17]=pad_is_action_on(0,1,0x2);
    p->b[18]=pad_is_action_on(0,1,0x4);
    p->b[19]=pad_is_action_on(0,1,0x8000);
    p->b[10]=pad_is_action_on(0,1,0x40000);
    p->b[15]=pad_is_action_on(0,1,0x20000);
    p->b[11]=pad_is_action_on(0,1,0x200);
    p->flags[0]=player_input_is_dpad_idle();
    if(!p->flags[0]) p->axis[1]=p->axis[0]=0.5f;
    p->flags[8]=player_input_is_run_pressed();
    p->flags[9]=player_input_is_run_on();
    p->flags[10]=player_input_is_view_held();
    p->flags[11]=player_input_is_aim_held();
    p->axis[0]-=0.5f;
    p->axis[0]*=2.0f;
    p->axis[1]-=0.5f;
    p->axis[1]*=2.0f;
    p->axis[2]-=0.5f;
    p->axis[2]*=2.0f;
    p->axis[3]-=0.5f;
    p->axis[3]*=2.0f;
    if(!player_can_sweep_attack()){
        if(!(unsigned char)option_get_control_type()){
            if(__s_abs(p->axis[0])<0.375f) p->axis[0]=0;
            if(__s_abs(p->axis[1])<0.375f) p->axis[1]=0;
        } else {
            if(__s_abs(p->axis[0])<0.375f && __s_abs(p->axis[1])<0.375f){
                p->axis[1]=0;
                p->axis[0]=0;
            }
        }
    } else {
        if(__s_abs(p->axis[0])<0.1875f) p->axis[0]=0;
        if(__s_abs(p->axis[1])<0.1875f) p->axis[1]=0;
    }
    if(__s_abs(p->axis[2])<0.375f) p->axis[2]=0;
    if(__s_abs(p->axis[3])<0.375f) p->axis[3]=0;
    p->axis[0]=player_input_scale_axis(p->axis[0]);
    p->axis[1]=player_input_scale_axis(p->axis[1]);
    p->axis[2]=player_input_scale_axis(p->axis[2]);
    p->axis[3]=player_input_scale_axis(p->axis[3]);
    p->values[0]=player_input_get_right_stick_angle();
    p->values[1]=player_input_get_right_stick_tilt();
    p->flags[1]=(signed char)player_input_get_right_sidestep()+(signed char)player_input_get_left_sidestep();
    p->flags[2]=player_input_get_quick_turn();
    p->flags[3]=player_input_get_turn();
    p->values[2]=player_input_get_move_angle();
    p->values[3]=player_input_get_move_strength();
    switch(player_get_weapon()){
    case 1: case 2: case 3: case 8: case 10: case 11: case 12: case 15: case 16: case 17: case 18:
        p->flags[6]=0;
        p->flags[4]=player_input_is_attack_held();
        p->flags[5]=player_input_is_attack_pressed();
        break;
    case 0: case 5: case 6: case 9: case 13: case 14:
        p->flags[4]=player_input_is_attack_long_held();
        p->flags[6]=player_input_take_forward_attack();
        p->flags[5]=player_input_is_attack_tapped();
        break;
    case 4: case 7:
        p->flags[4]=player_input_is_attack_long_held();
        p->flags[6]=0;
        p->flags[5]=player_input_is_attack_tapped();
        break;
    }
    p->flags[7]=player_input_is_attack_started();
}

 int player_input_clear(void) {
    extern char player_input_history; return memory_clear(&player_input_history, 0x280); }

 void *player_input_get_current(void) {
    extern char player_input_history; return &player_input_history; }

/* SH3_RODATA 0x003bd5e0 */
int player_input_take_button_press(int slot)
{
    int previous;
    switch(slot) {
    case 0: previous=player_input_check_press; player_input_check_press=0; break;
    case 1: previous=player_input_item_menu_press; player_input_item_menu_press=0; break;
    case 2: previous=player_input_flashlight_press; player_input_flashlight_press=0; break;
    case 3: previous=player_input_map_press; player_input_map_press=0; break;
    case 4: previous=player_input_supply_press; player_input_supply_press=0; break;
    case 5: previous=player_input_action_15_press; player_input_action_15_press=0; break;
    case 6: previous=player_input_action_2_press; player_input_action_2_press=0; break;
    case 7: previous=player_input_action_0_press; player_input_action_0_press=0; break;
    case 8: previous=player_input_action_1_press; player_input_action_1_press=0; break;
    case 9: previous=player_input_zoom_press; player_input_zoom_press=0; break;
    }
    return previous;
}

int player_input_is_stick_flicked(int direction)
{
    int active;
    switch (direction) {
    case 2:
        active = player_input_flick_stick_y > 0.0f;
        if (active)
            active = player_input_previous_flick_stick_y <= 0.0f;
        return active;
    case 4:
        active = player_input_flick_stick_x < 0.0f;
        if (active)
            active = player_input_previous_flick_stick_x >= 0.0f;
        return active;
    case 6:
        active = player_input_flick_stick_x > 0.0f;
        if (active)
            active = player_input_previous_flick_stick_x <= 0.0f;
        return active;
    case 8:
        active = player_input_flick_stick_y < 0.0f;
        if (active)
            active = player_input_previous_flick_stick_y >= 0.0f;
        return active;
    default:
        return 0;
    }
}

/* Reads both stick axes, maps 0..1 to -1..1, and applies a dead zone.
 * A negative reading means no input and is replaced by the centre. */
void player_input_update_flick_stick(void)
{
    player_input_previous_flick_stick_x = player_input_flick_stick_x;
    player_input_previous_flick_stick_y = player_input_flick_stick_y;
    player_input_flick_stick_x = pad_get_stick_axis(0, 0x12);
    player_input_flick_stick_y = pad_get_stick_axis(0, 0x13);
    if (player_input_flick_stick_x < 0.0f)
        player_input_flick_stick_x = 0.5f;
    if (player_input_flick_stick_y < 0.0f)
        player_input_flick_stick_y = 0.5f;
    player_input_flick_stick_x -= 0.5f;
    player_input_flick_stick_x *= 2.0f;
    player_input_flick_stick_y -= 0.5f;
    player_input_flick_stick_y *= 2.0f;
    if (sh3_unary_abs(player_input_flick_stick_x) < 0.375f)
        player_input_flick_stick_x = 0.0f;
    if (sh3_unary_abs(player_input_flick_stick_y) < 0.375f)
        player_input_flick_stick_y = 0.0f;
}
