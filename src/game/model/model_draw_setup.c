/* model/model_draw_setup: 0x001d3860 to 0x001d3c90. The grouping is likely. */

#include "game/model/model_draw_setup.h"
#include "game/character/character_model_access.h"
#include "game/graphics/vram_setup.h"
#include "game/stage/scene_environment.h"
#include "game/texture/texture_upload.h"

typedef struct { int key, index; } Entry;
typedef struct {
    int id;
    unsigned int type;
    char pad08[0x28];
    int keyCount, keysOffset, entryCount, entriesOffset;
    char pad40[0x24];
    unsigned int flags;
} Draw;
typedef struct {
    char pad[0x60a0];
    long long texture_registers[64];
    long long highlight_texture_register;
} Render;
typedef struct {
    unsigned char pad0[0xc];
    int count;
} Arg0;
typedef struct {
    unsigned char pad0[0x8];
    unsigned f8;
} Arg1;
typedef struct {
    long long a;
    long long b;
} Qword;
typedef struct {
    Qword q[4];
} Mtx;
typedef struct {
    unsigned char pad0[0x14];
    int count;
    int off18;
    int off1c;
} Obj;

extern void sceVu0MulMatrix(Mtx *, Mtx *, void *);
extern int sceVu0CopyVector(int, int);
extern void sceVu0CopyMatrix(Mtx *, void *);
extern void math_matrix_multiply(void *, void *, void *);
extern void math_matrix_multiply(void *, void *, void *);
extern __int128 *texture_get_register_entry(void *, int, int);
extern unsigned char model_draw_default_clip_min[];
extern float model_draw_default_clip_min_z;
extern unsigned char model_draw_default_clip_max[];
extern float model_draw_default_clip_max_z;
extern unsigned char model_draw_default_inner_clip_min[];
extern float model_draw_default_inner_clip_min_z;
extern unsigned char model_draw_default_inner_clip_max[];
extern float model_draw_default_inner_clip_max_z;
extern unsigned char model_draw_default_neutral_color[];
extern unsigned char model_draw_default_ones_vector[];
extern unsigned char model_draw_default_register_gif_tag[];
extern unsigned char model_draw_default_strip_gif_tag[];
extern unsigned char model_draw_default_blend_strip_gif_tag[];
extern Mtx model_draw_mirror_x_matrix;
extern unsigned char model_draw_inner_clip_min[];
extern float model_draw_inner_clip_min_z;
extern unsigned char model_draw_inner_clip_max[];
extern float model_draw_inner_clip_max_z;
extern unsigned char model_draw_clip_min[];
extern float model_draw_clip_min_z;
extern unsigned char model_draw_clip_max[];
extern float model_draw_clip_max_z;
extern unsigned char model_draw_neutral_color[];
extern unsigned char model_draw_ones_vector[];
extern unsigned char model_draw_register_gif_tag[];
extern unsigned char model_draw_strip_gif_tag[];
extern unsigned char model_draw_blend_strip_gif_tag[];
extern char model_draw_camera_matrices[];
extern int model_transparent_vertex_buffer;
extern int model_draw_constants_are_initialized;

void model_draw_init_constants(void)
{
    if (model_draw_constants_are_initialized == 0) {
        model_draw_default_clip_min_z = scene_get_depth_min();
        model_draw_default_clip_max_z = scene_get_depth_max();
        model_draw_default_inner_clip_min_z = scene_get_depth_min();
        model_draw_default_inner_clip_max_z = scene_get_depth_max();
        sceVu0CopyVector((int)model_draw_clip_min,(int)model_draw_default_clip_min);
        sceVu0CopyVector((int)model_draw_clip_max,(int)model_draw_default_clip_max);
        sceVu0CopyVector((int)model_draw_inner_clip_min,(int)model_draw_default_inner_clip_min);
        sceVu0CopyVector((int)model_draw_inner_clip_max,(int)model_draw_default_inner_clip_max);
        sceVu0CopyVector((int)model_draw_neutral_color,(int)model_draw_default_neutral_color);
        sceVu0CopyVector((int)model_draw_ones_vector,(int)model_draw_default_ones_vector);
        sceVu0CopyVector((int)model_draw_register_gif_tag,(int)model_draw_default_register_gif_tag);
        sceVu0CopyVector((int)model_draw_strip_gif_tag,(int)model_draw_default_strip_gif_tag);
        sceVu0CopyVector((int)model_draw_blend_strip_gif_tag,(int)model_draw_default_blend_strip_gif_tag);
        model_transparent_vertex_buffer = 0x70000000;
        model_draw_constants_are_initialized = 1;
    }
}

void model_draw_set_clip_range(float scale0, float scale1)
{
    model_draw_clip_min_z = scale1;
    model_draw_inner_clip_min_z = scale1;
    model_draw_clip_max_z = scale0;
    model_draw_inner_clip_max_z = scale0;
}

void model_draw_upload_textures(Draw *draw)
{
    extern Render *model_draw_work;
    long long *output;
    int step, key, texture;
    int keyCount, entryCount;
    int *keys;
    Entry *entries;
    int i;
    int enabled, value, size;

    keyCount = draw->keyCount;
    keys = (int *)((char *)draw + draw->keysOffset);
    entryCount = draw->entryCount;
    entries = (Entry *)((char *)draw + draw->entriesOffset);
    enabled = draw->type < 3 || (draw->flags & 0x40000000) != 0;
    if (enabled) {
        long long state = highlight_texture_get_tex0();
        model_draw_work->highlight_texture_register = state;
    }
    for (i = 0; i < keyCount; ++i) {
        key = keys[i];
        texture = character_model_get_texture(key);
        value = (int)character_model_get_transfer_address(key);
        size = (int)character_model_get_channel_address(key);
        texture_upload((void *)texture, 0, (void *)value, (void *)size);
    }
    output = model_draw_work->texture_registers;
    for (step = 0; step < entryCount; ++step) {
        Entry *entry = entries + step;
        int image = character_model_get_texture(entry->key);
        output[step] = (long long)*texture_get_register_entry((void *)image, entry->index, 1);
    }
}

void model_draw_setup_bone_matrices(Arg0 *a0, Arg1 *a1, void *a2, int a3) {
    extern Mtx *model_draw_work;
    Mtx m0, m1, m2;
    int count = a0->count;
    Mtx *dst = (Mtx *)a1->f8;
    int i;
    m2 = model_draw_mirror_x_matrix;
    sceVu0CopyMatrix(&m0, model_draw_camera_matrices);
    sceVu0MulMatrix(&m1, &m0, a2);
    sceVu0MulMatrix(model_draw_work + 0x180, &m1, dst);

    *(float *)((char *)&m1 + 0x0c) = *(float *)((char *)&m1 + 0x08);
    *(float *)((char *)&m1 + 0x1c) = *(float *)((char *)&m1 + 0x18);
    *(float *)((char *)&m1 + 0x2c) = *(float *)((char *)&m1 + 0x28);
    *(float *)((char *)&m1 + 0x3c) = *(float *)((char *)&m1 + 0x38);
    if (a3) {
        for (i = 0; i < count; i++) {
            Mtx *o = &model_draw_work[i];
            Mtx *d = &dst[i];
            math_matrix_multiply(d, &m2, d);
            math_matrix_multiply(o, &m1, d);
        }
    } else {
        for (i = 0; i < count; i++) {
            math_matrix_multiply(&model_draw_work[i], &m1, &dst[i]);
        }
    }
}

void model_draw_setup_blend_matrices(Obj *arg0, void *unused2) {
    extern unsigned char *model_draw_work;
    unsigned char *base = model_draw_work;
    int count = arg0->count;
    unsigned char *p1c = (unsigned char *)arg0 + arg0->off1c;
    unsigned char *p18 = (unsigned char *)arg0 + arg0->off18;
    unsigned char *dst = base + 0x2000;
    int i;
    for (i = 0; i < count; i++) {
        math_matrix_multiply(dst + i * 0x40, base + (p18[i * 2 + 1] << 6), p1c + i * 0x40);
    }
}
