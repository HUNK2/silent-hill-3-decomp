/* Stage file subway_02. */

#include "vector.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-length-v1.h"
#include "ps2-helpers/ee-rigid-v1.h"
#include "ps2-helpers/vu-components-v1.h"
#include "stages/subway_02.h"
#include "game/camera/camera_control.h"
#include "game/character/character_core.h"
#include "game/collision/collision_body.h"
#include "game/cutscene/cutscene_play.h"
#include "game/effect/screen_fade.h"
#include "game/input/pad_manager.h"
#include "game/main/frame_time.h"
#include "game/main/global_flags.h"
#include "game/map/room_lookup.h"
#include "game/player/player_access.h"
#include "game/stage/scene_environment.h"


typedef struct { float time; void *data; } Cue;
/* Three controllers share the wrap bounds, with independent X coordinates.
   The EE quadword copy uses 16-byte aligned stack positions. */

typedef Vector Matrix_f6de80[4];
typedef struct {
    float distance;
    union {
        unsigned char index;
        float word;
    } slot;
} Ranked;

extern void sceVu0ApplyMatrix(Vector *, const Matrix_f6de80 *, const Vector *);
extern void sceVu0CopyVector(Vector *, const Vector *);
extern void *character_find(int, int);
extern int event_play_cutscene(void *, void *);
extern void map_room_get_center(float *, int);
extern void camera_get_position(Vector *);
extern void background_part_set_matrix(int, const Matrix *);
extern int background_part_copy_base_matrix(int, Matrix *);
extern void light_add_point_world(const Vector *, const Vector *, Vector *, int);
extern void cutscene_move_map_part_by_step(int, Vector *, Vector *);
extern char subway_02_room_70_dynamic_walls[];
extern char subway_02_train_ride_vibration[];
extern char subway_02_train_death_vibration_a[];
extern char subway_02_train_death_vibration_b[];
extern char subway_02_train_death_cutscene_record[];
extern char subway_02_train_death_cutscene_fades[];
extern Vector subway_02_map_part_position_step;
extern const Vector subway_02_train_light_color;
extern const Vector subway_02_train_light_range;
extern const Vector subway_02_camera_forward_axis;
extern int subway_02_event_step;
extern int subway_02_death_vibration_was_started;
extern Vector subway_02_map_part_rotation_step;
extern float subway_02_train_scroll_state[];
extern float subway_02_train_scroll_min_x;
extern float subway_02_train_scroll_max_x;
extern float subway_02_train_scroll_part_x[];

int subway_02_play_train_death_scene(void)
{
    int done;
    void *actor = character_find(256, -1);
    float frame;
    /* The stage state is assumed to be 0 or 1 at entry. */
    switch (subway_02_event_step) {
    case 0:
        screen_fade_start(3, 0.8f);
        subway_02_death_vibration_was_started = 0;
        ++subway_02_event_step;
    case 1:
        done = event_play_cutscene(subway_02_train_death_cutscene_record, subway_02_train_death_cutscene_fades);
        if (cutscene_get_state() == 2) {
            Vector a = subway_02_map_part_position_step;
            Vector b = subway_02_map_part_rotation_step;
            cutscene_move_map_part_by_step(1, &a, &b);
            cutscene_move_map_part_by_step(2, &a, &b);
            cutscene_move_map_part_by_step(3, &a, &b);
        }
        break;
    }
    frame = cutscene_get_frame();
    if (frame < 110.0f) pad_vibration_play(0, 1.0f, subway_02_train_ride_vibration);
    if (!subway_02_death_vibration_was_started && frame > 120.0f) {
        subway_02_death_vibration_was_started = 1;
        pad_vibration_play(0, 1.0f, subway_02_train_death_vibration_a);
        pad_vibration_play(0, 1.0f, subway_02_train_death_vibration_b);
    }
    if (frame) character_set_visible(actor, 0);
    else character_set_visible(actor, 1);
    if (done) {
        camera_set_shake_level(0);
        player_request_event_action(0);
        character_set_visible(actor, 1);
        player_force_death_finished();
        pad_vibration_stop(0);
        subway_02_death_vibration_was_started = 0;
        subway_02_event_step = 0;
    }
    return done;
}

/* SH3_RODATA 0x01f6f000 */
void subway_02_enter_room(void)
{
    short scene;
    subway_02_event_step=0;
    scene=(short)map_get_room();
    switch(scene) {
    case 62: subway_02_init_train_scroll(scene); break;
    case 63: subway_02_init_train_scroll(scene); break;
    case 64: subway_02_init_train_scroll(scene); break;
    case 65: subway_02_init_train_scroll(scene); break;
    case 66: subway_02_init_train_scroll(scene); break;
    case 67: subway_02_init_train_scroll(scene); break;
    case 68: subway_02_init_train_scroll(scene); break;
    case 69: subway_02_init_train_scroll(scene); break;
    case 70: subway_02_init_train_scroll(scene); break;
    }
    camera_set_shake_level(1);
}

/* SH3_RODATA 0x01f6f030 */
void subway_02_update_room(void)
{
    short room = map_get_room();
    switch (room) {
    case 62:
        subway_02_update_train_scroll(1, 2, 3);
        pad_vibration_play(0, 1.0f, subway_02_train_ride_vibration);
        break;
    case 63:
        subway_02_update_train_scroll(1, 2, 3);
        pad_vibration_play(0, 1.0f, subway_02_train_ride_vibration);
        break;
    case 64:
        subway_02_update_train_scroll(1, 2, 3);
        pad_vibration_play(0, 1.0f, subway_02_train_ride_vibration);
        break;
    case 65:
        subway_02_update_train_scroll(1, 2, 3);
        pad_vibration_play(0, 1.0f, subway_02_train_ride_vibration);
        break;
    case 66:
        subway_02_update_train_scroll(1, 2, 3);
        pad_vibration_play(0, 1.0f, subway_02_train_ride_vibration);
        break;
    case 67:
        subway_02_update_train_scroll(1, 2, 3);
        pad_vibration_play(0, 1.0f, subway_02_train_ride_vibration);
        break;
    case 68:
        subway_02_update_train_scroll(1, 2, 3);
        pad_vibration_play(0, 1.0f, subway_02_train_ride_vibration);
        break;
    case 69:
        subway_02_update_train_scroll(1, 2, 3);
        pad_vibration_play(0, 1.0f, subway_02_train_ride_vibration);
        break;
    case 70:
        subway_02_update_train_scroll(1, 2, 3);
        if (!screen_fade_get_state(4) || player_is_in_combat_action() == 1) collision_add_dynamic_walls(subway_02_room_70_dynamic_walls);
        if (cutscene_get_id() != 19) pad_vibration_play(0, 1.0f, subway_02_train_ride_vibration);
        break;
    }
}

void subway_02_init_train_scroll(int id)
{
    float center, start;
    int i;
    map_room_get_center(subway_02_train_scroll_state, id);
    center = subway_02_train_scroll_state[0];
    start = -4000.0f + center;
    for (i = 0; i < 3; ++i)
        subway_02_train_scroll_state[10 + i] = start + i * 4000.0f;
    subway_02_train_scroll_state[8] = subway_02_train_scroll_state[2];
    if (id == 0x46) {
        subway_02_train_scroll_state[6] = 2400.0f + (6000.0f + center);
        subway_02_train_scroll_state[4] = 2400.0f + (-6000.0f + center);
    } else {
        subway_02_train_scroll_state[6] = 6000.0f + center;
        subway_02_train_scroll_state[4] = -6000.0f + center;
    }
}

void subway_02_update_train_scroll(int a, int b, int c)
{
    Matrix matrix;
    Vector positions[3];
    int i, id;
    for (i = 0; i < 3; ++i) {
        switch (i) {
        case 0: id = a; break;
        case 1: id = b; break;
        case 2: id = c; break;
        }
        subway_02_train_scroll_part_x[i] -= 9000.0f * frame_get_seconds();
        background_part_copy_base_matrix(id, &matrix);
        matrix.row[3].v[0] = subway_02_train_scroll_part_x[i];
        background_part_set_matrix(id, &matrix);
        sceVu0CopyVector(&positions[i], &matrix.row[3]);
        if (subway_02_train_scroll_part_x[i] >= subway_02_train_scroll_max_x)
            subway_02_train_scroll_part_x[i] -= subway_02_train_scroll_max_x - subway_02_train_scroll_min_x;
        else if (subway_02_train_scroll_part_x[i] <= subway_02_train_scroll_min_x)
            subway_02_train_scroll_part_x[i] -= subway_02_train_scroll_min_x - subway_02_train_scroll_max_x;
    }
    subway_02_update_train_lights((void *)positions);
}

void subway_02_add_train_lights(Vector *points)
{
    unsigned int positions = (unsigned int)points;
    Vector color = subway_02_train_light_color;
    Vector range = subway_02_train_light_range;
    Vector forward = subway_02_camera_forward_axis;
    Matrix_f6de80 view;
    Vector difference;
    Vector eye;
    Ranked ranked[3];
    volatile Ranked temp;
    Vector *eye_ptr, *difference_ptr, *forward_ptr;
    int i;
    int j, next_offset, sort_offset;
    Ranked *first;
    int sort_index;
    int draw_offset, draw_index;

    camera_get_position(&eye);
    scene_get_view_matrix(&view);
    sh3_rigid_inverse(&view, &view);
    sceVu0ApplyMatrix(&forward, &view, &forward);
    for (i = 0; i < 3; ++i) {
        const Vector *point = (const Vector *)positions + i;
        Ranked *current;
        float distance;
        sh3_vec_sub(eye_ptr = &eye, point, difference_ptr = &difference);
        distance = sh3_length_xyz(difference_ptr->v);
        current = &ranked[i];
        current->distance = distance;
        if (sh3_fpu_dot3(difference_ptr->v, (forward_ptr = &forward)->v) < 0.0f)
            current->distance += 800.0f;
        current->slot.index = i;
    }
    for (sort_index = 0, sort_offset = 0; sort_index < 2;
         ++sort_index, sort_offset += sizeof(Ranked)) {
        for (j = sort_index + 1, next_offset = j * sizeof(Ranked); j < 3;
             ++j, next_offset += sizeof(Ranked)) {
            Ranked *next = (Ranked *)((char *)ranked + next_offset);
            first = (Ranked *)((char *)ranked + sort_offset);
            if (!(first->distance <= next->distance)) {
                temp = *next;
                *next = *first;
                *first = temp;
            }
        }
    }
    if (!global_flag_is_set(2)) {
        for (draw_index = 0, draw_offset = 0; draw_index < 2;
             draw_offset += sizeof(Ranked), ++draw_index) {
            Ranked *rank = (Ranked *)((char *)ranked + draw_offset);
            volatile unsigned char *slot = &rank->slot.index;
            ((Vector *)(positions + *slot * sizeof(Vector)))->v[1] = -800.0f;
            ((Vector *)(positions + *slot * sizeof(Vector)))->v[2] += 50.0f;
            light_add_point_world(&color, &range, (Vector *)(positions + *slot * sizeof(Vector)), (draw_index & 0xff) | 0x200);
        }
    }
}

void subway_02_update_train_lights(void *p)
{
    switch(map_get_room()){
    case 0x3e: case 0x3f: case 0x42: case 0x44:
        break;
    default:
        subway_02_add_train_lights((Vector *)p);
        break;
    }
}
