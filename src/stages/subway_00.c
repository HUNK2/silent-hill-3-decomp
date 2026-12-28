/* Stage file subway_00. */

#include "vector.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-store-v1.h"
#include "stages/subway_00.h"
#include "game/combat/battle_interface.h"
#include "game/effect/screen_fade.h"
#include "game/event/event_common.h"
#include "game/file/file_server_requests.h"
#include "game/graphics/picture_2d.h"
#include "game/input/pad_manager.h"
#include "game/inventory/inventory.h"
#include "game/item/item_popup.h"
#include "game/lighting/shadow_volume.h"
#include "game/main/frame_time.h"
#include "game/main/game_timer.h"
#include "game/main/mode_stack.h"
#include "game/map/room_lookup.h"
#include "game/player/player_access.h"
#include "game/save/game_data.h"
#include "game/sound/sd_sound_control.h"

typedef struct { __int128 data[2]; } Config;
typedef struct { short area,id; int x,z; short y,angle,a,b,c,d; } Spawn;
typedef struct {
    int reserved;
    short area,id;
    int padding[2];
    float x,y,z,w,pitch,yaw,roll;
    int reserved2,a,d,reserved3[2];
} Placement;

typedef Vector MatrixView[4];
typedef struct {
    unsigned char pad00[0x20];
    Vector position, rotation;
} Actor;

extern int character_delete(int, unsigned short);
extern void *character_find(short, short);
extern void *character_spawn(Placement *);
extern int character_can_spawn_entry(Spawn *);
extern void event_get_locator_matrices(const MatrixView **, void *, int);
extern int event_get_character_facing(int, int, const MatrixView *, const Vector *);
extern float player_move_to_point(void *);
extern float math_wrap_angle(float);
extern void memory_clear(void *,int);
extern void collision_add_dynamic_walls(const char *);
extern void character_set_visible(Actor *, int);
extern unsigned event_flags_2528;
extern Spawn subway_00_character_spawn_table[];
extern const char subway_00_room_49_dynamic_walls[];
extern char subway_00_refuse_exit_position[];
extern char subway_00_subway_map_page_sounds[];
extern Config subway_00_nutcracker_picture_list;
extern int subway_00_room_50_enemy_ids[];
extern int subway_00_wave_enemy_ids[];
extern int subway_00_event_step;
extern int subway_00_picture_message_was_shown;
extern const Vector subway_00_character_initial_rotation;
extern int subway_00_room_is_started;
extern float subway_00_picture_turn_seconds;
extern int subway_00_picture_page_index;
extern int subway_00_picture_page_count;
extern unsigned event_flags_224;

int subway_00_refuse_exit(void)
{
    int result=0;
    mode_stack_push();
    switch(mode_stack_get()) {
    case 0:
        if(player_request_event_action(2)) mode_stack_advance();
        break;
    case 1:
        if(!event_show_message(0x19)) break;
        mode_stack_advance();
    case 2:
        player_move_to_point(subway_00_refuse_exit_position);
        if(player_try_finish_move_to_point()){
            player_clear_event_action();
            result=1;
        }
        break;
    }
    mode_stack_pop();
    return result;
}

int subway_00_view_newspaper(void)
{
    switch(subway_00_event_step){
    case 0:
        player_request_event_action(0x2);
        ++subway_00_event_step;
    case 1:
        if(!event_show_picture_with_message(0x50,0x1a)) return 0;
        player_request_event_action(0);
        break;
    }
    subway_00_event_step=0;
    return 1;
}

int subway_00_take_subway_map(void)
{
    switch(subway_00_event_step){
    case 0:
        player_request_event_action(2);
        event_start_page_sounds(subway_00_subway_map_page_sounds);
        screen_fade_start(3,0.8f);
        subway_00_event_step=1;
    case 1:
        if(!screen_fade_get_state(2)) return 0;
        subway_00_event_step=2;
        screen_fade_start(5,0.8f);
    case 2:
        if(!event_show_picture_with_message(0xbd,0x1b)) return 0;
        subway_00_event_step=3;
        screen_fade_start(5,0.8f);
    case 3:
        player_request_event_action(0);
        break;
    }
    subway_00_event_step=0;
    return 1;
}

int subway_00_view_chained_door(void)
{
    switch(subway_00_event_step){
    case 0:
        player_request_event_action(0x2);
        ++subway_00_event_step;
    case 1:
        if(!event_show_picture_with_message(0x4e,0x1c)) return 0;
        player_request_event_action(0);
        break;
    }
    subway_00_event_step=0;
    return 1;
}

int subway_00_use_nutcracker(void)
{
    Config local=subway_00_nutcracker_picture_list;
    switch(subway_00_event_step) {
    case 0:
        player_request_event_action(2);
        ++subway_00_event_step;
    case 1:
        if (!subway_00_show_picture_pages((int *)&local,0x31)) return 0;
        player_request_event_action(0);
        break;
    }
    subway_00_event_step=0;
    return 1;
}

/* SH3_RODATA 0x01f6f580 */
int subway_00_show_picture_pages(int *list, int message)
{
    int done;
    mode_stack_push();
    done = 0;
    switch (mode_stack_get()) {
    case 0:
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        event_reset_background_dim();
        mode_stack_set(1);
        subway_00_picture_page_count = 0;
        subway_00_picture_page_index = 0;
        subway_00_picture_message_was_shown = 0;
    case 1:
        while (*list) {
            if (subway_00_picture_page_count == 5) break;
            picture_load_to_buffer(*list, subway_00_picture_page_count);
            list++;
            subway_00_picture_page_count++;
        }
        mode_stack_set(2);
    case 2:
        if (file_server_is_request_done(0, 1) && screen_fade_get_state(2)) mode_stack_set(3);
        break;
    case 3:
        if (screen_fade_get_state(4)) {
            mode_stack_set(4);
            game_timer_start();
        } else if (!screen_fade_get_state(3)) {
            screen_fade_start(5, 0.8f);
            event_start_screen_mode();
            break;
        }
        event_draw_picture(subway_00_picture_page_index, 0, 1.0f);
        break;
    case 4:
        event_draw_picture(subway_00_picture_page_index, 0, 1.0f);
        event_dim_background(0);
        if (pad_is_action_on_in_mode(0, 0, 1, 0x80000) || game_timer_has_passed(0.5f)) {
            if (message != -1 && !subway_00_picture_message_was_shown) mode_stack_set(6);
            else if (subway_00_picture_page_index < subway_00_picture_page_count - 1) {
                subway_00_picture_turn_seconds = 0.0f;
                mode_stack_set(5);
                sound_se_play(0x30d5, 1.0f, 0.0f);
            } else {
                mode_stack_set(7);
                sound_se_play(0x30d4, 1.0f, 0.0f);
            }
        }
        break;
    case 5:
        subway_00_picture_turn_seconds += frame_get_seconds();
        if (subway_00_picture_turn_seconds > 1.0f) {
            subway_00_picture_turn_seconds = 1.0f;
            mode_stack_set(4);
            game_timer_start();
            subway_00_picture_page_index++;
            event_draw_picture(subway_00_picture_page_index, 0, 1.0f);
        } else {
            event_draw_picture(subway_00_picture_page_index + 1, 2, subway_00_picture_turn_seconds);
            event_draw_picture(subway_00_picture_page_index, 0, 1.0f);
        }
        break;
    case 6:
        event_draw_picture(subway_00_picture_page_index, 0, 1.0f);
        event_dim_background(1);
        if (event_show_message(message)) {
            game_timer_start();
            mode_stack_set(4);
            event_reset_message();
            subway_00_picture_message_was_shown = 1;
        }
        break;
    case 7:
        event_draw_picture(subway_00_picture_page_index, 0, 1.0f);
        event_dim_background(1);
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        if (screen_fade_get_state(2)) mode_stack_set(11);
        break;
    case 11:
        sound_se_play(0x4a47, 1.0f, 0.0f);
        event_end_screen_mode();
        screen_fade_start(5, 1.6f);
        done = 1;
        break;
    }
    mode_stack_pop();
    return done;
}

int subway_00_take_shotgun(void)
{
    switch(subway_00_event_step){
    case 0:
        player_request_event_action(2);
        subway_00_event_step=1;
        item_popup_load(0xb);
    case 1:
        if(!event_show_message(0x2b)) return 0;
        event_reset_message();
        subway_00_event_step=2;
        event_flags_224|=0x100;
        inventory_add_item(0xb);
        sound_se_play(0x2b21, 1.0f, 0.0f);
        item_popup_show(0xb,0.2f);
    case 2:
        if(!event_show_message(0x2f)) return 0;
        event_reset_message();
        item_popup_hide(0.2f);
        player_request_event_action(0);
        break;
    }
    subway_00_event_step=0;
    return 1;
}

void subway_00_remove_extra_one(void)
{
    int count = 0;
    int *entry;
    for (entry = subway_00_room_50_enemy_ids; *entry; ++entry) {
        void *actor = character_find(0x200, *entry);
        if (actor) {
            int level;
            if (!battle_is_character_dead(actor)) ++count;
            if (*entry == 100 || *entry == 101 || *entry == 102) continue;
            if (!((event_flags_224 >> 7) & 1)) {
                character_delete(0x200, *entry);
                continue;
            }
            level = game_data_get_action_level();
            switch (level) {
            case 1:
                break;
            case 2:
                if (count > 3) character_delete(0x200, *entry);
                break;
            default:
                if (level >= 3 && count > 4)
                    character_delete(0x200, *entry);
                break;
            }
        }
    }
}

/* Placement and spawn layouts inferred from the strides and member accesses. */
void subway_00_spawn_one_wave(void)
{
    int *id;
    event_flags_224 |= 512;
    if ((event_flags_2528 >> 20) & 1) return;
    for(id=subway_00_wave_enemy_ids;*id;++id) {
        if(!character_find(516,(short)*id)) {
            int kind;
            Spawn *s=subway_00_character_spawn_table;
            while(s && (kind=s->area)) {
                if(kind==516 && s->id==*id) break;
                ++s;
            }
            if(s && character_can_spawn_entry(s)) {
                Placement p;
                memory_clear(&p,0x40);
                p.area=s->area;
                p.id=s->id;
                p.x=(float)s->x;
                p.y=(float)s->y;
                p.z=(float)s->z;
                p.yaw=(6.2831855f*(float)s->angle)/4096.0f;
                p.a=s->a;
                p.d=s->d;
                character_spawn(&p);
            }
        }
    }
}

void subway_00_enter_room(void)
{
    subway_00_room_is_started = 0;
    map_get_room();
}

/* SH3_RODATA 0x01f6f5b0 */
void subway_00_start_room(void)
{
    short scene;
    subway_00_event_step=0;
    subway_00_room_is_started=1;
    scene=(short)map_get_room();
    map_room_get_cell(scene);
    switch(scene) {
        case 0x2e: case 0x2f: case 0x30: case 0x31: case 0x33: case 0x34: break;
        case 0x32: subway_00_remove_extra_one(); break;
    }
}

/* SH3_RODATA 0x01f6f5d0 */
void subway_00_update_room(void)
{
    extern Actor *character_find(int, int);
    const MatrixView *sources[4] __attribute__((aligned(16)));
    unsigned char scratch[16] __attribute__((aligned(16)));
    MatrixView local;
    Vector orientation;
    int area, registry;
    Actor *actor;
    float *angle;
    if (subway_00_room_is_started == 0)
        subway_00_start_room();
    area = (short)map_get_room();
    registry = map_room_get_cell(area);
    switch (area) {
    case 0x2e:
    case 0x2f:
        break;
    case 0x30:
        if (!((event_flags_224 >> 6) & 1)) {
            event_set_map_part_flag(1);
            return;
        }
        break;
    case 0x31:
        if ((event_flags_224 >> 10) & 1) {
            event_set_map_part_flag(2);
            shadow_background_hide_begin((short)registry);
            shadow_background_hide_part((short)registry, 0x69);
        } else {
            event_set_map_part_flag(1);
            collision_add_dynamic_walls(subway_00_room_49_dynamic_walls);
            shadow_background_hide_begin((short)registry);
            shadow_background_hide_part((short)registry, 0x6a);
        }
        break;
    case 0x32:
        break;
    case 0x33:
        if (!((event_flags_224 >> 8) & 1))
            event_set_map_part_flag(7);
        if (((event_flags_224 >> 8) & 1) && !((event_flags_224 >> 9) & 1))
            subway_00_spawn_one_wave();
        orientation = subway_00_character_initial_rotation;
        actor = character_find(0x1034, 0x5e);
        if (actor) {
            event_get_locator_matrices(sources, scratch, 3);
            sh3_store_matrix4(sources[0], &local);
            sh3_copy_quad(&actor->position, &local[3]);
            event_get_character_facing(0x209, 0, sources[0], &orientation);
            angle = &orientation.f.y;
            *angle = math_wrap_angle(*angle + 3.1415927f);
            sh3_copy_quad(&actor->rotation, &orientation);
            character_set_visible(actor, 1);
        }
        break;
    case 0x34:
        if (!((event_flags_224 >> 7) & 1))
            event_set_map_part_flag(10);
        break;
    }
}
