/* effect/cutscene_glare_effect: 0x00334ee0 to 0x00336950. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/ee-rigid-v1.h"
#include "ps2-helpers/ee-rot-transpose-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/effect/cutscene_glare_effect.h"
#include "game/cutscene/cutscene_play.h"
#include "game/cutscene/cutscene_stream.h"

typedef union VectorView VectorView;
typedef struct MatrixView MatrixView;

/* Inferred camera matrix capture and per-sequence frame dispatch. */
typedef struct {
    int work[8];
    float eye[4],view[16],projection[16],screen[16];
} Camera;

/* Face descriptors contain flags and an index into the plane array. */
/* Textured screen rectangle with GS state. Color and blend roles inferred. */
union VectorView {
    float lane[4];
    __int128 packed;
    int i[4];
    unsigned int u[4];
    unsigned long long q[2];
};
typedef struct { VectorView point, direction; } Plane;
typedef struct { unsigned char flags, planeIndex; } Descriptor;
typedef struct {
    VectorView offset;
    const Descriptor *descriptor;
    const Plane *plane;
    int reserved[2];
} Face;
typedef struct {
    char unknown[0x100];
    int count;
    char reserved[12];
    Face face[1];
} Context;
struct MatrixView {
    VectorView row[4];
};
typedef struct {
    VectorView position;
    const unsigned char *flags;
    const VectorView *vertex;
    char pad[8];
} Entry;
typedef struct {
    char pad0[0x20];
    VectorView position;
    MatrixView view;
    char pad70[0x90];
    int count;
    char pad104[12];
    Entry entries[1];
} Geometry;
typedef struct { unsigned long long *cursor; } Packet;
typedef struct {
    float s, t, q;
    int pad;
    unsigned int color[4];
    VectorView xyzk;
} Primitive;
typedef union { float shape[4][4]; __int128 aligned[4]; } Matrix_335a00;
typedef struct { char data[0x70]; float view[16], projection[16]; } Camera_335b00;
/* Textured screen rectangle with GS state. Color and blend roles inferred. */
typedef union { unsigned u[4]; float f[4]; unsigned long long q[2]; } Packet_335ed0;
typedef struct {
    int w[4];
} __attribute__((aligned(16))) Vec_336520;
typedef struct {
    char pad0[0x20];
    VectorView position;
    char pad30[0x40];
    MatrixView projection;
} Scene;
typedef struct {
    unsigned char pad0[0x30];
    Vec4 pos;
} Mat;

extern void sceVu0ApplyMatrix(void *, const void *, const void *);
extern void sceVu0MulMatrix(MatrixView *, const MatrixView *, const MatrixView *);
extern void sceVu0SubVector(VectorView *, const VectorView *, const VectorView *);
extern void sceVu0ScaleVector(VectorView *, const VectorView *, float);
extern void sceVu0CopyVector(void *, const void *);
extern void sceVu0FTOI4Vector(VectorView *, const void *);
extern void sceVu0ScaleVectorXYZ(VectorView *, const VectorView *, float);
extern void character_get_joint_matrix(MatrixView *, short, short, int);
extern void *effect_packet_open(int, int, int);
extern void scene_set_fog(float, float, float, float);
extern float scene_get_fog_near(void);
extern float scene_get_fog_far(void);
extern float scene_get_fog_amount_min(void);
extern float scene_get_fog_amount_max(void);
extern float scene_get_screen_width(void);
extern float scene_get_screen_height(void);
extern int scene_get_view_matrix(float *);
extern int scene_get_screen_matrix(float *);
extern int scene_get_world_screen_matrix(float *);
extern void camera_get_position(float *);
extern void math_quaternion_from_vectors(VectorView *, const VectorView *, const VectorView *);
extern void math_matrix_from_quaternion(MatrixView *, const VectorView *);
extern void glare_mesh_init(Context *context, const Descriptor *descriptors, const Plane *planes);
extern void glare_draw_mesh(float size, MatrixView *world, const unsigned int *color, Geometry *geometry);
extern void glare_mesh_turn_basis(MatrixView *out, const VectorView *end, const VectorView *reference, const VectorView *origin);
extern void glare_mesh_calc_uv(float *x, float *y, float scale, const Matrix_335a00 *basis, const VectorView *start, const VectorView *end);
extern void glare_draw_sprite(int tile, float size, float depth, float *pos, unsigned long long blend, VectorView *color, Camera_335b00 *ctx);
extern void glare_draw_on_character(Scene *scene, float parameter);
extern const VectorView math_identity_matrix;
extern const VectorView math_identity_matrix_row_1;
extern const VectorView math_identity_matrix_row_2;
extern const VectorView math_identity_matrix_row_3;
extern char glare_mesh_vertex_table[];
extern char glare_mesh_strip_table[];
extern float glare_cutscene_40_fog_near;
extern float glare_cutscene_40_fog_far;
extern float glare_cutscene_15_depth_divisor;
extern Vec4 glare_four_points_positions[4];
extern char glare_four_points_mesh_color[];
extern char glare_mesh_world_matrix[];
extern Vec4 glare_mesh_world_position;
extern float glare_mesh_uv_size;
extern char glare_four_points_layer_1_color[];
extern float glare_four_points_layer_1_size;
extern float glare_four_points_layer_2_size;
extern float glare_four_points_layer_3_size;
extern char glare_four_points_layer_2_color[];
extern char glare_four_points_layer_3_color[];
extern unsigned glare_screen_overlay_alpha;
extern unsigned glare_tinted_overlay_alpha;
extern Vec_336520 glare_cutscene_39_point_positions[4];
extern Vec_336520 glare_cutscene_39_point_color;
extern Vec_336520 glare_cutscene_40_point_positions[4];
extern Vec_336520 glare_cutscene_40_point_color;
extern const int glare_on_character_joints[];
extern char glare_on_character_layer_1_color[];
extern int glare_on_character_layer_1_alpha;
extern char glare_on_character_layer_2_color[];
extern char glare_on_character_layer_3_color[];
extern int glare_on_character_layer_3_alpha;
extern char glare_fixed_pair_positions;
extern char glare_pair_layer_1_color[];
extern char glare_pair_layer_2_color[];
extern char glare_pair_layer_3_color[];

int glare_step(void *arg)
{
    Camera *camera=arg;
    int id;
    float time,value=0;
    id=cutscene_get_id();
    if(!id) return 1;
    time=cutscene_get_frame();
    if(time==0) time=cutscene_stream_get_frame();
    camera_get_position(camera->eye);
    scene_get_world_screen_matrix(camera->view);
    scene_get_view_matrix(camera->projection);
    scene_get_screen_matrix(camera->screen);
    switch(id){
    default: return 1;
    case 39: {
        int frame=(int)(0.999f+time);
        if(frame<=95) glare_draw_cutscene_points((void *)camera,id);
        break;
    }
    case 40: {
        int frame=(int)(0.999f+time);
        if(frame>=0 && frame<=419) glare_draw_four_points((void *)camera);
        if(frame<3261) glare_save_fog((unsigned char *)camera);
        else if(frame<3825){
            glare_set_fog(glare_cutscene_40_fog_near,glare_cutscene_40_fog_far,0,255);
            glare_draw_screen_overlay();
            glare_draw_tinted_overlay();
        } else glare_restore_fog((unsigned char *)camera);
        if(frame>=8545) glare_draw_cutscene_points((void *)camera,id);
        break;
    }
    case 17: {
        int frame=(int)(0.999f+time);
        if(frame>=175 && frame<=219) value=1400;
        glare_draw_on_character((Scene *)camera,value);
        break;
    }
    case 15: {
        int frame=(int)(0.999f+time);
        if(frame>=145.0f) value=glare_cutscene_15_depth_divisor;
        glare_draw_on_character((Scene *)camera,value);
        break;
    }
    case 18:
        glare_draw_beside_character((int)camera);
        break;
    case 19:
        glare_draw_fixed_pair(camera);
        break;
    }
    return 1;
}

void glare_save_fog(unsigned char * object0)
{
    float result1;
    float result3;
    float result5;
    float result7;

    result1 = scene_get_fog_near();
    *(float *)(object0 + 0xf0) = result1;
    result3 = scene_get_fog_far();
    *(float *)(object0 + 0xf4) = result3;
    result5 = scene_get_fog_amount_min();
    *(float *)(object0 + 0xf8) = result5;
    result7 = scene_get_fog_amount_max();
    *(float *)(object0 + 0xfc) = result7;
}

void glare_set_fog(float nearZ, float farZ, float transparent, float opacity)
{
    scene_set_fog(nearZ, farZ, transparent, opacity);
}

void glare_restore_fog(unsigned char * object0)
{
    extern void scene_set_fog(float, float, float, float);
    float value0;
    float value1;
    float value2;
    float value3;

    value0 = *(float *)(object0 + 0xf4);
    value1 = *(float *)(object0 + 0xf8);
    value2 = *(float *)(object0 + 0xfc);
    value3 = *(float *)(object0 + 0xf0);
    scene_set_fog(value3, value0, value1, value2);
}

void glare_draw_four_points(void *a0) {
    const float verticalOffset = 25.0f;
    int i;
    Vec4 v1;
    Vec4 v2;

    glare_mesh_init((Context *)a0, (const Descriptor *)glare_mesh_strip_table, (const Plane *)glare_mesh_vertex_table);
    for (i = 0; i < 4; i++) {
        sceVu0CopyVector(&glare_mesh_world_position, &glare_four_points_positions[i]);
        {
            float z = glare_mesh_world_position.z;
            float offset = verticalOffset;
            glare_mesh_world_position.z = z + offset;
        }
        glare_draw_mesh(glare_mesh_uv_size, (MatrixView *)glare_mesh_world_matrix, (const unsigned int *)glare_four_points_mesh_color, (Geometry *)a0);
    }
    for (i = 0; i < 4; i++) {
        float radius;
        sceVu0CopyVector(&v1, &glare_four_points_positions[i]);
        v1.z += verticalOffset;
        radius = glare_four_points_layer_1_size;
        glare_draw_sprite(2, radius, 0.0f, (float *)(&glare_four_points_positions[i]), 0x44, (VectorView *)glare_four_points_layer_1_color, (Camera_335b00 *)a0);
    }
    for (i = 0; i < 4; i++) {
        sceVu0CopyVector(&v2, &glare_four_points_positions[i]);
        v2.z += verticalOffset;
        glare_draw_sprite(0, glare_four_points_layer_2_size, 0.0f, (float *)&v2, 0x42, (VectorView *)glare_four_points_layer_2_color, (Camera_335b00 *)a0);
        glare_draw_sprite(0, glare_four_points_layer_3_size, 0.0f, (float *)&v2, 0x48, (VectorView *)glare_four_points_layer_3_color, (Camera_335b00 *)a0);
    }
}

void glare_mesh_init(Context *context, const Descriptor *descriptors, const Plane *planes)
{
    VectorView normal;
    int i;
    const Descriptor *descriptor;
    Face *face;
    const Plane *plane;
    float projection;

    if (!planes || !descriptors)
        return;
    for (i = 0;; i++) {
        descriptor = &descriptors[i];
        plane = &planes[descriptor->planeIndex];
        face = &context->face[i];
        face->descriptor = descriptor;
        face->plane = plane;
        sh3_vu_normalize3(&normal, &plane->direction);
        projection = plane->point.lane[0] * normal.lane[0]
                   + plane->point.lane[1] * normal.lane[1]
                   + plane->point.lane[2] * normal.lane[2];
        sceVu0ScaleVectorXYZ(&face->offset, &normal, -2.0f * -projection);
        face->offset.lane[3] = 1.0f;
        if (descriptor->flags & 2) {
            context->count = i + 1;
            break;
        }
    }
}

void glare_draw_mesh(float size, MatrixView *world, const unsigned int *color, Geometry *geometry)
{
    MatrixView projection;
    VectorView origin;
    MatrixView rotation;
    MatrixView inverse;
    VectorView screen;
    float s;
    float t;
    Packet *packet = effect_packet_open(1, 8, 3);
    unsigned long long *cursor = packet->cursor;
    unsigned long long *start = cursor;
    int i;
    int mode;
    float reciprocal = 1.0f / size;

    sceVu0MulMatrix(&projection, &geometry->view, world);
    sh3_rigid_inverse(&inverse, world);
    sceVu0ApplyMatrix(&origin, &inverse, &geometry->position);

    *cursor++ = 0x3000000000000001ull;
    *cursor++ = 0xeeeeeeeeull;
    *cursor++ = 0x000003fcc16fd81aull;
    *cursor++ = 8;
    *cursor++ = 0x0000008000000089ull;
    *cursor++ = 0x42;
    *cursor++ = 0x30002;
    *cursor++ = 0x47;
    *cursor++ = geometry->count | 0x302e400000008000ull;
    *cursor++ = 0x412;

    for (i = 0, mode = 6; i < geometry->count; i++, mode <<= 1) {
        const Entry *entry = &geometry->entries[i];

        if (*entry->flags & 1u) {
            mode |= 1;
            mode <<= 1;
            glare_mesh_turn_basis(&rotation, &entry->position, (const VectorView *)0, &origin);
        } else {
            glare_mesh_turn_basis(&rotation, &entry->position, (&entry[-1].position), &origin);
        }

        glare_mesh_calc_uv(&s, &t, reciprocal, (Matrix_335a00 *)&rotation, entry->vertex, &origin);
        ((Primitive *)cursor)->s = s;
        ((Primitive *)cursor)->t = t;
        ((Primitive *)cursor)->q = 1.0f;
        ((Primitive *)cursor)->color[0] = color[0];
        ((Primitive *)cursor)->color[1] = color[1];
        ((Primitive *)cursor)->color[2] = color[2];
        ((Primitive *)cursor)->color[3] = color[3];

        sceVu0ApplyMatrix(&screen, &projection, entry->vertex);
        if (screen.lane[3] < 200.0f || screen.lane[2] <= 0.0f) {
            packet->cursor = start;
            return;
        }
        sceVu0ScaleVector(&screen, &screen, 1.0f / screen.lane[3]);
        if (screen.lane[0] < 500.0f || !(screen.lane[0] <= 3596.0f) ||
            screen.lane[1] < 500.0f || !(screen.lane[1] <= 3596.0f)) {
            packet->cursor = start;
            return;
        }
        sceVu0FTOI4Vector(&((Primitive *)cursor)->xyzk, &screen);
        if (mode & 7)
            ((Primitive *)cursor)->xyzk.i[3] = 0x8800;
        else
            ((Primitive *)cursor)->xyzk.i[3] = 0x800;

        cursor += sizeof(Primitive) / sizeof(*cursor);
    }
    packet->cursor = cursor;
}

void glare_mesh_turn_basis(MatrixView *out, const VectorView *end, const VectorView *reference, const VectorView *origin)
{
    VectorView axis;
    VectorView direction;
    VectorView rotation;
    MatrixView transform;

    if (reference == 0) {
        axis.lane[3] = 0.0f;
        axis.lane[1] = 0.0f;
        axis.lane[2] = 1.0f;
        axis.lane[0] = 0.0f;
        sceVu0CopyVector(&out->row[0], &math_identity_matrix);
        sceVu0CopyVector(&out->row[1], &math_identity_matrix_row_1);
        sceVu0CopyVector(&out->row[2], &math_identity_matrix_row_2);
        sceVu0CopyVector(&out->row[3], &math_identity_matrix_row_3);
    } else {
        sceVu0SubVector(&axis, reference, origin);
        sh3_vu_normalize3(&axis, &axis);
    }
    sceVu0SubVector(&direction, end, origin);
    sh3_vu_normalize3(&direction, &direction);
    math_quaternion_from_vectors(&rotation, &axis, &direction);
    math_matrix_from_quaternion(&transform, &rotation);
    sceVu0MulMatrix(out, &transform, out);
}

void glare_mesh_calc_uv(float *x, float *y, float scale, const Matrix_335a00 *basis,
                  const VectorView *start, const VectorView *end)
{
    VectorView result, delta;
    Matrix_335a00 inverse;
    Matrix_335a00 *rotation;

    sceVu0SubVector(&delta, start, end);
    rotation = &inverse;
    sh3_rot_transpose(basis, rotation);
    sceVu0ApplyMatrix(&result, rotation, &delta);
    *x = 0.8125f + (0.060546875f * (scale * result.lane[0]));
    *y = 0.4375f + (0.060546875f * (scale * result.lane[1]));
}

void glare_draw_sprite(int tile, float size, float depth, float *pos, unsigned long long blend, VectorView *color, Camera_335b00 *ctx)
{
    float p[4], v[4];
    float u,t,inv;
    VectorView **cursor = effect_packet_open(1,8,3);
    VectorView *out = *cursor;
    out[0].q[0] = 0x4000000000000001ULL;
    out[0].q[1] = 0x1eee;
    out[1].q[0] = 0x1ff001fffULL;
    out[1].q[1] = 8;
    out[2].q[0] = blend;
    out[2].q[1] = 0x42;
    if (depth != 0.0f) out[3].q[0] = 0x50002;
    else out[3].q[0] = 0x30002;
    out[3].q[1] = 0x47;
    out[4].packed = color->packed;
    out[5].q[0] = 0x402f400000008001ULL;
    out[5].q[1] = 0x4242;
    switch (tile) {
    case 0: u = 1.0f/512; t = 193.0f/512; break;
    case 1: u = 65.0f/512; t = 193.0f/512; break;
    case 2: u = 1.0f/512; t = 257.0f/512; break;
    }
    out[6].lane[0] = u; out[6].lane[1] = t; out[6].lane[2] = 1.0f;
    out[8].lane[0] = 62.0f/512 + u; out[8].lane[1] = 62.0f/512 + t; out[8].lane[2] = 1.0f;
    sceVu0ApplyMatrix(p,ctx->view,pos);
    p[0] -= 0.5f * size;
    p[1] -= 0.5f * size;
    sceVu0ApplyMatrix(v,ctx->projection,p);
    if (v[3] < 200.0f || v[2] <= 0.0f) {
        *cursor = out;
        return;
    }
    inv = 1.0f / v[3];
    v[0] *= inv;
    v[1] *= inv;
    if (depth != 0.0f) v[2] /= depth;
    else v[2] *= inv;
    if (v[0] < 500.0f || v[0] > 3596.0f || v[1] < 500.0f || v[1] > 3596.0f) {
        *cursor = out;
        return;
    }
    sceVu0FTOI4Vector(out+7,v);
    out[7].u[3] = 0x800;
    p[0] += size;
    p[1] += size;
    sceVu0ApplyMatrix(v,ctx->projection,p);
    inv = 1.0f / v[3];
    v[0] *= inv;
    v[1] *= inv;
    if (depth != 0.0f) v[2] /= depth;
    else v[2] *= inv;
    sceVu0FTOI4Vector(out+9,v);
    out[9].u[3] = 0x800;
    *cursor = out + 10;
}

void glare_draw_screen_overlay(void)
{
    Packet_335ed0 **cursor = effect_packet_open(1,8,3);
    Packet_335ed0 *out = *cursor;
    out[0].q[0] = 0x4000000000000001ULL;
    out[0].q[1] = 0x1eee;
    out[1].q[0] = 0x1ff001fffULL;
    out[1].q[1] = 8;
    out[2].q[0] = 0x89;
    out[2].q[1] = 0x42;
    out[3].q[0] = 0x30002;
    out[3].q[1] = 0x47;
    out[4].u[0] = 128;
    out[4].u[1] = 128;
    out[4].u[2] = 128;
    out[4].u[3] = glare_screen_overlay_alpha;
    out[5].q[0] = 0x402f400000008001ULL;
    out[5].q[1] = 0x4242;
    out[6].f[0] = 257.0f / 512.0f;
    out[6].f[1] = 193.0f / 512.0f;
    out[6].f[2] = 1.0f;
    out[7].u[0] = 16.0f * (2046.0f - 0.5f * scene_get_screen_width());
    out[7].u[1] = 16.0f * (2046.0f - 0.5f * scene_get_screen_height());
    out[7].u[2] = 0xffdc0;
    out[7].u[3] = 0x800;
    out[8].f[0] = 383.0f / 512.0f;
    out[8].f[1] = 255.0f / 512.0f;
    out[8].f[2] = 1.0f;
    out[9].u[0] = 16.0f * (2050.0f + 0.5f * scene_get_screen_width());
    out[9].u[1] = 16.0f * (2050.0f + 0.5f * scene_get_screen_height());
    out[9].u[2] = 0xffdc0;
    out[9].u[3] = 0x800;
    *cursor = out + 10;
}

void glare_draw_tinted_overlay(void)
{
    Packet_335ed0 **cursor = effect_packet_open(1,8,3);
    Packet_335ed0 *out = *cursor;
    out[0].q[0] = 0x4000000000000001ULL;
    out[0].q[1] = 0x1eee;
    out[1].q[0] = 0x1ff001fffULL;
    out[1].q[1] = 8;
    out[2].q[0] = 0x48;
    out[2].q[1] = 0x42;
    out[3].q[0] = 0x30002;
    out[3].q[1] = 0x47;
    out[4].u[0] = 120;
    out[4].u[1] = 130;
    out[4].u[2] = 100;
    out[4].u[3] = glare_tinted_overlay_alpha;
    out[5].q[0] = 0x402f400000008001ULL;
    out[5].q[1] = 0x4242;
    out[6].f[0] = 129.0f / 512.0f;
    out[6].f[1] = 193.0f / 512.0f;
    out[6].f[2] = 1.0f;
    out[7].u[0] = 16.0f * (2046.0f - 0.62f * scene_get_screen_width());
    out[7].u[1] = 16.0f * (2046.0f - 0.3f * scene_get_screen_height());
    out[7].u[2] = 0xffe60;
    out[7].u[3] = 0x800;
    out[8].f[0] = 255.0f / 512.0f;
    out[8].f[1] = 255.0f / 512.0f;
    out[8].f[2] = 1.0f;
    out[9].u[0] = 16.0f * (2050.0f + 0.62f * scene_get_screen_width());
    out[9].u[1] = 16.0f * (2050.0f + 0.7f * scene_get_screen_height());
    out[9].u[2] = 0xffe60;
    out[9].u[3] = 0x800;
    *cursor = out + 10;
}

void glare_draw_cutscene_points(void *context, int mode)
{
    int i;
    unsigned int offset;
    switch (mode) {
    case 0x27:
        for (i = 0, offset = 0; i < 4; i++, offset += sizeof(Vec_336520)) {
            float radius = 200.0f;
            Vec_336520 *point = (Vec_336520 *)((unsigned int)glare_cutscene_39_point_positions + offset);
            glare_draw_sprite(0, radius, 0.0f, (float *)point, 0x48, (VectorView *)&glare_cutscene_39_point_color, context);
        }
        break;
    case 0x28:
        for (i = 0, offset = 0; i < 4; i++, offset += sizeof(Vec_336520)) {
            float radius = 175.0f;
            Vec_336520 *point = (Vec_336520 *)((unsigned int)glare_cutscene_40_point_positions + offset);
            glare_draw_sprite(0, radius, 0.0f, (float *)point, 0x48, (VectorView *)&glare_cutscene_40_point_color, context);
        }
        break;
    }
}

void glare_draw_on_character(Scene *scene, float parameter)
{
    MatrixView pose;
    VectorView projected;
    VectorView direction;
    VectorView *position;
    int i, opacity;
    float scale, limit, facing, range;

    for (i = 0; i < 2; ++i) {
        character_get_joint_matrix(&pose, 0x1009, 0, glare_on_character_joints[i]);
        sceVu0ApplyMatrix(&projected, &scene->projection, &pose.row[3]);
        position = &pose.row[3];
        if (projected.lane[2] < 9000.0f)
            scale = 1.0f + 0.000111111112f * (2.0f * (9000.0f - projected.lane[2]));
        else
            scale = 1.0f;

        {
            float x = position->lane[0];
            float y = pose.row[3].lane[1];
            float z = pose.row[3].lane[2];
            direction.lane[0] = scene->position.lane[0] - x;
            direction.lane[1] = scene->position.lane[1] - y;
            direction.lane[2] = scene->position.lane[2] - z;
        }
        sh3_vu_normalize3(&direction, &direction);
        if (direction.lane[0] >= 0.0f) {
            facing = direction.lane[0];
        } else {
            facing = -direction.lane[0];
        }
        facing += 0.1f;
        if (!(facing <= 1.0f))
            facing = 1.0f;
        scale *= facing;

        opacity = (int)(100.0f * scale);
        if (opacity >= 254)
            opacity = 254;
        glare_on_character_layer_3_alpha = opacity;
        range = 450.0f * scale;
        glare_on_character_layer_1_alpha = opacity;

        glare_draw_sprite(0, range, parameter, position->lane, 0x48, (VectorView *)glare_on_character_layer_1_color, (Camera_335b00 *)scene);
        glare_draw_sprite(1, range, parameter, position->lane, 0x42, (VectorView *)glare_on_character_layer_2_color, (Camera_335b00 *)scene);
        glare_draw_sprite(1, 1200.0f * scale, parameter, position->lane, 0x48, (VectorView *)glare_on_character_layer_3_color, (Camera_335b00 *)scene);
    }
}

void glare_draw_beside_character(int arg0) {
    Mat m;
    Vec4 p[2];
    character_get_joint_matrix((MatrixView *)&m, (short)0x1009, (short)0, 0);
    p[0].x = -1207.0f + m.pos.x;
    p[0].y = 311.0f + m.pos.y;
    p[0].w = 1.0f;
    p[1].w = 1.0f;
    p[0].z = 444.0f + m.pos.z;
    p[1].x = -1208.0f + m.pos.x;
    p[1].y = 312.0f + m.pos.y;
    p[1].z = -444.0f + m.pos.z;
    glare_draw_pair((Vec4 *)p, (void *)arg0);
}

void glare_draw_fixed_pair(void *x) { glare_draw_pair((Vec4 *)&glare_fixed_pair_positions, x); }

void glare_draw_pair(Vec4 *a0, void *a1) {
    int i;
    for (i = 0; i < 2; i++) {
        Vec4 tmp;
        sceVu0CopyVector(&tmp, &a0[i]);
        glare_draw_sprite(0, 20.0f, 0.0f, &tmp.x, 0x48, (VectorView *)glare_pair_layer_1_color, a1);
        glare_draw_sprite(0, 35.0f, 0.0f, &tmp.x, 0x48, (VectorView *)glare_pair_layer_2_color, a1);
        tmp.x = -45.0f + a0[i].x;
        glare_draw_sprite(0, 275.0f, 0.0f, &tmp.x, 0x48, (VectorView *)glare_pair_layer_3_color, a1);
    }
}
