/* Stage file hospital_f_03. */

#include "vector.h"
#include "ps2-helpers/ee-fpr-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-store-v1.h"
#include "ps2-helpers/ee-unary-v1.h"
#include "stages/hospital_f_03.h"
#include "game/camera/camera_control.h"
#include "game/effect/screen_fade.h"
#include "game/event/event_common.h"
#include "game/file/file_server_requests.h"
#include "game/graphics/picture_2d.h"
#include "game/input/screen_cursor.h"
#include "game/item/item_popup.h"
#include "game/main/frame_time.h"
#include "game/main/mode_stack.h"
#include "game/main/result_statistics.h"
#include "game/map/map_part_transform.h"
#include "game/map/room_lookup.h"
#include "game/memory/memory_segments.h"
#include "game/menu/message_text.h"
#include "game/player/player_access.h"
#include "game/save/game_data.h"
#include "game/sound/sd_sound_control.h"

typedef struct Small Small;
typedef struct Region Region;

struct Small {
    void *handle;
    int from;
    int token;
    short flags;
    short pad;
};
typedef struct { void *handle; int id,token; char pad[0x34]; short active,flags; } Large;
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
typedef struct { int id,x,y; } Slot;
#define CHECK(n) ((event_flags_0[(n) >> 5] >> ((n) & 31)) & 1)
#define SET(n) (event_flags_0[(n) >> 5] |= 1u << ((n) & 31))
#define CLEAR(n) (event_flags_0[(n) >> 5] &= ~(1u << ((n) & 31)))
typedef struct { unsigned char work[0x8a0]; int step; } Puzzle;
typedef struct { int pitch; int unused; volatile float fractionalPitch, roundedPitch; } PitchState;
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
struct Region {
    int id;
    int current_floor_flag;
    int arrival_flag;
    int locator;
    char extra_arrival_flags[0x8];
    int x;
    int y;
    int u;
    int v;
    int cursor_area[4];
};
/* The room flag, matrix and sound interfaces are inferred from their uses. */

typedef struct {
    char pad0[0x8a0];
    Matrix pose;
    char pad8e0[0x50];
    int id;
    int flags;
    char pad938[0x18];
} State;
/* Inferred flickering light state and brightness thresholds. */
typedef struct { int step,previous_step,map_part; float flicker,brightness,remaining_seconds,duration_seconds; } Light;
typedef struct { int model; float threshold; } Level;

typedef union { Vector *matrix; __int128 q; } Ref;
/* Draw four distinct digits from the shrinking pool 1 through 9. */
typedef struct { unsigned char work[0x2a4]; unsigned keypad_code; } Puzzle_f6fac0;
/* Button records are 56 bytes apart. Zero denotes no cursor hit. */
typedef struct { int id, current_floor_flag, arrival_flag; int rest[11]; } Button;
/* Provisional elevator and floor fields. The destination is assumed to occur in the six table entries. */
typedef struct {
    char data[0x920];
    int step, skip, state, choice, current, destination, mode, sound;
    float elapsed, duration;
} Elevator;

extern int pad_is_action_on_in_mode(int, int, int, int);
extern void pad_vibration_play(int, float, void *);
extern void pad_vibration_stop(int);
extern int event_play_cutscene(void *, void *);
extern void event_get_locator_matrices(void *, void *, int);
extern void event_sound_update_loop(int, const Vector *, int, int, int, float, float);
extern int event_sound_start_loop(int, const Vector *, int, int, float, float);
extern void picture_draw(void *);
extern void picture_upload(void *);
extern void player_get_position(float *);
extern float math_wrap_angle(float);
extern int math_random_int(void);
extern float math_random_float(void);
extern void memory_clear(void *, int);
extern void light_add_point_world(Vector *,Vector *,Vector *,int);
extern void deferred_callback_add(void *, void *, int);
extern void cursor_areas_clear(void);
extern int cursor_areas_add(unsigned short, float, float, float, float);
extern unsigned short cursor_areas_find_at(float, float);
extern unsigned event_flags_32;
extern unsigned event_flags_512;
extern unsigned event_flags_544;
extern unsigned event_flags_576;
extern unsigned event_flags_1440;
extern unsigned event_flags_1824;
extern unsigned hospital_f_keypad_code;
extern void hospital_f_03_photo_draw_background(Small *a);
extern void hospital_f_03_photo_draw_digits(Board *e);
extern char hospital_f_03_photo_draw_alt;
extern void hospital_f_03_elevator_draw_background(Small *a);
extern char hospital_f_03_elevator_draw_alt;
extern char hospital_f_03_elevator_jolt_vibration[];
extern char hospital_f_03_elevator_ride_vibration[];
extern unsigned char hospital_f_03_camera_scene_cutscene_record[];
extern unsigned char hospital_f_03_camera_scene_cutscene_fades[];
extern Slot hospital_f_03_photo_digit_positions[];
extern Level hospital_f_03_flicker_brightness_parts[];
extern Vector hospital_f_03_flicker_light_range;
extern Vector hospital_f_03_flicker_light_base_color;
extern int hospital_f_03_room_is_started;
extern PitchState hospital_f_03_spinning_part_sound_pitch;
extern volatile float hospital_f_03_spinning_part_sound_pitch_exact;
extern float hospital_f_03_spinning_part_slowdown_rate;
extern float hospital_f_03_spinning_part_turn_speed;
extern float hospital_f_03_spinning_part_angle;
extern int hospital_f_03_spinning_part_sound_handle;
extern int hospital_f_03_view_picture_dlg_step;
extern int hospital_f_03_submachine_gun_pickup_step;

int hospital_f_03_take_submachine_gun(void)
{
    int result = 0;
    if (!((event_flags_576 >> 3) & 1)) {
        item_popup_load(12);
        hospital_f_03_submachine_gun_pickup_step = 0;
        event_flags_576 |= 8;
    }
    switch (hospital_f_03_submachine_gun_pickup_step) {
    case 0:
        player_request_event_action(5);
        hospital_f_03_submachine_gun_pickup_step = 1;
    case 1:
        if (!player_is_event_action_done())
            return 0;
        item_popup_show(12, 0.2f);
        sound_se_play(0x2b21, 1.0f, 0.0f);
        event_flags_512 |= 0x80;
        hospital_f_03_submachine_gun_pickup_step = 2;
    case 2:
        if (!event_show_message(0x26))
            return 0;
        event_reset_message();
        item_popup_hide(0.2f);
        hospital_f_03_submachine_gun_pickup_step = 3;
        break;
    case 3:
        player_request_event_action(6);
        hospital_f_03_submachine_gun_pickup_step = 4;
    case 4:
        if (!player_is_event_action_done())
            return 0;
        hospital_f_03_submachine_gun_pickup_step = 5;
    default:
        event_flags_576 &= ~8u;
        player_request_event_action(0);
        result = 1;
        break;
    }
    return result;
}

int hospital_f_03_show_keypad_code(void)
{
    unsigned short text[5];
    int i, result;
    mode_stack_push();
    if (!mode_stack_get())
        player_request_event_action(2);
    mode_stack_pop();
    for (i = 0; i < 4; ++i) {
        text[i] = (hospital_f_keypad_code >> ((3 - i) * 4)) & 15;
        if (option_get_language() == 0)
            text[i] += 0x172;
        else
            text[i] += 0x10;
    }
    text[4] = 0xffff;
    message_set_slot_text(0, text);
    result = event_show_message(0x1b);
    if (result)
        player_request_event_action(0);
    return result;
}

int hospital_f_03_play_camera_scene(void)
{
    return event_play_cutscene(hospital_f_03_camera_scene_cutscene_record, hospital_f_03_camera_scene_cutscene_fades);
}

void hospital_f_03_photo_draw_background(Small *a)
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

void hospital_f_03_photo_draw_digits(Board *e)
{
    int i;
    Slot *p;
    Texture *tex=&e->tex[1];
    tex->texture=picture_get_buffer(0);
    tex->first=-1;
    tex->last=-1;
    tex->layer=2;
    picture_upload(tex);
    for(i=0,p=hospital_f_03_photo_digit_positions;i<4;i++,p++){
        Draw *d;
        /* Original literal 11 gives shifts 44..32. These are undefined
           for ISO C unsigned, but EE srlv masks them to 12,8,4,0.
           A portable port should use (3-i)*4 here. */
        int digit=(e->code>>((11-i)*4))&15;
        int u=(digit%5)*48;
        int v=(digit/5)*112;
        int left=p->x-256;
        int top=p->y-256;
        int right=left+48;
        int bottom=top+112;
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
        d->u1=(u+48)*16;
        d->v1=(v+112)*16;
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

void hospital_f_03_photo_draw(int arg0)
{
    hospital_f_03_photo_draw_background((Small *)arg0);
    hospital_f_03_photo_draw_digits((Board *)arg0);
}

void hospital_f_03_photo_queue_draw(int x) { deferred_callback_add(&hospital_f_03_photo_draw_alt, (void *)x, 1); }

void hospital_f_03_photo_init(unsigned char * object0)
{
    int value2;

    memory_clear(object0, 0x8b0);
    value2 = ((int)hospital_f_keypad_code);
    *(int *)(object0 + 0x8a8) = value2;
    *(int *)(object0 + 0x8a0) = 0;
}

/* SH3_RODATA 0x01f70800 */
int hospital_f_03_use_camera(void)
{
    extern unsigned event_flags_0[];
    Puzzle *p = memory_segment_get_address(9);
    if (!CHECK(536)) {
        SET(536);
        SET(893);
        hospital_f_03_photo_init((unsigned char *)p);
        player_request_event_action(2);
    }
    switch (p->step) {
    case 0:
        event_reset_background_dim();
        picture_load_to_buffer(34, 1);
        picture_load_to_buffer(33, 0);
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        p->step = 1;
    case 1:
        if (file_server_is_request_done(0, 1) && screen_fade_get_state(2)) {
            p->step = 6;
        } else break;
    case 6:
        if (!hospital_f_03_play_camera_scene()) break;
        SET(537);
        screen_fade_start(5, 0.8f);
        event_start_screen_mode();
        p->step = 2;
    case 2:
        hospital_f_03_photo_queue_draw((int)p);
        if (screen_fade_get_state(4)) p->step = 3;
        break;
    case 3:
        hospital_f_03_photo_queue_draw((int)p);
        if (pad_is_action_on_in_mode(0, 0, 1, 0x80000)) p->step = 4;
        break;
    case 4:
        hospital_f_03_photo_queue_draw((int)p);
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        if (screen_fade_get_state(2)) p->step = 5;
        break;
    default:
        event_end_screen_mode();
        screen_fade_start(5, 0.8f);
        CLEAR(537);
        CLEAR(536);
        CLEAR(893);
        SET(1456);
        if (CHECK(3090)) SET(3091);
        player_request_event_action(0);
        return 1;
    }
    return 0;
}

int hospital_f_03_view_picture_dlg(void)
{
    int done = 0;
    if (!((event_flags_544 >> 29) & 1)) {
        hospital_f_03_view_picture_dlg_step = 1;
        event_reset_message();
        event_flags_544 |= 1u << 29;
        player_request_event_action(5);
    }
    switch (hospital_f_03_view_picture_dlg_step) {
    case 1:
        if (!player_is_event_action_done()) return 0;
        hospital_f_03_view_picture_dlg_step = 2;
        /* fall through */
    case 2:
        if (!event_show_picture_with_message(0x34, 0x23)) return 0;
        hospital_f_03_view_picture_dlg_step = 3;
        break;
    case 3:
        player_request_event_action(6);
        hospital_f_03_view_picture_dlg_step = 4;
        /* fall through */
    case 4:
        if (!player_is_event_action_done()) return 0;
        hospital_f_03_view_picture_dlg_step = 5;
        /* fall through */
    default:
        event_flags_544 &= ~(1u << 29);
        event_flags_1440 |= 1u << 23;
        player_request_event_action(0);
        done = 1;
        break;
    }
    return done;
}

void hospital_f_03_update_spinning_part(void)
{
    extern unsigned event_flags_0[];
    extern float hospital_f_03_spinning_part_slowdown_seconds;
    extern float hospital_f_03_spinning_part_sound_position[];
    float gain = 0.4f;
    int delta = 0;
    if (0.0f == hospital_f_03_spinning_part_slowdown_seconds) {
        hospital_f_03_spinning_part_sound_pitch_exact = 0.0f;
        hospital_f_03_spinning_part_sound_pitch.pitch = 0;
    }
    if (((event_flags_0[16] >> 27) & 1)) hospital_f_03_spinning_part_turn_speed = 0.0f;
    else {
        if (((event_flags_0[16] >> 26) & 1)) {
            hospital_f_03_spinning_part_slowdown_seconds += frame_get_seconds();
            hospital_f_03_spinning_part_turn_speed += hospital_f_03_spinning_part_slowdown_rate * frame_get_seconds();
            if (hospital_f_03_spinning_part_sound_pitch.pitch <= -800) delta = 0;
            else {
                float step = -100.0f * frame_get_seconds();
                float updated = hospital_f_03_spinning_part_sound_pitch_exact + step;
                int oldPitch = *&hospital_f_03_spinning_part_sound_pitch.pitch;
                float raw, fractional, pitch;
                hospital_f_03_spinning_part_sound_pitch_exact = updated;
                raw = sh3_fpr_bits(oldPitch);
                fractional = hospital_f_03_spinning_part_sound_pitch.fractionalPitch;
                pitch = sh3_fpr_convert(raw);
                delta = fractional - pitch;
                hospital_f_03_spinning_part_sound_pitch.pitch = oldPitch + delta;
            }
            if (hospital_f_03_spinning_part_slowdown_seconds >= 12.0f) gain = 0.0f;
            else if (!(12.0f <= 8.0f + hospital_f_03_spinning_part_slowdown_seconds)) gain = 0.4f;
            else gain = 0.4f * (12.0f - hospital_f_03_spinning_part_slowdown_seconds) / 8.0f;
            if (hospital_f_03_spinning_part_turn_speed > 0.0f) {
                hospital_f_03_spinning_part_turn_speed = 0.0f;
                event_flags_0[16] |= 1u << 27;
                event_sound_stop_loop(0x396c, hospital_f_03_spinning_part_sound_handle);
            }
        }
        if (hospital_f_03_spinning_part_turn_speed < 0.0f)
            event_sound_update_loop(0x396c, (Vector *)hospital_f_03_spinning_part_sound_position, 0, delta, hospital_f_03_spinning_part_sound_handle, gain, 1500.0f);
    }
    hospital_f_03_spinning_part_angle = math_wrap_angle(hospital_f_03_spinning_part_angle + hospital_f_03_spinning_part_turn_speed * frame_get_seconds());
    background_part_rotate_y(1, hospital_f_03_spinning_part_angle);
}

void hospital_f_03_elevator_draw_background(Small *a)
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

void hospital_f_03_elevator_upload_button(char *p)
{
    Small *e=(Small *)(p+16);
    e->handle=picture_get_buffer(0);
    e->from=-1;
    e->token=-1;
    e->flags=2;
    picture_upload(e);
}

void hospital_f_03_elevator_draw_button(char *context, int region)
{
    extern Region hospital_f_03_elevator_buttons[];
    Region *entry = hospital_f_03_elevator_buttons;
    int index = 0;
    do {
        if (entry->id == region)
            break;
        ++index;
        ++entry;
    } while (index < 6);
    if (index < 6) {
        int u, v, x, y, right, bottom;
        DrawPacket *packet;
        u = entry->u + 2;
        v = entry->v + 2;
        x = entry->x - 254;
        y = entry->y - 254;
        right = x + 62;
        bottom = y + 78;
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
        packet->uv[2]=(u+62)*16;
        packet->uv[3]=(v+78)*16;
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

void hospital_f_03_elevator_draw(char *p)
{
    int mode;
    hospital_f_03_elevator_draw_background((Small *)p);
    hospital_f_03_elevator_upload_button(p);
    mode=*(int *)(p+0x934);
    if(mode!=15) hospital_f_03_elevator_draw_button(p,mode);
}

void hospital_f_03_elevator_queue_draw(int x) { deferred_callback_add(&hospital_f_03_elevator_draw_alt, (void *)x, 1); }

int hospital_f_03_elevator_update_input(int *state)
{
    extern Button hospital_f_03_elevator_buttons[];
    float x, y;
    int index;
    game_data_add_play_time();
    screen_cursor_update();
    if (pad_is_action_on_in_mode(0, 0, 1, 2))
        return 1;
    cursor_get_position(&x, &y);
    index = cursor_areas_find_at(x, y);
    if (pad_is_action_on_in_mode(0, 0, 1, 1)) {
        if (index) {
            Button *button;
            int id;
            sound_se_play(0x4a59, 1.0f, 0.0f);
            button = &hospital_f_03_elevator_buttons[index - 1];
            id = button->id;
            if (id == 3 && !((event_flags_512 >> 1) & 1))
                return 0;
            if (!id || (state[0x930 / 4] != id && button->arrival_flag)) {
                state[0x934 / 4] = id;
                return 3;
            }
        }
    }
    return 0;
}

void hospital_f_03_elevator_init(State *state)
{
    extern const Region hospital_f_03_elevator_buttons[];
    extern unsigned int event_flags_0[];
    Matrix *models[4];
    int counts[4];
    const Region *entry;
    int i;

    memory_clear(state, sizeof(*state));
    entry = hospital_f_03_elevator_buttons;
    for (i = 0; i < 6; ++i, ++entry) {
        int flag = entry->current_floor_flag;
        if (flag && ((event_flags_0[flag >> 5] >> (flag & 31)) & 1u))
            break;
    }
    state->id = entry->id;
    event_get_locator_matrices(models, counts, entry->locator);
    sh3_store_matrix4(models[0], &state->pose);
    screen_cursor_init();
    cursor_areas_clear();

    entry = hospital_f_03_elevator_buttons;
    for (i = 0; i < 6; ++i, ++entry)
        cursor_areas_add((unsigned short)(i + 1), entry->cursor_area[0], entry->cursor_area[1], entry->cursor_area[2], entry->cursor_area[3]);
    state->flags = 15;
}

static inline void sendSound(int id, float volume, float pan)
{
    sound_se_play(id, volume, pan);
}

static inline void playSound(int id)
{
    sendSound(id, 1.0f, 0.0f);
}

/* SH3_RODATA 0x01f70820 */
int hospital_f_03_run_elevator(void)
{
    extern unsigned event_flags_0[];
    extern int hospital_f_03_elevator_buttons[][14];
    int i;
    Elevator *e = memory_segment_get_address(9);
    if (!CHECK(548)) {
        SET(548);
        hospital_f_03_elevator_init((State *)e);
        player_request_event_action(2);
    }
    switch (e->step) {
    case 0:
        event_reset_background_dim();
        event_start_screen_mode();
        picture_load_to_buffer(44, 1);
        picture_load_to_buffer(43, 0);
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        e->step = 1;
    case 1:
        if (!file_server_is_request_done(0, 1)) break;
        if (!screen_fade_get_state(2)) break;
        screen_fade_start(5, 0.8f);
        e->step = 2;
        break;
    case 2:
        hospital_f_03_elevator_queue_draw((int)e);
        if (screen_fade_get_state(4)) e->step = 3;
        break;
    case 3:
        e->choice = hospital_f_03_elevator_update_input((int *)e);
        if (e->choice) {
            screen_fade_start(4, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
            e->step = 4;
        }
        hospital_f_03_elevator_queue_draw((int)e);
        break;
    case 4:
        hospital_f_03_elevator_queue_draw((int)e);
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
            float range = 5000.0f;
            e->elapsed = 0.0f;
            distance = sh3_unary_abs((float)(e->current - e->destination));
            e->duration = distance;
            e->duration = 3.5f + 5.5f * (distance - 1.0f) / 4.0f;
            e->step = 5;
            player_get_position(pos);
            e->sound = event_sound_start_loop(0x4a57, (Vector *)pos, 0, 0, 1.0f, range);
            pad_vibration_play(0, 1.0f, hospital_f_03_elevator_jolt_vibration);
        }
        break;
    case 5:
        if (pad_is_action_on_in_mode(0, 0, 1, 4)) {
            event_sound_stop_loop(0x4a57, e->sound);
            e->skip = 1;
            e->step = 6;
        } else {
            float pos[4];
            float range = 5000.0f;
            player_get_position(pos);
            event_sound_update_loop(0x4a57, (Vector *)pos, 0, 0, e->sound, 1.0f, range);
            camera_set_shake_level(1);
            e->elapsed += frame_get_seconds();
            if (e->elapsed >= e->duration) {
                e->elapsed = e->duration;
                e->step = 6;
                event_sound_stop_loop(0x4a57, e->sound);
                playSound(0x4a58);
                pad_vibration_play(0, 1.0f, hospital_f_03_elevator_jolt_vibration);
            } else pad_vibration_play(0, 1.0f, hospital_f_03_elevator_ride_vibration);
            if (e->step == 5) break;
        }
    case 6:
        if (pad_is_action_on_in_mode(0, 0, 1, 4)) e->skip = 1;
        camera_set_shake_level(0);
        e->elapsed += frame_get_seconds();
        if (!e->skip && e->elapsed < 1.0f + e->duration) break;
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
    case 7:
        for (i = 0; i < 6; ++i) if (e->destination == hospital_f_03_elevator_buttons[i][0]) break;
        SET(hospital_f_03_elevator_buttons[i][2]);
        SET(hospital_f_03_elevator_buttons[i][4]);
        SET(hospital_f_03_elevator_buttons[i][5]);
        CLEAR(552);
        CLEAR(553);
        CLEAR(554);
        CLEAR(581);
        e->step = 8;
    default:
        pad_vibration_stop(0);
        CLEAR(548);
        player_request_event_action(0);
        return 1;
    }
    return 0;
}

void hospital_f_03_reset_flicker_light(void)
{
    extern unsigned char hospital_f_03_flicker_light[];
    memory_clear(hospital_f_03_flicker_light, 28);
}

static inline void updateFlicker(Light *light)
{
    if (math_random_int() & 3) {
        if (0.0f != light->flicker)
            light->flicker = 0.0f;
        else
            light->flicker = 0.1f;
    }
}
void hospital_f_03_update_flicker_light(void)
{
    extern Light hospital_f_03_flicker_light;
    Light *l=&hospital_f_03_flicker_light;
    Level *p;
    Ref transform,other;
    Vector color,range,pos;
    switch(l->step) {
    case 4:
        updateFlicker(l);
        l->brightness=l->flicker+0.6f*(l->duration_seconds-l->remaining_seconds)/l->duration_seconds;
        if(!(0.1f+l->remaining_seconds<=l->duration_seconds)) l->map_part=13;
        else l->map_part=12;
        if(!(l->remaining_seconds<=0.0f)) l->remaining_seconds-=frame_get_seconds();
        else {
            l->step=0;
            l->remaining_seconds=l->duration_seconds=2.0f+5.0f*math_random_float();
            l->map_part=7;
        }
        l->previous_step=4;
        break;
    case 2:
        updateFlicker(l);
        if(!(l->remaining_seconds<=0.0f)) {
            l->remaining_seconds-=frame_get_seconds();
            l->brightness=0.4f+1.4f*l->remaining_seconds/l->duration_seconds;
            for(p=hospital_f_03_flicker_brightness_parts;p->model!=11;++p) {
                if(!(l->brightness<=p->threshold)) {
                    l->map_part=p->model;
                    break;
                }
            }
            {
                float zero = 0.0f;
                if (l->map_part == 10 && l->flicker == zero) l->map_part = 13;
            }
            l->brightness+=l->flicker;
        } else {
            l->step=3;
            l->remaining_seconds=l->duration_seconds=1.0f+2.0f*math_random_float();
            l->brightness=0.0f;
            l->map_part=12;
            l->previous_step=2;
        }
        break;
    case 3:
        if(!(0.05f+l->remaining_seconds<=l->duration_seconds)) l->map_part=13;
        else l->map_part=11;
        if(l->duration_seconds-l->remaining_seconds<0.05f)
            l->brightness=0.2f*(0.05f+l->remaining_seconds-l->duration_seconds)/0.05f;
        else l->brightness=0.0f;
        if(!(l->remaining_seconds<=0.0f)) l->remaining_seconds-=frame_get_seconds();
        else {
            if(math_random_int()%2) {
                l->step=4;
                l->remaining_seconds=l->duration_seconds=0.2f;
                l->map_part=13;
            } else {
                l->step=1;
                l->remaining_seconds=l->duration_seconds=0.4f+0.8f*math_random_float();
                l->map_part=13;
            }
            l->previous_step=3;
        }
        break;
    case 1:
        updateFlicker(l);
        l->brightness=0.6f+l->flicker;
        if(!(0.1f+l->remaining_seconds<=l->duration_seconds)) l->map_part=13;
        else l->map_part=12;
        if(!(l->remaining_seconds<=0.0f)) l->remaining_seconds-=frame_get_seconds();
        else {
            l->step=3;
            l->remaining_seconds=l->duration_seconds=1.0f+2.0f*math_random_float();
            l->map_part=12;
            l->brightness=0.0f;
        }
        l->previous_step=1;
        break;
    default:
        updateFlicker(l);
        l->brightness=1.8f+l->flicker;
        l->map_part=7;
        if(!(l->remaining_seconds<=0.0f)) l->remaining_seconds-=frame_get_seconds();
        else {
            l->previous_step=l->step;
            l->step=2;
            l->duration_seconds=l->remaining_seconds=1.0f+2.0f*math_random_float();
        }
        break;
    }
    event_set_map_part_flag(l->map_part);
    color=hospital_f_03_flicker_light_base_color;
    color.v[0]=l->brightness;
    color.v[1]=l->brightness;
    color.v[2]=l->brightness;
    range=hospital_f_03_flicker_light_range;
    event_get_locator_matrices(&transform,&other,6);
    sh3_copy_quad(&pos, &transform.matrix[3]);
    light_add_point_world(&color,&range,&pos,0);
}

void hospital_f_03_enter_room(void)
{
    extern unsigned event_flags_0[];
    extern struct { int active, state; float x, y, z; } hospital_f_03_spinning_part_slowdown_seconds;
    int count;
    hospital_f_03_room_is_started = 0;
    if (!CHECK(542)) {
        hospital_f_03_init_stage();
        SET(542);
    }
    switch (map_get_room()) {
    case 184:
        count = 0;
        if (CHECK(559)) ++count;
        if (CHECK(562)) ++count;
        if (CHECK(565)) ++count;
        if (CHECK(569)) ++count;
        if (CHECK(572)) ++count;
        if (count >= 2 && !CHECK(578) && !CHECK(37) && !CHECK(575)) SET(574);
        else CLEAR(574);
        break;
    case 185:
        SET(1845);
        if (!CHECK(552) && !CHECK(553) && !CHECK(554)) SET(552);
        break;
    case 182:
        hospital_f_03_reset_flicker_light();
        break;
    case 181:
        hospital_f_03_spinning_part_slowdown_seconds.active = 0;
        SET(1839);
        SET(1841);
        hospital_f_03_spinning_part_slowdown_seconds.z = -1.2566370964f;
        hospital_f_03_spinning_part_slowdown_seconds.x = 0.1047197580f;
        if (CHECK(538)) SET(539);
        break;
    case 183:
        if (game_data_is_extra_available(6) && !CHECK(594)) SET(594);
        else CLEAR(594);
        break;
    }
}

static inline void play_room_sound(float gain, float range, Vector *position)
{
    hospital_f_03_spinning_part_sound_handle = event_sound_start_loop(0x396c, position, 0, 0, gain, range);
}
void hospital_f_03_start_room(void)
{
    extern Vector hospital_f_03_spinning_part_sound_position;
    Matrix *matrices[4];
    int counts[4];
    float range, gain;
    hospital_f_03_room_is_started = 1;
    switch (map_get_room()) {
    case 181: {
        Matrix **modelsOut = matrices;
        if (((event_flags_512 >> 27) & 1u) == 0) {
            event_get_locator_matrices(modelsOut, counts, 8);
            sh3_copy_quad(&hospital_f_03_spinning_part_sound_position, &matrices[0]->row[3]);
            play_room_sound(gain = 1.0f, range = 1500.0f, &hospital_f_03_spinning_part_sound_position);
        }
        break;
    }
    }
}

void hospital_f_03_update_room(void)
{
    if (!hospital_f_03_room_is_started)
        hospital_f_03_start_room();
    switch (map_get_room()) {
    case 0xb5:
        hospital_f_03_update_spinning_part();
        if (!((event_flags_512 >> 7) & 1)) {
            event_set_map_part_flag(1);
            event_flags_1824 |= 1u << 16;
        } else {
            event_flags_1824 &= ~(1u << 16);
        }
        break;
    case 0xb6:
        if (!((event_flags_512 >> 25) & 1)) {
            hospital_f_03_update_flicker_light();
            event_set_map_part_flag(1);
        }
        if (!((event_flags_32 >> 12) & 1))
            event_flags_1824 |= 1u << 18;
        else
            event_flags_1824 &= ~(1u << 18);
        break;
    case 0xb8:
        if ((event_flags_544 >> 30) & 1) {
            event_set_map_part_flag(1);
            event_flags_1824 |= 1u << 20;
        } else {
            event_flags_1824 &= ~(1u << 20);
        }
        break;
    }
}

#pragma divbyzerocheck on
void hospital_f_03_make_keypad_code(void)
{
    extern Puzzle_f6fac0 event_flags_0;
    extern unsigned math_random_int(void);
    int available[9];
    int draw;
    Puzzle_f6fac0 *p = &event_flags_0;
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

void hospital_f_03_init_stage(void)
{
    if(!((event_flags_544>>2)&1)){
        hospital_f_03_make_keypad_code();
        event_flags_544 |= 4;
    }
}
