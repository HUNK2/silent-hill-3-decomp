/* Stage file apart_00. */

#include "vector.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-store-v1.h"
#include "stages/apart_00.h"
#include "game/character/character_core.h"
#include "game/character/character_data_load.h"
#include "game/combat/battle_interface.h"
#include "game/cutscene/cutscene_play.h"
#include "game/effect/apart_00_screen_track.h"
#include "game/effect/screen_fade.h"
#include "game/enemy/enemy_manager.h"
#include "game/event/event_common.h"
#include "game/file/file_server_requests.h"
#include "game/graphics/picture_2d.h"
#include "game/input/pad_manager.h"
#include "game/inventory/inventory.h"
#include "game/main/frame_time.h"
#include "game/map/room_lookup.h"
#include "game/memory/memory_segments.h"
#include "game/player/player_access.h"
#include "game/save/game_data.h"
#include "game/save/save_data.h"
#include "game/sound/sd_sound_control.h"
#include "game/texture/character_texture_requests.h"

typedef struct Range Range;
typedef struct Timeline2 Timeline2;

typedef struct Config Config;

#define CHECK(n) ((event_flags_0[(n) >> 5] >> ((n) & 31)) & 1)
#define SET(n) (event_flags_0[(n) >> 5] |= 1u << ((n) & 31))
#define CLEAR(n) (event_flags_0[(n) >> 5] &= ~(1u << ((n) & 31)))

/* Five 16-byte headers are followed by five 68-byte work records.
   The sixth range is the observed index-5 sentinel. */
typedef struct { int id, a, b; short type; } Header;
typedef struct {
    int id, a, b;
    char reserved[0x23];
    unsigned char data[6];
    char pad[11];
    short mode, flags;
} Record;
typedef struct { Header header[5]; Record record[5]; char pad[16]; float value; } State;
struct Range {
    int index;
    int cue;
    float start;
    float high;
    int intro;
    float fadeIn;
    int outro;
    float fadeOut;
};
typedef struct { int action; float time,duration; } Event;
typedef struct { char work[0x1a8]; int index; char pad[8]; float elapsed; int unknown; Event events[]; } Timeline;
struct Timeline2 {
    char work[420];
    int step;
    int state;
    int cancel;
    int spare;
    float elapsed;
    float duration;
    Event events[11];
};
/* Inferred camera event states and table fields. */

typedef union { Matrix *matrix; Vector storage; } MatrixHandle;
typedef struct {
    int view;
    float limit;
} ViewChoice;
struct Config {
    int reserved;
    int locator;
    float x;
    float y;
    ViewChoice brightness_parts[8];
    unsigned char padding[64];
};
typedef struct {
    int step;
    int previous_step;
    int map_part;
    float flicker;
    float brightness;
    float remaining_seconds;
    float duration_seconds;
} State_f6e060;
/* Provisional stage record and transform layout inferred from offsets. */

extern void *character_find(int, int);
extern int event_play_cutscene(void *, void *);
extern void event_get_locator_matrices(void *, void *, int);
extern void picture_draw(Record *);
extern void picture_upload(Header *);
extern int math_random_int(void);
extern float math_random_float(void);
extern void memory_clear(void *, int);
extern void background_part_set_matrix(int, const Matrix *);
extern void light_add_point_world(Vector *, Vector *, Vector *, int);
extern void deferred_callback_add(void *, void *, int);
extern unsigned event_flags_864;
extern char apart_00_draw_slideshow_picture_alt;
extern void apart_00_update_slideshow_fades(Timeline *p);
extern void apart_00_setup_slideshow(Timeline2 *p);
extern char apart_00_movie_subtitle_times[];
extern char apart_00_coming_home_cutscene_record[];
extern char apart_00_coming_home_cutscene_fades[];
extern char apart_00_killer_reveal_cutscene_record[];
extern char apart_00_killer_reveal_cutscene_fades[];
extern char apart_00_grief_cutscene_record[];
extern char apart_00_grief_cutscene_fades[];
extern char apart_00_farewell_to_dad_cutscene_record[];
extern char apart_00_farewell_to_dad_cutscene_fades[];
extern unsigned char apart_00_map_scene_cutscene_record[];
extern Vector apart_00_flicker_light_base_color;
extern Vector apart_00_flicker_light_base_range;
extern int apart_00_map_scene_step;
extern int apart_00_killer_reveal_step;
extern int apart_00_coming_home_scene_step;
extern unsigned event_flags_448;
extern unsigned event_flags_1760;

void apart_00_draw_slideshow_picture(State *state)
{
    extern Range apart_00_slideshow_slides[6];
    int i;
    Range *range;
    for (i = 0, range = apart_00_slideshow_slides; i < 5; ++i, ++range) {
        if (state->value >= range->start && state->value <= range->high)
            break;
    }
    if (range->index < 5) {
        Header *h = &state->header[range->index];
        Record *r = &state->record[range->index];
        h->id = (int)picture_get_buffer(range->index);
        h->a = -1;
        h->b = -1;
        h->type = 0;
        picture_upload(h);
        memory_clear(r, sizeof(*r));
        r->id = (int)picture_get_buffer(range->index);
        r->a = -1;
        r->b = -1;
        r->flags |= 1;
        r->data[0] = 128;
        r->data[1] = 0;
        r->data[2] = 1;
        r->data[3] = 0;
        r->data[4] = 1;
        r->data[5] = 0;
        r->flags |= 0x20;
        r->mode = 1;
        picture_draw(r);
    }
}

 void apart_00_slideshow_queue_draw(void *x) { deferred_callback_add(&apart_00_draw_slideshow_picture_alt, x, 1); }

void apart_00_update_slideshow_fades(Timeline *p)
{
    int index=p->index;
    if (p->events[index].action && p->elapsed >= p->events[index].time) {
        screen_fade_start(p->events[index].action,p->events[index].duration);
        ++p->index;
    }
}

void apart_00_setup_slideshow(Timeline2 *p)
{
    extern Range apart_00_slideshow_slides[];
    int i,n;
    Range *q;
    memory_clear(p,sizeof(*p));
    for (q=apart_00_slideshow_slides,i=0,n=0;i<5;++i,++q){
        picture_load_to_buffer(q->cue, i);
        if(q->intro) {
            p->events[n].action=q->intro;
            p->events[n].time=q->start;
            p->events[n++].duration=q->fadeIn;
        }
        if(q->outro) {
            p->events[n].action=q->outro;
            p->events[n].time=q->high-q->fadeOut;
            p->events[n++].duration=q->fadeOut;
        }
    }
    p->duration=q->start;
}

int apart_00_play_third_ending(void)
{
    extern unsigned event_flags_0[];
    Timeline2 *event = memory_segment_get_address(9);
    if (!CHECK(464)) {
        SET(464);
        apart_00_setup_slideshow(event);
        player_request_event_action(2);
        event->step = 4;
    }
    switch (event->step) {
    case 0:
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        event_start_screen_mode();
        event->step = 1;
    case 1:
        if (!file_server_is_request_done(0, 1)) break;
        if (!screen_fade_get_state(2)) break;
        event->step = 2;
    case 2:
        apart_00_update_slideshow_fades((Timeline *)event);
        apart_00_slideshow_queue_draw(event);
        if (pad_is_action_on_in_mode(0, 0, 1, 4)) event->cancel = 1;
        event->elapsed += frame_get_seconds();
        if (event->cancel || event->elapsed >= event->duration) {
            event_end_screen_mode();
            if (event->cancel) {
                event->step = 3;
                screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
            } else event->step = 4;
        }
        break;
    case 3:
        if (!screen_fade_get_state(2)) break;
        event->step = 4;
    default:
        event_start_movie(7, 93, apart_00_movie_subtitle_times);
        SET(890);
        CLEAR(464);
        game_data_set_ending(3);
        return 1;
    }
    return 0;
}

int apart_00_play_coming_home_scene(void)
{
    extern unsigned event_flags_0[];
    int done;
    float frame;
    if (!CHECK(20)) {
        apart_00_coming_home_scene_step = 0;
        SET(20);
        effect_apart_00_reset_screen_track();
        SET(893);
    }
    done = event_play_cutscene(apart_00_coming_home_cutscene_record, apart_00_coming_home_cutscene_fades);
    frame = cutscene_get_frame();
    if (frame > 0.0f) effect_apart_00_apply_screen_track();
    switch (apart_00_coming_home_scene_step) {
    case 0:
        if (frame > 2100.0f) {
            screen_fade_start(4, 3.5f);
            apart_00_coming_home_scene_step = 1;
        }
        break;
    case 1:
        if (frame > 2500.0f) {
            screen_fade_start(5, 1.0f);
            if (game_data_get_costume() == 1) {
                character_texture_request_set(256, 0, character_data_find_loaded(1, 10));
                character_texture_request_set(256, 1, character_data_find_loaded(1, 5));
            }
            apart_00_coming_home_scene_step = 2;
        }
        break;
    }
    if (done) {
        CLEAR(20);
        CLEAR(893);
        effect_apart_00_end_screen_track();
        character_texture_request_reset(256, 0);
        character_texture_request_reset(256, 1);
        inventory_equip_weapon(10);
        inventory_set_item_in_use(24, 0);
    }
    return done;
}

int apart_00_play_killer_reveal(void)
{
    int result;
    void *object;
    switch (apart_00_killer_reveal_step) {
    case 0:
        screen_fade_start(2, 0.0f);
        ++apart_00_killer_reveal_step;
        break;
    }
    result = event_play_cutscene(apart_00_killer_reveal_cutscene_record, apart_00_killer_reveal_cutscene_fades);
    object = character_find(0x211, 0xf0);
    if (!result) {
        battle_set_character_active(0x211, 0xf0, 0);
        character_set_visible(object, 0);
    } else {
        battle_set_character_active(0x211, 0xf0, 1);
        character_set_visible(object, 1);
        screen_fade_start(5, 0.5f);
        if (cutscene_was_skipped())
            sound_stream_play(0x2732, 3, 1, 1.0f);
    }
    return result;
}

int apart_00_play_grief_scene(void)
{
    int result=event_play_cutscene(apart_00_grief_cutscene_record,apart_00_grief_cutscene_fades);
    if(result){
        inventory_equip_weapon(0);
        event_flags_864&=~0x20000000u;
    } else event_flags_864|=0x20000000u;
    return result;
}

int apart_00_play_farewell_to_dad(void)
{
    int result=event_play_cutscene(apart_00_farewell_to_dad_cutscene_record,apart_00_farewell_to_dad_cutscene_fades);
    if(result){
        if(cutscene_was_skipped()) sound_stream_play(0x271e,3,1,1.0f);
        screen_fade_start(5,0.5f);
    }
    return result;
}

void apart_00_play_map_scene(void)
{
    switch (apart_00_map_scene_step) {
    case 0:
        sound_stream_fade_out(2, 1);
        event_flags_864 |= 0x20000000u;
        ++apart_00_map_scene_step;
        break;
    }
    if (event_play_faded_cutscene_lit(apart_00_map_scene_cutscene_record, 1, 1)) event_flags_864 &= ~0x20000000u;
}

void apart_00_reset_flicker_lights(void)
{
    extern unsigned char apart_00_flicker_lights[];
    memory_clear(apart_00_flicker_lights, 0x38);
}

void apart_00_update_flicker_light(int index)
{
    extern State_f6e060 apart_00_flicker_lights[];
    extern Config apart_00_flicker_light_table[];
    State_f6e060 *state = &apart_00_flicker_lights[index];
    Config *config = &apart_00_flicker_light_table[index];
    MatrixHandle first, second;
    Vector target, scale, offset;

    if (cutscene_get_state())
        return;
    if (index == 1) {
        state->step = 0;
        state->remaining_seconds = state->duration_seconds = 2.0f;
    }
    switch (state->step) {
    case 4:
        if (math_random_int() & 3) {
            if (state->flicker != 0.0f)
                state->flicker = 0.0f;
            else
                state->flicker = 0.1f;
        }
        state->brightness = state->flicker + 0.6f * (state->duration_seconds - state->remaining_seconds) / state->duration_seconds;
        if (!(0.1f + state->remaining_seconds <= state->duration_seconds))
            state->map_part = config->brightness_parts[7].view;
        else
            state->map_part = config->brightness_parts[5].view;
        if (!(state->remaining_seconds <= 0.0f)) {
            state->remaining_seconds -= frame_get_seconds();
        } else {
            state->step = 0;
            state->remaining_seconds = state->duration_seconds = 2.0f + 5.0f * math_random_float();
            state->map_part = config->brightness_parts[0].view;
        }
        state->previous_step = 4;
        break;
    case 2:
        if (math_random_int() & 3) {
            if (state->flicker != 0.0f)
                state->flicker = 0.0f;
            else
                state->flicker = 0.1f;
        }
        if (!(state->remaining_seconds <= 0.0f)) {
            int i;

            state->remaining_seconds -= frame_get_seconds();
            state->brightness = 0.4f + 1.1f * state->remaining_seconds / state->duration_seconds;
            for (i = 0; i < 5; ++i) {
                if (!(state->brightness <= config->brightness_parts[i].limit)) {
                    state->map_part = config->brightness_parts[i].view;
                    break;
                }
            }
            if ((i == 3 || i == 4) && !state->flicker)
                state->map_part = config->brightness_parts[5].view;
            state->brightness += state->flicker;
        } else {
            state->step = 3;
            state->remaining_seconds = state->duration_seconds = 1.0f + 2.0f * math_random_float();
            state->brightness = 0.0f;
            state->map_part = config->brightness_parts[7].view;
            state->previous_step = 2;
        }
        break;
    case 3:
        if (!(0.05f + state->remaining_seconds <= state->duration_seconds))
            state->map_part = config->brightness_parts[6].view;
        else
            state->map_part = config->brightness_parts[7].view;
        if (state->duration_seconds - state->remaining_seconds < 0.05f)
            state->brightness = 0.2f * ((0.05f + state->remaining_seconds) - state->duration_seconds) / 0.05f;
        else
            state->brightness = 0.0f;
        if (!(state->remaining_seconds <= 0.0f)) {
            state->remaining_seconds -= frame_get_seconds();
        } else {
            if (math_random_int() % 2) {
                state->step = 4;
                state->remaining_seconds = state->duration_seconds = 0.2f;
                state->map_part = config->brightness_parts[7].view;
            } else {
                state->step = 1;
                state->remaining_seconds = state->duration_seconds = 0.4f + 0.8f * math_random_float();
                state->map_part = config->brightness_parts[7].view;
            }
            state->previous_step = 3;
        }
        break;
    case 1:
        if (math_random_int() & 3) {
            if (state->flicker != 0.0f)
                state->flicker = 0.0f;
            else
                state->flicker = 0.1f;
        }
        state->brightness = 0.6f + state->flicker;
        if (!(0.1f + state->remaining_seconds <= state->duration_seconds))
            state->map_part = config->brightness_parts[7].view;
        else
            state->map_part = config->brightness_parts[4].view;
        if (!(state->remaining_seconds <= 0.0f)) {
            state->remaining_seconds -= frame_get_seconds();
        } else {
            state->step = 3;
            state->remaining_seconds = state->duration_seconds = 1.0f + 2.0f * math_random_float();
            state->map_part = config->brightness_parts[7].view;
            state->brightness = 0.0f;
        }
        state->previous_step = 1;
        break;
    default:
        if (math_random_int() & 3) {
            if (state->flicker != 0.0f)
                state->flicker = 0.0f;
            else
                state->flicker = 0.1f;
        }
        state->brightness = 1.5f + state->flicker;
        state->map_part = config->brightness_parts[0].view;
        if (!(state->remaining_seconds <= 0.0f)) {
            state->remaining_seconds -= frame_get_seconds();
        } else {
            state->previous_step = state->step;
            state->step = 2;
            state->duration_seconds = state->remaining_seconds = 1.0f + 2.0f * math_random_float();
        }
        break;
    }
    event_set_map_part_flag(state->map_part);
    scale = apart_00_flicker_light_base_color;
    scale.v[0] = state->brightness;
    scale.v[1] = state->brightness;
    scale.v[2] = state->brightness;
    offset = apart_00_flicker_light_base_range;
    offset.v[0] = config->x;
    offset.v[1] = config->y;
    event_get_locator_matrices(&first, &second, config->locator);
    sh3_copy_quad(&target, &first.matrix->row[3]);
    light_add_point_world(&scale, &offset, &target, index + 5);
}

int apart_00_is_flicker_light_on(int arg0)
{
    extern unsigned char apart_00_flicker_lights[];
    int value0;

    value0 = *(int *)((apart_00_flicker_lights + ((unsigned)arg0 * 28)));
    return (((unsigned)(value0 ^ 3) < 1) ^ 1);
}

void apart_00_get_flicker_light_position(int index, Vector *position)
{
    extern const Config apart_00_flicker_light_table[];
    Matrix *matrices[4];
    int counts[4];

    unsigned int address = (unsigned int)&apart_00_flicker_light_table[index];
    event_get_locator_matrices(matrices, counts, ((const Config *)address)->locator);
    sh3_copy_quad(position, &matrices[0]->row[3]);
}

void apart_00_enter_room(void)
{
    extern unsigned event_flags_0;
    if (!((event_flags_448 >> 17) & 1)) {
        apart_00_set_extra_event_flags();
        event_flags_448 |= 1u << 17;
    }
    switch (map_get_room()) {
    case 0x97:
        apart_00_reset_flicker_lights();
        apart_00_killer_reveal_step = 0;
        if (!((event_flags_0 >> 22) & 1)) {
            save_data_store_game(0);
            if ((event_flags_0 >> 21) & 1)
                screen_fade_start(2, 0.0f);
        }
        break;
    case 0x96:
        if (event_get_movie()) {
            screen_fade_start(2, 0.0f);
        } else {
            if (!((event_flags_448 >> 14) & 1) && !((event_flags_448 >> 5) & 1))
                event_flags_448 |= 0x20;
            event_flags_1760 |= 0x200;
        }
        break;
    case 0x98:
        event_flags_1760 |= 0x40;
        break;
    case 0x95:
        event_flags_1760 |= 0x100;
        event_flags_1760 |= 0x400;
        break;
    case 0x9a:
        apart_00_map_scene_step = 0;
        break;
    }
}

void apart_00_update_room(void)
{
    extern unsigned int event_flags_0;
    Matrix *models[4];
    int counts[4];
    Matrix pose;

    switch (map_get_room()) {
    case 150:
        if ((event_flags_0 >> 24) & 1u) {
            event_set_map_part_flag(1);
            event_set_map_part_flag(2);
        }
        break;
    case 151:
        if ((event_flags_0 >> 22) & 1u) {
            event_get_locator_matrices(models, counts, 1);
            sh3_store_matrix4(models[0], &pose);
            background_part_set_matrix(1, &pose);
        }
        apart_00_update_flicker_light(0);
        apart_00_update_flicker_light(1);
        if (!player_is_dead() && enemy_is_boss_defeated(2)) {
            unsigned int previous = event_flags_448;
            if (!((previous >> 6) & 1u)) {
                event_flags_448 = previous | 0x40u;
                sound_stream_fade_out(2, 2);
            }
        }
        break;
    case 152:
        if ((event_flags_0 >> 24) & 1u) {
            event_set_map_part_flag(3);
            event_set_map_part_flag(4);
            event_set_map_part_flag(2);
            event_set_map_part_flag(1);
        }
        break;
    case 153:
        if (!((event_flags_448 >> 9) & 1u)) {
            event_set_map_part_flag(9);
            event_flags_1760 |= 0x800u;
        } else {
            event_flags_1760 &= ~0x800u;
        }
        break;
    }
}

void apart_00_set_extra_event_flags(void)
{
    if(game_data_is_extra_available(7)==1 && !((event_flags_448>>7)&1)) event_flags_448|=0x80;
    if(game_data_is_extra_available(9)==1 && !((event_flags_448>>14)&1)) event_flags_448|=0x4000;
}
