/* Stage file sewer_01. */

#include "ps2-helpers/ee-distance-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-store-v1.h"
#include "stages/sewer_01.h"
#include "game/cutscene/cutscene_play.h"
#include "game/effect/screen_fade.h"
#include "game/effect/sewer_scene_water.h"
#include "game/event/event_common.h"
#include "game/file/file_server_requests.h"
#include "game/graphics/picture_2d.h"
#include "game/input/pad_manager.h"
#include "game/inventory/inventory.h"
#include "game/main/frame_time.h"
#include "game/player/player_access.h"
#include "game/save/game_data.h"

typedef struct Entry Entry;
typedef struct Actor Actor;

typedef struct { float time; void *data; } Cue;
#define CHECK(n) ((event_flags_0[(n) >> 5] >> ((n) & 31)) & 1)
#define SET(n) (event_flags_0[(n) >> 5] |= 1u << ((n) & 31))
#define CLEAR(n) (event_flags_0[(n) >> 5] &= ~(1u << ((n) & 31)))
typedef struct { int ladder_rung_count; float ladder_info_heading; int unused[2]; float ladder_info_x,ladder_info_height,ladder_info_z; } Position;
struct Entry {
    short type;
    short id;
    int x;
    int z;
    short y;
    short angle;
    short state;
    short data[2];
    short flags;
};
typedef struct { int reserved; short type,id; char pad[8]; float x,y,z; char work[8]; float angle; char extra[8]; int value,state, unused[2]; } Spawn;
/* Inferred proximity check and actor spawning. */
struct Actor {
    float fields[8];
    float position[4];
};
typedef struct {
    int work;
    short type,id;
    int other[2];
    float pos[4],rot[4];
    int state,flags,fields[2];
} Init;
typedef float Vector[4] __attribute__((aligned(16)));
typedef Vector Matrix[4];

extern Actor *character_find(int, short);
extern int sound_se_play(int, float, float);
extern void sound_queued_stream_fade_out(int);
extern void *character_spawn(void *);
extern int character_can_spawn_entry(Entry *);
extern int event_play_cutscene(void *, void *);
extern void event_get_locator_matrices(const Matrix **, void *, int);
extern int event_play_voiced_scene(int, int, void *);
extern int map_get_room(void);
extern void player_get_position(float *);
extern void memory_clear(void *,int);
extern void collision_add_dynamic_walls(const char *);
extern void character_set_visible(Actor *, int);
extern void battle_set_character_active(int, int, int);
extern unsigned event_flags_0[];
extern unsigned event_flags_864;
extern unsigned event_flags_2528;
extern char sewer_01_room_94_dynamic_walls[];
extern char sewer_01_room_89_dynamic_walls[];
extern char sewer_01_room_96_dynamic_walls[];
extern char sewer_01_pipe_reward_subtitle_times[];
extern char sewer_01_pipe_loss_subtitle_times[];
extern char sewer_01_water_monster_death_vibration[];
extern Cue sewer_01_water_monster_death_vibration_cues[];
extern char sewer_01_water_monster_death_cutscene_record[];
extern char sewer_01_water_monster_death_cutscene_fades[];
extern char sewer_01_dryer_cutscene_record[];
extern char sewer_01_dryer_cutscene_fades[];
extern int sewer_01_fly_wave_a_ids[];
extern int sewer_01_fly_wave_b_ids[];
extern int sewer_01_rod_enemy_is_placed;
extern int sewer_01_event_step;
extern float sewer_01_pipe_question_seconds;
extern int sewer_01_drop_pipe_message_id;
extern Cue *sewer_01_water_monster_death_vibration_cue;
extern int sewer_01_pipe_question_step;
extern unsigned event_flags_32;
extern unsigned event_flags_256;
extern Entry sewer_01_character_spawn_table[];

/* SH3_RODATA 0x01f70780 */
int sewer_01_answer_pipe_question(void)
{
    int done = 0;
    int result;
    switch (sewer_01_pipe_question_step) {
    case 0:
        picture_load(82);
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        event_reset_background_dim();
        sewer_01_pipe_question_step = 8;
    case 8:
        if (file_server_is_request_done(0, 1) && screen_fade_get_state(2)) sewer_01_pipe_question_step = 9;
        break;
    case 9:
        sewer_01_pipe_question_step = 10;
        event_start_screen_mode();
        break;
    case 10:
        sewer_01_pipe_question_seconds += frame_get_seconds();
        event_draw_main_picture();
        sewer_01_pipe_question_step = 11;
        event_reset_voiced_scene();
        sewer_01_pipe_question_seconds = 0.0f;
    case 11: case 13: case 15:
        result = 0;
        event_draw_main_picture();
        if (sewer_01_pipe_question_step == 11) {
            event_play_voiced_scene(8, -1, 0);
            result = 12;
        } else if (sewer_01_pipe_question_step == 13) {
            event_play_voiced_scene(9, -1, 0);
            result = 14;
        } else if (sewer_01_pipe_question_step == 15) {
            event_play_voiced_scene(10, -1, 0);
            result = 16;
        }
        if (cutscene_is_loaded()) sewer_01_pipe_question_step = result;
        break;
    case 12:
        screen_fade_start(5, 0.8f);
        result = event_play_voiced_scene(8, -1, 0);
        sewer_01_pipe_question_seconds += frame_get_seconds();
        event_draw_main_picture();
        if (sewer_01_pipe_question_seconds < 3.5f) break;
        if (sewer_01_pipe_question_seconds < 4.5f) break;
        if (event_show_message(33)) {
            if (!event_get_message_choice()) sewer_01_pipe_question_step = 18;
            else sewer_01_pipe_question_step = 13;
            if (!result) {
                sound_queued_stream_fade_out(5);
                cutscene_voice_stop();
            }
            event_reset_voiced_scene();
            event_reset_message();
            sewer_01_pipe_question_seconds = 0.0f;
        }
        break;
    case 14:
        result = event_play_voiced_scene(9, -1, 0);
        sewer_01_pipe_question_seconds += frame_get_seconds();
        event_draw_main_picture();
        if (sewer_01_pipe_question_seconds < 0.2f) break;
        if (event_show_message(34)) {
            if (!event_get_message_choice()) sewer_01_pipe_question_step = 18;
            else sewer_01_pipe_question_step = 15;
            if (!result) {
                sound_queued_stream_fade_out(5);
                cutscene_voice_stop();
            }
            event_reset_voiced_scene();
            event_reset_message();
            sewer_01_pipe_question_seconds = 0.0f;
        }
        break;
    case 16:
        result = event_play_voiced_scene(10, -1, 0);
        sewer_01_pipe_question_seconds += frame_get_seconds();
        event_draw_main_picture();
        if (sewer_01_pipe_question_seconds < 0.2f) break;
        if (event_show_message(35)) {
            if (!event_get_message_choice()) sewer_01_pipe_question_step = 17;
            else sewer_01_pipe_question_step = 18;
            if (!result) {
                sound_queued_stream_fade_out(5);
                cutscene_voice_stop();
            }
            event_reset_voiced_scene();
            event_reset_message();
            sewer_01_pipe_question_seconds = 0.0f;
        }
        break;
    case 17:
        event_draw_main_picture();
        result = event_play_voiced_scene(11, 36, sewer_01_pipe_reward_subtitle_times);
        if (pad_is_action_on_in_mode(0, 0, 1, 4) || result) {
            if (!result) {
                sound_queued_stream_fade_out(5);
                cutscene_voice_stop();
            }
            sewer_01_pipe_question_step = 19;
            event_reset_voiced_scene();
            event_reset_message();
            sewer_01_pipe_question_seconds = 0.0f;
            sound_se_play(0x2b21, 1.0f, 0.0f);
            inventory_add_item(7);
            SET(291);
        }
        break;
    case 18:
        event_draw_main_picture();
        result = event_play_voiced_scene(12, 38, sewer_01_pipe_loss_subtitle_times);
        if (pad_is_action_on_in_mode(0, 0, 1, 4) || result) {
            if (!result) {
                sound_queued_stream_fade_out(5);
                cutscene_voice_stop();
            }
            sewer_01_pipe_question_step = 21;
            inventory_remove_item(2);
            event_reset_voiced_scene();
            event_reset_message();
            sewer_01_pipe_question_seconds = 0.0f;
            SET(291);
        }
        break;
    case 19:
        event_draw_main_picture();
        event_dim_background(1);
        if (event_show_message(66)) {
            sewer_01_pipe_question_step = 20;
            event_reset_message();
            sound_se_play(0x2b21, 1.0f, 0.0f);
            inventory_add_item(8);
        }
        break;
    case 20:
        event_draw_main_picture();
        event_dim_background(1);
        if (event_show_message(67)) {
            sewer_01_pipe_question_step = 21;
            event_reset_message();
        }
        break;
    case 21:
        event_draw_main_picture();
        event_dim_background(1);
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        if (screen_fade_get_state(2)) sewer_01_pipe_question_step = 22;
        break;
    case 22:
        event_end_screen_mode();
        screen_fade_start(5, 0.8f);
        sewer_01_pipe_question_step = 0;
        done = 1;
        break;
    }
    return done;
}

int sewer_01_play_water_monster_death(void)
{
    int result = 0;
    float now;
    switch (sewer_01_event_step) {
    case 0:
        player_request_event_action(2);
        screen_fade_start(3, 0.5f);
        sewer_01_water_monster_death_vibration_cue = sewer_01_water_monster_death_vibration_cues;
        sewer_scene_water_init();
        ++sewer_01_event_step;
    case 1:
        if (!screen_fade_get_state(2))
            break;
        ++sewer_01_event_step;
    case 2:
        result = event_play_cutscene(sewer_01_water_monster_death_cutscene_record, sewer_01_water_monster_death_cutscene_fades);
        sewer_scene_water_update();
        now = cutscene_get_frame();
        if (now >= 300.0f && now < 600.0f)
            pad_vibration_play(0, 1.0f, sewer_01_water_monster_death_vibration);
        if (sewer_01_water_monster_death_vibration_cue->time > 0.0f && sewer_01_water_monster_death_vibration_cue->time <= now) {
            pad_vibration_play(0, 1.0f, sewer_01_water_monster_death_vibration_cue->data);
            ++sewer_01_water_monster_death_vibration_cue;
        }
        break;
    }
    if (result) {
        player_request_event_action(0);
        player_force_death_finished();
        pad_vibration_stop(0);
        sewer_01_event_step = 0;
    }
    return result;
}

int sewer_01_play_cutscene_23_dryer(void)
{
    int result=0;
    switch(sewer_01_event_step) {
    case 0:
        player_request_event_action(2);
        screen_fade_start(3,0.5f);
        sewer_scene_water_init();
        ++sewer_01_event_step;
    case 1:
        if(!screen_fade_get_state(2)) break;
        ++sewer_01_event_step;
    case 2:
        result=event_play_cutscene(sewer_01_dryer_cutscene_record,sewer_01_dryer_cutscene_fades);
        sewer_scene_water_update();
        break;
    }
    if(result){
        sewer_01_event_step=0;
        screen_fade_start(5,0.5f);
        player_request_event_action(0);
    }
    return result;
}

void sewer_01_read_notebook(void)
{
    event_show_picture_with_message(1, 0x34);
}

int sewer_01_ask_drop_pipe(void)
{
    float pan, gain;
    int done = 0;
    switch (sewer_01_event_step) {
    case 0:
        if (CHECK(11650)) {
            player_request_event_action(2);
            if (!CHECK(291)) sewer_01_event_step = 1;
            else sewer_01_event_step = 3;
        } else if (CHECK(11656)) {
            player_request_event_action(2);
            sewer_01_event_step = 4;
        } else if (CHECK(11655)) {
            player_request_event_action(2);
            sewer_01_event_step = 5;
        } else done = 1;
        break;
    case 1:
        if (event_show_message(39)) {
            if (!event_get_message_choice()) {
                event_reset_message();
                if (inventory_get_weapon() == 2) sewer_01_event_step = 7;
                else {
                    sewer_01_event_step = 2;
                    (pan = 0.0f, gain = 1.0f, sound_se_play(0x3265, gain, pan));
                }
            } else sewer_01_event_step = 22;
        }
        break;
    case 2:
        if (sewer_01_answer_pipe_question()) sewer_01_event_step = 22;
        break;
    case 3:
        if (event_show_message(39)) {
            if (!event_get_message_choice()) {
                event_reset_message();
                if (inventory_get_weapon() == 2) sewer_01_event_step = 7;
                else {
                    inventory_remove_item(2);
                    sewer_01_drop_pipe_message_id = 40;
                    sewer_01_event_step = 6;
                    sound_se_play(0x3265, 1.0f, 0.0f);
                }
            } else sewer_01_event_step = 22;
        }
        break;
    case 4:
        if (event_show_message(41)) {
            if (!event_get_message_choice()) {
                event_reset_message();
                if (inventory_get_weapon() == 8) sewer_01_event_step = 7;
                else {
                    inventory_remove_item(8);
                    sewer_01_drop_pipe_message_id = 42;
                    sewer_01_event_step = 6;
                    sound_se_play(0x3265, 1.0f, 0.0f);
                }
            } else sewer_01_event_step = 22;
        }
        break;
    case 5:
        if (event_show_message(43)) {
            if (!event_get_message_choice()) {
                event_reset_message();
                if (inventory_get_weapon() == 7) sewer_01_event_step = 7;
                else {
                    inventory_remove_item(7);
                    sewer_01_drop_pipe_message_id = 44;
                    sewer_01_event_step = 6;
                    sound_se_play(0x3265, 1.0f, 0.0f);
                }
            } else sewer_01_event_step = 22;
        }
        break;
    case 6:
        if (event_show_message(sewer_01_drop_pipe_message_id)) sewer_01_event_step = 22;
        break;
    case 7:
        if (event_show_message(45)) sewer_01_event_step = 22;
        break;
    case 22:
        sewer_01_event_step = 0;
        event_reset_message();
        player_request_event_action(0);
        done = 1;
        break;
    }
    return done;
}

int sewer_01_refuse_crossing(void)
{
    int result=0;
    switch(sewer_01_event_step) {
    case 0:
        player_request_event_action(2);
        ++sewer_01_event_step;
    case 1:
        if((event_flags_256>>23)&1) {
            if(!event_show_message(0x1d)) return 0;
        } else if(!event_show_message(0x1c)) return 0;
    case 2:
        event_reset_message();
        player_request_event_action(0);
        sewer_01_event_step=0;
        result=1;
        break;
    }
    return result;
}

int sewer_01_climb_ladder_a(void)
{
    if(player_request_event_action(8)){
        Position *p=player_get_ladder_info();
        p->ladder_rung_count=64;
        p->ladder_info_x=-62410.0f;
        p->ladder_info_height=0.0f;
        p->ladder_info_z=61669.94921875f;
        p->ladder_info_heading=3.1415927410125732f;
    }
    return 1;
}

int sewer_01_climb_ladder_b(void)
{
    if(player_request_event_action(8)){
        Position *p=player_get_ladder_info();
        p->ladder_rung_count=64;
        p->ladder_info_x=23870.0f;
        p->ladder_info_height=-1400.0f;
        p->ladder_info_z=-100000.0078125f;
        p->ladder_info_heading=-1.5707963705062866f;
    }
    return 1;
}

void sewer_01_spawn_fly_wave_a(void)
{
    int *ids, kind;
    Entry *e;
    Spawn work;
    event_flags_256 |= 0x8000000;
    if ((event_flags_2528 >> 20) & 1) return;

        for (ids=sewer_01_fly_wave_a_ids; *ids; ids+=1) {
            if (!character_find((short)(0x205),(short)(*ids))) {
                for (e=sewer_01_character_spawn_table; e && (kind=e->type); ++e) {
                    if (kind == 0x205 && e->id == *ids) break;
                }
                if (e && character_can_spawn_entry(e)) {
                    memory_clear(&work,sizeof(work));
                    work.type=e->type;
                    work.id=e->id;
                    work.x=e->x;
                    work.y=e->y;
                    work.z=e->z;
                    work.angle=(6.2831855f * e->angle) / 4096.0f;
                    work.value=e->state;
                    work.state=e->flags;
                    character_spawn(&work);
                }
            }
        }

}

void sewer_01_spawn_fly_wave_b(void)
{
    Init init;
    float pos[4];
    int near;
    int *id;
    if((event_flags_2528>>20)&1){
        event_flags_256|=1<<29;
        return;
    }
    player_get_position(pos);
    near=0;
    for(id=sewer_01_fly_wave_a_ids;*id;id++){
        Actor *a=character_find(517,*id);
        if(a){
            if(sh3_distance3(pos, a->position)<=1250.0f){
                near=1;
                break;
            }
        }
    }
    if(!near) return;
    {
        event_flags_256|=1<<29;
        for(id=sewer_01_fly_wave_b_ids;*id;id++){
            Entry *s;
            int type;
            if(character_find(517,*id)) continue;
            for(s=sewer_01_character_spawn_table;s && (type=s->type);s++){
                if(type==517 && s->id==*id) break;
            }
            if(s && character_can_spawn_entry(s)){
                memory_clear(&init,sizeof(init));
                init.type=s->type;
                init.id=s->id;
                init.pos[0]=s->x;
                init.pos[1]=s->y;
                init.pos[2]=s->z;
                init.rot[1]=6.2831855f*s->angle/4096;
                init.state=s->state;
                init.flags=s->flags;
                character_spawn(&init);
            }
        }
    }
}

/* SH3_RODATA 0x01f707e0 */
void sewer_01_enter_room(void)
{
    short scene=(short)map_get_room();
    sewer_01_pipe_question_step=0;
    sewer_01_event_step=0;
    switch(scene) {
    case 0x57: case 0x58: case 0x59: case 0x5a: case 0x5c: case 0x5d:
    case 0x5f: case 0x60: case 0x61: case 0x62:
        break;
    case 0x5b:
        if(!((event_flags_256>>30)&1)) event_flags_256|=0x40000000;
        break;
    case 0x5e:
        sewer_01_rod_enemy_is_placed=0;
        if((event_flags_32>>1)&1) ++sewer_01_rod_enemy_is_placed;
        if(game_data_is_extra_available(3)) event_flags_864 |= 0x8000000;
        break;
    }
}

/* SH3_RODATA 0x01f70810 */
void sewer_01_update_room(void)
{
    switch ((short)map_get_room()) {
    case 0x57:
    case 0x58:
        break;
    case 0x59:
        if (player_is_combat_action_active() == 1) {
            collision_add_dynamic_walls(sewer_01_room_89_dynamic_walls);
            return;
        }
        break;
    case 0x5a:
        break;
    case 0x5b:
        if (((event_flags_256 >> 17) & 1) == 0)
            event_set_map_part_flag(9);
        break;
    case 0x5c:
    case 0x5d:
        break;
    case 0x5e:
        if ((event_flags_32 >> 1) & 1) {
            switch (sewer_01_rod_enemy_is_placed) {
            case 0: {
                const Matrix *sources[4] __attribute__((aligned(16)));
                unsigned char scratch[16] __attribute__((aligned(16)));
                Matrix transform;
                Actor *actor;

                actor = character_find(0x207, 0xa4);
                event_get_locator_matrices(sources, scratch, 5);
                sh3_store_matrix4(sources[0], &transform);
                sh3_copy_quad(&actor->position, &transform[3]);
                character_set_visible(actor, 1);
                battle_set_character_active(0x207, 0xa4, 1);
                sewer_01_rod_enemy_is_placed++;
                break;
            }
            default:
                break;
            }
            event_set_map_part_flag(1);
        } else {
            character_set_visible(character_find(0x207, 0xa4), 0);
            battle_set_character_active(0x207, 0xa4, 0);
        }
        if (player_is_fall_prevented() == 1)
            collision_add_dynamic_walls(sewer_01_room_94_dynamic_walls);
        break;
    case 0x5f:
        break;
    case 0x60:
        if (((event_flags_256 >> 26) & 1) != 0 && ((event_flags_256 >> 27) & 1) == 0)
            sewer_01_spawn_fly_wave_a();
        if (((event_flags_256 >> 28) & 1) != 0 && ((event_flags_256 >> 29) & 1) == 0)
            sewer_01_spawn_fly_wave_b();
        if (player_is_combat_action_active() == 1)
            collision_add_dynamic_walls(sewer_01_room_96_dynamic_walls);
        break;
    case 0x61:
    case 0x62:
    default:
        break;
    }
}
