/* Stage file amusement_02. */

#include "effect_request.h"
#include "vector.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-store-v1.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "ps2-helpers/ee-unary-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "stages/amusement_02.h"
#include "game/camera/camera_control.h"
#include "game/character/character_spawn.h"
#include "game/cutscene/cutscene_play.h"
#include "game/effect/amusement_02_screen_effect.h"
#include "game/effect/drip_splash_effect.h"
#include "game/effect/screen_fade.h"
#include "game/enemy/enemy_manager.h"
#include "game/event/event_common.h"
#include "game/main/frame_time.h"
#include "game/main/game_timer.h"
#include "game/main/global_flags.h"
#include "game/map/map_part_transform.h"
#include "game/map/room_lookup.h"
#include "game/math/effect_math.h"
#include "game/player/player_access.h"
#include "game/save/game_data.h"
#include "game/save/save_data.h"
#include "game/sound/sd_sound_control.h"

typedef struct { float time; const void *event; } Cue;
/* Provisional stage entry and position layout. */

typedef struct {
    char pad00[0x20];
    Vector position;
    Vector rotation;
} Actor;
typedef struct {
    unsigned int options;
    unsigned short group;
    short id;
    Vector position;
    Vector rotation;
    int mode;
    int parameter;
    char pad38[8];
} Spawn;
typedef struct {
    short id;
    short pad02;
    int model;
    int parameter;
    int transform;
    int animation;
} RideEntry;
typedef struct {
    int id;
    int model;
    int transform;
    int animation;
} SecondaryEntry;
typedef struct { char data[80]; } Animation;
typedef struct { char data[0x2d0]; } WorkBuffer;
/* Index 4 asks about the remaining eleven actors. Other indices address one entry. */
typedef struct { short id; char data[18]; } Entry_f6f560;
typedef struct { float x[6]; } Columns;
typedef struct { float y[2]; } Rows;
typedef struct { int index; float distance; } Order;
typedef struct {
    char reserved[0x24];
    float height;
} Player;

extern void sceVu0CopyVector(float *, float *);
extern const Player *character_get_player(void);
extern void *character_find(int, int);
extern void pad_vibration_play(int, float, const void *);
extern void pad_vibration_stop(int);
extern void *character_spawn(Spawn *);
extern int event_play_cutscene(void *, void *);
extern void event_get_locator_matrices(const Matrix **, int *, int);
extern int event_get_character_facing(int, int, const Matrix *, Vector *);
extern float math_wrap_angle(float);
extern float math_sin(float);
extern void memory_clear(void *, int);
extern void collision_add_dynamic_walls(const void *);
extern void collision_add_moved_dynamic_extra(const Animation *, WorkBuffer *, const Vector *);
extern void camera_get_position(Vector *);
extern int effect_create(EffectRequest *);
extern void background_part_set_matrix(int, const Matrix *);
extern int background_part_get_matrix(int, Matrix *);
extern int background_part_get_original_matrix(int, Matrix *);
extern void light_add_point_character(const Vector *, const Vector *, const Vector *, int);
extern long long model_set_visible_parts(void *, int, int, int, int);
extern void character_set_visible(void *, int);
extern int battle_is_character_dead(void *);
extern void battle_set_character_active(int, unsigned int, int);
extern void battle_damage_player(int, const Vector *, float);
extern unsigned event_flags_864;
extern unsigned int event_flags_1472;
extern const Animation amusement_02_carousel_collision_polygons[];
extern const Animation amusement_02_boss_ride_collision_polygons[];
extern const char amusement_02_room_233_guard_walls[];
extern const char amusement_02_room_232_guard_walls[];
extern const char amusement_02_ride_vibration[];
extern unsigned char amusement_02_first_ending_cutscene_record[];
extern unsigned char amusement_02_first_ending_cutscene_fades[];
extern unsigned char amusement_02_second_ending_cutscene_record[];
extern unsigned char amusement_02_second_ending_cutscene_fades[];
extern Cue amusement_02_carousel_end_vibration_cues[];
extern char amusement_02_carousel_end_cutscene_record[];
extern char amusement_02_carousel_end_cutscene_fades[];
extern char amusement_02_boss_intro_cutscene_record[];
extern char amusement_02_boss_intro_cutscene_fades[];
extern const SecondaryEntry amusement_02_boss_ride_horse_table[12];
extern const Rows amusement_02_nearby_light_z_positions;
extern const Columns amusement_02_nearby_light_x_positions;
extern const Vector amusement_02_nearby_light_color;
extern const Vector amusement_02_nearby_light_position;
extern const Vector amusement_02_nearby_light_range;
extern int amusement_02_ride_step;
extern int amusement_02_event_step;
extern int D_01f766b8;
extern int amusement_02_boss_room_effect_count;
extern EffectRequest amusement_02_boss_room_effect_request;
extern int amusement_02_carousel_has_started;
extern const Vector amusement_02_carousel_horse_start_rotation;
extern const Vector amusement_02_carousel_collision_position;
extern const Vector amusement_02_curse_hit_position;
extern const Vector amusement_02_boss_ride_horse_start_rotation;
extern const Vector amusement_02_boss_ride_collision_position;
extern float amusement_02_horse_stop_height_max;
extern float amusement_02_horse_stop_height_min;
extern float amusement_02_horse_height_plus_step;
extern float amusement_02_horse_height_minus_step;
extern float amusement_02_horse_restart_angle_step;
extern float amusement_02_horse_restart_angle;
extern int amusement_02_collision_buffer_index;
extern WorkBuffer amusement_02_moved_collision_polygons[12][2];
extern float amusement_02_scrolling_part_heights;
extern float amusement_02_scrolling_part_2_height;
extern float amusement_02_scrolling_part_3_height;
extern unsigned int amusement_02_living_enemy_bits;
extern int amusement_02_room_sound_was_started;
extern Cue *amusement_02_next_vibration_cue;
extern int amusement_02_carousel_end_scene_step;
extern int amusement_02_death_memo_message;
extern unsigned int amusement_02_ride_is_scrolling;
extern unsigned event_flags_768;
extern int amusement_02_carousel_curse_was_triggered;

void amusement_02_add_nearby_lights(void)
{
    const Player *player = character_get_player();
    Rows rows = amusement_02_nearby_light_z_positions;
    Columns columns = amusement_02_nearby_light_x_positions;
    Vector base = amusement_02_nearby_light_color;
    Vector scaled;
    Vector position = amusement_02_nearby_light_position;
    Vector camera;
    Vector color = amusement_02_nearby_light_range;
    Order order[6], swap;
    float scale;
    int i, j;
    register int kOffset, rowOffset, tagBase, row, column;
    float from, to, high, height;

    camera_get_position(&camera);
    from = 0.01f;
    high = 1.0f;
    height = player->height;
    to = -1000.0f;
    scale = math_remap_clamped(from, to, high, from, height);
    if (global_flag_is_set(2))
        return;

    for (i = 0; i < 6; ++i) {
        order[i].index = i;
        order[i].distance = sh3_unary_abs(columns.x[i] - camera.v[0]);
    }

    for (i = 0; i < 5; ++i) {
        for (j = i + 1; j < 6; ++j) {
            if (!(order[i].distance <= order[j].distance)) {
                swap = order[i];
                order[i] = order[j];
                order[j] = swap;
            }
        }
    }

    row = 0;
    rowOffset = 0;
    tagBase = 0;
    do {
        column = 0;
        kOffset = 0;
        do {
            int id = ((const Order *)((const char *)order + kOffset))->index;
            const Vector *basis = &base;
            Vector *result = &scaled;
            float x = columns.x[id];
            float z = *(const float *)((const char *)rows.y + rowOffset);
            position.v[2] = z;
            position.v[0] = x;
            sh3_vu_scale4(result, basis, scale);
            light_add_point_character(&scaled, &color, &position, 0x200 | ((column + tagBase) & 0xff));
            kOffset += sizeof(Order);
        } while (++column < 3);
        rowOffset += sizeof(float);
        tagBase += 2;
    } while (++row < 2);
}

int amusement_02_play_first_ending(void)
{
    int done = 0;
    switch (amusement_02_event_step) {
    case 0:
        player_request_event_action(2);
        amusement_02_event_step = 1;
        /* fall through */
    case 1:
        if (!event_play_cutscene(amusement_02_first_ending_cutscene_record, amusement_02_first_ending_cutscene_fades)) break;
        amusement_02_event_step = 2;
        /* fall through */
    case 2:
        global_flag_set(7);
        if (!sound_stream_is_stopped(2)) break;
        global_flag_clear(7);
        screen_fade_start(2, 0.0f);
        event_start_movie(6, 0, 0);
        event_flags_864 |= 0x04000000u;
        game_data_set_ending(1);
        event_flags_864 &= ~0x20000000u;
        player_request_event_action(0);
        amusement_02_event_step = 0;
        done = 1;
        break;
    }
    return done;
}

int amusement_02_play_second_ending(void)
{
    int done = 0;
    switch (amusement_02_event_step) {
    case 0:
        player_request_event_action(2);
        amusement_02_event_step = 1;
        /* fall through */
    case 1:
        if (!event_play_cutscene(amusement_02_second_ending_cutscene_record, amusement_02_second_ending_cutscene_fades)) {
            effect_drip_run_amusement_02();
            break;
        }
        amusement_02_event_step = 2;
        /* fall through */
    case 2:
        global_flag_set(5);
        global_flag_set(7);
        if (!sound_stream_is_stopped(2)) break;
        global_flag_clear(7);
        screen_fade_start(2, 0.0f);
        event_start_movie(8, 0, 0);
        event_flags_864 &= ~0x20000000u;
        event_flags_864 |= 0x04000000u;
        game_data_set_ending(2);
        player_request_event_action(0);
        amusement_02_event_step = 0;
        done = 1;
        break;
    }
    return done;
}

int amusement_02_read_old_notes(void)
{
    switch(amusement_02_event_step){
    case 0:
        player_request_event_action(2);
        screen_fade_start(3,0.8f);
        event_start_screen_mode();
        amusement_02_event_step=1;
    case 1:
        if(!screen_fade_get_state(2)) return 0;
        amusement_02_event_step=2;
        screen_fade_start(5,0.8f);
    case 2:
        if(!event_show_picture_with_message(0x4c,0x27)) return 0;
        amusement_02_event_step=3;
        screen_fade_start(5,0.8f);
    case 3:
        player_request_event_action(0);
        break;
    }
    amusement_02_event_step=0;
    return 1;
}

int amusement_02_read_death_memo(void)
{
    switch(amusement_02_event_step){
    case 0:
        if(!((event_flags_768>>25)&1)) amusement_02_death_memo_message=0x29;
        else amusement_02_death_memo_message=0x2a;
        player_request_event_action(5);
        amusement_02_event_step=1;
    case 1:
        if(!player_is_event_action_done()) return 0;
        amusement_02_event_step=2;
    case 2:
        if(!event_show_message(amusement_02_death_memo_message)) return 0;
        player_request_event_action(6);
        amusement_02_event_step=3;
    case 3:
        if(!player_is_event_action_done()) return 0;
        player_request_event_action(0);
        amusement_02_event_step=0;
        break;
    }
    return 1;
}

int amusement_02_play_carousel_end_scene(void)
{
    switch(amusement_02_carousel_end_scene_step){
    case 0:
        screen_fade_start(3,0.5f);
        ++amusement_02_carousel_end_scene_step;
        player_request_event_action(2);
        amusement_02_next_vibration_cue=amusement_02_carousel_end_vibration_cues;
    case 1:
        if(!screen_fade_get_state(2)) return 0;
        sound_stream_fade_out(2,1);
        ++amusement_02_carousel_end_scene_step;
        break;
    }
    if(!event_play_cutscene(amusement_02_carousel_end_cutscene_record,amusement_02_carousel_end_cutscene_fades)){
        float time=cutscene_get_frame();
        if(!(amusement_02_next_vibration_cue->time<=0.0f) && amusement_02_next_vibration_cue->time<=time){
            pad_vibration_play(0, 1.0f, amusement_02_next_vibration_cue->event);
            ++amusement_02_next_vibration_cue;
        }
        return 0;
    }
    pad_vibration_stop(0);
    player_request_event_action(0);
    return 1;
}

int amusement_02_play_boss_intro(void)
{
    int result;
    void *object;
    switch (amusement_02_event_step) {
    case 0:
        save_data_store_game(0);
        screen_fade_start(2, 0.0f);
        player_request_event_action(2);
        ++amusement_02_event_step;
        break;
    }
    result = event_play_cutscene(amusement_02_boss_intro_cutscene_record, amusement_02_boss_intro_cutscene_fades);
    if (!result) {
        object = character_find(0x215, 0);
        if (object)
            model_set_visible_parts(object, 3, 0, 0, 0);
        object = character_find(0x215, 0x18d);
        battle_set_character_active(0x215, 0x18d, 0);
        character_set_visible(object, 0);
    } else {
        object = character_find(0x215, 0x18d);
        battle_set_character_active(0x215, 0x18d, 1);
        character_set_visible(object, 1);
        amusement_02_event_step = 0;
        player_request_event_action(0);
        screen_fade_start(5, 0.5f);
        sound_stream_play(0x276a, 3, 1, 1.0f);
    }
    return result;
}

/* SH3_RODATA 0x01f76600 */
void amusement_02_enter_room(void)
{
    extern int amusement_02_carousel_angle;
    extern int amusement_02_carousel_turned_angle;
    extern int amusement_02_carousel_previous_angle;
    extern int amusement_02_carousel_angle_step;
    short room;
    amusement_02_room_sound_was_started = 0;
    if (event_get_movie()) {
        screen_fade_start(2, 0.0f);
        return;
    }
    room = map_get_room();
    amusement_02_event_step = 0;
    D_01f766b8 = 0;
    switch (room) {
    case 234:
        amusement_02_carousel_end_scene_step = 0;
        amusement_02_carousel_curse_was_triggered = 0;
        amusement_02_ride_step = 0;
        amusement_02_carousel_angle = 0;
        amusement_02_carousel_turned_angle = 0;
        amusement_02_carousel_previous_angle = 0;
        amusement_02_carousel_angle_step = 0;
        break;
    case 235:
        camera_set_shake_level(2);
        amusement_02_set_ride_scrolling(1);
        amusement_02_carousel_end_scene_step = 0;
        amusement_02_ride_step = 0;
        amusement_02_carousel_angle = 0;
        amusement_02_carousel_previous_angle = 0;
        amusement_02_set_living_enemy_bits(7);
        amusement_02_scrolling_part_3_height = 0.0f;
        amusement_02_scrolling_part_heights = 8000.0f;
        amusement_02_scrolling_part_2_height = 4000.0f;
        {
            EffectRequest entry = amusement_02_boss_room_effect_request;
            float pos[4];
            pos[0] = 20100.0f;
            pos[1] = -500.0f;
            pos[2] = -99900.0f;
            pos[3] = 1.0f;
            entry.effect_class = 13;
            entry.object_id = 0;
            entry.id_output = 0;
            sceVu0CopyVector(entry.position.v, pos);
            (*(int *)&entry.intensity) = 0;
            entry.variant = amusement_02_boss_room_effect_count;
            amusement_02_boss_room_effect_count++;
            effect_create(&entry);
            pos[0] = 19900.0f;
            pos[2] = -99900.0f;
            sceVu0CopyVector(entry.position.v, pos);
            entry.variant = amusement_02_boss_room_effect_count;
            amusement_02_boss_room_effect_count++;
            effect_create(&entry);
            pos[0] = 20100.0f;
            pos[2] = -100100.0f;
            sceVu0CopyVector(entry.position.v, pos);
            entry.variant = amusement_02_boss_room_effect_count;
            amusement_02_boss_room_effect_count++;
            effect_create(&entry);
            pos[0] = 19900.0f;
            pos[2] = -100100.0f;
            sceVu0CopyVector(entry.position.v, pos);
            entry.variant = amusement_02_boss_room_effect_count;
            amusement_02_boss_room_effect_count++;
            effect_create(&entry);
        }
        break;
    case 236:
        camera_set_shake_level(0);
        break;
    case 232: case 233: case 237: default: break;
    }
}

void amusement_02_start_room_sound(void)
{
    amusement_02_room_sound_was_started=1;
    switch((short)map_get_room()){
    case 0xea:
        sound_se_play(0x4a48,1.0f,0.0f);
        break;
    }
}

/* SH3_RODATA 0x01f76620 */
/* SH3_RODATA 0x01f76640 */
static inline void copy_vector(const Vector *source, Vector *destination)
{
    sh3_transfer_quad(source,destination);
}
static inline void read_transform(Matrix *matrix,const int *id)
{
    background_part_get_original_matrix(*id, matrix);
}
static inline void write_transform(const Matrix *matrix, const int *id)
{
    background_part_set_matrix(*id, matrix);
}
static inline int play_feedback(float angle, float gain, int cue)
{
    return sound_se_play(cue, gain, angle);
}
/* Order the two sampled heights. */
static inline void update_limits(void)
{
    float left = amusement_02_horse_height_minus_step;
    float right = amusement_02_horse_height_plus_step;

    amusement_02_horse_stop_height_min = left > right ? right : left;
    amusement_02_horse_stop_height_max = left > right ? left : right;
}
void amusement_02_update_room(void)
{
    extern unsigned int amusement_02_living_horse_bits[2];
    extern unsigned int amusement_02_moving_horse_bits[2];
    extern float amusement_02_carousel_angle;
    extern float amusement_02_carousel_angle_step;
    extern float amusement_02_carousel_turned_angle;
    extern float amusement_02_carousel_previous_angle;
    extern const RideEntry amusement_02_carousel_horse_table[12];
    extern Actor *character_find(int, int);
    Matrix track_transform;
    const Matrix *model_list[4];
    int model_count[4];
    Matrix ride_transform;
    Vector rotation, animation_origin;
    Spawn spawn;
    Vector sound_position;
    const Matrix *secondary_models[4];
    int secondary_count[4];
    Matrix secondary_transform;
    Vector secondary_rotation, secondary_origin;
    short scene;
    const Vector *sourceVector;
    Vector *destinationVector;

    scene = (short)map_get_room();
    if (amusement_02_room_sound_was_started == 0)
        amusement_02_start_room_sound();

    switch (scene) {
    case 0xe8:
        if (player_is_fall_prevented() == 1)
            collision_add_dynamic_walls(amusement_02_room_232_guard_walls);
        break;
    case 0xe9:
        event_set_map_part_flag(1);
        if (player_is_fall_prevented() == 1)
            collision_add_dynamic_walls(amusement_02_room_233_guard_walls);
        break;
    case 0xea: {
        Actor *actor;
        float angle;
        int i;
        rotation = amusement_02_carousel_horse_start_rotation;
        animation_origin = amusement_02_carousel_collision_position;
        amusement_02_carousel_previous_angle = amusement_02_carousel_angle;
        if (amusement_02_carousel_has_started) {
            if (amusement_02_carousel_angle_step < 0.5f * frame_get_seconds()) {
                amusement_02_carousel_angle_step += (0.25f * amusement_02_carousel_angle_step) * frame_get_seconds();
                if (!(amusement_02_carousel_angle_step <= 0.5f * frame_get_seconds()))
                    amusement_02_carousel_angle_step = 0.5f * frame_get_seconds();
            }
            amusement_02_carousel_angle = math_wrap_angle(amusement_02_carousel_angle - amusement_02_carousel_angle_step);
            amusement_02_carousel_turned_angle += amusement_02_carousel_angle_step;
        }
        switch (amusement_02_ride_step) {
        case 0: {
            amusement_02_carousel_has_started = 0;
            amusement_02_living_horse_bits[0] = 0;
            amusement_02_carousel_angle_step = 0.002f;
            amusement_02_moving_horse_bits[0] = 0;
            game_timer_start();
            amusement_02_collision_buffer_index = 0;
            for (i = 0; i < 12; i++) {
                unsigned int bit;
                if (i == 4)
                    continue;
                bit = 1u << (i & 31);
                amusement_02_living_horse_bits[i >> 5] |= bit;
                amusement_02_moving_horse_bits[i >> 5] |= bit;
                actor = character_find(0x20c, amusement_02_carousel_horse_table[i].id);
                if (actor) {
                    event_get_locator_matrices(model_list, model_count, amusement_02_carousel_horse_table[i].model);
                    event_get_character_facing(0x20c, 0, model_list[0], &rotation);
                    sh3_copy_quad(&actor->position, &model_list[0]->row[3]);
                    sh3_copy_quad(&actor->rotation, &rotation);
                    character_set_visible(actor, 0);
                    battle_set_character_active(0x20c, (unsigned short)amusement_02_carousel_horse_table[i].id, 1);
                } else {
                    memory_clear(&spawn, sizeof(spawn));
                    spawn.group = 0x20c;
                    spawn.id = amusement_02_carousel_horse_table[i].id;
                    event_get_locator_matrices(model_list, model_count, amusement_02_carousel_horse_table[i].model);
                    event_get_character_facing(0x20c, 0, model_list[0], &rotation);
                    sh3_copy_quad(&spawn.position, &model_list[0]->row[3]);
                    copy_vector(sourceVector=&rotation,destinationVector=&spawn.rotation);
                    spawn.mode = 0;
                    spawn.parameter = amusement_02_carousel_horse_table[i].parameter;
                    character_spawn(&spawn);
                    character_set_visible(character_find(0x20c, amusement_02_carousel_horse_table[i].id), 0);
                    battle_set_character_active(0x20c, (unsigned short)amusement_02_carousel_horse_table[i].id, 1);
                }
            }
            ++amusement_02_ride_step;
            break;
        }
        case 1: {
            if (game_timer_has_passed(6.0f)) {
                if (!amusement_02_carousel_has_started) {
                    play_feedback(0.0f, 1.0f, 0x4a58);
                    sound_stream_play(0x2770, 3, 0, 0.0f);
                }
                amusement_02_carousel_has_started = 1;
            }
            for (i = 0; i < 12; i++) {
                if (i == 4) {
                    event_get_locator_matrices(model_list, model_count, amusement_02_carousel_horse_table[i].model);
                    animation_origin.v[1] = model_list[0]->row[3].v[1];
                    collision_add_moved_dynamic_extra(&amusement_02_carousel_collision_polygons[amusement_02_carousel_horse_table[i].animation], &amusement_02_moved_collision_polygons[i][amusement_02_collision_buffer_index], &animation_origin);
                    continue;
                }

                actor = character_find(0x20c, amusement_02_carousel_horse_table[i].id);
                if (battle_is_character_dead(actor) == 0) {
                    actor->position.v[1] = 200.0f * math_sin(
                        math_wrap_angle(2.0f * amusement_02_carousel_angle + 0.5235988f * (float)i)) - 125.0f;
                    read_transform(&ride_transform, &amusement_02_carousel_horse_table[i].transform);
                    ride_transform.row[3].v[1] = actor->position.v[1];
                    write_transform(&ride_transform, &amusement_02_carousel_horse_table[i].transform);
                } else {
                    float phase;
                    unsigned int keep;
                    amusement_02_horse_height_minus_step = 200.0f * math_sin(
                        math_wrap_angle(2.0f * -amusement_02_carousel_angle_step + (phase = 0.5235988f * (float)i))) - 125.0f;
                    amusement_02_horse_height_plus_step = 200.0f * math_sin(
                        math_wrap_angle(2.0f * amusement_02_carousel_angle_step + phase)) - 125.0f;
                    update_limits();
                    if (amusement_02_horse_stop_height_min == amusement_02_horse_stop_height_max || amusement_02_horse_stop_height_max - amusement_02_horse_stop_height_min < 0.005f) {
                        float mid = 200.0f * math_sin(math_wrap_angle(phase)) - 125.0f;
                        amusement_02_horse_stop_height_min = amusement_02_horse_height_minus_step - mid;
                        {
                            float margin = 1.01f * amusement_02_horse_stop_height_min;
                            amusement_02_horse_height_minus_step -= margin;
                            amusement_02_horse_height_plus_step += margin;
                        }
                    update_limits();
                    }

                    keep = ~(1u << (i & 31));
                    amusement_02_living_horse_bits[i >> 5] &= keep;
                    if (!(actor->position.v[1] <= amusement_02_horse_stop_height_min) &&
                        actor->position.v[1] < amusement_02_horse_stop_height_max) {
                        actor->position.v[1] = 200.0f * math_sin(math_wrap_angle(phase)) - 125.0f;
                        animation_origin.v[1] = actor->position.v[1];
                        collision_add_moved_dynamic_extra(&amusement_02_carousel_collision_polygons[amusement_02_carousel_horse_table[i].animation], &amusement_02_moved_collision_polygons[i][amusement_02_collision_buffer_index], &animation_origin);
                        amusement_02_collision_buffer_index = amusement_02_collision_buffer_index ? 0 : 1;
                        amusement_02_moving_horse_bits[i >> 5] &= keep;
                    } else {
                        actor->position.v[1] = 200.0f * math_sin(
                            math_wrap_angle(2.0f * amusement_02_carousel_angle + phase)) - 125.0f;
                        read_transform(&ride_transform, &amusement_02_carousel_horse_table[i].transform);
                        ride_transform.row[3].v[1] = actor->position.v[1];
                        write_transform(&ride_transform, &amusement_02_carousel_horse_table[i].transform);
                    }
                }
                if (amusement_02_carousel_has_started)
                    battle_set_character_active(0x20c, (unsigned short)amusement_02_carousel_horse_table[i].id, 1);
                else
                    battle_set_character_active(0x20c, (unsigned short)amusement_02_carousel_horse_table[i].id, 0);
            }

            if (amusement_02_carousel_has_started) {
                if (!character_has_living_enemy() && !(event_flags_768 & 1) && amusement_02_moving_horse_bits[0] == 0) {
                    game_timer_start();
                    amusement_02_ride_step += 3;
                } else if (!(amusement_02_carousel_turned_angle < 326.72565f) && amusement_02_living_horse_bits[0] != 0) {
                    effect_request_screen_pulse();
                    game_timer_start();
                    ++amusement_02_ride_step;
                }
            }
            break;
        }
        case 2:
            if (game_timer_has_passed(3.0f)) {
                ++amusement_02_ride_step;
                amusement_02_carousel_curse_was_triggered = 1;
            }
            break;
        case 3:
            sound_position = amusement_02_curse_hit_position;
            battle_damage_player(0xdd, &sound_position, 1.0f);
            break;
        case 4:
            if (!game_timer_has_passed(3.0f) || amusement_02_carousel_angle <= -amusement_02_carousel_angle_step ||
                !(amusement_02_carousel_angle < amusement_02_carousel_angle_step))
                break;
            amusement_02_horse_restart_angle = 0.0f;
            amusement_02_horse_restart_angle_step = 0.002f;
            ++amusement_02_ride_step;
            game_timer_start();
            play_feedback(angle = 0.0f, 1.0f, 0x4a58);
            /* Fall through to the first frame of deceleration. */
        case 5: {
            int index;
            if (amusement_02_horse_restart_angle_step < amusement_02_carousel_angle_step) {
                amusement_02_horse_restart_angle_step += (0.25f * amusement_02_horse_restart_angle_step) * frame_get_seconds();
                if (!(amusement_02_horse_restart_angle_step <= amusement_02_carousel_angle_step))
                    amusement_02_horse_restart_angle_step = amusement_02_carousel_angle_step;
            }
            amusement_02_horse_restart_angle = math_wrap_angle(amusement_02_horse_restart_angle - amusement_02_horse_restart_angle_step);

            for (index = 0; index < 12; index++) {
                if (index == 4) {
                    read_transform(&ride_transform, &amusement_02_carousel_horse_table[index].transform);
                    ride_transform.row[3].v[1] = 200.0f * math_sin(
                        math_wrap_angle(2.0f * amusement_02_horse_restart_angle + 0.5235988f * (float)index)) - 125.0f;
                    write_transform(&ride_transform, &amusement_02_carousel_horse_table[index].transform);
                    animation_origin.v[1] = ride_transform.row[3].v[1];
                    collision_add_moved_dynamic_extra(&amusement_02_carousel_collision_polygons[amusement_02_carousel_horse_table[index].animation], &amusement_02_moved_collision_polygons[index][amusement_02_collision_buffer_index], &animation_origin);
                    amusement_02_collision_buffer_index = amusement_02_collision_buffer_index ? 0 : 1;
                } else {
                    actor = character_find(0x20c, amusement_02_carousel_horse_table[index].id);
                    actor->position.v[1] = 200.0f * math_sin(
                        math_wrap_angle(2.0f * amusement_02_horse_restart_angle + 0.5235988f * (float)index)) - 125.0f;
                    read_transform(&ride_transform, &amusement_02_carousel_horse_table[index].transform);
                    ride_transform.row[3].v[1] = actor->position.v[1];
                    write_transform(&ride_transform, &amusement_02_carousel_horse_table[index].transform);
                    animation_origin.v[1] = actor->position.v[1];
                    collision_add_moved_dynamic_extra(&amusement_02_carousel_collision_polygons[amusement_02_carousel_horse_table[index].animation], &amusement_02_moved_collision_polygons[index][amusement_02_collision_buffer_index], &animation_origin);
                    amusement_02_collision_buffer_index = amusement_02_collision_buffer_index ? 0 : 1;
                }
            }
            if (game_timer_has_passed(8.0f)) {
                event_flags_768 |= 1;
                ++amusement_02_ride_step;
            }
            break;
        }
        case 6:
            break;
        }
        background_part_rotate_y(0xe, amusement_02_carousel_angle);
        if (amusement_02_carousel_has_started)
            pad_vibration_play(0, 1.0f, amusement_02_ride_vibration);
        break;
    }
    case 0xeb: {
        Actor *actor;
        int slot;
        secondary_rotation = amusement_02_boss_ride_horse_start_rotation;
        secondary_origin = amusement_02_boss_ride_collision_position;
        pad_vibration_play(0, 1.0f, amusement_02_ride_vibration);

        switch (amusement_02_ride_step) {
        case 0:
            for (slot = 0; slot < 12; slot++) {
                if (amusement_02_boss_ride_horse_table[slot].id) {
                    actor = character_find(0x209, (short)amusement_02_boss_ride_horse_table[slot].id);
                    event_get_locator_matrices(secondary_models, secondary_count, amusement_02_boss_ride_horse_table[slot].model);
                    sh3_store_matrix4(secondary_models[0],&secondary_transform);
                    sh3_copy_quad(&actor->position, &secondary_transform.row[3]);
                    event_get_character_facing(0x209, 0, secondary_models[0], &secondary_rotation);
                    sh3_copy_quad(&actor->rotation, &secondary_rotation);
                    actor->rotation.v[1] = math_wrap_angle(3.1415927f + actor->rotation.v[1]);
                    character_set_visible(actor, 1);
                    battle_set_character_active(0x209, (unsigned short)amusement_02_boss_ride_horse_table[slot].id, 1);
                }
            }
            ++amusement_02_ride_step;
            break;
        case 1:
            for (slot = 0; slot < 12; slot++) {
                if (amusement_02_boss_ride_horse_table[slot].id) {
                    actor = character_find(0x209, (short)amusement_02_boss_ride_horse_table[slot].id);
                    actor->position.v[1] = 200.0f * math_sin(
                        math_wrap_angle(2.0f * amusement_02_carousel_angle + 1.0471976f * (float)slot)) - 10.0f;
                    secondary_origin.v[1] = actor->position.v[1];
                    collision_add_moved_dynamic_extra(&amusement_02_carousel_collision_polygons[amusement_02_boss_ride_horse_table[slot].animation], &amusement_02_moved_collision_polygons[slot][amusement_02_collision_buffer_index], &secondary_origin);
                } else {
                    read_transform(&secondary_transform, &amusement_02_boss_ride_horse_table[slot].transform);
                    secondary_transform.row[3].v[1] = 200.0f * math_sin(
                        math_wrap_angle(2.0f * amusement_02_carousel_angle + 1.0471976f * (float)slot)) - 10.0f;
                    write_transform(&secondary_transform, &amusement_02_boss_ride_horse_table[slot].transform);
                    secondary_origin.v[1] = secondary_transform.row[3].v[1];
                    collision_add_moved_dynamic_extra(&amusement_02_boss_ride_collision_polygons[amusement_02_boss_ride_horse_table[slot].animation], &amusement_02_moved_collision_polygons[slot][amusement_02_collision_buffer_index], &secondary_origin);
                }
            }
            amusement_02_collision_buffer_index = amusement_02_collision_buffer_index ? 0 : 1;
            break;
        }

        if (amusement_02_is_ride_scrolling()) {
            amusement_02_carousel_previous_angle = amusement_02_carousel_angle;
            amusement_02_carousel_angle = math_wrap_angle(amusement_02_carousel_angle - 0.5f * frame_get_seconds());

            amusement_02_scrolling_part_heights -= 925.0f * frame_get_seconds();
            if (amusement_02_scrolling_part_heights < -6000.0f)
                amusement_02_scrolling_part_heights += 12000.0f;
            background_part_rotate_y(1, amusement_02_carousel_angle);
            background_part_get_matrix(1, &track_transform);
            track_transform.row[3].v[1] = amusement_02_scrolling_part_heights;
            background_part_set_matrix(1, &track_transform);

            amusement_02_scrolling_part_2_height -= 925.0f * frame_get_seconds();
            if (amusement_02_scrolling_part_2_height < -6000.0f)
                amusement_02_scrolling_part_2_height += 12000.0f;
            background_part_rotate_y(2, amusement_02_carousel_angle);
            background_part_get_matrix(2, &track_transform);
            track_transform.row[3].v[1] = amusement_02_scrolling_part_2_height;
            background_part_set_matrix(2, &track_transform);

            amusement_02_scrolling_part_3_height -= 925.0f * frame_get_seconds();
            if (amusement_02_scrolling_part_3_height < -6000.0f)
                amusement_02_scrolling_part_3_height += 12000.0f;
            background_part_rotate_y(3, amusement_02_carousel_angle);
            background_part_get_matrix(3, &track_transform);
            track_transform.row[3].v[1] = amusement_02_scrolling_part_3_height;
            background_part_set_matrix(3, &track_transform);
        }
        if (enemy_is_boss_defeated(4) && ((event_flags_768 >> 2) & 1) == 0)
            event_flags_768 |= 4;
        break;
    }
    case 0xec:
    case 0xed:
    case 0xee:
        break;
    case 0xef:
        amusement_02_add_nearby_lights();
        if (((event_flags_768 >> 26) & 1) && ((event_flags_768 >> 27) & 1) &&
            ((event_flags_768 >> 28) & 1) && ((event_flags_768 >> 29) & 1))
            event_flags_1472 |= 0x02000000;
        break;
    }
}

void amusement_02_set_ride_scrolling(unsigned int x) { amusement_02_ride_is_scrolling=x; }

unsigned int amusement_02_is_ride_scrolling(void) { return amusement_02_ride_is_scrolling; }

void amusement_02_set_living_enemy_bits(unsigned int x) { amusement_02_living_enemy_bits=x; }

unsigned int amusement_02_get_living_enemy_bits(void) { return amusement_02_living_enemy_bits; }

float amusement_02_get_carousel_angle(void) {
    extern float amusement_02_carousel_angle; return amusement_02_carousel_angle; }

unsigned int amusement_02_is_curse_triggered(void) {
     return ((unsigned int)amusement_02_carousel_curse_was_triggered); }

int amusement_02_examine_horse(int index)
{
    extern Entry_f6f560 amusement_02_carousel_horse_table[12];
    extern unsigned amusement_02_moving_horse_bits[];
    extern unsigned amusement_02_living_horse_bits[];
    int result = 0;
    int i;
    if (!amusement_02_moving_horse_bits[0])
        return 1;
    if (!amusement_02_carousel_has_started)
        return 1;
    switch (amusement_02_event_step) {
    case 0:
        player_request_event_action(2);
        ++amusement_02_event_step;
        return 0;
    }
    switch (index) {
    case 4:
        for (i = 0; i < 12; ++i) {
            if (i != 4) {
                void *actor = character_find(0x20c, amusement_02_carousel_horse_table[i].id);
                if (battle_is_character_dead(actor))
                    ++result;
            }
        }
        if (result)
            result = event_show_message(0x2c);
        else
            result = event_show_message(0x2b);
        break;
    default:
        character_find(0x20c, amusement_02_carousel_horse_table[index].id);
        if (!((amusement_02_moving_horse_bits[index >> 5] >> (index & 31)) & 1)) {
            result = event_show_message(0x2f);
        } else if (!((event_flags_768 >> 24) & 1) && ((amusement_02_living_horse_bits[index >> 5] >> (index & 31)) & 1)) {
            event_flags_768 |= 1u << 24;
            result = event_show_message(0x2d);
        } else {
            result = event_show_message(0x2e);
        }
    }
    if (result) {
        player_request_event_action(0);
        amusement_02_event_step = 0;
    }
    return result;
}

 void amusement_02_examine_horse_0(void) {
     amusement_02_examine_horse(0); }

 void amusement_02_examine_horse_1(void) {
     amusement_02_examine_horse(0x1); }

 void amusement_02_examine_horse_2(void) {
     amusement_02_examine_horse(0x2); }

 void amusement_02_examine_horse_3(void) {
     amusement_02_examine_horse(0x3); }

 void amusement_02_examine_horse_4(void) {
     amusement_02_examine_horse(0x4); }

 void amusement_02_examine_horse_5(void) {
     amusement_02_examine_horse(0x5); }

 void amusement_02_examine_horse_6(void) {
     amusement_02_examine_horse(0x6); }

 void amusement_02_examine_horse_7(void) {
     amusement_02_examine_horse(0x7); }

 void amusement_02_examine_horse_8(void) {
     amusement_02_examine_horse(0x8); }

 void amusement_02_examine_horse_9(void) {
     amusement_02_examine_horse(0x9); }

 void amusement_02_examine_horse_10(void) {
     amusement_02_examine_horse(0xa); }

 void amusement_02_examine_horse_11(void) {
     amusement_02_examine_horse(0xb); }
