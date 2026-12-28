/* effect/shell_casing: 0x001ee9d0 to 0x001f03a0. The grouping is well supported. */

#include "effect_request.h"
#include "vector.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-integer-v1.h"
#include "ps2-helpers/ee-matrix-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-spatial-v1.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "ps2-helpers/ee-zero-v1.h"
#include "ps2-helpers/vu-scale-v1.h"
#include "ps2-helpers/vu-transform-v1.h"
#include "ps2-helpers/vu-translate-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/effect/shell_casing.h"
#include "game/camera/view_matrix.h"
#include "game/effect/effect_projection.h"
#include "game/inventory/inventory.h"
#include "game/lighting/environment_light.h"
#include "game/main/frame_time.h"
#include "game/map/room_lookup.h"

typedef union VectorView VectorView;

typedef struct MotionEffect MotionEffect;
typedef struct MotionInput MotionInput;
typedef struct Input Input;

/* Sets up one effect from a pair of motion points. Field names, the effect
   modes and the room numbers are inferred from use. */
union VectorView {
    float axis[4];
    __int128 packed;
    int word[4];
};

struct MotionInput {
    char reserved00[0x10];
    VectorView source;
    VectorView target;
    char reserved[8];
    int type;
    int count;
};
struct MotionEffect {
    char header[64];
    VectorView position;
    VectorView velocity;
    VectorView angles;
    VectorView offset;
    int type;
    float lifetime;
    int enabled;
    int mode;
    VectorView bounds;
};
typedef struct Surface {
    int unused[2];
    int type;
    int other;
    VectorView point;
} Surface;
typedef struct Hit {
    int kind;
    VectorView point, normal;
    Surface *surface;
} Hit;

typedef struct { VectorView column[4]; } MatrixView;
struct Input {
    VectorView vertices[4];
    unsigned char channel[4];
};
typedef struct {
    VectorView position;
    char reserved10[16];
    float rotX, rotY, rotZ;
    char reserved2c[20];
    int style;
    char reserved44[8];
    int reflectionAxis;
    float reflectionPlane[3];
} Shape;
typedef union Color {
    Quad packed;
    unsigned int channel[4];
} Color;

extern void sceVif1PkOpenGifTag(Quad *volatile *, Quad);
extern void sceVif1PkCloseGifTag(Quad *volatile *);
extern Quad *volatile *effect_packet_get_current(int);
extern int effect_project_point(VectorView *, float *, void *, const VectorView *, const VectorView *);
extern int effect_get_ambient_color(float *);
extern void effect_get_flashlight_vectors(VectorView *, VectorView *, VectorView *, VectorView *);
extern float effect_get_spotlight_strength(const VectorView *, const VectorView *, const Input *, float, float);
extern int sound_se_play_at(int, const VectorView *, int, int, float, float);
extern float math_vector_heading(const VectorView *);
extern void math_matrix_rotate_x(MatrixView *, MatrixView *, float);
extern void math_matrix_rotate_y(void *, const void *, float);
extern void math_matrix_rotate_z(MatrixView *, MatrixView *, float);
extern float math_random_float(void);
extern void collision_ray_test_floor_solid(Hit *, int, const VectorView *, const VectorView *);
extern void collision_ray_test_walls(Hit *, const VectorView *, const VectorView *);
extern void player_weapon_get_point(VectorView *, VectorView *, int);
extern float math_normalize_angle(float);
extern float camera_vector_to_angles(VectorView *, const VectorView *);
extern void camera_rotate_matrix_by_angles(const VectorView *, VectorView *);
extern int effect_create(EffectRequest *);
extern void effect_shell_casing_init(MotionEffect *effect, MotionInput *input);
extern void effect_shell_casing_move(MotionEffect *effect, MotionInput *input);
extern void effect_draw_shell_casing(const Shape *shape);
extern void effect_draw_shell_casing_face(const Input *input, Quad *volatile *output);
extern unsigned int event_flags_704;
extern EffectRequest effect_shell_casing_request_template;
extern EffectRequest effect_shell_casing_points_request_template;
extern float effect_shell_casing_ambient_color[];
extern VectorView effect_shell_casing_light_color;
extern float effect_shell_casing_light_range;
extern float sqrtf(float);
extern VectorView effect_shell_casing_light_position;
extern VectorView effect_shell_casing_light_direction;
extern VectorView effect_shell_casing_clip_matrix;

void effect_request_shell_casing(int kind)
{
    EffectRequest request = effect_shell_casing_request_template;
    if (kind == 1)
        goto issue;
    if (kind == 3)
        goto issue;
    if (kind == 15)
        goto issue;
    if (kind == 16)
        goto issue;
    if (kind == 17)
        goto issue;
    if (kind == 18)
        goto issue;
    if (kind != 2)
        return;
issue:
    request.effect_class = 24;
    request.object_id = 0;
    request.id_output = 0;
    request.variant = kind;
    request.index = 0;
    effect_create(&request);
}

void effect_request_shell_casing_points(const Vector *first, const Vector *second)
{
    EffectRequest request = effect_shell_casing_points_request_template;
    request.effect_class = 0x18;
    request.variant = 0x1000;
    request.object_id = 0;
    request.id_output = 0;
    request.index = 0;
    sh3_copy_quad(&request.position, first);
    sh3_copy_quad(&request.direction, second);
    effect_create(&request);
}

int effect_update_shell_casing(void *object, void *update)
{
    int *output;
    MotionInput *input;

    input = update;
    output = object;
    switch (input->count) {
    case 0:
        effect_shell_casing_init((MotionEffect *)output, input);
        /* fall through */
    case 1:
        effect_shell_casing_move((MotionEffect *)output, input);
        break;
    case 2:
        *output = 0;
        break;
    }
    return 1;
}

void effect_shell_casing_init(MotionEffect *effect, MotionInput *input)
{
    VectorView angles;
    VectorView matrix[4];
    VectorView start, direction, end, velocity;
    int room;

    if (input->type != 0x1000) {
        player_weapon_get_point(&start, &direction, 0);
        player_weapon_get_point(&end, &direction, 1);
    } else {
        sh3_copy_quad(&start, &input->source);
        sh3_copy_quad(&end, &input->target);
        sh3_vu_sub4(&direction, &end, &start);
        sh3_vu_normalize3(&direction, &direction);
        input->type = 1;
    }

    switch (input->type) {
    default:
        break;
    case 1:
    case 3:
    case 0xf:
    case 0x10:
    case 0x11:
    case 0x12:
        sh3_vu_scale4(&start, &start, .6f);
        sh3_vu_scale4(&end, &end, .4f);
        sh3_vu_add4(&start, &start, &end);
        sh3_copy_quad(&effect->position, &start);
        break;
    case 2:
        sh3_vu_sub4(&end, &start, &end);
        sh3_vu_scale4(&end, &end, -.33f);
        sh3_vu_add4(&start, &start, &end);
        sh3_copy_quad(&effect->position, &start);
        break;
    }

    camera_vector_to_angles(&angles, &direction);
    sh3_copy_quad(&effect->angles, &angles);
    effect->offset.axis[0] = -9.075712203979492f + math_random_float();
    effect->offset.axis[1] = 0.0f;
    effect->offset.axis[2] = 7.330382823944092f + math_random_float();
    effect->offset.axis[3] = 1.0f;

    velocity.axis[0] = 400.0f + 500.0f * (math_random_float() - 0.5f) / 6.0f;
    velocity.axis[1] = -1000.0f + 500.0f * (math_random_float() - 0.5f) / 6.0f;
    velocity.axis[2] = -200.0f + 500.0f * (math_random_float() - 0.5f) / 6.0f;
    velocity.axis[3] = 1.0f;
    sh3_vu_identity4(matrix);
    camera_rotate_matrix_by_angles(&angles, matrix);
    sh3_transform_vector(&velocity, matrix, &effect->velocity);
    effect->lifetime = 2.0f;
    effect->enabled = 1;
    effect->type = input->type;

    room = map_get_room();
    sh3_zero_quad(&effect->bounds);
    switch (room) {
    default:
        effect->mode = 0;
        break;
    case 3:
        effect->mode = 1;
        effect->bounds.axis[0] = -61000.0f;
        break;
    case 0xcd:
        if (((event_flags_704 >> 11) & 1) == 0 && ((event_flags_704 >> 12) & 1) == 1) {
            effect->mode = 0;
        } else {
            effect->mode = 3;
            effect->bounds.axis[2] = 61400.0f;
        }
        break;
    }
    ++input->count;
}

static inline void play_impact(const VectorView *point, float distance, float strength)
{
    sound_se_play_at(0x2b23, point, 0, 0, strength, distance);
}
void effect_shell_casing_move(MotionEffect *effect, MotionInput *input)
{
    VectorView step, previous;
    Hit hit;
    VectorView normal, horizontal;
    VectorView transform[4];
    VectorView difference;
    VectorView secondary[4];
    VectorView *point;
    float *horizontal_z;

    if (effect->enabled == 1) {
        float dt, perturb, damping, damping_x;

        sh3_transfer_quad(&effect->position, &previous);
        dt = frame_get_seconds();
        sh3_scale_xyzw(&effect->velocity, &step, dt);
        sh3_vu_add4(&effect->position, &effect->position, &step);
        dt = frame_get_seconds();
        perturb = 4900.0f * dt;
        effect->velocity.axis[1] += perturb;
        dt = frame_get_seconds();
        sh3_scale_xyzw(&effect->offset, &step, dt);
        sh3_vu_add4(&effect->angles, &effect->angles, &step);
        collision_ray_test_floor_solid(&hit, 0, &previous, &effect->position);

        if (hit.kind == 1) {
            if (!(__s_abs(effect->velocity.axis[1]) <= 750.0f)) {
                point = &hit.point;
                sh3_transfer_quad(point, &effect->position);

                perturb = .2f * math_random_float();
                damping = perturb * frame_get_seconds();
                damping = 30.0f * damping;
                damping = -.3f + damping;
                effect->velocity.axis[1] *= damping;

                perturb = .2f * math_random_float();
                damping_x = perturb * frame_get_seconds();
                damping_x = 30.0f * damping_x;
                damping_x = .3f + damping_x;
                effect->velocity.axis[0] *= damping_x;

                perturb = .2f * math_random_float();
                damping = perturb * frame_get_seconds();
                damping = 30.0f * damping;
                damping = .3f + damping;
                effect->velocity.axis[2] *= damping;

                if (hit.surface->type == 0x40)
                    goto next_collision;
                switch (hit.surface->type) {
                case 1:
                case 2:
                case 0x20:
                case 0x80:
                case 0x200:
                case 0x800:
                case 0x400:
                case 0x40000:
                    sound_se_play_at(0x2b23, point, 0, 0, 1.0f, 10000.0f);
                    break;
                }
            } else {
                sh3_zero_quad(&effect->velocity);
                sh3_zero_quad(&effect->offset);
                effect->angles.axis[0] = 0.0f;
                effect->angles.axis[2] = 0.0f;
                effect->angles.axis[1] = 3.1415927f * math_random_float();
                effect->enabled = 0;

            }
        }

next_collision:
        collision_ray_test_walls(&hit, &previous, &effect->position);
        if (hit.kind == 1) {
            sh3_spatial_normalize3(&hit.normal, &normal);
            if (normal.axis[1] <= -.5f) {
                if (!(__s_abs(effect->velocity.axis[1]) <= 750.0f)) {
                    float distance;
                    point = &hit.point;
                    sh3_transfer_quad(point, &effect->position);
                    perturb = -.3f * frame_get_seconds();
                    perturb = 30.0f * perturb;
                    effect->velocity.axis[1] *= perturb;
                    perturb = .3f * frame_get_seconds();
                    perturb = 30.0f * perturb;
                    effect->velocity.axis[0] *= perturb;
                    perturb = .3f * frame_get_seconds();
                    perturb = 30.0f * perturb;
                    effect->velocity.axis[2] *= perturb;
                    play_impact(point, distance = 10000.0f, 1.0f);
                } else {
                    sh3_zero_quad(&effect->velocity);
                    sh3_zero_quad(&effect->offset);
                    effect->angles.axis[0] = 0.0f;
                    effect->angles.axis[2] = 0.0f;
                    effect->enabled = 0;
                }
            } else {
                float angle, z, x;
                sh3_zero_quad(&horizontal);
                angle = math_vector_heading(&hit.normal);
                z = effect->velocity.axis[2];
                x = effect->velocity.axis[0];
                horizontal_z = &horizontal.axis[2];
                *horizontal_z = sqrtf(x * x + z * z);
                sh3_vu_identity4(transform);
                math_matrix_rotate_y(transform, transform, angle);
                sh3_transform_vector(&horizontal, transform, &horizontal);
                effect->velocity.axis[0] = horizontal.axis[0];
                effect->velocity.axis[2] = *horizontal_z;
                sh3_transfer_quad(&hit.point, &effect->position);
            }
        } else if (hit.kind == 2) {
            float angle, z, x;
            float *difference_z;
            point = &hit.point;
            sh3_vu_sub4(&difference, point, &hit.surface->point);
            angle = math_vector_heading(&difference);
            z = effect->velocity.axis[2];
            x = effect->velocity.axis[0];
            difference_z = &difference.axis[2];
            *difference_z = sqrtf(x * x + z * z);
            sh3_vu_identity4(secondary);
            math_matrix_rotate_y(secondary, secondary, angle);
            sh3_transform_vector(&difference, secondary, &difference);
            effect->velocity.axis[0] = difference.axis[0];
            effect->velocity.axis[2] = *difference_z;
            play_impact(point, 10000.0f, 1.0f);
        }
    }

    effect->lifetime -= frame_get_seconds();
    if (effect->lifetime <= 0.0f)
        ++input->count;
    effect_draw_shell_casing((const Shape *)&effect->position);
}

void effect_draw_shell_casing(const Shape *shape)
{
    extern VectorView effect_shell_casing_light_cone;
    int angle;
    Quad *volatile *packet = effect_packet_get_current(1);
    union { Quad packed; unsigned long long word[2]; } tag;
    Input blade;
    VectorView corner[4], radius, point;
    MatrixView local, mirror, rotation;
    float width, height; /* Not set for every style in the original either. */
    const float radians = 0.017453292f;

    effect_get_ambient_color(effect_shell_casing_ambient_color);
    if (effect_shell_casing_is_room_lit() == 0 && inventory_has_light()) {
        effect_get_flashlight_vectors(&effect_shell_casing_light_position, &effect_shell_casing_light_direction, &effect_shell_casing_light_color, &effect_shell_casing_light_cone);
    }
    effect_get_clip_matrix(&effect_shell_casing_clip_matrix);
    tag.word[1] = 0x444410;
    tag.word[0] = 0x6000000000000000ULL;
    sceVif1PkOpenGifTag(packet, tag.packed);

    switch (shape->style) {
    case 1:
    case 3:
    case 15:
    case 16:
    case 17:
    case 18:
        width = 2.0f;
        height = 5.0f;
        break;
    case 2:
        width = 4.0f;
        height = 2.5f;
        break;
    }

    radius.axis[0] = width;
    blade.vertices[0].axis[3] = 1.0f;
    blade.vertices[1].axis[3] = 1.0f;
    blade.vertices[2].axis[3] = 1.0f;
    blade.vertices[3].axis[3] = 1.0f;
    corner[0].axis[3] = 1.0f;
    corner[1].axis[3] = 1.0f;
    corner[2].axis[3] = 1.0f;
    corner[3].axis[3] = 1.0f;
    radius.axis[3] = 1.0f;
    radius.axis[1] = 0.0f;
    radius.axis[2] = 0.0f;
    blade.channel[0] = 182;
    blade.channel[1] = 149;
    blade.channel[2] = 16;
    blade.channel[3] = 128;

    sh3_vu_identity4(&local);
    math_matrix_rotate_z(&local, &local, shape->rotZ);
    math_matrix_rotate_y(&local, &local, shape->rotY);
    math_matrix_rotate_x(&local, &local, shape->rotX);
    sh3_translate_matrix4(&local, &local, &shape->position);

    if (shape->reflectionAxis != 0) {
        VectorView *axis;
        sh3_copy_matrix4(&mirror, &local);
        axis = &mirror.column[shape->reflectionAxis - 1];
        sh3_scale_xyzw(axis, axis, -1.0f);
        mirror.column[3].axis[shape->reflectionAxis - 1] =
            shape->reflectionPlane[shape->reflectionAxis - 1] +
            -1.0f * (local.column[3].axis[shape->reflectionAxis - 1] -
                     shape->reflectionPlane[shape->reflectionAxis - 1]);
    }

    corner[0].axis[2] = height;
    corner[1].axis[2] = height;
    corner[2].axis[2] = -height;
    corner[3].axis[2] = -height;

    angle = 0;
    do {
        sh3_vu_identity4(&rotation);
        math_matrix_rotate_z(&rotation, &rotation, math_normalize_angle(radians * (float)angle));
        sh3_transform_vector(&radius, &rotation, &point);
        corner[0].axis[0] = point.axis[0];
        corner[0].axis[1] = point.axis[1];
        corner[3].axis[0] = point.axis[0];
        corner[3].axis[1] = point.axis[1];
        sh3_vu_identity4(&rotation);
        math_matrix_rotate_z(&rotation, &rotation, math_normalize_angle(radians * (float)(angle + 45)));
        sh3_transform_vector(&radius, &rotation, &point);
        corner[1].axis[0] = point.axis[0];
        corner[1].axis[1] = point.axis[1];
        corner[2].axis[0] = point.axis[0];
        corner[2].axis[1] = point.axis[1];
        sh3_transform_vector(&corner[0], &local, &blade.vertices[0]);
        sh3_transform_vector(&corner[1], &local, &blade.vertices[1]);
        sh3_transform_vector(&corner[2], &local, &blade.vertices[2]);
        sh3_transform_vector(&corner[3], &local, &blade.vertices[3]);
        effect_draw_shell_casing_face(&blade, packet);
        if (shape->reflectionAxis != 0) {
            sh3_transform_vector(&corner[0], &mirror, &blade.vertices[0]);
            sh3_transform_vector(&corner[1], &mirror, &blade.vertices[1]);
            sh3_transform_vector(&corner[2], &mirror, &blade.vertices[2]);
            sh3_transform_vector(&corner[3], &mirror, &blade.vertices[3]);
            effect_draw_shell_casing_face(&blade, packet);
        }
        angle += 45;
        blade.channel[0] += 10;
        blade.channel[1] += 8;
        blade.channel[2] += 1;
    } while (angle < 360);

    if (shape->style == 2) {
        blade.channel[0] = 182;
        blade.channel[1] = 32;
        blade.channel[2] = 32;
        angle = 0;
        corner[0].axis[2] = 17.5f;
        corner[1].axis[2] = 17.5f;
        corner[2].axis[2] = 2.5f;
        corner[3].axis[2] = 2.5f;
        do {
            sh3_vu_identity4(&rotation);
            math_matrix_rotate_z(&rotation, &rotation, math_normalize_angle(radians * (float)angle));
            sh3_transform_vector(&radius, &rotation, &point);
            corner[0].axis[0] = point.axis[0];
            corner[0].axis[1] = point.axis[1];
            corner[3].axis[0] = point.axis[0];
            corner[3].axis[1] = point.axis[1];
            sh3_vu_identity4(&rotation);
            math_matrix_rotate_z(&rotation, &rotation, math_normalize_angle(radians * (float)(angle + 45)));
            sh3_transform_vector(&radius, &rotation, &point);
            corner[1].axis[0] = point.axis[0];
            corner[1].axis[1] = point.axis[1];
            corner[2].axis[0] = point.axis[0];
            corner[2].axis[1] = point.axis[1];
            sh3_transform_vector(&corner[0], &local, &blade.vertices[0]);
            sh3_transform_vector(&corner[1], &local, &blade.vertices[1]);
            sh3_transform_vector(&corner[2], &local, &blade.vertices[2]);
            sh3_transform_vector(&corner[3], &local, &blade.vertices[3]);
            effect_draw_shell_casing_face(&blade, packet);
            if (shape->reflectionAxis != 0) {
                sh3_transform_vector(&corner[0], &mirror, &blade.vertices[0]);
                sh3_transform_vector(&corner[1], &mirror, &blade.vertices[1]);
                sh3_transform_vector(&corner[2], &mirror, &blade.vertices[2]);
                sh3_transform_vector(&corner[3], &mirror, &blade.vertices[3]);
                effect_draw_shell_casing_face(&blade, packet);
            }
            angle += 45;
            blade.channel[0] += 10;
            blade.channel[1] += 8;
            blade.channel[2] += 1;
        } while (angle < 360);
    }
    sceVif1PkCloseGifTag(packet);
}

static inline int clamp_int(int high, int low, int value)
{
    return sh3_int_clamp(value, low, high);
}
static inline float clamp_float(float high, float low, float value)
{
    return sh3_fpu_clamp(value, low, high);
}
void effect_draw_shell_casing_face(const Input *input, Quad *volatile *output)
{
    extern float effect_shell_casing_light_cone;
    struct {
        VectorView vertices[4];
        Color color;
    } scratch;
    int i, clamped, high, low;
    unsigned char opacity;
    float opacity_start, opacity_scale, fade;
    float depth, value, lit, upper, lower;

    scratch.color.channel[3] = 128;
    for (i = 0; i < 4; ++i) {
        int matrix = (int)camera_get_world_screen_matrix();
        if (effect_project_point(&scratch.vertices[i], &depth, (void *)matrix, &effect_shell_casing_clip_matrix, &input->vertices[i]))
            return;
    }

    opacity_start = environment_get_fog_offset();
    opacity_scale = environment_get_fog_scale();
    fade = depth * opacity_scale;
    fade = opacity_start + fade;
    clamped = clamp_int(high = 255, low = 0, sh3_fpu_to_int(fade));
    opacity = clamped;

    if (!effect_shell_casing_is_room_lit() && inventory_has_light()) {
        float scale = effect_get_spotlight_strength(&effect_shell_casing_light_position, &effect_shell_casing_light_direction, input,
                                    effect_shell_casing_light_cone, effect_shell_casing_light_range);
        for (i = 0; i < 3; ++i) {
            unsigned int channel = input->channel[i];
            lit = (float)channel * scale;
            lit = clamp_float(upper = 255.0f, lower = 0.0f, lit);
            if (effect_shell_casing_ambient_color[i] < .3f) {
                float extra = clamp_float(upper = 255.0f, lower = 0.0f, (float)channel * (effect_shell_casing_ambient_color[i] / 2.0f));
                value = lit + extra;
                if (!(value <= (float)channel))
                    value = (float)channel;
            } else {
                value = lit;
                value = clamp_float(upper = 255.0f, lower = 128.0f * effect_shell_casing_ambient_color[i], value);
            }
            scratch.color.channel[i] = (unsigned int)value & 255u;
        }
    } else {
        for (i = 0; i < 3; ++i) {
            unsigned int channel = input->channel[i];
            value = (float)channel * (effect_shell_casing_ambient_color[i] / 2.0f);
            value = clamp_float(255.0f, lower = 0.0f, value);
            scratch.color.channel[i] = (unsigned int)value & 255u;
        }
    }

    scratch.vertices[0].word[3] = opacity << 4;
    scratch.vertices[1].word[3] = opacity << 4;
    scratch.vertices[2].word[3] = opacity << 4;
    scratch.vertices[3].word[3] = opacity << 4;
    **output = 0x24;
    *output += 1;
    **output = scratch.color.packed;
    *output += 1;
    **output = scratch.vertices[0].packed;
    *output += 1;
    **output = scratch.vertices[1].packed;
    *output += 1;
    **output = scratch.vertices[2].packed;
    *output += 1;
    **output = scratch.vertices[3].packed;
    *output += 1;
}

int effect_shell_casing_is_room_lit(void)
{
    int uVar1;
    int uVar2;
    int lVar3;

    uVar2 = map_get_room();
    lVar3 = map_room_is_in_lit_check_list(uVar2);
    if (!((lVar3 == 0) || (lVar3 = map_room_get_area_class(uVar2), lVar3 == 3))) {
        uVar1 = 1;
    }
    else {
        uVar1 = 0;
    }
    return uVar1;
}
