/* Stage file construct_00. */

#include "stages/construct_00.h"
#include "game/collision/collision_body.h"
#include "game/combat/battle_attack_queue.h"
#include "game/effect/construct_00_particles.h"
#include "game/effect/screen_fade.h"
#include "game/event/event_common.h"
#include "game/file/file_server_requests.h"
#include "game/input/pad_manager.h"
#include "game/inventory/inventory.h"
#include "game/item/item_popup.h"
#include "game/lighting/shadow_volume.h"
#include "game/main/frame_time.h"
#include "game/map/room_lookup.h"
#include "game/player/player_access.h"
#include "game/save/save_data.h"
#include "game/sound/sd_sound_control.h"

#define CHECK(n) ((event_flags_0[(n) >> 5] >> ((n) & 31)) & 1)
#define SET(n) (event_flags_0[(n) >> 5] |= 1u << ((n) & 31))
#define CLEAR(n) (event_flags_0[(n) >> 5] &= ~(1u << ((n) & 31)))
typedef struct { unsigned words[163]; float construct_wall_strength; } Scene;

extern int event_play_cutscene(void *, void *);
extern void player_get_position(float *);
extern void player_get_rotation(float *);
extern void player_set_position_and_yaw(float *, float);
extern unsigned event_flags_288;
extern unsigned event_flags_320;
extern unsigned event_flags_864;
extern unsigned event_flags_1600;
extern unsigned event_flags_1632;
extern float construct_00_wall_strength;
extern char construct_00_mattress_floors[];
extern char construct_00_broken_wall_floors[];
extern char construct_00_mattress_hole_walls[];
extern char construct_00_mattress_hole_guard_walls[];
extern char construct_00_intact_wall_walls[];
extern char construct_00_broken_wall_walls[];
extern char construct_00_fall_guard_walls[];
extern char construct_00_scene_vibration[];
extern char construct_00_scene_cutscene_record[];
extern char construct_00_scene_cutscene_fades[];
extern int construct_00_third_floor_door_step;
extern int construct_00_fourth_floor_door_step;
extern float construct_00_break_wall_elapsed_seconds;
extern int construct_00_break_wall_step;
extern int construct_00_silencer_pickup_step;
extern float construct_00_mattress_drop_elapsed_seconds;
extern int construct_00_mattress_drop_step;
extern float construct_00_scene_delay_seconds;
extern int construct_00_scene_step;

static inline void sendSound_f6d7e0(int id, float volume, float pan)
{
    sound_se_play(id, volume, pan);
}
static inline void playSound_f6d7e0(int id)
{
    sendSound_f6d7e0(id, 1.0f, 0.0f);
}
int construct_00_examine_third_floor_door(void)
{
    if(!((event_flags_320>>0)&1)) {
        construct_00_third_floor_door_step=0;
        event_reset_message();
        event_flags_320 |= 1;
        player_request_event_action(2);
    }
    switch(construct_00_third_floor_door_step) {
    case 0: {
        if(!event_show_message(0x19)) return 0;
        ++construct_00_third_floor_door_step;
        event_reset_message();
        playSound_f6d7e0(0x4a52);
        break;
    }
    }
    if(!event_show_message(3)) return 0;
    event_flags_320 &= ~1u;
    player_request_event_action(0);
    return 1;
}

int construct_00_take_silencer(void)
{
    int result = 0;
    if (!((event_flags_288 >> 27) & 1)) {
        item_popup_load(24);
        construct_00_silencer_pickup_step = 0;
        event_flags_288 |= 1u << 27;
    }
    switch (construct_00_silencer_pickup_step) {
    case 0:
        player_request_event_action(5);
        construct_00_silencer_pickup_step = 1;
    case 1:
        if (!player_is_event_action_done())
            return 0;
        item_popup_show(24, 0.2f);
        sound_se_play(0x2b21, 1.0f, 0.0f);
        event_flags_288 |= 1u << 28;
        construct_00_silencer_pickup_step = 2;
    case 2:
        if (!event_show_message(0x34))
            return 0;
        event_reset_message();
        item_popup_hide(0.2f);
        construct_00_silencer_pickup_step = 3;
        break;
    case 3:
        player_request_event_action(6);
        construct_00_silencer_pickup_step = 4;
    case 4:
        if (!player_is_event_action_done())
            return 0;
        construct_00_silencer_pickup_step = 5;
    default:
        event_flags_288 &= ~(1u << 27);
        player_request_event_action(0);
        result = 1;
        break;
    }
    return result;
}

static inline void sendSound(int id, float volume, float pan)
{
    sound_se_play(id, volume, pan);
}
static inline void playSound(int id)
{
    sendSound(id, 1.0f, 0.0f);
}
int construct_00_play_scene(void)
{
    int result;
    switch (construct_00_scene_step) {
    case 0:
        player_request_event_action(2);
        playSound(0x32ca);
        pad_vibration_play(0, 1.0f, construct_00_scene_vibration);
        construct_00_scene_delay_seconds = 0.0f;
        event_flags_864 |= 1u << 29;
        ++construct_00_scene_step;
    case 1:
        construct_00_scene_delay_seconds += frame_get_seconds();
        if (construct_00_scene_delay_seconds < 0.5f)
            return 0;
        ++construct_00_scene_step;
        break;
    }
    result = event_play_cutscene(construct_00_scene_cutscene_record, construct_00_scene_cutscene_fades);
    if (result == 1) {
        screen_fade_start(5, 0.5f);
        event_flags_864 &= ~(1u << 29);
        player_request_event_action(0);
    }
    return result;
}

int construct_00_examine_fourth_floor_door(void)
{
    if(!((event_flags_320>>1)&1)) {
        construct_00_fourth_floor_door_step=0;
        event_reset_message();
        event_flags_320 |= 2;
        player_request_event_action(2);
    }
    switch(construct_00_fourth_floor_door_step) {
    case 0: {

        if(!event_show_message(0x1a)) return 0;
        ++construct_00_fourth_floor_door_step;
        event_reset_message();
        sound_se_play(0x4a52,1.0f,0.0f);
        break;
    }
    }
    if(!event_show_message(3)) return 0;
    event_flags_320 &= ~2u;
    player_request_event_action(0);
    return 1;
}

int construct_00_drop_mattress(void)
{
    if (!((event_flags_288 >> 24) & 1)) {
        construct_00_mattress_drop_step = 0;
        construct_00_mattress_drop_elapsed_seconds = 0.0f;
        event_flags_288 |= 1u << 24;
        player_request_event_action(2);
    }
    switch (construct_00_mattress_drop_step) {
    case 0:
        if (!event_show_message(0x1b))
            return 0;
        if (event_get_message_choice())
            goto finish;
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        event_start_screen_mode();
        construct_00_mattress_drop_step = 1;
    case 1:
        if (!screen_fade_get_state(2))
            return 0;
        sound_se_play(13000, 1.0f, 0.0f);
        construct_00_mattress_drop_step = 2;
        break;
    }
    construct_00_mattress_drop_elapsed_seconds += frame_get_seconds();
    if (construct_00_mattress_drop_elapsed_seconds < 5.3f)
        return 0;
    screen_fade_start(5, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
    event_end_screen_mode();
    event_flags_288 |= 1u << 25;
finish:
    player_request_event_action(0);
    event_flags_288 &= ~(1u << 24);
    return 1;
}

int construct_00_break_wall(void)
{
    extern unsigned event_flags_0[];
    float pos[4], rotation[4];
    if (!CHECK(318)) {
        construct_00_break_wall_step = 0;
        construct_00_break_wall_elapsed_seconds = 0.0f;
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        SET(318);
        player_request_event_action(2);
    }
    switch (construct_00_break_wall_step) {
    case 0:
        if (!screen_fade_get_state(2)) return 0;
        player_get_position(pos);
        player_get_rotation(rotation);
        if (pos[0] < 19960.0f && pos[2] > 21140.0f && pos[2] < 22400.0f)
            pos[0] = 19960.0f;
        player_set_position_and_yaw(pos, rotation[1]);
        sound_se_play(0x32c9, 1.0f, 0.0f);
        construct_00_break_wall_step++;
    }
    construct_00_break_wall_elapsed_seconds += frame_get_seconds();
    if (construct_00_break_wall_elapsed_seconds < 1.0f) return 0;
    screen_fade_start(5, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
    effect_construct_00_particles_add();
    player_request_event_action(0);
    CLEAR(318);
    return 1;
}

void construct_00_damage_wall(void)
{
    extern Scene event_flags_0;
    Scene *scene = &event_flags_0;
    float step = battle_take_dealt_damage();
    switch (inventory_get_weapon()) {
    case 3:
        step *= 4.0f;
        break;
    case 12:
    case 13:
    case 10:
        step /= 4.0f;
        break;
    case 11:
        step *= 1.5f;
        break;
    case 9:
    case 6:
        step = 0.0f;
        break;
    }
    scene->construct_wall_strength -= step;
    if (scene->construct_wall_strength <= 0.0f)
        event_flags_0.words[9] |= 1u << 29;
}

void construct_00_enter_room(void)
{
    if (!((event_flags_320 >> 2) & 1)) {
        construct_00_wall_strength = 300.0f;
        event_flags_320 |= 4;
        save_data_store_game(0);
        inventory_flag_supply_levels(3);
    }
    switch (map_get_room()) {
    case 0x66:
        construct_00_scene_step = 0;
        break;
    case 0x63:
        event_flags_1600 |= 1u << 31;
        event_flags_1632 |= 1;
        if ((event_flags_864 >> 28) & 1) {
            player_request_event_action(0);
            event_flags_864 &= ~(1u << 28);
        }
        break;
    case 0x65:
        event_flags_1600 |= 1u << 26;
        event_flags_1600 |= 1u << 27;
        break;
    case 0x69:
        break;
    }
}

void construct_00_update_room(void)
{
    extern unsigned event_flags_0[];
    switch (map_get_room()) {
    case 105:
        if (!CHECK(319)) {
            SET(1620);
            CLEAR(1623);
            event_set_map_part_flag(2);
            collision_add_dynamic_walls(construct_00_intact_wall_walls);
            shadow_background_hide_begin(17);
            shadow_background_hide_part(17, 21);
        } else {
            CLEAR(1620);
            event_set_map_part_flag(3);
            collision_add_dynamic_floors(construct_00_broken_wall_floors);
            collision_add_dynamic_walls(construct_00_broken_wall_walls);
            if (!CHECK(316)) {
                event_set_map_part_flag(16);
                SET(1623);
            } else CLEAR(1623);
        }
        if (!CHECK(317)) construct_00_damage_wall();
        if (!CHECK(313)) {
            event_set_map_part_flag(1);
            collision_add_dynamic_walls(construct_00_mattress_hole_walls);
            SET(1622);
            CLEAR(1621);
            if (player_is_fall_prevented()) collision_add_dynamic_walls(construct_00_mattress_hole_guard_walls);
        } else {
            collision_add_dynamic_floors(construct_00_mattress_floors);
            if (player_is_combat_action_active()) collision_add_dynamic_walls(construct_00_mattress_hole_guard_walls);
            shadow_background_hide_begin(17);
            shadow_background_hide_part(17, 20);
            SET(1621);
            CLEAR(1622);
        }
        break;
    case 103:
        if (player_is_fall_prevented()) collision_add_dynamic_walls(construct_00_fall_guard_walls);
        break;
    }
}
