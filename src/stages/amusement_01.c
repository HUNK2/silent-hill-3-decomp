/* Stage file amusement_01. */

#include "character.h"
#include "vector.h"
#include "ps2-helpers/ee-distance-v1.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-matrix-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-rigid-v1.h"
#include "ps2-helpers/ee-store-v1.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "stages/amusement_01.h"
#include "game/camera/camera_control.h"
#include "game/camera/camera_modes.h"
#include "game/character/character_objects.h"
#include "game/character/event_actor_motion.h"
#include "game/cutscene/cutscene_play.h"
#include "game/effect/screen_fade.h"
#include "game/event/event_common.h"
#include "game/input/pad_manager.h"
#include "game/inventory/inventory.h"
#include "game/item/item_popup.h"
#include "game/lighting/shadow_volume.h"
#include "game/main/frame_time.h"
#include "game/main/game_timer.h"
#include "game/map/map_part_transform.h"
#include "game/map/room_lookup.h"
#include "game/menu/message_text.h"
#include "game/player/player_access.h"
#include "game/save/game_data.h"

#define CHECK(n) ((event_flags_0[(n) >> 5] >> ((n) & 31)) & 1)
#define SET(n) (event_flags_0[(n) >> 5] |= 1u << ((n) & 31))
#define CLEAR(n) (event_flags_0[(n) >> 5] &= ~(1u << ((n) & 31)))

typedef struct Vector2 Vector2;

/* Both camera outputs and all source vectors are 16-byte aligned. */
/* Stage room event identifiers and matrix handle fields are provisional. */

/* Camera-adjacent ride motion and trigger fields are inferred from the accesses. */
struct Vector2 {
    float lane[4];
};
typedef struct { float start, end; } Interval;
/* Provisional animation, position and sound control types. */
/* Provisional moving obstacle and timing fields. */
/* Requires the stage phase to be 0 or 1 and the actor to exist. */

typedef union { Vector2 position; __int128 aligned; } SoundPosition;

/* Provisional event, character, and cue types. */
typedef struct { float time; void *data; } Cue;
typedef struct { float m[4][4]; } MatrixView;
typedef struct { char pad[0x310]; MatrixView *matrix; } Part;

typedef union { Matrix *matrix; Vector alignment; } Handle;

extern void sceVu0UnitMatrix(MatrixView *);
extern void sceVu0RotMatrixY(MatrixView *, const MatrixView *, float);
extern Character *character_find(int, int);
extern int sound_se_play(int, float, float);
extern void sound_se_play_at(int, Vector *, float, float, int, int);
extern void sound_se_stop(int, int);
extern void sound_queued_stream_fade_out(int);
extern void sound_stream_play(int,int,int,float);
extern int sound_stream_is_stopped(int);
extern void area_sound_set_state(int);
extern int event_play_cutscene(void *, void *);
extern void event_get_locator_matrices(Handle *, Handle *, int);
extern int event_play_voiced_scene(int,int,void *);
extern void player_get_position(Vector *);
extern float math_wrap_angle(float);
extern float math_sin(float);
extern void math_matrix_rotate_x(Matrix *, const Matrix *, float);
extern void math_matrix_rotate_y(MatrixView *, const MatrixView *, float);
extern float math_random_float(void);
extern void math_matrix_multiply(MatrixView *, const MatrixView *, const MatrixView *);
extern void collision_add_dynamic_walls(const char *);
extern Part *background_node_find_by_type(int, int);
extern void camera_set_callback(void *, int, int);
extern void camera_get_position(void *);
extern void background_part_set_matrix(int, float *);
extern int background_part_copy_base_matrix(int, float *);
extern int background_part_get_original_matrix(int, float *);
extern void light_add_point_world(Vector *, Vector *, Vector *, int);
extern void light_add_local_fog(float *, float *, Vector2 *, int);
extern void character_set_visible(void *,int);
extern int character_is_animation_finished(Character *);
extern void battle_request_stage_attack(int, float *, float *, int);
extern int battle_is_character_dead(void *);
extern void battle_damage_player(int, const SoundPosition *, float);
extern unsigned event_flags_0[];
extern unsigned event_flags_64;
extern unsigned event_flags_864;
extern unsigned char amusement_01_flash_camera_callback_alt[];
extern unsigned char amusement_01_story_camera_callback_alt[];
extern char amusement_01_fog_camera_callback_alt[];
extern char amusement_01_mansion_welcome_subtitle_times[];
extern char amusement_01_murder_story_subtitle_times[];
extern char amusement_01_hanged_man_subtitle_times[];
extern char amusement_01_old_floor_warning_subtitle_times[];
extern char amusement_01_ceiling_apology_subtitle_times[];
extern char amusement_01_tour_farewell_subtitle_times[];
extern char amusement_01_false_exit_subtitle_times[];
extern const char amusement_01_room_220_walls[];
extern const char amusement_01_room_227_fall_guard_walls_a[];
extern const char amusement_01_room_227_fall_guard_walls_b[];
extern const char amusement_01_room_227_fall_guard_walls_c[];
extern const char amusement_01_room_227_fall_guard_walls_d[];
extern const char amusement_01_room_227_fall_guard_walls_e[];
extern const char amusement_01_room_227_walls[];
extern const char amusement_01_room_216_fall_guard_walls_a[];
extern const char amusement_01_room_216_fall_guard_walls_b[];
extern const char amusement_01_room_216_fall_guard_walls_c[];
extern const char amusement_01_room_216_fall_guard_walls_d[];
extern const char amusement_01_room_216_fall_guard_walls_e[];
extern const char amusement_01_room_216_fall_guard_walls_f[];
extern const char amusement_01_room_216_fall_guard_walls_g[];
extern const char amusement_01_room_216_fall_guard_walls_h[];
extern const char amusement_01_room_224_fall_guard_walls[];
extern const char amusement_01_room_224_before_walls[];
extern const char amusement_01_room_224_after_walls[];
extern const char amusement_01_room_225_fall_guard_walls[];
extern char amusement_01_ride_switch_vibration[];
extern char amusement_01_ride_intro_cutscene_record[];
extern char amusement_01_ride_intro_cutscene_fades[];
extern unsigned char amusement_01_claudia_talk_cutscene_record[];
extern unsigned char amusement_01_claudia_talk_cutscene_fades[];
extern Vector amusement_01_story_flash_position;
extern Vector amusement_01_story_flash_light_color;
extern Vector amusement_01_story_flash_light_range;
extern const Vector2 amusement_01_flash_camera_position;
extern const Vector amusement_01_story_camera_positions[];
extern float amusement_01_hanged_man_swing_angles[];
extern const Vector2 amusement_01_chasing_fog_path_room_222[];
extern const Vector2 amusement_01_chasing_fog_path_room_223[];
extern Vector2 amusement_01_chasing_fog_position;
extern float amusement_01_chasing_fog_color;
extern float amusement_01_chasing_fog_color_green;
extern float amusement_01_chasing_fog_range[];
extern float amusement_01_chasing_fog_near_level;
extern float amusement_01_fog_camera_start_position_z;
extern const Vector amusement_01_fog_camera_start_target;
extern float amusement_01_fog_camera_start_target_z;
extern const Vector amusement_01_fog_camera_position;
extern const Vector amusement_01_fog_camera_target;
extern char amusement_01_douglas_injured_cutscene_record[];
extern char amusement_01_douglas_injured_cutscene_fades[];
extern unsigned char amusement_01_douglas_revisit_cutscene_record[];
extern unsigned char amusement_01_douglas_revisit_cutscene_fades[];
extern char amusement_01_followup_cutscene_record[];
extern char amusement_01_followup_cutscene_fades[];
extern Cue amusement_01_ride_switch_vibration_cues[];
extern char amusement_01_ride_switch_cutscene_record[];
extern char amusement_01_ride_switch_cutscene_fades[];
extern unsigned amusement_01_room_enemy_ids[];
extern int amusement_01_part_shut_step;
extern int amusement_01_event_step;
extern int amusement_01_falling_ceiling_step;
extern float amusement_01_ride_intro_spin_speed;
extern float amusement_01_ride_intro_counter_spin_speed;
extern int amusement_01_murder_story_had_light;
extern int amusement_01_chasing_fog_step;
extern int amusement_01_chasing_fog_path_index;
extern const SoundPosition amusement_01_chasing_fog_hit_position;
extern int amusement_01_fog_camera_was_started;
extern float amusement_01_ride_angle;
extern float amusement_01_ride_counter_angle;
extern int amusement_01_room_actors_are_set_up;
extern int amusement_01_doll_photos_message;
extern int amusement_01_ride_switch_item_was_in_use;
extern Cue *amusement_01_ride_switch_next_vibration_cue;
extern float amusement_01_chasing_fog_stop_distance;
extern const Vector2 *amusement_01_chasing_fog_path;
extern float amusement_01_chasing_fog_speed_scale;
extern float amusement_01_chasing_fog_segment_angle;
extern Vector2 amusement_01_chasing_fog_segment_half;
extern Vector2 amusement_01_chasing_fog_segment_end;
extern Vector2 amusement_01_chasing_fog_segment_start;
extern float amusement_01_chasing_fog_angle_speed;
extern int amusement_01_ceiling_rise_sound_handle;
extern int amusement_01_hanged_man_swing_index;
extern int amusement_01_room_flash_frame;
extern int amusement_01_murder_story_sound_was_played;
extern float amusement_01_murder_story_seconds;
extern float amusement_01_ceiling_wait_seconds;
extern float amusement_01_ceiling_height_offset;

/* SH3_RODATA 0x01f74be0 */
void amusement_01_update_room(void)
{
    extern float amusement_01_part_swing_angle;
    extern unsigned event_flags_736;
    extern unsigned event_flags_768;
    extern int background_part_get_original_matrix(int, Matrix *);
    extern void background_part_set_matrix(int, const Matrix *);
    extern void sound_se_play_at(int, const Vector *, int, int, float, float);
    extern void sceVu0UnitMatrix(Matrix *);
    extern void math_matrix_rotate_y(Matrix *, const Matrix *, float);
    extern void math_matrix_multiply(Matrix *, const Matrix *, const Matrix *);
    Matrix camera, view;
    Handle first, second;
    Matrix rotation;

    if (!amusement_01_room_actors_are_set_up)
        amusement_01_setup_room_actors();
    switch ((short)map_get_room()) {
    case 0xd9:
    case 0xe4:
    case 0xe7:
        break;
    case 0xd8: {
        int allowed = player_is_fall_prevented();
        const char *path;
        if (allowed != 1)
            break;
        collision_add_dynamic_walls(path = amusement_01_room_216_fall_guard_walls_g);
            collision_add_dynamic_walls(amusement_01_room_216_fall_guard_walls_f);
            collision_add_dynamic_walls(amusement_01_room_216_fall_guard_walls_h);
            collision_add_dynamic_walls(amusement_01_room_216_fall_guard_walls_e);
            collision_add_dynamic_walls(amusement_01_room_216_fall_guard_walls_a);
            collision_add_dynamic_walls(amusement_01_room_216_fall_guard_walls_d);
            collision_add_dynamic_walls(amusement_01_room_216_fall_guard_walls_b);
            collision_add_dynamic_walls(amusement_01_room_216_fall_guard_walls_c);
        return;
    }
    case 0xda:
        if ((event_flags_64 >> 2) & 1u)
            break;
        if (!amusement_01_play_mansion_welcome())
            break;
        event_flags_64 |= 4u;
        break;
    case 0xdb:
        if ((event_flags_64 >> 3) & 1u)
            break;
        if (!amusement_01_play_murder_story())
            break;
        event_flags_64 |= 8u;
        break;
    case 0xdc:
        if (!((event_flags_64 >> 4) & 1u) && amusement_01_play_hanged_man_scene())
            event_flags_64 |= 0x10u;
        if ((event_flags_736 >> 24) & 1u)
            collision_add_dynamic_walls(amusement_01_room_220_walls);
        if (!(amusement_01_part_swing_angle <= -(frame_get_seconds() * 0.5f)) &&
            amusement_01_part_swing_angle < frame_get_seconds() * 0.5f) {
            background_part_get_original_matrix(2, &camera);
            sound_se_play_at(0x3bc9, &camera.row[3], 0, 0, 1.0f, 10000.0f);
        }
        amusement_01_part_swing_angle += frame_get_seconds();
        amusement_01_part_swing_angle = math_wrap_angle(amusement_01_part_swing_angle);
        background_part_rotate_z(2, math_sin(amusement_01_part_swing_angle) * 1.5f * 0.017453292f);
        break;
    case 0xdd:
        if ((event_flags_736 >> 25) & 1u) {
            if (!((event_flags_64 >> 6) & 1u))
                amusement_01_run_falling_ceiling();
        } else if (!((event_flags_64 >> 5) & 1u)) {
            if (amusement_01_play_old_floor_warning())
                event_flags_64 |= 0x20u;
        } else if (((event_flags_736 >> 26) & 1u) && !((event_flags_64 >> 7) & 1u) &&
                   amusement_01_play_tour_farewell()) {
            event_flags_64 |= 0x80u;
        }
        break;
    case 0xde:
        if (!((event_flags_64 >> 8) & 1u) && amusement_01_play_false_exit())
            event_flags_64 |= 0x100u;
        if (!((event_flags_736 >> 28) & 1u) && amusement_01_swing_part_shut())
            event_flags_736 |= 0x10000000u;
        if ((event_flags_768 >> 4) & 1u)
            amusement_01_update_chasing_fog();
        break;
    case 0xdf:
        if ((event_flags_768 >> 4) & 1u)
            amusement_01_update_chasing_fog();
        break;
    case 0xe0:
        if (!((event_flags_64 >> 26) & 1u)) {
            background_part_get_original_matrix(4, &view);
            view.row[3].v[1] += 2000.0f;
            background_part_set_matrix(4, &view);
        }
        if (player_is_fall_prevented() == 1)
            collision_add_dynamic_walls(amusement_01_room_224_fall_guard_walls);
        if (((event_flags_64 >> 26) & 1u))
            collision_add_dynamic_walls(amusement_01_room_224_after_walls);
        if (cutscene_get_id() != 0x3d) {
            if (((event_flags_64 >> 26) & 1u)) {
                event_set_map_part_flag(4);
            } else {
                unsigned flags = *(volatile unsigned *)&event_flags_736;
                int first = (flags >> 13) & 1u;
                if (first && ((flags >> 14) & 1u))
                    event_set_map_part_flag(2);
                else if (first)
                    event_set_map_part_flag(3);
                else if ((flags >> 14) & 1u)
                    event_set_map_part_flag(1);
            }
            if (((event_flags_64 >> 26) & 1u)) {
                background_part_rotate_y(1, 0.0f);
                background_part_rotate_y(2, 0.0f);
                background_part_rotate_y(3, 0.0f);
                background_part_rotate_y(4, 0.0f);
                background_part_rotate_y(5, 0.43633232f);
                sceVu0UnitMatrix(&rotation);
                math_matrix_rotate_x(&rotation, &rotation, 1.5707964f);
                math_matrix_rotate_y(&rotation, &rotation, 2.0769417f);
                event_get_locator_matrices(&first, &second, 14);
                sh3_copy_matrix4(&camera, first.matrix);
                camera.row[3].v[1] -= 540.0f;
                camera.row[3].v[0] -= 35.0f;
                math_matrix_multiply(&camera, &camera, &rotation);
                background_part_set_matrix(6, &camera);
            }
            if (!((event_flags_736 >> 16) & 1u)) {
                event_set_map_part_flag(5);
                collision_add_dynamic_walls(amusement_01_room_224_before_walls);
            } else {
                event_set_map_part_flag(15);
            }
        }
        break;
    case 0xe1:
        if (player_is_fall_prevented() == 1)
            collision_add_dynamic_walls(amusement_01_room_225_fall_guard_walls);
        break;
    case 0xe2:
        if (!((event_flags_736 >> 15) & 1u))
            event_set_map_part_flag(11);
        if (!((event_flags_736 >> 16) & 1u))
            event_set_map_part_flag(10);
        break;
    case 0xe3:
        if (((event_flags_64 >> 30) & 1u))
            amusement_01_spin_ride_default();
        if (player_is_fall_prevented() == 1) {
            collision_add_dynamic_walls(amusement_01_room_227_fall_guard_walls_a);
            collision_add_dynamic_walls(amusement_01_room_227_fall_guard_walls_b);
            collision_add_dynamic_walls(amusement_01_room_227_fall_guard_walls_c);
            collision_add_dynamic_walls(amusement_01_room_227_fall_guard_walls_d);
            collision_add_dynamic_walls(amusement_01_room_227_fall_guard_walls_e);
        }
        collision_add_dynamic_walls(amusement_01_room_227_walls);
        break;
    case 0xe5:
        if (!((event_flags_736 >> 17) & 1u))
            event_set_map_part_flag(8);
        if (!((event_flags_736 >> 18) & 1u))
            event_set_map_part_flag(9);
        break;
    case 0xe6:
        if ((event_flags_736 >> 20) & 1u)
            event_set_map_part_flag(6);
        if ((event_flags_736 >> 21) & 1u)
            event_set_map_part_flag(7);
        break;
    }
}

/* SH3_RODATA 0x01f74b80 */
void amusement_01_run_falling_ceiling(void)
{
    extern Character *character_find(int, int);
    extern int amusement_01_part_swing_angle;
    extern int sound_se_play(int, float, float);
    float matrix[16], top[4], bottom[4];
    int lower;
    Character *actor;
    switch (amusement_01_falling_ceiling_step) {
    case 0:
        amusement_01_ceiling_height_offset = 0.0f;
        amusement_01_falling_ceiling_step = 1;
        SET(748);
        amusement_01_cut_off_narration();
        sound_se_play(0x3bca, 1.0f, 0.0f);
    case 1:
        if (player_is_fall_prevented() != 1 && game_data_get_action_level() >= 3) lower = 1;
        else lower = 0;
        amusement_01_ceiling_height_offset += 150.0f * (9.8f * frame_get_seconds());
        background_part_copy_base_matrix(1, matrix);
        matrix[13] += amusement_01_ceiling_height_offset;
        if (matrix[13] > -1200.0f) {
            if (!lower) matrix[13] = -1200.0f;
            else matrix[13] = -1000.0f;
        }
        background_part_set_matrix(1, matrix);
        background_part_copy_base_matrix(2, matrix);
        matrix[13] += amusement_01_ceiling_height_offset;
        if (matrix[13] > -1200.0f) {
            if (lower) {
                matrix[13] = -1000.0f;
                amusement_01_falling_ceiling_step = 3;
                camera_set_shake_level(5);
                event_reset_voiced_scene();
            } else {
                matrix[13] = -1200.0f;
                amusement_01_falling_ceiling_step = 2;
                amusement_01_part_swing_angle = 0;
                amusement_01_ceiling_wait_seconds = 0.0f;
                camera_set_shake_level(5);
                event_reset_voiced_scene();
                amusement_01_play_ceiling_apology();
            }
        }
        background_part_set_matrix(2, matrix);
        break;
    case 3:
        actor = character_find(0x100, -1);
        top[0] = bottom[0] = actor->position.v[0];
        top[2] = bottom[2] = actor->position.v[2];
        top[1] = actor->position.v[1] - 250.0f;
        bottom[1] = actor->position.v[1];
        battle_request_stage_attack(0, top, bottom, 220);
        amusement_01_falling_ceiling_step = 4;
        CLEAR(748);
        message_reset_style();
        break;
    case 2:
        amusement_01_play_ceiling_apology();
        amusement_01_ceiling_wait_seconds += frame_get_seconds();
        if (amusement_01_ceiling_wait_seconds < 1.0f) break;
        camera_set_shake_level(0);
        amusement_01_falling_ceiling_step = 5;
        background_part_get_original_matrix(1, matrix);
        amusement_01_ceiling_height_offset = matrix[13];
        amusement_01_ceiling_rise_sound_handle = sound_se_play(0x3bcb, 1.0f, 0.0f);
    case 5:
        amusement_01_play_ceiling_apology();
        background_part_copy_base_matrix(1, matrix);
        matrix[13] += -250.0f * frame_get_seconds();
        if (matrix[13] < amusement_01_ceiling_height_offset) matrix[13] = amusement_01_ceiling_height_offset;
        background_part_set_matrix(1, matrix);
        background_part_copy_base_matrix(2, matrix);
        matrix[13] += -250.0f * frame_get_seconds();
        if (matrix[13] < amusement_01_ceiling_height_offset) {
            sound_se_stop(0x3bcb, amusement_01_ceiling_rise_sound_handle);
            matrix[13] = amusement_01_ceiling_height_offset;
            amusement_01_falling_ceiling_step = 6;
            amusement_01_part_swing_angle = 0;
            amusement_01_ceiling_wait_seconds = 0.0f;
        }
        background_part_set_matrix(2, matrix);
        break;
    case 6:
        if (amusement_01_play_ceiling_apology()) {
            amusement_01_falling_ceiling_step = 0;
            event_reset_voiced_scene();
            CLEAR(761);
            SET(70);
            SET(69);
            CLEAR(748);
        }
        break;
    }
}

int amusement_01_take_chain(void)
{
    extern unsigned event_flags_736;
    switch(amusement_01_event_step){
    case 0:
        amusement_01_event_step=1;
        item_popup_load(0x47);
    case 1:
        amusement_01_event_step=2;
        event_flags_736|=0x10000;
        inventory_add_item(0x47);
        sound_se_play(0x2b21, 1.0f, 0.0f);
        item_popup_show(0x47,0.2f);
    case 2:
        if(!event_show_message(0xc1)) return 0;
        item_popup_hide(0.2f);
        amusement_01_event_step=3;
    case 3:
        player_request_event_action(0);
        amusement_01_event_step=0;
        break;
    }
    return 1;
}

int amusement_01_play_ride_intro(void)
{
    int result;
    switch (amusement_01_event_step) {
    case 0:
        screen_fade_start(2,0.8f);
        amusement_01_ride_intro_spin_speed=45.0f;
        amusement_01_ride_intro_counter_spin_speed=150.0f;
        ++amusement_01_event_step;
        break;
    }
    result=event_play_cutscene(amusement_01_ride_intro_cutscene_record, amusement_01_ride_intro_cutscene_fades);
    amusement_01_spin_ride(amusement_01_ride_intro_spin_speed,amusement_01_ride_intro_counter_spin_speed);
    switch (amusement_01_event_step) {
    case 1:
        if (cutscene_get_frame() > 438.0f) {
            amusement_01_ride_intro_spin_speed = 50.0f;
            amusement_01_ride_intro_counter_spin_speed = 100.0f;
            ++amusement_01_event_step;
        }
        break;
    }
    if(result) amusement_01_event_step=0;
    return result;
}

void amusement_01_play_claudia_talk(void)
{
    extern int event_play_cutscene(void *, void *);
    event_play_cutscene(amusement_01_claudia_talk_cutscene_record, amusement_01_claudia_talk_cutscene_fades);
}

int amusement_01_play_mansion_welcome(void)
{
    extern unsigned event_flags_736;
    int result;
    event_flags_736 |= 0x1000;
    result=event_play_voiced_scene(0xc,0x32,amusement_01_mansion_welcome_subtitle_times);
    if(result){
        event_reset_voiced_scene();
        event_flags_736 &= ~0x1000u;
    }
    return result;
}

int amusement_01_play_murder_story(void)
{
    extern float amusement_01_story_flash_intervals[][2];
    Vector point = amusement_01_story_flash_position;
    int done, i;
    switch (amusement_01_event_step) {
    case 0:
        amusement_01_murder_story_seconds = 0.0f;
        amusement_01_murder_story_sound_was_played = 0;
        SET(748);
        amusement_01_murder_story_had_light = inventory_has_light();
        CLEAR(799);
        amusement_01_event_step++;
    case 1:
        event_play_voiced_scene(13, 55, amusement_01_murder_story_subtitle_times);
        amusement_01_murder_story_seconds += frame_get_seconds();
        if (amusement_01_murder_story_seconds < 14.5f) return 0;
        amusement_01_start_story_camera();
        amusement_01_next_story_shot();
        amusement_01_event_step++;
    case 2:
        event_play_voiced_scene(13, 55, amusement_01_murder_story_subtitle_times);
        amusement_01_murder_story_seconds += frame_get_seconds();
        if (amusement_01_murder_story_seconds < 31.0f) return 0;
        amusement_01_next_story_shot();
        amusement_01_event_step++;
    case 3:
        event_play_voiced_scene(13, 55, amusement_01_murder_story_subtitle_times);
        amusement_01_murder_story_seconds += frame_get_seconds();
        if (amusement_01_murder_story_seconds < 48.0f) return 0;
        amusement_01_murder_story_seconds = 0.0f;
        amusement_01_event_step++;
    case 4:
        done = event_play_voiced_scene(13, 55, amusement_01_murder_story_subtitle_times);
        amusement_01_murder_story_seconds += frame_get_seconds();
        for (i = 0; 0.0f != amusement_01_story_flash_intervals[i][0]; i++) {
            if (amusement_01_story_flash_intervals[i][0] <= amusement_01_murder_story_seconds && amusement_01_story_flash_intervals[i][1] > amusement_01_murder_story_seconds) {
                Vector a = amusement_01_story_flash_light_color;
                Vector b = amusement_01_story_flash_light_range;
                event_set_map_part_flag(1);
                inventory_set_flashlight_suppress(1);
                light_add_point_world(&a, &b, &point, 0x200);
                SET(799);
                break;
            }
            CLEAR(799);
            inventory_set_flashlight_suppress(0);
        }
        if (!amusement_01_murder_story_sound_was_played && amusement_01_murder_story_seconds >= amusement_01_story_flash_intervals[0][0]) {
            sound_se_play_at(0x3bc8, &point, 1.0f, 10000.0f, 0, 0);
            amusement_01_murder_story_sound_was_played = 1;
        }
        if (!done) return 0;
        event_clear_map_part_flag(1);
        inventory_set_flashlight_suppress(0);
        amusement_01_event_step = 0;
        CLEAR(799);
        CLEAR(748);
        camera_end_callback(0);
        event_reset_voiced_scene();
        break;
    }
    return 1;
}

void amusement_01_start_flash_camera(void)
{
    extern int amusement_01_story_camera_shot;
    camera_set_callback(amusement_01_flash_camera_callback_alt, 0x5a, 1);
    amusement_01_story_camera_shot = 0;
}

/* The vector arguments and static vectors are 16-byte aligned. */
void amusement_01_flash_camera_callback(Vector2 *first, int *firstFlag, Vector2 *second, int *secondFlag, int *thirdFlag)
{
    extern const Vector2 amusement_01_story_camera_fixed_target;
    sh3_copy_quad(first, &amusement_01_flash_camera_position);
    *firstFlag = 1;
    sh3_copy_quad(second, &amusement_01_story_camera_fixed_target);
    *secondFlag = 0;
    *thirdFlag = 0;
}

void amusement_01_start_story_camera(void)
{
    extern int amusement_01_story_camera_shot;
    camera_set_callback(amusement_01_story_camera_callback_alt, 0xf423f, 1);
    amusement_01_story_camera_shot = 0;
}

void amusement_01_story_camera_callback(Vector *first, int *firstValid, Vector *second,
                  int *secondValid, int *extra)
{
    extern volatile int amusement_01_story_camera_shot;
    extern const Vector amusement_01_story_camera_fixed_target;
    Vector location;

    player_get_position(&location);
    location.v[1] += -700.0f;
    sh3_transfer_quad(&amusement_01_story_camera_positions[amusement_01_story_camera_shot], first);
    *firstValid = 1;

    if (amusement_01_story_camera_shot != 2)
        sh3_transfer_quad(&location, second);
    else
        sh3_transfer_quad(&amusement_01_story_camera_fixed_target, second);

    *secondValid = 1;
    *extra = 0;
}

void amusement_01_next_story_shot(void)
{
    extern int amusement_01_story_camera_shot;
    int value0;

    value0 = amusement_01_story_camera_shot;
    amusement_01_story_camera_shot = (value0 + 1);
}

int amusement_01_play_room_flash(void)
{
    extern Interval amusement_01_story_flash_intervals[];
    int done = 0;
    int i;
    switch (amusement_01_event_step) {
    case 0:
        amusement_01_start_flash_camera();
        amusement_01_room_flash_frame = 0;
        ++amusement_01_event_step;
        /* fall through */
    case 1:
        for (i = 0; amusement_01_story_flash_intervals[i].start != 0.0f; ++i) {
            if (amusement_01_story_flash_intervals[i].start <= amusement_01_room_flash_frame && amusement_01_story_flash_intervals[i].end > amusement_01_room_flash_frame)
                event_set_map_part_flag(1);
        }
        ++amusement_01_room_flash_frame;
        if (amusement_01_room_flash_frame < 90) break;
        /* fall through */
    case 2:
        amusement_01_event_step = 0;
        done = 1;
        break;
    }
    return done;
}

int amusement_01_play_hanged_man_scene(void)
{
    extern void character_set_visible(Character *, int);
    extern void sound_se_play_at(int, float *, float, float, int, int);
    int done = 0;
    Character *actor = character_find(0x1043, 0x171);
    switch (amusement_01_event_step) {
    case 0:
        character_set_visible(actor, 1);
        amusement_01_event_step++;
        event_actor_play_animation(actor, 0x271f, 0);
        actor->rotation.v[1] = 3.14159265f;
        background_part_rotate_z(1, 0.0f);
        actor->position.v[0] = 18750.0f;
        actor->position.v[2] = 101000.0f;
        amusement_01_hanged_man_swing_index = 0;
    case 1:
        if (!CHECK(760)) break;
        SET(748);
        event_actor_play_animation(actor, 0x2720, 0);
        game_timer_start();
        amusement_01_event_step++;
    case 2:
        if (!game_timer_has_passed(0.2f)) break;
        sound_se_play_at(0x3bc7, actor->position.v, 1.0f, 10000.0f, 0, 0);
        amusement_01_event_step++;
    case 3:
        if (0.0f != amusement_01_hanged_man_swing_angles[amusement_01_hanged_man_swing_index]) {
            background_part_rotate_z(1, 0.017453292f * amusement_01_hanged_man_swing_angles[amusement_01_hanged_man_swing_index]);
            amusement_01_hanged_man_swing_index++;
        }
        if (!character_is_animation_finished(actor)) break;
        event_actor_play_animation(actor, 0x2721, 0);
        game_timer_start();
        amusement_01_event_step++;
    case 4:
        if (game_timer_has_passed(1.5f)) amusement_01_event_step++;
        break;
    default:
        done = event_play_voiced_scene(14, 69, amusement_01_hanged_man_subtitle_times);
        if (done) {
            CLEAR(748);
            event_reset_voiced_scene();
            amusement_01_event_step = 0;
        }
        break;
    }
    return done;
}

int amusement_01_play_old_floor_warning(void)
{
    extern unsigned event_flags_736;
    int result;
    event_flags_736 |= 0x1000;
    result=event_play_voiced_scene(0xf,0x52,amusement_01_old_floor_warning_subtitle_times);
    if(result){
        event_reset_voiced_scene();
        event_flags_736 &= ~0x1000u;
    }
    return result;
}

int amusement_01_play_ceiling_apology(void)
{
    extern unsigned event_flags_736;
    int result;
    event_flags_736 |= 0x1000;
    result=event_play_voiced_scene(0x10,0x56,amusement_01_ceiling_apology_subtitle_times);
    if(result){
        event_reset_voiced_scene();
        event_flags_736 &= ~0x1000u;
    }
    return result;
}

int amusement_01_play_tour_farewell(void)
{
    extern unsigned event_flags_736;
    int result;
    event_flags_736 |= 0x1000;
    result=event_play_voiced_scene(0x11,0x5a,amusement_01_tour_farewell_subtitle_times);
    if(result){
        event_reset_voiced_scene();
        event_flags_736 &= ~0x1000u;
    }
    return result;
}

int amusement_01_play_false_exit(void)
{
    extern unsigned event_flags_736;
    int result;
    event_flags_736 |= 0x1000;
    result=event_play_voiced_scene(0x12,0x5f,amusement_01_false_exit_subtitle_times);
    if(result){
        event_reset_voiced_scene();
        event_flags_736 &= ~0x1000u;
    }
    return result;
}

int amusement_01_swing_part_shut(void)
{
    extern unsigned event_flags_736;
    extern float amusement_01_part_swing_angle;
    switch (amusement_01_part_shut_step) {
    case 0:
        background_part_rotate_y(11, 1.5707964f);
        ++amusement_01_part_shut_step;
        amusement_01_part_swing_angle = 1.5707964f;
        /* Fall through. */
    case 1:
        if (!((event_flags_736 >> 27) & 1))
            break;
        ++amusement_01_part_shut_step;
        /* Fall through. */
    case 2:
        amusement_01_part_swing_angle += 3.0f * frame_get_seconds();
        if (amusement_01_part_swing_angle < -0.7853982f && amusement_01_part_swing_angle >= -1.5707964f) {
            amusement_01_part_swing_angle = -1.5707964f;
            ++amusement_01_part_shut_step;
        }
        amusement_01_part_swing_angle = math_wrap_angle(amusement_01_part_swing_angle);
        background_part_rotate_y(11, 0.017453292f * (45.0f + 45.0f * math_sin(amusement_01_part_swing_angle)));
        break;
    case 3:
        amusement_01_part_shut_step = 0;
        return 1;
    }
    return 0;
}

int amusement_01_update_chasing_fog(void)
{
    extern unsigned int event_flags_768;
    extern unsigned int event_flags_736;
    extern Character *character_find(int, int);
    SoundPosition sound = amusement_01_chasing_fog_hit_position;
    Character *actor;
    int i, offset;

    switch (amusement_01_chasing_fog_step) {
    case 0: {
        int difficulty;
        const Vector2 *pair, *table;
        int point;
        amusement_01_chasing_fog_path_index = 0;
        amusement_01_fog_camera_was_started = 0;
        if (map_get_room() == 0xde)
            amusement_01_chasing_fog_path = amusement_01_chasing_fog_path_room_222;
        else
            amusement_01_chasing_fog_path = amusement_01_chasing_fog_path_room_223;

        difficulty = (unsigned char)game_data_get_action_level();
        switch (difficulty) {
        case 1:
            amusement_01_chasing_fog_angle_speed = 55.0f;
            amusement_01_chasing_fog_stop_distance = 260.0f;
            break;
        case 2:
            amusement_01_chasing_fog_angle_speed = 62.0f;
            amusement_01_chasing_fog_stop_distance = 300.0f;
            break;
        default:
            if (difficulty >= 3) {
                int extra = difficulty - 3;
                float lift = (float)extra;
                float sweep = (float)(2 * extra);
                amusement_01_chasing_fog_angle_speed = 75.0f + sweep;
                amusement_01_chasing_fog_stop_distance = 300.0f + 10.0f * lift;
            } else {
                amusement_01_chasing_fog_angle_speed = 55.0f;
                amusement_01_chasing_fog_stop_distance = 260.0f;
            }
            break;
        }

        table = *(const Vector2 *volatile *)&amusement_01_chasing_fog_path;
        point = *&amusement_01_chasing_fog_path_index;
        pair = table + point;
        amusement_01_chasing_fog_segment_start = pair[0];
        amusement_01_chasing_fog_segment_end = pair[1];
        amusement_01_chasing_fog_step = 1;
        break;
    }

    case 1: {
        const Vector2 *table = *(const Vector2 *volatile *)&amusement_01_chasing_fog_path;

        const Vector2 *pair = table + *&amusement_01_chasing_fog_path_index;
        amusement_01_chasing_fog_segment_start = pair[0];
        amusement_01_chasing_fog_segment_end = pair[1];
        amusement_01_chasing_fog_segment_angle = -1.5707964f;
        amusement_01_chasing_fog_step = 2;
        amusement_01_chasing_fog_segment_half.lane[0] = (amusement_01_chasing_fog_segment_end.lane[0] - amusement_01_chasing_fog_segment_start.lane[0]) / 2.0f;
        amusement_01_chasing_fog_segment_half.lane[1] = (amusement_01_chasing_fog_segment_end.lane[1] - amusement_01_chasing_fog_segment_start.lane[1]) / 2.0f;
        amusement_01_chasing_fog_segment_half.lane[2] = (amusement_01_chasing_fog_segment_end.lane[2] - amusement_01_chasing_fog_segment_start.lane[2]) / 2.0f;
        /* First frame of the movement phase falls through. */
    }

    case 2: {
        float distance;

        actor = character_find(0x100, -1);
        for (i = 0, offset = 0; i < 3; ++i, offset += sizeof(float)) {
            float delta = *(float *)((char *)amusement_01_chasing_fog_segment_half.lane + offset);
            *(float *)((char *)amusement_01_chasing_fog_position.lane + offset) =
                *(float *)((char *)amusement_01_chasing_fog_segment_start.lane + offset) +
                (delta + delta * math_sin(amusement_01_chasing_fog_segment_angle));
        }

        if (!(sh3_distance3(amusement_01_chasing_fog_position.lane, (*(Vector2 *)&actor->position).lane) < 2250.0f))
            amusement_01_chasing_fog_speed_scale = 0.5f * (sh3_distance3(amusement_01_chasing_fog_position.lane, (*(Vector2 *)&actor->position).lane) / 500.0f);
        else if (!(sh3_distance3(amusement_01_chasing_fog_position.lane, (*(Vector2 *)&actor->position).lane) < 1500.0f))
            amusement_01_chasing_fog_speed_scale = 0.3333f * (sh3_distance3(amusement_01_chasing_fog_position.lane, (*(Vector2 *)&actor->position).lane) / 500.0f);
        else
            amusement_01_chasing_fog_speed_scale = 1.0f;

        if (!(sh3_fpu_distance_xz(amusement_01_chasing_fog_position.lane, (*(Vector2 *)&actor->position).lane) < amusement_01_chasing_fog_stop_distance)) {
            if (!((event_flags_768 >> 5) & 1u) || amusement_01_chasing_fog_path_index != 6) {
                float speed = amusement_01_chasing_fog_angle_speed * math_random_float();
                float delta = speed * frame_get_seconds();
                amusement_01_chasing_fog_segment_angle += amusement_01_chasing_fog_speed_scale * (0.017453292f * delta);
                amusement_01_chasing_fog_segment_angle = math_wrap_angle(amusement_01_chasing_fog_segment_angle);
            }
        }
        for (offset = 0, i = 0; offset < 3; ++offset, i += sizeof(float)) {
            float delta = *(float *)((char *)amusement_01_chasing_fog_segment_half.lane + i);
            *(float *)((char *)amusement_01_chasing_fog_position.lane + i) =
                *(float *)((char *)amusement_01_chasing_fog_segment_start.lane + i) +
                (delta + delta * math_sin(amusement_01_chasing_fog_segment_angle));
        }

        if (!((event_flags_736 >> 28) & 1u) && !player_is_dead() &&
            !((*(Vector2 *)&actor->position).lane[0] < 59605.0f) && (*(Vector2 *)&actor->position).lane[0] <= 60425.0f &&
            (*(Vector2 *)&actor->position).lane[2] <= 102750.0f && !((*(Vector2 *)&actor->position).lane[2] < 100000.0f)) {
            amusement_01_chasing_fog_color = 0.0f;
            amusement_01_chasing_fog_near_level = 255.0f;
            amusement_01_chasing_fog_color_green = 0.0f;
            light_add_local_fog(&amusement_01_chasing_fog_color, amusement_01_chasing_fog_range, &amusement_01_chasing_fog_position, 0);
            if (!amusement_01_fog_camera_was_started) {
                amusement_01_start_fog_camera();
                amusement_01_fog_camera_was_started = 1;
            }
        } else {
            if (amusement_01_fog_camera_was_started)
                camera_end_callback(1);

            if (0.0f != amusement_01_chasing_fog_near_level) {
                float alpha = amusement_01_chasing_fog_near_level - 1.0f;
                amusement_01_chasing_fog_near_level = alpha;
                if (alpha < 0.0f)
                    amusement_01_chasing_fog_near_level = 0.0f;
            }
            if (1.7f != amusement_01_chasing_fog_color) {
                amusement_01_chasing_fog_color += 0.11333334f;
                if (!(amusement_01_chasing_fog_color <= 1.7f))
                    amusement_01_chasing_fog_color = 1.7f;
            }
            if (0.3f != amusement_01_chasing_fog_color_green) {
                amusement_01_chasing_fog_color_green += 0.020000001f;
                if (!(amusement_01_chasing_fog_color_green <= 0.3f))
                    amusement_01_chasing_fog_color_green = 0.3f;
            }
            light_add_local_fog(&amusement_01_chasing_fog_color, amusement_01_chasing_fog_range, &amusement_01_chasing_fog_position, 0);
        }

        if (((event_flags_768 >> 5) & 1u) && amusement_01_chasing_fog_path_index == 6) {
            battle_damage_player(0xdd, &sound, 1.0f);
        } else if (sh3_fpu_distance_xz(amusement_01_chasing_fog_position.lane, (*(Vector2 *)&actor->position).lane) <= 250.0f) {
            battle_damage_player(0xdd, &sound, 1.0f);
        } else if (sh3_fpu_distance_xz(amusement_01_chasing_fog_position.lane, (*(Vector2 *)&actor->position).lane) <= 1400.0f) {
            distance = sh3_fpu_distance_xz(amusement_01_chasing_fog_position.lane, (*(Vector2 *)&actor->position).lane);
            battle_damage_player(0xdd, &sound, 0.0001f * (1400.0f - distance));
        }

        if (player_is_dead()) {
            event_flags_736 &= ~0x1000u;
            message_reset_style();
        }
        if (!(amusement_01_chasing_fog_segment_angle < 1.5707964f)) {
            ++amusement_01_chasing_fog_path_index;
            if (0.0f == amusement_01_chasing_fog_path[amusement_01_chasing_fog_path_index + 1].lane[0])
                amusement_01_chasing_fog_step = 0;
            else
                amusement_01_chasing_fog_step = 1;
        }
        break;
    }
    }

    return 0;
}

void amusement_01_start_fog_camera(void)
{
    extern char amusement_01_fog_camera_start_position[];
    extern int amusement_01_fog_camera_hold_frames;
    camera_get_position(amusement_01_fog_camera_start_position);
    amusement_01_fog_camera_start_target_z=amusement_01_fog_camera_start_position_z+409.5760192871094f;
    camera_set_callback(amusement_01_fog_camera_callback_alt,999999,0);
    amusement_01_fog_camera_hold_frames=2;
}

void amusement_01_fog_camera_callback(Vector *eye, int *eyeSet, Vector *target, int *targetSet, int *mode)
{
    extern const Vector amusement_01_fog_camera_start_position;
    extern volatile int amusement_01_fog_camera_hold_frames;
    Vector localEye = amusement_01_fog_camera_position;
    Vector localTarget = amusement_01_fog_camera_target;
    if (amusement_01_fog_camera_hold_frames != 0) {
        sh3_copy_quad(eye, &amusement_01_fog_camera_start_position);
        *eyeSet = 0;
        sh3_copy_quad(target, &amusement_01_fog_camera_start_target);
        *targetSet = 0;
        *mode = 0;
        --amusement_01_fog_camera_hold_frames;
    } else {
        sh3_copy_quad(eye, &localEye);
        *eyeSet = 1;
        sh3_copy_quad(target, &localTarget);
        *targetSet = 1;
        *mode = 0;
    }
}

int amusement_01_play_douglas_injured(void)
{
    extern float *character_find(int,int);
    int result=event_play_cutscene(amusement_01_douglas_injured_cutscene_record, amusement_01_douglas_injured_cutscene_fades);
    float *p=character_find(0x104,0x178);
    if (result) {
        if(game_timer_has_passed(2.0f)){
            p[8]=-59676.0f;
            p[9]=-8.410799980f;
            p[10]=58407.0f;
            p[13]=3.141592741f;
            character_set_visible(p,1);
            screen_fade_start(5,0.5f);
            area_sound_set_state(10);
            return 1;
        }
    } else {
        game_timer_start();
        character_set_visible(p, 0);
    }
    return 0;
}

int amusement_01_play_douglas_revisit(void)
{
    extern Character *character_find(short, short);
    extern void character_set_visible(Character *, int);
    int done;
    Character *actor;
    done = event_play_cutscene(amusement_01_douglas_revisit_cutscene_record, amusement_01_douglas_revisit_cutscene_fades);
    switch (amusement_01_event_step) {
    case 0:
        screen_fade_start(3, 0.5f);
        ++amusement_01_event_step;
        /* fall through */
    case 1:
        actor = character_find(0x104, 0x178);
        break;
    }
    if (done) {
        actor->position.v[0] = -59676.0f;
        actor->position.v[1] = -8.4108f;
        actor->position.v[2] = 58407.0f;
        actor->rotation.v[1] = 3.1415927f;
        character_set_visible(actor, 1);
        screen_fade_start(5, 0.5f);
        amusement_01_event_step = 0;
    } else {
        character_set_visible(actor, 0);
    }
    return done;
}

int amusement_01_play_followup_scene(void)
{
    int complete=0;
    switch(amusement_01_event_step){
    case 0:
        if(!event_play_cutscene(amusement_01_followup_cutscene_record, amusement_01_followup_cutscene_fades)) break;
        ++amusement_01_event_step;
    case 1:
        if(sound_stream_is_stopped(2)) complete=1;
        break;
    }
    if(complete){
        sound_stream_play(0x273a,3,1,1.0f);
        screen_fade_start(5,0.5f);
        amusement_01_event_step=0;
        event_flags_864&=~0x20000000u;
    }
    return complete;
}

int amusement_01_turn_on_ride_switch(void)
{
    extern void *character_find(int, int);
    void *actor = character_find(0x100, -1);
    int done;
    float frame;
    switch (amusement_01_event_step) {
    case 0:
        player_request_event_action(2);
        amusement_01_event_step++;
    case 1:
        if (!event_show_message(0x95)) return 0;
        if (event_get_message_choice() == 1) {
            player_request_event_action(0);
            amusement_01_event_step = 0;
            return 1;
        }
        amusement_01_ride_switch_next_vibration_cue = amusement_01_ride_switch_vibration_cues;
        event_reset_message();
        screen_fade_start(3, 0.5f);
        amusement_01_ride_switch_item_was_in_use = inventory_is_item_in_use(34);
        amusement_01_event_step = 2;
    case 2:
        if (!screen_fade_get_state(2)) return 0;
        character_set_visible(actor, 0);
        amusement_01_event_step = 3;
    case 3:
        done = event_play_cutscene(amusement_01_ride_switch_cutscene_record, amusement_01_ride_switch_cutscene_fades);
        frame = cutscene_get_frame();
        if (frame >= 10.0f) pad_vibration_play(0, 1.0f, amusement_01_ride_switch_vibration);
        if (amusement_01_ride_switch_next_vibration_cue->time > 0.0f && amusement_01_ride_switch_next_vibration_cue->time <= frame) {
            pad_vibration_play(0, 1.0f, amusement_01_ride_switch_next_vibration_cue->data);
            ++amusement_01_ride_switch_next_vibration_cue;
        }
        if (!done) return 0;
        screen_fade_start(5, 0.5f);
        inventory_set_item_in_use(34, amusement_01_ride_switch_item_was_in_use);
        amusement_01_event_step++;
    case 4:
        player_request_event_action(0);
        pad_vibration_stop(0);
        character_set_visible(actor, 1);
        amusement_01_event_step = 0;
        SET(90);
        break;
    }
    return 1;
}

int amusement_01_attach_chain_to_door(void)
{
    extern unsigned event_flags_736;
    extern unsigned event_flags_768;
    switch(amusement_01_event_step){
    case 0:
        player_request_event_action(2);
        event_flags_736|=0x2000;
        if((event_flags_736>>14)&1){
            inventory_consume_item(0x47);
            amusement_01_event_step=3;
            return 0;
        }
        ++amusement_01_event_step;
    case 1:
        ++amusement_01_event_step;
    case 2:
        if(!event_show_message(0xc2)) return 0;
        amusement_01_event_step=0;
        break;
    case 3:
        if(!event_show_message(0xc4)) return 0;
        amusement_01_event_step=0;
        event_flags_768|=0x40000000;
        break;
    }
    player_request_event_action(0);
    return 1;
}

int amusement_01_attach_chain_to_column(void)
{
    extern unsigned event_flags_736;
    extern unsigned event_flags_768;
    switch(amusement_01_event_step){
    case 0:
        player_request_event_action(2);
        event_flags_736|=0x4000;
        if((event_flags_736>>13)&1){
            inventory_consume_item(0x47);
            amusement_01_event_step=3;
            return 0;
        }
        ++amusement_01_event_step;
    case 1:
        ++amusement_01_event_step;
    case 2:
        if(!event_show_message(0xc3)) return 0;
        amusement_01_event_step=0;
        break;
    case 3:
        if(!event_show_message(0xc5)) return 0;
        amusement_01_event_step=0;
        event_flags_768|=0x40000000;
        break;
    }
    player_request_event_action(0);
    return 1;
}

int amusement_01_take_red_shoe(void)
{
    extern unsigned event_flags_736;
    switch(amusement_01_event_step){
    case 0:
        player_request_event_action(5);
        amusement_01_event_step=1;
        item_popup_load(0x46);
    case 1:
        if(!player_is_event_action_done()) return 0;
        amusement_01_event_step=2;
        event_flags_736|=0x8000;
        inventory_add_item(0x46);
        sound_se_play(0x2b21, 1.0f, 0.0f);
        item_popup_show(0x46,0.2f);
    case 2:
        if(!event_show_message(0xbf)) return 0;
        player_request_event_action(6);
        item_popup_hide(0.2f);
        amusement_01_event_step=3;
    case 3:
        if(!player_is_event_action_done()) return 0;
        player_request_event_action(0);
        amusement_01_event_step=0;
        break;
    }
    return 1;
}

static inline void sendSound(int id, float volume, float pan)
{
    sound_se_play(id, volume, pan);
}
static inline void playSound(int id)
{
    sendSound(id, 1.0f, 0.0f);
}
int amusement_01_read_douglas_notebook(void)
{
    switch(amusement_01_event_step){
    case 0:
        player_request_event_action(2);
        screen_fade_start(3,0.8f);
        amusement_01_event_step=1;
    case 1:
        if(!screen_fade_get_state(2)) return 0;
        playSound(0x3bc4);
        amusement_01_event_step=2;
        screen_fade_start(5,0.8f);
    case 2:
        if(!event_show_picture_with_message(0x4a,0xa1)) return 0;
        amusement_01_event_step=3;
        screen_fade_start(5,0.8f);
    case 3:
        if(!screen_fade_get_state(4)) return 0;
        player_request_event_action(0);
        break;
    }
    amusement_01_event_step=0;
    return 1;
}

int amusement_01_examine_doll_photos(void)
{
    extern unsigned event_flags_736;
    switch (amusement_01_event_step) {
    case 0:
        player_request_event_action(5);
        amusement_01_event_step = 1;
        amusement_01_doll_photos_message = -1;
        if ((unsigned char)game_data_get_riddle_level() < 2) amusement_01_doll_photos_message = 0xa8;
        /* fall through */
    case 1:
        if (!player_is_event_action_done()) return 0;
        if ((event_flags_736 >> 22) & 1) {
            screen_fade_start(3, 0.8f);
            amusement_01_event_step = 3;
            return 0;
        }
        amusement_01_event_step = 2;
        /* fall through */
    case 2:
        if (!event_show_message(0xa7)) return 0;
        event_reset_message();
        screen_fade_start(3, 0.8f);
        amusement_01_event_step = 3;
        /* fall through */
    case 3:
        if (!event_show_picture_with_message(0x4b, amusement_01_doll_photos_message)) return 0;
        screen_fade_start(5, 0.8f);
        player_request_event_action(6);
        amusement_01_event_step = 4;
        /* fall through */
    case 4:
        if (!player_is_event_action_done()) return 0;
        player_request_event_action(0);
        amusement_01_event_step = 0;
        break;
    }
    return 1;
}

int amusement_01_place_doll_head(void)
{
    extern unsigned event_flags_736;
    switch(amusement_01_event_step){
    case 0:
        player_request_event_action(2);
        event_flags_736|=0x100000;
        sound_se_play(0x3bc5, 1.0f, 0.0f);
        if((event_flags_736>>21)&1) sound_se_play(0x4a3b, 1.0f, 0.0f);
        ++amusement_01_event_step;
    case 1:
        if(!event_show_message(0xc8)) return 0;
        event_reset_message();
        player_request_event_action(0);
        amusement_01_event_step=0;
        break;
    }
    return 1;
}

int amusement_01_place_red_shoe(void)
{
    extern unsigned event_flags_736;
    switch(amusement_01_event_step){
    case 0:
        player_request_event_action(2);
        event_flags_736|=0x200000;
        sound_se_play(0x3bc5, 1.0f, 0.0f);
        if((event_flags_736>>20)&1) sound_se_play(0x4a3b, 1.0f, 0.0f);
        ++amusement_01_event_step;
    case 1:
        if(!event_show_message(0xc0)) return 0;
        event_reset_message();
        player_request_event_action(0);
        amusement_01_event_step=0;
        break;
    }
    return 1;
}

void amusement_01_spin_ride_default(void)
{
    amusement_01_spin_ride(20.0f, 40.0f);
}

void amusement_01_spin_ride(float spin, float pitch)
{
    extern int background_part_copy_base_matrix(int, MatrixView *);
    extern void background_part_set_matrix(int, const MatrixView *);
    MatrixView base, part, work, first, inverse, yaw, spare;
    float rate, angle, adjustment;
    MatrixView *source, *destination;

    rate = frame_get_seconds();
    adjustment = spin * rate;
    angle = amusement_01_ride_angle + adjustment;
    amusement_01_ride_angle = angle;
    if (!(angle <= 180.0f))
        amusement_01_ride_angle = angle - 360.0f;
    rate = frame_get_seconds();
    adjustment = pitch * rate;
    angle = amusement_01_ride_counter_angle - adjustment;
    amusement_01_ride_counter_angle = angle;
    if (angle < -180.0f)
    {
        adjustment = 360.0f;
        amusement_01_ride_counter_angle = angle + adjustment;
    }

    background_part_copy_base_matrix(1, &base);
    background_part_copy_base_matrix(2, &part);
    sceVu0UnitMatrix(&work);
    sceVu0RotMatrixY(&work, &work, 0.017453292f * amusement_01_ride_angle);
    source = background_node_find_by_type(3, 1)->matrix;
    sh3_store_matrix4(source, destination = &first);
    math_matrix_multiply(&work, destination, &work);
    background_part_set_matrix(1, &work);
    sh3_store_matrix4(&work, &base);
    sh3_rigid_inverse(destination = &inverse, &first);
    sceVu0UnitMatrix(&work);
    sceVu0UnitMatrix(&spare);
    sceVu0UnitMatrix(&yaw);
    math_matrix_rotate_y(&yaw, &yaw, 0.017453292f * amusement_01_ride_counter_angle);

    source = background_node_find_by_type(3, 2)->matrix;
    sh3_store_matrix4(source, destination = &part);
    math_matrix_multiply(&work, &inverse, destination);
    math_matrix_multiply(&work, &work, &yaw);
    math_matrix_multiply(&work, &base, &work);
    background_part_set_matrix(2, &work);
    source = background_node_find_by_type(3, 3)->matrix;
    sh3_store_matrix4(source, destination = &part);
    math_matrix_multiply(&work, &inverse, destination);
    math_matrix_multiply(&work, &work, &yaw);
    math_matrix_multiply(&work, &base, &work);
    background_part_set_matrix(3, &work);
    source = background_node_find_by_type(3, 4)->matrix;
    sh3_store_matrix4(source, destination = &part);
    math_matrix_multiply(&work, &inverse, destination);
    math_matrix_multiply(&work, &work, &yaw);
    math_matrix_multiply(&work, &base, &work);
    background_part_set_matrix(4, &work);
    shadow_background_move_begin(0xe2);
    shadow_background_move_part(0xe2, 0x134, 2);
    shadow_background_move_part(0xe2, 0x135, 3);
    shadow_background_move_part(0xe2, 0x136, 4);
}

int amusement_01_cut_off_narration(void)
{
    sound_queued_stream_fade_out(2);
    event_reset_voiced_scene();
    return 1;
}

void amusement_01_cull_enemies(void)
{
    extern unsigned event_flags_736;
    extern void *character_find(int,short);
    int active=0;
    unsigned *entry;
    for(entry=amusement_01_room_enemy_ids;*entry;++entry){
        void *object=character_find(0x205,(short)*entry);
        if(object){
            unsigned id;
            if(!battle_is_character_dead(object)) ++active;
            id=*entry;
            if(id!=0x182 && id!=0x183){
                if(!((event_flags_736>>15)&1)) character_delete(0x205, (unsigned short)id);
                else if(game_data_get_action_level()>1 && active>2) character_delete(0x205, (unsigned short)*entry);
            }
        }
    }
}

/* SH3_RODATA 0x01f74ba0 */
void amusement_01_enter_room(void)
{
    extern int amusement_01_part_swing_angle;
    extern unsigned int event_flags_736;
    extern unsigned int event_flags_768;
    short room;
    amusement_01_room_actors_are_set_up = 0;
    room = map_get_room();
    amusement_01_event_step = 0;
    amusement_01_part_swing_angle = 0;
    event_flags_736 &= ~0x1000u;
    switch (room) {
    case 0xd8: case 0xd9: case 0xda:
    case 0xe0: case 0xe1: case 0xe2: case 0xe3:
    case 0xe4: case 0xe5: case 0xe6: case 0xe7:
        break;
    case 0xdb:
        if (cutscene_get_state()) {
            cutscene_voice_stop();
            return;
        }
        break;
    case 0xdc:
        if (cutscene_get_state())
            cutscene_voice_stop();
        break;
    case 0xdd:
        if (cutscene_get_state())
            cutscene_voice_stop();
        amusement_01_falling_ceiling_step = 0;
        break;
    case 0xde:
        if (cutscene_get_state())
            cutscene_voice_stop();
        amusement_01_part_shut_step = 0;
        amusement_01_chasing_fog_step = 0;
        event_flags_768 &= ~0x10u;
        break;
    case 0xdf:
        if (cutscene_get_state())
            cutscene_voice_stop();
        amusement_01_chasing_fog_step = 0;
        event_flags_768 &= ~0x10u;
        break;
    }
}

void amusement_01_setup_room_actors(void)
{
    extern unsigned *character_find(int,int);
    amusement_01_room_actors_are_set_up=1;
    switch((short)map_get_room()){
    case 0xe1: amusement_01_cull_enemies(); break;
    case 0xe3:
        if((event_flags_64>>26)&1){
            unsigned *p=character_find(0x104,0x178);
            p[8]=0xc7691c00;
            p[9]=0xc10692a3;
            p[10]=0x47642700;
            p[13]=0x40490fdb;
            character_set_visible(p,1);
        }
        break;
    }
}
