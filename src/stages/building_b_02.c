/* Stage file building_b_02. */

#include "stages/building_b_02.h"
#include "game/collision/collision_body.h"
#include "game/combat/battle_interface.h"
#include "game/cutscene/cutscene_play.h"
#include "game/effect/screen_fade.h"
#include "game/event/event_common.h"
#include "game/input/pad_manager.h"
#include "game/main/frame_time.h"
#include "game/main/global_flags.h"
#include "game/map/room_lookup.h"
#include "game/memory/memory_segments.h"
#include "game/player/player_access.h"
#include "game/save/game_data.h"

/* Each table entry tests up to two IDs against the recorded sequence. */
typedef struct { int first, second, required[2], field16; } Entry;
typedef struct { char pad[0x290]; int building_b_tale_order[3]; } Game;
typedef struct { float time; void *data; } Cue;
typedef struct { short type,id; int x,z; short y,angle,value,pad[2],state; } Entry_f6dc70;
typedef struct { int reserved; short type,id; char pad[8]; float x,y,z; char work[8]; float angle; char extra[8]; int value,state, unused[2]; } Spawn;

extern int character_delete(int, unsigned short);
extern void *character_find(short, short);
extern int sound_se_play(int, float, float);
extern void *character_spawn(Spawn *);
extern int character_can_spawn_entry(Entry_f6dc70 *);
extern int event_play_cutscene(void *, void *);
extern void memory_clear(void *, int);
extern unsigned event_flags_32;
extern unsigned event_flags_352;
extern unsigned event_flags_384;
extern unsigned event_flags_1440;
extern unsigned event_flags_1696;
extern unsigned event_flags_2528;
extern unsigned event_flags_2944;
extern int building_b_02_pick_tale_middle_text(int *event);
extern Entry_f6dc70 building_b_02_character_spawn_table[];
extern char building_b_02_room_136_fall_guard_walls[];
extern Entry building_b_02_tale_middle_text_table[];
extern Cue building_b_02_vending_machine_vibration_cues[];
extern char building_b_02_vending_machine_cutscene_record[];
extern char building_b_02_vending_machine_cutscene_fades[];
extern int building_b_02_cull_enemy_ids[];
extern int building_b_02_spawn_enemy_ids[];
extern int building_b_02_elevator_step;
extern float building_b_02_elevator_elapsed_seconds;
extern int building_b_02_room_is_set_up;
extern Cue *building_b_02_vending_machine_vibration_cue;
extern float building_b_02_vending_machine_elapsed_seconds;
extern int building_b_02_vending_machine_step;

int building_b_02_pick_tale_middle_text(int *event)
{
    extern Game event_flags_0;
    Game *game = &event_flags_0;
    int i, mismatch;
    Entry *entry;
    memory_clear(event, 12);
    for (entry = building_b_02_tale_middle_text_table; entry->required[0]; ++entry) {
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
    if (!((event_flags_384 >> 25) & 1)) {
        for (i = 0; i < 3; ++i) {
            if (game->building_b_tale_order[i] == 2)
                break;
            if (!game->building_b_tale_order[i]) {
                game->building_b_tale_order[i] = 2;
                break;
            }
        }
        event[0] = 0;
    } else {
        event[0] = 1;
    }
    return player_request_event_action(2);
}

int building_b_02_read_tale_middle(void)
{
    int *event = memory_segment_get_address(9);
    if (!((event_flags_352 >> 29) & 1)) {
        building_b_02_pick_tale_middle_text(event);
        event_flags_352 |= 1u << 29;
    }
    switch (event[0]) {
    case 0:
        if (!event_show_message(event[1]))
            return 0;
        event[0] = 1;
        event_reset_message();
    case 1:
        if (!event_show_picture_with_message(10, 0x21))
            return 0;
        if (!((event_flags_1440 >> 8) & 1))
            event_flags_1440 |= 0x100;
        if (((event_flags_384 >> 25) & 1) || event[2] == -1) {
            event[0] = 3;
            break;
        }
        if (event[2] == 0x24 &&
            (((event_flags_384 >> 24) & 1) || ((event_flags_384 >> 26) & 1))) {
            event[0] = 3;
        } else {
            event_reset_message();
            event[0] = 2;
        }
        break;
    case 2:
        if (!event_show_message(event[2]))
            return 0;
        event[0] = 3;
    default:
        event_flags_352 &= ~(1u << 29);
        event_flags_384 |= 1u << 25;
        player_request_event_action(0);
        return 1;
    }
    return 0;
}

int building_b_02_use_vending_machine(void)
{
    int result;
    switch (building_b_02_vending_machine_step) {
    case 0:
        screen_fade_start(3, 0.5f);
        global_flag_set(7);
        ++building_b_02_vending_machine_step;
    case 1:
        if (!screen_fade_get_state(2))
            return 0;
        sound_se_play(0x3520, 1.0f, 0.0f);
        building_b_02_vending_machine_elapsed_seconds = 0.0f;
        ++building_b_02_vending_machine_step;
    case 2:
        building_b_02_vending_machine_elapsed_seconds += frame_get_seconds();
        if (building_b_02_vending_machine_elapsed_seconds < 1.0f)
            return 0;
        building_b_02_vending_machine_vibration_cue = building_b_02_vending_machine_vibration_cues;
        ++building_b_02_vending_machine_step;
        break;
    }
    result = event_play_cutscene(building_b_02_vending_machine_cutscene_record, building_b_02_vending_machine_cutscene_fades);
    if (result == 1) {
        screen_fade_start(5, 0.5f);
        pad_vibration_stop(0);
    } else {
        float now = cutscene_get_frame();
        while (building_b_02_vending_machine_vibration_cue->time > 0.0f) {
            if (building_b_02_vending_machine_vibration_cue->time > now)
                break;
            pad_vibration_play(0, 1.0f, building_b_02_vending_machine_vibration_cue->data);
            ++building_b_02_vending_machine_vibration_cue;
        }
    }
    return result;
}

void building_b_02_cull_enemies(void)
{
    int count = 0;
    int *entry;
    for (entry = building_b_02_cull_enemy_ids; *entry; ++entry) {
        void *actor = character_find(0x20a, *entry);
        if (actor) {
            if (!battle_is_character_dead(actor)) ++count;
            if (*entry != 0xdb && *entry != 0xdc) {
                if (!((event_flags_384 >> 17) & 1))
                    character_delete(0x20a, *entry);
                else if (game_data_get_action_level() < 3) {
                    if (count > 1) character_delete(0x20a, *entry);
                } else if (count > 2) {
                    character_delete(0x20a, *entry);
                }
            }
        }
    }
}

/* Placement and spawn layouts inferred from the strides and member accesses. */
void building_b_02_spawn_enemies(void)
{
    int *ids, kind;
    Entry_f6dc70 *e;
    Spawn work;
    event_flags_384 |= 0x80000;
    if (((event_flags_2528 >> 20) & 1) || ((event_flags_384 >> 21) & 1)) return;
    for (ids=building_b_02_spawn_enemy_ids; *ids; ids+=1) {
        if (!character_find((short)(0x200),(short)(*ids))) {
            for (e=building_b_02_character_spawn_table; e && (kind=e->type); ++e) {
                if (kind == 0x200 && e->id == *ids) break;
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

int building_b_02_use_elevator(void)
{
    extern unsigned event_flags_0[];
    extern int sound_se_play(int, float, float);
    int result=0;
    unsigned flags, other;
    if ((event_flags_0[12] >> 0x16 & 1) == 0) {
        building_b_02_elevator_step = 0;
        event_flags_0[12] = event_flags_0[12] | 0x400000;
        building_b_02_elevator_elapsed_seconds = 0.0f;
        screen_fade_start(3,1.5f);
        event_start_screen_mode();
        sound_se_play(0x4a59, 1.0f, 0.0f);
    }
    building_b_02_elevator_elapsed_seconds += frame_get_seconds();
    switch(building_b_02_elevator_step) {
    case 0:
        if (building_b_02_elevator_elapsed_seconds < 0.5f) return 0;
        sound_se_play(0x4a58, 1.0f, 0.0f);
        ++building_b_02_elevator_step;
    case 1:
        if (building_b_02_elevator_elapsed_seconds < 1.5f) return 0;
        event_end_screen_mode();
        ++building_b_02_elevator_step;
        break;
    default:
        result=1;
        event_flags_0[12] &= 0xffbfffff;
        event_flags_0[53] |= 0x40000;
        other=event_flags_0[91] | 0x8000000;
        flags=event_flags_0[12];
        event_flags_0[91]=other;
        event_flags_0[12]=flags | 0x100;
        break;
    }
    return result;
}

void building_b_02_enter_room(void)
{
    building_b_02_room_is_set_up=0;
    switch(map_get_room()){
    case 0x89: event_flags_1696|=0x200000; break;
    case 0x8d: building_b_02_vending_machine_step=0; break;
    case 0x8c: event_flags_2944|=0x400; break;
    }
}

void building_b_02_setup_room_actors(void) { building_b_02_room_is_set_up=1; switch(map_get_room()) { case 0x8b: building_b_02_cull_enemies(); break; } }

void building_b_02_update_room(void)
{
    if (!building_b_02_room_is_set_up)
        building_b_02_setup_room_actors();
    switch (map_get_room()) {
    case 0x88:
        if (player_is_fall_prevented())
            collision_add_dynamic_walls(building_b_02_room_136_fall_guard_walls);
        break;
    case 0x8d:
        if (!((event_flags_384 >> 15) & 1)) {
            event_set_map_part_flag(1);
            event_flags_1696 |= 1u << 25;
        } else {
            event_flags_1696 &= ~(1u << 25);
        }
        if (!((event_flags_32 >> 20) & 1)) {
            event_flags_1696 |= 1u << 26;
            event_flags_1696 |= 1u << 27;
        } else {
            event_flags_1696 &= ~(1u << 26);
            event_flags_1696 &= ~(1u << 27);
        }
        break;
    case 0x8b:
        if (((event_flags_384 >> 18) & 1) && !((event_flags_384 >> 19) & 1))
            building_b_02_spawn_enemies();
        break;
    }
}
