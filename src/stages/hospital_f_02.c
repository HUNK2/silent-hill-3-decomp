/* Stage file hospital_f_02. */

#include "vector.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "stages/hospital_f_02.h"
#include "game/effect/screen_fade.h"
#include "game/event/event_common.h"
#include "game/event/event_main.h"
#include "game/file/file_server_requests.h"
#include "game/graphics/picture_2d.h"
#include "game/input/cursor_hit_areas.h"
#include "game/input/pad_manager.h"
#include "game/input/screen_cursor.h"
#include "game/main/frame_time.h"
#include "game/main/global_flags.h"
#include "game/main/mode_stack.h"
#include "game/main/result_statistics.h"
#include "game/map/room_lookup.h"
#include "game/memory/memory_segments.h"
#include "game/player/player_access.h"
#include "game/sound/sd_sound_control.h"

typedef struct Small Small;
typedef struct Input Input;

#define CHECK(n) ((event_flags_0[(n) >> 5] >> ((n) & 31)) & 1)
#define SET(n) (event_flags_0[(n) >> 5] |= 1u << ((n) & 31))
#define CLEAR(n) (event_flags_0[(n) >> 5] &= ~(1u << ((n) & 31)))

/* Matrix, room-state and sound fields are inferred from the observed accesses. */

struct Small {
    int handle;
    int id;
    int token;
    short flags;
    short pad;
    char reserved10[0x894];
    float active;
    int item;
};
typedef struct { int handle,id,token; char pad[0x34]; short active,flags; } Large;
struct Input {
    unsigned char work[2208];
    int step;
    float delay;
    int digit;
    unsigned int expect;
    int current;
};
typedef struct {unsigned value,unused[6];} Selection;
/* Entry fields, output layout, and external signatures are provisional. Coordinates are integral in the source table and converted at the call. */
typedef struct { int reserved[3],x,y,z,r; } Entry;
typedef struct { short type,id; int x,z; short y,angle,value,pad[2],state; } Entry_f6e200;
typedef struct { int reserved; short type,id; char pad[8]; float x,y,z; char work[8]; float angle; char extra[8]; int value,state, unused[2]; } Spawn;

/* Draw four distinct digits from the shrinking pool 1 through 9. */
typedef struct { unsigned char work[0x2a4]; unsigned keypad_code; } Puzzle_f6ecc0;

extern void *character_find(short, short);
extern void *character_spawn(Spawn *);
extern int character_can_spawn_entry(Entry_f6e200 *);
extern int event_play_cutscene(void *, void *);
extern void event_get_locator_matrices(Matrix **, int *, int);
extern void event_sound_update_loop(int,const float *,int,int,int,float,float);
extern int event_sound_start_loop(int, Vector *, int, int, float, float);
extern void picture_draw(Large *);
extern void picture_upload(Small *);
extern unsigned math_random_int(void);
extern void memory_clear(void *, unsigned int);
extern void light_add_point_character(const Vector *, const Vector *, const Vector *, int);
extern void deferred_callback_add(void *, void *, int);
extern int cursor_areas_add(int, float, float, float, float);
extern unsigned event_flags_32;
extern unsigned event_flags_512;
extern unsigned event_flags_544;
extern unsigned event_flags_576;
extern unsigned event_flags_1440;
extern unsigned event_flags_1472;
extern unsigned event_flags_1824;
extern unsigned event_flags_2528;
extern unsigned event_flags_3040;
extern int hospital_f_keypad_code;
extern int hospital_f_02_start_phone_ring(void);
extern void hospital_f_02_keypad_draw_background(Small *a);
static void hospital_f_02_keypad_pre_buttons_empty(Small *p);
static void hospital_f_02_keypad_idle_button_empty(Small *p,int item);
extern char hospital_f_02_keypad_draw_alt;
extern unsigned short hospital_f_02_keypad_get_cursor_area(void);
extern int hospital_f_02_keypad_update_input(Input *p);
extern Entry_f6e200 hospital_f_02_character_placements[];
extern unsigned char hospital_f_02_phone_scene_cutscene_record[];
extern unsigned char hospital_f_02_phone_scene_cutscene_fades[];
extern Selection hospital_f_02_keypad_buttons_shifted_base[];
extern Entry hospital_f_02_keypad_buttons[];
extern int hospital_f_02_nurse_numbers[];
extern int hospital_f_02_elevator_step;
extern float hospital_f_02_elevator_elapsed_seconds;
extern int hospital_f_02_room_is_started;
extern int hospital_f_02_view_picture_dle_step;
extern int hospital_f_02_phone_scene_step;
extern int hospital_f_02_phone_ring_sound_handle;
extern int D_01f6ffc4;
extern float hospital_f_02_phone_ring_sound_volume;
extern float D_01f6ffcc;
extern float D_01f6ffd0;

void hospital_f_02_update_phone_ring(void)
{
    extern const float hospital_f_02_phone_ring_sound[];
    if((event_flags_512>>22)&1)
        event_sound_update_loop(14600,hospital_f_02_phone_ring_sound,0,0,hospital_f_02_phone_ring_sound_handle,1.0f,5000.0f);
}

/* These two stage-local callbacks have empty bodies. */
static void hospital_f_02_keypad_pre_buttons_empty(Small *p) {}

static void hospital_f_02_keypad_idle_button_empty(Small *p,int item) {}

void hospital_f_02_keypad_draw(Small *p)
{
    int item;
    hospital_f_02_keypad_draw_background(p);
    hospital_f_02_keypad_pre_buttons_empty(p);
    for (item=0;item<10;++item)
        if (item!=p->item || !p->active)
            hospital_f_02_keypad_idle_button_empty(p,item);
}

int hospital_f_02_start_phone_ring(void)
{
    extern Vector hospital_f_02_phone_ring_sound;
    Matrix *matrices[4];
    int counts[4];
    memory_clear((unsigned char *)&hospital_f_02_phone_ring_sound, 48);
    D_01f6ffc4 = 0;
    D_01f6ffcc = 3.0f;
    D_01f6ffd0 = 3.0f;
    hospital_f_02_phone_ring_sound_volume = 1.0f;
    event_get_locator_matrices(matrices, counts, 4);
    sh3_copy_quad(&hospital_f_02_phone_ring_sound, &matrices[0]->row[3]);
    hospital_f_02_phone_ring_sound_handle = event_sound_start_loop(0x3908, &hospital_f_02_phone_ring_sound, 0, 0, hospital_f_02_phone_ring_sound_volume, 5000.0f);
    return 1;
}

int hospital_f_02_play_phone_scene(void)
{
    switch (hospital_f_02_phone_scene_step) {
    case 0:
        screen_fade_start(3, 0.5f);
        ++hospital_f_02_phone_scene_step;
        /* fall through */
    case 1:
        if (!screen_fade_get_state(2)) return 0;
        event_flags_512 &= ~0x400000u;
        event_sound_stop_loop(0x3908, hospital_f_02_phone_ring_sound_handle);
        ++hospital_f_02_phone_scene_step;
        /* fall through */
    case 2:
        if (!event_play_cutscene(hospital_f_02_phone_scene_cutscene_record, hospital_f_02_phone_scene_cutscene_fades)) {
            event_flags_32 |= 0x40;
            return 0;
        }
        event_flags_32 &= ~0x40u;
        ++hospital_f_02_phone_scene_step;
        break;
    }
    screen_fade_start(5, 0.5f);
    return 1;
}

int hospital_f_02_view_picture_dle(void)
{
    int done = 0;
    if (!((event_flags_544 >> 22) & 1)) {
        hospital_f_02_view_picture_dle_step = 1;
        event_reset_message();
        event_flags_544 |= 1u << 22;
        player_request_event_action(5);
    }
    switch (hospital_f_02_view_picture_dle_step) {
    case 1:
        if (!player_is_event_action_done()) return 0;
        hospital_f_02_view_picture_dle_step = 2;
        /* fall through */
    case 2:
        if (!event_show_picture_with_message(0x32, 0x47)) return 0;
        hospital_f_02_view_picture_dle_step = 3;
        break;
    case 3:
        player_request_event_action(6);
        hospital_f_02_view_picture_dle_step = 4;
        /* fall through */
    case 4:
        if (!player_is_event_action_done()) return 0;
        hospital_f_02_view_picture_dle_step = 5;
        /* fall through */
    default:
        event_flags_544 &= ~(1u << 22);
        event_flags_1440 |= 1u << 21;
        player_request_event_action(0);
        done = 1;
        break;
    }
    return done;
}

int hospital_f_02_view_picture_dlf(void)
{
    mode_stack_push();
    if(!mode_stack_get()) player_request_event_action(0x2);
    mode_stack_pop();
    if(!event_show_picture_with_message(0x33,0x48)) return 0;
    event_flags_1440 |= 0x400000;
    player_request_event_action(0);
    return 1;
}

int hospital_f_02_view_picture_dlh(void)
{
    mode_stack_push();
    if(!mode_stack_get()) player_request_event_action(0x2);
    mode_stack_pop();
    if(!event_show_picture_with_message(0x35,0x49)) return 0;
    event_flags_1440 |= 0x1000000;
    player_request_event_action(0);
    return 1;
}

void hospital_f_02_keypad_draw_background(Small *a)
{
    Large *b=(Large *)((char *)a+0x20);
    a->handle=(int)picture_get_buffer(1);
    a->id=-1;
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

 void hospital_f_02_keypad_queue_draw(void *x) { deferred_callback_add(&hospital_f_02_keypad_draw_alt, x, 1); }

 unsigned short hospital_f_02_keypad_get_cursor_area(void) { float a,b; cursor_get_position(&a,&b); return cursor_areas_find_at(a,b); }

int hospital_f_02_keypad_update_input(Input *p)
{
    extern int hospital_f_02_keypad_get_cursor_area(void);
    int selection;
    float zero;
    unsigned digit;
    game_data_add_play_time();
    screen_cursor_update();
    if (!(p->delay<=(zero=0.0f))) {
        float dt=frame_get_seconds();
        p->delay-=dt;
        return 0;
    }
    if (p->current==p->expect) return 2;
    selection=hospital_f_02_keypad_get_cursor_area();
    if (pad_is_action_on_in_mode(0,0,1,2)) return 1;
    if (pad_is_action_on_in_mode(0,0,1,1)) {
        if (selection) {
            p->digit=hospital_f_02_keypad_buttons_shifted_base[selection].value;
            p->current&=0xffff0fff;
            p->current=(int)((unsigned)p->current << 4);
            digit=p->digit;
            p->current+=digit;
            p->delay=0.25f;
            sound_se_play(14503, 1.0f, 0.0f);
        }
    }
    return 0;
}

static inline void sendSound(int id, float volume, float pan)
{
    sound_se_play(id, volume, pan);
}
static inline void playSound(int id)
{
    sendSound(id, 1.0f, 0.0f);
}
void hospital_f_02_keypad_init(int *p)
{
    int i;
    Entry *e;
    screen_cursor_init();
    cursor_areas_clear();
    for(i=0,e=hospital_f_02_keypad_buttons;i<10;++i,++e) cursor_areas_add((unsigned short)(i+1), e->x, e->y, e->z, e->r);
    memory_clear(p,0x8b4);
    p[0x8ac/4]=hospital_f_keypad_code;
    p[0x8b0/4]=0xffff;
    if ((event_flags_576>>24)&1) {
        playSound(0x4a3f);
        p[0x8a0/4]=0;
    } else p[0x8a0/4]=1;
}

/* SH3_RODATA 0x01f6ff00 */
int hospital_f_02_run_keypad(void)
{
    extern unsigned event_flags_0[];
    Input *p = memory_segment_get_address(9);
    if (!CHECK(524)) {
        SET(524);
        hospital_f_02_keypad_init((int *)p);
        player_request_event_action(2);
    }
    switch (p->step) {
    case 0:
        if (!event_show_message(0)) return 0;
        SET(3053);
        CLEAR(600);
        if (event_is_cancel_requested()) {
            CLEAR(524);
            player_request_event_action(0);
            return 1;
        }
        p->step = 1;
    case 1:
        event_reset_background_dim();
        event_start_screen_mode();
        picture_load_to_buffer(42, 1);
        picture_load_to_buffer(41, 0);
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        p->step = 2;
    case 2:
        if (file_server_is_request_done(0, 1) && screen_fade_get_state(2)) {
            screen_fade_start(5, 0.8f);
            p->step = 3;
        }
        break;
    case 3:
        hospital_f_02_keypad_queue_draw(p);
        if (screen_fade_get_state(4)) p->step = 4;
        break;
    case 4: {
        int status = hospital_f_02_keypad_update_input(p);
        if (status == 2) {
            sound_se_play(0x4a41, 1.0f, 0.0f);
            p->step = 7;
        } else if (status == 1) p->step = 5;
        hospital_f_02_keypad_queue_draw(p);
        break;
    }
    case 5:
        hospital_f_02_keypad_queue_draw(p);
        if (CHECK(525)) event_dim_background(1);
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        if (screen_fade_get_state(2)) p->step = 6;
        break;
    case 7:
        hospital_f_02_keypad_queue_draw(p);
        event_dim_background(1);
        if (event_show_message(1)) {
            p->step = 5;
            SET(525);
        }
        break;
    case 6: default:
        event_end_screen_mode();
        screen_fade_start(5, 0.8f);
        CLEAR(524);
        player_request_event_action(0);
        return 1;
    }
    return 0;
}

/* Placement and spawn layouts inferred from the strides and member accesses. */
void hospital_f_02_spawn_nse(void)
{
    int *ids, kind;
    Entry_f6e200 *e;
    Spawn work;
    event_flags_512 |= 0x20000000;
    if (((event_flags_2528 >> 20) & 1) || ((event_flags_32 >> 15) & 1)) return;
    for (ids=hospital_f_02_nurse_numbers; *ids; ids+=1) {
        if (!character_find((short)(0x203),(short)(*ids))) {
            for (e=hospital_f_02_character_placements; e && (kind=e->type); ++e) {
                if (kind == 0x203 && e->id == *ids) break;
            }
            if (e && character_can_spawn_entry(e)) {
                memory_clear(&work,sizeof(work));
                work.type=e->type;
                work.id=e->id;
                work.x=e->x;
                work.y=e->y;
                work.z=e->z;
                work.angle=(6.2831855f * e->angle) / 4096.0f;
                work.value=e->value;
                work.state=e->state;
                character_spawn(&work);
            }
        }
    }
}

int hospital_f_02_call_elevator(void)
{
    int result=0;
    if ((event_flags_576 >> 4 & 1) == 0) {
        event_flags_576 = event_flags_576 | 0x10;
        hospital_f_02_elevator_step = 0;
        hospital_f_02_elevator_elapsed_seconds = 0.0f;
        screen_fade_start(3,1.5f);
        event_start_screen_mode();
        sound_se_play(0x4a59, 1.0f, 0.0f);
    }
    hospital_f_02_elevator_elapsed_seconds += frame_get_seconds();
    switch(hospital_f_02_elevator_step) {
    case 0:
        if (hospital_f_02_elevator_elapsed_seconds < 0.5f) return 0;
        sound_se_play(0x4a58, 1.0f, 0.0f);
        ++hospital_f_02_elevator_step;
    case 1:
        if (hospital_f_02_elevator_elapsed_seconds < 1.5f) return 0;
        event_end_screen_mode();
        ++hospital_f_02_elevator_step;
        break;
    default:
        result=1;
        event_flags_576 = event_flags_576 & 0xffffffef;
        event_flags_1824 = event_flags_1824 | 1;
        event_flags_544 = event_flags_544 | 0x400;
        event_flags_3040 = event_flags_3040 | 0x8000;
        break;
    }
    return result;
}

int hospital_f_02_show_repeat_message(void)
{
    int dialog;
    if(!((event_flags_576>>19)&1)){
        player_request_event_action(2);
        event_flags_576 |= 0x80000;
    }
    dialog = ((event_flags_576>>16)&1) ? 0x52 : 0x51;
    if(!event_show_message(dialog)) return 0;
    if(!((event_flags_576>>16)&1)){
        event_flags_576 |= 0x10000;
        event_flags_1472 |= 0x200000;
    }
    event_flags_576 &= ~0x80000u;
    player_request_event_action(0);
    return 1;
}

/* SH3_RODATA 0x01f6ff20 */
void hospital_f_02_enter_room(void)
{
    extern unsigned event_flags_0[];
    int count;
    hospital_f_02_room_is_started = 0;
    if (!CHECK(545)) {
        hospital_f_02_init_stage();
        SET(545);
    }
    switch (map_get_room()) {
    case 173:
        SET(1829);
        break;
    case 175:
        if (CHECK(559) && !CHECK(569) && !CHECK(578) && !CHECK(37) && !CHECK(568)) {
            SET(567);
            SET(568);
        } else CLEAR(567);
        break;
    case 176:
        SET(1831);
        if (CHECK(556) && !CHECK(572) && !CHECK(578) && !CHECK(37) && !CHECK(44) && !CHECK(571)) {
            SET(571);
            SET(570);
        } else CLEAR(570);
        if (CHECK(598)) {
            CLEAR(598);
            SET(570);
        }
        break;
    case 179:
        count = 0;
        if (CHECK(559)) ++count;
        if (CHECK(562)) ++count;
        if (CHECK(565)) ++count;
        if (CHECK(569)) ++count;
        if (CHECK(572)) ++count;
        if (CHECK(576)) ++count;
        if (count >= 3) SET(577);
        else CLEAR(577);
        break;
    case 180:
        hospital_f_02_phone_scene_step = 0;
        break;
    case 174: case 177: case 178: default: break;
    }
}

void hospital_f_02_start_room(void)
{
    extern int hospital_f_02_start_phone_ring(void);
    hospital_f_02_room_is_started=1;
    switch(map_get_room()){
    case 0xb4:
        if((event_flags_512>>22)&1) hospital_f_02_start_phone_ring();
        break;
    }
}

/* SH3_RODATA 0x01f6fe80 */
/* SH3_RODATA 0x01f6fe90 */
/* SH3_RODATA 0x01f6fea0 */
static const Vector rangeValue = {{500.0f, 1250.0f, 0.0f, 0.0f}};
static const Vector colorValue = {{0.35f, 0.1f, 0.0f, 0.0f}};
static const Vector positionValue = {{140000.0f, 0.0f, 19525.0f, 0.0f}};
void hospital_f_02_add_room_light(void)
{
    Vector range = rangeValue;
    Vector color = colorValue;
    Vector position = positionValue;
    if (!global_flag_is_set(2)) light_add_point_character(&color, &range, &position, 0x200);
}

/* SH3_RODATA 0x01f6ff40 */
void hospital_f_02_update_room(void)
{
    extern unsigned event_flags_0[];
    if (!hospital_f_02_room_is_started) hospital_f_02_start_room();
    switch (map_get_room()) {
    case 172:
        if (!CHECK(525)) SET(1826);
        else CLEAR(1826);
        break;
    case 177:
        if (CHECK(540) && !CHECK(541)) hospital_f_02_spawn_nse();
        break;
    case 175:
        if (CHECK(567)) {
            event_set_map_part_flag(1);
            SET(1830);
        } else CLEAR(1830);
        break;
    case 176:
        if (CHECK(570)) {
            event_set_map_part_flag(1);
            SET(1832);
        } else CLEAR(1832);
        hospital_f_02_add_room_light();
        break;
    case 178:
        if (CHECK(592)) SET(1846);
        else CLEAR(1846);
        break;
    case 179:
        if (CHECK(577)) {
            event_set_map_part_flag(1);
            SET(1836);
        } else CLEAR(1836);
        break;
    case 180:
        hospital_f_02_update_phone_ring();
        if (!CHECK(38)) {
            event_set_map_part_flag(1);
            event_set_map_part_flag(2);
        }
        if (!CHECK(37)) SET(1837);
        else CLEAR(1837);
        break;
    case 173: case 174: default: break;
    }
}

#pragma divbyzerocheck on
void hospital_f_02_make_keypad_code(void)
{
    extern Puzzle_f6ecc0 event_flags_0;
    int available[9];
    int draw;
    Puzzle_f6ecc0 *p = &event_flags_0;
    event_flags_0.keypad_code = 0;
    for (draw = 0; draw < 9; ++draw)
        available[draw] = draw + 1;
    for (draw = 0; draw < 4; ++draw) {
        int k = (int)math_random_int() % (9 - draw);
        p->keypad_code <<= 4;
        p->keypad_code = available[k] + p->keypad_code;
        for (; k < 8 - draw; ++k)
            available[k] = available[k + 1];
    }
}
#pragma divbyzerocheck reset

void hospital_f_02_init_stage(void)
{
    if(!((event_flags_544>>2)&1)){
        hospital_f_02_make_keypad_code();
        event_flags_544 |= 4;
    }
}
