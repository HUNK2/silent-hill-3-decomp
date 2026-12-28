/* cutscene/cutscene_scene_apply: 0x001d9d00 to 0x001da890. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/ee-length-v1.h"
#include "ps2-helpers/ee-spatial-v1.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "ps2-helpers/ee-transpose-v1.h"
#include "ps2-helpers/vu-components-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/cutscene/cutscene_scene_apply.h"
#include "game/camera/camera_modes.h"
#include "game/camera/view_matrix.h"
#include "game/cutscene/cutscene_cluster_animation.h"
#include "game/cutscene/cutscene_stream.h"
#include "game/cutscene/demo_character.h"
#include "game/cutscene/demo_event_track.h"
#include "game/cutscene/demo_light.h"
#include "game/cutscene/demo_map_object.h"
#include "game/cutscene/demo_track_type8.h"
#include "game/lighting/light_manager.h"
#include "game/map/map_part_flags.h"
#include "game/stage/scene_environment.h"

typedef struct {
    char pad0[0x20];
    int f20[3];
    float f2C;
    int f30[3];
    int f3C;
} Obj;

typedef struct {
    float words[16];
} Matrix_1da0b0;

extern void memset(void *, int, int);
extern double float_to_double(float);
extern float double_to_float(double);
extern double cos(double);
extern float atanf(float);
extern float tanf(float);
extern Obj *character_find(int, int);
extern void math_matrix_rotate_x(Matrix *, const Matrix *, float);
extern void math_matrix_rotate_y(Matrix *, const Matrix *, float);
extern void math_matrix_rotate_z(Matrix *, const Matrix *, float);
extern void cutscene_camera_get(Vec4 *, Vec4 *, float *, float *);
extern void cutscene_light_get_directional(int, Vec4 *, void *, Vec4 *);
extern void cutscene_map_part_get_keys(float *, float *, float *, float *, int, int);
extern void cutscene_map_part_get_matrix(Matrix_1da0b0 *, int, int);
extern void cutscene_character_get_transform(void *, void *, int, int);
extern void camera_apply_cutscene_view(Vec4 *, Vec4 *, float, float);
extern void background_part_set_matrix(int, const void *);
extern void light_add_cutscene_directional(void *, Vec4 *, int, float *, float *);
extern void light_add_cutscene_point(float *, float *, float *, int);
extern void cutscene_map_flags_get_value(int **, int);
extern const Matrix cutscene_map_part_identity_matrix;
extern unsigned char cutscene_apply_work[];
extern Vec4 cutscene_camera_eye_position;
extern Vec4 cutscene_camera_focus_position;
extern float cutscene_camera_roll;
extern float cutscene_camera_view_angle;

void cutscene_apply_init(void)
{
    memset(cutscene_apply_work, 0, 0x130);
    camera_set_mode(1, 0);
}

void cutscene_apply_characters(void) {
    int i;
    int n;
    int a;
    int b;
    Obj *o;
    int v1[4];
    int v2[4];

    n = cutscene_character_get_count();
    for (i = 0; i < n; i++) {
        a = cutscene_character_get_kind(i);
        b = cutscene_character_get_number(i);
        o = character_find((short)a, (short)b);
        cutscene_character_get_transform(o->f30, o->f20, i, 0);
        o->f2C = 1.0f;
        o->f3C = 0;
        cutscene_character_get_transform(v2, v1, i, 1);
    }
    cutscene_cluster_update();
    cutscene_character_apply_end_empty();
}

void cutscene_apply_map_part_step(int placement, int object, const Vector *position_step,
                  const Vector *rotation_step)
{
    Vector rotation, position, initial_rotation, initial_position;
    Vector final_rotation, final_position;
    Matrix transform, rotated;
    float factor = cutscene_stream_get_fraction();
    float x, y, z;

    if (factor < 0.1f)
        return;
    cutscene_map_part_get_keys(initial_rotation.v, initial_position.v,
                 final_rotation.v, final_position.v, placement, 0);
    sh3_vec_direction(&final_position, &initial_position, &position);
    if (sh3_length_xyz(position.v) < 500.0f)
        return;
    sh3_vu_scale4(&position, position_step, factor);
    sh3_vec_add(&initial_position, &position, &position);
    sh3_vu_scale4(&rotation, rotation_step, factor);
    sh3_vec_add(&initial_rotation, &rotation, &rotation);
    rotation.v[3] = 0.0f;
    position.v[3] = 1.0f;
    sh3_vu_identity4(&transform);
    x = -rotation.v[0];
    y = -rotation.v[1];
    z = -rotation.v[2];
    math_matrix_rotate_z(&rotated, &cutscene_map_part_identity_matrix, z);
    math_matrix_rotate_y(&rotated, &rotated, y);
    math_matrix_rotate_x(&rotated, &rotated, x);
    sh3_transpose4(&transform, &rotated);
    sh3_transfer_quad(&position, &transform.row[3]);
    background_part_set_matrix(object, &transform);
}

void cutscene_move_map_part_by_step(int requested, char *a, char *b)
{
    int i;
    int count;
    int id;

    count = cutscene_map_part_get_count();
    i = 0;
    if (0 < count) {
        do {
            id = cutscene_map_part_get_number(i);
            if (id == requested) cutscene_apply_map_part_step(i, id, (const Vector *)a, (const Vector *)b);
            ++i;
        } while (i < count);
    }
}

void cutscene_apply_map_parts(void)
{
    int index;
    int count;
    Matrix_1da0b0 matrix;

    count = cutscene_map_part_get_count();
    index = 0;
    if (0 < count) {
        do {
            cutscene_map_part_get_matrix(&matrix, index, 0);
            background_part_set_matrix(cutscene_map_part_get_number(index), &matrix);
            ++index;
        } while (index < count);
    }
}

static inline float trig(float angle)
{
    return double_to_float(cos(float_to_double(angle)));
}
void cutscene_apply_spot_light(int id)
{
    Vector start, output, end, direction, shape;
    float x, z, angle1, angle2;
    int mode;

    cutscene_light_get_spot(id, start.v, output.v, end.v, &x, &z, &angle1, &angle2);
    angle1 = (3.1415927f * angle1 / 180.0f) / 2.0f;
    angle2 = (3.1415927f * angle2 / 180.0f) / 2.0f;
    shape.v[0] = 50.0f * x - 100.0f;
    if (shape.v[0] < 0.0f)
        shape.v[0] = 0.0f;
    shape.v[1] = trig(angle2 + angle1);
    shape.v[2] = 50.0f * z;
    shape.v[3] = trig(angle1);
    start.v[0] *= 50.0f;
    start.v[1] *= -50.0f;
    start.v[2] *= -50.0f;
    start.v[3] = 1.0f;
    end.v[0] *= 50.0f;
    end.v[1] *= -50.0f;
    end.v[2] *= -50.0f;
    end.v[3] = 1.0f;
    sh3_vec_direction(&start, &end, &direction);
    sh3_spatial_normalize3(&direction, &direction);
    output.v[3] = 0.1f;
    direction.v[3] = 0.0f;
    mode = cutscene_light_get_stored_kind(id);
    light_add_cutscene_spot(&output, &shape, &start, &direction, mode);
}

/* Fetches a light by id, rescales it to world units and submits it. */
void cutscene_apply_point_light(unsigned int id)
{
    float position[4];
    float color[4];
    float range[4];
    float nearRange;
    float farRange;
    int handle = cutscene_light_get_stored_kind(id);

    cutscene_light_get_point(id, position, color, &nearRange, &farRange);
    position[0] *= 50.0f;
    position[1] *= -50.0f;
    position[2] *= -50.0f;
    position[3] = 1.0f;
    range[0] = 50.0f * nearRange - 100.0f;
    if (range[0] < 0.0f)
        range[0] = 0.0f;
    range[1] = 50.0f * farRange;
    color[3] = 0.1f;
    light_add_cutscene_point(color, range, position, handle);
}

void cutscene_apply_directional_light(int arg0) {
    Vec4 sp30;
    unsigned char sp40[0x10];
    Vec4 sp50;
    int s0 = cutscene_light_get_stored_kind(arg0);
    cutscene_light_get_directional(arg0, &sp30, sp40, &sp50);
    sp50.x = -sp50.x;
    sp50.y = sp50.y;
    sp50.z = sp50.z;
    sp30.x *= 50.0f;
    sp30.y *= -50.0f;
    sp30.z *= -50.0f;
    light_add_cutscene_directional(sp40, &sp50, s0, &sp50.y, &sp50.z);
}

void cutscene_apply_lights(void) {
    int i;
    int n;

    n = cutscene_light_get_count();
    for (i = 0; i < n; i++) {
        switch (cutscene_light_get_track_type(i)) {
            case 5:
                cutscene_apply_directional_light(i);
                break;
            case 7:
                cutscene_apply_spot_light(i);
                break;
            case 6:
                cutscene_apply_point_light(i);
                break;
        }
    }
}

void cutscene_apply_events(void) {
    int i;
    int n;
    int id;

    n = cutscene_event_get_count();
    for (i = 0; i < n; i++) {
        cutscene_event_get_value(&id, i);
        switch (cutscene_event_get_number(i)) {
            case 1:
                cutscene_event_set_value1(id);
                break;
            case 2:
                cutscene_event_set_value2(id);
                break;
        }
    }
}

float cutscene_camera_angle_to_focal(float x) {
    return 1.0f / (tanf(x) * 1.667f);
}

float cutscene_camera_focal_to_angle(float scale0)
{
    return atanf((1.0f / scale0));
}

void cutscene_apply_camera(void) {
    Vec4 a;
    Vec4 b;
    float ang0;
    float ang1;
    cutscene_camera_get(&a, &b, &ang0, &ang1);
    a.x = 50.0f * a.x;
    a.y = -50.0f * a.y;
    a.z = -50.0f * a.z;
    b.x = 50.0f * b.x;
    b.y = -50.0f * b.y;
    b.z = -50.0f * b.z;
    ang0 = (3.1415927f * -ang0) / 180.0f;
    ang1 = (3.1415927f * ang1) / 180.0f;
    ang1 = cutscene_camera_focal_to_angle(cutscene_camera_angle_to_focal(ang1 / 2.0f));
    cutscene_camera_eye_position.x = a.x;
    cutscene_camera_eye_position.y = a.y;
    cutscene_camera_eye_position.z = a.z;
    cutscene_camera_focus_position.x = b.x;
    cutscene_camera_eye_position.w = 0.0f;
    cutscene_camera_focus_position.y = b.y;
    cutscene_camera_focus_position.z = b.z;
    cutscene_camera_focus_position.w = 0.0f;
    cutscene_camera_roll = ang0;
    cutscene_camera_view_angle = ang1;
    camera_apply_cutscene_view(&a, &b, ang0, ang1);
    scene_set_screen_distance(camera_get_screen_distance());
}

void cutscene_apply_map_flags(void) {
    int i;
    int n;
    int *p;

    n = cutscene_map_flags_get_count();
    for (i = 0; i < n; i++) {
        if (cutscene_map_flags_get_id_high_half(i) == 0) {
            cutscene_map_flags_get_entry_word_2(i);
            cutscene_map_flags_get_value(&p, i);
            {
                int v = *p;
                v |= background_get_part_flags();
                background_set_part_flags(v);
            }
        }
    }
}

void cutscene_apply_frame(void)
{
    cutscene_apply_camera();
    cutscene_apply_characters();
    cutscene_apply_lights();
    cutscene_apply_map_parts();
    cutscene_apply_events();
    cutscene_apply_map_flags();
}
