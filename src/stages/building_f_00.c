/* Stage file building_f_00. */

#include "sprite.h"
#include "stages/building_f_00.h"
#include "game/character/character_data_load.h"
#include "game/cutscene/cutscene_play.h"
#include "game/cutscene/cutscene_stream.h"
#include "game/effect/screen_fade.h"
#include "game/effect/screen_filter.h"
#include "game/file/file_server_requests.h"
#include "game/graphics/picture_2d.h"
#include "game/input/pad_manager.h"
#include "game/main/frame_time.h"
#include "game/map/room_lookup.h"
#include "game/memory/memory_segments.h"
#include "game/player/player_access.h"
#include "game/sound/sd_sound_control.h"
#include "game/texture/noise_texture_layers.h"

/* Apparent pair of stage image layers. Draw descriptors, alpha and
   timeline semantics provisional. Assumes valid images and finite times. */
typedef struct { char *pixels; int first,last; short layer,reserved; } Texture;

typedef struct {
    Texture front,back;
    Sprite a,b;
    char *image,*background;
    char work[44];
    float time,length;
} Event;
#define CHECK(n) ((event_flags_0[(n) >> 5] >> ((n) & 31)) & 1)
#define SET(n) (event_flags_0[(n) >> 5] |= 1u << ((n) & 31))
#define CLEAR(n) (event_flags_0[(n) >> 5] &= ~(1u << ((n) & 31)))
/* Provisional scene and timing fields. */
typedef struct {
    char work[0xa8];
    void *first, *second;
    int step, skipped, cue, tick, other, counter, last;
    float end, previous, frame, state, elapsed, duration, next;
} Scene;
typedef struct { float time; void *data; } Cue;

extern void cutscene_start(void *);
extern float math_cos(float);
extern int math_random_int(void);
extern float math_random_float(void);
extern void memory_clear(void *, int);
extern unsigned event_flags_0[];
extern unsigned event_flags_1632;
extern void building_f_00_draw_vision_pictures(Event *e);
extern Cue building_f_00_arrival_vibration_table[];
extern unsigned char building_f_00_arrival_cutscene_record[];
extern int building_f_00_arrival_cutscene_fades;
extern int building_f_00_arrival_fade_out_mode;
extern float building_f_00_arrival_fade_in_start_seconds;
extern float building_f_00_arrival_fade_in_seconds;
extern float building_f_00_arrival_fade_out_offset_seconds;
extern float building_f_00_arrival_fade_out_seconds;
extern unsigned char building_f_00_arrival_cutscene_flags;

int building_f_00_flag_16_event_empty(void) { return 0x1; }

int building_f_00_flag_17_event_empty(void) { return 0x1; }

void building_f_00_draw_vision_pictures(Event *e)
{
    Texture *tex=&e->back;
    Sprite *d=&e->b;
    char *pixels;
    float t,alpha;
    screen_filter_request_letterbox(0);
    noise_layer_request_update();
    pixels=e->background+64;
    tex->pixels=pixels;
    tex->first=-1;
    tex->last=-1;
    tex->layer=0;
    picture_queue_upload(tex);
    memory_clear(d,sizeof(*d));
    (*(char **)&d->texture)=pixels;
    d->unk04=-1;
    d->clut=-1;
    d->flags|=1;
    d->order=1;
    picture_queue_draw(d);
    tex=&e->front;
    d=&e->a;
    pixels=e->image+64;
    tex->pixels=pixels;
    tex->first=-1;
    tex->last=-1;
    tex->layer=2;
    picture_queue_upload(tex);
    t=e->time;
    if(t<0.2f || t>e->length-0.2f) alpha=128.0f;
    else if(t<2.2f) {
        float phase=t-0.2f;
        alpha=128.0f-25.6f*(1.0f+math_cos(6.2831855f*phase/2.0f-3.1415927f))/2.0f;
    } else
        alpha=128.0f-64.0f*(1.0f+math_cos(6.2831855f*(t-2.0f-0.2f)/3.0f-3.1415927f))/2.0f;
    memory_clear(d,sizeof(*d));
    (*(char **)&d->texture)=pixels;
    d->unk04=-1;
    d->clut=-1;
    d->flags|=1;
    d->color[3]=(int)alpha;
    ((unsigned char *)&d->blend)[0]=0;
    ((unsigned char *)&d->blend)[1]=1;
    ((unsigned char *)&d->blend)[2]=0;
    ((unsigned char *)&d->blend)[3]=1;
    ((unsigned char *)&d->blend)[4]=0;
    d->flags|=32;
    d->order=3;
    picture_queue_draw(d);
}

void building_f_00_reset_scene_state(int arg0)
{
    memory_clear((void *)arg0, 0xe8);
}

/* SH3_RODATA 0x01f6ed00 */
int building_f_00_play_arrival_scene(void)
{
    Scene *e = memory_segment_get_address(9);
    if (!CHECK(14)) {
        SET(14);
        building_f_00_reset_scene_state((int)e);
        player_request_event_action(2);
        cutscene_set_flashlight(building_f_00_arrival_cutscene_flags & 1);
        cutscene_start(building_f_00_arrival_cutscene_record);
        SET(893);
    }
    switch (e->step) {
    case 0:
        e->second = character_data_find_loaded(1, 1);
        e->first = character_data_find_loaded(1, 0);
        screen_fade_start(3, 0.5f);
        e->step = 1;
    case 1:
        if (!file_server_is_request_done(0, 1) || !screen_fade_get_state(2)) break;
        e->step = 2;
    case 2:
        if (cutscene_update()) {
            if (building_f_00_arrival_fade_out_mode) e->step = 6;
            else e->step = 7;
            break;
        }
        e->previous = e->frame;
        e->frame = cutscene_get_frame();
        if (e->frame == e->previous) break;
        if (e->frame >= 30.0f * building_f_00_arrival_fade_in_start_seconds) {
            if (building_f_00_arrival_cutscene_fades) screen_fade_start(building_f_00_arrival_cutscene_fades, building_f_00_arrival_fade_in_seconds);
            e->step = 3;
        }
        break;
    case 3:
        if (cutscene_update()) {
            if (building_f_00_arrival_fade_out_mode) e->step = 6;
            else e->step = 7;
            break;
        }
        e->previous = e->frame;
        e->frame = cutscene_get_frame();
        if (e->frame >= 537.0f) {
            e->step = 4;
            e->duration = 5.4f;
            e->counter = e->last = sound_queued_stream_get_time();
        }
        break;
    case 4:
        e->counter = sound_queued_stream_get_time();
        if (e->counter > e->last) {
            e->elapsed += frame_get_seconds();
            e->last = e->counter;
        }
        building_f_00_draw_vision_pictures((Event *)e);
        if (pad_is_action_on_in_mode(0, 0, 1, 4)) {
            e->skipped = 1;
            sound_queued_stream_fade_out(5);
            if (building_f_00_arrival_fade_out_mode) e->step = 6;
            else e->step = 7;
            break;
        }
        sound_queued_stream_start();
        if (e->elapsed >= e->duration) {
            e->step = 5;
            e->tick = 0;
            screen_fade_start(14, 0.0f);
        }
        break;
    case 5:
        e->tick++;
        if (cutscene_update()) {
            if (building_f_00_arrival_fade_out_mode) e->step = 6;
            else e->step = 7;
            break;
        }
        e->previous = e->frame;
        e->frame = cutscene_get_frame();
        if (e->tick >= 2 && e->frame >= 538.0f) {
            switch (e->cue) {
            case 0:
                screen_fade_start(1, 0.0f);
                e->next = e->frame + 30.0f * math_random_float();
                e->cue++;
                break;
            }
            if (e->next <= e->frame) {
                Cue *cue = building_f_00_arrival_vibration_table;
                int i = math_random_int() % 4;
                while (i) {
                    --i;
                    ++cue;
                }
                pad_vibration_play(0, 1.0f, cue->data);
                e->next = 15.0f + e->frame + 30.0f * math_random_float();
            }
        }
        if (e->frame > e->previous) {
            e->end = cutscene_stream_get_frame_count();
            if (building_f_00_arrival_fade_out_mode && e->frame > e->end + 30.0f * building_f_00_arrival_fade_out_offset_seconds) e->step = 6;
        }
        break;
    case 6:
        if (e->skipped) {
            building_f_00_draw_vision_pictures((Event *)e);
            screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        } else {
            if (cutscene_was_skipped()) screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
            else screen_fade_start(building_f_00_arrival_fade_out_mode, building_f_00_arrival_fade_out_seconds);
            cutscene_update();
        }
        e->step = 7;
        break;
    case 7:
        e->frame = cutscene_get_frame();
        if (e->cue > 0 && e->next <= e->frame) {
            Cue *cue = building_f_00_arrival_vibration_table;
            int i = math_random_int() % 4;
            while (i) {
                --i;
                ++cue;
            }
            pad_vibration_play(0, 1.0f, cue->data);
            e->next = 15.0f + e->frame + 30.0f * math_random_float();
        }
        if (building_f_00_arrival_fade_out_mode && !screen_fade_get_state(0)) {
            cutscene_update();
            break;
        }
        if ((e->skipped || cutscene_was_skipped()) && sound_queued_stream_is_active()) {
            cutscene_update();
            break;
        }
        cutscene_end();
        pad_vibration_stop(0);
        e->step = 8;
        break;
    default:
        CLEAR(893);
        pad_vibration_stop(0);
        player_request_event_action(0);
        CLEAR(14);
        return 1;
    }
    return 0;
}

void building_f_00_enter_room(void)
{
    switch(map_get_room()){
    case 0x6c: event_flags_1632|=0x100000; break;
    case 0x6d: event_flags_1632|=0x200000; break;
    }
}

void building_f_00_update_room(void)
{
    switch (map_get_room()) {
    case 0x6c: break;
    }
}
