/* Stage file building_f_01. */

#include "sprite.h"
#include "vector.h"
#include "stages/building_f_01.h"
#include "game/collision/collision_body.h"
#include "game/cutscene/cutscene_play.h"
#include "game/effect/screen_fade.h"
#include "game/event/event_common.h"
#include "game/file/file_server_requests.h"
#include "game/graphics/picture_2d.h"
#include "game/input/pad_manager.h"
#include "game/lighting/shadow_volume.h"
#include "game/main/frame_time.h"
#include "game/main/global_flags.h"
#include "game/main/mode_stack.h"
#include "game/map/room_lookup.h"
#include "game/memory/memory_segments.h"
#include "game/player/player_access.h"
#include "game/sound/sd_sound_control.h"

typedef struct Header Header;

typedef struct State State;

#define CHECK(n) ((event_flags_0[(n) >> 5] >> ((n) & 31)) & 1)
#define SET(n) (event_flags_0[(n) >> 5] |= 1u << ((n) & 31))
#define CLEAR(n) (event_flags_0[(n) >> 5] &= ~(1u << ((n) & 31)))

typedef struct { float time; int cue; } Cue;
/* The second record fades according to the value at offset 0xb0. */
struct Header {
    int handle;
    int id;
    int token;
    short flags;
    short pad;
};

struct State {
    Header header[2];
    Sprite record[2];
    int step;
    int alpha;
    float elapsed;
};

typedef struct {
    char prefix[0x10];
    Header header;
    char work[0x44];
    Sprite record;
    char pad[8];
    signed char index;
} State_f6e130;
typedef struct { unsigned char work[0xa8]; int step, frame, alpha; } Puzzle;

/* Provisional effect locations, timer and matrix references. */

extern void sceVu0CopyMatrix(float *, float *);
extern int sound_se_play_at(int, void *, int, int, float, float);
extern int event_play_cutscene(void *,void *);
extern void event_get_locator_matrices(float **, int *, int);
extern void player_get_position(float *);
extern float math_random_float(void);
extern void memory_clear(void *, int);
extern void background_part_set_matrix(int, float *);
extern unsigned event_flags_0[];
extern unsigned event_flags_320;
extern unsigned event_flags_352;
extern unsigned event_flags_1632;
extern unsigned event_flags_1664;
extern unsigned event_flags_2848;
extern void building_f_01_draw_rope_picture(State *state);
extern void building_f_01_draw_rope_overlay(State_f6e130 *state);
extern void building_f_01_draw_drawer_picture(Header *a);
extern char building_f_01_room_112_pre_scare_walls[];
extern char building_f_01_room_116_after_walls[];
extern char building_f_01_mannequin_scare_vibration[];
extern Cue building_f_01_drawer_vibration_cues[];
extern char building_f_01_drawer_cutscene_record[];
extern char building_f_01_drawer_cutscene_fades[];
extern Cue building_f_01_elevator_door_vibration_cues[];
extern char building_f_01_elevator_doors_cutscene_record[];
extern char building_f_01_elevator_doors_cutscene_fades[];
extern char building_f_01_building_map_page_sounds[];
extern Vector building_f_01_mannequin_scare_sound_position;
extern float building_f_01_mannequin_scare_trigger_z;
extern float building_f_01_mannequin_scare_delay_seconds;
extern int building_f_01_elevator_shaft_step;
extern Cue *building_f_01_elevator_door_vibration_cue;
extern Cue *building_f_01_drawer_vibration_cue;
extern int building_f_01_elevator_doors_step;
extern int building_f_01_drawer_step;

void building_f_01_update_room(void)
{
    float *list[4];
    int count[4];
    float *extra[4];
    int totals[4];
    float matrix[16];
    Vector pos;
    switch (map_get_room()) {
    case 112:
        building_f_01_check_mannequin_scare();
        if (!CHECK(342)) {
            event_set_map_part_flag(1);
            collision_add_dynamic_walls(building_f_01_room_112_pre_scare_walls);
            CLEAR(1657);
        } else {
            event_set_map_part_flag(13);
            SET(1657);
            shadow_background_hide_begin(17);
            shadow_background_hide_part(17, 33);
            if (building_f_01_mannequin_scare_delay_seconds > 0.0f) {
                building_f_01_mannequin_scare_delay_seconds -= frame_get_seconds();
                if (building_f_01_mannequin_scare_delay_seconds <= 0.0f) {
                    pad_vibration_play(0, 1.0f, (void *)building_f_01_mannequin_scare_vibration);
                    pos = building_f_01_mannequin_scare_sound_position;
                    sound_se_play_at(0x3390, &pos, 0, 0, 1.0f, 16000.0f);
                }
            }
        }
        break;
    case 113:
        if (CHECK(46)) {
            event_get_locator_matrices(list, count, 7);
            background_part_set_matrix(1, list[0]);
            event_get_locator_matrices(list, count, 8);
            background_part_set_matrix(2, list[0]);
            event_set_map_part_flag(1);
        }
        if (CHECK(344)) event_set_map_part_flag(2);
        break;
    case 116:
        if (!CHECK(354)) {
            event_set_map_part_flag(1);
            SET(1666);
        } else CLEAR(1666);
        if (!CHECK(348)) SET(1665);
        else CLEAR(1665);
        if (CHECK(28) && !CHECK(348)) event_set_map_part_flag(3);
        if (CHECK(28)) {
            event_get_locator_matrices(extra, totals, 1);
            sceVu0CopyMatrix(matrix, extra[0]);
            matrix[13] = 50000.0f;
            background_part_set_matrix(1, matrix);
            event_set_map_part_flag(2);
            collision_add_dynamic_walls(building_f_01_room_116_after_walls);
        }
        break;
    }
}

int building_f_01_pry_open_drawer(void)
{
    int sRet;
    switch(building_f_01_drawer_step) {
    case 0:
        screen_fade_start(3,0.5f);
        global_flag_set(7);
        ++building_f_01_drawer_step;
    case 1:
        if (!screen_fade_get_state(2)) return 0;

        building_f_01_drawer_vibration_cue=building_f_01_drawer_vibration_cues;
        ++building_f_01_drawer_step;
        break;
    }
    sRet=event_play_cutscene(building_f_01_drawer_cutscene_record,building_f_01_drawer_cutscene_fades);
    if(!sRet) {
        float frame=cutscene_get_frame();
        for (; !(building_f_01_drawer_vibration_cue->time <= 0.0f); ++building_f_01_drawer_vibration_cue) {
            if (!(building_f_01_drawer_vibration_cue->time <= frame)) goto done;
            pad_vibration_play(0, 1.0f, (void *)building_f_01_drawer_vibration_cue->cue);
        }
        return sRet;
    }

    screen_fade_start(5,0.5f);
    pad_vibration_stop(0);

done:
    return sRet;
}

int building_f_01_pry_elevator_doors(void)
{
    int sRet;
    switch(building_f_01_elevator_doors_step) {
    case 0:
        screen_fade_start(3,0.5f);
        global_flag_set(7);
        ++building_f_01_elevator_doors_step;
    case 1:
        if (!screen_fade_get_state(2)) return 0;

        building_f_01_elevator_door_vibration_cue=building_f_01_elevator_door_vibration_cues;
        ++building_f_01_elevator_doors_step;
        break;
    }
    sRet=event_play_cutscene(building_f_01_elevator_doors_cutscene_record,building_f_01_elevator_doors_cutscene_fades);
    if(!sRet) {
        float frame=cutscene_get_frame();
        for (; !(building_f_01_elevator_door_vibration_cue->time <= 0.0f); ++building_f_01_elevator_door_vibration_cue) {
            if (!(building_f_01_elevator_door_vibration_cue->time <= frame)) goto done;
            pad_vibration_play(0, 1.0f, (void *)building_f_01_elevator_door_vibration_cue->cue);
        }
        return sRet;
    }

    screen_fade_start(5,0.5f);
    pad_vibration_stop(0);

done:
    return sRet;
}

int building_f_01_examine_elevator_shaft(void)
{
    int first, second;
    int result = 0;
    if (!((event_flags_320 >> 24) & 1)) {
        first = 6;
        second = 28;
    } else {
        first = 5;
        second = 29;
    }
    if (!((event_flags_320 >> 23) & 1)) {
        building_f_01_elevator_shaft_step = 0;
        event_flags_320 |= 1u << 23;
        player_request_event_action(2);
    }
    switch (building_f_01_elevator_shaft_step) {
    case 0:
        if (!event_show_picture_with_message(first, second))
            return 0;
        ++building_f_01_elevator_shaft_step;
        break;
    default:
        if (((event_flags_320 >> 24) & 1) && !event_get_message_choice())
            event_flags_320 |= 1u << 25;
        event_flags_320 &= ~(1u << 23);
        player_request_event_action(0);
        result = 1;
        break;
    }
    return result;
}

void building_f_01_draw_rope_picture(State *state)
{
    Header *h = &state->header[0];
    Sprite *r = &state->record[0];
    h->handle = (int)picture_get_buffer(1);
    h->id = -1;
    h->token = -1;
    h->flags = 0;
    picture_queue_upload(h);
    memory_clear(r, sizeof(*r));
    r->texture = (int)picture_get_buffer(1);
    r->unk04 = -1;
    r->clut = -1;
    r->flags |= 1;
    r->order = 1;
    picture_queue_draw(r);
    if (state->elapsed <= 0.4f) {
        state->alpha = (int)(128.0f * (0.4f - state->elapsed) / 0.4f);
        h = &state->header[1];
        r = &state->record[1];
        h->handle = (int)picture_get_buffer(0);
        h->id = -1;
        h->token = -1;
        h->flags = 2;
        picture_queue_upload(h);
        memory_clear(r, sizeof(*r));
        r->texture = (int)picture_get_buffer(0);
        r->unk04 = -1;
        r->clut = -1;
        r->flags |= 1;
        r->order = 3;
        ((unsigned char *)&r->color)[0] = 128;
        ((unsigned char *)&r->color)[1] = 128;
        ((unsigned char *)&r->color)[2] = 128;
        r->flags |= 0x10;
        r->color[3] = (unsigned char)state->alpha;
        ((unsigned char *)&r->blend)[0] = 0;
        ((unsigned char *)&r->blend)[1] = 1;
        ((unsigned char *)&r->blend)[2] = 0;
        ((unsigned char *)&r->blend)[3] = 1;
        ((unsigned char *)&r->blend)[4] = 0;
        r->flags |= 0x20;
        ((unsigned char *)&r->blend)[5] = 1;
        ((unsigned char *)&r->blend)[6] = 6;
        ((unsigned char *)&r->blend)[7] = 0;
        ((unsigned char *)&r->blend)[8] = 0;
        ((unsigned char *)&r->blend)[9] = 0;
        ((unsigned char *)&r->blend)[10] = 0;
        ((unsigned char *)&r->blend)[11] = 1;
        ((unsigned char *)&r->blend)[12] = 1;
        r->flags |= 0x40;
        picture_queue_draw(r);
    }
}

void building_f_01_reset_rope_state(unsigned char * object0)
{
    memory_clear(object0, 0xb4);
    *(int *)(object0 + 0xac) = 0x80;
}

/* SH3_RODATA 0x01f70100 */
int building_f_01_use_rope_in_shaft(void)
{
    State *event = memory_segment_get_address(9);
    if (!CHECK(343)) {
        building_f_01_reset_rope_state((unsigned char *)event);
        SET(343);
        event_start_screen_mode();
        player_request_event_action(2);
    }
    switch (event->step) {
    case 0:
        event_reset_background_dim();
        picture_load_to_buffer(5, 1);
        picture_load_to_buffer(6, 0);
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        event->step = 1;
    case 1:
        if (!file_server_is_request_done(0, 1)) break;
        if (!screen_fade_get_state(2)) break;
        screen_fade_start(5, 0.8f);
        event->step = 2;
        break;
    case 2:
        building_f_01_draw_rope_picture(event);
        if (screen_fade_get_state(4)) event->step = 3;
        break;
    case 3:
        building_f_01_draw_rope_picture(event);
        if (pad_is_action_on_in_mode(0, 0, 1, 0x80000)) event->step = 4;
        break;
    case 4:
        event_dim_background(1);
        building_f_01_draw_rope_picture(event);
        if (event_show_message(60)) {
            event_reset_message();
            event->step = 5;
        }
        break;
    case 5:
        building_f_01_draw_rope_picture(event);
        if (event->elapsed < 0.4f) event->elapsed += frame_get_seconds();
        else if (pad_is_action_on_in_mode(0, 0, 1, 0x80000)) {
            event_reset_background_dim();
            event->step = 6;
        }
        break;
    case 6:
        event_dim_background(1);
        building_f_01_draw_rope_picture(event);
        if (event_show_message(29)) {
            event_reset_message();
            screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
            event->step = 7;
        }
        break;
    case 7:
        building_f_01_draw_rope_picture(event);
        event_dim_background(1);
        if (screen_fade_get_state(2)) {
            event->step = 8;
            event_end_screen_mode();
        }
        break;
    default:
        if (!event_get_message_choice()) SET(345);
        CLEAR(343);
        SET(344);
        screen_fade_start(5, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        player_request_event_action(0);
        return 1;
    }
    return 0;
}

int building_f_01_take_building_map(void)
{
    if(!((event_flags_352>>3)&1)){
        event_start_page_sounds(building_f_01_building_map_page_sounds);
        event_flags_352|=1u<<3;
        player_request_event_action(2);
    }
    if(!event_show_picture_with_message(199,0x1e)) return 0;
    {
        event_flags_352&=~(1u<<3);
        player_request_event_action(0);
    }
    return 1;
}

int building_f_01_examine_stuck_drawer(void)
{
    mode_stack_push();
    if(!mode_stack_get()) player_request_event_action(2);
    mode_stack_pop();
    if(!event_show_picture_with_message(9,25)) return 0;
    if(!((event_flags_2848>>21)&1)) event_flags_2848|=0x200000;
    player_request_event_action(0);
    return 1;
}

void building_f_01_draw_rope_overlay(State_f6e130 *state)
{
    Header *h = &state->header;
    Sprite *r = &state->record;
    h->handle = (int)picture_get_buffer(1);
    h->id = -1;
    h->token = -1;
    h->flags = 2;
    picture_queue_upload(h);
    memory_clear(r, sizeof(*r));
    r->texture = (int)picture_get_buffer(1);
    r->unk04 = -1;
    r->clut = -1;
    r->flags |= 1;
    ((signed char *)&r->color[3])[0] = state->index;
    ((signed char *)&r->color[3])[1] = 0;
    ((signed char *)&r->color[3])[2] = 1;
    ((signed char *)&r->color[3])[3] = 0;
    ((signed char *)&r->color[3])[4] = 1;
    ((signed char *)&r->color[3])[5] = 0;
    r->flags |= 0x20;
    ((signed char *)&r->color[3])[6] = 1;
    ((signed char *)&r->color[3])[7] = 6;
    ((signed char *)&r->color[3])[8] = 0;
    ((signed char *)&r->color[3])[9] = 0;
    ((signed char *)&r->color[3])[10] = 0;
    ((signed char *)&r->color[3])[11] = 0;
    ((signed char *)&r->color[3])[12] = 1;
    ((signed char *)&r->color[3])[13] = 1;
    r->flags |= 0x40;
    r->order = 3;
    picture_queue_draw(r);
}

void building_f_01_draw_drawer_picture(Header *a)
{
    Sprite *b=(Sprite *)((char *)a+0x20);
    a->handle=(int)picture_get_buffer(0);
    a->id=-1;
    a->token=-1;
    a->flags=0;
    picture_queue_upload(a);
    memory_clear(b,sizeof(*b));
    b->texture=(int)picture_get_buffer(0);
    b->unk04=-1;
    b->clut=-1;
    b->flags|=1;
    b->order=1;
    picture_queue_draw(b);
}

void building_f_01_draw_drawer_scene(unsigned char * object0)
{
    int value2;

    building_f_01_draw_drawer_picture((Header *)object0);
    value2 = *(int *)(object0 + 0xb0);
    if (value2 != 0) {
        building_f_01_draw_rope_overlay((State_f6e130 *)object0);
    }
}

/* SH3_RODATA 0x01f70120 */
int building_f_01_take_rope(void)
{
    Puzzle *p = memory_segment_get_address(9);
    if (!CHECK(347)) {
        memory_clear(p, sizeof(*p));
        SET(347);
        p->alpha = 128;
        p->step = 0;
    }
    switch (p->step) {
    case 0:
        event_reset_background_dim();
        picture_load_to_buffer(7, 0);
        picture_load_to_buffer(8, 1);
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        p->step = 1;
    case 1:
        if (file_server_is_request_done(0, 1) && screen_fade_get_state(2)) {
            screen_fade_start(5, 0.8f);
            event_start_screen_mode();
            p->step = 2;
        }
        break;
    case 2:
        building_f_01_draw_drawer_scene((unsigned char *)p);
        if (screen_fade_get_state(4)) p->step = 3;
        break;
    case 3:
        building_f_01_draw_drawer_scene((unsigned char *)p);
        if (pad_is_action_on_in_mode(0, 0, 1, 0x80000)) p->step = 4;
        break;
    case 4:
        if (p->frame < 16) {
            ++p->frame;
            p->alpha = (16 - p->frame) * 128 / 16;
        } else {
            p->alpha = 0;
            p->step = 5;
            sound_se_play(0x2b21, 1.0f, 0.0f);
        }
        building_f_01_draw_drawer_scene((unsigned char *)p);
        break;
    case 5:
        building_f_01_draw_drawer_scene((unsigned char *)p);
        event_dim_background(1);
        if (!event_show_message(59)) return 0;
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        event_reset_message();
        p->step = 6;
        break;
    case 6:
        if (!screen_fade_get_state(2)) break;
        p->step = 7;
    default:
        event_end_screen_mode();
        screen_fade_start(5, 0.8f);
        if (CHECK(2869)) SET(2870);
        CLEAR(347);
        return 1;
    }
    return 0;
}

/* SH3_RODATA 0x01f700c0 */
static const Vector location = {{20400.0f, -500.0f, 18900.0f, 0.0f}};
static inline void sendSound(int id, Vector *point, float gain, float range, int flags, int pitch)
{
    sound_se_play_at(id, point, flags, pitch, gain, range);
}
static inline void playAt(int id, Vector *point, float range)
{
    sendSound(id, point, 1.0f, range, 0, 0x200);
}
int building_f_01_start_mannequin_scare(void)
{
    Vector pos;
    building_f_01_mannequin_scare_delay_seconds = 0.25f;
    pos = location;
    playAt(0x2b30, &pos, 16000.0f);
    event_flags_320 |= 0x400000;
    return 1;
}

void building_f_01_check_mannequin_scare(void)
{
    float pos[4];
    if (((event_flags_320 >> 22) & 1) || ((event_flags_320 >> 21) & 1)) return;
    if (((event_flags_352 >> 5) & 1) && ((event_flags_352 >> 6) & 1)) {
        player_get_position(pos);
        if (pos[2] < building_f_01_mannequin_scare_trigger_z) event_flags_320 |= 1u << 21;
    }
}

void building_f_01_enter_room(void)
{
    switch (map_get_room()) {
    case 0x70:
        building_f_01_mannequin_scare_trigger_z = 19300.0f + 700.0f * math_random_float();
        building_f_01_mannequin_scare_delay_seconds = 0.0f;
        break;
    case 0x71:
        building_f_01_elevator_doors_step = (int)(0);
        event_flags_1632 |= 1u << 28;
        break;
    case 0x74:
        building_f_01_drawer_step = (int)(0);
        event_flags_1664 |= 1;
        break;
    }
}
