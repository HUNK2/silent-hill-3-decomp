/* Stage file hospital_f_01. */

#include "basic.h"
#include "vector.h"
#include "ps2-helpers/ee-floatword-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-store-v1.h"
#include "ps2-helpers/vu-projection-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "stages/hospital_f_01.h"
#include "game/collision/collision_body.h"
#include "game/effect/screen_fade.h"
#include "game/event/event_common.h"
#include "game/event/event_main.h"
#include "game/file/file_server_requests.h"
#include "game/graphics/draw_packet_list.h"
#include "game/graphics/gs_display.h"
#include "game/graphics/picture_2d.h"
#include "game/input/cursor_hit_areas.h"
#include "game/input/pad_manager.h"
#include "game/input/screen_cursor.h"
#include "game/main/frame_time.h"
#include "game/main/mode_stack.h"
#include "game/main/result_statistics.h"
#include "game/map/room_lookup.h"
#include "game/player/player_access.h"
#include "game/save/game_data.h"

typedef struct Small Small;
typedef struct Input Input;
typedef struct Entry Entry;

#define CHECK(n) ((event_flags_0[(n) >> 5] >> ((n) & 31)) & 1)
#define SET(n) (event_flags_0[(n) >> 5] |= 1u << ((n) & 31))
#define CLEAR(n) (event_flags_0[(n) >> 5] &= ~(1u << ((n) & 31)))

struct Small {
    char *handle;
    int from;
    int token;
    short flags;
    short pad;
};
typedef struct { char *handle; int id,token; char pad[0x34]; short active,flags; } Large;
typedef struct { char work[0x8a4]; float active; int item; } Event;
struct Input {
    unsigned char work[2208];
    int step;
    float delay;
    int digit;
    unsigned int expect;
    int current;
};
typedef struct {unsigned value,unused[6];} Selection;
/* Ten 28-byte records, with the last four coordinates stored as integers. */
struct Entry {
    char reserved00[0x4];
    int x;
    int y;
    int x_c;
    int y_10;
    int z;
    int r;
};
/* Matrix and sound parameter types are inferred from call sites. */

typedef float Matrix_f6e1c0[16] __attribute__((aligned(16)));
typedef float Vector_f6e1c0[4] __attribute__((aligned(16)));
typedef struct {
    unsigned char reserved00[0x29c];
    unsigned clock_time;
} GameData;
/* The four digits use a sheet of 64 by 112 pixel cells. Packet field names are provisional. */
typedef struct {
    void *texture;
    int first, last;
    short xy[8];
    int uv[4];
    unsigned char color[4], blend[5], reserved[11];
    short layers;
    short flags;
} DrawPacket;
typedef struct { int id, x, y; } Entry_f6e650;
typedef struct {
    char header[32];
    DrawPacket packets[32];
    int work[4];
    unsigned code;
} State;

typedef struct { int x, y, z, w; } FixedVertex __attribute__((aligned(16)));
typedef struct { int x, y, u, v, width, height, alpha; } Face;
typedef struct { char skip[0x8a8]; int hour, minute; } Clock;
typedef struct {
    char skip[8];
    unsigned short width;
    char skip2[15];
    unsigned char format;
    char skip3[2];
    unsigned char logWidth, logHeight;
} Texture;
typedef struct { unsigned char work[0x8a0]; int step, state[2], value; } Puzzle;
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
typedef struct { void *texture; int first,last; short layer,reserved; } Texture_f6f410;
typedef struct { Texture_f6f410 tex[2]; Draw images[32]; int step,mode,index; unsigned code; } Board;
/* The high digit is selected by index 1 and the low digit by index 4. An unselected digit uses index zero. */
typedef struct {
    char work[0x8a4];
    float timer;
    unsigned target, entered;
} Puzzle_f6f6c0;
/* The generated hour and minutes are stored as four decimal nibbles. */
typedef struct { char pad[0x29c]; int clock_time, dial_lock_entry; } Game;

extern void gs_packet_open(u64 tag, u64 count, unsigned int field, unsigned char type);
extern void gs_packet_next_tag(u64 tag, u64 registers);
extern Input *memory_segment_get_address(int);
extern int sound_se_play(int, float, float);
extern void event_get_locator_matrices(const void *, int *, int);
extern void event_sound_update_loop(int, const Vector_f6e1c0 *, int, int, int, float, float);
extern int event_sound_start_loop(int, Vector *, int, int, float, float);
extern void picture_draw(void *);
extern void picture_upload(void *);
extern int game_data_is_extra_new_game(void);
extern float math_wrap_angle(float);
extern void math_matrix_rotate_x(Matrix_f6e1c0 *, const Matrix_f6e1c0 *, float);
extern void math_matrix_rotate_z(float *out, const float *basis, float angle);
extern unsigned math_random_int(void);
extern void memory_clear(void *,int);
extern void math_matrix_multiply(void *, const void *, const void *);
extern void background_part_set_matrix(int, const Matrix_f6e1c0 *);
extern void deferred_callback_add(void *, void *, int);
extern int cursor_areas_add(unsigned short, float, float, float, float);
extern u64 *volatile draw_packet_write_cursor;
extern unsigned event_flags_512;
extern unsigned event_flags_544;
extern unsigned event_flags_576;
extern unsigned event_flags_1440;
extern unsigned event_flags_1792;
extern unsigned event_flags_3008;
extern unsigned hospital_f_01_clock_time;
extern int hospital_f_01_dial_lock_entry;
extern char hospital_f_01_keypad_draw_alt;
extern unsigned short hospital_f_01_keypad_get_cursor_area(void);
extern int hospital_f_01_keypad_update_input(Input *p);
extern void hospital_f_01_clock_draw_background(Small *base);
extern void hospital_f_01_clock_draw_digits(State *state);
extern void hospital_f_01_clock_draw_hand(const Clock *clock, int index);
extern char hospital_f_01_clock_draw_alt;
extern void hospital_f_01_dial_draw_background(Small *a);
extern void hospital_f_01_dial_draw_digits(Board *e);
extern char hospital_f_01_dial_draw_alt;
extern unsigned short hospital_f_01_dial_get_cursor_area(void);
extern char hospital_f_01_room_168_before_walls_a[];
extern char hospital_f_01_room_168_before_walls_b[];
extern char hospital_f_01_room_168_before_walls_c[];
extern Selection hospital_f_01_keypad_buttons_shifted_base[];
extern Entry hospital_f_01_keypad_buttons[];
extern Entry_f6e650 hospital_f_01_clock_digit_positions[];
extern Face hospital_f_01_clock_hand_sprites[];
extern Entry hospital_f_01_dial_wheels[];
extern int hospital_f_01_puzzle_message_step;
extern int hospital_f_01_elevator_step;
extern float hospital_f_01_elevator_elapsed_seconds;
extern float hospital_f_01_alarm_remaining_seconds;
extern int hospital_f_01_alarm_sound_handle;

int hospital_f_01_call_elevator(void)
{
    int result=0;
    if ((event_flags_576 >> 4 & 1) == 0) {
        event_flags_576 = event_flags_576 | 0x10;
        hospital_f_01_elevator_step = 0;
        hospital_f_01_elevator_elapsed_seconds = 0.0f;
        screen_fade_start(3,1.5f);
        event_start_screen_mode();
        sound_se_play(0x4a59,1.0f,0.0f);
    }
    hospital_f_01_elevator_elapsed_seconds += frame_get_seconds();
    switch(hospital_f_01_elevator_step) {
    case 0:
        if (hospital_f_01_elevator_elapsed_seconds < 0.5f) return 0;
        sound_se_play(0x4a58,1.0f,0.0f);
        ++hospital_f_01_elevator_step;
    case 1:
        if (hospital_f_01_elevator_elapsed_seconds < 1.5f) return 0;
        event_end_screen_mode();
        ++hospital_f_01_elevator_step;
        break;
    default:
        result=1;
        event_flags_576 = event_flags_576 & 0xffffffef;
        event_flags_1792 = event_flags_1792 | 0x2000;
        event_flags_544 = event_flags_544 | 0x200;
        event_flags_3008 = event_flags_3008 | 0x100000;
        break;
    }
    return result;
}

int hospital_f_01_view_picture_dlc(void)
{
    mode_stack_push();
    if(!mode_stack_get()) player_request_event_action(0x2);
    mode_stack_pop();
    if(!event_show_picture_with_message(0x30,0x27)) return 0;
    event_flags_1440 |= 0x80000;
    player_request_event_action(0);
    return 1;
}

int hospital_f_01_view_picture_dld(void)
{
    mode_stack_push();
    if(!mode_stack_get()) player_request_event_action(2);
    mode_stack_pop();
    event_flags_512|=0x20000;
    if(!event_show_picture_with_message(0x31,0x28)) return 0;
    {
        event_flags_512 &= ~0x20000u;
        event_flags_1440 |= 0x100000;
        player_request_event_action(0);
    }
    return 1;
}

int hospital_f_01_view_picture_arm(void)
{
    mode_stack_push();
    if (!mode_stack_get()) player_request_event_action(2);
    mode_stack_pop();
    if(!event_show_picture_with_message(0x2d,0x1d)) return 0;
    if (!((event_flags_1440>>14)&1)) event_flags_1440 |= 0x4000;
    if (!((event_flags_512>>14)&1)) event_flags_512 |= 0x4000;
    if (!((event_flags_576>>7)&1)) event_flags_576 |= 0x80;
    player_request_event_action(0);
    return 1;
}

int hospital_f_01_show_puzzle_message(void)
{
    extern unsigned event_flags_0[];
    int flag, text, level;
    if (!((event_flags_0[18] >> 11) & 1)) {
        if (!((event_flags_0[18] >> 10) & 1))
            hospital_f_01_puzzle_message_step = 0;
        else
            hospital_f_01_puzzle_message_step = 1;
        event_flags_0[18] |= 0x800;
        player_request_event_action(2);
    }
    level = game_data_get_riddle_level();
    if (level <= 0) {
        text = 0x19;
        flag = 0x5ab;
    } else if (level >= 2) {
        text = 0x1b;
        flag = 0x5ad;
    } else {
        text = 0x1a;
        flag = 0x5ac;
    }
    switch (hospital_f_01_puzzle_message_step) {
    case 0:
        if (!event_show_message(0x1c))
            return 0;
        if (event_is_cancel_requested())
            goto finish;
        ++hospital_f_01_puzzle_message_step;
        event_reset_message();
        break;
    }
    if (!event_show_message(text))
        return 0;
finish:
    player_request_event_action(0);
    event_flags_0[18] &= ~0x800u;
    if (!((event_flags_0[18] >> 10) & 1))
        event_flags_0[18] |= 0x400;
    if (!((event_flags_0[flag >> 5] >> (flag & 31)) & 1))
        event_flags_0[flag >> 5] |= 1u << (flag & 31);
    return 1;
}

void hospital_f_01_keypad_draw_background(Small *a)
{
    Large *b=(Large *)((char *)a+0x20);
    a->handle=picture_get_buffer(1);
    a->from=-1;
    a->token=-1;
    a->flags=0;
    picture_upload(a);
    memory_clear(b,sizeof(*b));
    b->handle=picture_get_buffer(1);
    b->id=-1;
    b->token=-1;
    b->flags|=1;
    b->active=1;
    picture_draw(b);
}

/* These two stage-local callbacks have empty bodies. */
static void hospital_f_01_keypad_pre_buttons_empty(Event *p) {}

static void hospital_f_01_keypad_idle_button_empty(Event *p,int item) {}

void hospital_f_01_keypad_draw(Event *p)
{
    int item;
    hospital_f_01_keypad_draw_background((Small *)p);
    hospital_f_01_keypad_pre_buttons_empty(p);
    for (item=0;item<10;++item)
        if (item!=p->item || !p->active)
            hospital_f_01_keypad_idle_button_empty(p,item);
}

void hospital_f_01_keypad_queue_draw(void *x) { deferred_callback_add(&hospital_f_01_keypad_draw_alt, x, 1); }

 unsigned short hospital_f_01_keypad_get_cursor_area(void) { float a,b; cursor_get_position(&a,&b); return cursor_areas_find_at(a,b); }

int hospital_f_01_keypad_update_input(Input *p)
{
    extern int hospital_f_01_keypad_get_cursor_area(void);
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
    selection=hospital_f_01_keypad_get_cursor_area();
    if (pad_is_action_on_in_mode(0,0,1,2)) return 1;
    if (pad_is_action_on_in_mode(0,0,1,1)) {
        if (selection) {
            p->digit=hospital_f_01_keypad_buttons_shifted_base[selection].value;
            p->current&=0xffff0fff;
            p->current=(int)((unsigned)p->current << 4);
            digit=p->digit;
            p->current+=digit;
            p->delay=0.25f;
            sound_se_play(14503,1.0f,0.0f);
        }
    }
    return 0;
}

void hospital_f_01_keypad_init(int *event)
{
    extern int sound_se_play(int, float, float);
    int i, difficulty;
    Entry *e;
    screen_cursor_init();
    cursor_areas_clear();
    for (i = 0, e = hospital_f_01_keypad_buttons; i < 10; ++i, ++e)
        cursor_areas_add(i + 1, e->x_c, e->y_10, e->z, e->r);
    memory_clear(event, 0x8b4);
    difficulty = game_data_get_riddle_level();
    if (difficulty == 0)
        event[0x8ac / 4] = 0x4639;
    else if (difficulty == 2)
        event[0x8ac / 4] = 0x4896;
    else
        event[0x8ac / 4] = 0x8634;
    event[0x8b0 / 4] = 0xffff;
    if ((event_flags_576 >> 23) & 1) {
        sound_se_play(0x4a3f, 1.0f, 0.0f);
        event[0x8a0 / 4] = 0;
    } else {
        event[0x8a0 / 4] = 1;
    }
}

/* SH3_RODATA 0x01f71600 */
int hospital_f_01_run_keypad(void)
{
    extern unsigned event_flags_0[];
    Input *p = memory_segment_get_address(9);
    if (!CHECK(522)) {
        SET(522);
        hospital_f_01_keypad_init((int *)p);
        player_request_event_action(2);
    }
    switch (p->step) {
    case 0:
        if (!event_show_message(0)) return 0;
        SET(3025);
        CLEAR(599);
        if (event_is_cancel_requested()) {
            CLEAR(522);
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
        hospital_f_01_keypad_queue_draw(p);
        if (screen_fade_get_state(4)) p->step = 4;
        break;
    case 4: {
        int status = hospital_f_01_keypad_update_input(p);
        if (status == 2) {
            sound_se_play(0x4a41, 1.0f, 0.0f);
            p->step = 7;
        } else if (status == 1) p->step = 5;
        hospital_f_01_keypad_queue_draw(p);
        break;
    }
    case 5:
        hospital_f_01_keypad_queue_draw(p);
        if (CHECK(523)) event_dim_background(1);
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        if (screen_fade_get_state(2)) p->step = 6;
        break;
    case 7:
        hospital_f_01_keypad_queue_draw(p);
        event_dim_background(1);
        if (event_show_message(1)) {
            p->step = 5;
            SET(523);
        }
        break;
    case 6: default:
        event_end_screen_mode();
        screen_fade_start(5, 0.8f);
        CLEAR(522);
        player_request_event_action(0);
        return 1;
    }
    return 0;
}

int hospital_f_01_start_clock_sound(void)
{
    extern Vector hospital_f_01_alarm_sound_position;
    Matrix *matrices[4];
    int counts[4];
    event_get_locator_matrices(matrices, counts, 7);
    sh3_copy_quad(&hospital_f_01_alarm_sound_position, &matrices[0]->row[3]);
    hospital_f_01_alarm_sound_handle = event_sound_start_loop(0x38a6, &hospital_f_01_alarm_sound_position, 0, 0, 1.0f, 7500.0f);
    hospital_f_01_alarm_remaining_seconds = 30.0f;
    return 1;
}

static inline void play_clock(float range, float gain, int id, const Vector_f6e1c0 *position, int handle)
{
    event_sound_update_loop(id, position, 0, 0, handle, gain, range);
}
int hospital_f_01_update_clock(void)
{
    extern GameData event_flags_0;
    extern Vector_f6e1c0 hospital_f_01_alarm_sound_position;
    const Matrix_f6e1c0 *model;
    int count[4];
    Matrix_f6e1c0 transform, rotation;
    Matrix_f6e1c0 *rotationPtr;
    GameData *game = &event_flags_0;
    unsigned bcd = hospital_f_01_clock_time;
    int hour = ((bcd >> 8) & 15) + ((bcd >> 12) & 15) * 10;
    int minute;
    float angle, elapsed;
    unsigned flags;

    if (hour > 12)
        hour -= 12;
    bcd = game->clock_time;
    minute = (bcd & 15) + ((bcd >> 4) & 15) * 10;
    event_get_locator_matrices(&model, count, 10);
    sh3_store_matrix4(model, &transform);
    angle = 6.28318548f * (720 - hour * 60 - minute);
    angle /= 720.0f;
    angle = math_wrap_angle(angle);
    sh3_vu_identity4(rotationPtr = &rotation);
    math_matrix_rotate_x(rotationPtr, rotationPtr, angle);
    math_matrix_multiply(&transform, &transform, &rotation);
    background_part_set_matrix(2, &transform);

    event_get_locator_matrices(&model, count, 9);
    sh3_store_matrix4(model, &transform);
    angle = 6.28318548f * (60 - minute);
    angle /= 60.0f;
    angle = math_wrap_angle(angle);
    sh3_vu_identity4(rotationPtr = &rotation);
    math_matrix_rotate_x(rotationPtr, rotationPtr, angle);
    math_matrix_multiply(&transform, &transform, &rotation);
    background_part_set_matrix(1, &transform);

    flags = event_flags_512;
    if ((flags >> 16) & 1) {
        const float range = 5000.0f;
        if (!((flags >> 17) & 1)) {
            float fullRange, gain;
            play_clock(fullRange = range, gain = 1.0f, 0x38a6, &hospital_f_01_alarm_sound_position, hospital_f_01_alarm_sound_handle);
            elapsed = frame_get_seconds();
            hospital_f_01_alarm_remaining_seconds -= elapsed;
        } else {
            float quietRange;
            play_clock(quietRange = range, 0.4f, 0x38a6, &hospital_f_01_alarm_sound_position, hospital_f_01_alarm_sound_handle);
        }
        if (hospital_f_01_alarm_remaining_seconds <= 0.0f) {
            event_flags_512 &= ~0x10000;
            event_sound_stop_loop(0x38a6, hospital_f_01_alarm_sound_handle);
        }
    }

    flags = event_flags_512;
    if (((flags >> 15) & 1) && (!((event_flags_576 >> 6) & 1) || ((flags >> 16) & 1)))
        event_flags_1792 |= 0x8000000;
    else
        event_flags_1792 &= ~0x8000000;

    event_set_map_part_flag(11);
    return 1;
}

void hospital_f_01_clock_draw_background(Small *base)
{
    Small *a=base+1;
    Large *b=(Large *)(base+2);
    a->handle=picture_get_buffer(1);
    a->from=-1;
    a->token=-1;
    a->flags=0;
    picture_upload(a);
    memory_clear(b,sizeof(*b));
    b->handle=picture_get_buffer(1);
    b->id=-1;
    b->token=-1;
    b->flags|=1;
    b->active=1;
    picture_draw(b);
}

void hospital_f_01_clock_upload_hands(char *p)
{
    Small *e=(Small *)(p);
    e->handle=picture_get_buffer(0);
    e->from=-1;
    e->token=-1;
    e->flags=2;
    picture_upload(e);
}

void hospital_f_01_clock_draw_digits(State *state)
{
    int i;
    int digit;
    int u;
    int v;
    int x, y;
    int right, bottom;
    Entry_f6e650 *entry;
    DrawPacket *packet;
    for (i = 0, entry = hospital_f_01_clock_digit_positions; i < 4; ++i, ++entry) {
        digit = (state->code >> ((3 - i) * 4)) & 15;
        u = digit % 5 * 64;
        v = digit / 5 * 112;
        x = entry->x - 256;
        y = entry->y - 256;
        right = x + 64;
        bottom = y + 112;
        packet = &state->packets[i + 4];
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
        packet->uv[2]=(u+64)*16;
        packet->uv[3]=(v+112)*16;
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
        packet->layers=6;
        picture_draw(packet);
    }
}

void hospital_f_01_clock_draw_hand(const Clock *clock, int index)
{
    Matrix_f6e1c0 matrix, rotation, identity, scale;
    Vector_f6e1c0 corners[4];
    FixedVertex projected[4];
    register int endU;
    register int endV;
    register int textureIndex;
    register const Texture *texture;
    register const Face *face = &hospital_f_01_clock_hand_sprites[index];
    register int u;
    register int v;
    float angle, left, top, right, bottom, extent;
    char *resource;
    int width, height, i, x, y;
    float q;
    u64 tex, uv0, uv1, uv2, uv3;

    if (index == 0) {
        angle = 6.28318548f * (clock->minute + 60 * clock->hour);
        angle /= 720.0f;
    } else if (index == 1) {
        angle = 6.28318548f * clock->minute;
        angle /= 60.0f;
    } else
        angle = 0.0f;

    resource = picture_get_buffer(0);
    texture = (const Texture *)(resource + *(const int *)(resource + 8));
    textureIndex = gs_display_get_picture_base();
    x = -face->x;
    y = -face->y;
    width = face->width;
    u = face->u;
    height = face->height;
    v = face->v;
    endU = u + width;
    endV = v + height;
    left = x;
    top = y;
    right = left + width;
    bottom = top + height;
    angle = math_wrap_angle(angle);

    sh3_vu_identity4(identity);
    math_matrix_rotate_z(rotation, identity, angle);
    sh3_vu_identity4(scale);
    scale[0] = 0.8f;
    scale[5] = 1.0f;
    q = 1.0f;
    math_matrix_multiply(matrix, scale, rotation);
    matrix[14] = 0.0f;
    matrix[12] = 2048.0f;
    corners[2][0] = left;
    matrix[13] = 2049.0f;
    corners[0][0] = left;
    corners[3][0] = right;
    corners[3][2] = 0.0f;
    corners[1][0] = right;
    corners[2][2] = 0.0f;
    corners[1][1] = top;
    corners[1][2] = 0.0f;
    corners[0][1] = top;
    corners[0][2] = 0.0f;
    corners[3][1] = bottom;
    corners[3][3] = 1.0f;
    corners[2][1] = bottom;
    corners[2][3] = 1.0f;
    corners[1][3] = 1.0f;
    corners[0][3] = 1.0f;
    for (i = 0; i < 4; ++i)
        sh3_project_vertex(corners[i], matrix, &projected[i]);

    gs_packet_open(0x1000000000008000ULL, 14, ((256 - face->alpha) & 0xffff) - 0x10000, 0);
    *draw_packet_write_cursor++ = 0;
    *draw_packet_write_cursor++ = 0x3f;
    *draw_packet_write_cursor++ = 0x3000d;
    *draw_packet_write_cursor++ = 0x47;
    *draw_packet_write_cursor++ = 0x44;
    *draw_packet_write_cursor++ = 0x42;
    gs_packet_next_tag(0xb400000000008000ULL, 0x53535353106ULL);

    tex = (u64)(long long)textureIndex |
          ((u64)(long long)((int)texture->width / 64) << 14) |
          ((u64)texture->format << 20) |
          ((u64)texture->logWidth << 26) |
          ((u64)texture->logHeight << 30) |
          0x2006c80400000000ULL;
    uv0 = ((u64)(long long)((int)((unsigned int)u << 4)) | ((u64)(long long)((int)((unsigned int)v << 4)) << 16));
    uv1 = ((u64)(long long)((int)((unsigned int)endU << 4)) | ((u64)(long long)((int)((unsigned int)v << 4)) << 16));
    uv2 = ((u64)(long long)((int)((unsigned int)u << 4)) | ((u64)(long long)((int)((unsigned int)endV << 4)) << 16));
    uv3 = ((u64)(long long)((int)((unsigned int)endU << 4)) | ((u64)(long long)((int)((unsigned int)endV << 4)) << 16));
    *draw_packet_write_cursor++ = tex;
    *draw_packet_write_cursor++ = 0x154;
    *draw_packet_write_cursor++ = ((u64)sh3_float_word(q) << 32) | 0x80808080ULL;
    *draw_packet_write_cursor++ = uv0;
    *draw_packet_write_cursor++ = ((u64)(long long)projected[0].x | ((u64)(long long)projected[0].y << 16) | ((u64)(long long)projected[0].z << 32));
    *draw_packet_write_cursor++ = uv1;
    *draw_packet_write_cursor++ = ((u64)(long long)projected[1].x | ((u64)(long long)projected[1].y << 16) | ((u64)(long long)projected[1].z << 32));
    *draw_packet_write_cursor++ = uv2;
    *draw_packet_write_cursor++ = ((u64)(long long)projected[2].x | ((u64)(long long)projected[2].y << 16) | ((u64)(long long)projected[2].z << 32));
    *draw_packet_write_cursor++ = uv3;
    *draw_packet_write_cursor++ = ((u64)(long long)projected[3].x | ((u64)(long long)projected[3].y << 16) | ((u64)(long long)projected[3].z << 32));
    gs_packet_close();
}

void hospital_f_01_clock_draw(void *p)
{
    hospital_f_01_clock_draw_background((Small *)p);
    hospital_f_01_clock_upload_hands((char *)p);
    if((unsigned char)game_data_get_riddle_level()==0) hospital_f_01_clock_draw_digits((State *)p);
    hospital_f_01_clock_draw_hand((const Clock *)p,0);
    hospital_f_01_clock_draw_hand((const Clock *)p,1);
    hospital_f_01_clock_draw_hand((const Clock *)p,2);
}

 void hospital_f_01_clock_queue_draw(void *x) { deferred_callback_add(&hospital_f_01_clock_draw_alt, x, 1); }

int hospital_f_01_clock_ask_stop_alarm(void *unused1)
{
    int dialog=((event_flags_512>>16)&1)?0x24:0x25;
    int result=0;
    if(event_show_message(dialog)){
        result=2;
        if((event_flags_512>>16)&1){
            if(!event_get_message_choice()){
                event_flags_512 &= ~0x10000u;
                event_flags_512 &= ~0x20000u;
                event_sound_stop_loop(0x38a6,hospital_f_01_alarm_sound_handle);
                result=1;
            } else result=1;
        }
    }
    return result;
}

void hospital_f_01_clock_init(char *p)
{
    extern unsigned event_flags_0[];
    unsigned *clock=event_flags_0;
    memory_clear(p,0x8b4);
    *(unsigned *)(p+0x8b0)=hospital_f_01_clock_time;
    *(int *)(p+0x8a8)=((hospital_f_01_clock_time>>8)&0xf)+((hospital_f_01_clock_time>>12)&0xf)*10;
    if(*(int *)(p+0x8a8)>12) *(int *)(p+0x8a8)-=12;
    *(int *)(p+0x8ac)=(clock[0x29c/4]&0xf)+((clock[0x29c/4]>>4)&0xf)*10;
    *(int *)(p+0x8a0)=0;
}

/* SH3_RODATA 0x01f71620 */
int hospital_f_01_run_clock(void)
{
    extern unsigned event_flags_0[];
    Input *p = memory_segment_get_address(9);
    if (!CHECK(530)) {
        SET(530);
        hospital_f_01_clock_init((char *)p);
        player_request_event_action(2);
        SET(529);
    }
    switch (p->step) {
    case 0:
        event_reset_background_dim();
        event_start_screen_mode();
        picture_load_to_buffer(36, 1);
        picture_load_to_buffer(35, 0);
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        p->step = 1;
    case 1:
        if (file_server_is_request_done(0, 1) && screen_fade_get_state(2)) {
            screen_fade_start(5, 0.8f);
            p->step = 2;
        }
        break;
    case 2:
        hospital_f_01_clock_queue_draw(p);
        if (screen_fade_get_state(4)) p->step = 3;
        break;
    case 3:
        hospital_f_01_clock_queue_draw(p);
        if (pad_is_action_on_in_mode(0, 0, 1, 0x80000)) p->step = 4;
        break;
    case 4: {
        int status = hospital_f_01_clock_ask_stop_alarm(p);
        if (status == 1) p->step = 5;
        else if (status == 2) p->step = 6;
        event_dim_background(1);
        hospital_f_01_clock_queue_draw(p);
        break;
    }
    case 5:
        event_dim_background(1);
        hospital_f_01_clock_queue_draw(p);
        if (pad_is_action_on_in_mode(0, 0, 1, 0x80000)) p->step = 6;
        break;
    case 6:
        event_dim_background(1);
        hospital_f_01_clock_queue_draw(p);
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        if (screen_fade_get_state(2)) p->step = 7;
        break;
    default:
        event_end_screen_mode();
        screen_fade_start(5, 0.8f);
        SET(582);
        CLEAR(530);
        CLEAR(529);
        player_request_event_action(0);
        return 1;
    }
    return 0;
}

void hospital_f_01_dial_draw_background(Small *a)
{
    Large *b=(Large *)((char *)a+0x20);
    a->handle=picture_get_buffer(1);
    a->from=-1;
    a->token=-1;
    a->flags=0;
    picture_upload(a);
    memory_clear(b,sizeof(*b));
    b->handle=picture_get_buffer(1);
    b->id=-1;
    b->token=-1;
    b->flags|=1;
    b->active=1;
    picture_draw(b);
}

void hospital_f_01_dial_draw_digits(Board *e)
{
    int i;
    Entry *p;
    Texture_f6f410 *tex=&e->tex[1];
    tex->texture=picture_get_buffer(0);
    tex->first=-1;
    tex->last=-1;
    tex->layer=2;
    picture_upload(tex);
    for(i=0,p=hospital_f_01_dial_wheels;i<4;i++,p++){
        Draw *d;
        int digit=(e->code>>((3-i)*4))&15;
        int u=(digit%5)*32;
        int v=(digit/5)*64;
        int left=p->x-256;
        int top=p->y-256;
        int right=left+32;
        int bottom=top+64;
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
        d->u1=(u+32)*16;
        d->v1=(v+64)*16;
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

void hospital_f_01_dial_draw(Board *board)
{
    hospital_f_01_dial_draw_background((Small *)board);
    hospital_f_01_dial_draw_digits(board);
}

 void hospital_f_01_dial_queue_draw(Puzzle *p) { deferred_callback_add(&hospital_f_01_dial_draw_alt, p, 1); }

 unsigned short hospital_f_01_dial_get_cursor_area(void) { float a,b; cursor_get_position(&a,&b); return cursor_areas_find_at(a,b); }

int hospital_f_01_dial_update_input(Puzzle_f6f6c0 *p)
{
    extern int hospital_f_01_dial_get_cursor_area(void);
    int selected;
    game_data_add_play_time();
    screen_cursor_update();
    if (p->entered == p->target)
        return 2;
    selected = hospital_f_01_dial_get_cursor_area();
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
            sound_se_play(0x38a4, 1.0f, 0.0f);
        }
    }
    return 0;
}

void hospital_f_01_dial_init(int *p)
{
    extern int cursor_areas_add(int,float,float,float,float);
    int i;
    Entry *e;
    screen_cursor_init();
    cursor_areas_clear();
    for(i=0,e=hospital_f_01_dial_wheels;i<4;++i,++e) cursor_areas_add((unsigned short)(i+1),e->x_c,e->y_10,e->z,e->r);
    memory_clear(p,0x8b0);
    p[0x8ac/4]=hospital_f_01_dial_lock_entry;
    p[0x8a8/4]=((int)hospital_f_01_clock_time);
    p[0x8a0/4]=0;
}

/* SH3_RODATA 0x01f71640 */
int hospital_f_01_run_dial_lock(void)
{
    extern unsigned event_flags_0[];
    Puzzle *p = (Puzzle *)memory_segment_get_address(9);
    int status;
    if (!CHECK(531)) {
        SET(531);
        hospital_f_01_dial_init((int *)p);
        SET(529);
        player_request_event_action(2);
    }
    switch (p->step) {
    case 0:
        if (!event_show_message(47)) break;
        p->step = 1;
    case 1:
        event_reset_background_dim();
        event_start_screen_mode();
        picture_load_to_buffer(38, 1);
        picture_load_to_buffer(37, 0);
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        p->step = 2;
    case 2:
        if (file_server_is_request_done(0, 1) && screen_fade_get_state(2)) {
            screen_fade_start(5, 0.8f);
            p->step = 3;
        }
        break;
    case 3:
        hospital_f_01_dial_queue_draw(p);
        if (screen_fade_get_state(4)) p->step = 4;
        break;
    case 4:
        status = hospital_f_01_dial_update_input((Puzzle_f6f6c0 *)p);
        if (status == 2) {
            sound_se_play(0x38a5, 1.0f, 0.0f);
            p->step = 7;
        } else if (status == 1) p->step = 5;
        hospital_f_01_dial_queue_draw(p);
        break;
    case 5:
        event_dim_background(1);
        hospital_f_01_dial_queue_draw(p);
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        if (screen_fade_get_state(2)) p->step = 6;
        break;
    case 7:
        hospital_f_01_dial_queue_draw(p);
        event_dim_background(1);
        if (event_show_message(1)) {
            p->step = 5;
            SET(532);
        }
        break;
    case 6: default:
        event_end_screen_mode();
        screen_fade_start(5, 0.8f);
        CLEAR(531);
        hospital_f_01_dial_lock_entry = p->value;
        SET(3048);
        CLEAR(529);
        player_request_event_action(0);
        return 1;
    }
    return 0;
}

void hospital_f_01_enter_room(void)
{
    extern unsigned event_flags_0[];
    if (!CHECK(544)) {
        hospital_f_01_set_random_clock_time();
        SET(544);
    }
    if (CHECK(528)) {
        CLEAR(529);
        CLEAR(528);
    }
    switch (map_get_room()) {
    case 166:
        if (CHECK(556) && !CHECK(562) && !CHECK(578) && !CHECK(37) && !CHECK(561))
            SET(560);
        else CLEAR(560);
        break;
    case 170:
        if (CHECK(556) && !CHECK(565) && !CHECK(578) && !CHECK(37) && CHECK(526) && !CHECK(564)) {
            SET(563);
            SET(564);
        } else CLEAR(563);
        break;
    case 169:
        SET(1815);
        SET(1816);
        SET(1817);
        break;
    case 167:
        if (game_data_is_extra_new_game() == 1) SET(591);
        else CLEAR(591);
        break;
    }
}

void hospital_f_01_update_room(void)
{
    extern unsigned event_flags_0[];
    int level;
    switch (map_get_room()) {
    case 166:
        if (CHECK(560)) {
            event_set_map_part_flag(1);
            SET(1807);
        } else CLEAR(1807);
        level = game_data_get_riddle_level();
        if (level <= 0) event_set_map_part_flag(9);
        else if (level == 1) event_set_map_part_flag(11);
        else event_set_map_part_flag(10);
        if (!CHECK(523)) {
            SET(1806);
            SET(1808);
        } else {
            CLEAR(1806);
            CLEAR(1808);
        }
        break;
    case 167:
        if (!CHECK(516)) {
            event_set_map_part_flag(11);
            SET(1810);
        } else CLEAR(1810);
        if (!CHECK(517)) {
            event_set_map_part_flag(10);
            SET(1809);
        } else CLEAR(1809);
        break;
    case 168:
        if (CHECK(37)) {
            event_set_map_part_flag(2);
            event_set_map_part_flag(3);
        } else {
            event_set_map_part_flag(1);
            collision_add_dynamic_walls(hospital_f_01_room_168_before_walls_a);
            collision_add_dynamic_walls(hospital_f_01_room_168_before_walls_b);
            collision_add_dynamic_walls(hospital_f_01_room_168_before_walls_c);
        }
        break;
    case 170:
        if (CHECK(563)) {
            event_set_map_part_flag(4);
            SET(1820);
        } else CLEAR(1820);
        hospital_f_01_update_clock();
        if (CHECK(532)) {
            event_set_map_part_flag(3);
            if (!CHECK(518)) {
                event_set_map_part_flag(1);
                SET(1818);
            } else CLEAR(1818);
        } else {
            event_set_map_part_flag(2);
            SET(1818);
        }
        break;
    }
}

void hospital_f_01_set_random_clock_time(void)
{
    extern Game event_flags_0;
    Game *state = &event_flags_0;
    int hour, minutes;
    event_flags_0.clock_time = 0;
    event_flags_0.dial_lock_entry = 0;
    if (game_data_get_riddle_level() == 2)
        hour = (int)math_random_int() % 12 + 12;
    else
        hour = (int)math_random_int() % 12 + 1;
    state->clock_time = (hour / 10) * 0x1000 + (hour % 10) * 0x100;
    minutes = (int)math_random_int() % 60;
    state->clock_time += minutes % 10 + (minutes / 10) * 16;
}
