/* Stage file building_b_00. */

#include "stages/building_b_00.h"
#include "game/collision/collision_body.h"
#include "game/cutscene/cutscene_play.h"
#include "game/effect/screen_fade.h"
#include "game/event/event_common.h"
#include "game/event/event_main.h"
#include "game/file/file_server_requests.h"
#include "game/graphics/picture_2d.h"
#include "game/input/pad_manager.h"
#include "game/inventory/inventory.h"
#include "game/item/item_popup.h"
#include "game/lighting/shadow_volume.h"
#include "game/main/frame_time.h"
#include "game/map/room_lookup.h"
#include "game/memory/memory_segments.h"
#include "game/player/player_access.h"
#include "game/sound/sd_sound_control.h"

typedef struct Event Event;

#define CHECK(n) ((event_flags_0[(n) >> 5] >> ((n) & 31)) & 1)
#define SET(n) (event_flags_0[(n) >> 5] |= 1u << ((n) & 31))
#define CLEAR(n) (event_flags_0[(n) >> 5] &= ~(1u << ((n) & 31)))

/* Each table entry tests up to two IDs against the recorded sequence. */
typedef struct { int first, second, required[2], field16; } Entry;
typedef struct { char pad[0x290]; int building_b_tale_order[3]; } Game;
struct Event {
    int phase;
    int firstText;
    int secondText;
};
typedef struct { float time; int id; } Cue;

extern int event_play_cutscene(void *, void *);
extern void memory_clear(void *, int);
extern unsigned event_flags_32;
extern unsigned int event_flags_352;
extern unsigned int event_flags_1440;
extern unsigned event_flags_1696;
extern void building_b_00_pick_tale_start_text(int *event);
extern char building_b_00_room_126_pre_writing_floors_a[];
extern char building_b_00_room_126_pre_writing_floors_b[];
extern char building_b_00_room_126_pre_writing_floors_c[];
extern char building_b_00_room_126_pre_writing_walls[];
extern Entry building_b_00_tale_start_text_table[];
extern Entry building_b_00_tale_end_text_table[];
extern Cue building_b_00_writing_vibration_cues[];
extern char building_b_00_writing_cutscene_record[];
extern char building_b_00_writing_cutscene_fades[];
extern int building_b_00_liver_pickup_step;
extern int building_b_00_elevator_step;
extern float building_b_00_elevator_elapsed_seconds;
extern Cue *building_b_00_writing_vibration_cue;
extern int building_b_00_writing_cutscene_is_started;
extern unsigned event_flags_384;

int building_b_00_use_elevator(void)
{
    extern unsigned event_flags_0[];
    int result=0;
    unsigned flags, other;
    if ((event_flags_0[12] >> 0x16 & 1) == 0) {
        building_b_00_elevator_step = 0;
        event_flags_0[12] = event_flags_0[12] | 0x400000;
        building_b_00_elevator_elapsed_seconds = 0.0f;
        screen_fade_start(3,1.5f);
        event_start_screen_mode();
        sound_se_play(0x4a59,1.0f,0.0f);
    }
    building_b_00_elevator_elapsed_seconds += frame_get_seconds();
    switch(building_b_00_elevator_step) {
    case 0:
        if (building_b_00_elevator_elapsed_seconds < 0.5f) return 0;
        sound_se_play(0x4a58,1.0f,0.0f);
        ++building_b_00_elevator_step;
    case 1:
        if (building_b_00_elevator_elapsed_seconds < 1.5f) return 0;
        event_end_screen_mode();
        ++building_b_00_elevator_step;
        break;
    default:
        result=1;
        event_flags_0[12] &= 0xffbfffff;
        event_flags_0[52] |= 0x40000000;
        other=event_flags_0[90] | 0x100000;
        flags=event_flags_0[12];
        event_flags_0[90]=other;
        event_flags_0[12]=flags | 0x40;
        break;
    }
    return result;
}

void building_b_00_pick_tale_start_text(int *event)
{
    extern Game event_flags_0;
    Game *game = &event_flags_0;
    int i, mismatch;
    Entry *entry;
    memory_clear(event, 12);
    for (entry = building_b_00_tale_start_text_table; entry->required[0]; ++entry) {
        mismatch = 0;
        for (i = 0; i < 2; ++i) {
            if (entry->required[i] && game->building_b_tale_order[i] != entry->required[i]) {
                mismatch = 1;
                break;
            }
        }
        if (!mismatch)
            break;
    }
    event[1] = entry->first;
    event[2] = entry->second;
    if (!((event_flags_384 >> 24) & 1)) {
        for (i = 0; i < 3; ++i) {
            if (game->building_b_tale_order[i] == 1)
                break;
            if (!game->building_b_tale_order[i]) {
                game->building_b_tale_order[i] = 1;
                break;
            }
        }
        player_request_event_action(2);
        event[0] = 0;
    } else {
        player_request_event_action(5);
        event[0] = 1;
    }
    event_reset_message();
}

/* SH3_RODATA 0x01f6fa80 */
int building_b_00_read_tale_start(void)
{
    int result = 0;
    Event *event = memory_segment_get_address(9);
    if (!((event_flags_352 >> 25) & 1)) {
        building_b_00_pick_tale_start_text((int *)event);
        event_flags_352 |= 1u << 25;
    }
    switch (event->phase) {
    case 0:
        if (!event_show_message(event->firstText)) return 0;
        event->phase = 1;
        player_request_event_action(5);
        /* Fall through. */
    case 1:
        if (!player_is_event_action_done()) return 0;
        event->phase = 2;
        event_reset_message();
        /* Fall through. */
    case 2:
        if (!event_show_picture_with_message(14, 34)) return 0;
        if ((event_flags_384 >> 24) & 1) {
            event->phase = 4;
        } else {
            event_reset_message();
            event->phase = 3;
        }
        break;
    case 3:
        if (!event_show_message(event->secondText)) return 0;
        event->phase = 4;
        /* Fall through. */
    case 4:
        player_request_event_action(6);
        event->phase = 5;
        break;
    case 5:
        if (!player_is_event_action_done()) return 0;
        event->phase = 6;
        /* Fall through. */
    default:
        if (!((event_flags_1440 >> 7) & 1)) event_flags_1440 |= 0x80;
        event_flags_384 |= 1u << 24;
        event_reset_message();
        event_flags_352 &= ~(1u << 25);
        player_request_event_action(0);
        result = 1;
        break;
    }
    return result;
}

int building_b_00_take_liver(void)
{
    if (!((event_flags_384 >> 11) & 1)) {
        item_popup_load(0x3a);
        building_b_00_liver_pickup_step = 0;
        event_reset_message();
        event_flags_384 |= 0x800;
        player_request_event_action(2);
    }
    switch (building_b_00_liver_pickup_step) {
    case 0:
        if (!event_show_message(0x29))
            return 0;
        if (event_is_cancel_requested())
            goto finish;
        item_popup_show(0x3a, 0.2f);
        event_reset_message();
        sound_se_play(0x2b21, 1.0f, 0.0f);
        inventory_add_item(0x3a);
        event_flags_384 |= 0x1000;
        ++building_b_00_liver_pickup_step;
        break;
    }
    if (!event_show_message(0x33))
        return 0;
    item_popup_hide(0.2f);
    finish:
    event_flags_384 &= ~0x800u;
    player_request_event_action(0);
    return 1;
}

int building_b_00_play_writing_cutscene(void)
{
    int result;
    float now;
    if (!building_b_00_writing_cutscene_is_started) {
        building_b_00_writing_vibration_cue = building_b_00_writing_vibration_cues;
        ++building_b_00_writing_cutscene_is_started;
    }
    result = event_play_cutscene(building_b_00_writing_cutscene_record, building_b_00_writing_cutscene_fades);
    now = cutscene_get_frame();
    if (!result && now) {
        event_flags_32 |= 1u << 22;
        while (building_b_00_writing_vibration_cue->time > 0.0f) {
            if (building_b_00_writing_vibration_cue->time > now)
                break;
            pad_vibration_play(0, 1.0f, (void *)building_b_00_writing_vibration_cue->id);
            ++building_b_00_writing_vibration_cue;
        }
    } else if (result) {
        event_flags_32 &= ~(1u << 22);
        pad_vibration_stop(0);
        area_sound_set_state(1);
    }
    return result;
}

void building_b_00_pick_tale_end_text(int *event)
{
    extern Game event_flags_0;
    Game *game = &event_flags_0;
    int i, mismatch;
    Entry *entry;
    memory_clear(event, 12);
    for (entry = building_b_00_tale_end_text_table; entry->required[0]; ++entry) {
        mismatch = 0;
        for (i = 0; i < 2; ++i) {
            if (entry->required[i] && game->building_b_tale_order[i] != entry->required[i]) {
                mismatch = 1;
                break;
            }
        }
        if (!mismatch)
            break;
    }
    event[1] = entry->first;
    event[2] = entry->second;
    if (!((event_flags_384 >> 26) & 1)) {
        for (i = 0; i < 3; ++i) {
            if (game->building_b_tale_order[i] == 3)
                break;
            if (!game->building_b_tale_order[i]) {
                game->building_b_tale_order[i] = 3;
                break;
            }
        }
        event[0] = 0;
    } else {
        event[0] = 1;
    }
    event_reset_message();
}

/* SH3_RODATA 0x01f6faa0 */
int building_b_00_read_tale_end(void)
{
    extern unsigned event_flags_0[];
    Event *p = memory_segment_get_address(9);
    if (!CHECK(404)) {
        player_request_event_action(2);
        building_b_00_pick_tale_end_text((int *)p);
        building_b_00_writing_cutscene_is_started = 0;
        SET(404);
    }
    switch (p->phase) {
    case 0:
        if (!event_show_message(p->firstText)) return 0;
        event_reset_message();
        p->phase = 1;
    case 1:
        event_reset_background_dim();
        picture_load(15);
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        event_start_screen_mode();
        p->phase = 2;
    case 2:
        if (!file_server_is_request_done(0, 1) || !screen_fade_get_state(2)) break;
        screen_fade_start(5, 0.8f);
        p->phase = 3;
    case 3:
        event_draw_main_picture();
        if (!screen_fade_get_state(4)) break;
        p->phase = 4;
    case 4:
        event_draw_main_picture();
        if (!pad_is_action_on_in_mode(0, 0, 1, 0x80000)) break;
        p->phase = 5;
    case 5:
        event_draw_main_picture();
        event_dim_background(1);
        if (!event_show_message(29)) break;
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        p->phase = 6;
    case 6:
        if (!screen_fade_get_state(2)) break;
        event_end_screen_mode();
        if (!CHECK(405)) p->phase = 7;
        else p->phase = 8;
        break;
    case 7:
        if (!building_b_00_play_writing_cutscene()) break;
        SET(53);
        SET(405);
        if (CHECK(2898)) SET(3239);
        p->phase = 8;
    default:
        CLEAR(404);
        player_request_event_action(0);
        if (!CHECK(1449)) SET(1449);
        SET(410);
        screen_fade_start(5, 0.8f);
        return 1;
    }
    return 0;
}

void building_b_00_enter_room(void)
{
    switch(map_get_room()){
    case 0x7e: event_flags_1696|=0x2; break;
    case 0x81: event_flags_1696|=0x10; break;
    }
}

void building_b_00_update_room(void)
{
    extern unsigned event_flags_0[];
    switch (map_get_room()) {
    case 0x81:
        if (!((event_flags_0[1] >> 22) & 1)) {
            event_set_map_part_flag(1);
            event_set_map_part_flag(2);
        }
        break;
    case 0x7f:
        if (!((event_flags_0[12] >> 12) & 1)) {
            event_set_map_part_flag(7);
            event_flags_0[53] |= 4;
        } else {
            event_flags_0[53] &= ~4u;
        }
        break;
    case 0x7e:
        if (!((event_flags_0[12] >> 21) & 1) &&
            (((event_flags_0[12] >> 24) & 1) || ((event_flags_0[12] >> 25) & 1)))
            event_flags_0[13] |= 16;
        else
            event_flags_0[13] &= ~16u;
        if (!((event_flags_0[12] >> 21) & 1)) {
            collision_add_dynamic_floors(building_b_00_room_126_pre_writing_floors_a);
            collision_add_dynamic_floors(building_b_00_room_126_pre_writing_floors_b);
            collision_add_dynamic_floors(building_b_00_room_126_pre_writing_floors_c);
            collision_add_dynamic_walls(building_b_00_room_126_pre_writing_walls);
            event_flags_0[53] |= 1;
        } else {
            shadow_background_hide_begin(0xef);
            shadow_background_hide_part(0xef, 9);
            event_flags_0[53] &= ~1u;
        }
        break;
    }
}
