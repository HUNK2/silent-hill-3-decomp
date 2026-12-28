/* model/model_vu1_chain_renderer: 0x001d6870 to 0x001d8b00. The grouping is likely. */

#include "basic.h"
#include "game/model/model_vu1_chain_renderer.h"
#include "game/character/character_model_access.h"
#include "game/character/character_packet_buffers.h"
#include "game/character/current_character.h"
#include "game/model/character_texture_layer.h"
#include "game/stage/scene_environment.h"

typedef struct Matrix Matrix;
typedef struct Model Model;

#define UNCACHED(p) (((unsigned)(p) & 0x0fffffff) | 0x20000000)
/* Eight rotating render buffers. Layout, vector semantics and singleton light count inferred. */
typedef unsigned long long Word;
typedef union { __int128 quad; Word w[2]; float f[4]; } Quad;
typedef struct { float vec[4]; } Vec;
struct Matrix {
    Vec row[4];
};
#define DIRECT(addr) ((Quad *)(((unsigned)(addr) & 0x0fffffff) | 0x20000000))
typedef struct { float x, y, z, w; } Vec4;
/* VIF packet descriptors. Element names inferred from unpack transfers. */
typedef struct { unsigned short index, dest, count; } Transfer;
/* VIF transfer state and model attributes inferred. */
struct Model {
    char reserved00[0x8];
    unsigned int offset;
    unsigned int size;
    int base;
    int count;
    int transferOffset;
    unsigned int firstCount;
    unsigned int firstOffset;
    unsigned int secondCount;
    unsigned int secondOffset;
    unsigned int firstDest;
    unsigned int secondDest;
    int count_34;
    int indices;
    int pairs;
    unsigned char mode;
    char reserved41[0x7];
    float intensity;
    float gloss;
    float factor;
    float other[3];
    float color[4];
    float specular[4];
};
struct Vec1D {
    long long a;
    long long b;
};
struct Obj1D7 {
    char pad0[0x34];
    int f34;
    int f38;
    int f3c;
    char pad40[0x4];
    unsigned char f44;
};
struct Global1D7 {
    char pad0[0x60a0];
    long long texture_registers[64];
};
struct Out1D7 {
    char pad0[0x80];
    unsigned int f80;
};
struct Buf1D7 {
    char pad0[0x30];
    long long f30;
    char pad38[0x8];
    long long f40;
    char pad48[0x8];
    long long f50;
};
typedef struct Obj {
    char pad0[0x44];
    unsigned char f44;
    char pad1[0x3b];
    char f80[16];
} Obj;
/* DMA transfer fields and index table layout inferred. */

typedef struct { u64 first, second; } Pair;
typedef struct { u64 slots[16]; } Buffer;
typedef struct { int regs[32]; unsigned offset; } Channel;
typedef struct {
    int size;
    unsigned char pad4[0x3E];
    unsigned char f42;
} Item;
typedef struct {
    int cur;
    int start;
    unsigned char pad8[0x24];
} Pkt;

extern void dma_send_normal(void *, void *, int);
extern int debug_printf(const char *, ...);
extern void *sceDmaGetChan(int);
extern void sceVif1PkInit(Pkt *, void *);
extern void sceVif1PkTerminate(Pkt *);
extern int sceVif1PkCnt(int, int);
extern int sceVif1PkRef(int, int, int, int, int, int);
extern void sceVif1PkEnd(Pkt *, int);
extern void *sceVif1PkReserve(void *, int);
extern int sceVif1PkAddCode(int, int);
extern void sceVif1PkAddData(void *,unsigned);
extern void sceVu0ApplyMatrix(void *,void *,void *);
extern void sceVu0CopyVector(void *, const void *);
extern void sceVu0ITOF0Vector(void *,void *);
extern int dma_server_queue_packet(int, void *);
extern void transfer_channel_queue_packet(unsigned, int, int);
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
extern void *character_packet_get_packet(void);
extern void light_get_local_fog(void *,int *);
extern int light_fog_affects_character(void);
extern int current_character_get_kind(void);
extern Item *character_model_get_opaque_parts(void);
extern int model_is_part_visible(int, int);
extern void model_vu1_add_part_vertices(Model *p, void *out);
extern void model_vu1_add_part_lights(Model *p, void *out);
extern void model_vu1_add_strip_draws(struct Obj1D7 *object, void *stream);
extern void model_vu1_add_highlight_pass(Obj *a0, void *a1);
extern void model_vu1_add_fogged_strip_draws(Model *s, void *packet);
extern void model_vu1_draw_opaque_parts(int arg0, void (*arg1)(Item *, Pkt *));
extern void texture_layer_get_texture(void *);
extern void texture_layer_get_blend(void *);
extern int texture_layer_get_draw_mode(void);
extern void texture_layer_get_color(void *);
extern void texture_layer_get_texcoord_transform(void *);
extern void texture_layer_get_fade_params(void *);
extern int cutscene_effect_uses_alpha_mask(void);
extern char *model_vu1_strip_packets_alt;
extern const char model_vu1_program_size_text[];
extern char model_vu1_draw_state_packet[];
extern long long model_vu1_draw_state_alpha_correction;
extern long long model_vu1_spare_draw_state_alpha_correction;
extern char model_vu1_mary_draw_state_packet[];
extern unsigned char model_vu1_fog_color_packet[];
extern long long model_vu1_fog_color_register;
extern char model_vu1_program_packet[];
extern int model_vu1_program_instruction_count;
extern unsigned char model_draw_neutral_color[];
extern Matrix model_draw_camera_matrices;
extern Matrix model_draw_inverse_view_matrix;
extern Vec *model_morphed_vertices;
extern int model_normal_morph_base_normals;
extern unsigned model_draw_fog_color;
extern int model_vu1_program_upload_is_built;
extern int model_vu1_packet_templates_are_built;
extern unsigned int model_vu1_program_upload_packet[];
extern unsigned char model_vu1_strip_packet_templates[];
extern int model_vu1_constant_page_index;
extern int model_vu1_previous_part_address;
extern int model_vu1_previous_part_address;
extern int model_vu1_unpack_address;
extern struct Global1D7 *model_draw_work_alt;
extern unsigned int model_vu1_unpack_address_alt;
extern Quad *model_draw_work;

void model_vu1_upload_program(void) {
    if (model_vu1_program_upload_is_built == 0) {
        unsigned int packetAddress = (unsigned int)model_vu1_program_upload_packet;
        volatile unsigned int *p = (volatile unsigned int *)packetAddress;
        p[0] = 0x50000000;
        p[1] = (unsigned int)model_vu1_program_packet;
        p[2] = 0x11000000;
        p[3] = 0;
        debug_printf(model_vu1_program_size_text, model_vu1_program_instruction_count);
        p[4] = 0x70000000;
        p[5] = 0;
        *(volatile unsigned long long *)&p[6] = 0;
        model_vu1_program_upload_is_built = 1;
    }
    dma_server_queue_packet(1, model_vu1_program_upload_packet);
}

/* Fills three prebuilt graphics packets through the uncached mirror.
   Offsets within the packet buffer are provisional. */
void model_vu1_init_constant_packets(unsigned char *base)
{
    unsigned char *head;
    u64 *first;
    u64 *second;
    u64 *third;

    sceVu0CopyVector((unsigned char *)UNCACHED(base) + 0x80, model_draw_neutral_color);
    head = (unsigned char *)UNCACHED(base + 0x500);
    sceVu0CopyVector(head + 0x60, model_draw_neutral_color);
    ((u64 *)head)[14] = 0x8000;
    ((u64 *)head)[15] = 0;

    first = (u64 *)UNCACHED(base + 0x580);
    first[0] = 0x3000000000008004ULL;
    first[1] = 0x412;
    first[2] = 0x8000;
    first[3] = 0;
    first[4] = 0x503a400000008001ULL;
    first[5] = 0xeeeee;
    first[6] = 0;
    first[7] = 6;
    first[8] = 0x61;
    first[9] = 0x14;
    first[10] = 5;
    first[11] = 8;
    first[12] = 0x58;
    first[13] = 0x42;
    first[14] = 0;
    first[15] = 0x3d;

    second = (u64 *)UNCACHED(base + 0x640);
    second[0] = 0x3000000000008004ULL;
    second[1] = 0x412;
    second[4] = 0x501a400000008001ULL;
    second[2] = 0x8000;
    second[3] = 0;
    second[5] = 0xeeeee;
    second[6] = 0;
    second[7] = 6;
    second[8] = 0x61;
    second[9] = 0x14;
    second[10] = 5;
    second[11] = 8;
    second[12] = 0x44;
    second[13] = 0x42;
    second[14] = 0;
    second[15] = 0x3d;

    third = (u64 *)UNCACHED(base + 0x730);
    third[0] = 0x3000000000008004ULL;
    third[1] = 0x412;
    third[4] = 0x503e400000008001ULL;
    third[5] = 0xeeeee;
    third[2] = 0x8000;
    third[3] = 0;
    third[6] = 0;
    third[7] = 6;
    third[8] = 0x61;
    third[9] = 0x14;
    third[10] = 0;
    third[11] = 8;
    third[12] = 0;
    third[13] = 0x42;
    third[14] = 0;
    third[15] = 0x3d;
    ((float *)(third + 16))[3] = 1.0f;
    ((float *)(third + 16))[2] = 1.0f;
    ((float *)(third + 16))[1] = 1.0f;
    ((float *)(third + 16))[0] = 1.0f;
}

void model_vu1_init_strip_packets(unsigned int arg0) {
    int i;
    for (i = 0; i < 2; i++) {
        unsigned char *p = (unsigned char *)(((arg0 + i * 0x80) & 0x0fffffffu) | 0x20000000u);
        *(unsigned long long *)(p + 0x00) = 0x3000000000008004ULL;
        *(unsigned long long *)(p + 0x08) = 0x412ULL;
        *(unsigned long long *)(p + 0x10) = 0x8000ULL;
        *(unsigned long long *)(p + 0x18) = 0ULL;
        *(unsigned long long *)(p + 0x20) = 0x501e400000008001ULL;
        *(unsigned long long *)(p + 0x28) = 0xeeeeeULL;
        *(unsigned long long *)(p + 0x30) = 0ULL;
        *(unsigned long long *)(p + 0x38) = 6ULL;
        *(unsigned long long *)(p + 0x40) = 0ULL;
        *(unsigned long long *)(p + 0x48) = 0x14ULL;
        *(unsigned long long *)(p + 0x50) = 0ULL;
        *(unsigned long long *)(p + 0x58) = 8ULL;
        *(unsigned long long *)(p + 0x60) = 0x44ULL;
        *(unsigned long long *)(p + 0x68) = 0x42ULL;
        *(unsigned long long *)(p + 0x70) = 0ULL;
        *(unsigned long long *)(p + 0x78) = 0x3dULL;
    }
    for (i = 0; i < 2; i++) {
        unsigned char *p = (unsigned char *)(((arg0 + i * 0x80 + 0x100) & 0x0fffffffu) | 0x20000000u);
        *(unsigned long long *)(p + 0x00) = 0x3000000000008004ULL;
        *(unsigned long long *)(p + 0x08) = 0x412ULL;
        *(unsigned long long *)(p + 0x10) = 0x8000ULL;
        *(unsigned long long *)(p + 0x18) = 0ULL;
        *(unsigned long long *)(p + 0x20) = 0x503e400000008001ULL;
        *(unsigned long long *)(p + 0x28) = 0xeeeeeULL;
        *(unsigned long long *)(p + 0x30) = 0ULL;
        *(unsigned long long *)(p + 0x38) = 6ULL;
        *(unsigned long long *)(p + 0x40) = 0ULL;
        *(unsigned long long *)(p + 0x48) = 0x14ULL;
        *(unsigned long long *)(p + 0x50) = 0ULL;
        *(unsigned long long *)(p + 0x58) = 8ULL;
        *(unsigned long long *)(p + 0x60) = 0x44ULL;
        *(unsigned long long *)(p + 0x68) = 0x42ULL;
        *(unsigned long long *)(p + 0x70) = 0ULL;
        *(unsigned long long *)(p + 0x78) = 0x3dULL;
    }
}

void model_vu1_init_packet_templates(void) {
    extern unsigned char model_vu1_constant_pages[];
    extern int model_vu1_strip_packets;
    int i;
    unsigned char *dst;
    if (!model_vu1_packet_templates_are_built) {
        for (i = 0; i < 8; i++) {
            model_vu1_init_constant_packets((unsigned char *)(model_vu1_constant_pages + i * 0x800));
        }
        model_vu1_init_strip_packets((unsigned int)model_vu1_strip_packet_templates);
        model_vu1_packet_templates_are_built = 1;
    }
    while (*(volatile unsigned int *)0x1000d400 & 0x100) {}
    dst = sceDmaGetChan(9);
    *(int *)(dst + 0x80) = model_vu1_strip_packets & 0x3fff;
    dma_send_normal(dst, model_vu1_strip_packet_templates, 0x20);
    while (*(volatile unsigned int *)0x1000d400 & 0x100) {}
}

void model_vu1_update_constants(void)
{
    extern Quad *model_vu1_current_constants;
    extern Quad *model_vu1_strip_packets;
    extern Quad model_vu1_constant_pages[8][128];
    unsigned flags = model_draw_fog_color;
    int count, i;
    Quad *out;
    model_vu1_init_packet_templates();
    model_vu1_current_constants = model_vu1_constant_pages[model_vu1_constant_page_index];
    model_vu1_constant_page_index = (model_vu1_constant_page_index + 1) % 8;
    count = character_lights_has_second_group();
    for (i = 0; i < count; ++i) {
        Quad *v = DIRECT(model_vu1_current_constants + i * 8 + 12);
        character_lights_get_directions_2(v);
        character_lights_get_colors_2(v + 4);
    }
    {
        int count, i;
        count = character_lights_get_local_count();
        for (i = 0; i < count; ++i) {
            Quad *v = DIRECT(model_vu1_current_constants + i * 4 + 44);
            character_lights_get_local(v, v+1, v+2, v+3, i);
        }
    }
    out = DIRECT(model_vu1_current_constants);
    character_lights_get_directions_1(out);
    character_lights_get_colors_1(out + 4);
    character_lights_get_ambient(out + 9);
    if (light_fog_affects_character()) {
        Quad point, params[3];
        int type;
        out = DIRECT(model_vu1_current_constants + 125);
        light_get_local_fog(params, &type);
        sceVu0CopyVector(out+1, params+1);
        sceVu0CopyVector(&point, params+2);
        point.f[3] = 1.0f;
        sceVu0ApplyMatrix(out, &model_draw_camera_matrices, &point);
    }
    character_lights_get_specular_matrix(DIRECT(model_vu1_current_constants + 76));
    out = DIRECT(model_vu1_current_constants + 80);
    sceVu0CopyVector(out, model_draw_work + 0x604);
    sceVu0CopyVector(out+1, model_draw_work + 0x605);
    sceVu0CopyVector(out+2, model_draw_work + 0x608);
    sceVu0CopyVector(out+3, model_draw_work + 0x609);
    {
        Word tag;
        Quad *a = DIRECT(model_vu1_current_constants + 88);
        Quad *b = DIRECT(model_vu1_current_constants + 100);
        Quad data;
        tag = model_draw_work[0x62a].w[0];
        character_lights_get_specular_color(&data);
        a[3].w[0] = tag;
        a[8].quad = data.quad;
        b[3].w[0] = tag;
        b[8].quad = data.quad;
        b[7].w[0] = flags;
    }
    {
        Quad *a = DIRECT(model_vu1_current_constants + 115);
        Quad *b = DIRECT(model_vu1_current_constants + 109);
        texture_layer_get_texture(a + 3);
        texture_layer_get_blend(a + 6);
        *(Matrix *)(b + 2) = model_draw_inverse_view_matrix;
        texture_layer_get_color(a + 9);
        sceVu0ITOF0Vector(a+9, a+9);
        texture_layer_get_texcoord_transform(b + 1);
        texture_layer_get_fade_params(b);
    }
    model_vu1_strip_packets[7].w[0] = flags;
    model_vu1_strip_packets[15].w[0] = flags;
    model_vu1_strip_packets[23].w[0] = flags;
    model_vu1_strip_packets[31].w[0] = flags;
}

void model_vu1_add_draw_state(void *a0, int id) {
    extern void sceVif1PkCnt(void *, int);
    extern void sceVif1PkAddCode(void *, unsigned int);
    extern void sceVif1PkRef(void *, void *, int, int, int, int);
    sceVif1PkCnt(a0, 0);
    sceVif1PkAddCode(a0, 0x11000000);
    if (current_character_is_not_mry() == 0) {
        sceVif1PkRef(a0, model_vu1_mary_draw_state_packet, 4, 0, 0x50000004, 0);
    } else if (current_character_is_101_103_or_103a() != 0) {
        sceVif1PkRef(a0, model_vu1_draw_state_packet, 4, 0, 0x50000004, 0);
    } else {
        sceVif1PkRef(a0, model_vu1_draw_state_packet, 4, 0, 0x50000004, 0);
    }
    if (cutscene_effect_uses_alpha_mask() != 0) {
        model_vu1_draw_state_alpha_correction = 1;
        model_vu1_spare_draw_state_alpha_correction = 1;
    } else {
        model_vu1_draw_state_alpha_correction = 0;
        model_vu1_spare_draw_state_alpha_correction = 0;
    }
}

void model_vu1_add_fog_color_packet(int a0) {
    extern void sceVif1PkRef(int, unsigned char *, int, int, unsigned, int);
    Vec4 v;
    scene_get_fog_color(&v);
    model_vu1_fog_color_register = (int)((unsigned)(int)v.x | ((unsigned)(int)v.y << 8) | ((unsigned)(int)v.z << 16));
    sceVif1PkRef(a0, model_vu1_fog_color_packet, 5, 0, 0x50000005u, 0);
}

void model_vu1_add_part_vertices(Model *p, void *out)
{
    extern Vec *model_morphed_normals;
    extern void sceVif1PkRef(void *, void *, unsigned, unsigned, unsigned, unsigned);
    sceVif1PkRef(out, (char *)p + p->offset, p->size, 0, 0, 0);
    if (current_character_get_cluster_animation()) {
        int n; Transfer *t; Vec *v; int i;
        n = p->count;
        t = (Transfer *)((char *)p + p->transferOffset);
        v = model_morphed_vertices;
        for (i = 0; i < n; ++i)
            sceVif1PkRef(out, v + t[i].index, t[i].count, 0x01000104, t[i].dest | (t[i].count << 16) | 0x6c000000, 0);
        if (model_normal_morph_base_normals) {
            int n; Transfer *t; Vec *v; int i;
            n = p->count;
            t = (Transfer *)((char *)p + p->transferOffset);
            v = model_morphed_normals;
            for (i = 0; i < n; ++i)
                sceVif1PkRef(out, v + t[i].index, t[i].count, 0x01000104, (t[i].dest + 1) | (t[i].count << 16) | 0x6c000000, 0);
        }
    }
    {
        Matrix *m; int n; unsigned short *idx; unsigned dest; int i;
        m = ((Matrix *)model_draw_work);
        n = p->firstCount;
        idx = (unsigned short *)((char *)p + p->firstOffset);
        dest = p->firstDest;
        for (i = 0; i < n; ++i)
            sceVif1PkRef(out, m + idx[i], 4, 0x01000101, (dest + i * 4) | 0x6c040000, 0);
    }
    {
        Matrix *m; int n; unsigned short *idx; unsigned dest; int i;
        m = ((Matrix *)model_draw_work) + 128;
        n = p->secondCount;
        idx = (unsigned short *)((char *)p + p->secondOffset);
        dest = p->secondDest;
        for (i = 0; i < n; ++i)
            sceVif1PkRef(out, m + idx[i], 4, 0x01000101, (dest + i * 4) | 0x6c040000, 0);
    }
}

void model_vu1_add_part_lights(Model *p, void *out)
{
    extern char *model_vu1_current_constants;
    extern void sceVif1PkCnt(void *, int);
    extern void sceVif1PkAddCode(void *, unsigned);
    extern void sceVif1PkRef(void *,void *,int,unsigned,unsigned,int);
    int count, i, localCount;
    float scale, *v;
    count = character_lights_has_second_group();
    for (i = 0; i < count; ++i) {
        sceVif1PkRef(out, model_vu1_current_constants + i * 128 + 0xc0, 8, 0x01000101, model_vu1_unpack_address | 0x6c080000, 0);
        sceVif1PkCnt(out, 0);
        sceVif1PkAddCode(out, model_vu1_unpack_address | 0x04000000);
        sceVif1PkAddCode(out, 0x14000008);
        model_vu1_unpack_address ^= 0x200;
    }
    localCount = character_lights_get_local_count();
    for (i = 0; i < localCount; ++i) {
        sceVif1PkRef(out, model_vu1_current_constants + i * 64 + 0x2c0, 4, 0x01000101, model_vu1_unpack_address | 0x6c040000, 0);
        sceVif1PkCnt(out, 0);
        sceVif1PkAddCode(out, model_vu1_unpack_address | 0x04000000);
        switch (character_lights_get_local_type(i)) {
        case 10: case 11:
            sceVif1PkAddCode(out, 0x1400000a);
            break;
        case 13: case 14: case 16:
            sceVif1PkAddCode(out, 0x1400000c);
            break;
        }
        model_vu1_unpack_address ^= 0x200;
    }
    scale = character_lights_get_specular_level();
    sceVif1PkRef(out, model_vu1_current_constants, 10, 0x01000101, model_vu1_unpack_address | 0x6c0a0000, 0);
    sceVif1PkCnt(out, 0);
    sceVif1PkAddCode(out, 0x01000101);
    sceVif1PkAddCode(out, (model_vu1_unpack_address + 10) | 0x6c030000);
    v = sceVif1PkReserve(out, 12);
    sceVu0CopyVector(v, p->color);
    v[3] = 1.0f;
    sceVu0CopyVector(v + 4, p->specular);
    v[7] = 1.0f;
    v[10] = p->intensity * scale;
    v[11] = p->gloss * scale;
    sceVif1PkAddCode(out, model_vu1_unpack_address | 0x04000000);
    sceVif1PkAddCode(out, 0x1400000e);
    model_vu1_unpack_address ^= 0x200;
}

void model_vu1_add_strip_draws(struct Obj1D7 *object, void *stream)
{
    extern void sceVif1PkCnt(void *, int);
    extern void sceVif1PkAddCode(void *, unsigned int);
    int count __attribute__((aligned(16)));
    const unsigned short *ids __attribute__((aligned(16)));
    const long long *buffer __attribute__((aligned(16)));
    const struct Vec1D *vectors __attribute__((aligned(16)));
    struct Out1D7 *out;
    int i;
    const struct Vec1D *vec;
    struct Buf1D7 *packet;
    int idOffset;
    int vecOffset;
    int command;

    count = object->f34;
    ids = (const unsigned short *)((const char *)object + object->f38);
    buffer = model_draw_work_alt->texture_registers;
    vectors = (const struct Vec1D *)((const char *)object + object->f3c);
    command = object->f44 == 0 ? 0x16 : 0x18;
    out = sceDmaGetChan(8);
    for (i = 0; i < count; ++i) {
        const long long *entry;
        void *address;
        unsigned base;
        entry = &buffer[ids[i]];
        vec = &vectors[i];
        packet = (struct Buf1D7 *)(model_vu1_strip_packets_alt + (i % 2) * 0x80);
        sceVif1PkCnt(stream, 0);
        sceVif1PkAddCode(stream, 0x11000000);
        sceVif1PkAddCode(stream, model_vu1_unpack_address_alt | 0x6c080000);
        address = sceVif1PkReserve(stream, 0x20);
        base = (unsigned)packet & 0x3fff;
        packet->f30 = *entry;
        packet->f40 = vec->b;
        packet->f50 = vec->a;
        out->f80 = base;
        dma_send_normal(out, (void *)((unsigned)address & 0x0fffffff), 8);
        sceVif1PkAddCode(stream, model_vu1_unpack_address_alt | 0x04000000);
        sceVif1PkAddCode(stream, command | 0x14000000);

    }
}

void model_vu1_add_layer_pass(int arg0,int arg1)
{
    extern int model_vu1_current_constants;
    sceVif1PkCnt(arg1,0);
    sceVif1PkAddCode(arg1,0x11000000);
    sceVif1PkRef(arg1,model_vu1_current_constants + 0x730,10,0x1000101,model_vu1_unpack_address | 0x6c0a0000,0);
    sceVif1PkCnt(arg1,0);
    sceVif1PkAddCode(arg1,model_vu1_unpack_address | 0x4000000);
    sceVif1PkAddCode(arg1,0x14000026);
}

void model_vu1_add_layer_pass_fade(int arg0,int arg1)
{
    extern int model_vu1_current_constants;
    sceVif1PkCnt(arg1,0);
    sceVif1PkAddCode(arg1,0x11000000);
    sceVif1PkRef(arg1,model_vu1_current_constants + 0x730,10,0x1000101,model_vu1_unpack_address | 0x6c0a0000,0);
    sceVif1PkCnt(arg1,0);
    sceVif1PkAddCode(arg1,model_vu1_unpack_address | 0x4000000);
    sceVif1PkAddCode(arg1,0x14000036);
}

void model_vu1_add_layer_pass_mode_2(int arg0,int arg1)
{
    extern int model_vu1_current_constants;
    unsigned uVar1;

    uVar1 = *(unsigned char *)(arg0 + 0x44) == 0 ? 0x2e : 0x30;
    sceVif1PkCnt(arg1,0);
    sceVif1PkAddCode(arg1,0x11000000);
    sceVif1PkRef(arg1,model_vu1_current_constants + 0x730,10,0x1000101,model_vu1_unpack_address | 0x6c0a0000,0);
    sceVif1PkCnt(arg1,0);
    sceVif1PkAddCode(arg1,model_vu1_unpack_address | 0x4000000);
    sceVif1PkAddCode(arg1,uVar1 | 0x14000000);
}

void model_vu1_add_highlight_pass(Obj *a0, void *a1) {
    extern int model_vu1_current_constants;
    extern void sceVif1PkCnt(void *, int);
    extern void sceVif1PkAddCode(void *, int);
    extern void sceVif1PkRef(void *, int, int, int, int, int);
    int val = (a0->f44 == 0) ? 0x1e : 0x20;
    int *p;
    sceVif1PkCnt(a1, 0);
    sceVif1PkAddCode(a1, 0x11000000);
    sceVif1PkRef(a1, model_vu1_current_constants + 0x580, 9, 0x01000101, model_vu1_unpack_address | 0x6c090000, 0);
    sceVif1PkCnt(a1, 0);
    sceVif1PkAddCode(a1, 0x01000101);
    sceVif1PkAddCode(a1, (model_vu1_unpack_address + 9) | 0x6c010000);
    p = sceVif1PkReserve(a1, 4);
    sceVu0CopyVector(p, a0->f80);
    p[3] = 0x43000000;
    sceVif1PkAddCode(a1, model_vu1_unpack_address | 0x04000000);
    sceVif1PkAddCode(a1, val | 0x14000000);
}

void model_vu1_add_layered_draws(int arg0,int arg1)
{
    extern int model_vu1_current_constants;
    sceVif1PkRef(arg1,model_vu1_current_constants + 0x500,8,0x1000101,model_vu1_unpack_address | 0x6c080000,0);
    sceVif1PkCnt(arg1,0);
    sceVif1PkAddCode(arg1,model_vu1_unpack_address | 0x4000000);
    sceVif1PkAddCode(arg1,0x14000014);
    model_vu1_unpack_address = model_vu1_unpack_address ^ 0x200;
    model_vu1_add_strip_draws((struct Obj1D7 *)arg0,(void *)arg1);
    model_vu1_add_layer_pass(arg0,arg1);
}

void model_vu1_add_layered_draws_fade(int arg0,int arg1)
{
    extern int model_vu1_current_constants;
    sceVif1PkRef(arg1,model_vu1_current_constants + 0x500,8,0x1000101,model_vu1_unpack_address | 0x6c080000,0);
    sceVif1PkCnt(arg1,0);
    sceVif1PkAddCode(arg1,model_vu1_unpack_address | 0x4000000);
    sceVif1PkAddCode(arg1,0x14000014);
    model_vu1_unpack_address = model_vu1_unpack_address ^ 0x200;
    model_vu1_add_strip_draws((struct Obj1D7 *)arg0,(void *)arg1);
    model_vu1_add_layer_pass_fade(arg0,arg1);
}

void model_vu1_add_layered_draws_mode_2(int arg0,int arg1)
{
    extern int model_vu1_current_constants;
    sceVif1PkRef(arg1,model_vu1_current_constants + 0x500,8,0x1000101,model_vu1_unpack_address | 0x6c080000,0);
    sceVif1PkCnt(arg1,0);
    sceVif1PkAddCode(arg1,model_vu1_unpack_address | 0x4000000);
    sceVif1PkAddCode(arg1,0x14000014);
    model_vu1_unpack_address = model_vu1_unpack_address ^ 0x200;
    model_vu1_add_strip_draws((struct Obj1D7 *)arg0,(void *)arg1);
    model_vu1_add_layer_pass_mode_2(arg0,arg1);
}

void model_vu1_add_layered_part(Model *p, void *out)
{
    extern void *model_morphed_normals;
    extern char *model_vu1_current_constants;
    extern void sceVif1PkCnt(void *, int);
    extern void sceVif1PkAddCode(void *, unsigned);
    extern void sceVif1PkRef(void *,void *,int,unsigned,unsigned,int);
    union { float f; unsigned bits; } red, green, blue, power;
    model_vu1_unpack_address = 0x1f0;
    if (p->base == model_vu1_previous_part_address) {
        sceVif1PkCnt(out, 0);
        sceVif1PkAddCode(out, 0x11000000);
    }
    model_vu1_previous_part_address = p->base;
    model_vu1_add_part_vertices(p, out);
    sceVif1PkCnt(out, 0);
    sceVif1PkAddCode(out, p->base | 0x04000000);
    sceVif1PkAddCode(out, 0x11000000);
    sceVif1PkAddCode(out, model_vu1_unpack_address | 0x6c010000);
    if (p->mode == 1) {
        red.f = p->color[0];
        sceVif1PkAddData(out, red.bits);
        green.f = p->color[1];
        sceVif1PkAddData(out, green.bits);
        blue.f = p->color[2];
        sceVif1PkAddData(out, blue.bits);
        power.f = 120.0f;
        sceVif1PkAddData(out, power.bits);
    } else {
        sceVif1PkAddData(out, 0);
        sceVif1PkAddData(out, 0);
        sceVif1PkAddData(out, 0);
        sceVif1PkAddData(out, 0);
    }
    if (model_morphed_normals && p->count) sceVif1PkAddCode(out, 0x1400002a);
    else sceVif1PkAddCode(out, 0x14000006);
    model_vu1_unpack_address ^= 0x200;
    switch (p->mode) {
    case 1: break;
    case 2: case 3: case 4:
        model_vu1_add_part_lights(p, out);
        break;
    }
    sceVif1PkRef(out, model_vu1_current_constants + 0x6d0, 6, 0x01000101, model_vu1_unpack_address | 0x6c060000, 0);
    sceVif1PkCnt(out, 0);
    sceVif1PkAddCode(out, model_vu1_unpack_address | 0x04000000);
    switch (texture_layer_get_draw_mode()) {
    case 0:
        sceVif1PkAddCode(out, 0x14000024);
        model_vu1_unpack_address ^= 0x200;
        model_vu1_add_layered_draws((int)p, (int)out);
        break;
    case 1:
        sceVif1PkAddCode(out, 0x14000022);
        model_vu1_unpack_address ^= 0x200;
        model_vu1_add_layered_draws_fade((int)p, (int)out);
        break;
    case 2:
        sceVif1PkAddCode(out, 0x14000024);
        model_vu1_unpack_address ^= 0x200;
        model_vu1_add_layered_draws_mode_2((int)p, (int)out);
        break;
    }
}

void model_vu1_add_fogged_strip_draws(Model *s, void *packet)
{
    extern char *model_vu1_current_constants;
    extern Buffer *model_vu1_strip_packets;
    extern void sceVif1PkRef(void *, void *, int, int, int, int);
    extern void sceVif1PkCnt(void *, int);
    extern void sceVif1PkAddCode(void *, int);
    int i, count;
    unsigned short *indices;
    u64 *table, *entry;
    Pair *pairs, *pair;
    Buffer *block;
    Channel *channel;
    void *addr;
    sceVif1PkRef(packet, model_vu1_current_constants + 0x500, 8, 0x1000101, 0x6c080000 | model_vu1_unpack_address, 0);
    sceVif1PkCnt(packet, 0);
    sceVif1PkAddCode(packet, 0x04000000 | model_vu1_unpack_address);
    sceVif1PkAddCode(packet, 0x14000014);
    model_vu1_unpack_address ^= 512;
    table = (u64 *)(((char *)model_draw_work) + 0x60a0);
    count = s->count_34;
    indices = (unsigned short *)((char *)s + s->indices);
    pairs = (Pair *)((char *)s + s->pairs);
    channel = sceDmaGetChan(8);
    for (i = 0; i < count; ++i) {
        entry = &table[indices[i]];
        pair = &pairs[i];
        block = &model_vu1_strip_packets[i % 2];
        sceVif1PkCnt(packet, 0);
        sceVif1PkAddCode(packet, 0x11000000);
        sceVif1PkAddCode(packet, 0x6c080000 | model_vu1_unpack_address);
        addr = sceVif1PkReserve(packet, 32);
        block->slots[6] = *entry;
        block->slots[8] = pair->second;
        block->slots[10] = pair->first;
        channel->offset = (unsigned)block & 0x3fff;
        dma_send_normal(channel, (void *)((unsigned)addr & 0x0fffffff), 8);
        sceVif1PkAddCode(packet, 0x04000000 | model_vu1_unpack_address);
        sceVif1PkAddCode(packet, 0x14000034);
    }
}

void model_vu1_add_unfogged_draws(int arg0,int arg1)
{
    extern int model_vu1_current_constants;
    sceVif1PkRef(arg1,model_vu1_current_constants + 0x500,8,0x1000101,model_vu1_unpack_address | 0x6c080000,0);
    sceVif1PkCnt(arg1,0);
    sceVif1PkAddCode(arg1,model_vu1_unpack_address | 0x4000000);
    sceVif1PkAddCode(arg1,0x14000014);
    model_vu1_unpack_address = model_vu1_unpack_address ^ 0x200;
    if ((*(unsigned char *)((int)arg0 + 0x41) == '\0') &&
          (model_vu1_add_strip_draws((struct Obj1D7 *)arg0,(void *)arg1), *(unsigned char *)((int)arg0 + 0x40) == '\x04')) {
        model_vu1_add_highlight_pass((Obj *)arg0,(void *)arg1);
    }
}

void model_vu1_add_local_fog(int arg0,int arg1)
{
    extern int model_vu1_current_constants;
    sceVif1PkRef(arg1,model_vu1_current_constants + 2000,2,0x1000101,model_vu1_unpack_address | 0x6c020000,0);
    sceVif1PkCnt(arg1,0);
    sceVif1PkAddCode(arg1,model_vu1_unpack_address | 0x4000000);
    sceVif1PkAddCode(arg1,0x14000032);
    model_vu1_unpack_address = model_vu1_unpack_address ^ 0x200;
}

void model_vu1_add_part(Model *p, void *out)
{
    extern void *model_morphed_normals;
    extern char *model_vu1_current_constants;
    extern void sceVif1PkCnt(void *, int);
    extern void sceVif1PkAddCode(void *, unsigned);
    extern void sceVif1PkRef(void *,void *,int,unsigned,unsigned,int);
    union { float f; unsigned bits; } red, green, blue, power;
    model_vu1_unpack_address = 0x1f0;
    if (p->base == model_vu1_previous_part_address) {
        sceVif1PkCnt(out, 0);
        sceVif1PkAddCode(out, 0x11000000);
    }
    model_vu1_previous_part_address = p->base;
    model_vu1_add_part_vertices(p, out);
    sceVif1PkCnt(out, 0);
    sceVif1PkAddCode(out, p->base | 0x04000000);
    sceVif1PkAddCode(out, 0x11000000);
    sceVif1PkAddCode(out, model_vu1_unpack_address | 0x6c010000);
    if (p->mode == 1) {
        red.f = p->color[0];
        sceVif1PkAddData(out, red.bits);
        green.f = p->color[1];
        sceVif1PkAddData(out, green.bits);
        blue.f = p->color[2];
        sceVif1PkAddData(out, blue.bits);
        power.f = 120.0f;
        sceVif1PkAddData(out, power.bits);
    } else {
        sceVif1PkAddData(out, 0);
        sceVif1PkAddData(out, 0);
        sceVif1PkAddData(out, 0);
        sceVif1PkAddData(out, 0);
    }
    if (model_morphed_normals && p->count) sceVif1PkAddCode(out, 0x1400002a);
    else sceVif1PkAddCode(out, 0x14000006);
    model_vu1_unpack_address ^= 0x200;
    switch (p->mode) {
    case 1: break;
    case 2: case 3: case 4:
        model_vu1_add_part_lights(p, out);
        break;
    }
    if (p->mode == 4) {
        float *v;
        sceVif1PkRef(out, model_vu1_current_constants + 0x4c0, 4, 0x01000101, model_vu1_unpack_address | 0x6c040000, 0);
        sceVif1PkCnt(out, 0);
        sceVif1PkAddCode(out, 0x01000101);
        sceVif1PkAddCode(out, (model_vu1_unpack_address + 4) | 0x6c010000);
        v = sceVif1PkReserve(out, 4);
        v[3] = p->factor;
        sceVif1PkAddCode(out, model_vu1_unpack_address | 0x04000000);
        sceVif1PkAddCode(out, 0x14000012);
        model_vu1_unpack_address ^= 0x200;
    }
    if (!light_fog_affects_character()) model_vu1_add_unfogged_draws((int)p, (int)out);
    else {
        model_vu1_add_local_fog((int)p, (int)out);
        model_vu1_add_fogged_strip_draws(p, out);
    }
}

void model_vu1_draw_opaque_parts(int arg0, void (*arg1)(Item *, Pkt *)) {
    extern void sceVif1PkAddCode(Pkt *, int);
    Pkt pkt __attribute__((aligned(16)));
    Pkt *packet;
    volatile int result;
    Item *it;
    void *base;
    int i;
    int j;
    int end;
    int id;
    unsigned prev;
    int argA;
    int argB;

    base = character_packet_get_packet();
    packet = &pkt;
    it = character_model_get_opaque_parts();
    model_vu1_previous_part_address = 1;
    model_vu1_unpack_address_alt = (unsigned int)(0x1F0);
    model_vu1_update_constants();
    sceVif1PkInit(packet, (void *)(((unsigned)base & 0x0FFFFFFF) | 0x20000000));
    prev = pkt.start;
    character_model_count_opaque_parts();
    model_vu1_add_draw_state(packet, current_character_get_kind());
    i = 0;
    if (i < character_model_count_opaque_groups()) {
    do {
        j = character_model_get_group_start(i);
        end = character_model_get_group_start(i + 1);
        id = character_model_get_group_texture(i);
        if (j < end) {
        do {
            if (model_is_part_visible(arg0, it->f42) != 0) {
                arg1(it, packet);
            }
            it = (Item *)((unsigned char *)it + it->size);
            ++j;
        } while (j < end);
        }
        sceVif1PkEnd(packet, 0);
        sceVif1PkAddCode(packet, 0x11000000);
        sceVif1PkAddCode(packet, 0);
        argA = character_model_get_transfer_id(id);
        argB = character_model_get_upload_channel(id);
        transfer_channel_queue_packet(prev & 0x0fffffff, argA, argB);
        prev = packet->cur;
        ++i;
    } while (i < character_model_count_opaque_groups());
    }
    model_vu1_add_fog_color_packet((int)packet);
    sceVif1PkEnd(packet, 0);
    sceVif1PkAddCode(packet, 0x11000000);
    sceVif1PkAddCode(packet, 0);
    sceVif1PkTerminate(packet);
    result = dma_server_queue_packet(1, (void *)(prev & 0x0fffffff));
    character_packet_set_packet_transfer(result);
}

void model_draw_opaque_parts(char *arg0, char *arg1)
{
    int result0;

    result0 = texture_layer_get_opaque_builder();
    model_vu1_draw_opaque_parts((int)arg1, (void (*)(Item *, Pkt *))result0);
}
