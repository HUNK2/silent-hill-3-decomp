/* Stage file hospital_f_00. */

#include "vector.h"
#include "stages/hospital_f_00.h"
#include "game/character/character_objects.h"
#include "game/combat/battle_interface.h"
#include "game/cutscene/cutscene_play.h"
#include "game/effect/screen_fade.h"
#include "game/event/event_common.h"
#include "game/event/event_main.h"
#include "game/file/file_server_requests.h"
#include "game/graphics/picture_2d.h"
#include "game/input/pad_manager.h"
#include "game/inventory/inventory.h"
#include "game/main/frame_time.h"
#include "game/main/global_flags.h"
#include "game/main/mode_stack.h"
#include "game/map/room_lookup.h"
#include "game/memory/memory_segments.h"
#include "game/player/player_access.h"
#include "game/save/save_data.h"
#include "game/sound/sd_sound_control.h"

typedef struct { float time; void *data; } Cue;
/* Values written to the screen rectangle have four fractional bits. */
typedef struct { void *texture; int first, last; short type; } Header;
typedef struct {
    void *texture;
    int first, last;
    short x0, y0, x1, y1, x2, y2, x3, y3;
    int u0, v0, u1, v1;
    unsigned char r, g, b, alpha, blend[5], options[8];
    char other[3];
    short layer, flags;
} Draw;
typedef struct {
    Header headers[2];
    Draw draws[2];
    int fieldA8, fieldAC;
    signed char alpha;
} State;
typedef struct { void *handle; int id, token; short flags, pad; } Small;
typedef struct { void *handle; int id,token; char pad[0x34]; short active,flags; } Large;
#define CHECK(n) ((event_flags_0[(n) >> 5] >> ((n) & 31)) & 1)
#define SET(n) (event_flags_0[(n) >> 5] |= 1u << ((n) & 31))
#define CLEAR(n) (event_flags_0[(n) >> 5] &= ~(1u << ((n) & 31)))
typedef struct { unsigned char work[0xa8]; int step, frame, alpha; } Puzzle;

extern void *character_find(int,short);
extern int sound_se_play_at(int, const float *, int, int, float, float);
extern int event_play_cutscene(void *, void *);
extern void picture_draw(void *);
extern void picture_upload(void *);
extern void player_get_position(float *);
extern void memory_clear(void *, int);
extern void light_add_point_character(const Vector *, const Vector *, const Vector *, int);
extern void deferred_callback_add(void *, void *, int);
extern unsigned event_flags_0[];
extern unsigned event_flags_32;
extern unsigned event_flags_512;
extern unsigned event_flags_544;
extern unsigned event_flags_576;
extern unsigned event_flags_608;
extern unsigned event_flags_864;
extern unsigned event_flags_1440;
extern unsigned event_flags_1760;
extern unsigned event_flags_1792;
extern unsigned event_flags_2976;
extern unsigned event_flags_3008;
extern void hospital_f_00_remover_draw_overlay(State *state);
extern void hospital_f_00_remover_draw_background(Small *a);
extern char hospital_f_00_remover_draw_alt;
extern char hospital_f_00_hospital_map_page_sounds[];
extern Cue hospital_f_00_scene_vibration_cues[];
extern char hospital_f_00_scene_cutscene_record[];
extern char hospital_f_00_scene_cutscene_fades[];
extern unsigned hospital_f_00_extra_nurse_numbers[];
extern int hospital_f_00_take_item_step;
extern int hospital_f_00_elevator_step;
extern float hospital_f_00_elevator_elapsed_seconds;
extern int hospital_f_00_room_is_started;
extern int hospital_f_00_view_picture_adh_message;
extern int hospital_f_00_view_picture_adh_picture;
extern int hospital_f_00_view_picture_adh_step;
extern Cue *hospital_f_00_scene_vibration_cue;
extern int hospital_f_00_scene_step;

int hospital_f_00_call_elevator(void)
{
    int result=0;
    if ((event_flags_576 >> 4 & 1) == 0) {
        event_flags_576 = event_flags_576 | 0x10;
        hospital_f_00_elevator_step = 0;
        hospital_f_00_elevator_elapsed_seconds = 0.0f;
        screen_fade_start(3,1.5f);
        event_start_screen_mode();
        sound_se_play(0x4a59, 1.0f, 0.0f);
    }
    hospital_f_00_elevator_elapsed_seconds += frame_get_seconds();
    switch(hospital_f_00_elevator_step) {
    case 0:
        if (hospital_f_00_elevator_elapsed_seconds < 0.5f) return 0;
        sound_se_play(0x4a58, 1.0f, 0.0f);
        ++hospital_f_00_elevator_step;
    case 1:
        if (hospital_f_00_elevator_elapsed_seconds < 1.5f) return 0;
        event_end_screen_mode();
        ++hospital_f_00_elevator_step;
        break;
    default:
        result=1;
        event_flags_576 = event_flags_576 & 0xffffffef;
        event_flags_1760 = event_flags_1760 | 0x80000000;
        event_flags_544 = event_flags_544 | 0x100;
        event_flags_2976 = event_flags_2976 | 0x8000;
        break;
    }
    return result;
}

int hospital_f_00_view_hospital_map(void)
{
    if(!((event_flags_512>>2)&1)){
        event_start_page_sounds(hospital_f_00_hospital_map_page_sounds);
        event_flags_512|=1u<<2;
        player_request_event_action(2);
    }
    if(!event_show_picture_with_message(0xba,0x1d)) return 0;
    {
        event_flags_512&=~(1u<<2);
        player_request_event_action(0);
    }
    return 1;
}

int hospital_f_00_view_picture_dla(void)
{
    mode_stack_push();
    if(!mode_stack_get()) player_request_event_action(0x2);
    mode_stack_pop();
    if(!event_show_picture_with_message(0x2e,0x25)) return 0;
    event_flags_1440 |= 0x20000;
    player_request_event_action(0);
    return 1;
}

int hospital_f_00_view_picture_dlb(void)
{
    mode_stack_push();
    if(!mode_stack_get()) player_request_event_action(0x2);
    mode_stack_pop();
    if(!event_show_picture_with_message(0x2f,0x28)) return 0;
    event_flags_1440 |= 0x40000;
    player_request_event_action(0);
    return 1;
}

int hospital_f_00_show_progress_message(void)
{
    int dialog, flag;
    if(!((event_flags_576>>14)&1)){
        event_flags_576 |= 0x4000;
        player_request_event_action(2);
    }
    if((event_flags_32>>5)&1) { dialog=0x20; flag=0x5aa; }
    else if((event_flags_544>>12)&1) { dialog=0x1f; flag=0x5aa; }
    else { dialog=0x1e; flag=0x5aa; }
    if(!event_show_message(dialog)) return 0;
    if(!((event_flags_0[flag>>5]>>(flag&31))&1))
        event_flags_0[flag>>5] |= 1u << (flag&31);
    player_request_event_action(0);
    event_flags_576 &= ~0x4000u;
    return 1;
}

int hospital_f_00_take_item(void)
{
    float position[4];
    int text;
    if (!((event_flags_576 >> 13) & 1)) {
        event_flags_576 |= 0x2000;
        hospital_f_00_take_item_step = 0;
        player_request_event_action(2);
    }
    text = ((event_flags_576 >> 12) & 1) ? 0x31 : 0x30;
    switch (hospital_f_00_take_item_step) {
    case 0:
        if (!event_show_message(text))
            return 0;
        if (event_is_cancel_requested() || ((event_flags_576 >> 12) & 1))
            goto finish;
        ++hospital_f_00_take_item_step;
        event_reset_message();
        player_get_position(position);
        sound_se_play_at(0x2b21, position, 0, 0, 1.0f, 10000.0f);
        break;
    }
    if (!event_show_message(15))
        return 0;
    inventory_add_item(18);
    event_flags_576 |= 0x1000;
finish:
    event_flags_576 &= ~0x2000u;
    player_request_event_action(0);
    return 1;
}

int hospital_f_00_play_scene(void)
{
    int result;
    switch (hospital_f_00_scene_step) {
    case 0:
        screen_fade_start(6, 0.0f);
        event_flags_864 |= 1u << 29;
        hospital_f_00_scene_vibration_cue = hospital_f_00_scene_vibration_cues;
        ++hospital_f_00_scene_step;
        break;
    }
    result = event_play_cutscene(hospital_f_00_scene_cutscene_record, hospital_f_00_scene_cutscene_fades);
    if (result) {
        event_flags_1760 &= ~(1u << 31);
        event_flags_1760 &= ~(1u << 27);
        pad_vibration_stop(0);
        event_flags_864 &= ~(1u << 29);
        screen_fade_start(5, 0.5f);
    } else {
        float now = cutscene_get_frame();
        while (hospital_f_00_scene_vibration_cue->time > 0.0f) {
            if (hospital_f_00_scene_vibration_cue->time > now)
                break;
            pad_vibration_play(0, 1.0f, hospital_f_00_scene_vibration_cue->data);
            ++hospital_f_00_scene_vibration_cue;
        }
    }
    return result;
}

int hospital_f_00_view_picture_adh(void)
{
    if (!((event_flags_576 >> 21) & 1)) {
        if (!((event_flags_512 >> 9) & 1) && !((event_flags_576 >> 20) & 1))
            hospital_f_00_view_picture_adh_step = 0;
        else
            hospital_f_00_view_picture_adh_step = 1;
        event_reset_message();
        player_request_event_action(2);
        if (!((event_flags_512 >> 9) & 1)) {
            hospital_f_00_view_picture_adh_picture = 0x27;
            if (!((event_flags_576 >> 20) & 1))
                hospital_f_00_view_picture_adh_message = 0x21;
            else
                hospital_f_00_view_picture_adh_message = 0x22;
        } else {
            hospital_f_00_view_picture_adh_picture = 0x28;
            hospital_f_00_view_picture_adh_message = 0x24;
        }
        event_flags_576 |= 1u << 21;
    }
    switch (hospital_f_00_view_picture_adh_step) {
    case 0:
        if (!event_show_message(0x23))
            return 0;
        event_reset_message();
        event_flags_576 |= 1u << 20;
        ++hospital_f_00_view_picture_adh_step;
        break;
    }
    if (!event_show_picture_with_message(hospital_f_00_view_picture_adh_picture, hospital_f_00_view_picture_adh_message))
        return 0;
    event_flags_3008 |= 0x2000;
    event_flags_576 &= ~(1u << 21);
    player_request_event_action(0);
    return 1;
}

void hospital_f_00_remover_draw_overlay(State *state)
{
    Header *h = &state->headers[1];
    Draw *d = &state->draws[1];
    h->texture = picture_get_buffer(0);
    h->first = -1;
    h->last = -1;
    h->type = 2;
    picture_upload(h);
    memory_clear(d, sizeof(*d));
    d->texture = picture_get_buffer(0);
    d->first = -1;
    d->last = -1;
    d->flags |= 1;
    d->u0 = 0;
    d->v0 = 0;
    d->u1 = 128 * 16;
    d->v1 = 192 * 16;
    d->flags &= ~8;
    d->flags |= 4;
    d->x0 = -60 * 16;
    d->y0 = -94 * 16;
    d->x1 = 68 * 16;
    d->y1 = -94 * 16;
    d->flags |= 2;
    d->x2 = -60 * 16;
    d->y2 = 98 * 16;
    d->x3 = 68 * 16;
    d->y3 = 98 * 16;
    d->flags |= 128;
    d->r = 128;
    d->g = 128;
    d->b = 128;
    d->flags |= 16;
    d->alpha = state->alpha;
    d->blend[0] = 0;
    d->blend[1] = 1;
    d->blend[2] = 0;
    d->blend[3] = 1;
    d->blend[4] = 0;
    d->flags |= 32;
    d->options[0] = 1;
    d->options[1] = 6;
    d->options[2] = 0;
    d->options[3] = 0;
    d->options[4] = 0;
    d->options[5] = 0;
    d->options[6] = 1;
    d->options[7] = 1;
    d->flags |= 64;
    d->layer = 3;
    picture_draw(d);
}

void hospital_f_00_remover_draw_background(Small *a)
{
    Large *b=(Large *)((char *)a+0x20);
    a->handle=picture_get_buffer(1);
    a->id=-1;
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

void hospital_f_00_remover_draw(unsigned char * object0)
{
    int value2;

    hospital_f_00_remover_draw_background((Small *)object0);
    value2 = *(int *)(object0 + 0xb0);
    if (value2 != 0) {
        hospital_f_00_remover_draw_overlay((State *)object0);
    }
}

void hospital_f_00_remover_queue_draw(void *x) { deferred_callback_add(&hospital_f_00_remover_draw_alt, x, 1); }

/* SH3_RODATA 0x01f6fa00 */
int hospital_f_00_use_remover(void)
{
    Puzzle *p = memory_segment_get_address(9);
    if (!CHECK(520)) {
        memory_clear(p, sizeof(*p));
        p->alpha = 128;
        event_reset_message();
        SET(520);
    }
    switch (p->step) {
    case 0:
        event_reset_background_dim();
        event_start_screen_mode();
        picture_load_to_buffer(40, 1);
        picture_load_to_buffer(41, 0);
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        p->step = 1;
    case 1:
        if (file_server_is_request_done(0, 1) && screen_fade_get_state(2)) {
            screen_fade_start(5, 0.8f);
            p->step = 2;
        }
        break;
    case 2:
        hospital_f_00_remover_queue_draw(p);
        if (screen_fade_get_state(4)) p->step = 3;
        break;
    case 3:
        hospital_f_00_remover_queue_draw(p);
        if (pad_is_action_on_in_mode(0, 0, 1, 0x80000)) p->step = 4;
        break;
    case 4:
        hospital_f_00_remover_queue_draw(p);
        event_dim_background(1);
        if (event_show_message(55)) {
            event_reset_message();
            p->step = 5;
            sound_se_play(0x3840, 1.0f, 0.0f);
        }
        break;
    case 5:
        if (p->frame < 8) {
            ++p->frame;
            p->alpha = (8 - p->frame) * 128 / 8;
        } else {
            p->alpha = 0;
            p->step = 6;
            sound_se_play(0x2b21, 1.0f, 0.0f);
        }
        hospital_f_00_remover_queue_draw(p);
        event_dim_background(1);
        break;
    case 6:
        hospital_f_00_remover_queue_draw(p);
        event_dim_background(1);
        if (event_show_message(56)) {
            event_reset_message();
            p->step = 7;
        }
        break;
    case 7:
        hospital_f_00_remover_queue_draw(p);
        event_dim_background(1);
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        if (screen_fade_get_state(2)) p->step = 8;
        break;
    default:
        event_end_screen_mode();
        screen_fade_start(5, 0.8f);
        if (CHECK(3021)) SET(3022);
        SET(3021);
        CLEAR(520);
        return 1;
    }
    return 0;
}

void hospital_f_00_remove_extra_nse(void)
{
    int active=0;
    unsigned *entry;
    for(entry=hospital_f_00_extra_nurse_numbers;*entry;++entry){
        void *object=character_find(0x203,(short)*entry);
        if(object){
            unsigned id;
            if(!battle_is_character_dead(object)) ++active;
            id=*entry;
            if(id!=0x11b && id!=0x11c){
                if(!((event_flags_512>>9)&1)) character_delete(0x203, (unsigned short)id);
                else if(active>1) character_delete(0x203, (unsigned short)*entry);
            }
        }
    }
}

void hospital_f_00_enter_room(void)
{
    if (!CHECK(543)) {
        hospital_f_00_first_entry_empty();
        SET(543);
    }
    if (!CHECK(601)) {
        save_data_store_game(0);
        inventory_flag_supply_levels(4);
        SET(601);
    }
    hospital_f_00_room_is_started = 0;
    switch (map_get_room()) {
    case 160:
        SET(1793);
        break;
    case 162:
        if (!CHECK(556) && !CHECK(37)) SET(555);
        else CLEAR(555);
        break;
    case 165:
        if (CHECK(556) && !CHECK(559) && !CHECK(578) && !CHECK(37) && !CHECK(558)) {
            SET(557);
            SET(558);
        } else CLEAR(557);
        if (CHECK(617)) hospital_f_00_scene_step = 0;
        break;
    case 161:
        SET(1795);
        break;
    }
}

void hospital_f_00_start_room(void) { hospital_f_00_room_is_started=1; switch(map_get_room()) { case 0x9f: hospital_f_00_remove_extra_nse(); break; } }

/* SH3_RODATA 0x01f6f9d0 */
/* SH3_RODATA 0x01f6f9e0 */
/* SH3_RODATA 0x01f6f9f0 */
static const Vector rangeValue = {{750.0f, 1250.0f, 0.0f, 0.0f}};
static const Vector colorValue = {{0.35f, 0.1f, 0.0f, 0.0f}};
static const Vector positionValue = {{-20000.0f, -820.0f, -61000.0f, 0.0f}};
void hospital_f_00_add_room_light(void)
{
    Vector range = rangeValue;
    Vector color = colorValue;
    Vector position = positionValue;
    if (!global_flag_is_set(2)) light_add_point_character(&color, &range, &position, 0x200);
}

void hospital_f_00_update_room(void)
{
    if (!hospital_f_00_room_is_started)
        hospital_f_00_start_room();
    switch (map_get_room()) {
    case 0xa0:
        if (!((event_flags_512 >> 3) & 1)) {
            event_set_map_part_flag(1);
            event_flags_1792 |= 4;
        } else {
            event_flags_1792 &= ~4u;
        }
        hospital_f_00_add_room_light();
        break;
    case 0xa2:
        if ((event_flags_544 >> 11) & 1) {
            event_set_map_part_flag(1);
            event_flags_1792 |= 16;
            event_flags_1792 |= 32;
        } else {
            event_flags_1792 &= ~16u;
            event_flags_1792 &= ~32u;
        }
        break;
    case 0xa5:
        if ((event_flags_544 >> 13) & 1) {
            event_set_map_part_flag(1);
            event_flags_1792 |= 0x100;
        } else {
            event_flags_1792 &= ~0x100u;
        }
        if (!((event_flags_512 >> 9) & 1)) {
            event_set_map_part_flag(2);
            event_flags_1792 |= 0x200;
        } else {
            event_flags_1792 &= ~0x200u;
        }
        if (!((event_flags_608 >> 9) & 1))
            event_set_map_part_flag(7);
        else
            event_set_map_part_flag(8);
        break;
    }
}

void hospital_f_00_first_entry_empty(void) {}
