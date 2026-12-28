/* Stage file mall_f_00. */

#include "vector.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "stages/mall_f_00.h"
#include "game/character/actor_joint_points.h"
#include "game/cutscene/cutscene_play.h"
#include "game/effect/mall_f_00_scene_particles.h"
#include "game/effect/screen_fade.h"
#include "game/event/event_common.h"
#include "game/input/pad_manager.h"
#include "game/inventory/inventory.h"
#include "game/main/frame_time.h"
#include "game/main/global_flags.h"
#include "game/map/room_lookup.h"
#include "game/player/player_access.h"
#include "game/save/game_data.h"
#include "game/save/save_data.h"
#include "game/sound/sd_sound_control.h"

typedef struct Object Object;

#define CHECK(n) ((event_flags_0[(n) >> 5] >> ((n) & 31)) & 1)
#define SET(n) (event_flags_0[(n) >> 5] |= 1u << ((n) & 31))
#define CLEAR(n) (event_flags_0[(n) >> 5] &= ~(1u << ((n) & 31)))

typedef struct { float time; void *data; } Cue;
/* Stage event, camera and object roles are provisional. */

typedef union {
    Matrix *matrix;
    Vector aligned;
} CameraHandle;
struct Object {
    char pad[32];
    Vector position;
    Vector rotation;
};
typedef struct {
    Vector vector;
    int kind;
    float speed;
    float duration;
    int reserved;
} Effect;

extern Object *character_find(short, short);
extern void character_get_joint_matrix(Matrix *, int, int, int);
extern int event_play_cutscene(const void *, const void *);
extern void event_get_locator_matrices(void *, void *, int);
extern int event_get_character_facing(int, int, const Matrix *, Vector *);
extern float math_random_float(void);
extern void character_set_visible(Object *, int);
extern void effect_request_blood_emitter(const Vector *, const Effect *, int, int, const Vector *, float, float);
extern void effect_add_gunshot_light(Vector *, Vector *, int);
extern void mall_f_00_start_blood_spray(const Vector *, const Vector *, int, int, int, short, float);
extern void muzzle_flash_request_default(Vector *, Vector *, int);
extern void effect_request_blood_pool(const Vector *, Object *, int);
extern unsigned event_flags_96;
extern unsigned event_flags_128;
extern unsigned event_flags_864;
extern unsigned event_flags_1504;
extern char mall_f_00_gun_scene_shot_vibration[];
extern char mall_f_00_gun_scene_middle_vibration[];
extern char mall_f_00_gun_scene_late_vibration[];
extern char mall_f_00_necklace_cutscene_record[];
extern char mall_f_00_necklace_cutscene_fades[];
extern Cue mall_f_00_phone_vibration_cues[];
extern char mall_f_00_phone_cutscene_record[];
extern const float mall_f_00_gun_scene_vibration_frames[];
extern const float mall_f_00_gun_scene_blood_frames[];
extern const Effect mall_f_00_gun_scene_blood_emitters[];
extern const unsigned char mall_f_00_gun_cutscene_record[];
extern const short mall_f_00_gun_cutscene_id;
extern const unsigned char mall_f_00_gun_cutscene_fades[];
extern const Vector mall_f_00_gun_scene_emitter_direction;
extern const Vector mall_f_00_gun_scene_burst_position;
extern const Vector mall_f_00_gun_scene_spray_direction;
extern char mall_f_00_douglas_cutscene_record[];
extern char mall_f_00_mall_map_page_sounds[];
extern int mall_f_00_cutscene_step;
extern int mall_f_00_gun_scene_vibration_index;
extern int mall_f_00_gun_scene_blood_index;
extern int D_01f6fb98;
extern int mall_f_00_gun_scene_burst_count;
extern const Vector mall_f_00_gun_scene_initial_rotation;
extern const Vector mall_f_00_placed_character_initial_rotation;
extern int mall_f_00_room_characters_are_placed;
extern float mall_f_00_door_knock_random_delay_seconds;
extern float mall_f_00_door_knock_elapsed_seconds;
extern int mall_f_00_door_knock_step;
extern Cue *mall_f_00_phone_vibration_cue;
extern int mall_f_00_necklace_scene_is_started;

int mall_f_00_knock_on_occupied_door(void)
{
    if (!((event_flags_96 >> 18) & 1)) {
        mall_f_00_door_knock_step = 0;
        mall_f_00_door_knock_elapsed_seconds = 0.0f;
        mall_f_00_door_knock_random_delay_seconds = math_random_float();
        event_flags_96 |= 1u << 18;
        player_request_event_action(2);
        sound_se_play(0x2ee0, 1.0f, 0.0f);
    }
    switch (mall_f_00_door_knock_step) {
    case 0:
        mall_f_00_door_knock_elapsed_seconds += frame_get_seconds();
        if (mall_f_00_door_knock_elapsed_seconds < 0.8f + mall_f_00_door_knock_random_delay_seconds)
            return 0;
        sound_se_play(0x2ee1, 1.0f, 0.0f);
        mall_f_00_door_knock_elapsed_seconds = 0.0f;
        ++mall_f_00_door_knock_step;
    case 1:
        mall_f_00_door_knock_elapsed_seconds += frame_get_seconds();
        if (mall_f_00_door_knock_elapsed_seconds < 0.8f)
            return 0;
        ++mall_f_00_door_knock_step;
    case 2:
        if (!event_show_message(0x59))
            return 0;
        event_reset_message();
        event_flags_96 &= ~(1u << 18);
        player_request_event_action(0);
        break;
    }
    return 1;
}

int mall_f_00_play_cutscene_03_necklace(void)
{
    if(!mall_f_00_necklace_scene_is_started){
        screen_fade_start(2,0.0f);
        ++mall_f_00_necklace_scene_is_started;
    }
    return event_play_cutscene(mall_f_00_necklace_cutscene_record,mall_f_00_necklace_cutscene_fades);
}

int mall_f_00_play_cutscene_04_phone(void)
{
    int result, offset, channel;
    float now;
    result = event_play_faded_cutscene_lit(mall_f_00_phone_cutscene_record, 1, 1);
    now = cutscene_get_frame();
    offset = sound_queued_stream_get_time();
    channel = sound_queued_stream_get_channel();
    if (mall_f_00_cutscene_step > 0) {
        while (mall_f_00_phone_vibration_cue->time > 0.0f) {
            if (mall_f_00_phone_vibration_cue->time > now)
                break;
            pad_vibration_play(0, 1.0f, mall_f_00_phone_vibration_cue->data);
            ++mall_f_00_phone_vibration_cue;
        }
    }
    switch (mall_f_00_cutscene_step) {
    case 0:
        mall_f_00_phone_vibration_cue = mall_f_00_phone_vibration_cues;
        ++mall_f_00_cutscene_step;
    case 1:
        if (offset <= 0x48000)
            ++mall_f_00_cutscene_step;
        break;
    case 2:
        if (offset >= 0x48000) {
            sound_stream_fade_out(!channel, 3);
            ++mall_f_00_cutscene_step;
        } else if (result) {
            sound_stream_fade_out(!channel, 3);
            ++mall_f_00_cutscene_step;
        }
        break;
    }
    if (result) {
        pad_vibration_stop(0);
        if (cutscene_was_skipped())
            sound_stream_play(0x2714, !channel, 1, 1.0f);
    }
    return result;
}

int mall_f_00_play_cutscene_05_gun(void)
{
    Vector first, second;
    Vector effect_vector, target;
    Matrix effect_matrix;
    Vector pose, effect_axis, position, playback;
    Matrix object_matrix;
    CameraHandle camera, alternate;
    Vector rotation;
    float elapsed = cutscene_get_frame();
    int active = event_play_cutscene(mall_f_00_gun_cutscene_record, mall_f_00_gun_cutscene_fades);
    Object *first_actor, *second_actor;

    switch (mall_f_00_cutscene_step) {
    case 0:
        mall_f_00_gun_scene_vibration_index = 0;
        mall_f_00_gun_scene_blood_index = 0;
        D_01f6fb98 = 0;
        mall_f_00_gun_scene_burst_count = 0;
        cutscene_subtitle_set_delay(-0.3f);
        ++mall_f_00_cutscene_step;
    case 1:
        if (global_flag_is_set(5)) {
            int slot = mall_f_00_gun_scene_blood_index;
            float time = mall_f_00_gun_scene_blood_frames[slot];

            if (time != 0.0f && !(elapsed < time)) {
                const Effect *effect;

                effect_vector = mall_f_00_gun_scene_emitter_direction;
                effect = &mall_f_00_gun_scene_blood_emitters[slot];
                character_get_joint_matrix(&effect_matrix, 0x1004, -1, 2);
                target.v[0] = effect_matrix.row[3].v[0];
                target.v[1] = -75.0f + effect_matrix.row[3].v[1];
                target.v[2] = effect_matrix.row[3].v[2];
                target.v[3] = 1.0f;
                effect_request_blood_emitter(&target, effect, effect->kind, 0, &effect_vector, effect->speed, effect->duration);
                ++mall_f_00_gun_scene_blood_index;
            }
            pose = mall_f_00_gun_scene_burst_position;
            if (!(elapsed < 672.0f) && mall_f_00_gun_scene_burst_count == 0) {
                effect_axis.v[0] = 0.6f;
                effect_axis.v[2] = -0.8f;
                effect_axis.v[1] = 0.0f;
                mall_f_00_blood_request(&pose, &effect_axis, 0, 0);
                ++mall_f_00_gun_scene_burst_count;
            } else if (!(elapsed < 708.0f) && mall_f_00_gun_scene_burst_count == 1) {
                effect_axis.v[0] = 0.267f;
                effect_axis.v[2] = -0.965f;
                effect_axis.v[1] = 0.0f;
                mall_f_00_blood_request(&pose, &effect_axis, 0, 0);
                ++mall_f_00_gun_scene_burst_count;
            }
            slot = mall_f_00_gun_scene_vibration_index;
            time = mall_f_00_gun_scene_vibration_frames[slot];
            if (time != 0.0f && !(elapsed < time)) {
                playback = mall_f_00_gun_scene_spray_direction;
                if (slot >= 7) {
                    if (slot >= 9)
                        pad_vibration_play(0, 1.0f, mall_f_00_gun_scene_late_vibration);
                    else
                        pad_vibration_play(0, 1.0f, mall_f_00_gun_scene_middle_vibration);
                } else {
                    pad_vibration_play(0, 1.0f, mall_f_00_gun_scene_shot_vibration);
                    event_handgun_get_muzzle_ray(&first, &second);
                    muzzle_flash_request_default(&first, &second, 1);
                    effect_add_gunshot_light(&first, &second, 1);
                    character_get_joint_matrix(&object_matrix, 0x202, -1, 11);
                    position.v[0] = object_matrix.row[3].v[0] - -60.000004f;
                    position.v[1] = object_matrix.row[3].v[1];
                    position.v[2] = -240.000015f + object_matrix.row[3].v[2];
                    position.v[3] = 1.0f;
                    position.v[1] += 200.0f;
                    mall_f_00_start_blood_spray(&position, &playback, 0, 0, 0, mall_f_00_gun_cutscene_id, elapsed);
                }
                ++mall_f_00_gun_scene_vibration_index;
            }
        }
        break;
    }

    first_actor = character_find(0x202, 0x11);
    second_actor = character_find(0x1004, 0x12);
    if (!active) {
        character_set_visible(first_actor, 0);
        character_set_visible(second_actor, 0);
    } else {
        rotation = mall_f_00_gun_scene_initial_rotation;
        character_set_visible(first_actor, 1);
        character_set_visible(second_actor, 1);

        event_get_locator_matrices(&camera, &alternate, 7);
        event_get_character_facing(0x202, 0, camera.matrix, &rotation);
        sh3_copy_quad(&first_actor->position, &camera.matrix->row[3]);
        sh3_copy_quad(&first_actor->rotation, &rotation);
        effect_request_blood_pool(&first_actor->position, first_actor, 0);

        event_get_locator_matrices(&camera, &alternate, 8);
        event_get_character_facing(0x1004, 0, camera.matrix, &rotation);
        sh3_copy_quad(&second_actor->position, &camera.matrix->row[3]);
        sh3_copy_quad(&second_actor->rotation, &rotation);

        event_flags_1504 |= 0x00800000u;
        event_flags_1504 |= 0x01000000u;
        screen_fade_start(5, 0.5f);
        pad_vibration_stop(0);
    }
    return active;
}

void mall_f_00_play_cutscene_14_douglas(void)
{
    if(!mall_f_00_cutscene_step){
        save_data_store_game(0);
        inventory_flag_supply_levels(1);
        screen_fade_start(2,0.0f);
        ++mall_f_00_cutscene_step;
    }
    if(event_play_faded_cutscene_lit(mall_f_00_douglas_cutscene_record,1,1)){
        mall_f_00_cutscene_step=0;
        event_flags_864&=~0x20000000u;
    } else event_flags_864|=0x20000000u;
}

int mall_f_00_take_mall_map(void)
{
    if(!((event_flags_96>>0x16)&1)){
        event_start_page_sounds(mall_f_00_mall_map_page_sounds);
        event_flags_96|=1u<<0x16;
        player_request_event_action(2);
    }
    if(!event_show_picture_with_message(0xb6,0x57)) return 0;
    {
        event_flags_96&=~(1u<<0x16);
        player_request_event_action(0);
    }
    return 1;
}

void mall_f_00_enter_room(void)
{
    extern unsigned event_flags_0[];
    int id;
    if (game_data_is_extra_available(5) && !CHECK(144)) SET(144);
    id = map_get_room();
    mall_f_00_cutscene_step = 0;
    mall_f_00_room_characters_are_placed = 0;
    switch (id) {
    case 1:
        if (!CHECK(2)) {
            screen_fade_start(2, 0.0f);
            inventory_remove_item(15);
            inventory_remove_item(17);
            inventory_remove_item(18);
            inventory_remove_item(19);
            inventory_remove_item(12);
            inventory_remove_item(10);
            inventory_remove_item(2);
            inventory_remove_item(20);
            inventory_set_item_in_use(31, 0);
            inventory_remove_item(31);
            inventory_equip_weapon(0);
            inventory_set_item_in_use(34, 0);
            inventory_remove_item(34);
            inventory_add_item(1);
            inventory_add_item(35);
            inventory_add_item(36);
            game_data_reset_items_and_score();
            SET(744);
            SET(1);
            SET(62);
            SET(94);
            save_data_store_game(0);
            mall_f_00_necklace_scene_is_started = 0;
        }
        break;
    case 7:
        if (!CHECK(5)) {
            inventory_add_item(10);
            inventory_equip_weapon(10);
        }
        SET(1527);
        SET(1528);
        break;
    case 3:
        SET(1520);
        SET(1519);
        break;
    }
}

void mall_f_00_place_aid_and_cpw(void)
{
    extern unsigned int event_flags_0;
    Matrix *models[4];
    int counts[4];
    Vector facing;
    Object *first, *second;
    int room;

    mall_f_00_room_characters_are_placed = 1;
    room = map_get_room();
    switch (room) {
    case 7:
    if ((event_flags_0 >> 5) & 1u) {
        facing = mall_f_00_placed_character_initial_rotation;
        first = character_find(0x202, 0x11);
        second = character_find(0x1004, 0x12);
        character_set_visible(first, 1);
        character_set_visible(second, 1);

        event_get_locator_matrices(models, counts, 7);
        event_get_character_facing(0x202, 0, models[0], &facing);
        sh3_transfer_quad(&models[0]->row[3], &first->position);
        sh3_transfer_quad(&facing, &first->rotation);
        effect_request_blood_pool(&first->position, first, 1);

        event_get_locator_matrices(models, counts, 8);
        event_get_character_facing(0x1004, 0, models[0], &facing);
        sh3_transfer_quad(&models[0]->row[3], &second->position);
        sh3_transfer_quad(&facing, &second->rotation);
    }
    break;
    }
}

void mall_f_00_update_room(void)
{
    extern unsigned event_flags_0;
    if (!mall_f_00_room_characters_are_placed) mall_f_00_place_aid_and_cpw();
    switch (map_get_room()) {
    case 4:
        if (((event_flags_128 >> 16) & 1) && !((event_flags_128 >> 17) & 1)) {
            event_set_map_part_flag(4);
            event_flags_1504 |= 1u << 18;
        } else {
            event_flags_1504 &= ~(1u << 18);
        }
        /* fall through */
    case 7:
        if ((event_flags_0 >> 5) & 1) event_set_map_part_flag(1);
        break;
    case 8:
        if (!((event_flags_96 >> 21) & 1)) event_set_map_part_flag(1);
        break;
    }
}

int mall_f_00_flag_107_event_empty(void) { return 0x1; }
