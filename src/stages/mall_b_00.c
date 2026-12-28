/* Stage file mall_b_00. */

#include "vector.h"
#include "ps2-helpers/ee-matrix-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-store-v1.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "stages/mall_b_00.h"
#include "game/camera/camera_control.h"
#include "game/camera/camera_modes.h"
#include "game/camera/view_matrix.h"
#include "game/character/character_objects.h"
#include "game/character/event_actor_motion.h"
#include "game/combat/battle_interface.h"
#include "game/cutscene/cutscene_play.h"
#include "game/effect/screen_fade.h"
#include "game/effect/screen_filter.h"
#include "game/event/event_common.h"
#include "game/input/pad_manager.h"
#include "game/inventory/inventory.h"
#include "game/item/item_popup.h"
#include "game/lighting/flashlight.h"
#include "game/lighting/light_manager.h"
#include "game/lighting/shadow_volume.h"
#include "game/main/frame_time.h"
#include "game/main/global_flags.h"
#include "game/map/map_part_transform.h"
#include "game/map/room_lookup.h"
#include "game/player/player_access.h"
#include "game/save/save_data.h"
#include "game/sound/sd_sound_control.h"

typedef struct Scene Scene;

#define CHECK(n) ((event_flags_0[(n) >> 5] >> ((n) & 31)) & 1)
#define SET(n) (event_flags_0[(n) >> 5] |= 1u << ((n) & 31))
#define CLEAR(n) (event_flags_0[(n) >> 5] &= ~(1u << ((n) & 31)))

/* Aligned placement data. The remaining fields and call roles are provisional. */
/* The stage moves two transforms between their aligned endpoint matrices. */

typedef struct {
    int unknown;
    unsigned short id, flags;
    char reserved[8];
    Vector position;
    Vector rotation;
    Vector extra;
} Placement;

/* Provisional scene timings and cue identifiers. */
struct Scene {
    int step;
    int vibration_cue;
    int voice_skip_requested;
    int sound_handle;
    float cutscene_frame;
    float elapsed_seconds;
    float finish_delay_seconds;
    float limit_seconds;
    float scene_elapsed_seconds;
    float noise_fade_elapsed_seconds;
    float noise_fade_seconds;
    float noise_volume;
    float second_noise_volume;
};
typedef struct { float time; int cue; } Cue;
typedef struct { int ladder_rung_count; float ladder_info_heading; int unused[2]; float ladder_info_x,ladder_info_height,ladder_info_z; } Position;
/* Stage flag words and the aligned position data have provisional names. */

typedef struct { Quad row[4]; } Matrix_f6f740;

/* Door scene state. The numeric step states are retained from the overlay. */
typedef struct {
    Vector player_position;
    int step;
    int skip_requested;
    int sound_was_played;
    float elapsed_seconds;
    float wait_seconds;
    float player_yaw;
} DoorScene;

extern unsigned long long float_to_double(float);
extern unsigned long long softfloat_multiply_double(unsigned long long,unsigned long long);
extern unsigned long long softfloat_divide_double(unsigned long long,unsigned long long);
extern float double_to_float(unsigned long long);
extern unsigned long long atan(unsigned long long);
extern unsigned long long tan(unsigned long long);
extern void *character_get_player(void);
extern void *character_find(int,short);
extern void *character_spawn(Placement *);
extern int event_play_cutscene(void *, void *);
extern void event_get_locator_matrices(Matrix **, void **, int);
extern void event_sound_update_loop(int, float *, int, int, int, float, float);
extern int event_sound_start_loop(int, float *, int, int, float, float);
extern int inventory_get_radio_volume(int);
extern void player_get_position(float *);
extern void player_set_position_and_yaw(Vector *, float);
extern void flashlight_set_position(const Vector *, const Vector *);
extern unsigned char game_data_get_action_level(void);
extern int game_data_get_riddle_level(void);
extern int game_data_is_extra_available(int);
extern float math_wrap_angle(float);
extern float math_atan2_xy(float, float);
extern float math_cos(float);
extern void math_matrix_rotate_x(Matrix *, Matrix *, float);
extern void math_matrix_rotate_y(Matrix *, Matrix *, float);
extern void math_matrix_rotate_z(Matrix *, Matrix *, float);
extern void memory_clear(void *, int);
extern void collision_add_dynamic_walls(const void *);
extern void camera_set_callback(void *, int, int);
extern void background_part_set_matrix(int, const Matrix *);
extern void light_add_point_world(const Vector *, const Vector *, const Vector *, int);
extern void character_set_flashlight_override(void *, int);
extern int math_matrix_to_angles_negated(const Matrix *, Vector *);
extern unsigned event_flags_32;
extern unsigned event_flags_160;
extern unsigned event_flags_192;
extern unsigned int event_flags_864;
extern unsigned event_flags_1568;
extern unsigned event_flags_1600;
extern unsigned char mall_b_00_set_radio_camera_alt[];
extern void mall_b_00_update_elevator_doors(Scene *state);
extern char mall_b_00_elevator_jolt_vibration[];
extern char mall_b_00_elevator_ride_vibration[];
extern char mall_b_00_spi_scene_vibration[];
extern char mall_b_00_elevator_doorway_walls[];
extern const char mall_b_00_room_24_walls[];
extern const char mall_b_00_room_25_before_walls[];
extern const Vector mall_b_00_radio_camera_position;
extern const Vector mall_b_00_radio_camera_look_at;
extern const Vector mall_b_00_radio_shot_actor_position;
extern const Vector mall_b_00_radio_shot_player_position;
extern const Vector mall_b_00_radio_shot_light_direction;
extern const Vector mall_b_00_radio_shot_light_color;
extern char mall_b_00_spi_scene_cutscene_record[];
extern char mall_b_00_spi_scene_cutscene_fades[];
extern char mall_b_00_asked_scene_cutscene_record[];
extern char mall_b_00_asked_scene_cutscene_fades[];
extern Cue mall_b_00_hanger_scene_vibration_cues[];
extern char mall_b_00_hanger_scene_cutscene_record[];
extern char mall_b_00_hanger_scene_cutscene_fades[];
extern unsigned mall_b_00_extra_aid_ids[];
extern const Vector mall_b_00_flashlight_direction;
extern const Vector mall_b_00_room_26_light_color;
extern const Vector mall_b_00_room_26_light_range;
extern int mall_b_00_room_is_started;
extern float mall_b_00_swing_angle;
extern int mall_b_00_light_was_taken;
extern Cue *mall_b_00_hanger_scene_vibration_cue;
extern int mall_b_00_hanger_scene_step;
extern int mall_b_00_asked_scene_step;
extern DoorScene mall_b_00_elevator_arrival_state;
extern int mall_b_00_elevator_sound_handle;
extern float mall_b_00_radio_pickup_elapsed_seconds;
extern int mall_b_00_radio_pickup_step;

static inline void playSound(int id)
{
    float pan = 0.0f;
    float volume = 1.0f;
    sound_se_play(id, volume, pan);
}

/* SH3_RODATA 0x01f71600 */
int mall_b_00_take_radio(void)
{
    extern unsigned event_flags_0[];
    int done = 0;
    if (!CHECK(200)) {
        mall_b_00_radio_pickup_elapsed_seconds = 0.0f;
        item_popup_load(31);
        mall_b_00_radio_pickup_step = 0;
        SET(200);
    }
    switch (mall_b_00_radio_pickup_step) {
    case 0:
        player_request_event_action(2);
        mall_b_00_radio_pickup_step = 1;
    case 1:
        if (!event_show_message(45)) return 0;
        event_reset_message();
        player_request_event_action(5);
        mall_b_00_radio_pickup_step = 2;
    case 2:
        if (!player_is_event_action_done()) return 0;
        item_popup_show(31, 0.2f);
        inventory_add_item(31);
        inventory_set_item_in_use(31, 1);
        playSound(0x2b21);
        SET(199);
        mall_b_00_radio_pickup_step = 3;
    case 3:
        if (!event_show_message(58)) return 0;
        event_reset_message();
        item_popup_hide(0.2f);
        mall_b_00_radio_pickup_step = 4;
        break;
    case 4:
        player_request_event_action(6);
        mall_b_00_radio_pickup_step = 5;
    case 5:
        mall_b_00_radio_pickup_elapsed_seconds += frame_get_seconds();
        if (!CHECK(201) && mall_b_00_radio_pickup_elapsed_seconds >= 0.3f) SET(201);
        if (!player_is_event_action_done()) return 0;
        mall_b_00_radio_pickup_step = 6;
    default:
        if (!CHECK(201)) SET(201);
        CLEAR(200);
        player_request_event_action(0);
        done = 1;
        break;
    }
    return done;
}

int mall_b_00_play_spi_scene(void)
{
    extern unsigned event_flags_0[];
    extern Scene mall_b_00_elevator_state;
    int done;
    Scene *scene = &mall_b_00_elevator_state;
    switch (mall_b_00_elevator_state.step) {
    case 8:
        screen_fade_start(3, 0.5f);
        SET(893);
        scene->step = 9;
    case 9:
        if (!screen_fade_get_state(2)) return 0;
        sound_noise_set_channel(2, 0.8f, 0, 3, 0.0f);
        cutscene_subtitle_set_delay(0.3f);
        scene->step = 10;
    case 10:
        done = event_play_cutscene(mall_b_00_spi_scene_cutscene_record, mall_b_00_spi_scene_cutscene_fades);
        scene->cutscene_frame = cutscene_get_frame();
        if (scene->cutscene_frame > 0.0f) scene->scene_elapsed_seconds += frame_get_seconds();
        if (scene->vibration_cue == 0 && scene->cutscene_frame >= 683.0f) {
            pad_vibration_play(0, 1.0f, mall_b_00_spi_scene_vibration);
            scene->vibration_cue++;
        }
        if (scene->vibration_cue == 1 && scene->cutscene_frame >= 864.0f) {
            pad_vibration_play(0, 1.0f, mall_b_00_elevator_jolt_vibration);
            scene->vibration_cue++;
        }
        if (scene->cutscene_frame >= 880.0f) pad_vibration_play(0, 1.0f, mall_b_00_elevator_ride_vibration);
        if (!done) return 0;
        if (cutscene_was_skipped()) {
            scene->step = 12;
            break;
        }
        scene->step = 11;
        screen_fade_start(2, 0.0f);
        player_request_event_action(2);
        return 0;
    case 11:
        scene->scene_elapsed_seconds += frame_get_seconds();
        if (scene->scene_elapsed_seconds <= 55.7f) pad_vibration_play(0, 1.0f, mall_b_00_elevator_ride_vibration);
        if (scene->vibration_cue == 2 && scene->scene_elapsed_seconds >= 55.7f) {
            pad_vibration_play(0, 1.0f, mall_b_00_elevator_jolt_vibration);
            scene->vibration_cue++;
        }
        if (!scene->voice_skip_requested) {
            if (pad_is_action_on_in_mode(0, 0, 1, 4)) {
                sound_queued_stream_fade_out(5);
                scene->voice_skip_requested = 1;
            }
        }
        if (!sound_stream_is_stopped(2)) return 0;
        scene->step = 12;
        break;
    }
    player_request_event_action(0);
    CLEAR(893);
    pad_vibration_stop(0);
    return 1;
}

float mall_b_00_angle_to_zoom(float angle)
{
    unsigned long long tangent=tan(float_to_double(angle));
    unsigned long long scale=softfloat_multiply_double(0x3ffaac0840000000ull,tangent);
    scale=softfloat_divide_double(0x3ff0000000000000ull,scale);
    return double_to_float(scale);
}

float mall_b_00_zoom_to_angle(float scale0)
{
    return double_to_float(atan(float_to_double(1.0f / scale0)));
}

void mall_b_00_set_radio_camera(Vector *first, int *firstValid, Vector *second,
                  int *secondValid, float *extra)
{
    Vector a = mall_b_00_radio_camera_position;
    Vector b = mall_b_00_radio_camera_look_at;
    volatile float *ay = &a.v[1];
    volatile float *az = &a.v[2];
    volatile float *by = &b.v[1];
    volatile float *bz = &b.v[2];
    float parameter;

    a.v[0] = 50.0f * a.v[0];
    *ay = -50.0f * *ay;
    *az = -50.0f * *az;
    b.v[0] = 50.0f * b.v[0];
    *by = -50.0f * *by;
    *bz = -50.0f * *bz;

    parameter = mall_b_00_angle_to_zoom(0.308530569f);
    parameter = mall_b_00_zoom_to_angle(parameter);
    parameter = camera_angle_to_screen_distance(parameter);
    camera_set_screen_distance(parameter);

    sh3_transfer_quad(&a, first);
    *firstValid = 1;
    sh3_transfer_quad(&b, second);
    *secondValid = 1;
    *extra = 0.0825523287f;
}

void mall_b_00_start_radio_shot(void)
{
    Placement placement;
    Vector position = mall_b_00_radio_shot_actor_position;
    Vector view = mall_b_00_radio_shot_player_position;
    void *actor;
    unsigned int destination, source;

    camera_set_shake_level(0);
    player_set_position_and_yaw(&view, 2.567f);
    memory_clear((unsigned char *)&placement, sizeof(placement));
    placement.flags = 0;
    placement.id = 0x104e;
    destination = (unsigned int)&placement.position;
    source = (unsigned int)&position;
    sh3_transfer_quad((const void *)source, (void *)destination);
    placement.rotation.v[1] = -3.1415927f;
    placement.rotation.v[3] = 1.0f;
    actor = character_spawn(&placement);
    if (actor)
        event_actor_play_animation(actor, 0x2725, 1);
    camera_set_callback(mall_b_00_set_radio_camera_alt, 999999, 1);
}

static inline void setGain(float gain)
{
    sound_noise_set_channel(0, gain, 0, 2, 0.0f);
    sound_noise_set_channel(3, gain, 0, 2, 0.0f);
}

/* SH3_RODATA 0x01f71620 */
int mall_b_00_run_elevator_arrival(void)
{
    extern Scene mall_b_00_elevator_state;
    DoorScene *scene = &mall_b_00_elevator_arrival_state;
    Scene *sound = &mall_b_00_elevator_state;
    Matrix *matrices[4];
    int counts[4];
    Vector offset;
    float fadeElapsed, fadeDuration, revealElapsed, elapsed;

    screen_filter_request_letterbox(0);
    if (pad_is_action_on_in_mode(0, 0, 1, 4))
        scene->skip_requested = 1;

    switch (scene->step) {
    case 0:
        event_flags_192 |= 0x01000000;
        scene->wait_seconds = 1.0f;
        scene->step = 1;
        player_get_position(scene->player_position.v);
        event_get_locator_matrices(matrices, (void **)counts, 3);
        sh3_transfer_quad(&matrices[0]->row[3], &offset);
        offset.v[0] = scene->player_position.v[0] - offset.v[0];
        offset.v[2] = scene->player_position.v[2] - offset.v[2];
        scene->player_yaw = math_wrap_angle(3.1415927f + math_atan2_xy(offset.v[2], offset.v[0]));
        player_request_event_action(2);
    case 1:
        scene->elapsed_seconds += frame_get_seconds();
        fadeElapsed = sound->noise_fade_elapsed_seconds + frame_get_seconds();
        sound->noise_fade_elapsed_seconds = fadeElapsed;
        if (fadeElapsed < (fadeDuration = sound->noise_fade_seconds))
            sound->noise_volume = 0.8f * fadeElapsed / fadeDuration;
        else
            sound->noise_volume = 0.8f;
        sound_noise_set_channel(0, sound->noise_volume, 0, 4, 0.0f);
        event_sound_update_loop(0x4a57, scene->player_position.v, 0, 0, mall_b_00_elevator_sound_handle, 1.0f, 5000.0f);
        if (!scene->skip_requested && scene->elapsed_seconds < scene->wait_seconds) {
            pad_vibration_play(0, 1.0f, mall_b_00_elevator_ride_vibration);
            return 0;
        }
        event_sound_stop_loop(0x4a57, mall_b_00_elevator_sound_handle);
        camera_set_shake_level(0);
        pad_vibration_play(0, 1.0f, mall_b_00_elevator_jolt_vibration);
        if (scene->skip_requested)
            goto finishReveal;
        event_flags_864 |= 0x20000000;
        sound_se_play(0x4a58, 1.0f, 0.0f);
        scene->elapsed_seconds = 0.0f;
        scene->wait_seconds = 0.5f;
        scene->step = 2;
    case 2:
        if (scene->skip_requested)
            goto finishReveal;
        elapsed = scene->elapsed_seconds + frame_get_seconds();
        scene->elapsed_seconds = elapsed;
        if (elapsed < scene->wait_seconds)
            return 0;
        mall_b_00_start_radio_shot();
        scene->elapsed_seconds = 0.0f;
        scene->wait_seconds = 3.5f;
        scene->step = 3;
        goto pending;
    case 3:
        {
            Vector target;
            Vector position;
            scene->elapsed_seconds += frame_get_seconds();
            target = mall_b_00_radio_shot_light_direction;
            position = mall_b_00_radio_shot_light_color;
            light_add_directional_character(&position, &target, 0);
        }
        if (scene->elapsed_seconds > 0.72f && !scene->sound_was_played) {
            sound_se_play(0x2fab, 1.0f, 0.0f);
            scene->sound_was_played = 1;
        }
        if ((revealElapsed = scene->elapsed_seconds) < 1.5f) {
            sound->second_noise_volume = 0.8f * revealElapsed / 1.5f;
            sound_noise_set_channel(3, sound->second_noise_volume, 0, 4, 0.0f);
        } else {
            sound_noise_set_channel(3, 0.8f, 0, 4, 0.0f);
        }
        if (!scene->skip_requested && scene->elapsed_seconds < scene->wait_seconds)
            return 0;
        character_delete(0x104e, 0);
        camera_end_callback(1);
        scene->step = 4;
    case 4:
    finishReveal:
        camera_set_shake_level(0);
        pad_vibration_stop(0);
        screen_fade_start(3, 1.2f);
        scene->step = 5;
    case 5:
        if (!screen_fade_get_state(2))
            return 0;
        screen_fade_start(5, 0.5f);
        player_set_position_and_yaw(&scene->player_position, scene->player_yaw);
        scene->step = 6;
    }

    setGain(0.8f);
    event_flags_192 |= 0x40;
    event_flags_864 &= ~0x20000000u;
    player_request_event_action(0);
    return 1;

pending:
    return 0;
}

void mall_b_00_update_elevator_doors(Scene *state)
{
    Matrix *source[4];
    void *aux[4];
    Matrix current, base, first_start, second_start, first_end, second_end;

    event_get_locator_matrices(source, aux, 6);
    sh3_copy_matrix4(&base, source[0]);
    background_part_set_matrix(5, &base);
    event_get_locator_matrices(source, aux, 1);
    sh3_store_matrix4(source[0], &first_start);
    event_get_locator_matrices(source, aux, 4);
    sh3_store_matrix4(source[0], &second_start);
    event_get_locator_matrices(source, aux, 2);
    sh3_store_matrix4(source[0], &first_end);
    event_get_locator_matrices(source, aux, 5);
    sh3_store_matrix4(source[0], &second_end);

    if (state->finish_delay_seconds <= 0.0f) {
        background_part_set_matrix(3, &first_start);
        background_part_set_matrix(4, &second_start);
        return;
    }
    if (!(state->finish_delay_seconds < 1.2f)) {
        background_part_set_matrix(3, &first_end);
        background_part_set_matrix(4, &second_end);
    } else {
        float *x, *z;
        sh3_copy_matrix4(&current, &first_start);
        x = &current.row[3].v[0];
        z = &current.row[3].v[2];
        *x = first_start.row[3].v[0] + state->finish_delay_seconds *
            (first_end.row[3].v[0] - first_start.row[3].v[0]) / 1.2f;
        *z = first_start.row[3].v[2] + state->finish_delay_seconds *
            (first_end.row[3].v[2] - first_start.row[3].v[2]) / 1.2f;
        background_part_set_matrix(3, &current);
        sh3_copy_matrix4(&current, &second_start);
        *x = second_start.row[3].v[0] + state->finish_delay_seconds *
            (second_end.row[3].v[0] - second_start.row[3].v[0]) / 1.2f;
        *z = second_start.row[3].v[2] + state->finish_delay_seconds *
            (second_end.row[3].v[2] - second_start.row[3].v[2]) / 1.2f;
        background_part_set_matrix(4, &current);
    }
}

void mall_b_00_reset_elevator(void)
{
    extern unsigned char mall_b_00_elevator_state[];
    memory_clear(mall_b_00_elevator_state, 0x3c);
    memory_clear(&mall_b_00_elevator_arrival_state, sizeof(mall_b_00_elevator_arrival_state));
}

/* SH3_RODATA 0x01f71640 */
/* Converts the remaining cue time into an ambient gain. */
static inline float cueGain(float value)
{
    return value > 0.0f ? 0.8f + (1.0f - 0.8f) * value / 5.0f
                        : (1.0f - 0.8f) + 0.6f * (10.0f + value) / 10.0f;
}
/* Applies one gain to both ambient channels. */
static inline int startSound(float gain, float range, float *position)
{
    return event_sound_start_loop(0x4a57, position, 0, 0, gain, range);
}
void mall_b_00_update_elevator(void)
{
    extern unsigned event_flags_0[];
    extern Scene mall_b_00_elevator_state;
    Scene *s = &mall_b_00_elevator_state;
    if (mall_b_00_elevator_state.step < 9) mall_b_00_update_elevator_doors(s);
    if (!CHECK(215)) collision_add_dynamic_walls(mall_b_00_elevator_doorway_walls);
    if (s->step < 9 && CHECK(199)) {
        if (inventory_is_item_in_use(31)) {
            setGain(cueGain(inventory_get_radio_volume(31)));
            CLEAR(214);
        } else if (!inventory_is_item_in_use(31) && !CHECK(214)) {
            sound_noise_fade_out(3);
            SET(214);
        }
    }
    switch (s->step) {
    case 0:
        s->limit_seconds = 4.0f;
        s->step = 1;
    case 1: {
        float pos[4];
        float gain, range;
        s->elapsed_seconds += frame_get_seconds();
        if (s->elapsed_seconds < s->limit_seconds) break;
        s->noise_fade_elapsed_seconds = 0.0f;
        s->elapsed_seconds = 0.0f;
        s->limit_seconds = 10.0f;
        s->noise_fade_seconds = 11.0f;
        s->step = 2;
        camera_set_shake_level(1);
        sound_stream_fade_out(2, 3);
        player_get_position(pos);
        s->sound_handle = startSound(gain = 1.0f, range = 10000.0f, pos);
        pad_vibration_play(0, 1.0f, mall_b_00_elevator_jolt_vibration);
    }
    case 2: {
        float pos[4];
        s->elapsed_seconds += frame_get_seconds();
        s->noise_fade_elapsed_seconds += frame_get_seconds();
        if (s->noise_fade_elapsed_seconds < s->noise_fade_seconds) s->noise_volume = 0.8f * s->noise_fade_elapsed_seconds / s->noise_fade_seconds;
        else {
            s->noise_volume = 0.8f;
            s->noise_fade_elapsed_seconds = s->noise_fade_seconds;
        }
        sound_noise_set_channel(0, s->noise_volume, 0, 4, 0.0f);
        player_get_position(pos);
        event_sound_update_loop(0x4a57, pos, 0, 0, s->sound_handle, 1.0f, 5000.0f);
        pad_vibration_play(0, 1.0f, mall_b_00_elevator_ride_vibration);
        if (s->elapsed_seconds < s->limit_seconds) break;
        s->elapsed_seconds = s->limit_seconds;
        if (!CHECK(202)) SET(202);
        if (!CHECK(216)) break;
        s->step = 5;
    }
    case 5:
        if (!CHECK(203)) break;
        s->step = 6;
    case 6:
        sound_noise_set_channel(0, 0.8f, 0, 2, 0.0f);
        sound_noise_set_channel(3, 0.8f, 0, 2, 0.0f);
        if (!CHECK(201)) break;
        sound_se_play(0x4a56, 1.0f, 0.0f);
        s->step = 7;
    case 7:
        s->finish_delay_seconds += frame_get_seconds();
        if (!(s->finish_delay_seconds < 1.2f)) {
            SET(215);
            s->step = 8;
        }
        break;
    default:
        return;
    }
}

int mall_b_00_ask_and_play_scene(void)
{
    switch(mall_b_00_asked_scene_step){
    case 0:
        player_request_event_action(2);
        ++mall_b_00_asked_scene_step;
    case 1:
        if(!event_show_message(0x1f)) return 0;
        event_reset_message();
        if(!event_get_message_choice()) {
            ++mall_b_00_asked_scene_step;
        } else {
            player_request_event_action(0);
            return 1;
        }
    case 2:
        screen_fade_start(3,0.5f);
        ++mall_b_00_asked_scene_step;
    case 3:
        if(!screen_fade_get_state(2)) return 0;
        ++mall_b_00_asked_scene_step;
        break;
    }
    if(!event_play_cutscene(mall_b_00_asked_scene_cutscene_record,mall_b_00_asked_scene_cutscene_fades)) return 0;
    screen_fade_start(5,0.5f);
    player_request_event_action(0);
    return 1;
}

int mall_b_00_play_hanger_scene(void)
{
    int sRet;
    switch(mall_b_00_hanger_scene_step) {
    case 0:
        screen_fade_start(3,0.3f);
        global_flag_set(7);
        ++mall_b_00_hanger_scene_step;
    case 1:
        if (!screen_fade_get_state(2)) return 0;

        mall_b_00_hanger_scene_vibration_cue=mall_b_00_hanger_scene_vibration_cues;
        ++mall_b_00_hanger_scene_step;
        break;
    }
    sRet=event_play_cutscene(mall_b_00_hanger_scene_cutscene_record,mall_b_00_hanger_scene_cutscene_fades);
    if(!sRet) {
        float frame=cutscene_get_frame();
        for (; !(mall_b_00_hanger_scene_vibration_cue->time <= 0.0f); ++mall_b_00_hanger_scene_vibration_cue) {
            if (!(mall_b_00_hanger_scene_vibration_cue->time <= frame)) break;
            pad_vibration_play(0, 1.0f, (void *)mall_b_00_hanger_scene_vibration_cue->cue);
        }
        return 0;
    }
    event_flags_1568 |= 0x80000;
    screen_fade_start(5,0.5f);
    pad_vibration_stop(0);

    return 1;
}

int mall_b_00_toggle_light_switch(void)
{
    if (!((event_flags_160 >> 8) & 1)) {
        player_request_event_action(2);
        event_flags_160 |= 0x100;
    }
    if ((event_flags_160 >> 7) & 1) {
        if (!event_show_message(0x27))
            return 0;
        if (!event_get_message_choice()) {
            event_flags_160 &= ~0x80u;
            sound_se_play(0x300e, 1.0f, 0.0f);
        }
    } else {
        if (!event_show_message(0x26))
            return 0;
        if (!event_get_message_choice()) {
            event_flags_160 |= 0x80;
            sound_se_play(0x300e, 1.0f, 0.0f);
        }
    }
    player_request_event_action(0);
    event_flags_160 &= ~0x100u;
    return 1;
}

int mall_b_00_take_light(void)
{
    player_request_event_action(2);
    if(!event_show_message(0x37)) return 0;
    mall_b_00_light_was_taken=1;
    player_request_event_action(0);
    return 1;
}

int mall_b_00_update_swing_angle(void)
{
    mall_b_00_swing_angle+=1.2566371f*frame_get_seconds();
    if(mall_b_00_swing_angle<3.1415927f) return 0;
    mall_b_00_swing_angle=3.1415927f;
    return 1;
}

int mall_b_00_climb_ladder(void)
{
    if(player_request_event_action(8)){
        Position *p=player_get_ladder_info();
        p->ladder_rung_count=30;
        p->ladder_info_x=-100975.0f;
        p->ladder_info_height=-40.0f;
        p->ladder_info_z=-20390.0f;
        p->ladder_info_heading=0.0f;
    }
    return 1;
}

void mall_b_00_remove_extra_aid(void)
{
    int active=0;
    unsigned *entry;
    for(entry=mall_b_00_extra_aid_ids;*entry;++entry){
        void *object=character_find(0x202,(short)*entry);
        if(object){
            unsigned id;
            if(!battle_is_character_dead(object)) ++active;
            id=*entry;
            if(id!=0x32){
                if(!((event_flags_160>>11)&1)) character_delete(0x202, (unsigned short)id);
                else if(game_data_get_action_level()<3 && active>1) character_delete(0x202, (unsigned short)*entry);
            }
        }
    }
}

void mall_b_00_enter_room(void)
{
    extern unsigned event_flags_0;
    mall_b_00_room_is_started = 0;
    switch (map_get_room()) {
    case 0x16:
        event_flags_1568 |= 1u << 16;
        break;
    case 0x18:
        mall_b_00_hanger_scene_step = 0;
        if ((event_flags_192 >> 17) & 1) {
            player_request_event_action(0);
            event_flags_192 &= ~(1u << 17);
        }
        break;
    case 0x14:
        mall_b_00_reset_elevator();
        if (!((event_flags_0 >> 7) & 1))
            save_data_store_game(0);
        break;
    case 0x1a:
        mall_b_00_light_was_taken = 0;
        break;
    case 0x19:
        mall_b_00_asked_scene_step = 0;
        if (((event_flags_160 >> 14) & 1) && !((event_flags_160 >> 15) & 1))
            event_flags_160 |= 0x8000;
        if ((event_flags_160 >> 15) & 1)
            mall_b_00_swing_angle = 3.1415927f;
        else
            mall_b_00_swing_angle = 0.0f;
        if (game_data_is_extra_available(6) && !((event_flags_160 >> 18) & 1))
            event_flags_160 |= 1u << 18;
        break;
    }
}

void mall_b_00_start_room(void)
{
    extern void event_get_locator_matrices(Matrix **, int *, int);
    switch (map_get_room()) {
    case 27:
        mall_b_00_remove_extra_aid();
        break;
    case 24:
        if ((event_flags_160 >> 19) & 1u) {
            if (!(battle_get_player_health_percent() <= 10.0f))
                battle_add_player_health(-10.0f, 0);
            event_flags_160 &= ~(1u << 19);
        }
        break;
    case 26:
        if ((event_flags_160 >> 10) & 1u) {
            character_set_flashlight_override(character_get_player(), 0);
        } else {
            Matrix *models[4];
            int counts[4];
            Matrix rotation;
            Vector location;
            Vector facing = mall_b_00_flashlight_direction;
            Vector angles;
            float z;

            event_get_locator_matrices(models, counts, 14);
            math_matrix_to_angles_negated(models[0], &angles);
            sh3_copy_quad(&location, &models[0]->row[3]);
            sh3_vu_identity4(&rotation);
            math_matrix_rotate_x(&rotation, &rotation, angles.v[0]);
            math_matrix_rotate_y(&rotation, &rotation, angles.v[1]);
            math_matrix_rotate_z(&rotation, &rotation, angles.v[2]);

            z = -1.0f * rotation.row[2].v[2];
            facing.v[3] = 0.0f;
            facing.v[0] = rotation.row[0].v[2];
            facing.v[1] = rotation.row[1].v[2];
            facing.v[2] = z;
            character_set_flashlight_override(character_get_player(), 1);
            flashlight_set_position(&location, &facing);
        }
        break;
    }
}

static inline void update_angle(unsigned mask, unsigned enabled, float angle)
{
    mall_b_00_swing_angle = angle;
    event_flags_1568 = enabled & mask;
}
void mall_b_00_update_room(void)
{
    extern void event_get_locator_matrices(Matrix_f6f740 **, void **, int);
    if (!mall_b_00_room_is_started) {
        mall_b_00_start_room();
        ++mall_b_00_room_is_started;
    }

    switch (map_get_room()) {
    case 0x14:
        if (((event_flags_192 >> 6) & 1) && !((event_flags_192 >> 7) & 1)) {
            event_set_map_part_flag(7);
            event_flags_1600 |= 4;
        } else {
            event_flags_1600 &= ~4u;
        }
        mall_b_00_update_elevator();
        break;

    case 0x1c:
        if (!((event_flags_160 >> 11) & 1) && inventory_has_light())
            event_flags_1568 |= 0x01000000u;
        else
            event_flags_1568 &= ~0x01000000u;
        if (!((event_flags_160 >> 12) & 1) && inventory_has_light())
            event_flags_1568 |= 0x02000000u;
        else
            event_flags_1568 &= ~0x02000000u;
        if (!((event_flags_160 >> 11) & 1))
            event_set_map_part_flag(1);
        if (!((event_flags_160 >> 12) & 1)) {
            event_set_map_part_flag(2);
        } else {
            shadow_background_hide_begin(0xe1);
            shadow_background_hide_part(0xe1, 0x1c);
        }
        break;

    case 0x1a:
        if (mall_b_00_light_was_taken) {
            mall_b_00_light_was_taken = 0;
            inventory_set_item_in_use(0x22, 1);
            character_set_flashlight_override(character_get_player(), 0);
            flashlight_set_level(1.0f);
        }
        if (((event_flags_160 >> 7) & 1) && !((event_flags_160 >> 10) & 1))
            event_flags_1568 |= 0x00400000u;
        else
            event_flags_1568 &= ~0x00400000u;
        if (((*(volatile unsigned *)&event_flags_160 >> 7) & 1) && !inventory_has_light()) {
            event_flags_1568 &= ~0x00800000u;
            event_flags_1600 &= ~0x10u;
        } else {
            event_flags_1568 |= 0x00800000u;
            event_flags_1600 |= 0x10u;
        }
        if ((event_flags_160 >> 7) & 1) {
            event_set_map_part_flag(2);
            if (!((event_flags_160 >> 10) & 1))
                flashlight_set_level(1.0f);
        } else {
            Matrix_f6f740 *source[4];
            void *aux[4];
            Vector start = mall_b_00_room_26_light_color, end = mall_b_00_room_26_light_range, marker;
            event_get_locator_matrices(source, aux, 15);
            sh3_copy_quad(&marker, &source[0]->row[3]);
            light_add_point_world(&start, &end, &marker, 0);
            event_set_map_part_flag(3);
            if (!((event_flags_160 >> 10) & 1))
                flashlight_set_level(0.0f);
        }
        if (!((event_flags_160 >> 10) & 1))
            event_set_map_part_flag(1);
        break;

    case 0x19: {
        float factor;
        if ((unsigned char)game_data_get_riddle_level() && !((event_flags_160 >> 13) & 1)) {
            event_flags_1568 |= 0x00100000u;
            event_set_map_part_flag(1);
        } else {
            event_flags_1568 &= ~0x00100000u;
        }
        if ((event_flags_160 >> 15) & 1) {
            unsigned mask;
            update_angle(mask = ~0x00200000u, *(volatile unsigned *)&event_flags_1568, 3.1415927f);
        } else {
            collision_add_dynamic_walls(mall_b_00_room_25_before_walls);
            event_flags_1568 |= 0x00200000u;
            if ((event_flags_160 >> 14) & 1) {
                if (mall_b_00_update_swing_angle()) {
                    unsigned state = *(volatile unsigned *)&event_flags_160;
                    mall_b_00_swing_angle = 3.1415927f;
                    event_flags_160 = state | 0x8000u;
                }
            } else {
                mall_b_00_swing_angle = 0.0f;
            }
        }
        factor = math_cos(mall_b_00_swing_angle);
        factor -= 1.0f;
        factor = 3.1415927f * factor;
        background_part_rotate_y(1, factor / 4.0f);
        break;
    }

    case 0x18:
        if ((event_flags_32 >> 2) & 1) {
            event_set_map_part_flag(1);
            collision_add_dynamic_walls(mall_b_00_room_24_walls);
            event_flags_1568 |= 0x00080000u;
        } else {
            if (!((event_flags_160 >> 9) & 1))
                event_set_map_part_flag(2);
            shadow_background_hide_begin(0xdf);
            shadow_background_hide_part(0xdf, 0x13);
            event_flags_1568 &= ~0x00080000u;
        }
        break;
    }
}
