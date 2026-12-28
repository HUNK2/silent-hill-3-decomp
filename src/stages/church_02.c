/* Stage file church_02. */

#include "character.h"
#include "vector.h"
#include "ps2-helpers/ee-matrix-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-store-v1.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "ps2-helpers/ee-unary-v1.h"
#include "stages/church_02.h"
#include "game/camera/camera_control.h"
#include "game/camera/camera_modes.h"
#include "game/character/character_claudia.h"
#include "game/character/character_data_load.h"
#include "game/character/event_actor_motion.h"
#include "game/combat/battle_interface.h"
#include "game/cutscene/cutscene_play.h"
#include "game/cutscene/cutscene_screen_effects.h"
#include "game/effect/blood_pool_effect.h"
#include "game/effect/drip_splash_effect.h"
#include "game/effect/screen_fade.h"
#include "game/event/event_common.h"
#include "game/file/file_server_requests.h"
#include "game/input/cursor_hit_areas.h"
#include "game/input/screen_cursor.h"
#include "game/inventory/inventory.h"
#include "game/item/item_popup.h"
#include "game/lighting/light_manager.h"
#include "game/lighting/shadow_volume.h"
#include "game/main/frame_time.h"
#include "game/main/game_timer.h"
#include "game/main/global_flags.h"
#include "game/main/mode_stack.h"
#include "game/map/map_part_transform.h"
#include "game/map/room_lookup.h"
#include "game/menu/message_file.h"
#include "game/player/player_access.h"
#include "game/save/game_data.h"
#include "game/sound/sd_sound_control.h"
#include "game/stage/scene_environment.h"
#include "game/texture/character_texture_requests.h"

#define CHECK(n) ((event_flags_0[(n) >> 5] >> ((n) & 31)) & 1)
#define SET(n) (event_flags_0[(n) >> 5] |= 1u << ((n) & 31))
#define CLEAR(n) (event_flags_0[(n) >> 5] &= ~(1u << ((n) & 31)))

typedef struct Header Header;
typedef struct Draw Draw;
typedef struct Cue Cue;
typedef struct Actor Actor;
typedef struct Entry Entry;

/* Assumed five movable puzzle pieces. The source texture descriptor and
   layer table have provisional field names. State transitions assume valid
   item IDs and coordinates supplied by the stage event code. */
struct Header {
    void *texture;
    int first;
    int last;
    short layer;
    short flags;
};
/* Stage sprite fields inferred from write sizes and fixed-point coordinates.
   Assumes valid indices, finite animation values and in-range dimensions. */
struct Draw {
    void *texture;
    int first;
    int last;
    short x0;
    short y0;
    short x1;
    short y1;
    short x2;
    short y2;
    short x3;
    short y3;
    int u0;
    int v0;
    int u1;
    int v1;
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char alpha;
    unsigned char blend[5];
    char unknown[11];
    short layer;
    short flags;
};
typedef float VectorView[4] __attribute__((aligned(16)));
/* Provisional event, character, and cue types. */
struct Cue {
    float time;
    void *data;
};
struct Actor {
    char unknown[12];
    short kind;
    short id;
    char reserved10[0x10];
    float position[4];
    float rotation[4];
};
typedef struct {
    unsigned int flags;
    unsigned short id, slot;
    unsigned char pad08[8];
    VectorView position, orientation;
    unsigned char pad30[0x10];
} Spawn;
/* Five 12-byte records. The second word holds the ID. */
/* Provisional inventory and selection state. Earlier verified functions share the scene. Original source grouping is uncertain. */
struct Entry {
    int card;
    int slot;
    int state;
};
typedef struct { int state, data[2]; } EventState;
typedef struct { int x, y, width, height; } Position;
typedef struct { short layer,flags; } Layer;
typedef struct {
    unsigned char before[12];
    short xy[4];
    unsigned char middle[24];
    unsigned char red,green,blue;
    unsigned char after[17];
    short depth,flags;
} Packet;
/* Cue type and output buffer sizes inferred from church_01 event and stack layout. */

typedef struct { int id; float at; int extra; } Cue_f71710;

typedef struct { Vec4 row[4]; } Matrix_f71a20;
typedef Vector Matrix_f71cb0[4];
typedef struct {
    unsigned char pad00[0x20];
    Vector position, rotation;
} Actor_f71cb0;
/* The transform and scene object layouts are inferred from their accesses. */

typedef struct { Quad row[4]; } Matrix_f72b30;

typedef struct { Vec4 points[4]; } LightGroup;
typedef struct {
    char pad00[0x2f8];
    unsigned card_slots[5];
} SceneFlags;

extern void sceVu0InversMatrix(Matrix_f71a20 *, const Matrix_f71a20 *);
extern void sceVu0CopyVector(Vec4 *, const Vec4 *);
extern int character_delete(int, unsigned short);
extern void *character_find(int, int);
extern void character_get_joint_matrix(float (*)[4], short, short, int);
extern int pad_is_action_on_in_mode(int, int, int, int);
extern void pad_vibration_play(int, float, const void *);
extern void pad_vibration_stop(int);
extern void message_reset_style(void);
extern void message_draw(void *, unsigned short, short, short);
extern int sound_se_play_at(int,Vector *,int,int,float,float);
extern void *character_spawn(const Spawn *);
extern int event_play_cutscene(void *,void *);
extern void event_get_locator_matrices(Matrix **,int *,int);
extern int event_get_character_facing(int, int, const Matrix_f72b30 *, Quad *);
extern int event_sound_start_loop(int, const Quad *, int, int, float, float);
extern void picture_load(int);
extern int picture_load_to_buffer(int, int);
extern void picture_queue_draw(Draw *);
extern void picture_queue_upload(Header *);
extern void picture_draw(Packet *);
extern void *picture_get_buffer(int);
extern Header *picture_get_upload(int);
extern Draw *picture_get_sprite(int);
extern int game_data_is_extra_new_game(void);
extern float math_wrap_angle(float);
extern float math_cos(float);
extern int math_random_int(void);
extern void memory_clear(void *, int);
extern void collision_add_moved_floors(const char *, const Vector *);
extern void camera_set_callback(void *, int, int);
extern void background_part_set_matrix(int, const Matrix_f71cb0 *);
extern int background_part_copy_base_matrix(int, Matrix_f71a20 *);
extern void light_add_point_character(const Vec4 *, const Vec4 *, const Vec4 *, int);
extern void light_add_point_world(const Vec4 *, const Vec4 *, const Vec4 *, int);
extern void character_set_visible(void *, int);
extern void deferred_callback_add(void *, void *, int);
extern void effect_request_footprint(Vector *,int,float);
extern int math_matrix_to_angles_negated(Matrix *, Vector *);
extern unsigned event_flags_32;
extern unsigned event_flags_800;
extern unsigned event_flags_864;
extern unsigned event_flags_1472;
extern unsigned event_flags_3200;
extern int tarot_card_slots[];
extern int church_02_footprint_step;
extern int church_02_play_intro_scene(void);
static int church_02_tarot_find_card_in_slot(int id);
static int church_02_get_tarot_card_slot(int i);
extern char church_02_tarot_draw_outline_alt[];
extern unsigned char church_02_lift_camera_alt[];
extern const char church_02_lift_floors[];
extern char church_02_intro_cutscene_record[];
extern char church_02_intro_cutscene_fades[];
extern char church_02_moon_card_cutscene_record[];
extern char church_02_moon_card_cutscene_fades[];
extern char church_02_book_page_sounds[];
extern char church_02_fathers_diary_page_sounds[];
extern char church_02_sketchbook_page_sounds[];
extern Cue church_02_claudia_vincent_vibration_cues[];
extern char church_02_claudia_vincent_cutscene_record[];
extern char church_02_claudia_vincent_cutscene_fades[];
extern const VectorView church_02_claudia_after_scene_position;
extern const VectorView church_02_vincent_after_scene_position;
extern const VectorView church_02_actor_1033_after_scene_position;
extern const VectorView church_02_claudia_after_scene_rotation;
extern const VectorView church_02_vincent_after_scene_rotation;
extern const VectorView church_02_actor_1033_after_scene_rotation;
extern Cue church_02_death_vibration_cues[];
extern char church_02_death_cutscene_record[];
extern char church_02_death_cutscene_fades[];
extern Cue church_02_pendant_vibration_cues[];
extern char church_02_pendant_cutscene_record[];
extern char church_02_pendant_cutscene_fades[];
extern char church_02_post_pendant_cutscene_record[];
extern char church_02_post_pendant_cutscene_fades[];
extern Layer church_02_tarot_state_draw_layers[];
extern int church_02_tarot_card_picture_lefts[];
extern Position church_02_tarot_slot_rects[];
extern int church_02_tarot_card_items_in_save_order[];
extern int church_02_tarot_card_item_numbers[];
extern float church_02_tarot_card_blink_phases[];
extern int church_02_tarot_solutions[][5];
extern unsigned char church_02_tarot_card_name_half_widths[][5];
extern Cue_f71710 church_02_footprint_list[];
extern const char church_02_lift_ride_begin_vibration[];
extern const char church_02_lift_start_stop_vibration[];
extern const char church_02_lift_moving_vibration[];
extern const float church_02_prop_sound_times[];
extern int church_02_extra_enemy_numbers[];
extern const Vector church_02_spinning_parts_sound_start_position;
extern int church_02_event_step;
extern int church_02_pendant_textures_were_set;
extern int church_02_tarot_input_step;
extern int church_02_footprint_update_step;
extern Vector church_02_footprint_initial_angles;
extern const Vector church_02_lift_floor_initial_offset;
extern float church_02_room_264_wait_elapsed_seconds;
extern float church_02_spinning_part_1_angle;
extern float church_02_spinning_part_2_angle;
extern const Vector church_02_room_259_prop_initial_rotation;
extern const Vector church_02_room_260_prop_initial_rotation;
extern int church_02_prop_loop_sound_handle;
extern int church_02_spinning_parts_sound_handle;
extern int church_02_prop_sound_id;
extern float *church_02_prop_sound_next_time;
extern float church_02_prop_sound_elapsed_seconds;
extern float church_02_lift_cruise_seconds;
extern int church_02_lift_sound_handle;
extern float church_02_lift_elapsed_seconds;
extern float church_02_lift_speed;
extern float church_02_lift_end_height;
extern float church_02_lift_start_height;
extern float church_02_footprint_elapsed_seconds;
extern int church_02_footprint_entry_index;
extern Header church_02_tarot_card_uploads[];
extern Draw church_02_tarot_card_draws[];
extern int church_02_tarot_state_10_slot;
extern int church_02_tarot_target_slot;
extern int church_02_tarot_picked_board_card;
extern int church_02_tarot_picked_hand_card;
extern int church_02_tarot_used_card_item;
extern int church_02_pendant_scene_frame;
extern float church_02_pendant_loop_vibration_frames;
extern Cue *church_02_pendant_loop_vibration_cue;
extern Cue *church_02_pendant_vibration_cue;
extern float church_02_death_loop_vibration_frames;
extern Cue *church_02_death_loop_vibration_cue;
extern Cue *church_02_death_vibration_cue;
extern float church_02_claudia_vincent_loop_vibration_frames;
extern Cue *church_02_claudia_vincent_loop_vibration_cue;
extern Cue *church_02_claudia_vincent_vibration_cue;
extern float church_02_card_overlay_opacity;
extern int D_01f778f0;
extern int church_02_memo_book_message;
extern unsigned event_flags_832;
extern Cue church_02_scene_loop_vibration_cues[];
extern int church_02_room_is_started;
extern struct { unsigned char work[0x200]; unsigned flags[64]; } inventory_state;
extern int cursor_areas_add(unsigned short, float, float, float, float);
extern unsigned event_flags_64;
extern const char church_02_room_260_before_intro_walls[];
extern const char church_02_room_254_fall_guard_walls[];
extern const char church_02_room_258_fall_guard_walls_a[];
extern const char church_02_room_258_fall_guard_walls_b[];
extern const char church_02_room_264_after_pendant_walls_a[];
extern const char church_02_room_264_after_pendant_walls_b[];
extern const char church_02_room_264_before_pendant_walls[];
extern const char church_02_room_264_after_pendant_floors_a[];
extern const char church_02_room_264_after_pendant_floors_b[];
extern const char church_02_room_264_before_pendant_floors[];
extern const Vector church_02_spinning_parts_sound_position;
extern int church_02_tarot_card_map_parts[];
extern int church_02_tarot_board_locators[];
extern void collision_add_dynamic_walls(const void *);
extern void collision_add_dynamic_floors(const void *);
extern int character_is_animation_finished(Character *);
extern void event_sound_update_loop(int, const Quad *, int, int, int, float, float);
extern void sceVu0UnitMatrix(Matrix_f72b30 *);

/* SH3_RODATA 0x01f774d0 */
int church_02_ride_lift(void)
{
    extern void event_get_locator_matrices(const Matrix_f71cb0 **, void *, int);
    extern int background_part_copy_base_matrix(int, Matrix_f71cb0 *);
    extern Actor_f71cb0 *character_find(int, int);
    extern void pad_vibration_play(int, float, const char *);
    Matrix_f71cb0 motion;
    const Matrix_f71cb0 *sources[4] __attribute__((aligned(16)));
    unsigned char scratch[16] __attribute__((aligned(16)));
    Vector point = church_02_lift_floor_initial_offset;
    Actor_f71cb0 *actor;
    float *height;
    float finalHeight;
    int done = 0;
    switch (church_02_event_step) {
    case 0:
        player_request_event_action(0);
        player_request_event_action(2);
        if ((event_flags_832 >> 12) & 1) {
            event_get_locator_matrices(sources, scratch, 7);
            sh3_store_matrix4(sources[0], &motion);
            background_part_set_matrix(1, &motion);
            height = &motion[3].f.y;
            church_02_lift_start_height = *height;
            event_get_locator_matrices(sources, scratch, 8);
            sh3_store_matrix4(sources[0], &motion);
            church_02_lift_end_height = *height;
        } else {
            event_get_locator_matrices(sources, scratch, 8);
            sh3_store_matrix4(sources[0], &motion);
            background_part_set_matrix(1, &motion);
            height = &motion[3].f.y;
            church_02_lift_start_height = *height;
            event_get_locator_matrices(sources, scratch, 7);
            sh3_store_matrix4(sources[0], &motion);
            church_02_lift_end_height = *height;
        }
        actor = character_find(0x100, -1);
        actor->position.f.x = 97365.828125f;
        actor->position.f.y = church_02_lift_start_height;
        actor->position.f.z = 19799.830078125f;
        actor->rotation.f.y = -1.5707964f;
        point.f.y = church_02_lift_start_height;
        collision_add_moved_floors(church_02_lift_floors, &point);
        church_02_lift_elapsed_seconds = 0.0f;
        church_02_lift_speed = 0.0f;
        church_02_lift_cruise_seconds = ((sh3_unary_abs(church_02_lift_end_height - church_02_lift_start_height) - 399.97498f)
                      - 399.97498f) / 750.0f;
        screen_fade_start(5, 0.8f);
        church_02_set_lift_camera();
        church_02_event_step = 1;
        pad_vibration_play(0, 1.0f, church_02_lift_ride_begin_vibration);
        break;
    case 1:
        point.f.y = church_02_lift_start_height;
        collision_add_moved_floors(church_02_lift_floors, &point);
        church_02_lift_cruise_seconds = ((sh3_unary_abs(church_02_lift_end_height - church_02_lift_start_height) - 399.97498f)
                      - 399.97498f) / 750.0f;
        if (screen_fade_get_state(4)) {
            church_02_event_step = 2;
            sound_se_play(0x4a59, 1.0f, 0.0f);
            church_02_lift_sound_handle = sound_se_play(0x4a57, 1.0f, 0.0f);
            pad_vibration_play(0, 1.0f, church_02_lift_start_stop_vibration);
        }
        break;
    case 2:
        church_02_lift_elapsed_seconds += frame_get_seconds();
        church_02_lift_speed += frame_get_seconds() * 750.0f;
        background_part_copy_base_matrix(1, &motion);
        if ((event_flags_832 >> 12) & 1)
            motion[3].f.y -= church_02_lift_speed * frame_get_seconds();
        else
            motion[3].f.y += church_02_lift_speed * frame_get_seconds();
        actor = character_find(0x100, -1);
        actor->position.f.x = 97365.828125f;
        actor->position.f.y = motion[3].f.y;
        actor->position.f.z = 19799.830078125f;
        background_part_set_matrix(1, &motion);
        point.f.y = actor->position.f.y;
        collision_add_moved_floors(church_02_lift_floors, &point);
        pad_vibration_play(0, 1.0f, church_02_lift_moving_vibration);
        if (!(church_02_lift_elapsed_seconds <= 1.0f))
            church_02_event_step = 3;
        break;
    case 3:
        church_02_lift_elapsed_seconds += frame_get_seconds();
        background_part_copy_base_matrix(1, &motion);
        if ((event_flags_832 >> 12) & 1)
            motion[3].f.y -= church_02_lift_speed * frame_get_seconds();
        else
            motion[3].f.y += church_02_lift_speed * frame_get_seconds();
        actor = character_find(0x100, -1);
        actor->position.f.x = 97365.828125f;
        actor->position.f.y = motion[3].f.y;
        actor->position.f.z = 19799.830078125f;
        background_part_set_matrix(1, &motion);
        point.f.y = actor->position.f.y;
        collision_add_moved_floors(church_02_lift_floors, &point);
        pad_vibration_play(0, 1.0f, church_02_lift_moving_vibration);
        if (!(church_02_lift_elapsed_seconds <= 1.0f + church_02_lift_cruise_seconds))
            church_02_event_step = 4;
        break;
    case 4:
        church_02_lift_elapsed_seconds += frame_get_seconds();
        church_02_lift_speed -= frame_get_seconds() * 750.0f;
        background_part_copy_base_matrix(1, &motion);
        if ((event_flags_832 >> 12) & 1)
            motion[3].f.y -= church_02_lift_speed * frame_get_seconds();
        else
            motion[3].f.y += church_02_lift_speed * frame_get_seconds();
        actor = character_find(0x100, -1);
        actor->position.f.x = 97365.828125f;
        actor->position.f.y = motion[3].f.y;
        actor->position.f.z = 19799.830078125f;
        background_part_set_matrix(1, &motion);
        point.f.y = actor->position.f.y;
        collision_add_moved_floors(church_02_lift_floors, &point);
        pad_vibration_play(0, 1.0f, church_02_lift_moving_vibration);
        if (!(church_02_lift_elapsed_seconds <= 1.0f + (1.0f + church_02_lift_cruise_seconds))) {
            sound_se_stop(0x4a57, church_02_lift_sound_handle);
            sound_se_play(0x4a58, 1.0f, 0.0f);
            church_02_event_step = 5;
            camera_set_shake_level(0);
        }
        break;
    case 5:
        actor = character_find(0x100, -1);
        finalHeight = church_02_lift_end_height;
        point.f.y = finalHeight;
        actor->position.f.y = finalHeight;
        collision_add_moved_floors(church_02_lift_floors, &point);
        screen_fade_start(3, 0.8f);
        pad_vibration_play(0, 1.0f, church_02_lift_start_stop_vibration);
        church_02_event_step = 6;
        break;
    case 6:
        actor = character_find(0x100, -1);
        finalHeight = church_02_lift_end_height;
        point.f.y = finalHeight;
        actor->position.f.y = finalHeight;
        collision_add_moved_floors(church_02_lift_floors, &point);
        if (screen_fade_get_state(2)) {
            unsigned int flags;
            event_flags_832 |= 0x2000u;
            flags = event_flags_832;
            if ((flags >> 12) & 1)
                event_flags_832 = flags & ~0x1000u;
            else
                event_flags_832 = flags | 0x1000u;
            camera_end_callback(1);
            player_request_event_action(0);
            done = 1;
        }
        break;
    }
    switch (church_02_event_step) {
    case 2:
    case 4:
    case 3:
        if (pad_is_action_on_in_mode(0, 0, 1, 4)) {
            sound_se_stop(0x4a57, church_02_lift_sound_handle);
            sound_se_play(0x4a58, 1.0f, 0.0f);
            camera_set_shake_level(0);
            church_02_event_step = 5;
        }
        break;
    }
    church_02_add_lift_lights();
    return done;
}

static inline void sendSound(int id, Vector *point, float gain, float range, int flags, int pitch)
{
    sound_se_play_at(id, point, flags, pitch, gain, range);
}
static inline void playAt(int id, Vector *point, float gain)
{
    sendSound(id, point, gain, 10000.0f, 0, 0);
}
void church_02_update_prop_sounds(void)
{
    extern float church_02_prop_sound_is_active;
    extern short church_02_prop_sound_actor_kind;
    extern short church_02_prop_sound_actor_id;
    float matrix[4][4];
    Actor *actor;
    if (!church_02_prop_sound_is_active) return;
    church_02_prop_sound_elapsed_seconds += frame_get_seconds();
    if (*church_02_prop_sound_next_time <= church_02_prop_sound_elapsed_seconds) {
        ++church_02_prop_sound_next_time;
        actor = character_find(church_02_prop_sound_actor_kind, church_02_prop_sound_actor_id);
        if (actor) {
            character_get_joint_matrix(matrix, actor->kind, actor->id, 0);
            playAt(church_02_prop_sound_id, (Vector *)matrix[3], 1.0f);
        }
    }
    if (0.0f == *church_02_prop_sound_next_time) church_02_prop_sound_is_active = 0.0f;
}

/* SH3_RODATA 0x01f774f0 */
void church_02_enter_room(void)
{
    extern int church_02_room_is_started;
    church_02_tarot_input_step = 0;
    church_02_room_is_started = 0;
    church_02_footprint_update_step = 0;
    church_02_spinning_parts_sound_handle = -1;
    church_02_prop_loop_sound_handle = -1;
    church_02_stop_sound_cues();
    if (event_get_movie()) {
        screen_fade_start(2, 0.0f);
        return;
    }
    church_02_event_step = 0;
    switch ((short)map_get_room()) {
    case 0xfd:
        if (game_data_is_extra_new_game() == 1 && game_data_get_riddle_level() == 2)
            event_flags_832 |= 0x800000;
        break;
    case 0x103:
        event_flags_832 |= 0x4000;
        break;
    case 0x104:
        event_flags_832 &= ~0x20000u;
        event_flags_832 &= ~0x40000u;
        break;
    case 0x108:
        church_02_room_264_wait_elapsed_seconds = 0;
        break;
    case 0xfe: case 0xff: case 0x100: case 0x101: case 0x102:
    case 0x105: case 0x106: case 0x107: case 0x109:
        break;
    }
}

static inline void play_cue(float fade, float gain, int cue)
{
    sound_se_play(cue, gain, fade);
}
void church_02_start_room(void)
{
    extern void event_get_locator_matrices(Matrix_f72b30 **, void **, int);
    extern void background_part_set_matrix(int, const Matrix_f72b30 *);
    int scene = (short)map_get_room();
    church_02_room_is_started = (int)(1);
    switch (scene) {
    case 0x109:
        church_02_remove_extra_enemies();
        break;
    case 0xfe: {
        Matrix_f72b30 transform;
        Matrix_f72b30 *matrix[4];
        void *aux[4];
        if ((event_flags_832 >> 12) & 1)
            event_get_locator_matrices(matrix, aux, 7);
        else
            event_get_locator_matrices(matrix, aux, 8);
        sh3_copy_matrix4(&transform, matrix[0]);
        background_part_set_matrix(1, &transform);
        if ((event_flags_800 >> 30) & 1) {
            float fade;
            play_cue(fade = 0.0f, 0.6f, 0x3d56);
        }
        break;
    }
    case 0x103: {
        Matrix_f72b30 transform;
        Vector rotation = church_02_room_259_prop_initial_rotation;
        Matrix_f72b30 *matrix[4];
        void *aux[4];
        Character *object = character_find(0x101f, 0x1b6);
        if (object) {
            event_get_locator_matrices(matrix, aux, 4);
            sh3_store_matrix4(matrix[0], &transform);
            sh3_copy_quad(&object->position.quad, &transform.row[3]);
            event_get_character_facing(0x101f, 0, matrix[0], &rotation.quad);
            sh3_copy_quad(&object->rotation.quad, &rotation.quad);
            character_set_visible(object, 1);
        }
        object = character_find(0x203, 0x1b7);
        if (object) {
            event_get_locator_matrices(matrix, aux, 5);
            sh3_store_matrix4(matrix[0], &transform);
            sh3_copy_quad(&object->position.quad, &transform.row[3]);
            event_get_character_facing(0x203, 0, matrix[0], &rotation.quad);
            sh3_copy_quad(&object->rotation.quad, &rotation.quad);
            character_set_visible(object, 1);
        }
        break;
    }
    case 0x104: {
        Matrix_f72b30 transform;
        Vector rotation = church_02_room_260_prop_initial_rotation;
        Matrix_f72b30 *matrix[4];
        void *aux[4];
        Character *object = character_find(0x101f, 0x1b8);
        if (object) {
            event_get_locator_matrices(matrix, aux, 4);
            sh3_store_matrix4(matrix[0], &transform);
            sh3_copy_quad(&object->position.quad, &transform.row[3]);
            event_get_character_facing(0x101f, 0, matrix[0], &rotation.quad);
            sh3_copy_quad(&object->rotation.quad, &rotation.quad);
            event_actor_play_animation(object, 0x2718, 0);
            character_set_visible(object, 1);
            church_02_prop_loop_sound_handle = event_sound_start_loop(0x3b00, &object->position.quad, 0, 0, 1.0f, 5000.0f);
            church_02_start_prop_sounds(object->kind, object->id, 0x3b01, (float *)church_02_prop_sound_times);
        }
        object = character_find(0x104f, 0x1b9);
        if (object) {
            event_get_locator_matrices(matrix, aux, 3);
            sh3_store_matrix4(matrix[0], &transform);
            sh3_copy_quad(&object->position.quad, &transform.row[3]);
            event_get_character_facing(0x104f, 0, matrix[0], &rotation.quad);
            sh3_copy_quad(&object->rotation.quad, &rotation.quad);
            event_actor_play_animation(object, 0x2726, 0);
            character_set_visible(object, 1);
        }
        break;
    }
    case 0x107: {
        Vector position = church_02_spinning_parts_sound_start_position;
        church_02_spinning_part_1_angle = 0;
        church_02_spinning_part_2_angle = 0;
        church_02_spinning_parts_sound_handle = event_sound_start_loop(0x3d55, &position.quad, 0, 0, 1.0f, 10000.0f);
        break;
    }
    case 0x108:
        if ((event_flags_800 >> 24) & 1)
            blood_puddle_add_church_02();
        break;
    }
}

static inline void update_sound(int cue, int sound, float distance, float gain, const Quad *position)
{
    event_sound_update_loop(cue, position, 0, 0, sound, gain, distance);
}

static inline float turn(float current, float step)
{
    return current + step;
}

/* SH3_RODATA 0x01f77530 */
void church_02_update_room(void)
{
    extern void event_get_locator_matrices(Matrix_f72b30 **, void **, int);
    extern void background_part_set_matrix(int, const Matrix_f72b30 *);
    extern SceneFlags event_flags_0;
    Matrix_f72b30 transform;
    if (!church_02_room_is_started)
        church_02_start_room();

    switch ((short)map_get_room()) {
    case 0xfd:
        if (!((event_flags_800 >> 25) & 1))
            event_set_map_part_flag(1);
        break;
    case 0xfe: {
        Matrix_f72b30 *matrix[4];
        void *aux[4];
        if (player_is_fall_prevented() == 1)
            collision_add_dynamic_walls(church_02_room_254_fall_guard_walls);
        if ((event_flags_832 >> 12) & 1)
            event_get_locator_matrices(matrix, aux, 7);
        else
            event_get_locator_matrices(matrix, aux, 8);
        sh3_store_matrix4(matrix[0], &transform);
        shadow_background_move_begin(0x31);
        shadow_background_move_part(0x31, 0x4c, 1);
        church_02_add_lift_character_lights();
        break;
    }
    case 0x101:
        if (!((event_flags_800 >> 27) & 1))
            event_set_map_part_flag(8);
        break;
    case 0x102:
        if (player_is_fall_prevented() == 1) {
            collision_add_dynamic_walls(church_02_room_258_fall_guard_walls_a);
            collision_add_dynamic_walls(church_02_room_258_fall_guard_walls_b);
        }
        break;
    case 0x104: {
        Character *object;
        if (!((event_flags_32 >> 4) & 1)) {
            collision_add_dynamic_walls(church_02_room_260_before_intro_walls);
            background_part_rotate_y(1, 0.0f);
        } else {
            background_part_rotate_y(1, -2.3387410640716553f);
        }
        shadow_background_move_begin(0xef);
        shadow_background_move_part(0xef, 7, 1);
        church_02_update_footprints();
        object = character_find(0x101f, 0x1b8);
        if (object) {
            int sound = church_02_prop_loop_sound_handle;
            if (sound != -1)
                update_sound(0x3b00, sound, 5000.0f, 1.0f, &object->position.quad);
            if (character_is_animation_finished(object)) {
                event_actor_play_animation(object, 0x2718, 0);
                church_02_start_prop_sounds(object->kind, object->id, 0x3b01, (float *)church_02_prop_sound_times);
            }
        }
        object = character_find(0x104f, 0x1b9);
        if (object && character_is_animation_finished(object))
            event_actor_play_animation(object, 0x2726, 0);
        break;
    }
    case 0x105:
        if (!((event_flags_800 >> 31) & 1))
            event_set_map_part_flag(12);
        break;
    case 0x106: {
        int i;
        if (!((event_flags_800 >> 28) & 1))
            event_set_map_part_flag(16);
        for (i = 0; i < 5; ++i) {
            int object = church_02_tarot_card_map_parts[i];
            int step = church_02_get_tarot_card_slot(i);
            if (step >= 15) {
                step = 0;
                event_flags_0.card_slots[i] = 0;
            }
            if (step >= 6) {
                Matrix_f72b30 *matrix[4];
                void *aux[4];
                event_get_locator_matrices(matrix, aux, church_02_tarot_board_locators[step - 6]);
                sh3_copy_matrix4(&transform, matrix[0]);
                background_part_set_matrix(object, &transform);
            } else {
                sceVu0UnitMatrix(&transform);
                background_part_set_matrix(object, &transform);
            }
        }
        break;
    }
    case 0x107: {
        float delta = frame_get_seconds() / 3.0f;
        int sound;
        church_02_spinning_part_1_angle = math_wrap_angle(church_02_spinning_part_1_angle + 6.2831855f * delta);
        {
            float step;
            float second_delta = frame_get_seconds() / 4.0f;
            church_02_spinning_part_2_angle = math_wrap_angle(turn(church_02_spinning_part_2_angle, step = 6.2831855f * second_delta));
        }
        background_part_rotate_z(1, church_02_spinning_part_1_angle);
        background_part_rotate_z(2, church_02_spinning_part_2_angle);
        sound = church_02_spinning_parts_sound_handle;
        if (sound != -1) {
            Vector position = church_02_spinning_parts_sound_position;
            update_sound(0x3d55, sound, 10000.0f, 1.0f, &position.quad);
        }
        break;
    }
    case 0x108:
        if ((event_flags_800 >> 24) & 1) {
            event_show_map_part(2);
            collision_add_dynamic_walls(church_02_room_264_after_pendant_walls_a);
            collision_add_dynamic_walls(church_02_room_264_after_pendant_walls_b);
            collision_add_dynamic_floors(church_02_room_264_after_pendant_floors_a);
            collision_add_dynamic_floors(church_02_room_264_after_pendant_floors_b);
        } else {
            event_set_map_part_flag(3);
            collision_add_dynamic_walls(church_02_room_264_before_pendant_walls);
            collision_add_dynamic_floors(church_02_room_264_before_pendant_floors);
        }
        if (((event_flags_64 >> 12) & 1) &&
            !((event_flags_64 >> 20) & 1) &&
            !((event_flags_832 >> 10) & 1)) {
            church_02_room_264_wait_elapsed_seconds += frame_get_seconds();
            if (!(church_02_room_264_wait_elapsed_seconds <= 60.0f))
                event_flags_832 |= 0x400u;
            else if (claudia_was_hit())
                event_flags_832 |= 0x400u;
        }
        break;
    case 0x109:
        break;
    }
    church_02_update_prop_sounds();
}

int church_02_play_intro_scene(void)
{
    int ready=0;
    if(((event_flags_832>>17)&1) && !((event_flags_832>>18)&1)) return 1;
    {
        switch(church_02_event_step){
        case 0:
            player_request_event_action(2);
            screen_fade_start(3,0.5f);
            ++church_02_event_step;
        case 1:
            if(!event_play_cutscene(church_02_intro_cutscene_record,church_02_intro_cutscene_fades)) break;
            ++church_02_event_step;
        case 2:
            player_request_event_action(0);
            screen_fade_start(5,0.5f);
            church_02_event_step=0;
            ready=1;
            event_flags_32|=0x10;
            event_flags_3200|=0x400000;
            break;
        }
        return ready;
    }
}

/* SH3_RODATA 0x01f77380 */
int church_02_take_moon_card(void)
{
    extern unsigned event_flags_0[];
    float pan;
    float gain;
    switch (church_02_event_step) {
    case 0:
        SET(893);
        player_request_event_action(2);
        sound_se_play(0x2b21, 1.0f, 0.0f);
        SET(825);
        inventory_add_item(75);
        item_popup_show(75, 0.2f);
        church_02_event_step++;
    case 1:
        if (!event_show_message(222)) return 0;
        event_reset_message();
        item_popup_hide(0.2f);
        screen_fade_start(4, 1.2f);
        church_02_event_step++;
    case 2:
        if (!screen_fade_get_state(2)) return 0;
        sound_se_play(0x4a38, 0.5f, 0.0f);
        game_timer_start();
        church_02_event_step++;
    case 3:
        if (!game_timer_has_passed(1.2f)) return 0;
        sound_se_play(0x4a39, 0.5f, 0.0f);
        church_02_event_step++;
    case 4:
        if (!event_play_cutscene(church_02_moon_card_cutscene_record, church_02_moon_card_cutscene_fades)) return 0;
        event_reset_cutscene();
        if (cutscene_was_skipped()) church_02_event_step += 2;
        else sound_se_play(0x4a38, 0.5f, 0.0f);
        game_timer_start();
        church_02_event_step++;
    case 5:
        if (!game_timer_has_passed(1.2f)) return 0;
        (pan = 0.0f, gain = 0.5f, sound_se_play(0x4a39, gain, pan));
        church_02_event_step++;
        game_timer_start();
    case 6:
        if (!game_timer_has_passed(1.2f)) return 0;
        church_02_event_step++;
    case 7:
        sound_se_play(0x2b21, 1.0f, 0.0f);
        screen_fade_start(5, 1.2f);
        SET(826);
        inventory_add_item(76);
        item_popup_show(76, 0.2f);
        church_02_event_step++;
    case 8:
        if (!event_show_message(223)) return 0;
        event_reset_message();
        item_popup_hide(0.2f);
        CLEAR(893);
        player_request_event_action(0);
        break;
    }
    church_02_event_step = 0;
    return 1;
}

int church_02_read_gods_book(void)
{
    switch(church_02_event_step){
    case 0:
        player_request_event_action(0x2);
        event_start_page_sounds(church_02_book_page_sounds);
        ++church_02_event_step;
    case 1:
        if(!event_show_message(0x99)) return 0;
        event_reset_message();
        ++church_02_event_step;
    case 2:
        if(!event_show_picture_with_message(0x12,0x9a)) return 0;
        player_request_event_action(0);
        break;
    }
    church_02_event_step=0;
    return 1;
}

int church_02_read_tarot_book(void)
{
    switch(church_02_event_step){
    case 0:
        player_request_event_action(0x2);
        event_start_page_sounds(church_02_book_page_sounds);
        ++church_02_event_step;
    case 1:
        if(!event_show_message(0x9b)) return 0;
        event_reset_message();
        ++church_02_event_step;
    case 2:
        if(!event_show_picture_with_message(0x13,0x9c)) return 0;
        player_request_event_action(0);
        break;
    }
    church_02_event_step=0;
    return 1;
}

int church_02_read_fathers_diary(void)
{
    switch(church_02_event_step){
    case 0:
        player_request_event_action(2);
        event_start_page_sounds(church_02_fathers_diary_page_sounds);
        ++church_02_event_step;
    case 1:
        if(!((event_flags_1472>>10)&1)){
            if(!event_show_message(0x9d)) return 0;
            event_reset_message();
        }
        ++church_02_event_step;
    case 2:
        if(!event_show_picture_with_message(0x14,0x9e)) return 0;
        mode_stack_push();
        mode_stack_set(0);
        mode_stack_pop();
        ++church_02_event_step;
    case 3:
        if(!((event_flags_1472>>10)&1) && !event_show_message(0xa0)) return 0;
        player_request_event_action(0);
        break;
    }
    church_02_event_step=0;
    return 1;
}

int church_02_read_memo_book(void)
{
    switch(church_02_event_step) {
    case 0:
        player_request_event_action(2);
        ++church_02_event_step;
    case 1:
        if(!((event_flags_1472>>10)&1)) church_02_memo_book_message=0xcb;
        else church_02_memo_book_message=0xcc;
        ++church_02_event_step;
    case 2:
        if(!event_show_picture_with_message(0xd8,church_02_memo_book_message)) return 0;
        event_flags_1472|=0x1000000;
        player_request_event_action(0);
        break;
    }
    church_02_event_step=0;
    return 1;
}

/* SH3_RODATA 0x01f773b0 */
int church_02_read_aglaophotis_book(void)
{
    extern unsigned event_flags_0[];
    extern int church_02_card_overlay_x;
    extern int church_02_card_overlay_y;
    int done = 0;
    switch (church_02_event_step) {
    case 0:
        player_request_event_action(2);
        event_reset_background_dim();
        D_01f778f0 = 0;
        church_02_event_step = 4;
        church_02_card_overlay_x = -113;
        church_02_card_overlay_y = 11;
        if (CHECK(831)) church_02_card_overlay_opacity = 0.0f;
        else church_02_card_overlay_opacity = 1.0f;
        break;
    case 1:
        picture_load_to_buffer(26, 0);
        picture_load_to_buffer(25, 4);
        church_02_event_step = 2;
    case 2:
        if (!file_server_is_request_done(0, 1)) break;
        if (!screen_fade_get_state(2)) break;
        church_02_event_step = 3;
        sound_se_play(0x3cf1, 1.0f, 0.0f);
        break;
    case 3:
        if (screen_fade_get_state(4)) {
            event_dim_background(1);
            if (CHECK(831)) church_02_event_step = 9;
            else {
                game_timer_start();
                church_02_event_step = 5;
            }
        } else if (!screen_fade_get_state(3)) {
            event_dim_background(0);
            screen_fade_start(5, 0.8f);
            event_start_screen_mode();
            break;
        }
        church_02_draw_card_overlay(church_02_card_overlay_opacity);
        break;
    case 4:
        if (!CHECK(831)) {
            if (!event_show_message(166)) break;
            event_reset_message();
        }
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        church_02_event_step = 1;
        break;
    case 5:
        event_dim_background(1);
        church_02_draw_card_overlay(church_02_card_overlay_opacity);
        if (game_timer_has_passed(1.0f)) {
            sound_se_play(0x2b21, 1.0f, 0.0f);
            SET(831);
            inventory_add_item(81);
            church_02_event_step = 6;
        }
        break;
    case 6:
        event_dim_background(1);
        church_02_draw_card_overlay(church_02_card_overlay_opacity);
        if (event_show_message(229)) {
            event_reset_message();
            church_02_event_step = 7;
        }
        break;
    case 7:
        event_dim_background(1);
        church_02_card_overlay_opacity -= 0.8f * frame_get_seconds();
        if (church_02_card_overlay_opacity < 0.0f) {
            church_02_card_overlay_opacity = 0.0f;
            church_02_event_step = 8;
        }
        church_02_draw_card_overlay(church_02_card_overlay_opacity);
        break;
    case 8:
        event_dim_background(1);
        church_02_draw_card_overlay(0.0f);
        if (event_show_message(167)) {
            event_reset_message();
            church_02_event_step = 9;
        }
        break;
    case 9:
        event_dim_background(1);
        church_02_draw_card_overlay(0.0f);
        if (event_show_message(168)) {
            event_reset_message();
            if (CHECK(831)) church_02_event_step = 11;
            else church_02_event_step = 10;
        }
        break;
    case 10:
        event_dim_background(1);
        church_02_draw_card_overlay(0.0f);
        if (event_show_message(160)) church_02_event_step = 11;
        break;
    case 11:
        event_dim_background(0);
        church_02_draw_card_overlay(0.0f);
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        if (screen_fade_get_state(2)) church_02_event_step = 12;
        break;
    case 12:
        player_request_event_action(0);
        event_end_screen_mode();
        screen_fade_start(5, 0.8f);
        church_02_event_step = 0;
        done = 1;
        break;
    }
    return done;
}

void church_02_draw_card_overlay(float alpha)
{
    extern short church_02_card_overlay_x;
    extern short church_02_card_overlay_y;
    Header *h = picture_get_upload(4);
    Draw *d = picture_get_sprite(4);
    h->texture = picture_get_buffer(4);
    h->first = -1;
    h->last = -1;
    h->layer = 2;
    picture_queue_upload(h);
    memory_clear(d, sizeof(*d));
    d->texture = picture_get_buffer(4);
    d->first = -1;
    d->last = -1;
    d->flags |= 1;
    d->alpha = (int)(128.0f * alpha);
    d->blend[0] = 0;
    d->blend[1] = 1;
    d->blend[2] = 0;
    d->blend[3] = 1;
    d->blend[4] = 0;
    d->flags |= 32;
    d->x0 = church_02_card_overlay_x * 16;
    d->y0 = church_02_card_overlay_y * 16;
    d->x1 = (church_02_card_overlay_x + 127) * 16;
    d->y1 = (church_02_card_overlay_y + 110) * 16;
    d->flags |= 2;
    d->u0 = 16;
    d->v0 = 0;
    d->u1 = 128 * 16;
    d->v1 = 110 * 16;
    d->flags &= ~8;
    d->flags |= 4;
    d->layer = 3;
    picture_queue_draw(d);
    event_draw_picture(0, 0, 1.0f);
}

/* SH3_RODATA 0x01f773f0 */
int church_02_read_sketchbook(void)
{
    extern unsigned event_flags_0[];
    switch (church_02_event_step) {
    case 0:
        player_request_event_action(2);
        if (!CHECK(843)) church_02_event_step = 1;
        else church_02_event_step = 2;
        return 0;
    case 1:
        if (!event_show_picture_with_message(29, 176)) return 0;
        mode_stack_push();
        mode_stack_set(0);
        mode_stack_pop();
        church_02_event_step = 2;
    case 2:
        if (game_data_get_riddle_level() == 0) {
            event_start_page_sounds(church_02_sketchbook_page_sounds);
            church_02_event_step = 3;
        } else if (game_data_get_riddle_level() == 1) {
            event_start_page_sounds(church_02_sketchbook_page_sounds);
            church_02_event_step = 5;
        } else church_02_event_step = 8;
    case 3:
        if (!event_show_picture_with_message(30, -1)) return 0;
        mode_stack_push();
        mode_stack_set(0);
        mode_stack_pop();
        church_02_event_step = 16;
        SET(1490);
        return 0;
    case 5:
        if (!event_show_picture_with_message(31, 177)) return 0;
        mode_stack_push();
        mode_stack_set(0);
        mode_stack_pop();
        church_02_event_step = 16;
        SET(1491);
        return 0;
    case 8:
        picture_load(32);
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        event_reset_background_dim();
        church_02_event_step = 9;
    case 9:
        if (!file_server_is_request_done(0, 1) || !screen_fade_get_state(2)) return 0;
        church_02_event_step = 10;
    case 10:
        if (screen_fade_get_state(4)) church_02_event_step = 12;
        else if (!screen_fade_get_state(3)) {
            screen_fade_start(5, 0.8f);
            event_start_screen_mode();
            sound_se_play(0x3cf1, 1.0f, 0.0f);
            church_02_event_step = 12;
            return 0;
        }
        event_draw_main_picture();
        return 0;
    case 12:
        event_draw_main_picture();
        event_dim_background(1);
        if (event_show_message(178)) {
            event_reset_message();
            church_02_event_step = 13;
        }
        return 0;
    case 13:
        event_dim_background(0);
        event_draw_main_picture();
        if (pad_is_action_on_in_mode(0, 0, 1, 0x80000)) church_02_event_step = 14;
        return 0;
    case 14:
        event_draw_main_picture();
        event_dim_background(1);
        if (event_show_message(179)) {
            event_reset_message();
            church_02_event_step = 15;
        }
        return 0;
    case 15:
        event_draw_main_picture();
        event_dim_background(1);
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        if (screen_fade_get_state(2)) {
            SET(1492);
            event_end_screen_mode();
            screen_fade_start(5, 0.8f);
            church_02_event_step = 16;
        }
        return 0;
    case 16:
        player_request_event_action(0);
        SET(843);
        break;
    }
    church_02_event_step = 0;
    return 1;
}

int church_02_play_claudia_vincent_scene(void)
{
    Spawn spawn;
    int done = event_play_cutscene(church_02_claudia_vincent_cutscene_record, church_02_claudia_vincent_cutscene_fades);
    float frame = cutscene_get_frame();
    switch (church_02_event_step) {
    case 0:
        church_02_claudia_vincent_loop_vibration_frames = 0.0f;
        ++church_02_event_step;
        church_02_claudia_vincent_vibration_cue = church_02_claudia_vincent_vibration_cues;
        church_02_claudia_vincent_loop_vibration_cue = church_02_scene_loop_vibration_cues;
    case 1:
        if (frame > 4307.0f && cutscene_was_skipped() == 0) {
            character_texture_request_set(0x103, 2, character_data_find_loaded(1, 9));
            ++church_02_event_step;
        }
        break;
    case 2:
        if (frame > 4360.0f && cutscene_was_skipped() == 0) {
            character_texture_request_reset(0x103, 2);
            ++church_02_event_step;
        }
        break;
    case 3:
        if (frame > 8560.0f && cutscene_was_skipped() == 0) {
            character_texture_request_set(0x103, 0, character_data_find_loaded(1, 8));
            ++church_02_event_step;
        }
        break;
    case 4:
        if (frame > 10245.0f && cutscene_was_skipped() == 0) {
            character_texture_request_set(0x103, 2, character_data_find_loaded(1, 9));
            ++church_02_event_step;
        }
        break;
    }
    if (church_02_claudia_vincent_vibration_cue->time > 0.0f && church_02_claudia_vincent_vibration_cue->time <= frame) {
        pad_vibration_play(0, 1.0f, church_02_claudia_vincent_vibration_cue->data);
        ++church_02_claudia_vincent_vibration_cue;
    }
    if (!(frame < 11092.0f) && frame < 12510.0f) {
        if (church_02_claudia_vincent_loop_vibration_cue->time == 0.0f) {
            church_02_claudia_vincent_loop_vibration_frames = 0.0f;
            church_02_claudia_vincent_loop_vibration_cue = church_02_scene_loop_vibration_cues;
        }
        church_02_claudia_vincent_loop_vibration_frames += frame_get_seconds() * 30.0f;
        if (church_02_claudia_vincent_loop_vibration_cue->time <= church_02_claudia_vincent_loop_vibration_frames) {
            pad_vibration_play(0, 1.0f, church_02_claudia_vincent_loop_vibration_cue->data);
            ++church_02_claudia_vincent_loop_vibration_cue;
        }
    }
    if (done != 0) {
        Actor *actor;
        pad_vibration_stop(0);
        actor = character_find(0x102, 0x1b4);
        if (actor != 0) {
            sh3_copy_quad(&actor->position, &church_02_claudia_after_scene_position);
            sh3_copy_quad(&actor->rotation, &church_02_claudia_after_scene_rotation);
            character_set_visible(actor, 1);
        } else {
            memory_clear(&spawn, sizeof(Spawn));
            spawn.id = 0x102;
            spawn.slot = 0x1b4;
            sh3_transfer_quad(&church_02_claudia_after_scene_position, &spawn.position);
            sh3_transfer_quad(&church_02_claudia_after_scene_rotation, &spawn.orientation);
            character_spawn(&spawn);
        }
        actor = character_find(0x103, 0x1b5);
        if (actor != 0) {
            sh3_copy_quad(&actor->position, &church_02_vincent_after_scene_position);
            sh3_copy_quad(&actor->rotation, &church_02_vincent_after_scene_rotation);
            character_set_visible(actor, 1);
        } else {
            memory_clear(&spawn, sizeof(Spawn));
            spawn.id = 0x103;
            spawn.slot = 0x1b5;
            sh3_transfer_quad(&church_02_vincent_after_scene_position, &spawn.position);
            sh3_transfer_quad(&church_02_vincent_after_scene_rotation, &spawn.orientation);
            character_spawn(&spawn);
        }
        actor = character_find(0x1033, 0x1af);
        if (actor != 0) {
            sh3_copy_quad(&actor->position, &church_02_actor_1033_after_scene_position);
            sh3_copy_quad(&actor->rotation, &church_02_actor_1033_after_scene_rotation);
            character_set_visible(actor, 1);
        } else {
            memory_clear(&spawn, sizeof(Spawn));
            spawn.id = 0x1033;
            spawn.slot = 0x1af;
            sh3_transfer_quad(&church_02_actor_1033_after_scene_position, &spawn.position);
            sh3_transfer_quad(&church_02_actor_1033_after_scene_rotation, &spawn.orientation);
            character_spawn(&spawn);
        }
        character_texture_request_set(0x103, 0, character_data_find_loaded(1, 8));
        character_texture_request_set(0x103, 2, character_data_find_loaded(1, 9));
        church_02_event_step = 0;
        screen_fade_start(5, 0.5f);
    }
    return done;
}

int church_02_play_death_scene(void)
{
    int done = 0;
    float frame;
    switch (church_02_event_step) {
    case 0:
        player_request_event_action(2);
        church_02_death_vibration_cue = church_02_death_vibration_cues;
        church_02_death_loop_vibration_cue = church_02_scene_loop_vibration_cues;
        screen_fade_start(3, 0.8f);
        church_02_death_loop_vibration_frames = 0.0f;
        church_02_event_step++;
        break;
    case 1:
        character_delete(0x102, 0x1b4);
        character_delete(0x103, 0x1b5);
        character_delete(0x1033, 0x1af);
        church_02_event_step++;
    case 2:
        done = event_play_cutscene(church_02_death_cutscene_record, church_02_death_cutscene_fades);
        frame = cutscene_get_frame();
        if (0.0f == church_02_death_loop_vibration_cue->time) {
            church_02_death_loop_vibration_frames = 0.0f;
            church_02_death_loop_vibration_cue = church_02_scene_loop_vibration_cues;
        }
        church_02_death_loop_vibration_frames += 30.0f * frame_get_seconds();
        if (church_02_death_loop_vibration_cue->time <= church_02_death_loop_vibration_frames) {
            pad_vibration_play(0, 1.0f, church_02_death_loop_vibration_cue->data);
            ++church_02_death_loop_vibration_cue;
        }
        if (church_02_death_vibration_cue->time > 0.0f && church_02_death_vibration_cue->time <= frame) {
            pad_vibration_play(0, 1.0f, church_02_death_vibration_cue->data);
            ++church_02_death_vibration_cue;
        }
        if (done) {
            player_force_death_finished();
            church_02_event_step = 0;
            player_request_event_action(0);
            character_texture_request_reset(0x103, 0);
            character_texture_request_reset(0x103, 2);
            pad_vibration_stop(0);
        }
        break;
    }
    return done;
}

/* SH3_RODATA 0x01f77440 */
int church_02_play_pendant_scene(void)
{
    extern unsigned event_flags_0[];
    int done = 0;
    switch (church_02_event_step) {
    case 0:
        church_02_pendant_textures_were_set = 0;
        SET(84);
        screen_fade_start(2, 0.0f);
        player_request_event_action(2);
        church_02_pendant_scene_frame = 0;
        church_02_pendant_vibration_cue = church_02_pendant_vibration_cues;
        church_02_pendant_loop_vibration_cue = church_02_scene_loop_vibration_cues;
        church_02_pendant_loop_vibration_frames = 0.0f;
        character_delete(0x102, 0x1b4);
        character_delete(0x103, 0x1b5);
        character_delete(0x1033, 0x1af);
        church_02_event_step = 1;
    case 1:
        if (event_play_cutscene(church_02_pendant_cutscene_record, church_02_pendant_cutscene_fades)) church_02_event_step = 6;
        effect_drip_run_church_02();
        church_02_pendant_scene_frame = cutscene_get_frame();
        if (church_02_pendant_scene_frame > 1726.0f && !cutscene_was_skipped()) {
            blood_puddle_add_church_02();
            church_02_event_step = 2;
        }
        break;
    case 2:
        if (event_play_cutscene(church_02_pendant_cutscene_record, church_02_pendant_cutscene_fades)) church_02_event_step = 6;
        effect_drip_run_church_02();
        church_02_pendant_scene_frame = cutscene_get_frame();
        if (church_02_pendant_scene_frame > 5187.0f && !cutscene_was_skipped()) {
            screen_fade_start(4, 71.0f / 30.0f);
            church_02_event_step = 3;
        }
        break;
    case 3:
        if (event_play_cutscene(church_02_pendant_cutscene_record, church_02_pendant_cutscene_fades)) church_02_event_step = 6;
        effect_drip_run_church_02();
        church_02_pendant_scene_frame = cutscene_get_frame();
        if (church_02_pendant_scene_frame > 5259.0f && !cutscene_was_skipped()) {
            screen_fade_start(1, 0.0f);
            church_02_event_step = 4;
        }
        break;
    case 4:
        if (event_play_cutscene(church_02_pendant_cutscene_record, church_02_pendant_cutscene_fades)) church_02_event_step = 6;
        effect_drip_run_church_02();
        church_02_pendant_scene_frame = cutscene_get_frame();
        if (church_02_pendant_scene_frame > 5555.0f && !cutscene_was_skipped()) {
            SET(824);
            church_02_event_step = 5;
        }
        break;
    case 5:
        if (event_play_cutscene(church_02_pendant_cutscene_record, church_02_pendant_cutscene_fades)) church_02_event_step = 6;
        effect_drip_run_church_02();
        break;
    case 6:
        player_request_event_action(0);
        screen_fade_start(5, 0.5f);
        SET(824);
        church_02_event_step = 7;
        break;
    case 7:
        character_texture_request_reset(0x103, 0);
        character_texture_request_reset(0x103, 2);
        character_texture_request_reset(0x102, 0);
        character_texture_request_reset(0x102, 1);
        pad_vibration_stop(0);
        cutscene_effect_sync_tile_alpha();
        done = 1;
        church_02_event_step = 0;
        break;
    }
    if (!church_02_pendant_textures_were_set && church_02_pendant_scene_frame > 3000.0f && !cutscene_was_skipped()) {
        character_texture_request_set(0x102, 0, character_data_find_loaded(1, 6));
        character_texture_request_set(0x102, 1, character_data_find_loaded(1, 7));
        church_02_pendant_textures_were_set = 1;
    }
    if (church_02_pendant_vibration_cue->time > 0.0f && church_02_pendant_vibration_cue->time <= church_02_pendant_scene_frame) {
        pad_vibration_play(0, 1.0f, church_02_pendant_vibration_cue->data);
        church_02_pendant_vibration_cue++;
    }
    if (church_02_pendant_scene_frame >= 990.0f && church_02_pendant_scene_frame < 1725) {
        if (0.0f == church_02_pendant_loop_vibration_cue->time) {
            church_02_pendant_loop_vibration_frames = 0.0f;
            church_02_pendant_loop_vibration_cue = church_02_scene_loop_vibration_cues;
        }
        church_02_pendant_loop_vibration_frames += 30.0f * frame_get_seconds();
        if (church_02_pendant_loop_vibration_cue->time <= church_02_pendant_loop_vibration_frames) {
            pad_vibration_play(0, 1.0f, church_02_pendant_loop_vibration_cue->data);
            church_02_pendant_loop_vibration_cue++;
        }
    }
    return done;
}

int church_02_event_do_nothing(void) { return 0x1; }

int church_02_play_post_pendant_scene(void)
{
    int result=0;
    switch(church_02_event_step){
    case 0:
        screen_fade_start(3,0.5f);
        player_request_event_action(2);
        ++church_02_event_step;
    case 1:
        result=event_play_cutscene(church_02_post_pendant_cutscene_record,church_02_post_pendant_cutscene_fades);
        break;
    }
    if(result){
        church_02_event_step=0;
        event_flags_864|=0x20000000;
        player_request_event_action(0);
        screen_fade_start(2,0.0f);
    }
    return result;
}

 int church_02_use_eye_of_night_card(void) { church_02_tarot_used_card_item=0x4a; return church_02_run_tarot_puzzle(); }

 int church_02_use_moon_card(void) { church_02_tarot_used_card_item=0x4b; return church_02_run_tarot_puzzle(); }

 int church_02_use_hanged_man_card(void) { church_02_tarot_used_card_item=0x4d; return church_02_run_tarot_puzzle(); }

 int church_02_use_high_priestess_card(void) { church_02_tarot_used_card_item=0x50; return church_02_run_tarot_puzzle(); }

 int church_02_use_fool_card(void) { church_02_tarot_used_card_item=0x51; return church_02_run_tarot_puzzle(); }

void church_02_open_tarot_puzzle(void)
{
    church_02_tarot_used_card_item = 0;
    church_02_run_tarot_puzzle();
}

/* SH3_RODATA 0x01f77460 */
int church_02_run_tarot_puzzle(void)
{
    extern unsigned event_flags_0[];
    int done = 0;
    switch (church_02_event_step) {
    case 0:
        SET(893);
        player_request_event_action(2);
        church_02_event_step = 1;
        if (CHECK(862)) sound_se_play(0x4a53, 1.0f, 0.0f);
    case 1:
        if (CHECK(862)) {
            if (!event_show_message(0)) break;
            event_reset_message();
        }
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        event_reset_background_dim();
        church_02_tarot_init();
        church_02_event_step = 2;
    case 2:
        picture_load_to_buffer(24, 0);
        picture_load_to_buffer(23, 4);
        church_02_event_step = 3;
    case 3:
        if (!file_server_is_request_done(0, 1)) break;
        if (!screen_fade_get_state(2)) break;
        church_02_event_step = 4;
        break;
    case 4:
        if (screen_fade_get_state(4)) {
            event_dim_background(1);
            if (CHECK(862) && church_02_tarot_find_state(4) == -1) church_02_event_step = 6;
            else church_02_event_step = 5;
        } else if (!screen_fade_get_state(3)) {
            event_dim_background(0);
            screen_fade_start(5, 0.8f);
            event_start_screen_mode();
            break;
        }
        church_02_tarot_draw_background();
        if (!CHECK(862) || church_02_tarot_find_state(4) != -1) {
            church_02_tarot_queue_outline();
            church_02_tarot_draw_cards();
        }
        break;
    case 6:
        event_dim_background(0);
        church_02_tarot_draw_background();
        if (pad_is_action_on_in_mode(0, 0, 1, 0x80000)) church_02_event_step = 8;
        break;
    case 5:
        event_dim_background(0);
        church_02_tarot_draw_background();
        church_02_tarot_queue_outline();
        church_02_tarot_draw_cards();
        screen_cursor_update();
        if (church_02_tarot_update_input()) {
            if (CHECK(841)) {
                sound_se_play(0x4a51, 1.0f, 0.0f);
                church_02_event_step = 7;
            } else church_02_event_step = 8;
        }
        break;
    case 7:
        church_02_tarot_draw_background();
        church_02_tarot_draw_cards();
        church_02_tarot_queue_outline();
        if (event_show_message(1)) {
            event_reset_message();
            church_02_event_step = 8;
        }
        break;
    case 8:
        message_reset_style();
        event_dim_background(0);
        church_02_tarot_draw_background();
        if (!CHECK(862) || church_02_tarot_find_state(4) != -1) {
            church_02_tarot_draw_cards();
            church_02_tarot_queue_outline();
        }
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        if (screen_fade_get_state(2)) church_02_event_step = 9;
        break;
    case 9:
        CLEAR(893);
        player_request_event_action(0);
        event_end_screen_mode();
        screen_fade_start(5, 0.8f);
        church_02_event_step = 0;
        CLEAR(862);
        done = 1;
        break;
    }
    return done;
}

int church_02_tarot_get_slot_at_cursor(void) { float a,b; cursor_get_position(&a,&b); return (unsigned short)cursor_areas_find_at(a,b); }

static int church_02_tarot_find_card_in_slot(int id)
{
    extern Entry church_02_tarot_cards[];
    int i = 0;
    const Entry *entry = church_02_tarot_cards;
    do {
        if (entry->slot == id)
            return i;
        ++i;
        ++entry;
    } while (i < 5);
    return -1;
}

int church_02_tarot_find_state(int arg0)
{
    extern unsigned char church_02_tarot_cards[];
    int iVar1;
    int iVar2;

    iVar1 = 0;
    iVar2 = (int)church_02_tarot_cards;
    do {
        if (*(int *)(iVar2 + 8) == arg0) {
            return iVar1;
        }
        iVar1 = iVar1 + 1;
        iVar2 = iVar2 + 0xc;
    } while (iVar1 < 5);
    return -1;
}

int church_02_tarot_find_free_slot(void)
{
    int i;
    for (i = 1; i <= 5; ++i) {
        if (church_02_tarot_find_card_in_slot(i) == -1)
            return i;
    }
    return -1;
}

static int church_02_tarot_set_state(int index,int state)
{
    extern EventState church_02_tarot_card_states[];
    switch(state){
    case 2:
        if(church_02_tarot_card_states[index].state==4) return 4;
        break;
    case 3:
    case 6:
        if(church_02_tarot_card_states[index].state==1) return 1;
        break;
    case 5:
    case 12:
        if(church_02_tarot_card_states[index].state==14) return 14;
        break;
    case 13:
        if(church_02_tarot_card_states[index].state==11) return 11;
        break;
    }
    church_02_tarot_card_states[index].state=state;
    return state;
}

static int church_02_tarot_get_state(int index)
{
    extern unsigned char church_02_tarot_card_states[];
    return *(int *)(church_02_tarot_card_states + (unsigned)index * 12);
}

int church_02_tarot_draw_background(void)
{
    event_draw_picture(0, 0, 1.0f);
    return 1;
}

void church_02_tarot_queue_outline(void)
{
    if(church_02_tarot_find_state(14)!=-1 || church_02_tarot_find_state(13)!=-1 ||
       church_02_tarot_find_state(12)!=-1 || church_02_tarot_find_state(11)!=-1){
        deferred_callback_add(church_02_tarot_draw_outline_alt, 0, 1);
    }
}

/* SH3_RODATA 0x01f77490 */
static inline float pulse(float *phase)
{
    *phase=*phase+10.0f*frame_get_seconds();
    *phase=math_wrap_angle(*phase);
    return 128.0f*(0.6f+0.4f*math_cos(*phase));
}
static inline float opacity(float level) { return level*128.0f; }
static inline void place(Draw *d,Entry *p,int w,int h,float alpha)
{
    d->alpha=(int)alpha;
    d->blend[0]=0;
    d->blend[1]=1;
    d->blend[2]=0;
    d->blend[3]=1;
    d->blend[4]=0;
    d->flags|=32;
    d->x0=church_02_tarot_slot_rects[p->slot].x*16;
    d->y0=church_02_tarot_slot_rects[p->slot].y*16;
    d->x1=(church_02_tarot_slot_rects[p->slot].x+w)*16;
    d->y1=(church_02_tarot_slot_rects[p->slot].y+h)*16;
    d->flags|=2;
}
int church_02_tarot_draw_cards(void)
{
    extern Entry church_02_tarot_cards[];
    int i;
    for(i=0;i<5;i++){
        Draw *d;
        Header *t;
        int again;
        Entry *p=&church_02_tarot_cards[i];
        int id;
        if(!p->state || (id=p->card)==-1) continue;
        t=&church_02_tarot_card_uploads[i];
        *t=*picture_get_upload(4);
        d=&church_02_tarot_card_draws[i];
        memory_clear(d,sizeof(*d));
        d->texture=picture_get_buffer(4);
        d->first=-1;
        d->last=-1;
        d->flags|=1;
        again=1;
        do {
            switch(p->state){
            case 4:
                place(d,p,48,96,opacity(1.0f));
                again=0;
                break;
            case 3:
                p->state=1;
                church_02_tarot_card_blink_phases[i]=0;
                break;
            case 2:
                p->state=4;
                church_02_tarot_card_blink_phases[i]=0;
                break;
            case 1:
                place(d,p,48,96,pulse(&church_02_tarot_card_blink_phases[i]));
                again=0;
                break;
            case 11:
                place(d,p,24,48,opacity(1.0f));
                again=0;
                break;
            case 12:
                p->state=14;
                church_02_tarot_card_blink_phases[i]=0;
                break;
            case 13:
                p->state=11;
                church_02_tarot_card_blink_phases[i]=0;
                break;
            case 5: case 7:
                if(p->state==5) inventory_add_item(church_02_tarot_card_item_numbers[p->card]);
                p->slot=church_02_tarot_target_slot;
                p->state=13;
                church_02_tarot_target_slot=0;
                church_02_tarot_picked_hand_card=church_02_tarot_picked_board_card;
                church_02_tarot_picked_board_card=-1;
                church_02_tarot_save_slots();
                church_02_tarot_picked_hand_card=-1;
                break;
            case 6: case 8:
                if(p->state==6) inventory_consume_item(church_02_tarot_card_item_numbers[p->card]);
                p->slot=church_02_tarot_target_slot;
                p->state=2;
                church_02_tarot_target_slot=0;
                church_02_tarot_picked_board_card=church_02_tarot_picked_hand_card;
                church_02_tarot_picked_hand_card=-1;
                church_02_tarot_save_slots();
                sound_se_play(0x3d57,1.0f,0.0f);
                church_02_tarot_picked_board_card=-1;
                break;
            case 14:
                place(d,p,24,48,pulse(&church_02_tarot_card_blink_phases[i]));
                again=0;
                break;
            case 9:
                p->slot=church_02_tarot_target_slot;
                p->state=2;
                church_02_tarot_target_slot=0;
                church_02_tarot_picked_hand_card=church_02_tarot_picked_board_card;
                church_02_tarot_picked_board_card=-1;
                church_02_tarot_save_slots();
                church_02_tarot_picked_hand_card=-1;
                break;
            case 10:
                p->slot=church_02_tarot_state_10_slot;
                p->state=2;
                church_02_tarot_state_10_slot=0;
                church_02_tarot_save_slots();
                church_02_tarot_picked_board_card=-1;
                church_02_tarot_picked_hand_card=-1;
                break;
            default:
                again=0;
                break;
            }
        } while(again);
        t->texture=picture_get_buffer(4);
        t->first=-1;
        t->last=-1;
        t->layer=church_02_tarot_state_draw_layers[p->state].layer;
        picture_queue_upload(t);
        d->u0=(church_02_tarot_card_picture_lefts[id]+1)*16;
        d->v0=0;
        d->u1=(church_02_tarot_card_picture_lefts[id]+48)*16;
        d->v1=96*16;
        d->flags&=~8;
        d->flags|=4;
        d->layer=church_02_tarot_state_draw_layers[p->state].layer+1;
        picture_queue_draw(d);
    }
    return 1;
}

static int church_02_tarot_get_card_index(int room)
{
    switch(room){
    case 0x51:return 0;
    case 0x4b:return 1;
    case 0x4a:return 2;
    case 0x50:return 3;
    case 0x4d:return 4;
    default:return -1;
    }
}

 static int church_02_get_tarot_card_slot(int i) { return tarot_card_slots[i]; }

void church_02_tarot_save_slots(void)
{
    extern Entry church_02_tarot_cards[];
    extern int event_flags_0[];
    int j,i;
    for(i=0;i<5;++i){
        int id=church_02_tarot_cards[i].card;
        if(id!=-1){
            for(j=0;j<5;++j){
                if(church_02_tarot_card_items_in_save_order[j]==church_02_tarot_card_item_numbers[id]) event_flags_0[j+0xbe]=church_02_tarot_cards[i].slot;
            }
        }
    }
}

int church_02_tarot_init(void)
{
    extern Entry church_02_tarot_cards[5];
    int n, count, i;
    memory_clear(church_02_tarot_cards, sizeof(church_02_tarot_cards));
    for (i = 0; i < 5; ++i) {
        church_02_tarot_cards[i].card = -1;
        church_02_tarot_cards[i].slot = 0;
        church_02_tarot_cards[i].state = 0;
    }
    n = 0;
    count = 0;
    for (i = 0; i < 5; ++i) {
        int item = church_02_tarot_card_items_in_save_order[i];
        if ((inventory_state.flags[item >> 5] >> (item & 31)) & 1) {
            church_02_tarot_cards[n].card = church_02_tarot_get_card_index(item);
            church_02_tarot_cards[n].slot = count + 1;
            church_02_tarot_cards[n].state = 11;
            if (church_02_tarot_used_card_item == item) {
                church_02_tarot_set_state(n, 12);
                church_02_tarot_picked_hand_card = n;
                church_02_tarot_input_step = 1;
                church_02_tarot_picked_board_card = -1;
                church_02_tarot_target_slot = 0;
                church_02_tarot_state_10_slot = 0;
            }
            n++;
            count++;
        } else {
            int slot = church_02_get_tarot_card_slot(i);
            if (slot >= 6) {
                church_02_tarot_cards[n].card = church_02_tarot_get_card_index(item);
                church_02_tarot_cards[n].slot = slot;
                church_02_tarot_cards[n].state = 4;
                n++;
            }
        }
    }
    screen_cursor_init();
    screen_cursor_set_icon(14);
    cursor_areas_clear();
    for (i = 1; i < 15; ++i) {
        cursor_areas_add(i, church_02_tarot_slot_rects[i].x + 256, church_02_tarot_slot_rects[i].y + 256, church_02_tarot_slot_rects[i].width, church_02_tarot_slot_rects[i].height);
    }
    return 1;
}

int church_02_tarot_is_solved(void)
{
    int level;
    if (game_data_get_riddle_level() == 0)
        level = 0;
    else if (game_data_get_riddle_level() == 1)
        level = 1;
    else
        level = 2;
    if (church_02_tarot_solutions[level][0] == church_02_get_tarot_card_slot(0) &&
        church_02_tarot_solutions[level][1] == church_02_get_tarot_card_slot(1) &&
        church_02_tarot_solutions[level][2] == church_02_get_tarot_card_slot(2) &&
        church_02_tarot_solutions[level][3] == church_02_get_tarot_card_slot(3) &&
        church_02_tarot_solutions[level][4] == church_02_get_tarot_card_slot(4))
        return 1;
    return 0;
}

int church_02_tarot_update_input(void)
{
    extern unsigned event_flags_0[];
    int repeat, item, done, slot;
    done = 0;
    item = 0;
    repeat = 1;
    do {
        switch (church_02_tarot_input_step) {
        case 0:
            church_02_tarot_input_step = 1;
            church_02_tarot_target_slot = 0;
            church_02_tarot_picked_hand_card = -1;
            church_02_tarot_picked_board_card = -1;
            church_02_tarot_state_10_slot = 0;
        case 1:
            church_02_tarot_get_slot_at_cursor();
            if (pad_is_action_on_in_mode(0, 0, 1, 2)) {
                if (church_02_tarot_picked_hand_card != -1) {
                    church_02_tarot_set_state(church_02_tarot_picked_hand_card, 13);
                    church_02_tarot_picked_hand_card = -1;
                    church_02_tarot_input_step = 4;
                } else {
                    sound_se_play(0x2713, 1.0f, 0.0f);
                    church_02_tarot_input_step = 5;
                }
                break;
            }
            if (church_02_tarot_is_solved()) {
                SET(841);
                church_02_tarot_input_step = 5;
                break;
            }
        case 2:
            slot = church_02_tarot_get_slot_at_cursor();
            if (!slot) {
                repeat = 0;
                church_02_tarot_input_step = 1;
                break;
            }
            item = church_02_tarot_find_card_in_slot(slot);
            if (!pad_is_action_on_in_mode(0, 0, 1, 1)) {
                repeat = 0;
                church_02_tarot_input_step = 1;
                break;
            }
            if (item == -1) {
                if (church_02_tarot_picked_hand_card != -1) {
                    church_02_tarot_target_slot = slot;
                    if (slot >= 6) church_02_tarot_set_state(church_02_tarot_picked_hand_card, 6);
                    else church_02_tarot_set_state(church_02_tarot_picked_hand_card, 7);
                    church_02_tarot_input_step = 4;
                } else if (church_02_tarot_picked_board_card != -1) {
                    church_02_tarot_target_slot = slot;
                    if (slot >= 6) {
                        church_02_tarot_picked_hand_card = church_02_tarot_picked_board_card;
                        church_02_tarot_set_state(church_02_tarot_picked_board_card, 8);
                    } else church_02_tarot_set_state(church_02_tarot_picked_board_card, 5);
                    church_02_tarot_input_step = 4;
                } else {
                    repeat = 0;
                    church_02_tarot_input_step = 1;
                }
            } else {
                switch (church_02_tarot_get_state(item)) {
                case 14:
                    church_02_tarot_set_state(item, 13);
                    church_02_tarot_picked_hand_card = -1;
                    church_02_tarot_input_step = 4;
                    break;
                case 11:
                    church_02_tarot_set_state(item, 12);
                    if (church_02_tarot_picked_hand_card != -1) church_02_tarot_set_state(church_02_tarot_picked_hand_card, 13);
                    else if (church_02_tarot_picked_board_card != -1) {
                        church_02_tarot_set_state(church_02_tarot_picked_board_card, 2);
                        church_02_tarot_picked_board_card = -1;
                    }
                    church_02_tarot_picked_hand_card = item;
                    church_02_tarot_input_step = 4;
                    break;
                case 1:
                    church_02_tarot_set_state(item, 2);
                    church_02_tarot_picked_board_card = -1;
                    church_02_tarot_input_step = 4;
                    break;
                case 4:
                    if (church_02_tarot_picked_hand_card == -1) {
                        church_02_tarot_picked_board_card = item;
                        church_02_tarot_target_slot = church_02_tarot_find_free_slot();
                        if (church_02_tarot_target_slot != -1) {
                            church_02_tarot_set_state(church_02_tarot_picked_board_card, 5);
                            church_02_tarot_input_step = 4;
                        }
                    } else {
                        repeat = 0;
                        church_02_tarot_input_step = 1;
                    }
                    break;
                }
            }
            break;
        case 4:
            switch (church_02_tarot_get_state(item)) {
            case 2: case 3: case 6: case 5: case 12: case 13: case 8: case 7:
                repeat = 0;
                break;
            default:
                repeat = 0;
                church_02_tarot_input_step = 1;
                break;
            }
            break;
        case 5:
            church_02_tarot_input_step = 0;
            repeat = 0;
            done = 1;
            break;
        }
    } while (repeat);
    church_02_tarot_draw_messages();
    return done;
}

void church_02_tarot_draw_messages(void)
{
    int message = -1;
    int index;
    float x, y;
    message_reset_style();
    if ((index = church_02_tarot_find_state(1)) != -1) {
        church_02_tarot_draw_card_name(index);
    } else if ((index = church_02_tarot_find_state(14)) != -1) {
        church_02_tarot_draw_card_name(index);
    } else {
        index = church_02_tarot_get_slot_at_cursor();
        if (index) {
            index = church_02_tarot_find_card_in_slot(index);
            if (index != -1)
                church_02_tarot_draw_card_name(index);
        }
    }
    cursor_get_position(&x, &y);
    if (church_02_tarot_find_state(14) != -1)
        message = 180;
    else if (138.0f < x && 376.0f >= x && 83.0f < y && 413.0f >= y && church_02_tarot_find_state(4) != -1)
        message = 181;
    if (message != -1)
        message_draw(message_get_common_file(), message, 96, 420);
}

void church_02_tarot_draw_card_name(int index)
{
    extern int church_02_tarot_cards[][3];
    int x;
    int message;
    unsigned char language;
    message = -1;
    language = option_get_language();
    switch (church_02_tarot_card_item_numbers[church_02_tarot_cards[index][0]]) {
    case 74:
        if (option_get_language() == 6) message = 230;
        else message = 220;
        x = (short)(256 - church_02_tarot_card_name_half_widths[language][0]);
        break;
    case 75:
        if (option_get_language() == 6) message = 231;
        else message = 221;
        x = (short)(256 - church_02_tarot_card_name_half_widths[language][1]);
        break;
    case 77:
        if (option_get_language() == 6) message = 232;
        else message = 224;
        x = (short)(256 - church_02_tarot_card_name_half_widths[language][2]);
        break;
    case 80:
        if (option_get_language() == 6) message = 233;
        else message = 227;
        x = (short)(256 - church_02_tarot_card_name_half_widths[language][3]);
        break;
    case 81:
        if (option_get_language() == 6) message = 234;
        else message = 228;
        x = (short)(256 - church_02_tarot_card_name_half_widths[language][4]);
        break;
    }
    message_draw(message_get_common_file(), message, x + 12, 48);
}

void church_02_tarot_draw_outline(void)
{
    Packet p;
    short *flags,*x0,*y0,*x1,*y1;
    short left,top,right;
    memory_clear(&p,sizeof(p));
    flags=&p.flags;
    *flags|=0x200;
    p.blue=255;
    p.red=0;
    p.green=0;
    *flags|=0x10;
    p.depth=10;
    left=0x860;
    *(x0=&p.xy[0])=left;
    top=0x330;
    *(y0=&p.xy[1])=top;
    right=0xe60;
    *(x1=&p.xy[2])=right;
    *(y1=&p.xy[3])=top;
    *flags|=2;
    picture_draw(&p);

    *x0=0xe60;
    *y0=0x330;
    *x1=0xe60;
    *y1=0xa70;
    *flags|=2;
    picture_draw(&p);

    *x0=0xe60;
    *y0=0xa70;
    *x1=0x860;
    *y1=0xa70;
    *flags|=2;
    picture_draw(&p);

    *x0=0x860;
    *y0=0xa70;
    *x1=0x860;
    *y1=0x330;
    *flags|=2;
    picture_draw(&p);
}

int church_02_update_footprints(void)
{
    extern unsigned event_flags_832;
    int done=0;
    Vector position;
    Matrix transform;
    Vector direction;
    Matrix *items[4];
    int counts[4];
    switch(church_02_footprint_update_step){
    case 0:
        if(!((event_flags_832>>17)&1)) return 1;
        if((event_flags_832>>18)&1) return 1;
        if(church_02_footprint_step<2) church_02_footprint_step++;
        else if(church_02_footprint_step>=4) church_02_footprint_step=2;
        else if(math_random_int()%3){
            church_02_footprint_step++;
            event_flags_832|=1u<<18;
            done=1;
            break;
        } else church_02_footprint_step=2;
        church_02_footprint_entry_index=0;
        church_02_footprint_update_step=1;
        church_02_footprint_elapsed_seconds=0.0f;
    case 1:
        if(church_02_footprint_list[church_02_footprint_entry_index].id){
            church_02_footprint_elapsed_seconds+=frame_get_seconds();
            if(church_02_footprint_list[church_02_footprint_entry_index].at<church_02_footprint_elapsed_seconds){
                direction=church_02_footprint_initial_angles;
                event_get_locator_matrices(items,counts,church_02_footprint_list[church_02_footprint_entry_index].id);
                sh3_copy_matrix4(&transform, items[0]);
                sh3_transfer_quad(&transform.row[3], &position);
                math_matrix_to_angles_negated(&transform, &direction);
                effect_request_footprint(&position,church_02_footprint_entry_index%2,direction.v[1]);
                sound_se_play_at(0x3cf0,&position,0,0,1.0f,10000.0f);
                if(church_02_footprint_list[church_02_footprint_entry_index].extra) sound_se_play_at(0x3d54,&position,0,0,1.0f,10000.0f);
                church_02_footprint_entry_index++;
            }
        } else church_02_footprint_update_step=2;
        break;
    case 2:
        event_flags_832|=1u<<18;
        done=1;
        break;
    }
    return done;
}

/* SH3_RODATA 0x01f77250 */
/* SH3_RODATA 0x01f77260 */
/* SH3_RODATA 0x01f77270 */
/* The EE vector copy reads and writes 16-byte aligned stack positions. */
static const Vec4 lightColor = {0.5f, 0.45f, 0.35f, 0.0f};
static const Vec4 lightRange = {1500.0f, 3000.0f, 0.0f, 0.0f};
static const Vec4 dimColor = {0.2f, 0.2f * 0.9f, 0.2f * 0.8f, 0.0f};
void church_02_add_lift_lights(void)
{
    Matrix_f71a20 matrix;
    Vec4 position;
    Vec4 color = lightColor;
    Vec4 range = lightRange;
    if (!global_flag_is_set(2)) {
        background_part_copy_base_matrix(1, &matrix);
        sceVu0CopyVector(&position, &matrix.row[3]);
        if (!((event_flags_832 >> 12) & 1)) {
            position.x = 98165.83f;
            position.y -= 2000.0f;
            position.z = 20599.83f;
        } else {
            Vec4 dim = dimColor;
            position.x = 98165.83f;
            position.y -= 500.0f;
            position.z = 20599.83f;
            scene_get_view_matrix(&matrix);
            sceVu0InversMatrix(&matrix, &matrix);
            light_add_directional_world(&dim, &matrix.row[2], 0);
        }
        light_add_point_world(&color, &range, &position, 0x200);
    }
}

/* The stage passes 16-byte aligned vectors to the lighting routine. */
/* SH3_RODATA 0x01f77280 */
/* SH3_RODATA 0x01f77290 */
/* SH3_RODATA 0x01f772a0 */
static const Vec4 pairLightRange = {1200.0f, 2000.0f, 0.0f, 0.0f};
static const Vec4 pairLightColor = {0.5f, 0.45f, 0.35f, 0.0f};
static const LightGroup pairLights = {{
    {102070.0f, -4050.0f, 17095.0f, 0.0f},
    {95611.0f, -4050.0f, 19569.0f, 0.0f},
    {97987.0f, -1250.0f, 17205.0f, 0.0f},
    {95611.0f, -1250.0f, 20835.0f, 0.0f}
}};

void church_02_add_lift_character_lights(void)
{
    float *actor = character_find(0x100, -1);
    if (actor[8] >= 97364.83f && actor[8] <= 97366.83f &&
        actor[10] >= 19798.83f && actor[10] <= 19800.83f)
        return;
    {
        Vec4 range = pairLightRange;
        Vec4 color = pairLightColor;
        LightGroup group = pairLights;
        int i, start;
        if (actor[9] <= -1400.0f)
            start = 0;
        else
            start = 2;
        for (i = start; i < start + 2; ++i)
            light_add_point_character(&color, &range, &group.points[i], (i & 255) | 0x200);
    }
}

void church_02_set_lift_camera(void)
{
    camera_set_callback(church_02_lift_camera_alt, 0xf423f, 1);
}

void church_02_lift_camera(float *eye, int *eyeSet, float *target, int *targetSet, int *mode)
{
    float *object = character_find(0x100, -1);
    if ((event_flags_832 >> 12) & 1) {
        eye[0] = 100361.0f;
        eye[1] = 977.0f;
        eye[2] = 21612.0f;
    } else {
        eye[0] = 98475.0f;
        eye[1] = -4078.0f;
        eye[2] = 21612.0f;
    }
    *eyeSet = 1;
    if ((event_flags_832 >> 12) & 1) {
        target[0] = 100051.9f;
        target[1] = 699.6f;
        target[2] = 21333.6f;
    } else {
        target[0] = object[8];
        target[1] = object[9] - 700.0f;
        target[2] = object[10];
    }
    *targetSet = 1;
    *mode = 0;
}

 void church_02_stop_sound_cues(void) {
    extern unsigned int church_02_prop_sound_is_active; church_02_prop_sound_is_active=0; }

void church_02_start_prop_sounds(int first,int second,int third,float *duration)
{
    extern float church_02_prop_sound_is_active;
    extern int church_02_prop_sound_actor_kind;
    extern int church_02_prop_sound_actor_id;
    if(0.0f!=*duration){
        church_02_prop_sound_elapsed_seconds=0.0f;
        church_02_prop_sound_is_active=1.0f;
        church_02_prop_sound_next_time=duration;
        church_02_prop_sound_actor_kind=first;
        church_02_prop_sound_actor_id=second;
        church_02_prop_sound_id=third;
    }
}

void church_02_remove_extra_enemies(void)
{
    extern void *character_find(int, short);
    int count = 0;
    int *id;
    for (id = church_02_extra_enemy_numbers; *id; ++id) {
        void *actor = character_find(0x202, *id);
        if (actor) {
            if (!battle_is_character_dead(actor))
                ++count;
            if (*id != 0x1c1 && *id != 0x1c2) {
                if (!((event_flags_800 >> 31) & 1)) {
                    character_delete(0x202, *id);
                } else {
                    int level = game_data_get_action_level();
                    switch (level) {
                    case 1:
                        if (count > 2)
                            character_delete(0x202, *id);
                        break;
                    case 2:
                        if (count > 3)
                            character_delete(0x202, *id);
                        break;
                    default:
                        if (level >= 3) {
                            if (count > 4)
                                character_delete(0x202, *id);
                        } else if (count > 2) {
                            character_delete(0x202, *id);
                        }
                        break;
                    }
                }
            }
        }
    }
}
