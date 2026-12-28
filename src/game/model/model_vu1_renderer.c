/* model/model_vu1_renderer: 0x001d3d50 to 0x001d67e0. The grouping is likely. */

#include "basic.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-minword-v1.h"
#include "game/model/model_vu1_renderer.h"
#include "game/character/character_model_access.h"
#include "game/character/character_ordering_table.h"
#include "game/character/character_packet_buffers.h"
#include "game/character/current_character.h"
#include "game/graphics/vif_dma_channels.h"
#include "game/model/character_texture_layer.h"

typedef struct PacketState PacketState;
typedef struct Matrix Matrix;
typedef struct Model Model;
typedef struct Mesh Mesh;
typedef struct Mesh2 Mesh2;
typedef union Q Q;
typedef struct Packet2 Packet2;
typedef struct Channel2 Channel2;

typedef unsigned long long Word;
typedef struct {
    Word first;
    unsigned second, third;
    Word block, registers, value, flags, reserved, mode;
} Packet;
typedef union {
    unsigned word[4];
    float scalar[4];
    unsigned long long halves[2];
    __int128 quad;
} Qword;
struct PacketState {
    unsigned char pad[25248];
    unsigned long long highlight_texture_register;
};
typedef unsigned int quad __attribute__((mode(TI)));
typedef struct { quad q; } Q1d3;
typedef struct { unsigned long long d[0x36]; } Pkt1d3;
typedef struct { unsigned int w[8]; } Pkt1d4;
/* Two VU data banks. Matrix and scratch layouts inferred from offsets. */
typedef float Vec[4];
typedef struct { Vec v[8]; } MatrixPair;
typedef struct { float vec[4]; } Vec_1d44f0;
struct Matrix {
    Vec_1d44f0 row[4];
};
typedef struct {
    MatrixPair second_group_lights[4];
    Matrix local_lights[8];
    MatrixPair first_group_lights;
    Vec clip[4];
    Matrix specular_matrix;
    Vec env[8];
    Vec layer_fade_parameters, layer_texcoord_transform;
    Matrix layer_matrix;
    Vec spare[2], local_fog_position, local_fog_parameters, tail[2];
} Bank;
#define UNCACHED(p) ((Vec *)(((unsigned)(p) & 0x0fffffff) | 0x20000000))
/* VIF packet descriptors. Element names inferred from unpack transfers. */
typedef struct { unsigned short index, dest, count; } Transfer;
/* VIF transfer state and model attributes inferred. */
struct Model {
    char reserved00[0x8];
    unsigned int offset;
    unsigned int size;
    int base;
    int transfers;
    int transferOffset;
    unsigned int firstCount;
    unsigned int firstOffset;
    unsigned int secondCount;
    unsigned int secondOffset;
    unsigned int firstDest;
    unsigned int secondDest;
    char reserved34[0xc];
    unsigned char mode;
    char reserved41[0x3];
    unsigned char f44;
    float intensity;
    float gloss;
    float factor;
    float other[3];
    float color[4];
    float specular[4];
};
/* Packet words and mesh fields are provisional. The strip starts with
 * two restart-tagged vertices before any drawable triangle. */

typedef union { __int128 q; u64 d[2]; int w[4]; } Quad;
typedef struct { Quad words[13]; } Packet_1d4d40;
struct Mesh {
    char pad[56];
    int material;
    int texture;
};
typedef struct { char pad[24]; int first, last; } Strip;
typedef struct { char pad[128]; Packet_1d4d40 *current; } Channel;
union Q {
    __int128 q;
    unsigned long long d[2];
    int w[4];
    float f[4];
};
struct Packet2 {
    Q words[27];
};
struct Mesh2 {
    char pad0[56];
    int material;
    int texture;
    char other[64];
    float scale[3];
};
struct Channel2 {
    char pad[128];
    Packet2 *current;
};
typedef struct {
    char pad[0x42];
    unsigned char f42;
} Arg;
typedef struct {
    unsigned char pad0[0x40];
    unsigned char f40;
    unsigned char f41;
    unsigned char f42;
    unsigned char pad43[2];
    unsigned char f45;
} Obj_1d65d0;
typedef void (*Fn)(int, Obj_1d65d0 *);
typedef void (*Fn1)(int *);
typedef void (*Fn2)(int, int *, int);

extern int dma_send_normal(void *, void *, int);
extern int dma_sync_channel(void *, int, int);
extern int sceDmaGetChan(int);
extern void sceVif0PkInit(void *, unsigned int);
extern void sceVif0PkTerminate(void *);
extern void sceVif0PkCnt(void *, int);
extern void sceVif0PkRef(void *, void *, unsigned, unsigned, unsigned, unsigned);
extern void sceVif0PkCall(Pkt1d4 *, char *, int);
extern void sceVif0PkEnd(void *, int);
extern float *sceVif0PkReserve(void *, int);
extern void sceVif0PkAddCode(void *, unsigned int);
extern void sceVif0PkAddData(void *,unsigned);
extern void sceVif0PkRefMpg(void *, unsigned short, const void *, int, int);
extern void sceVu0ApplyMatrix(void *, void *, void *);
extern void sceVu0CopyVector(void *, void *);
extern int character_lights_get_directions_1(void *);
extern int character_lights_get_directions_2(void *);
extern int character_lights_get_colors_2(void *);
extern int character_lights_get_colors_1(void *);
extern int character_lights_get_local_count(void);
extern int character_lights_has_second_group(void);
extern void character_lights_get_local(void *,void *,void *,void *,int);
extern int character_lights_get_local_type(int);
extern int character_lights_get_specular_matrix(void *);
extern float character_lights_get_specular_level(void);
extern int character_lights_get_specular_color(void *);
extern void character_lights_get_ambient(void *);
extern void light_get_local_fog(void *, int *);
extern int light_fog_affects_character(void);
extern int current_character_get_kind(void);
extern int *character_model_get_transparent_parts(void);
extern int model_is_part_visible(int, unsigned char);
extern void model_transparent_init_plain_packet(Packet *packet);
extern void model_transparent_init_highlight_packet(Qword *out);
extern void model_transparent_init_layered_packet(Pkt1d3 *s0);
extern void model_transparent_add_part_vertices(Model *p, void *out);
extern void model_transparent_add_part_lights(Model *p, void *out);
extern void model_transparent_add_final_program(Model *a0, int a1);
extern void model_transparent_draw_part_list(int a0, int a1, Fn1 fn1, Fn2 fn2);
extern void ordering_table_insert_packet(void *, int, void *, void *);
extern void texture_layer_get_texture(unsigned long long *);
extern void texture_layer_get_draw_blend(unsigned long long *);
extern int texture_layer_get_draw_mode(void);
extern void texture_layer_get_color(Q1d3 *);
extern void texture_layer_get_scaled_transform(void *);
extern void texture_layer_get_fade_params(void *);
extern void (*model_transparent_emitter_table[])(void *, Arg *);
extern Fn model_transparent_emitter_table_alt[];
extern const char model_transparent_final_program[];
extern int model_transparent_final_program_size;
extern const char model_transparent_flagged_final_program[];
extern int model_transparent_flagged_final_program_size;
extern char model_transparent_group_1_light_program[];
extern int model_transparent_group_1_light_program_size;
extern char model_transparent_group_2_light_program[];
extern int model_transparent_group_2_light_program_size;
extern char model_transparent_projection_program[];
extern int model_transparent_projection_program_size;
extern char model_transparent_point_light_program[];
extern int model_transparent_point_light_program_size;
extern char model_transparent_program[];
extern char model_transparent_highlight_program[];
extern int model_transparent_highlight_program_size;
extern char model_transparent_spot_light_program[];
extern int model_transparent_spot_light_program_size;
extern char model_transparent_layer_projection_program[];
extern int model_transparent_layer_projection_program_size;
extern char model_transparent_layer_program[];
extern int model_transparent_layer_program_size;
extern char model_transparent_normal_morph_program[];
extern char model_transparent_fade_layer_program[];
extern int model_transparent_fade_layer_program_size;
extern char model_transparent_local_fog_program[];
extern int model_transparent_local_fog_program_size;
extern char model_transparent_fogged_projection_program[];
extern int model_transparent_fogged_projection_program_size;
extern Vec model_draw_clip_min;
extern Vec model_draw_clip_max;
extern Vec model_draw_neutral_color;
extern Matrix model_draw_camera_matrices;
extern Matrix model_draw_inverse_view_matrix;
extern int model_transparent_vertex_buffer_alt;
extern unsigned model_transparent_part_scratchpad_address;
extern Vec_1d44f0 *model_morphed_vertices;
extern int model_normal_morph_base_normals;
extern int model_draw_fog_color;
extern int model_transparent_constants_index;
extern char model_transparent_program_call_packet[];
extern Bank model_transparent_constant_buffers[];
extern unsigned model_transparent_unpack_address;
extern int model_transparent_emit_buffer_offset;
extern int model_transparent_emit_buffer_offset;
extern int model_transparent_fetch_buffer_offset;
extern int model_transparent_depth_rejected_count;
extern Packet_1d4d40 *model_transparent_strip_packets;
extern Strip *model_transparent_vertex_buffer;
extern Vec_1d44f0 *model_morphed_normals;
extern Bank *model_transparent_current_constants;
extern unsigned model_transparent_program_address;

/* Initialize the control words, leaving payload slots for the caller. */
void model_transparent_init_plain_packet(Packet *packet)
{
    packet->first = 0x2000000c;
    packet->second = 0;
    packet->third = 0x5000000c;
    packet->block = 0xb03dc00000008001ULL;
    packet->registers = 0x00000412412412eeULL;
    packet->flags = 6;
    packet->mode = 8;
}

void model_transparent_init_highlight_packet(Qword *out)
{
    extern PacketState *model_draw_work;
    out[0].halves[0] = 0x2000001aULL;
    out[0].word[2] = 0;
    out[0].word[3] = 0x5000001a;
    out[1].halves[0] = 0xb03dc00000008001ULL;
    out[1].halves[1] = 0x00000412412412eeULL;
    out[2].halves[1] = 6;
    out[3].halves[1] = 8;
    out[13].halves[0] = 0xd039c00000008001ULL;
    out[13].halves[1] = 0x000ee4242421eeeeULL;
    out[14].halves[0] = model_draw_work->highlight_texture_register;
    out[14].halves[1] = 6;
    out[15].halves[0] = 5;
    out[15].halves[1] = 8;
    out[16].halves[0] = 0x48;
    out[16].halves[1] = 0x42;
    out[17].halves[0] = 0;
    out[17].halves[1] = 0x3d;
    out[23].scalar[2] = 1.0f;
    out[21].scalar[2] = 1.0f;
    out[19].scalar[2] = 1.0f;
    out[25].halves[0] = 0x44;
    out[25].halves[1] = 0x42;
    out[26].halves[1] = 0x3d;
}

void model_transparent_init_layered_packet(Pkt1d3 *s0) {
    Q1d3 tmp;
    s0->d[0] = 0x2000001aULL;
    ((unsigned int *)s0)[2] = 0;
    ((unsigned int *)s0)[3] = 0x5000001aU;
    s0->d[2] = 0xb03dc00000008001ULL;
    s0->d[3] = 0x00000412412412eeULL;
    s0->d[5] = 6;
    s0->d[7] = 8;
    s0->d[0x1a] = 0xd03dc00000008001ULL;
    s0->d[0x1b] = 0x000e412412412eeeULL;
    texture_layer_get_texture(&s0->d[0x1c]);
    texture_layer_get_draw_blend(&s0->d[0x20]);
    s0->d[0x1f] = 8;
    s0->d[0x1e] = 0;
    texture_layer_get_color(&tmp);
    *(Q1d3 *)&s0->d[0x30] = tmp;
    *(Q1d3 *)&s0->d[0x2a] = tmp;
    *(Q1d3 *)&s0->d[0x24] = tmp;
    s0->d[0x34] = 0x44;
    s0->d[0x35] = 0x42;
}

void model_transparent_init_reversed_packet(unsigned char *p) {
    extern PacketState *model_draw_work;
    *(unsigned long long *)(p + 0x00) = 0x2000001aULL;
    *(unsigned int *)(p + 0x08) = 0;
    *(unsigned int *)(p + 0x0c) = 0x5000001a;
    *(unsigned long long *)(p + 0x10) = 0xd039c00000008001ULL;
    *(unsigned long long *)(p + 0x18) = 0x000ee4242421eeeeULL;
    *(unsigned long long *)(p + 0x20) = model_draw_work->highlight_texture_register;
    *(unsigned long long *)(p + 0x28) = 6;
    *(unsigned long long *)(p + 0x30) = 5;
    *(unsigned long long *)(p + 0x38) = 8;
    *(unsigned long long *)(p + 0x40) = 0x48;
    *(unsigned long long *)(p + 0x48) = 0x42;
    *(unsigned long long *)(p + 0x50) = 0;
    *(unsigned long long *)(p + 0x58) = 0x3d;
    *(float *)(p + 0xb8) = 1.0f;
    *(float *)(p + 0x98) = 1.0f;
    *(float *)(p + 0x78) = 1.0f;
    *(unsigned long long *)(p + 0xd0) = 0x44;
    *(unsigned long long *)(p + 0xd8) = 0x42;
    *(unsigned long long *)(p + 0xe8) = 0x3d;
    *(unsigned long long *)(p + 0xf0) = 0xb03dc00000008001ULL;
    *(unsigned long long *)(p + 0xf8) = 0x00000412412412eeULL;
    *(unsigned long long *)(p + 0x108) = 6;
    *(unsigned long long *)(p + 0x118) = 8;
}

void model_transparent_init_packet_set(int arg0)
{
    int iVar1;

    model_transparent_init_plain_packet((Packet *)arg0);
    iVar1 = (int)arg0;
    model_transparent_init_plain_packet((Packet *)((int)(iVar1 + 0xd0)));
    model_transparent_init_highlight_packet((Qword *)((int)(iVar1 + 0x1a0)));
    model_transparent_init_highlight_packet((Qword *)((int)(iVar1 + 0x350)));
    model_transparent_init_reversed_packet((unsigned char *)((int)(iVar1 + 0x500)));
    model_transparent_init_reversed_packet((unsigned char *)((int)(iVar1 + 0x6b0)));
    model_transparent_init_layered_packet((Pkt1d3 *)((int)(iVar1 + 0x860)));
    model_transparent_init_layered_packet((Pkt1d3 *)((int)(iVar1 + 0xa10)));
}

void model_transparent_load_program(void) {
    Pkt1d4 pkt;
    Pkt1d4 *s0 = &pkt;
    sceVif0PkInit(s0, ((unsigned int)model_transparent_program_call_packet & 0x0fffffffu) | 0x20000000u);
    if (((int)model_morphed_normals) == 0) {
        sceVif0PkCall(s0, model_transparent_program, 0);
    } else {
        sceVif0PkCall(s0, model_transparent_normal_morph_program, 0);
    }
    sceVif0PkEnd(s0, 0);
    sceVif0PkTerminate(s0);
    while (*(volatile unsigned int *)0x10008000 & 0x100) {}
    *(volatile unsigned int *)0x10008020 = 0;
    *(volatile unsigned int *)0x10008030 = (unsigned int)model_transparent_program_call_packet;
    *(volatile unsigned int *)0x10008000 = 0x145;
    while (*(volatile unsigned int *)0x10008000 & 0x100) {}
}

void model_transparent_update_constants(void)
{
    extern char *model_draw_work;
    Vec point, scratch[3];
    int param, n, i, m, j;
    Vec *p;
    model_transparent_current_constants = &model_transparent_constant_buffers[model_transparent_constants_index ^= 1];
    n = character_lights_has_second_group();
    for (i = 0; i < n; ++i) {
        p = UNCACHED(&model_transparent_current_constants->second_group_lights[i]);
        character_lights_get_directions_2(p);
        character_lights_get_colors_2(p + 4);
    }
    m = character_lights_get_local_count();
    for (j = 0; j < m; ++j) {
        p = UNCACHED(&model_transparent_current_constants->local_lights[j]);
        character_lights_get_local(p, p + 1, p + 2, p + 3, j);
    }
    p = UNCACHED(&model_transparent_current_constants->first_group_lights);
    character_lights_get_directions_1(p);
    character_lights_get_colors_1(p + 4);
    p = UNCACHED(model_transparent_current_constants->clip);
    character_lights_get_ambient(p);
    p[0][3] = 128.0f;
    character_lights_get_specular_matrix(UNCACHED(&model_transparent_current_constants->specular_matrix));
    p = UNCACHED(model_transparent_current_constants->layer_fade_parameters);
    texture_layer_get_scaled_transform(p + 1);
    texture_layer_get_fade_params(p);
    *(Matrix *)(p + 2) = model_draw_inverse_view_matrix;
    p = UNCACHED(model_transparent_current_constants->env);
    sceVu0CopyVector(p + 0, model_draw_work + 0x6040);
    sceVu0CopyVector(p + 1, model_draw_work + 0x6050);
    sceVu0CopyVector(p + 2, model_draw_work + 0x6060);
    sceVu0CopyVector(p + 3, model_draw_work + 0x6070);
    sceVu0CopyVector(p + 4, model_draw_clip_min);
    sceVu0CopyVector(p + 5, model_draw_clip_max);
    sceVu0CopyVector(p + 6, model_draw_neutral_color);
    if (light_fog_affects_character()) {
        p = UNCACHED(model_transparent_current_constants->local_fog_position);
        light_get_local_fog(scratch, &param);
        sceVu0CopyVector(p + 1, scratch[1]);
        sceVu0CopyVector(point, scratch[2]);
        point[3] = 1.0f;
        sceVu0ApplyMatrix(p, &model_draw_camera_matrices, point);
    }
}

void model_transparent_add_part_vertices(Model *p, void *out)
{
    extern Matrix *model_draw_work;
    sceVif0PkRef(out, (char *)p + p->offset, p->size, 0, 0, 0);
    if (current_character_get_cluster_animation()) {
        int n; Transfer *t; Vec_1d44f0 *v; int i;
        n = p->transfers;
        t = (Transfer *)((char *)p + p->transferOffset);
        v = model_morphed_vertices;
        for (i = 0; i < n; ++i)
            sceVif0PkRef(out, v + t[i].index, t[i].count, 0x01000104, t[i].dest | (t[i].count << 16) | 0x6c000000, 0);
        if (model_normal_morph_base_normals) {
            int n; Transfer *t; Vec_1d44f0 *v; int i;
            n = p->transfers;
            t = (Transfer *)((char *)p + p->transferOffset);
            v = model_morphed_normals;
            for (i = 0; i < n; ++i)
                sceVif0PkRef(out, v + t[i].index, t[i].count, 0x01000104, (t[i].dest + 1) | (t[i].count << 16) | 0x6c000000, 0);
        }
    }
    {
        Matrix *m;
        unsigned short *idx; unsigned dest; int i;
        m = model_draw_work;
        idx = (unsigned short *)((char *)p + p->firstOffset);
        dest = p->firstDest;
        for (i = 0; i < p->firstCount; ++i)
            sceVif0PkRef(out, m + idx[i], 4, 0x01000101, (dest + i * 4) | 0x6c040000, 0);
    }
    {
        unsigned short *idx; unsigned dest; int i;
        idx = (unsigned short *)((char *)p + p->secondOffset);
        dest = p->secondDest;
        for (i = 0; i < p->secondCount; ++i)
            sceVif0PkRef(out, model_draw_work + idx[i] + 128, 4, 0x01000101, (dest + i * 4) | 0x6c040000, 0);
    }
}

void model_transparent_add_part_lights(Model *p, void *out)
{
    int count, localCount, i;
    float scale, *v;
    count = character_lights_has_second_group();
    localCount = character_lights_get_local_count();
    if (count > 0) {
        model_transparent_program_address ^= 0x80;
        sceVif0PkRefMpg(out, model_transparent_program_address, model_transparent_group_2_light_program, model_transparent_group_2_light_program_size, 0);
    }
    for (i = 0; i < count; ++i) {
        sceVif0PkRef(out, ((char *)model_transparent_current_constants) + i * 128, 8, 0x01000101, model_transparent_unpack_address | 0x6c080000, 0);
        sceVif0PkCnt(out, 0);
        sceVif0PkAddCode(out, model_transparent_unpack_address | 0x04000000);
        sceVif0PkAddCode(out, model_transparent_program_address | 0x14000000);
        model_transparent_unpack_address ^= 8;
    }
    for (i = 0; i < localCount; ++i) {
        model_transparent_program_address ^= 0x80;
        switch (character_lights_get_local_type(i)) {
        case 10: case 11:
            sceVif0PkRefMpg(out, model_transparent_program_address, model_transparent_point_light_program, model_transparent_point_light_program_size, 0);
            break;
        case 13: case 14: case 16:
            sceVif0PkRefMpg(out, model_transparent_program_address, model_transparent_spot_light_program, model_transparent_spot_light_program_size, 0);
            break;
        }
        sceVif0PkRef(out, ((char *)model_transparent_current_constants) + i * 64 + 0x200, 4, 0x01000101, model_transparent_unpack_address | 0x6c040000, 0);
        sceVif0PkCnt(out, 0);
        sceVif0PkAddCode(out, model_transparent_unpack_address | 0x04000000);
        sceVif0PkAddCode(out, model_transparent_program_address | 0x14000000);
        model_transparent_unpack_address ^= 8;
    }
    model_transparent_program_address ^= 0x80;
    sceVif0PkRefMpg(out, model_transparent_program_address, model_transparent_group_1_light_program, model_transparent_group_1_light_program_size, 0);
    sceVif0PkRef(out, ((char *)model_transparent_current_constants) + 0x400, 8, 0x01000101, model_transparent_unpack_address | 0x6c080000, 0);
    sceVif0PkCnt(out, 0);
    sceVif0PkAddCode(out, model_transparent_unpack_address | 0x04000000);
    sceVif0PkAddCode(out, model_transparent_program_address | 0x14000000);
    model_transparent_unpack_address ^= 8;
    scale = character_lights_get_specular_level();
    sceVif0PkRef(out, ((char *)model_transparent_current_constants) + 0x480, 1, 0x01000101, model_transparent_unpack_address | 0x6c010000, 0);
    sceVif0PkCnt(out, 0);
    sceVif0PkAddCode(out, 0x01000101);
    sceVif0PkAddCode(out, (model_transparent_unpack_address + 1) | 0x6c030000);
    v = sceVif0PkReserve(out, 12);
    sceVu0CopyVector(v, p->color);
    v[3] = 1.0f;
    sceVu0CopyVector(v + 4, p->specular);
    v[7] = 1.0f;
    v[10] = p->intensity * scale;
    v[11] = p->gloss * scale;
    sceVif0PkAddCode(out, model_transparent_unpack_address | 0x04000000);
    sceVif0PkAddCode(out, (model_transparent_program_address + 2) | 0x14000000);
    model_transparent_unpack_address ^= 8;
}

void model_transparent_add_final_program(Model *a0, int a1) {
    model_transparent_swap_program_slot(a0, a1);
    if (a0->f44 == 0) {
        sceVif0PkRefMpg((void *)a1, (unsigned short)model_transparent_program_address, model_transparent_final_program, model_transparent_final_program_size, 0);
    } else {
        sceVif0PkRefMpg((void *)a1, (unsigned short)model_transparent_program_address, model_transparent_flagged_final_program, model_transparent_flagged_final_program_size, 0);
    }
    sceVif0PkCnt((void *)a1, 0);
    sceVif0PkAddCode((void *)a1, model_transparent_program_address | 0x14000000);
}

void model_transparent_swap_program_slot(void *unused1, int unused2) {
     model_transparent_program_address ^= 0x80; }

void model_transparent_send_packet(void)
{
    int result0;

    result0 = character_packet_get_vif0_packet();
    vif0_dma_send((void *)result0, 1);
}

void model_transparent_fetch_vertices(void)
{
    int uVar1;

    uVar1 = sceDmaGetChan(9);
    vif0_wait_idle();
    *(unsigned *)((int)uVar1 + 0x80) = model_transparent_fetch_buffer_offset;
    dma_send_normal((void *)uVar1,(void *)0x11004000,0xf0);
    model_transparent_fetch_buffer_offset = model_transparent_fetch_buffer_offset ^ 0x1000;
}

void model_transparent_init_packets(void)
{
    int value0;

    value0 = ((int)model_transparent_strip_packets);
    model_transparent_init_packet_set(value0);
}

static inline void copy_vertex(Packet_1d4d40 *packet, const Quad *vertex, int offset)
{
    packet->words[4 + offset] = vertex[3];
    packet->words[5 + offset] = vertex[2];
    packet->words[6 + offset] = vertex[0];
}
void model_transparent_emit_strips(void *ctx, Mesh *mesh)
{
    extern u64 *model_draw_work;
    extern Channel *sceDmaGetChan(int);
    Channel *channel = sceDmaGetChan(8);
    Packet_1d4d40 *buffers = model_transparent_strip_packets, *output;
    int toggle = 0;
    u64 *texture = (u64 *)((char *)mesh + mesh->texture);
    int *indices = (int *)((Quad *)model_transparent_vertex_buffer + model_transparent_vertex_buffer->first);
    int count = (int *)((Quad *)model_transparent_vertex_buffer + model_transparent_vertex_buffer->last) - indices;
    const Quad *a = 0;
    const Quad *b = 0;
    const Quad *c;
    int i;
    Quad minimum;

    buffers[0].words[2].d[0] = buffers[1].words[2].d[0] =
        model_draw_work[0xc14 + *(unsigned short *)((char *)mesh + mesh->material)];
    buffers[0].words[3].d[0] = buffers[1].words[3].d[0] = *texture;
    for (i = 0; i < count; ++i) {
        void *packet;
        int depth;
        c = (const Quad *)model_transparent_vertex_buffer + (indices[i] & 1023);
        if (!(indices[i] & 0x8000)) {
            packet = character_ot_alloc_packet(13);
            if (!packet)
                break;
            toggle ^= 1;
            output = buffers + toggle;
            copy_vertex(output, a, 0);
            copy_vertex(output, b, 3);
            copy_vertex(output, c, 6);
            minimum.q = sh3_minword(sh3_minword(output->words[6].q, output->words[9].q),
                                     output->words[12].q);
            depth = minimum.w[2] >> 8;
            if (depth < 0 || 4095 < depth) {
                ++model_transparent_depth_rejected_count;
            } else {
                while (dma_sync_channel(channel, 0, 0)) {}
                ordering_table_insert_packet(ctx, depth, packet, output);
                channel->current = output;
                dma_send_normal(channel, packet, 13);
            }
        }
        a = b;
        b = c;
    }
    while (dma_sync_channel(channel, 0, 0)) {}
}

static inline void copy_vertex_1d4fd0(Packet2 *packet, const Q *vertex, int offset, int tail)
{
    packet->words[4 + offset] = vertex[3];
    packet->words[5 + offset] = vertex[2];
    packet->words[6 + offset] = vertex[0];
    packet->words[19 + tail].d[0] = vertex[1].d[0];
    packet->words[20 + tail] = vertex[0];
}
void model_transparent_emit_highlight_strips(void *ctx, Mesh2 *mesh)
{
    extern u64 *model_draw_work;
    extern Channel2 *sceDmaGetChan(int);
    Channel2 *channel = sceDmaGetChan(8);
    int material_offset = mesh->material;
    Packet2 *buffers = (Packet2 *)(((char *)model_transparent_strip_packets) + 0x1a0), *output;
    int texture_offset = mesh->texture;
    int toggle = 0;
    unsigned int material_address = (unsigned int)*(unsigned short *)((char *)mesh + material_offset) * 8;
    unsigned int table_address = (unsigned int)model_draw_work;
    unsigned int address = material_address + table_address;
    u64 *material = (u64 *)address + 0xc14;
    u64 *texture = (u64 *)((char *)mesh + texture_offset);
    int *indices = (int *)((Q *)model_transparent_vertex_buffer + model_transparent_vertex_buffer->first);
    int count = (int *)((Q *)model_transparent_vertex_buffer + model_transparent_vertex_buffer->last) - indices;
    Q tint;
    const Q *a = 0;
    const Q *b = 0;
    const Q *c;
    int i;
    Q minimum;

    character_lights_get_specular_color(&tint);
    buffers[0].words[2].d[0] = buffers[1].words[2].d[0] = *material;
    buffers[0].words[3].d[0] = buffers[1].words[3].d[0] = *texture;
    buffers[0].words[18].w[0] = buffers[1].words[18].w[0] = (int)(mesh->scale[0] * tint.f[0]);
    buffers[0].words[18].w[1] = buffers[1].words[18].w[1] = (int)(mesh->scale[1] * tint.f[1]);
    buffers[0].words[18].w[2] = buffers[1].words[18].w[2] = (int)(mesh->scale[2] * tint.f[2]);
    buffers[0].words[18].w[3] = buffers[1].words[18].w[3] = 128;
    buffers[0].words[26].w[0] = buffers[1].words[26].w[0] = model_draw_fog_color;
    for (i = 0; i < count; ++i) {
        void *packet;
        int depth;
        c = (const Q *)model_transparent_vertex_buffer + (indices[i] & 1023);
        if (!(indices[i] & 0x8000)) {
            packet = character_ot_alloc_packet(27);
            if (!packet)
                break;
            toggle ^= 1;
            output = buffers + toggle;
            copy_vertex_1d4fd0(output, a, 0, 0);
            copy_vertex_1d4fd0(output, b, 3, 2);
            copy_vertex_1d4fd0(output, c, 6, 4);
            minimum.q = sh3_minword(sh3_minword(output->words[6].q, output->words[9].q),
                                     output->words[12].q);
            depth = minimum.w[2] >> 8;
            if (depth < 0 || 4095 < depth) {
                ++model_transparent_depth_rejected_count;
            } else {
                while (dma_sync_channel(channel, 0, 0)) {}
                ordering_table_insert_packet(ctx, depth, packet, output);
                channel->current = output;
                dma_send_normal(channel, packet, 27);
            }
        }
        a = b;
        b = c;
    }
    while (dma_sync_channel(channel, 0, 0)) {}
}

static inline void copy_vertex_1d5310(Packet2 *p, const Q *v, int k)
{
    p->words[4+k]=v[3];
    p->words[5+k]=v[2];
    p->words[6+k]=v[0];
    p->words[17+k]=v[1];
    p->words[19+k]=v[0];
    p->words[17+k].d[1]=v[3].d[1];
}
void model_transparent_emit_layer_strips(void *ctx,Mesh *mesh)
{
    extern u64 *model_draw_work;
    extern Channel2 *sceDmaGetChan(int);
    Channel2 *ch=sceDmaGetChan(8);
    Packet2 *buffers=(Packet2 *)(((char *)model_transparent_strip_packets)+0x860),*p;
    int toggle=0;
    u64 *tex=(u64 *)((char *)mesh+mesh->texture);
    int *idx=(int *)((Q *)model_transparent_vertex_buffer+model_transparent_vertex_buffer->first);
    int count=(int *)((Q *)model_transparent_vertex_buffer+model_transparent_vertex_buffer->last)-idx;
    Q *a=0,*b=0,*c;
    Q minimum;
    int i,depth;
    void *packet;
    buffers[0].words[2].d[0]=buffers[1].words[2].d[0]=model_draw_work[0xc14+*(unsigned short *)((char *)mesh+mesh->material)];
    buffers[0].words[3].d[0]=buffers[1].words[3].d[0]=*tex;
    for(i=0;i<count;i++){
        c=(Q *)model_transparent_vertex_buffer+(idx[i]&1023);
        if(!(idx[i]&0x8000)){
            packet=character_ot_alloc_packet(27);
            if(!packet) break;
            toggle^=1;
            p=buffers+toggle;
            copy_vertex_1d5310(p,a,0);
            copy_vertex_1d5310(p,b,3);
            copy_vertex_1d5310(p,c,6);
            minimum.q = sh3_minword(sh3_minword(p->words[6].q, p->words[9].q), p->words[12].q);
            depth = minimum.w[2] >> 8;
            if(depth<0 || 4095<depth) model_transparent_depth_rejected_count++;
            else {
                while(dma_sync_channel(ch,0,0)) {}
                ordering_table_insert_packet(ctx,depth,packet,p);
                ch->current=p;
                dma_send_normal(ch,packet,27);
            }
        }
        a=b;b=c;
    }
    while(dma_sync_channel(ch,0,0)) {}
}

static inline void copy_vertex_1d55f0(Packet2 *p, const Q *v, int k)
{
    p->words[4+k]=v[3];
    p->words[5+k]=v[2];
    p->words[6+k]=v[0];
    p->words[17+k]=v[1];
    p->words[19+k]=v[0];
    p->words[17+k].d[1]=v[3].d[1];
    p->words[18+k].w[3]=sh3_fpu_to_int(v[1].f[3]);
}
void model_transparent_emit_fade_layer_strips(void *ctx,Mesh *mesh)
{
    extern u64 *model_draw_work;
    extern Channel2 *sceDmaGetChan(int);
    Channel2 *ch=sceDmaGetChan(8);
    Packet2 *buffers=(Packet2 *)(((char *)model_transparent_strip_packets)+0x860),*p;
    int toggle=0;
    u64 *tex=(u64 *)((char *)mesh+mesh->texture);
    int *idx=(int *)((Q *)model_transparent_vertex_buffer+model_transparent_vertex_buffer->first);
    int count=(int *)((Q *)model_transparent_vertex_buffer+model_transparent_vertex_buffer->last)-idx;
    Q *a=0,*b=0,*c;
    Q minimum;
    int i,depth;
    void *packet;
    buffers[0].words[2].d[0]=buffers[1].words[2].d[0]=model_draw_work[0xc14+*(unsigned short *)((char *)mesh+mesh->material)];
    buffers[0].words[3].d[0]=buffers[1].words[3].d[0]=*tex;
    for(i=0;i<count;i++){
        c=(Q *)model_transparent_vertex_buffer+(idx[i]&1023);
        if(!(idx[i]&0x8000)){
            packet=character_ot_alloc_packet(27);
            if(!packet) break;
            toggle^=1;
            p=buffers+toggle;
            copy_vertex_1d55f0(p,a,0);
            copy_vertex_1d55f0(p,b,3);
            copy_vertex_1d55f0(p,c,6);
            minimum.q = sh3_minword(sh3_minword(p->words[6].q, p->words[9].q), p->words[12].q);
            depth = minimum.w[2] >> 8;
            if(depth<0 || 4095<depth) model_transparent_depth_rejected_count++;
            else {
                while(dma_sync_channel(ch,0,0)) {}
                ordering_table_insert_packet(ctx,depth,packet,p);
                ch->current=p;
                dma_send_normal(ch,packet,27);
            }
        }
        a=b;b=c;
    }
    while(dma_sync_channel(ch,0,0)) {}
}

static inline void copy_vertex_1d5910(Packet2 *packet, const Q *vertex, int pair, int offset)
{
    packet->words[7 + pair].d[0] = vertex[1].d[0];
    packet->words[8 + pair] = vertex[0];
    packet->words[18 + offset] = vertex[3];
    packet->words[19 + offset] = vertex[2];
    packet->words[20 + offset] = vertex[0];
}
void model_transparent_emit_reversed_strips(void *context, Mesh2 *mesh)
{
    extern u64 *model_draw_work;
    extern Channel2 *sceDmaGetChan(int);
    Channel2 *channel = sceDmaGetChan(8);
    Packet2 *buffers = (Packet2 *)(((char *)model_transparent_strip_packets) + 0x500), *packet;
    int toggle = 0;
    unsigned int material_offset = (unsigned int)*(unsigned short *)((char *)mesh + mesh->material) * 8;
    unsigned int table_address = (unsigned int)model_draw_work;
    unsigned int address = material_offset + table_address;
    u64 *material = (u64 *)address + 0xc14;
    u64 *texture = (u64 *)((char *)mesh + mesh->texture);
    int *indices = (int *)((Q *)model_transparent_vertex_buffer + model_transparent_vertex_buffer->first);
    int count = (int *)((Q *)model_transparent_vertex_buffer + model_transparent_vertex_buffer->last) - indices;
    Q *a = 0, *b = 0, *c;
    Q gain, minimum;
    int i;
    int depth;
    void *output;

    character_lights_get_specular_color(gain.f);
    buffers[0].words[6].w[0] = buffers[1].words[6].w[0] = sh3_fpu_to_int(mesh->scale[0] * gain.f[0]);
    buffers[0].words[6].w[1] = buffers[1].words[6].w[1] = sh3_fpu_to_int(mesh->scale[1] * gain.f[1]);
    buffers[0].words[6].w[2] = buffers[1].words[6].w[2] = sh3_fpu_to_int(mesh->scale[2] * gain.f[2]);
    buffers[0].words[6].w[3] = buffers[1].words[6].w[3] = 128;
    buffers[0].words[14].w[0] = buffers[1].words[14].w[0] = model_draw_fog_color;
    buffers[0].words[16].d[0] = buffers[1].words[16].d[0] = *material;
    buffers[0].words[17].d[0] = buffers[1].words[17].d[0] = *texture;

    for (i = 0; i < count; i++) {
        c = (Q *)model_transparent_vertex_buffer + (indices[i] & 1023);
        if (!(indices[i] & 0x8000)) {
            output = character_ot_alloc_packet(27);
            if (!output)
                break;
            toggle ^= 1;
            packet = buffers + toggle;
            copy_vertex_1d5910(packet, a, 0, 0);
            copy_vertex_1d5910(packet, b, 2, 3);
            copy_vertex_1d5910(packet, c, 4, 6);
            minimum.q = sh3_minword(sh3_minword(packet->words[20].q, packet->words[23].q), packet->words[26].q);
            depth = minimum.w[2] >> 8;
            if (depth < 0 || 4095 < depth)
                ++model_transparent_depth_rejected_count;
            else {
                while (dma_sync_channel(channel, 0, 0)) {}
                ordering_table_insert_packet(context, depth, output, packet);
                channel->current = packet;
                dma_send_normal(channel, output, 27);
            }
        }
        a = b;
        b = c;
    }
    while (dma_sync_channel(channel, 0, 0)) {}
}

void model_transparent_build_layered_part(Model *p)
{
    unsigned stream[9];
    unsigned address = (unsigned)character_packet_next_vif0_packet();
    void *out = stream;
    union { float f; unsigned bits; } red, green, blue;
    sceVif0PkInit(out, (address & 0x0fffffff) | 0x20000000);
    model_transparent_unpack_address = 0xf0;
    model_transparent_program_address = 0x100;
    model_transparent_part_scratchpad_address = p->base * 16 + 0x70000000;
    model_transparent_add_part_vertices(p, out);
    sceVif0PkCnt(out, 0);
    sceVif0PkAddCode(out, p->base | 0x04000000);
    sceVif0PkAddCode(out, model_transparent_unpack_address | 0x6c010000);
    if (p->mode == 1) {
        red.f = p->color[0];
        sceVif0PkAddData(out, red.bits);
        green.f = p->color[1];
        sceVif0PkAddData(out, green.bits);
        blue.f = p->color[2];
        sceVif0PkAddData(out, blue.bits);
    } else {
        sceVif0PkAddData(out, 0);
        sceVif0PkAddData(out, 0);
        sceVif0PkAddData(out, 0);
    }
    sceVif0PkAddData(out, 0);
    sceVif0PkAddCode(out, 0x14000008);
    model_transparent_unpack_address ^= 8;
    switch (p->mode) {
    case 1: break;
    case 2: case 3: case 4:
        model_transparent_add_part_lights(p, out);
        break;
    }
    model_transparent_program_address ^= 0x80;
    switch (texture_layer_get_draw_mode()) {
    case 0: case 2:
        sceVif0PkRefMpg(out, model_transparent_program_address, model_transparent_layer_program, model_transparent_layer_program_size, 0);
        break;
    case 1:
        sceVif0PkRefMpg(out, model_transparent_program_address, model_transparent_fade_layer_program, model_transparent_fade_layer_program_size, 0);
        break;
    }
    sceVif0PkRef(out, ((char *)model_transparent_current_constants) + 0x580, 6, 0x01000101, model_transparent_unpack_address | 0x6c060000, 0);
    sceVif0PkCnt(out, 0);
    sceVif0PkAddCode(out, model_transparent_unpack_address | 0x04000000);
    sceVif0PkAddCode(out, model_transparent_program_address | 0x14000000);
    model_transparent_unpack_address ^= 8;
    model_transparent_program_address ^= 0x80;
    sceVif0PkRefMpg(out, model_transparent_program_address, model_transparent_layer_projection_program, model_transparent_layer_projection_program_size, 0);
    sceVif0PkRef(out, ((char *)model_transparent_current_constants) + 0x500, 7, 0x01000101, model_transparent_unpack_address | 0x6c070000, 0);
    sceVif0PkCnt(out, 0);
    sceVif0PkAddCode(out, model_transparent_unpack_address | 0x04000000);
    sceVif0PkAddCode(out, model_transparent_program_address | 0x14000000);
    sceVif0PkAddCode(out, 0x10000000);
    model_transparent_unpack_address ^= 8;
    model_transparent_add_final_program(p, (int)out);
    sceVif0PkCnt(out, 0);
    sceVif0PkAddCode(out, 0x10000000);
    sceVif0PkEnd(out, 0);
    sceVif0PkTerminate(out);
}

void model_draw_layered_part(void *a0, Arg *a1, int a2) {
    extern void *sceDmaGetChan(int);
    int idx = 0;
    if (model_is_part_visible(a2, a1->f42) == 0) {
        return;
    }
    model_transparent_vertex_buffer = (Strip *)(model_transparent_emit_buffer_offset + 0x70000000);
    switch (texture_layer_get_draw_mode()) {
    case 0:
    case 2:
        idx = 8;
        break;
    case 1:
        idx = 9;
        break;
    }
    if (model_transparent_emitter_table[idx] != 0) {
        void *p = sceDmaGetChan(9);
        while (dma_sync_channel(p, 0, 0) != 0) {}
        model_transparent_emitter_table[idx](a0, a1);
    }
    model_transparent_emit_buffer_offset ^= 0x1000;
}

void model_transparent_build_part(Model *p)
{
    unsigned stream[9];
    unsigned address = (unsigned)character_packet_next_vif0_packet();
    void *out = stream;
    union { float f; unsigned bits; } red, green, blue;
    sceVif0PkInit(out, (address & 0x0fffffff) | 0x20000000);
    model_transparent_unpack_address = 0xf0;
    model_transparent_program_address = 0x100;
    model_transparent_part_scratchpad_address = p->base * 16 + 0x70000000;
    model_transparent_add_part_vertices(p, out);
    sceVif0PkCnt(out, 0);
    sceVif0PkAddCode(out, p->base | 0x04000000);
    sceVif0PkAddCode(out, model_transparent_unpack_address | 0x6c010000);
    if (p->mode == 1) {
        red.f = p->color[0];
        sceVif0PkAddData(out, red.bits);
        green.f = p->color[1];
        sceVif0PkAddData(out, green.bits);
        blue.f = p->color[2];
        sceVif0PkAddData(out, blue.bits);
    } else {
        sceVif0PkAddData(out, 0);
        sceVif0PkAddData(out, 0);
        sceVif0PkAddData(out, 0);
    }
    sceVif0PkAddData(out, 0);
    sceVif0PkAddCode(out, 0x14000008);
    model_transparent_unpack_address ^= 8;
    switch (p->mode) {
    case 1: break;
    case 2: case 3: case 4:
        model_transparent_add_part_lights(p, out);
        break;
    }
    if (p->mode == 4) {
        float *v;
        model_transparent_program_address ^= 0x80;
        sceVif0PkRefMpg(out, model_transparent_program_address, model_transparent_highlight_program, model_transparent_highlight_program_size, 0);
        sceVif0PkRef(out, ((char *)model_transparent_current_constants) + 0x4c0, 4, 0x01000101, model_transparent_unpack_address | 0x6c040000, 0);
        sceVif0PkCnt(out, 0);
        sceVif0PkAddCode(out, 0x01000101);
        sceVif0PkAddCode(out, (model_transparent_unpack_address + 4) | 0x6c010000);
        v = sceVif0PkReserve(out, 4);
        v[3] = p->factor;
        sceVif0PkAddCode(out, model_transparent_unpack_address | 0x04000000);
        sceVif0PkAddCode(out, model_transparent_program_address | 0x14000000);
        model_transparent_unpack_address ^= 8;
    }
    if (!light_fog_affects_character()) {
        model_transparent_program_address ^= 0x80;
        sceVif0PkRefMpg(out, model_transparent_program_address, model_transparent_projection_program, model_transparent_projection_program_size, 0);
    } else {
        model_transparent_program_address ^= 0x80;
        sceVif0PkRefMpg(out, model_transparent_program_address, model_transparent_local_fog_program, model_transparent_local_fog_program_size, 0);
        sceVif0PkRef(out, ((char *)model_transparent_current_constants) + 0x600, 2, 0x01000101, model_transparent_unpack_address | 0x6c020000, 0);
        sceVif0PkCnt(out, 0);
        sceVif0PkAddCode(out, model_transparent_unpack_address | 0x04000000);
        sceVif0PkAddCode(out, model_transparent_program_address | 0x14000000);
        model_transparent_unpack_address ^= 8;
        model_transparent_program_address ^= 0x80;
        sceVif0PkRefMpg(out, model_transparent_program_address, model_transparent_fogged_projection_program, model_transparent_fogged_projection_program_size, 0);
        sceVif0PkAddCode(out, 0x10000000);
    }
    sceVif0PkRef(out, ((char *)model_transparent_current_constants) + 0x500, 7, 0x01000101, model_transparent_unpack_address | 0x6c070000, 0);
    sceVif0PkCnt(out, 0);
    sceVif0PkAddCode(out, model_transparent_unpack_address | 0x04000000);
    sceVif0PkAddCode(out, model_transparent_program_address | 0x14000000);
    sceVif0PkAddCode(out, 0x10000000);
    model_transparent_unpack_address ^= 8;
    model_transparent_add_final_program(p, (int)out);
    sceVif0PkCnt(out, 0);
    sceVif0PkAddCode(out, 0x10000000);
    sceVif0PkEnd(out, 0);
    sceVif0PkTerminate(out);
}

void model_draw_part(char *arg0, Obj_1d65d0 *arg1, char *arg2) {
    int idx = 0;
    if (model_is_part_visible((int)arg2, arg1->f42) != 0) {
        model_transparent_vertex_buffer_alt = model_transparent_emit_buffer_offset + 0x70000000;
        if (arg1->f45 != 0) {
            idx |= 1;
        }
        if (arg1->f40 == 4) {
            idx |= 2;
            if (arg1->f41 != 0) {
                idx |= 4;
            }
        }
        if (model_transparent_emitter_table_alt[idx] != 0) {
            int sem = sceDmaGetChan(9);
            while (dma_sync_channel((void *)sem, 0, 0) != 0) {
            }
            model_transparent_emitter_table_alt[idx]((int)arg0, arg1);
        }
        model_transparent_emit_buffer_offset ^= 0x1000;
    }
}

void model_transparent_draw_part_list(int a0, int a1, Fn1 fn1, Fn2 fn2) {
    int *p;
    int *next;
    int i;
    int n;

    p = character_model_get_transparent_parts();
    n = character_model_count_transparent_parts();
    if (n != 0) {
        model_transparent_load_program();
        model_transparent_update_constants();
        fn1(p);
        model_transparent_send_packet();
        model_transparent_init_packets();
        for (i = 1; i < n; i++) {
            next = (int *)((char *)p + *p);
            fn1(next);
            model_transparent_fetch_vertices();
            model_transparent_send_packet();
            fn2(a0, p, a1);
            p = next;
        }
        model_transparent_fetch_vertices();
        fn2(a0, p, a1);
    }
}

void model_draw_transparent_parts(char *arg0, char *arg1)
{
    char *uVar1;

    uVar1 = character_ot_get_table();
    current_character_get_kind();
    current_character_get_id();
    texture_layer_is_enabled();
    model_transparent_depth_rejected_count = 0;
    model_transparent_fetch_buffer_offset = 0;
    model_transparent_emit_buffer_offset = 0;
    model_transparent_draw_part_list((int)uVar1, (int)arg1, (void (*)(int *))texture_layer_get_transparent_builder(), (void (*)(int, int *, int))texture_layer_get_transparent_emitter());
}
