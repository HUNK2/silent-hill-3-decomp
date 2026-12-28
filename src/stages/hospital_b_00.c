/* Stage file hospital_b_00. */

#include "stages/hospital_b_00.h"
#include "game/collision/collision_body.h"
#include "game/cutscene/cutscene_play.h"
#include "game/effect/drip_splash_effect.h"
#include "game/effect/screen_fade.h"
#include "game/event/event_common.h"
#include "game/event/event_main.h"
#include "game/inventory/inventory.h"
#include "game/lighting/shadow_volume.h"
#include "game/main/frame_time.h"
#include "game/main/global_flags.h"
#include "game/map/room_lookup.h"
#include "game/menu/message_text.h"
#include "game/player/player_access.h"
#include "game/save/game_data.h"
#include "game/sound/sd_sound_control.h"

#define CHECK(n) ((event_flags_0[(n) >> 5] >> ((n) & 31)) & 1)
#define SET(n) (event_flags_0[(n) >> 5] |= 1u << ((n) & 31))
#define CLEAR(n) (event_flags_0[(n) >> 5] &= ~(1u << ((n) & 31)))
/* The input list ends at a zero ID and has no more than 32 active items. */
typedef struct { unsigned short data[7]; unsigned short kind; short id; } Entry;
typedef struct { int ladder_rung_count; float ladder_info_heading; int unused[2]; float ladder_info_x,ladder_info_height,ladder_info_z; } Position;
typedef struct { short type,id; int x,z; short y,angle,value,pad[2],state; } Entry_f6e360;
typedef struct { int reserved; short type,id; char pad[8]; float x,y,z; char work[8]; float angle; char extra[8]; int value,state, unused[2]; } Spawn;

extern int character_delete(int, unsigned short);
extern void *character_find(short, short);
extern int event_item_is_placed_here(Entry *);
extern void *character_spawn(Spawn *);
extern int character_can_spawn_entry(Entry_f6e360 *);
extern int event_play_cutscene(void *, void *);
extern void memory_clear(void *,int);
extern int battle_is_character_dead(void *);
extern unsigned event_flags_0[];
extern unsigned event_flags_32;
extern unsigned event_flags_672;
extern unsigned event_flags_704;
extern unsigned event_flags_1440;
extern unsigned int event_flags_1856;
extern unsigned int event_flags_1888;
extern unsigned event_flags_2528;
extern unsigned event_flags_3072;
extern int hospital_b_00_supply_healing_score;
extern int hospital_b_00_supply_quota_item_15;
extern int hospital_b_00_supply_quota_item_16;
extern int hospital_b_00_supply_quota_item_17;
extern int hospital_b_00_supply_quota_item_18;
extern int hospital_b_00_supply_quota_item_19;
extern int hospital_b_00_supply_quota_item_20;
extern Entry_f6e360 hospital_b_00_character_placements[];
extern char hospital_b_00_room_196_before_floors_a[];
extern char hospital_b_00_room_196_before_floors_b[];
extern char hospital_b_00_room_196_after_floors[];
extern char hospital_b_00_room_196_after_walls[];
extern char hospital_b_00_room_196_fall_guard_walls[];
extern char hospital_b_00_room_190_fall_guard_walls[];
extern Entry *hospital_b_00_event_items;
extern unsigned char hospital_b_00_altar_cutscene_record[];
extern unsigned char hospital_b_00_altar_cutscene_fades[];
extern int hospital_b_00_nurse_spawn_list[];
extern int hospital_b_00_extra_enemy_numbers[];
extern int hospital_b_00_extra_nurse_numbers[];
extern int hospital_b_00_elevator_step;
extern float hospital_b_00_elevator_elapsed_seconds;
extern int hospital_b_00_room_is_started;
extern int hospital_b_00_altar_scene_step;
extern int D_01f70620;
extern int hospital_b_00_knight_note_is_first_read;
extern int hospital_b_00_knight_note_step;
extern int hospital_b_00_placed_item_count;
extern int hospital_b_00_supply_placed_item_20_count;
extern int hospital_b_00_supply_placed_item_19_count;
extern int hospital_b_00_supply_placed_item_18_count;
extern int hospital_b_00_supply_placed_item_17_count;
extern int hospital_b_00_supply_placed_item_16_count;
extern int hospital_b_00_supply_placed_item_15_count;
extern int hospital_b_00_birthday_card_step;

int hospital_b_00_read_birthday_card(void)
{
    int result = 0;
    if (!((event_flags_672 >> 3) & 1)) {
        hospital_b_00_birthday_card_step = 1;
        event_flags_672 |= 8;
        player_request_event_action(5);
    }
    if (event_is_cancel_requested()) {
        message_reset_style();
        hospital_b_00_birthday_card_step = 5;
    }
    switch (hospital_b_00_birthday_card_step) {
    case 1:
        if (!player_is_event_action_done())
            return 0;
        hospital_b_00_birthday_card_step = 2;
        /* Fall through. */
    case 2:
        if (!event_show_message(((event_flags_672 >> 4) & 1) ? 0x22 : 0x21))
            return 0;
        if (!((event_flags_672 >> 4) & 1))
            event_flags_672 |= 16;
        hospital_b_00_birthday_card_step = 3;
        break;
    case 3:
        player_request_event_action(6);
        hospital_b_00_birthday_card_step = 4;
        /* Fall through. */
    case 4:
        if (!player_is_event_action_done())
            return 0;
        hospital_b_00_birthday_card_step = 5;
        /* Fall through. */
    default:
        event_flags_672 &= ~8u;
        player_request_event_action(0);
        result = 1;
        break;
    }
    return result;
}

void hospital_b_00_set_supply_quota(void)
{
    extern int hospital_b_00_supply_ammo_score[];
    int a, b, level;
    if (!CHECK(677)) {
        hospital_b_00_supply_ammo_score[0] = inventory_get_item_count(15);
        hospital_b_00_supply_ammo_score[0] += inventory_get_item_count(16) * 2;
        hospital_b_00_supply_ammo_score[0] += inventory_get_item_count(17);
        a = hospital_b_00_supply_ammo_score[0];
        hospital_b_00_supply_ammo_score[1] = inventory_get_item_count(18) * 4;
        hospital_b_00_supply_ammo_score[1] += inventory_get_item_count(19) * 8;
        hospital_b_00_supply_ammo_score[1] += inventory_get_item_count(20) * 12;
        b = hospital_b_00_supply_ammo_score[1];
        level = game_data_get_action_level();
        if (a <= b) {
            if (level >= 3) a += 30;
            if (a < 31) ++hospital_b_00_supply_ammo_score[3];
            if (a < 61) ++hospital_b_00_supply_ammo_score[3];
            if (a < 91) ++hospital_b_00_supply_ammo_score[4];
            if (a < 121) ++hospital_b_00_supply_ammo_score[2];
            hospital_b_00_supply_ammo_score[2] += 2;
        } else {
            if (level >= 3) b += 30;
            if (b < 31) ++hospital_b_00_supply_ammo_score[7];
            if (b < 61) ++hospital_b_00_supply_ammo_score[6];
            if (b < 91) ++hospital_b_00_supply_ammo_score[5];
            if (b < 121) ++hospital_b_00_supply_ammo_score[6];
            hospital_b_00_supply_ammo_score[5] += 2;
        }
        SET(677);
    }
}

/* SH3_RODATA 0x01f70580 */
int hospital_b_00_accept_supply(const unsigned short *id)
{
    int accepted = 0;
    switch (*id) {
    case 0xf:
        if (hospital_b_00_supply_quota_item_15 > hospital_b_00_supply_placed_item_15_count) {
            ++hospital_b_00_supply_placed_item_15_count;
            accepted = 1;
        }
        break;
    case 0x10:
        if (hospital_b_00_supply_quota_item_16 > hospital_b_00_supply_placed_item_16_count) {
            ++hospital_b_00_supply_placed_item_16_count;
            accepted = 1;
        }
        break;
    case 0x11:
        if (hospital_b_00_supply_quota_item_17 > hospital_b_00_supply_placed_item_17_count) {
            ++hospital_b_00_supply_placed_item_17_count;
            accepted = 1;
        }
        break;
    case 0x12:
        if (hospital_b_00_supply_quota_item_18 > hospital_b_00_supply_placed_item_18_count) {
            ++hospital_b_00_supply_placed_item_18_count;
            accepted = 1;
        }
        break;
    case 0x13:
        if (hospital_b_00_supply_quota_item_19 > hospital_b_00_supply_placed_item_19_count) {
            ++hospital_b_00_supply_placed_item_19_count;
            accepted = 1;
        }
        break;
    case 0x14:
        if (hospital_b_00_supply_quota_item_20 > hospital_b_00_supply_placed_item_20_count) {
            ++hospital_b_00_supply_placed_item_20_count;
            accepted = 1;
        }
        break;
    }
    return accepted;
}

void hospital_b_00_place_supplies(void)
{
    extern int hospital_b_00_placed_item_flags[32];
    int i;
    hospital_b_00_set_supply_quota();
    hospital_b_00_supply_placed_item_15_count = 0;
    hospital_b_00_supply_placed_item_16_count = 0;
    hospital_b_00_supply_placed_item_17_count = 0;
    hospital_b_00_supply_placed_item_18_count = 0;
    hospital_b_00_supply_placed_item_19_count = 0;
    hospital_b_00_supply_placed_item_20_count = 0;
    hospital_b_00_placed_item_count = 0;
    for (i = 0; i < 32; ++i)
        hospital_b_00_placed_item_flags[i] = 0;
    event_item_clear_list();
    if (hospital_b_00_event_items) {
        for (i = 0; hospital_b_00_event_items[i].id; ++i) {
            if (event_item_is_placed_here(&hospital_b_00_event_items[i])) {
                if (hospital_b_00_event_items[i].kind) {
                    int keep;
                    switch (hospital_b_00_event_items[i].kind) {
                    case 1: keep = 0; break;
                    case 12: keep = hospital_b_00_accept_supply(hospital_b_00_event_items[i].data); break;
                    default: keep = 1; break;
                    }
                    if (!keep)
                        continue;
                }
                hospital_b_00_placed_item_flags[hospital_b_00_placed_item_count] = hospital_b_00_event_items[i].id;
                ++hospital_b_00_placed_item_count;
                event_item_add_to_list(i);
            }
        }
    }
}

void hospital_b_00_check_supplies_taken(void)
{
    extern int hospital_b_00_placed_item_flags[];
    int i;
    if(!((event_flags_704>>14)&1)){
        for(i=0;i<hospital_b_00_placed_item_count;++i){
            int index=hospital_b_00_placed_item_flags[i];
            if(!((event_flags_0[index>>5]>>(index&31))&1)) return;
        }
        event_flags_704|=0x4000;
    }
}

int hospital_b_00_read_knight_note(void)
{
    int done = 0;
    if (!CHECK(674)) {
        event_reset_message();
        SET(674);
        player_request_event_action(5);
        hospital_b_00_knight_note_is_first_read = 0;
        hospital_b_00_knight_note_step = 1;
    }
    if (event_is_cancel_requested()) {
        if (event_is_screen_mode_on()) event_end_screen_mode();
        message_reset_style();
        hospital_b_00_knight_note_step = 6;
    }
    switch (hospital_b_00_knight_note_step) {
    case 1:
        if (!player_is_event_action_done()) return 0;
        hospital_b_00_knight_note_step = 2;
    case 2:
        if (!event_show_picture_with_message(60, 38)) return 0;
        if (!CHECK(726)) {
            SET(726);
            hospital_b_00_knight_note_is_first_read = 1;
        }
        if (!CHECK(1466)) SET(1466);
        hospital_b_00_knight_note_step = 3;
        break;
    case 3:
        player_request_event_action(6);
        hospital_b_00_knight_note_step = 4;
    case 4:
        if (!player_is_event_action_done()) return 0;
        player_request_event_action(2);
        if (hospital_b_00_knight_note_is_first_read) {
            event_reset_message();
            hospital_b_00_knight_note_step = 5;
        } else hospital_b_00_knight_note_step = 6;
        break;
    case 5:
        if (!event_show_message(39)) return 0;
        hospital_b_00_knight_note_step = 6;
    default:
        CLEAR(674);
        player_request_event_action(0);
        done = 1;
        break;
    }
    return done;
}

int hospital_b_00_read_lost_memories(void)
{
    if(!((event_flags_704>>7)&1)){
        player_request_event_action(2);
        D_01f70620=0;
        event_flags_704|=0x80;
    }
    if(!event_show_message(0x19)) return 0;
    if(!((event_flags_1440>>27)&1)) event_flags_1440|=0x8000000;
    event_flags_704 &= ~0x80u;
    player_request_event_action(0);
    return 1;
}

int hospital_b_00_play_altar_scene(void)
{
    int done;
    switch (hospital_b_00_altar_scene_step) {
    case 0:
        screen_fade_start(3, 0.5f);
        global_flag_set(7);
        ++hospital_b_00_altar_scene_step;
        /* fall through */
    case 1:
        if (!screen_fade_get_state(2)) return 0;
        ++hospital_b_00_altar_scene_step;
        break;
    }
    done = event_play_cutscene(hospital_b_00_altar_cutscene_record, hospital_b_00_altar_cutscene_fades);
    if (!done) {
        event_flags_32 |= 1u << 29;
    } else {
        event_flags_32 &= ~(1u << 29);
        if (cutscene_was_skipped()) sound_stream_play(0x2734, 3, 1, 1.0f);
        screen_fade_start(5, 0.5f);
    }
    return done;
}

int hospital_b_00_climb_ladder(void)
{
    if(player_request_event_action(8)){
        Position *p=player_get_ladder_info();
        p->ladder_rung_count=11;
        p->ladder_info_x=-99987.5f;
        p->ladder_info_height=1643.6700439453125f;
        p->ladder_info_z=-99872.046875f;
        p->ladder_info_heading=0.0f;
    }
    return 1;
}

int hospital_b_00_update_map_marks(void)
{
    if (!((event_flags_0[96] >> 25) & 1) && ((event_flags_0[96] >> 27) & 1))
        event_flags_0[97] |= 1u << 16;
    if (((event_flags_0[97] >> 16) & 1) && ((event_flags_0[96] >> 25) & 1))
        event_flags_0[97] |= 1u << 17;
    if (!((event_flags_0[96] >> 27) & 1) && ((event_flags_0[96] >> 25) & 1))
        event_flags_0[97] |= 1u << 18;
    return 1;
}

void hospital_b_00_spawn_nurses(void)
{
    extern void *character_find(short, short);
    int *ids, kind;
    Entry_f6e360 *e;
    Spawn work;
    event_flags_672 |= 0x200000;
    if ((event_flags_2528 >> 20) & 1) return;

        for (ids=hospital_b_00_nurse_spawn_list; *ids; ids+=2) {
            if (!character_find((short)(ids[0]), (short)(ids[1]))) {
                for (e=hospital_b_00_character_placements; e && (kind=e->type); ++e) {
                    if (kind == ids[0] && e->id == ids[1]) break;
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

void hospital_b_00_remove_extra_enemy(void)
{
    int count = 0;
    int *entry;
    for (entry = hospital_b_00_extra_enemy_numbers; *entry; ++entry) {
        void *actor = character_find(0x20a, *entry);
        if (actor) {
            if (!battle_is_character_dead(actor)) ++count;
            if (*entry != 0x140 && ((event_flags_672 >> 11) & 1) &&
                game_data_get_action_level() < 3 && count > 1)
                character_delete(0x20a, *entry);
        }
    }
}

void hospital_b_00_remove_extra_nurses(void)
{
    extern int hospital_b_00_supply_ammo_score;
    int total;
    int *entry;
    game_data_get_action_level();
    total = hospital_b_00_supply_ammo_score + hospital_b_00_supply_healing_score;
    for (entry = hospital_b_00_extra_nurse_numbers; *entry; ++entry) {
        void *actor = character_find(0x203, *entry);
        if (actor && !battle_is_character_dead(actor)) {
            switch (*entry) {
            case 0x13d:
                if (total < 120) character_delete(0x203, *entry);
                break;
            case 0x13e:
                if (total < 190) character_delete(0x203, *entry);
                break;
            case 0x13f:
                if (total < 260) character_delete(0x203, *entry);
                break;
            }
        }
    }
}

static inline void sendSound(int id, float volume, float pan)
{
    sound_se_play(id, volume, pan);
}

static inline void playCue(int id)
{
    sendSound(id, 1.0f, 0.0f);
}

static inline void beginTransition(void)
{
    screen_fade_start(3, 1.5f);
    event_start_screen_mode();
}

static inline void startEvent(void)
{
    event_flags_704 |= 0x10;
    hospital_b_00_elevator_step = 0;
    hospital_b_00_elevator_elapsed_seconds = 0.0f;
    beginTransition();
    playCue(0x4a59);
}

int hospital_b_00_call_elevator(void)
{
    int result=0;
    if ((event_flags_704 >> 4 & 1) == 0) {
        startEvent();
    }
    hospital_b_00_elevator_elapsed_seconds += frame_get_seconds();
    switch(hospital_b_00_elevator_step) {
    case 0:
        if (hospital_b_00_elevator_elapsed_seconds < 0.5f) return 0;
        sound_se_play(0x4a58, 1.0f, 0.0f);
        ++hospital_b_00_elevator_step;
    case 1:
        if (hospital_b_00_elevator_elapsed_seconds < 1.5f) return 0;
        event_end_screen_mode();
        ++hospital_b_00_elevator_step;
        break;
    default:
        result=1;
        event_flags_704 &= 0xffffffef;
        event_flags_1856 |= 0x4000000;
        event_flags_672 |= 0x20000000;
        event_flags_3072 |= 0x1000000;
        break;
    }
    return result;
}

void hospital_b_00_enter_room(void)
{
    int result0;
    unsigned int value2;
    unsigned int value3;

    hospital_b_00_room_is_started = 0;
    result0 = map_get_room();
    switch (result0) {
    case 0xc0:
        value2 = event_flags_1856;
        event_flags_1856 = (value2 | 0x40000000);
        value3 = event_flags_1856;
        event_flags_1856 = (value3 | 0x80000000);
        break;
    case 0xc2:
        break;
    case 0xc1:
        value2 = event_flags_704;
        value3 = event_flags_1888;
        event_flags_704 = (value2 | 0x400);
        event_flags_1888 = (value3 | 2);
        break;
    case 0xc3:
        value2 = event_flags_1888;
        event_flags_1888 = (value2 | 0x20);
        hospital_b_00_place_supplies();
        break;
    case 0xc4:
        hospital_b_00_altar_scene_step = 0;
        value2 = event_flags_1888;
        event_flags_1888 = (value2 | 0x40);
        value3 = event_flags_1888;
        event_flags_1888 = (value3 | 0x80);
        break;
    }
}

void hospital_b_00_start_room(void)
{
    hospital_b_00_room_is_started=1;
    switch(map_get_room()){
    case 0xc2:
        hospital_b_00_remove_extra_enemy();
        break;
    case 0xc3:
        if((event_flags_672>>6)&1) event_flags_672&=~0x40u;
        hospital_b_00_remove_extra_nurses();
        break;
    }
}

void hospital_b_00_update_room(void)
{
    if (!hospital_b_00_room_is_started) hospital_b_00_start_room();
    switch (map_get_room()) {
    case 190:
        if (CHECK(692) && !CHECK(693)) hospital_b_00_spawn_nurses();
        if (player_is_fall_prevented()) collision_add_dynamic_walls(hospital_b_00_room_190_fall_guard_walls);
        break;
    case 194:
        if (CHECK(64)) {
            event_set_map_part_flag(5);
            SET(1892);
        } else CLEAR(1892);
        break;
    case 195:
        hospital_b_00_check_supplies_taken();
        break;
    case 196:
        if (CHECK(61)) {
            effect_drip_add_hospital_b_00();
            break;
        }
        if (player_is_in_event_action()) SET(724);
        else CLEAR(724);
        if (!CHECK(60)) {
            SET(1896);
            if (global_flag_is_set(18)) {
                collision_add_dynamic_floors(hospital_b_00_room_196_before_floors_a);
                collision_add_dynamic_floors(hospital_b_00_room_196_before_floors_b);
                collision_begin_frame();
            }
            event_set_map_part_flag(1);
            collision_add_dynamic_floors(hospital_b_00_room_196_before_floors_a);
            collision_add_dynamic_floors(hospital_b_00_room_196_before_floors_b);
            shadow_background_hide_begin(221);
            shadow_background_hide_part(221, 59);
            shadow_background_hide_part(221, 65);
            shadow_background_hide_part(221, 64);
            shadow_background_hide_part(221, 63);
            shadow_background_hide_part(221, 62);
            shadow_background_hide_part(221, 61);
            shadow_background_hide_part(221, 60);
            shadow_background_hide_part(221, 58);
            shadow_background_hide_part(221, 57);
            shadow_background_hide_part(221, 56);
            shadow_background_hide_part(221, 55);
            shadow_background_hide_part(221, 54);
            shadow_background_hide_part(221, 53);
            shadow_background_hide_part(221, 52);
            shadow_background_hide_part(221, 51);
        } else {
            if (player_is_fall_prevented()) collision_add_dynamic_walls(hospital_b_00_room_196_fall_guard_walls);
            CLEAR(1896);
            event_set_map_part_flag(2);
            collision_add_dynamic_walls(hospital_b_00_room_196_after_walls);
            collision_add_dynamic_floors(hospital_b_00_room_196_after_floors);
            shadow_background_hide_begin(221);
            shadow_background_hide_part(221, 43);
            shadow_background_hide_part(221, 44);
            shadow_background_hide_part(221, 45);
            shadow_background_hide_part(221, 46);
            shadow_background_hide_part(221, 47);
            shadow_background_hide_part(221, 48);
            shadow_background_hide_part(221, 49);
            shadow_background_hide_part(221, 42);
            shadow_background_hide_part(221, 34);
            shadow_background_hide_part(221, 35);
            shadow_background_hide_part(221, 36);
            shadow_background_hide_part(221, 37);
            shadow_background_hide_part(221, 38);
            shadow_background_hide_part(221, 39);
            shadow_background_hide_part(221, 40);
            shadow_background_hide_part(221, 41);
            effect_drip_add_hospital_b_00();
        }
        event_set_map_part_flag(3);
        event_set_map_part_flag(4);
        break;
    }
}
