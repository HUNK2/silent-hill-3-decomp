/* Stage file hospital_b_01. */

#include "vector.h"
#include "ps2-helpers/ee-matrix-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "stages/hospital_b_01.h"
#include "game/character/event_actor_motion.h"
#include "game/collision/collision_body.h"
#include "game/cutscene/cutscene_play.h"
#include "game/effect/screen_fade.h"
#include "game/event/event_common.h"
#include "game/inventory/inventory.h"
#include "game/lighting/flashlight.h"
#include "game/lighting/shadow_volume.h"
#include "game/main/frame_time.h"
#include "game/map/room_lookup.h"
#include "game/sound/sd_sound_control.h"


/* Stage flags, actor position and matrix types inferred from call sites. */

typedef struct {
    char pad[0x20];
    Vector position;
    Vector rotation;
} Object;
typedef union { Matrix *transform; float *position; __int128 q; } Resource;

extern void *character_find(int, int);
extern int event_play_cutscene(void *, void *);
extern void event_get_locator_matrices(Matrix **, void *, int);
extern int event_get_character_facing(int, int, const Matrix *, Vector *);
extern void event_sound_update_loop(int,const float *,int,int,int,float,float);
extern int event_sound_start_loop(int, const Vector *, int, int, float, float);
extern void memory_clear(unsigned char *, unsigned int);
extern void background_part_set_matrix(int,Matrix *);
extern int character_is_animation_finished(void *);
extern unsigned event_flags_672;
extern unsigned event_flags_1888;
extern unsigned event_flags_3136;
extern int hospital_b_01_start_loop_sound(void);
extern void hospital_b_01_start_room(void);
extern char hospital_b_01_prop_walls[];
extern char hospital_b_01_moved_part_walls[];
extern char hospital_b_01_scene_cutscene_record[];
extern char hospital_b_01_scene_cutscene_fades[];
extern int hospital_b_01_elevator_step;
extern float hospital_b_01_elevator_elapsed_seconds;
extern int hospital_b_01_room_is_started;
extern int hospital_b_01_prop_sound_handle;
extern float hospital_b_01_scene_flashlight_level;
extern int hospital_b_01_scene_step;
extern int hospital_b_01_loop_sound_handle;
extern int D_01f6ebc4;
extern float hospital_b_01_loop_sound_volume;
extern float D_01f6ebcc;
extern float D_01f6ebd0;
extern unsigned event_flags_64;
extern unsigned event_flags_704;

int hospital_b_01_call_elevator(void)
{
    int result=0;
    if ((event_flags_704 >> 4 & 1) == 0) {
        event_flags_704 = event_flags_704 | 0x10;
        hospital_b_01_elevator_step = 0;
        hospital_b_01_elevator_elapsed_seconds = 0.0f;
        screen_fade_start(3,1.5f);
        event_start_screen_mode();
        sound_se_play(0x4a59, 1.0f, 0.0f);
    }
    hospital_b_01_elevator_elapsed_seconds += frame_get_seconds();
    switch(hospital_b_01_elevator_step) {
    case 0:
        if (hospital_b_01_elevator_elapsed_seconds < 0.5f) return 0;
        sound_se_play(0x4a58, 1.0f, 0.0f);
        ++hospital_b_01_elevator_step;
    case 1:
        if (hospital_b_01_elevator_elapsed_seconds < 1.5f) return 0;
        event_end_screen_mode();
        ++hospital_b_01_elevator_step;
        break;
    default:
        result=1;
        event_flags_704 = event_flags_704 & 0xffffffef;
        event_flags_1888 = event_flags_1888 | 0x800;
        event_flags_672 = event_flags_672 | 0x40000000;
        event_flags_3136 = event_flags_3136 | 0x10;
        break;
    }
    return result;
}

int hospital_b_01_start_loop_sound(void)
{
    extern Vector hospital_b_01_loop_sound;
    Matrix *matrices[4];
    int counts[4];
    memory_clear((unsigned char *)&hospital_b_01_loop_sound, 48);
    D_01f6ebc4 = 0;
    D_01f6ebcc = 3.0f;
    D_01f6ebd0 = 3.0f;
    hospital_b_01_loop_sound_volume = 1.0f;
    event_get_locator_matrices(matrices, counts, 15);
    sh3_copy_quad(&hospital_b_01_loop_sound, &matrices[0]->row[3]);
    hospital_b_01_loop_sound_handle = event_sound_start_loop(0x3a98, &hospital_b_01_loop_sound, 0, 0, hospital_b_01_loop_sound_volume, 5000.0f);
    event_flags_704 |= 0x40u;
    return 1;
}

void hospital_b_01_update_loop_sound(void)
{
    extern const float hospital_b_01_loop_sound[];
    if((event_flags_704>>6)&1)
        event_sound_update_loop(15000,hospital_b_01_loop_sound,0,0,hospital_b_01_loop_sound_handle,1.0f,5000.0f);
}

int hospital_b_01_play_scene(void)
{
    switch (hospital_b_01_scene_step) {
    case 0:
        screen_fade_start(3, 0.5f);
        hospital_b_01_scene_flashlight_level = 1.0f;
        ++hospital_b_01_scene_step;
    case 1:
        if (!screen_fade_get_state(2))
            return 0;
        event_flags_704 &= ~0x40u;
        event_sound_stop_loop(15000, hospital_b_01_loop_sound_handle);
        ++hospital_b_01_scene_step;
    case 2:
        if (!event_play_cutscene(hospital_b_01_scene_cutscene_record, hospital_b_01_scene_cutscene_fades)) {
            event_flags_64 |= 2;
            if (cutscene_get_frame() > 245.0f) {
                if (hospital_b_01_scene_flashlight_level >= 1.0f)
                    hospital_b_01_scene_flashlight_level = 1.0f;
                else
                    hospital_b_01_scene_flashlight_level += frame_get_seconds();
                flashlight_set_level(hospital_b_01_scene_flashlight_level);
            } else {
                flashlight_set_level(0.0f);
            }
            return 0;
        }
        event_flags_64 &= ~2u;
        inventory_set_item_in_use(0x22, 1);
        ++hospital_b_01_scene_step;
        break;
    }
    screen_fade_start(5, 0.5f);
    return 1;
}

void hospital_b_01_start_prop_animation(void)
{
    event_actor_play_animation(character_find(0x101c,0x146),0x2728,0);
    event_flags_704 |= 0x200;
    sound_se_play(0x3a99, 1.0f, 0.0f);
}

void hospital_b_01_enter_room(void)
{
    hospital_b_01_room_is_started=0;
    switch(map_get_room()){
    case 0xc5:
        if((event_flags_704&1) && !((event_flags_704>>1)&1)) event_flags_704|=2;
        break;
    case 0xc6:
        hospital_b_01_scene_step=0;
        if(!((event_flags_672>>19)&1)) event_flags_672|=0x80000;
        break;
    case 0xc7:
        event_flags_1888|=0x2000;
        if(!((event_flags_672>>19)&1)) event_flags_672|=0x80000;
        break;
    }
}

void hospital_b_01_start_room(void)
{
    extern int hospital_b_01_start_loop_sound(void);
    Matrix *models[4];
    int counts[4];
    Vector facing;
    Object *object;
    int room;
    short kind;

    hospital_b_01_room_is_started = 1;
    room = map_get_room();
    kind = 0x101c;
    switch (room) {
    case 198:
        if (!(event_flags_64 & 1u))
            hospital_b_01_start_loop_sound();
        break;
    case 199:
        object = character_find(kind, 0x146);
        event_get_locator_matrices(models, counts, 4);
        event_get_character_facing(0x101c, 0, models[0], &facing);
        sh3_transfer_quad(&models[0]->row[3], &object->position);
        sh3_transfer_quad(&facing, &object->rotation);
        hospital_b_01_prop_sound_handle = event_sound_start_loop(0x3a9a, &object->position, 0, 0, 1.0f, 1500.0f);

        if ((event_flags_704 >> 9) & 1u)
            event_actor_play_animation(object, 0x2729, 0);
        object = character_find(0x101f, 0x147);
        event_get_locator_matrices(models, counts, 5);
        event_get_character_facing(0x101f, 0, models[0], &facing);
        sh3_transfer_quad(&models[0]->row[3], &object->position);
        sh3_transfer_quad(&facing, &object->rotation);
        break;
    }
}

void hospital_b_01_update_room(void)
{
    char *actor;
    if(!hospital_b_01_room_is_started) hospital_b_01_start_room();
    switch(map_get_room()) {
    case 198:
        hospital_b_01_update_loop_sound();
        if((event_flags_64>>1)&1) break;
        if(!(event_flags_64&1)) {
            Resource src,pos;
            Matrix m;
            event_get_locator_matrices(&src.transform,&pos.position,16);
            sh3_copy_matrix4(&m, src.transform);
            background_part_set_matrix(1,&m);
            event_flags_1888 |= 0x1000;
        } else {
            Resource src,pos;
            Matrix m;
            event_get_locator_matrices(&src.transform,&pos.position,17);
            sh3_copy_matrix4(&m, src.transform);
            background_part_set_matrix(1,&m);
            collision_add_dynamic_walls(hospital_b_01_moved_part_walls);
            event_flags_1888 &= ~0x1000;
        }
        event_set_map_part_flag(3);
        event_set_map_part_flag(4);
        event_set_map_part_flag(5);
        event_set_map_part_flag(6);
        event_set_map_part_flag(7);
        event_set_map_part_flag(8);
        event_set_map_part_flag(9);
        event_set_map_part_flag(10);
        event_set_map_part_flag(2);
        shadow_background_move_begin(242);
        shadow_background_move_part(242, 8, 1);
        break;
    case 199:
        if(((event_flags_704>>8)&1) && !((event_flags_704>>9)&1)) hospital_b_01_start_prop_animation();
        actor=character_find(0x101c,0x146);
        if(!((event_flags_704>>9)&1) || !character_is_animation_finished(actor)) collision_add_dynamic_walls(hospital_b_01_prop_walls);
        else if(!((event_flags_704>>17)&1)) event_flags_704 |= 0x20000;
        if((event_flags_704>>9)&1) event_sound_update_loop(0x3a9a,(float *)(actor+32),0,0,hospital_b_01_prop_sound_handle,1.0f,1500.0f);
        if(!((event_flags_672>>7)&1)){
            event_set_map_part_flag(10);
            event_flags_1888 |= 0x4000;
        } else event_flags_1888 &= ~0x4000;
        break;
    }
}
