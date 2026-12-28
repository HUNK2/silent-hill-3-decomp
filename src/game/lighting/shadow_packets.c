/* lighting/shadow_packets: 0x00176fb0 to 0x00177c60. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-matrix-v1.h"
#include "ps2-helpers/ee-pair-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/lighting/shadow_packets.h"
#include "game/lighting/shadow_settings.h"
#include "game/lighting/shadow_volume.h"
#include "game/stage/scene_environment.h"

typedef struct Pair2 Pair2;
typedef struct Source Source;

/* Precompute GIF tags for progressively larger primitive packets. */
typedef struct { unsigned long long tag, regs; } Pair;
typedef struct {
    unsigned char data[0xc0];
    int color[4];
    Pair header, end, start, primitive[8], blend[2];
    int flags[4];
    float direction[4];
    unsigned char unused[0x30];
    unsigned links[2];
} State;

struct Pair2 {
    __int128 words[2];
};
struct Source {
    char pad0[320];
    Pair2 materials[4];
};
typedef struct {
    Pair2 block0[2];
    Pair2 block40[4];
    char padc0[0xc0];
    unsigned long long f180, f188, f190, f198;
    char pad1a0[8];
    unsigned int f1a8;
    char pad1ac[0x14];
    Quad f1c0, f1d0;
    int f1e0;
} Record;
typedef struct {
    char pad[0x1f0];
    void *f0;
    unsigned int f4;
} S177;
typedef struct {
    int f0;
    unsigned int *f4;
} Buf;
typedef struct {
    unsigned char data[0xc0];
    int color[4];
    Pair header, end, start, primitive[8], blend[2];
    int flags[4];
    float direction[4];
    unsigned char unused[0x50];
    unsigned links[2];
} State_177300;
typedef float VectorView[4] __attribute__((aligned(16)));
typedef struct { VectorView row[4]; } MatrixView;
typedef struct {
    char reserved[0x140];
    MatrixView matrices[2];
} Source_1774c0;
typedef struct {
    MatrixView matrices[3];
    char reserved0[0xe8];
    int type;
    char reserved1[0x14];
    VectorView origin, direction;
    float distance;
    char reserved2[0xc];
    int attributes[4];
} State_1774c0;
typedef struct {
    char pad[0x210];
    void *f0;
    unsigned int f4;
} S177_177630;
typedef struct {
    unsigned char data[0x80];
    int color[4];
    Pair header, end, start, primitive[8], blend[2];
    int flags[4];
    float direction[4];
    unsigned char unused[0x40];
    unsigned links[2];
} State_1776f0;

typedef struct {
    Pair2 materials[4];
    char pad80[0x100];
    Vector origin, direction;
    float offset;
    char pad1a4[0xc];
    int flags;
} Record_1778b0;
typedef struct {
    char pad[0x1c0];
    void *f1c0;
    unsigned int f1c4;
} S177_1779c0;
typedef struct {
    float reserved, nearPlane, farPlane;
    volatile int format;
} Parameters;
typedef struct {
    MatrixView matrix[3];
    int format[3], alpha;
    unsigned long long packet[6];
    char reserved0[8];
    float x, y;
    unsigned long long mode, control;
    float nearPlane, farPlane;
    int options[3];
    char reserved1[12];
    int flags[2];
} State_177a60;
typedef struct {
    Pair2 unknown0[2];
    Pair2 block40[4];
    Pair2 unknownc0[4];
    Pair2 block140[4];
} Record_177c10;
typedef struct {
    char pad[0x140];
    void *f0;
    unsigned int f4;
} S177_177c60;

extern void shadow_get_spot_light(void *, void *, void *);
extern void camera_get_position(void *);
extern int shadow_volume_block_flag;
extern int shadow_cap_for_one_clipped_vertex_is_on;
extern int shadow_cap_for_two_clipped_vertices_is_on;
extern int shadow_cap_for_three_clipped_vertices_is_on;
extern int shadow_cap_block_flag_w;
extern int shadow_map_clipped_polygon_is_drawn;
extern int shadow_area_blend_mode;

void shadow_packets_init_volume_block(State *p)
{
    p->color[0] = 8;
    p->color[1] = 8;
    p->color[2] = 8;
    p->color[3] = 128;
    p->header.tag = 0x1000000000000001ULL;
    p->header.regs = 1;
    p->end.tag = 0x8000;
    p->end.regs = 0;
    p->start.tag = 0x5022c00000000001ULL;
    p->start.regs = 0x4444e;
    p->primitive[0].tag = 0x5021c00000008001ULL;
    p->primitive[0].regs = 0x444e1ULL;
    p->primitive[1].tag = 0x6022c00000008001ULL;
    p->primitive[1].regs = 0x4444e1ULL;
    p->primitive[2].tag = 0x7022c00000008001ULL;
    p->primitive[2].regs = 0x44444e1ULL;
    p->primitive[3].tag = 0x8022c00000008001ULL;
    p->primitive[3].regs = 0x444444e1ULL;
    p->primitive[4].tag = 0x9022c00000008001ULL;
    p->primitive[4].regs = 0x4444444e1ULL;
    p->primitive[5].tag = 0xa022c00000008001ULL;
    p->primitive[5].regs = 0x44444444e1ULL;
    p->primitive[6].tag = 0xb022c00000008001ULL;
    p->primitive[6].regs = 0x444444444e1ULL;
    p->primitive[7].tag = 0xc022c00000008001ULL;
    p->primitive[7].regs = 0x4444444444e1ULL;
    p->flags[0] = 1;
    p->flags[1] = 0;
    p->flags[2] = 0;
    p->flags[3] = 0;
    p->direction[0] = 0.0f;
    p->direction[1] = 1.0f;
    p->direction[2] = 0.0f;
    p->direction[3] = 0.0f;
    p->links[0] = 0;
    p->links[1] = 0;
}

/* Both record inputs and the destination have quadword alignment. */
void shadow_packets_set_volume_block(Record *record, const Source *source, const Pair2 *head,
                  unsigned int kind, int alternate)
{
    sh3_copy_pair(&record->block0[0], &head[0]);
    sh3_copy_pair(&record->block0[1], &head[1]);
    sh3_copy_pair(&record->block40[0], &source->materials[0]);
    sh3_copy_pair(&record->block40[1], &source->materials[1]);
    sh3_copy_pair(&record->block40[2], &source->materials[2]);
    sh3_copy_pair(&record->block40[3], &source->materials[3]);

    if (alternate) {
        record->f188 = 0x42;
        record->f180 = 0x42;
        record->f198 = 0x42;
        record->f190 = 0x48;
    } else {
        record->f198 = 0x42;
        record->f190 = 0x42;
        record->f188 = 0x42;
        record->f180 = 0x48;
    }
    camera_get_position(&record->f1c0);
    scene_get_view_direction(&record->f1d0);
    record->f1e0 = shadow_volume_block_flag;
    record->f1a8 = kind;
}

void shadow_packets_write_volume_upload(S177 *a0, Buf *a1, char *a2) {
    unsigned int *p = a1->f4;
    a0->f0 = p;
    a0->f4 = (int)a2;
    p[0] = 0x50000000;
    p[1] = a0->f4;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0x30000023;
    p[5] = (unsigned int)(a0) & 0x7fffffff;
    p[6] = 0x01000101;
    p[7] = 0x6c23000f;
    p[8] = 0x10000000;
    p[9] = 0;
    p[10] = 0x0300006e;
    p[11] = 0x020001c9;
    shadow_stats_add_setup(0x30);
    p[12] = 0x70000000;
    p[13] = 0;
    *(unsigned long long *)&p[14] = 0;
    a1->f4 = p + 12;
}

void shadow_packets_init_cap_block(State_177300 *p)
{
    p->color[0] = 8;
    p->color[1] = 8;
    p->color[2] = 8;
    p->color[3] = 128;
    p->header.tag = 0x1000000000000001ULL;
    p->header.regs = 1;
    p->end.tag = 0x8000;
    p->end.regs = 0;
    p->start.tag = 0x5022c00000000001ULL;
    p->start.regs = 0x4444e;
    p->primitive[0].tag = 0x5021c00000008001ULL;
    p->primitive[0].regs = 0x444e1ULL;
    p->primitive[1].tag = 0x6022c00000008001ULL;
    p->primitive[1].regs = 0x4444e1ULL;
    p->primitive[2].tag = 0x7022c00000008001ULL;
    p->primitive[2].regs = 0x44444e1ULL;
    p->primitive[3].tag = 0x8022c00000008001ULL;
    p->primitive[3].regs = 0x444444e1ULL;
    p->primitive[4].tag = 0x9022c00000008001ULL;
    p->primitive[4].regs = 0x4444444e1ULL;
    p->primitive[5].tag = 0xa022c00000008001ULL;
    p->primitive[5].regs = 0x44444444e1ULL;
    p->primitive[6].tag = 0xb022c00000008001ULL;
    p->primitive[6].regs = 0x444444444e1ULL;
    p->primitive[7].tag = 0xc022c00000008001ULL;
    p->primitive[7].regs = 0x4444444444e1ULL;
    p->blend[0].regs = 0x42;
    p->blend[0].tag = 0x42;
    p->blend[1].regs = 0x42;
    p->blend[1].tag = 0x48;
    p->flags[0] = 1;
    p->flags[1] = 0;
    p->flags[2] = 0;
    p->flags[3] = 0;
    p->direction[0] = 0.0f;
    p->direction[1] = 1.0f;
    p->direction[2] = 0.0f;
    p->direction[3] = 0.0f;
    p->links[0] = 0;
    p->links[1] = 0;
}

static inline void pointOnLine(float amount, const VectorView *input, const VectorView *origin, VectorView *output)
{
    sh3_vu_scale4(output, input, amount);
    sh3_vu_add4(output, output, origin);
}
void shadow_packets_set_cap_block(State_1774c0 *state, const Source_1774c0 *source, const MatrixView *matrix, int type)
{
    VectorView point, temp0, temp1, temp2;
    const VectorView *direction;
    VectorView *working;
    float distance, adjusted;
    sh3_copy_matrix4(&state->matrices[0], matrix);
    sh3_copy_matrix4(&state->matrices[1], &source->matrices[0]);
    sh3_copy_matrix4(&state->matrices[2], &source->matrices[1]);

    camera_get_position(&state->origin);
    scene_get_view_direction(&state->direction);
    distance = shadow_get_near_distance();
    shadow_get_spot_light(&temp0, &temp1, &temp2);
    adjusted = distance;
    pointOnLine(adjusted += 0.0001f, direction = &state->direction,
                &state->origin, working = &point);
    state->direction[3] = sh3_fpu_dot3(*direction, *working);
    state->attributes[0] = shadow_cap_for_one_clipped_vertex_is_on;
    state->attributes[1] = shadow_cap_for_two_clipped_vertices_is_on;
    state->attributes[2] = shadow_cap_for_three_clipped_vertices_is_on;
    state->attributes[3] = shadow_cap_block_flag_w;
    state->distance = distance;
    state->type = type;
}

void shadow_packets_write_cap_upload(S177_177630 *a0, Buf *a1, char *a2) {
    unsigned int *p = a1->f4;
    a0->f0 = a1;
    a0->f4 = (int)a2;
    p[0] = 0x50000000;
    p[1] = a0->f4;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0x30000020;
    p[5] = (unsigned int)(a0) & 0x7fffffff;
    p[6] = 0x01000101;
    p[7] = 0x6c20000f;
    p[8] = 0x10000000;
    p[9] = 0;
    p[10] = 0x03000078;
    p[11] = 0x020001c4;
    shadow_stats_add_setup(0x30);
    p[12] = 0x70000000;
    p[13] = 0;
    *(unsigned long long *)&p[14] = 0;
    a1->f4 = p + 12;
}

void shadow_packets_init_map_block(State_1776f0 *p)
{
    p->color[0] = 8;
    p->color[1] = 8;
    p->color[2] = 8;
    p->color[3] = 128;
    p->header.tag = 0x1000000000000001ULL;
    p->header.regs = 1;
    p->end.tag = 0x8000;
    p->end.regs = 0;
    p->start.tag = 0x5022c00000000001ULL;
    p->start.regs = 0x4444e;
    p->primitive[0].tag = 0x5021c00000008001ULL;
    p->primitive[0].regs = 0x444e1ULL;
    p->primitive[1].tag = 0x6022c00000008001ULL;
    p->primitive[1].regs = 0x4444e1ULL;
    p->primitive[2].tag = 0x7022c00000008001ULL;
    p->primitive[2].regs = 0x44444e1ULL;
    p->primitive[3].tag = 0x8022c00000008001ULL;
    p->primitive[3].regs = 0x444444e1ULL;
    p->primitive[4].tag = 0x9022c00000008001ULL;
    p->primitive[4].regs = 0x4444444e1ULL;
    p->primitive[5].tag = 0xa022c00000008001ULL;
    p->primitive[5].regs = 0x44444444e1ULL;
    p->primitive[6].tag = 0xb022c00000008001ULL;
    p->primitive[6].regs = 0x444444444e1ULL;
    p->primitive[7].tag = 0xc022c00000008001ULL;
    p->primitive[7].regs = 0x4444444444e1ULL;
    p->blend[0].regs = 0x42;
    p->blend[0].tag = 0x42;
    p->blend[1].regs = 0x42;
    p->blend[1].tag = 0x48;
    p->flags[0] = 1;
    p->flags[1] = 0;
    p->flags[2] = 0;
    p->flags[3] = 0;
    p->direction[3] = 0.0f;
    p->direction[2] = 0.0f;
    p->direction[0] = 0.0f;
    p->direction[1] = 1.0f;
    p->links[0] = 0;
    p->links[1] = 0;
}

static inline void pointOnLine_1778b0(float amount, const Vector *input, const Vector *origin, Vector *output)
{
    sh3_vu_scale4(output, input, amount);
    sh3_vu_add4(output, output, origin);
}
/* Material blocks and vector fields use quadword alignment. */
void shadow_packets_set_map_block(Record_1778b0 *record, const Source *source)
{
    Vector point;
    Vector first, second, third;
    const Vector *direction;
    Vector *working;
    float distance, adjusted;

    sh3_copy_pair(&record->materials[0], &source->materials[0]);
    sh3_copy_pair(&record->materials[1], &source->materials[1]);
    sh3_copy_pair(&record->materials[2], &source->materials[2]);
    sh3_copy_pair(&record->materials[3], &source->materials[3]);
    camera_get_position(&record->origin);
    scene_get_view_direction(&record->direction);
    distance = shadow_get_near_distance();
    shadow_get_spot_light(&first, &second, &third);

    adjusted = distance;
    pointOnLine_1778b0(adjusted += 0.0001f, direction = &record->direction,
                &record->origin, working = &point);
    record->direction.v[3] = sh3_fpu_dot3(direction->v, working->v);
    record->offset = distance;
    record->flags = shadow_map_clipped_polygon_is_drawn;
}

void shadow_packets_write_map_upload(S177_1779c0 *a0, Buf *a1, char *a2) {
    unsigned int *p = a1->f4;
    a0->f1c0 = a1;
    a0->f1c4 = (int)a2;
    p[0] = 0x50000000;
    p[1] = a0->f1c4;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0x3000001d;
    p[5] = (unsigned int)a0 & 0x7fffffff;
    p[6] = 0x01000101;
    p[7] = 0x6c1d000f;
    p[8] = 0x10000000;
    p[9] = 0;
    p[10] = 0x0300006e;
    p[11] = 0x020001c9;
    p[12] = 0x70000000;
    p[13] = 0;
    *(unsigned long long *)&p[14] = 0;
    a1->f4 = p + 12;
}

void shadow_packets_init_area_block(State_177a60 *state, const Parameters *parameters)
{
    MatrixView identity;
    sh3_vu_identity4(&identity);
    sh3_copy_matrix4(&state->matrix[1], &identity);
    sh3_copy_matrix4(&state->matrix[2], &identity);
    state->format[0] = parameters->format;
    state->format[1] = parameters->format;
    state->format[2] = parameters->format;
    state->alpha = 0x80;
    state->packet[0] = 0x1000000000000001ULL;
    state->packet[1] = 1;
    state->packet[2] = 0x8000;
    state->packet[3] = 0;
    state->packet[4] = 0x2022400000008000ULL;
    state->packet[5] = 0x41;
    state->x = scene_get_fog_offset();
    state->y = scene_get_fog_scale();
    switch (shadow_area_blend_mode) {
    case 1:
        state->control = 0x42;
        state->mode = 0x44;
        break;
    case 2:
        state->control = 0x42;
        state->mode = 0x48;
        break;
    case 3:
        state->control = 0x42;
        state->mode = 0x42;
        break;
    case 4:
        state->control = 0x42;
        state->mode = 0x88;
        break;
    }
    state->nearPlane = parameters->nearPlane;
    state->farPlane = parameters->farPlane;
    state->options[0] = 0;
    state->options[1] = 0;
    state->options[2] = 0;
    state->flags[0] = 0;
    state->flags[1] = 0;
}

/* The layouts encode 32-byte blocks at 16-byte aligned addresses. */
void shadow_packets_set_area_matrices(Record_177c10 *dst, const Record_177c10 *src)
{
    sh3_copy_pair(&dst->block40[0], &src->block140[0]);
    sh3_copy_pair(&dst->block40[1], &src->block140[1]);
    sh3_copy_pair(&dst->block40[2], &src->block140[2]);
    sh3_copy_pair(&dst->block40[3], &src->block140[3]);
}

void shadow_packets_write_area_upload(S177_177c60 *a0, Buf *a1, char *a2) {
    unsigned int *p = a1->f4;
    a0->f0 = a1;
    a0->f4 = (int)a2;
    p[0] = 0x50000000;
    p[1] = a0->f4;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0x30000010;
    p[5] = (unsigned int)((char *)a0 + 0x40) & 0x7fffffff;
    p[6] = 0x01000101;
    p[7] = 0x6c100010;
    p[8] = 0x10000000;
    p[9] = 0;
    p[10] = 0x0300006e;
    p[11] = 0x020001c9;
    shadow_stats_add_setup(0x30);
    p[12] = 0x70000000;
    p[13] = 0;
    *(unsigned long long *)&p[14] = 0;
    a1->f4 = p + 12;
}
