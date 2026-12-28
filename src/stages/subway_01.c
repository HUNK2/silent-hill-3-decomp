/* Stage file subway_01. */

#include "vector.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "stages/subway_01.h"
#include "game/camera/camera_modes.h"
#include "game/character/character_objects.h"
#include "game/collision/collision_body.h"
#include "game/cutscene/cutscene_play.h"
#include "game/effect/screen_fade.h"
#include "game/event/event_common.h"
#include "game/file/file_server_requests.h"
#include "game/input/pad_manager.h"
#include "game/inventory/inventory.h"
#include "game/main/frame_time.h"
#include "game/main/game_timer.h"
#include "game/player/player_access.h"
#include "game/sound/sd_sound_control.h"

typedef struct Spawn Spawn;
typedef struct Placement Placement;

/* Provisional event, character, and cue types. */
typedef struct { float time; void *data; } Cue;
struct Spawn {
    short area;
    short id;
    int x;
    int z;
    short y;
    short angle;
    short value;
    char reserved12[0x2];
    short c;
    short state;
};
struct Placement {
    int reserved;
    short area;
    short id;
    char pad[8];
    float x;
    float y;
    float z;
    char reserved1c[0x4];
    float pitch;
    float angle;
    float roll;
    int reserved2;
    int value;
    int state;
    int reserved3[2];
};
#define CHECK(n) ((event_flags_0[(n) >> 5] >> ((n) & 31)) & 1)
#define SET(n) (event_flags_0[(n) >> 5] |= 1u << ((n) & 31))
#define CLEAR(n) (event_flags_0[(n) >> 5] &= ~(1u << ((n) & 31)))
/* Provisional room and entity layout. */
typedef struct { char work[32]; float position[4], rotation[4]; } Actor;
/* The callback fills a view position and target with status flags. */
/* Aligned stage vectors with inferred output flags. */

extern void *character_find(int, int);
extern void *character_spawn(Placement *);
extern int character_can_spawn_entry(Spawn *);
extern int event_play_cutscene(void *, void *);
extern short map_get_room(void);
extern void memory_clear(void *,int);
extern void camera_set_callback(void (*)(Vector *, int *, Vector *, int *, int *), int, int);
extern void character_set_visible(void *, int);
extern void character_get_joint_position(Actor *, int, float *, float *);
extern void character_set_joint_pose(Actor *, int, float *, float *);
extern void battle_get_player_position(float *);
extern unsigned event_flags_0[];
extern unsigned event_flags_64;
extern unsigned event_flags_224;
extern unsigned event_flags_2528;
extern char subway_01_room_59_no_train_walls[];
extern char subway_01_room_59_combat_walls[];
extern char subway_01_room_59_train_walls[];
extern char subway_01_room_59_train_floors[];
extern char subway_01_room_58_no_train_walls[];
extern char subway_01_room_58_train_walls[];
extern char subway_01_room_57_no_train_walls[];
extern char subway_01_room_57_combat_walls[];
extern char subway_01_room_57_train_walls[];
extern char subway_01_train_death_late_vibration[];
extern char subway_01_train_death_start_vibration[];
extern char subway_01_cutscene_18_end_vibration[];
extern char subway_01_occult_magazine_page_sounds[];
extern int subway_01_train_death_cutscene_record[];
extern char subway_01_train_death_cutscene_fades[];
extern Cue subway_01_cutscene_16_vibration_cues[];
extern unsigned char subway_01_cutscene_16_record[];
extern unsigned char subway_01_cutscene_16_fades[];
extern char subway_01_cutscene_17_record[];
extern char subway_01_cutscene_17_fades[];
extern Cue subway_01_cutscene_18_vibration_cues[];
extern char subway_01_cutscene_18_record[];
extern char subway_01_cutscene_18_fades[];
extern int subway_01_wave_a_enemy_ids[];
extern int subway_01_wave_b_enemy_ids[];
extern const Vector subway_01_fixed_camera_eye_position;
extern const Vector subway_01_fixed_camera_target_position;
extern int subway_01_event_step;
extern int subway_01_passing_train_step;
extern int subway_01_had_light_before_cutscene_18;
extern int subway_01_stopping_train_step;
extern float subway_01_passing_train_seconds;
extern float subway_01_stopping_train_seconds;
extern Cue *subway_01_cutscene_18_vibration_cue;
extern Cue *subway_01_cutscene_16_vibration_cue;
extern Spawn subway_01_character_spawn_table[];
extern unsigned int subway_01_fixed_camera_is_active;

int subway_01_event_unused(void) { return 0x1; }

int subway_01_read_occult_magazine(void)
{
    int ready=0;
    switch(subway_01_event_step){
    case 0:
        player_request_event_action(2);
        ++subway_01_event_step;
    case 1:
        if(event_show_picture_with_sounds(0x4f,0x1d,subway_01_occult_magazine_page_sounds)){
            player_request_event_action(0);
            ready=1;
            subway_01_event_step=0;
        }
        break;
    }
    return ready;
}

int subway_01_play_train_death_scene(void)
{
    int done = 0;
    short room = map_get_room();
    void *actor;
    float x, z;
    player_get_position_xz(&x, &z);
    switch (room) {
    case 57:
        if (z > 60000.0f) {
            subway_01_train_death_cutscene_record[0] = 6;
            subway_01_train_death_cutscene_record[1] = 7;
        } else {
            subway_01_train_death_cutscene_record[0] = 11;
            subway_01_train_death_cutscene_record[1] = 10;
        }
        actor = character_find(0x1009, 0x6c);
        break;
    case 58:
        subway_01_train_death_cutscene_record[0] = 8;
        subway_01_train_death_cutscene_record[1] = 7;
        actor = character_find(0x1009, 0x6e);
        break;
    case 59:
        if (z > 20000.0f) {
            subway_01_train_death_cutscene_record[0] = 9;
            subway_01_train_death_cutscene_record[1] = 10;
        } else {
            subway_01_train_death_cutscene_record[0] = 12;
            subway_01_train_death_cutscene_record[1] = 13;
        }
        actor = character_find(0x1009, 0x70);
        break;
    default:
        return 1;
    }
    if (actor) character_set_visible(actor, 0);
    switch (subway_01_event_step) {
    case 0:
        player_request_event_action(2);
        screen_fade_start(3, 0.5f);
        sound_se_play(0x3139, 1.0f, 0.0f);
        subway_01_remove_all_one();
        pad_vibration_play(0, 1.0f, subway_01_train_death_start_vibration);
        subway_01_event_step = 1;
        break;
    case 1:
    case 2:
        if (!event_play_cutscene(subway_01_train_death_cutscene_record, subway_01_train_death_cutscene_fades)) {
            float frame = cutscene_get_frame();
            if (subway_01_event_step == 1 && frame > 145.0f) {
                pad_vibration_play(0, 1.0f, subway_01_train_death_late_vibration);
                subway_01_event_step = 2;
            }
            if (cutscene_was_skipped()) screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        } else {
            game_timer_start();
            subway_01_event_step = 3;
        }
        break;
    case 3:
        if (game_timer_has_passed(2.0f) || cutscene_was_skipped()) done = 1;
        break;
    }
    actor = character_find(0x100, -1);
    if (done) {
        character_set_visible(actor, 1);
        player_force_death_finished();
        player_request_event_action(0);
        pad_vibration_stop(0);
        subway_01_event_step = 0;
    } else character_set_visible(actor, 0);
    return done;
}

int subway_01_play_cutscene_16(void)
{
    int done = 0;
    float time;
    switch (subway_01_event_step) {
    case 0:
        player_request_event_action(2);
        screen_fade_start(3, 0.5f);
        subway_01_cutscene_16_vibration_cue = subway_01_cutscene_16_vibration_cues;
        ++subway_01_event_step;
        break;
    case 1:
        done = event_play_cutscene(subway_01_cutscene_16_record, subway_01_cutscene_16_fades);
        time = cutscene_get_frame();
        if (subway_01_cutscene_16_vibration_cue->time > 0.0f && subway_01_cutscene_16_vibration_cue->time <= time) {
            pad_vibration_play(0, 1.0f, subway_01_cutscene_16_vibration_cue->data);
            ++subway_01_cutscene_16_vibration_cue;
        }
        break;
    }
    if (done) {
        player_request_event_action(0);
        screen_fade_start(5, 1.2f);
        subway_01_passing_train_step = 4;
        pad_vibration_stop(0);
        subway_01_event_step = 0;
    }
    return done;
}

int subway_01_play_cutscene_17(void)
{
    int result = 0;
    switch (subway_01_event_step) {
    case 0:
        if (player_get_wall_distance() > 200.0f)
            return 1;
        event_flags_64 |= 1u << 18;
        sound_se_play(0x3139, 1.0f, 0.0f);
        ++subway_01_event_step;
        /* Fall through. */
    case 1:
        player_request_event_action(2);
        screen_fade_start(3, 0.3f);
        subway_01_remove_one_wave();
        ++subway_01_event_step;
        /* Fall through. */
    case 2:
        result = event_play_cutscene(subway_01_cutscene_17_record, subway_01_cutscene_17_fades);
        if (result) {
            float *object = character_find(0x100, -1);
            object[8] = -12500.0f;
            object[9] = 0.0f;
            object[10] = 62000.0f;
            object[13] = -1.5707964f;
            subway_01_event_step = 0;
            event_flags_224 |= 1u << 14;
            player_request_event_action(0);
            screen_fade_start(5, 1.2f);
            camera_reset(0);
        }
        break;
    }
    return result;
}

int subway_01_play_cutscene_18(void)
{
    int done = 0;
    void *a = character_find(0x1009, 0x70);
    void *b = character_find(0x1019, 0x71);
    float frame;
    character_set_visible(a, 0);
    character_set_visible(b, 0);
    switch (subway_01_event_step) {
    case 0:
        screen_fade_start(3, 0.8f);
        player_request_event_action(2);
        subway_01_cutscene_18_vibration_cue = subway_01_cutscene_18_vibration_cues;
        subway_01_had_light_before_cutscene_18 = inventory_has_light();
        subway_01_event_step++;
    case 1:
        done = event_play_cutscene(subway_01_cutscene_18_record, subway_01_cutscene_18_fades);
        frame = cutscene_get_frame();
        if (frame >= 396.0f) pad_vibration_play(0, 1.0f, subway_01_cutscene_18_end_vibration);
        if (subway_01_cutscene_18_vibration_cue->time > 0.0f && subway_01_cutscene_18_vibration_cue->time <= frame) {
            pad_vibration_play(0, 1.0f, subway_01_cutscene_18_vibration_cue->data);
            ++subway_01_cutscene_18_vibration_cue;
        }
        if (subway_01_cutscene_18_vibration_cue->time > 0.0f && subway_01_cutscene_18_vibration_cue->time <= frame) {
            pad_vibration_play(0, 1.0f, subway_01_cutscene_18_vibration_cue->data);
            ++subway_01_cutscene_18_vibration_cue;
        }
        if (done) {
            player_request_event_action(0);
            pad_vibration_stop(0);
            inventory_set_item_in_use(34, subway_01_had_light_before_cutscene_18);
            subway_01_event_step = 0;
        }
        break;
    }
    return done;
}

/* Placement and spawn layouts inferred from the strides and member accesses. */
void subway_01_spawn_one_wave_a(void)
{
    int *id;
    event_flags_224 |= 4096;
    if ((event_flags_2528 >> 20) & 1) return;
    for(id=subway_01_wave_a_enemy_ids;*id;++id) {
        if(!character_find(512,(short)*id)) {
            int kind;
            Spawn *s=subway_01_character_spawn_table;
            while(s && (kind=s->area)) {
                if(kind==512 && s->id==*id) break;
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
                p.angle=(6.2831855f*(float)s->angle)/4096.0f;
                p.value=s->value;
                p.state=s->state;
                character_spawn(&p);
            }
        }
    }
}

void subway_01_spawn_one_wave_b(void)
{
    int *ids, kind;
    Spawn *e;
    Placement work;
    event_flags_224 |= 0x40000;
    if ((event_flags_2528 >> 20) & 1) return;

        for (ids=subway_01_wave_b_enemy_ids; *ids; ids+=1) {
            if (!(int)character_find((short)(0x200),(short)(*ids))) {
                for (e=subway_01_character_spawn_table; e && (kind=e->area); ++e) {
                    if (kind == 0x200 && e->id == *ids) break;
                }
                if (e && character_can_spawn_entry(e)) {
                    memory_clear(&work,sizeof(work));
                    work.area=e->area;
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

void subway_01_remove_one_wave(void)
{
    int *id;
    event_flags_224 |= 0x8000;
    for(id=subway_01_wave_b_enemy_ids;*id;++id) character_delete(0x200, (unsigned short)*id);
}

void subway_01_remove_all_one(void)
{
    unsigned short *p;
    while((p=character_find(0x200,-1))!=0) character_delete(0x200, p[7]);
}

/* SH3_RODATA 0x01f70680 */
void subway_01_enter_room(void)
{
    extern int map_get_room(void);
    short scene;
    subway_01_event_step=0;
    subway_01_passing_train_step=0;
    scene=(short)map_get_room();
    switch(scene) {
        case 0x35: case 0x36: case 0x37: case 0x38: case 0x3a: case 0x3b: case 0x3c: case 0x3d: break;
        case 0x39: subway_01_reset_fixed_camera(); break;
    }
}

/* SH3_RODATA 0x01f706b0 */
void subway_01_update_room(void)
{
    Actor *other, *actor;
    float pos[4], rot[4];
    switch (map_get_room()) {
    case 57:
        subway_01_update_fixed_camera();
        subway_01_update_train_timers();
        if (CHECK(238)) collision_add_dynamic_walls(subway_01_room_57_train_walls);
        else if (player_is_combat_action_active()) collision_add_dynamic_walls(subway_01_room_57_no_train_walls);
        if (player_is_combat_action_active()) collision_add_dynamic_walls(subway_01_room_57_combat_walls);
        actor = character_find(0x1009, 0x6c);
        if (!actor) break;
        if (!CHECK(238)) character_set_visible(actor, 0);
        else {
            character_set_visible(actor, 1);
            actor->position[0] = -34500.0f;
            actor->position[1] = -500.0f;
            actor->position[2] = 61025.0f;
            actor->rotation[0] = 0.0f;
            actor->rotation[1] = -1.57079633f;
            actor->rotation[2] = 0.0f;
        }
        if (CHECK(235) && !CHECK(236)) subway_01_spawn_one_wave_a();
        if (CHECK(241) && !CHECK(242)) subway_01_spawn_one_wave_b();
        break;
    case 58:
        subway_01_update_train_timers();
        if (CHECK(238)) collision_add_dynamic_walls(subway_01_room_58_train_walls);
        else if (player_is_combat_action_active()) collision_add_dynamic_walls(subway_01_room_58_no_train_walls);
        actor = character_find(0x1009, 0x6e);
        if (!actor) break;
        if (!CHECK(238)) character_set_visible(actor, 0);
        else {
            character_set_visible(actor, 1);
            actor->position[0] = -64250.0f;
            actor->position[1] = -500.0f;
            actor->position[2] = 61025.0f;
            actor->rotation[0] = 0.0f;
            actor->rotation[1] = -1.57079633f;
            actor->rotation[2] = 0.0f;
        }
        break;
    case 59:
        subway_01_update_train_timers();
        if (CHECK(238)) {
            collision_add_dynamic_walls(subway_01_room_59_train_walls);
            collision_add_dynamic_floors(subway_01_room_59_train_floors);
        } else if (player_is_combat_action_active()) collision_add_dynamic_walls(subway_01_room_59_no_train_walls);
        if (player_is_combat_action_active()) collision_add_dynamic_walls(subway_01_room_59_combat_walls);
        actor = character_find(0x1009, 0x70);
        other = character_find(0x1019, 0x71);
        if (!actor || !other) break;
        if (!CHECK(238)) {
            character_set_visible(actor, 0);
            character_set_visible(other, 0);
        } else {
            character_set_visible(actor, 1);
            character_set_visible(other, 1);
            /* The first position is overwritten immediately in the original. */
            actor->position[0] = -44250.0f;
            actor->position[1] = -500.0f;
            actor->rotation[0] = 0.0f;
            actor->position[0] = -46050.0f;
            actor->position[1] = -550.0f;
            actor->position[2] = 21025.0f;
            actor->rotation[0] = 0.0f;
            actor->rotation[1] = -1.57079633f;
            actor->rotation[2] = 0.0f;
            other->position[0] = -67775.0f;
            other->position[1] = -550.0f;
            other->position[2] = 21687.5f;
            other->rotation[1] = -1.57079633f;
            character_get_joint_position(other, 0, pos, rot);
            pos[2] -= 600.0f;
            character_set_joint_pose(other, 0, pos, rot);
            character_get_joint_position(other, 1, pos, rot);
            pos[2] += 600.0f;
            character_set_joint_pose(other, 1, pos, rot);
        }
        break;
    case 53: case 54: case 55: case 56: case 60: case 61:
    default: break;
    }
}

 void subway_01_reset_fixed_camera(void) {
     subway_01_fixed_camera_is_active=0; }

void subway_01_update_fixed_camera(void)
{
    float position[4];
    battle_get_player_position(position);
    if (!((event_flags_64 >> 18) & 1)) {
        if (-11747.0f < position[0] && -10012.0f >= position[0] &&
            63234.0f >= position[2] && 61648.0f < position[2]) {
            if (!((int)subway_01_fixed_camera_is_active)) {
                camera_set_callback(subway_01_fixed_camera_callback, 999999, 0);
                subway_01_fixed_camera_is_active = (unsigned int)(1);
            }
        } else if (((int)subway_01_fixed_camera_is_active)) {
            camera_end_callback(1);
            subway_01_fixed_camera_is_active = (unsigned int)(0);
        }
    } else if (((int)subway_01_fixed_camera_is_active)) {
        camera_end_callback(1);
        subway_01_fixed_camera_is_active = (unsigned int)(0);
    }
}

void subway_01_fixed_camera_callback(Vector *eye, int *eyeSet, Vector *target, int *targetSet, int *mode)
{
    Vector localEye = subway_01_fixed_camera_eye_position;
    Vector localTarget = subway_01_fixed_camera_target_position;
    sh3_copy_quad(eye, &localEye);
    *eyeSet = 1;
    sh3_copy_quad(target, &localTarget);
    *targetSet = 1;
    *mode = 0;
}

/* SH3_RODATA 0x01f706e0 */
static inline void sendSound(int id, float volume, float pan)
{
    sound_se_play(id, volume, pan);
}
static inline void playCue(float volume)
{
    sendSound(0x3139, volume, 0.0f);
}
void subway_01_update_train_timers(void)
{
    short room;
    float pos[4];
    if (CHECK(82)) return;
    room = map_get_room();
    battle_get_player_position(pos);
    if (CHECK(241) && room == 57) {
        subway_01_passing_train_step = 0;
        switch (subway_01_stopping_train_step) {
        case 0:
            playCue(0.2f);
            subway_01_stopping_train_seconds = 0.0f;
            subway_01_stopping_train_step++;
            break;
        case 1:
            subway_01_stopping_train_seconds += frame_get_seconds();
            if (subway_01_stopping_train_seconds > 20.0f) {
                sound_se_play(0x3139, 0.6f, 0.0f);
                subway_01_stopping_train_step++;
            }
            break;
        case 2:
            subway_01_stopping_train_seconds += frame_get_seconds();
            if (subway_01_stopping_train_seconds > 30.0f) subway_01_stopping_train_step++;
            break;
        case 3:
            if (pos[1] > 450.0f) SET(63);
            else SET(238);
            subway_01_stopping_train_step++;
            break;
        }
    } else if (pos[1] > 450.0f) {
        subway_01_stopping_train_step = 0;
        switch (subway_01_passing_train_step) {
        case 0:
            subway_01_passing_train_seconds = 0.0f;
            subway_01_passing_train_step++;
            break;
        case 1:
            subway_01_passing_train_seconds += frame_get_seconds();
            if (subway_01_passing_train_seconds > 50.0f) {
                playCue(0.6f);
                subway_01_passing_train_step++;
            }
            break;
        case 2:
            subway_01_passing_train_seconds += frame_get_seconds();
            if (subway_01_passing_train_seconds > 60.0f) subway_01_passing_train_step++;
            break;
        case 3:
            SET(63);
            subway_01_passing_train_step = 6;
            break;
        case 4:
            subway_01_passing_train_step = 5;
            subway_01_passing_train_seconds = 0.0f;
            sound_se_play(0x3139, 0.6f, 0.0f);
            break;
        case 5:
            subway_01_passing_train_seconds += frame_get_seconds();
            if (subway_01_passing_train_seconds > 6.0f) subway_01_passing_train_step = 3;
            break;
        }
    } else {
        subway_01_stopping_train_step = 0;
        subway_01_passing_train_step = 0;
    }
}
