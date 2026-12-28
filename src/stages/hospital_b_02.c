/* Stage file hospital_b_02. */

#include "vector.h"
#include "ps2-helpers/ee-store-v1.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "stages/hospital_b_02.h"
#include "game/camera/camera_control.h"
#include "game/collision/collision_body.h"
#include "game/effect/falling_drops.h"
#include "game/effect/screen_fade.h"
#include "game/event/event_common.h"
#include "game/file/file_server_requests.h"
#include "game/graphics/picture_2d.h"
#include "game/input/pad_manager.h"
#include "game/input/screen_cursor.h"
#include "game/item/item_popup.h"
#include "game/lighting/shadow_volume.h"
#include "game/main/frame_time.h"
#include "game/main/global_flags.h"
#include "game/main/result_statistics.h"
#include "game/map/room_lookup.h"
#include "game/memory/memory_segments.h"
#include "game/player/player_access.h"
#include "game/save/game_data.h"
#include "game/sound/sd_sound_control.h"

typedef struct Item Item;
typedef struct Small Small;
typedef struct Area Area;
typedef struct Puzzle Puzzle;
typedef struct Entry2 Entry2;

#define CHECK(n) ((event_flags_0[(n) >> 5] >> ((n) & 31)) & 1)
#define SET(n) (event_flags_0[(n) >> 5] |= 1u << ((n) & 31))
#define CLEAR(n) (event_flags_0[(n) >> 5] &= ~(1u << ((n) & 31)))

typedef struct { int ladder_rung_count,mode,unused[2]; float ladder_info_x,ladder_info_height,ladder_info_z; } Position;
struct Item {
    int digit;
    int x;
    int y;
    int map_part;
    short shadow_part;
    short other;
    void *walls;
};
typedef struct { char pad[0x2a8]; unsigned lock_code, cylinder_lock_entry; int selected[6]; } Game;
struct Small {
    int handle;
    int from;
    int token;
    short flags;
    short pad;
};
typedef struct { int handle,id,token; char pad[0x34]; short active,flags; } Large;
/* Stage sprite fields inferred from write sizes and fixed-point coordinates.
   Assumes valid indices, finite animation values and in-range dimensions. */
typedef struct {
    void *texture;
    int first,last;
    short x0,y0,x1,y1,x2,y2,x3,y3;
    int u0,v0,u1,v1;
    unsigned char r,g,b,alpha;
    unsigned char blend[5];
    char unknown[11];
    short layer,flags;
} Draw;
typedef struct { void *texture; int first,last; short layer,reserved; } Texture;
typedef struct { Texture tex[2]; Draw images[32]; int step,mode; unsigned code; } Board;
struct Puzzle {
    unsigned char work[2208];
    int step;
    int status;
    int clock;
    int checkpoint;
};
typedef struct { Texture tex[2]; Draw images[32]; int step,mode,index; unsigned code; } Board_f6e250;
typedef struct { float x,y; } Vertex;
struct Area {
    char reserved00[0x4];
    int x;
    int y;
    Vertex cursor_corners[4];
};
typedef struct { int pad[3]; float x,y; } Point;
/* The high digit is selected by index 1 and the low digit by index 4. Index zero leaves the puzzle unchanged. */
typedef struct {
    char work[0x8a4];
    float timer;
    unsigned target, entered;
} Puzzle_f6e5e0;
/* Field names are inferred from the copy and clock comparison. */
typedef struct { char beforeClock[0x2a8]; int lock_code, cylinder_lock_entry; } GameState;
/* The region table supplies source and screen rectangles. Packet field names are provisional. */
typedef struct {
    void *texture;
    int first, last;
    short xy[8];
    int uv[4];
    unsigned char color[4], blend[5], reserved[11];
    short layers;
    short flags;
} DrawPacket;
typedef struct { int id, unused[5], x, y, u, v, cursor_area[4]; } Region;

struct Entry2 {
    int id;
    int current_floor_flag;
    int arrival_flag;
    int locator;
    char pad10[40];
};
typedef struct {
    char pad[0x8e0];
    Matrix pose;
    char pad920[0x10];
    int current;
    volatile int selected;
} State;
typedef struct {
    int id;
    int current_floor_flag;
    int arrival_flag;
    int locator;
    char pad10[0x18];
    int cursor_area[4];
} Entry_f6eeb0;
typedef struct {
    char pad0[0x8a0];
    Matrix pose;
    char pad8e0[0x50];
    int id;
    int flags;
    char pad938[0x18];
} State_f6eeb0;
/* Provisional elevator and floor fields. The destination is assumed to occur in the eight table entries. */
typedef struct {
    char data[0x8d4];
    float start, extra[15], end, other[2];
    int step, skip, state, choice, current, destination, mode, sound;
    float rate, elapsed, duration, height;
} Elevator;

typedef struct { char pad[0x20]; Vector position; } Object;

typedef struct { Vec4 rows[4]; } Matrix_f700c0;
typedef struct {
    unsigned flags[170];
    unsigned lock_code;
    int cylinder_lock_entry;
    unsigned lock_unused_digits[10];
} State_f705c0;

extern float *character_find(int, int);
extern int sound_se_play_at(int, const Vec4 *, int, int, float, float);
extern void event_get_locator_matrices(const void *, void *, int);
extern void event_sound_update_loop(int, float *, int, int, int, float, float);
extern int event_sound_start_loop(int, const void *, int, int, float, float);
extern void picture_draw(void *);
extern void picture_upload(void *);
extern void player_get_position(void *);
extern void player_get_rotation(float *);
extern int math_random_int(void);
extern void memory_clear(void *, unsigned int);
extern void background_part_set_matrix(int, const void *);
extern int background_part_copy_base_matrix(int, float *);
extern void light_add_point_character(const Vector *, const Vector *, const Vector *, int);
extern unsigned short character_get_animation_frame(void *);
extern void deferred_callback_add(void *, void *, int);
extern void cursor_areas_clear(void);
extern int cursor_areas_add(unsigned short, float, float, float, float);
extern unsigned short cursor_areas_find_at(float, float);
extern unsigned room_effect_get_room_205_phase(void);
extern unsigned event_flags_672;
extern unsigned event_flags_704;
extern unsigned event_flags_864;
extern unsigned event_flags_1504;
extern volatile unsigned int event_flags_1888;
extern volatile unsigned event_flags_1920;
extern unsigned event_flags_3168;
extern int hospital_b_02_lock_code;
extern int hospital_b_02_cylinder_lock_entry;
extern void hospital_b_02_oven_draw_background(Small *a);
extern void hospital_b_02_oven_draw_marks(Board *e);
extern char hospital_b_02_oven_draw_alt;
extern void hospital_b_02_lock_draw_background(Small *a);
extern void hospital_b_02_lock_draw_digits(Board_f6e250 *e);
extern char hospital_b_02_lock_draw_alt;
extern int hospital_b_02_lock_update_input(Puzzle_f6e5e0 *p);
extern void hospital_b_02_lock_init(Puzzle *event);
extern void hospital_b_02_elevator_draw_background(Small *a);
extern char hospital_b_02_elevator_draw_alt;
extern int hospital_b_02_elevator_update_input(State *state);
extern void hospital_b_02_elevator_init(State_f6eeb0 *state);
extern char hospital_b_02_room_208_floors[];
extern char hospital_b_02_room_200_fall_guard_walls[];
extern char hospital_b_02_ladder_walls[];
extern char hospital_b_02_room_208_fall_guard_walls[];
extern char hospital_b_02_room_204_fall_guard_walls[];
extern char hospital_b_02_room_203_fall_guard_walls[];
extern char hospital_b_02_room_207_after_walls[];
extern char hospital_b_02_room_207_before_walls[];
extern char hospital_b_02_falling_part_impact_vibration[];
extern char hospital_b_02_elevator_jolt_vibration[];
extern char hospital_b_02_elevator_ride_vibration[];
extern Item hospital_b_02_code_objects[];
extern Area hospital_b_02_lock_wheels[];
extern int hospital_b_02_elevator_step;
extern float hospital_b_02_elevator_elapsed_seconds;
extern int hospital_b_02_other_elevator_step;
extern float hospital_b_02_other_elevator_elapsed_seconds;
extern int hospital_b_02_room_is_started;
extern int hospital_b_02_prop_sound_handle;
extern int hospital_b_02_prop_cycle_sound_was_played;
extern float hospital_b_02_oven_open_elapsed_seconds;
extern int hospital_b_02_oven_open_step;
extern int hospital_b_02_blood_bag_step;

int hospital_b_02_open_oven(void)
{
    if (!((event_flags_672 >> 13) & 1)) {
        hospital_b_02_oven_open_step = 0;
        hospital_b_02_oven_open_elapsed_seconds = 0.0f;
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        event_flags_672 |= 0x2000;
        event_flags_864 |= 1u << 29;
        player_request_event_action(2);
    }
    switch (hospital_b_02_oven_open_step) {
    case 0:
        if (!screen_fade_get_state(2))
            return 0;
        sound_se_play(0x3afd, 1.0f, 0.0f);
        ++hospital_b_02_oven_open_step;
        break;
    }
    hospital_b_02_oven_open_elapsed_seconds += frame_get_seconds();
    if (hospital_b_02_oven_open_elapsed_seconds < 1.6f)
        return 0;
    screen_fade_start(5, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
    player_request_event_action(0);
    event_flags_672 &= ~0x2000u;
    event_flags_864 &= ~(1u << 29);
    return 1;
}

/* SH3_RODATA 0x01f74000 */
int hospital_b_02_run_cylinder_lock(void)
{
    extern unsigned event_flags_0[];
    Puzzle *p = memory_segment_get_address(9);
    if (!CHECK(687)) {
        SET(687);
        hospital_b_02_lock_init(p);
        SET(529);
        player_request_event_action(2);
    }
    switch (p->step) {
    case 0:
        event_reset_background_dim();
        event_start_screen_mode();
        picture_load_to_buffer(55, 1);
        picture_load_to_buffer(54, 0);
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        p->step = 1;
    case 1:
        if (file_server_is_request_done(0, 1) && screen_fade_get_state(2)) {
            screen_fade_start(5, 0.8f);
            p->step = 2;
        }
        break;
    case 2:
        hospital_b_02_cylinder_queue_draw(p);
        if (screen_fade_get_state(4)) p->step = 3;
        break;
    case 3: {
        int status = hospital_b_02_lock_update_input((Puzzle_f6e5e0 *)p);
        if (status == 2) {
            p->step = 6;
        } else if (status == 1) p->step = 4;
        hospital_b_02_cylinder_queue_draw(p);
        break;
    }
    case 4:
        event_dim_background(1);
        hospital_b_02_cylinder_queue_draw(p);
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        if (screen_fade_get_state(2)) p->step = 5;
        break;
    case 6:
        hospital_b_02_cylinder_queue_draw(p);
        event_dim_background(1);
        if (event_show_message(1)) {
            p->step = 4;
            SET(688);
        }
        break;
    case 5: default:
        event_end_screen_mode();
        screen_fade_start(5, 0.8f);
        CLEAR(687);
        hospital_b_02_cylinder_lock_entry = p->checkpoint;
        CLEAR(529);
        player_request_event_action(0);
        return 1;
    }
    return 0;
}

int hospital_b_02_lock_update_input(Puzzle_f6e5e0 *p)
{
    int selected;
    game_data_add_play_time();
    screen_cursor_update();
    if (p->entered == p->target) {
        sound_se_play(0x3aff, 1.0f, 0.0f);
        return 2;
    }
    selected = hospital_b_02_lock_get_wheel_at_cursor();
    if (pad_is_action_on_in_mode(0, 0, 1, 2))
        return 1;
    if (pad_is_action_on_in_mode(0, 0, 1, 1)) {
        int shift, digit;
        if (selected) {
            shift = (4 - selected) * 4;
            digit = (p->entered >> shift) & 15;
            ++digit;
            digit %= 10;
            p->entered &= ~(15u << shift);
            p->entered |= digit << shift;
            p->timer = 0.2f;
            sound_se_play(0x3afc, 1.0f, 0.0f);
        }
    }
    return 0;
}

/* SH3_RODATA 0x01f74020 */
int hospital_b_02_run_elevator(void)
{
    extern unsigned event_flags_0[];
    extern int hospital_b_02_elevator_buttons[][14];
    int i;
    Elevator *e = memory_segment_get_address(9);
    if (!CHECK(695)) {
        SET(695);
        hospital_b_02_elevator_init((State_f6eeb0 *)e);
        player_request_event_action(2);
    }
    switch (e->step) {
    case 0:
        event_reset_background_dim();
        event_start_screen_mode();
        picture_load_to_buffer(59, 1);
        picture_load_to_buffer(58, 0);
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        e->step = 1;
    case 1:
        if (!file_server_is_request_done(0, 1)) break;
        if (!screen_fade_get_state(2)) break;
        screen_fade_start(5, 0.8f);
        e->step = 2;
        break;
    case 2:
        hospital_b_02_elevator_queue_draw(e);
        if (screen_fade_get_state(4)) e->step = 3;
        break;
    case 3:
        e->choice = hospital_b_02_elevator_update_input((State *)e);
        if (e->choice) {
            screen_fade_start(4, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
            e->step = 4;
        }
        hospital_b_02_elevator_queue_draw(e);
        break;
    case 4:
        hospital_b_02_elevator_queue_draw(e);
        if (!screen_fade_get_state(2)) break;
        event_end_screen_mode();
        screen_fade_start(5, 0.8f);
        if (e->choice == 1) e->step = 8;
        else if (!e->destination) {
            e->destination = e->current;
            e->step = 7;
        } else {
            float pos[4];
            float distance;
            e->elapsed = 0.0f;
            distance = e->current - e->destination;
            e->duration = __s_abs(distance);
            e->duration = 1.5f + 7.0f * (e->duration - 1.0f) / 4.0f;
            e->duration += 2.0f;
            e->rate = (e->end - e->start) / (1.0f + (e->duration - 2.0f));
            e->step = 5;
            player_get_position(pos);
            e->sound = event_sound_start_loop(0x4a57, pos, 0, 0, 1.0f, 5000.0f);
            pad_vibration_play(0, 1.0f, hospital_b_02_elevator_jolt_vibration);
        }
        break;
    case 5:
        if (pad_is_action_on_in_mode(0, 0, 1, 4)) {
            event_sound_stop_loop(0x4a57, e->sound);
            e->skip = 1;
            e->step = 6;
        } else {
            float pos[4], matrix[16], offset;
            camera_set_shake_level(1);
            player_get_position(pos);
            event_sound_update_loop(0x4a57, pos, 0, 0, e->sound, 1.0f, 5000.0f);
            e->elapsed += frame_get_seconds();
            if (e->elapsed >= e->duration) {
                e->elapsed = e->duration;
                e->step = 6;
                event_sound_stop_loop(0x4a57, e->sound);
                sound_se_play(0x4a58, 1.0f, 0.0f);
                pad_vibration_play(0, 1.0f, hospital_b_02_elevator_jolt_vibration);
            } else pad_vibration_play(0, 1.0f, hospital_b_02_elevator_ride_vibration);
            if (e->elapsed > e->duration - 1.0f) {
                float rampTimeTotal = 2.0f;
                offset = e->rate / rampTimeTotal + e->rate * (e->duration - rampTimeTotal);
                offset += e->rate * (1.0f + e->elapsed - e->duration)
                        - e->rate * (1.0f + e->elapsed - e->duration)
                                  * (1.0f + e->elapsed - e->duration) / rampTimeTotal;
            } else if (e->elapsed > 1.0f) {
                offset = e->rate / 2.0f + e->rate * (e->elapsed - 1.0f);
            } else {
                offset = e->elapsed * (e->rate * e->elapsed) / 2.0f;
            }
            if (e->elapsed >= e->duration) e->height = e->end;
            else e->height = e->start + offset;
            background_part_copy_base_matrix(1, matrix);
            matrix[13] = e->height;
            background_part_set_matrix(1, matrix);
            if (e->step == 5) break;
        }
    case 6:
        if (pad_is_action_on_in_mode(0, 0, 1, 4)) e->skip = 1;
        camera_set_shake_level(0);
        e->elapsed += frame_get_seconds();
        if (!e->skip && e->elapsed < 1.0f + e->duration) break;
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
    case 7:
        for (i = 0; i < 8; ++i) if (e->destination == hospital_b_02_elevator_buttons[i][0]) break;
        SET(hospital_b_02_elevator_buttons[i][2]);
        if (hospital_b_02_elevator_buttons[i][4]) SET(hospital_b_02_elevator_buttons[i][4]);
        if (hospital_b_02_elevator_buttons[i][5]) SET(hospital_b_02_elevator_buttons[i][5]);
        CLEAR(700);
        CLEAR(701);
        CLEAR(702);
        CLEAR(703);
        CLEAR(709);
        e->step = 8;
    default:
        pad_vibration_stop(0);
        CLEAR(695);
        player_request_event_action(0);
        return 1;
    }
    return 0;
}

int hospital_b_02_call_elevator(void)
{
    int result=0;
    if ((event_flags_704 >> 4 & 1) == 0) {
        event_flags_704 = event_flags_704 | 0x10;
        hospital_b_02_elevator_step = 0;
        hospital_b_02_elevator_elapsed_seconds = 0.0f;
        screen_fade_start(3,1.5f);
        event_start_screen_mode();
        sound_se_play(0x4a59,1.0f,0.0f);
    }
    hospital_b_02_elevator_elapsed_seconds += frame_get_seconds();
    switch(hospital_b_02_elevator_step) {
    case 0:
        if (hospital_b_02_elevator_elapsed_seconds < 0.5f) return 0;
        sound_se_play(0x4a58,1.0f,0.0f);
        ++hospital_b_02_elevator_step;
    case 1:
        if (hospital_b_02_elevator_elapsed_seconds < 1.5f) return 0;
        event_end_screen_mode();
        ++hospital_b_02_elevator_step;
        break;
    default:
        result=1;
        event_flags_704 = event_flags_704 & 0xffffffef;
        event_flags_672 = event_flags_672 | 0x80000000;
        event_flags_1888 = event_flags_1888 | 0x2000000;
        event_flags_3168 = event_flags_3168 | 4;
        break;
    }
    return result;
}

int hospital_b_02_call_elevator_other(void)
{
    int result=0;
    if ((event_flags_704 >> 4 & 1) == 0) {
        event_flags_704 = event_flags_704 | 0x10;
        hospital_b_02_other_elevator_step = 0;
        hospital_b_02_other_elevator_elapsed_seconds = 0.0f;
        screen_fade_start(3,1.5f);
        event_start_screen_mode();
        sound_se_play(0x4a59,1.0f,0.0f);
    }
    hospital_b_02_other_elevator_elapsed_seconds += frame_get_seconds();
    switch(hospital_b_02_other_elevator_step) {
    case 0:
        if (hospital_b_02_other_elevator_elapsed_seconds < 0.5f) return 0;
        sound_se_play(0x4a58,1.0f,0.0f);
        ++hospital_b_02_other_elevator_step;
    case 1:
        if (hospital_b_02_other_elevator_elapsed_seconds < 1.5f) return 0;
        event_end_screen_mode();
        ++hospital_b_02_other_elevator_step;
        break;
    default:
        result=1;
        event_flags_704 = event_flags_704 & 0xffffffef;
        event_flags_672 = event_flags_672 | 0x10000000;
        event_flags_1888 = event_flags_1888 | 0x8000000;
        break;
    }
    return result;
}

void hospital_b_02_update_prop_sounds(void)
{
    float position[4];
    float distance;
    float *object = character_find(0x101f, 0x14e);
    event_sound_update_loop(0x3b00, object + 8, 0, 0, hospital_b_02_prop_sound_handle, 1.0f, 1000.0f);
    if (character_get_animation_frame(object) < 15) {
        hospital_b_02_prop_cycle_sound_was_played = 0;
    } else if (!hospital_b_02_prop_cycle_sound_was_played) {
        player_get_position(position);
        if (position[1] > -2514.0f)
            distance = position[1] - (-2514.0f);
        else
            distance = -2514.0f - position[1];
        if (distance <= 1000.0f) {
            sound_se_play(0x3b01, (1000.0f - distance) / 1000.0f, -0.7853982f);
            hospital_b_02_prop_cycle_sound_was_played = 1;
        }
    }
}

int hospital_b_02_climb_ladder(void)
{
    if(player_request_event_action(8)){
        Position *p=player_get_ladder_info();
        p->ladder_rung_count=33;
        p->ladder_info_x=20000.0f;
        p->ladder_info_height=0;
        p->ladder_info_z=-100131.25f;
        p->mode=0;
    }
    return 1;
}

int hospital_b_02_fill_bag_with_blood(void)
{
    if (!((event_flags_672 >> 10) & 1)) {
        event_flags_672 |= 0x400;
        hospital_b_02_blood_bag_step = 0;
        player_request_event_action(2);
        event_flags_672 |= 0x800;
        falling_drops_start(2, 1);
        item_popup_load(0x43);
        sound_se_play(0x3b02, 1.0f, 0.0f);
    }
    switch (hospital_b_02_blood_bag_step) {
    case 0:
        if (!event_show_message(0x30))
            return 0;
        ++hospital_b_02_blood_bag_step;
        item_popup_show(0x44, 0.2f);
        event_reset_message();
        sound_se_play(0x2b21, 1.0f, 0.0f);
        break;
    }
    if (!event_show_message(0x31))
        return 0;
    item_popup_hide(0.2f);
    player_request_event_action(0);
    event_flags_672 &= ~0x400u;
    return 1;
}

void hospital_b_02_show_code_objects(void)
{
    extern Game event_flags_0;
    /* The packed digits and selected entries are valid indices into the stage table. */
    Game *state = &event_flags_0;
    int i;
    if (game_data_get_riddle_level() >= 2) {
        Item *p;
        event_set_map_part_flag(28);
        for (i = 0, p = hospital_b_02_code_objects; i < 10; ++i, ++p) {
            if (p->map_part && p->map_part != 5) {
                event_set_map_part_flag(p->map_part);
                collision_add_dynamic_walls(p->walls);
            }
        }
        return;
    }
    {
        for (i = 0; i < 4; ++i) {
            Item *p = hospital_b_02_code_objects;
            p += (state->lock_code >> ((3 - i) * 4)) & 15;
            if (p->map_part) {
                event_set_map_part_flag(p->map_part);
                collision_add_dynamic_walls(p->walls);
            }
        }
        {
            int offset;
            Item *p;
            int j;
            for (j = 0, offset = 0; j < 6; ++j, offset += sizeof(int)) {
                p = hospital_b_02_code_objects;
                /* Offset 0x2b0 is the first element of selected. */
                p += *(int *)((unsigned char *)state + offset + 0x2b0);
                shadow_background_hide_begin(31);
                shadow_background_hide_part(31, p->shadow_part);
            }
        }
    }
}

void hospital_b_02_oven_draw_background(Small *a)
{
    Large *b=(Large *)((char *)a+0x20);
    a->handle=(int)picture_get_buffer(1);
    a->from=-1;
    a->token=-1;
    a->flags=0;
    picture_upload(a);
    memory_clear(b,sizeof(*b));
    b->handle=(int)picture_get_buffer(1);
    b->id=-1;
    b->token=-1;
    b->flags|=1;
    b->active=1;
    picture_draw(b);
}

void hospital_b_02_oven_draw_marks(Board *e)
{
    int i;
    Texture *tex=&e->tex[1];
    tex->texture=picture_get_buffer(0);
    tex->first=-1;
    tex->last=-1;
    tex->layer=2;
    picture_upload(tex);
    for(i=0;i<4;i++){
        Item *p=hospital_b_02_code_objects;
        int digit=(e->code>>((3-i)*4))&15;
        p+=digit;
        {
            int u=(i%2)*96;
            int v=(i/2)*128;
            int left=p->x-256;
            int top=p->y-256;
            int right=left+96;
            int bottom=top+128;
            Draw *d=&e->images[i+1];
            memory_clear(d,sizeof(*d));
            d->texture=picture_get_buffer(0);
            d->first=-1;
            d->last=-1;
            d->flags|=1;
            d->alpha=128;
            d->blend[0]=0;
            d->blend[1]=1;
            d->blend[2]=0;
            d->blend[3]=1;
            d->blend[4]=0;
            d->flags|=32;
            d->u0=u*16;
            d->v0=v*16;
            d->u1=(u+96)*16;
            d->v1=(v+128)*16;
            d->flags&=~8;
            d->flags|=4;
            d->x0=left*16;
            d->y0=top*16;
            d->x1=right*16;
            d->y1=top*16;
            d->flags|=2;
            d->x2=left*16;
            d->y2=bottom*16;
            d->x3=right*16;
            d->y3=bottom*16;
            d->flags|=128;
            d->layer=3;
            picture_draw(d);
        }
    }
}

void hospital_b_02_oven_draw(unsigned char * object0)
{
    int value2;

    hospital_b_02_oven_draw_background((Small *)object0);
    value2 = *(int *)(object0 + 0x8a4);
    if ((value2 < 2) != 0) {
        hospital_b_02_oven_draw_marks((Board *)object0);
    }
}

 void hospital_b_02_oven_queue_draw(void *x) { deferred_callback_add(&hospital_b_02_oven_draw_alt, x, 1); }

int hospital_b_02_oven_is_close_pressed(void *unused1)
{
    int result0;

    result0 = pad_is_action_on_in_mode(0, 0, 1, 0x80000);
    return (result0 != 0);
}

void hospital_b_02_oven_init(int *p)
{
    memory_clear(p,0x8ac);
    p[0x8a4/4]=(unsigned char)game_data_get_riddle_level();
    p[0x8a8/4]=hospital_b_02_lock_code;
    p[0x8a0/4]=0;
}

int hospital_b_02_oven_show_hard_hint(void)
{
    if(!event_show_picture_with_message(0xd9,0x23)) return 0;
    event_flags_1504 |= 0x20;
    return 1;
}

int hospital_b_02_view_oven(void)
{
    extern unsigned event_flags_0[];
    Puzzle *p = memory_segment_get_address(9);
    if (!CHECK(684)) {
        SET(684);
        hospital_b_02_oven_init((int *)p);
        player_request_event_action(2);
    }
    if (p->status >= 2) {
        if (!hospital_b_02_oven_show_hard_hint()) return 0;
        p->step = 5;
    }
    switch (p->step) {
    case 0:
        event_reset_background_dim();
        event_start_screen_mode();
        picture_load_to_buffer(57, 1);
        picture_load_to_buffer(56, 0);
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        p->step = 1;
    case 1:
        if (file_server_is_request_done(0, 1) && screen_fade_get_state(2)) {
            screen_fade_start(5, 0.8f);
            p->step = 2;
        }
        break;
    case 2:
        hospital_b_02_oven_queue_draw(p);
        if (screen_fade_get_state(4)) p->step = 3;
        break;
    case 3:
        if (hospital_b_02_oven_is_close_pressed(p)) p->step = 4;
        hospital_b_02_oven_queue_draw(p);
        break;
    case 4:
        hospital_b_02_oven_queue_draw(p);
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        if (screen_fade_get_state(2)) p->step = 5;
        break;
    default:
        event_end_screen_mode();
        screen_fade_start(5, 0.8f);
        CLEAR(684);
        player_request_event_action(0);
        return 1;
    }
    return 0;
}

void hospital_b_02_lock_draw_background(Small *a)
{
    Large *b=(Large *)((char *)a+0x20);
    a->handle=(int)picture_get_buffer(1);
    a->from=-1;
    a->token=-1;
    a->flags=0;
    picture_upload(a);
    memory_clear(b,sizeof(*b));
    b->handle=(int)picture_get_buffer(1);
    b->id=-1;
    b->token=-1;
    b->flags|=1;
    b->active=1;
    picture_draw(b);
}

void hospital_b_02_lock_draw_digits(Board_f6e250 *e)
{
    int i;
    Area *p;
    Texture *tex=&e->tex[1];
    tex->texture=picture_get_buffer(0);
    tex->first=-1;
    tex->last=-1;
    tex->layer=2;
    picture_upload(tex);
    for(i=0,p=hospital_b_02_lock_wheels;i<4;i++,p++){
        Draw *d;
        int digit=(e->code>>((3-i)*4))&15;
        int index=(digit+9)%10;
        int u=(index%4)*64;
        int v=(index/4)*48;
        int left=p->x-256;
        int top=p->y-256;
        int right=left+64;
        int bottom=top+48;
        d=&e->images[i+1];
        memory_clear(d,sizeof(*d));
        d->texture=picture_get_buffer(0);
        d->first=-1;
        d->last=-1;
        d->flags|=1;
        d->alpha=128;
        d->blend[0]=0;
        d->blend[1]=1;
        d->blend[2]=0;
        d->blend[3]=1;
        d->blend[4]=0;
        d->flags|=32;
        d->u0=u*16;
        d->v0=v*16;
        d->u1=(u+64)*16;
        d->v1=(v+48)*16;
        d->flags&=~8;
        d->flags|=4;
        d->x0=left*16;
        d->y0=top*16;
        d->x1=right*16;
        d->y1=top*16;
        d->flags|=2;
        d->x2=left*16;
        d->y2=bottom*16;
        d->x3=right*16;
        d->y3=bottom*16;
        d->flags|=128;
        d->layer=3;
        picture_draw(d);
    }
}

void hospital_b_02_lock_draw(int arg0)
{
    hospital_b_02_lock_draw_background((Small *)arg0);
    hospital_b_02_lock_draw_digits((Board_f6e250 *)arg0);
}

 void hospital_b_02_cylinder_queue_draw(void *x) { deferred_callback_add(&hospital_b_02_lock_draw_alt, x, 1); }

int hospital_b_02_lock_get_wheel_at_cursor(void)
{
    float x,y;
    int i,j;
    int offset;
    cursor_get_position(&x,&y);
    for(i=0,offset=0;i<4;++i,offset+=sizeof(Area)) {
        Area *a;
        j=0;
        a=(Area *)((char *)hospital_b_02_lock_wheels+offset);
        for(;j<4;++j) {
            Point *next=(Point *)((char *)a+((j+1)%4)*8);
            Point *here=(Point *)((char *)a+(j%4)*8);
            if(!((here[0].x-x)*(y-next[0].y)-(y-here[0].y)*(next[0].x-x)<=0.0f)) break;
        }
        if(j>=4) return i+1;
    }
    return 0;
}

void hospital_b_02_lock_init(Puzzle *event)
{
    extern GameState event_flags_0;
    GameState *state;
    screen_cursor_init();
    memory_clear(event, sizeof(*event));
    state = &event_flags_0;
    event->checkpoint = event_flags_0.cylinder_lock_entry;
    if (game_data_get_riddle_level() >= 2)
        event->clock = 0x9271;
    else
        event->clock = state->lock_code;
    event->step = 0;
}

void hospital_b_02_elevator_draw_background(Small *a)
{
    Large *b=(Large *)((char *)a+0x20);
    a->handle=(int)picture_get_buffer(1);
    a->from=-1;
    a->token=-1;
    a->flags=0;
    picture_upload(a);
    memory_clear(b,sizeof(*b));
    b->handle=(int)picture_get_buffer(1);
    b->id=-1;
    b->token=-1;
    b->flags|=1;
    b->active=1;
    picture_draw(b);
}

void hospital_b_02_elevator_upload_button(char *p)
{
    Small *e=(Small *)(p+16);
    e->handle=(int)picture_get_buffer(0);
    e->from=-1;
    e->token=-1;
    e->flags=2;
    picture_upload(e);
}

void hospital_b_02_elevator_draw_button(char *context, int region)
{
    extern Region hospital_b_02_elevator_buttons[];
    Region *entry = hospital_b_02_elevator_buttons;
    int index = 0;
    do {
        if (entry->id == region)
            break;
        ++index;
        ++entry;
    } while (index < 8);
    if (index < 8) {
        int u, v, x, y, right, bottom;
        DrawPacket *packet;
        u = entry->u + 1;
        v = entry->v + 1;
        x = entry->x - 255;
        y = entry->y - 255;
        right = x + 46;
        bottom = y + 46;
        packet=(DrawPacket *)(context+(index+1)*sizeof(DrawPacket)+0x20);
        memory_clear(packet,sizeof(*packet));
        packet->texture=picture_get_buffer(0);
        packet->first=-1;
        packet->last=-1;
        packet->flags|=1;
        packet->color[3]=0x80;
        packet->blend[0]=0;
        packet->blend[1]=1;
        packet->blend[2]=0;
        packet->blend[3]=1;
        packet->blend[4]=0;
        packet->flags|=0x20;
        packet->uv[0]=u*16;
        packet->uv[1]=v*16;
        packet->uv[2]=(u+46)*16;
        packet->uv[3]=(v+46)*16;
        packet->flags &= ~8;
        packet->flags |= 4;
        packet->xy[0]=x*16;
        packet->xy[1]=y*16;
        packet->xy[2]=right*16;
        packet->xy[3]=y*16;
        packet->flags |= 2;
        packet->xy[4]=x*16;
        packet->xy[5]=bottom*16;
        packet->xy[6]=right*16;
        packet->xy[7]=bottom*16;
        packet->flags |= 0x80;
        packet->layers=3;
        picture_draw(packet);
    }
}

void hospital_b_02_elevator_draw(char *p)
{
    int mode;
    hospital_b_02_elevator_draw_background((Small *)p);
    hospital_b_02_elevator_upload_button(p);
    mode=*(int *)(p+0x934);
    if(mode!=15) hospital_b_02_elevator_draw_button(p,mode);
}

 void hospital_b_02_elevator_queue_draw(void *x) { deferred_callback_add(&hospital_b_02_elevator_draw_alt, x, 1); }

int hospital_b_02_elevator_update_input(State *state)
{
    extern const Entry2 hospital_b_02_elevator_buttons[];
    Matrix *models[4];
    int counts[4];
    float x, y;
    int selection;

    game_data_add_play_time();
    screen_cursor_update();
    if (pad_is_action_on_in_mode(0, 0, 1, 2))
        return 1;

    cursor_get_position(&x, &y);
    selection = cursor_areas_find_at(x, y);
    if (pad_is_action_on_in_mode(0, 0, 1, 1)) {
        if (selection) {
            const Entry2 *entry;
            int id;
            sound_se_play(0x4a59, 1.0f, 0.0f);
            entry = &hospital_b_02_elevator_buttons[selection - 1];
            id = entry->id;
            if (!id || (state->current != id && entry->arrival_flag)) {
                state->selected = id;
                if (state->selected != 0) {
                    event_get_locator_matrices(models, counts, entry->locator);
                    sh3_store_matrix4(models[0], &state->pose);
                }
                return 3;
            }
        }
    }
    return 0;
}

void hospital_b_02_elevator_init(State_f6eeb0 *state)
{
    extern const Entry_f6eeb0 hospital_b_02_elevator_buttons[];
    extern unsigned int event_flags_0[];
    Matrix *models[4];
    int counts[4];
    const Entry_f6eeb0 *entry;
    int i;

    memory_clear(state, sizeof(*state));
    entry = hospital_b_02_elevator_buttons;
    for (i = 0; i < 8; ++i, ++entry) {
        int flag = entry->current_floor_flag;
        if (flag && ((event_flags_0[flag >> 5] >> (flag & 31)) & 1u))
            break;
    }
    state->id = entry->id;
    event_get_locator_matrices(models, counts, entry->locator);
    sh3_store_matrix4(models[0], &state->pose);
    screen_cursor_init();
    cursor_areas_clear();

    entry = hospital_b_02_elevator_buttons;
    for (i = 0; i < 8; ++i, ++entry)
        cursor_areas_add((unsigned short)(i + 1), entry->cursor_area[0], entry->cursor_area[1], entry->cursor_area[2], entry->cursor_area[3]);
    state->flags = 15;
}

void hospital_b_02_check_mirror_room_facing(void)
{
    float rotation[4];
    if (((event_flags_704 >> 11) & 1) || ((event_flags_704 >> 12) & 1)) return;
    if (room_effect_get_room_205_phase() >= 4 && ((event_flags_704 >> 13) & 1)) {
        player_get_rotation(rotation);
        if (rotation[1] > -0.7853982f && rotation[1] < 0.7853982f)
            event_flags_704 |= 1u << 12;
    }
}

/* SH3_RODATA 0x01f74040 */
void hospital_b_02_enter_room(void)
{
    extern volatile int hospital_b_02_falling_part_elapsed_seconds;
    extern volatile float hospital_b_02_falling_part_delay_seconds;
    extern volatile float hospital_b_02_falling_part_height;
    int room;
    unsigned int flags, stageFlags;
    if (!((event_flags_672 >> 22) & 1)) {
        hospital_b_02_make_lock_code();
        event_flags_672 |= 1u << 22;
    }
    room = map_get_room();
    hospital_b_02_room_is_started = 0;
    switch (room) {
    case 0xd0:
        hospital_b_02_prop_cycle_sound_was_played = 0;
        break;
    case 0xc9:
        event_flags_1888 |= 1u << 20;
        break;
    case 0xca:
        event_flags_1888 |= 1u << 22;
        break;
    case 0xc8:
        flags = event_flags_672;
        if (!(flags & 1))
            event_flags_672 = flags | 1;
        flags = event_flags_704;
        if (((flags >> 2) & 1) && !((flags >> 3) & 1))
            event_flags_704 = flags | 8;
        break;
    case 0xce:
        hospital_b_02_falling_part_elapsed_seconds = 0;
        stageFlags = event_flags_1888 | (1u << 26);
        hospital_b_02_falling_part_delay_seconds = 1.0f;
        flags = event_flags_672;
        hospital_b_02_falling_part_height = 1500.0f;
        event_flags_1888 = stageFlags;
        if (!((flags >> 29) & 1) && !((flags >> 30) & 1) &&
            !((flags >> 31) & 1) && !((flags >> 28) & 1))
            event_flags_672 = flags | (1u << 31);
        break;
    case 0xcf:
        if (game_data_get_riddle_level() == 0) {
            event_flags_672 |= 1u << 16;
            event_flags_672 |= 0x4000;
        }
        break;
    case 0xcb: case 0xcc: case 0xcd:
        break;
    }
}

/* SH3_RODATA 0x01f73fc0 */
/* SH3_RODATA 0x01f73fd0 */
/* SH3_RODATA 0x01f73fe0 */
static const Vector rangeValue = {{500.0f, 1250.0f, 0.0f, 0.0f}};
static const Vector colorValue = {{0.3f, 0.3f, 0.2f, 0.0f}};
static const Vector positionValue = {{19680.0f, -300.0f, 19810.0f, 0.0f}};
void hospital_b_02_add_character_light(void)
{
    Vector range = rangeValue;
    Vector color = colorValue;
    Vector position = positionValue;
    if (!global_flag_is_set(2)) light_add_point_character(&color, &range, &position, 0x200);
}

static inline int room_sound(float gain, float range, const Vector *position)
{
    return event_sound_start_loop(0x3b00, position, 0, 0, gain, range);
}
void hospital_b_02_start_room(void)
{
    extern unsigned int event_flags_0[];
    extern float hospital_b_02_falling_part_height;
    extern const Entry2 hospital_b_02_elevator_buttons[];
    extern Object *character_find(short, short);
    Matrix *models[4];
    int counts[4];
    Matrix pose;
    Matrix **modelsOut;
    const Entry2 *entry;
    Object *object;
    int room;
    float gain, range;

    hospital_b_02_room_is_started = 1;
    room = map_get_room();
    modelsOut = models;
    switch (room) {
    case 208:
        if (!(event_flags_0[21] & 1u)) {
            object = character_find(0x101f, 0x14e);
            hospital_b_02_prop_sound_handle = room_sound(gain = 1.0f, range = 1000.0f, &object->position);
        }
        break;
    case 202:
        if (!((event_flags_0[21] >> 11) & 1u))
            falling_drops_start(1, 0);
        else
            falling_drops_start(2, 0);
        break;
    case 206:
        event_get_locator_matrices(modelsOut, counts, 6);
        sh3_store_matrix4(models[0], &pose);
        pose.row[3].v[1] -= hospital_b_02_falling_part_height;
        background_part_set_matrix(2, &pose);

        entry = hospital_b_02_elevator_buttons;
        while (1) {
            int flag = entry->current_floor_flag;
            if ((event_flags_0[flag >> 5] >> (flag & 31)) & 1u)
                break;
            ++entry;
        }
        event_get_locator_matrices(models, counts, entry->locator);
        sh3_store_matrix4(models[0], &pose);
        background_part_set_matrix(1, &pose);
        break;
    }
}

/* SH3_RODATA 0x01f74070 */
void hospital_b_02_update_room(void)
{
    extern float hospital_b_02_falling_part_elapsed_seconds;
    extern float hospital_b_02_falling_part_delay_seconds;
    extern float hospital_b_02_falling_part_height;
    Vec4 viewer;
    const Matrix_f700c0 *views[4];
    Vec4 bounds;
    Matrix_f700c0 platform;
    Vec4 effect;
    const Matrix_f700c0 *model;
    Vec4 *position;
    float elapsed, height, timer;
    int mode;
    unsigned flags, control;

    if (hospital_b_02_room_is_started == 0)
        hospital_b_02_start_room();

    switch (map_get_room()) {
    case 204:
        if (player_is_fall_prevented()) {
            collision_add_dynamic_walls(hospital_b_02_room_204_fall_guard_walls);
            return;
        }
        break;
    case 201:
        hospital_b_02_add_character_light();
        break;
    case 200:
        if (player_is_fall_prevented())
            collision_add_dynamic_walls(hospital_b_02_room_200_fall_guard_walls);
        break;
    case 205:
        hospital_b_02_check_mirror_room_facing();
        break;
    case 203:
        if (player_is_fall_prevented())
            collision_add_dynamic_walls(hospital_b_02_room_203_fall_guard_walls);
        break;
    case 208:
        if (player_is_fall_prevented())
            collision_add_dynamic_walls(hospital_b_02_room_208_fall_guard_walls);
        hospital_b_02_update_prop_sounds();
        if (!(event_flags_672 & 1)) {
            player_get_position(&viewer);
            if (global_flag_is_set(0x12)) {
                collision_add_dynamic_walls(hospital_b_02_ladder_walls);
                if (!(viewer.y <= -1000.0f))
                    collision_add_dynamic_floors(hospital_b_02_room_208_floors);
                collision_begin_frame();
            }
            collision_add_dynamic_walls(hospital_b_02_ladder_walls);
            if (!(viewer.y <= -1000.0f))
                collision_add_dynamic_floors(hospital_b_02_room_208_floors);
            event_set_map_part_flag(1);
            event_flags_1920 |= 0x100;
            event_flags_1920 |= 0x200;
        } else {
            shadow_background_hide_begin(0x1d);
            shadow_background_hide_part(0x1d, 1);
            shadow_background_hide_part(0x1d, 2);
            shadow_background_hide_part(0x1d, 3);
            event_flags_1920 &= ~0x100u;
            event_flags_1920 &= ~0x200u;
        }
        break;
    case 202:
        if (!((event_flags_672 >> 11) & 1)) {
            event_set_map_part_flag(5);
            event_flags_1888 |= 0x200000;
        } else {
            event_flags_1888 &= ~0x200000u;
        }
        break;
    case 207:
        if (!((event_flags_672 >> 14) & 1)) {
            mode = 10;
            if (game_data_get_riddle_level() >= 2)
                event_set_map_part_flag(0x1b);
            else
                event_set_map_part_flag(mode);
            collision_add_dynamic_walls(hospital_b_02_room_207_before_walls);
            shadow_background_hide_begin(0x1f);
            shadow_background_hide_part(0x1f, 1);
            event_flags_1920 |= 0x80;
        } else {
            event_set_map_part_flag(0xb);
            collision_add_dynamic_walls(hospital_b_02_room_207_after_walls);
            control = event_flags_1920 & ~0x80u;
            flags = (event_flags_672 >> 17) & 1;
            event_flags_1920 = control;
            if (!flags) {
                event_set_map_part_flag(0x1a);
                event_flags_1920 |= 0x40;
            } else {
                event_flags_1920 &= ~0x40u;
            }
        }
        hospital_b_02_show_code_objects();
        break;
    case 206:
        if (!(hospital_b_02_falling_part_delay_seconds <= 0.0f)) {
            elapsed = frame_get_seconds();
            hospital_b_02_falling_part_delay_seconds -= elapsed;
        } else if (!(hospital_b_02_falling_part_height <= 0.0f)) {
            event_get_locator_matrices(views, &bounds, 6);
            model = views[0];
            sh3_store_matrix4(model, &platform);
            elapsed = frame_get_seconds();
            hospital_b_02_falling_part_elapsed_seconds += elapsed;
            timer = hospital_b_02_falling_part_elapsed_seconds;
            height = 1500.0f - (1500.0f * timer) * timer;
            hospital_b_02_falling_part_height = height;
            if (height <= 0.0f) {
                hospital_b_02_falling_part_height = 0.0f;
                sh3_transfer_quad(&platform.rows[3], position = &effect);
                sound_se_play_at(0x2b44, position, 0, 0, 1.0f, 10000.0f);
                pad_vibration_play(0, 1.0f, hospital_b_02_falling_part_impact_vibration);
            }
            platform.rows[3].y -= hospital_b_02_falling_part_height;
            background_part_set_matrix(2, &platform);
        }
        shadow_background_move_begin(0x2d);
        shadow_background_move_part(0x2d, 0x20, 2);
        break;
    }
}

#pragma divbyzerocheck on
void hospital_b_02_make_lock_code(void)
{
    extern State_f705c0 event_flags_0;
    int numbers[10];
    int i, j, pos;
    int found = 0;
    State_f705c0 *state = &event_flags_0;
    event_flags_0.lock_code = 0;
    for (i = 0; i < 10; i++) numbers[i] = i;
    for (i = 0; i < 4; i++) {
        pos = math_random_int() % (10 - i);
        state->lock_code <<= 4;
        state->lock_code += numbers[pos];
        if (numbers[pos] == 7) found = 1;
        for (j = pos; j < 9 - i; j++) numbers[j] = numbers[j + 1];
    }
    if (!found) {
        pos = (math_random_int() % 4) * 4;
        state->lock_code &= ~(15 << pos);
        state->lock_code |= 7 << pos;
    }
    for (i = 0; i < 10; i++) state->lock_unused_digits[i] = i;
    for (i = 0; i < 4; i++) {
        unsigned digit = (state->lock_code >> ((3 - i) * 4)) & 15;
        for (j = 0; j < 9 - i; j++) {
            if (state->lock_unused_digits[j] >= digit)
                state->lock_unused_digits[j] = state->lock_unused_digits[j + 1];
        }
    }
    state->cylinder_lock_entry = 0;
}
#pragma divbyzerocheck reset
