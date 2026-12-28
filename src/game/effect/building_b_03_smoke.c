/* effect/building_b_03_smoke: 0x00327350 to 0x00327a00. The grouping is likely. */

#include "effect_request.h"
#include "vector.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/effect/building_b_03_smoke.h"
#include "game/camera/view_matrix.h"
#include "game/effect/effect_projection.h"
#include "game/main/frame_time.h"

typedef struct Progress Progress;

/* The effect contains two position records and two drift vectors. */

/* Packet handle, word layout, and callee declarations are provisional. */
typedef struct Packet Packet;
typedef union { __int128 whole; unsigned long long halves[2]; } Quadword;
struct Progress {
    char reserved00[0x10];
    float f10;
    float f14;
    float f18;
    unsigned char pad1c[28];
    int stage;
};

typedef struct {
    unsigned char pad0[0x40];
    int f40;
    unsigned char pad44[0xc];
    unsigned char f50[4];
    unsigned char pad54[0x2c];
    Vec4 f80[2];
    Vec4 fa0[2];
    int fc0;
    float fc4;
} Obj;
typedef union { unsigned long long word[2]; __int128 packed; } Tag;
typedef struct {
    Vector center;
    int rgba[4];
    unsigned int uv[4];
    float width, height;
} Sprite;
typedef struct {
    int reserved;
    char pad04[0x3c];
    volatile float extent;
    char pad44[0xc];
    unsigned char color[4];
    char pad54[0x2c];
    Vector position[2], drift[2];
    volatile int image;
    float alpha;
} Effect;
typedef struct { unsigned int u, v; } UV;

typedef struct { int x, y, z, flags; } FixedVector;
typedef union { FixedVector lanes; __int128 quad; } PackedVector;
typedef struct {
    Vector center;
    __int128 color;
    unsigned long long firstUv, secondUv;
    float width, height;
} Sprite_327a00;
typedef union {
    float q;
    unsigned long long word;
    __int128 aligned;
} TextureQ;

extern void sceVif1PkOpenGifTag(Packet *packet, __int128 word);
extern void sceVif1PkCloseGifTag(Packet *packet);
extern void sceVif1PkAddGsAD(Packet *packet, int reg, unsigned long long value);
extern unsigned char *volatile *effect_packet_get_current(int);
extern Packet *effect_packet_open(int first, int second, int third);
extern int effect_project_point(PackedVector *, int *, const Matrix *, const Matrix *, const Vector *);
extern int effect_get_ambient_color(Vector *);
extern int math_random_int(void);
extern float math_random_float(void);
extern int effect_create(EffectRequest *);
extern void effect_building_b_03_smoke_init(Obj *obj, Progress *arg);
extern void effect_building_b_03_smoke_update(Effect *effect, Progress *progress);
extern void effect_building_b_03_smoke_draw_puff(const Sprite_327a00 *sprite, unsigned char *volatile *cursor);
extern const UV effect_building_b_03_smoke_uv_table[];
extern unsigned char effect_building_b_03_smoke_color_red;
extern unsigned char effect_building_b_03_smoke_color_green;
extern unsigned char effect_building_b_03_smoke_color_blue;
extern const EffectRequest effect_building_b_03_smoke_request_template;

void effect_building_b_03_smoke_add(const Vector *source)
{
    EffectRequest command = effect_building_b_03_smoke_request_template;
    command.effect_class = 32;
    command.object_id = 0;
    command.id_output = 0;
    sh3_copy_quad(&command.position, source);
    ((int *)&command.intensity)[2] = 0;
    effect_create(&command);
}

int effect_building_b_03_smoke_begin(void)
{
    Packet *packet = effect_packet_open(1, 4, 0);
    Quadword tag;
    tag.halves[1] = 0xe;
    tag.halves[0] = 0x1000000000000000ULL;
    sceVif1PkOpenGifTag(packet, tag.whole);
    sceVif1PkAddGsAD(packet, 0x42, 0x8000000044ULL);
    sceVif1PkAddGsAD(packet, 0x47, 0x70003ULL);
    sceVif1PkCloseGifTag(packet);
    return 1;
}

int effect_building_b_03_smoke_step(void *object, void *update)
{
    int *output;
    Progress *input;

    input = update;
    output = object;
    switch (input->stage) {
    case 0:
        effect_building_b_03_smoke_init((Obj *)output, input);
        /* fall through */
    case 1:
        effect_building_b_03_smoke_update((Effect *)output, input);
        break;
    case 2:
        *output = 0;
        break;
    }
    return 1;
}

void effect_building_b_03_smoke_init(Obj *obj, Progress *arg) {
    int i;
    obj->f50[0] = effect_building_b_03_smoke_color_red;
    obj->f50[1] = effect_building_b_03_smoke_color_green;
    obj->f50[2] = effect_building_b_03_smoke_color_blue;
    obj->f50[3] = 8;
    obj->fc4 = (float)obj->f50[3];
    for (i = 0; i < 2; i++) {
        obj->fa0[i].x = 50.0f * (math_random_float() - 0.5f);
        obj->fa0[i].y = 0.0f;
        obj->fa0[i].z = 50.0f * (math_random_float() - 0.5f);
        obj->fa0[i].w = 0.0f;
        obj->f80[i].x = arg->f10 + obj->fa0[i].x;
        obj->f80[i].y = arg->f14 + 500.0f * ((math_random_float() / 5.0f) - 0.3f);
        obj->f80[i].z = arg->f18 + obj->fa0[i].z;
        obj->f80[i].w = 1.0f;
        obj->fc0 = math_random_int() % 8;
    }
    obj->f40 = 0;
    arg->stage++;
}

void effect_building_b_03_smoke_update(Effect *effect, Progress *progress)
{
    extern void sceVif1PkOpenGifTag(unsigned char *volatile *, __int128);
    extern void sceVif1PkCloseGifTag(unsigned char *volatile *);
    const UV *uv;
    Tag tag;
    Sprite sprite;
    unsigned char *volatile *packet = effect_packet_get_current(1);
    int i, offset;

    tag.word[1] = 0x424210;
    tag.word[0] = 0x6000000000000000ull;
    sceVif1PkOpenGifTag(packet, tag.packed);

    uv = effect_building_b_03_smoke_uv_table;
    i = 0;
    offset = 0;
    sprite.uv[0] = uv[2 * effect->image].u;
    sprite.uv[1] = ((const UV *)((unsigned int)uv + effect->image * 16))->v;
    sprite.uv[2] = ((const UV *)((unsigned int)uv + (effect->image * 2 + 1) * 8))->u;
    sprite.uv[3] = ((const UV *)((unsigned int)uv + (effect->image * 2 + 1) * 8))->v;
    sprite.rgba[0] = effect->color[0];
    sprite.rgba[1] = effect->color[1];
    sprite.rgba[2] = effect->color[2];
    sprite.rgba[3] = effect->color[3];

    for (; i < 2; ++i, offset += sizeof(Vector)) {
        float delta, random, tick, adjustment, extent;
        float deltaZ, extentZ, adjustmentZ;
        float yScale;
        Effect *item;
        extent = effect->extent;
        item = (Effect *)((char *)effect + offset);
        random = math_random_float();
        random = 0.05f * random;
        random = 500.0f * random;
        delta = item->drift[0].v[0] + random;
        tick = frame_get_seconds();
        adjustment = delta * tick;
        adjustment = extent * adjustment;
        item->position[0].v[0] += (extent * adjustment) / 512.0f;

        extentZ = effect->extent;
        random = math_random_float();
        random = 0.05f * random;
        random = 500.0f * random;
        deltaZ = item->drift[0].v[2] + random;
        tick = frame_get_seconds();
        adjustmentZ = deltaZ * tick;
        adjustmentZ = extentZ * adjustmentZ;
        item->position[0].v[2] += (extentZ * adjustmentZ) / 512.0f;

        delta = 500.0f * (-0.5f - 0.5f * math_random_float());
        adjustment = delta * frame_get_seconds();
        yScale = 0.3f;
        adjustment = yScale * adjustment;
        item->position[0].v[1] += adjustment;
        item->position[0].v[3] = 1.0f;

        sh3_transfer_quad(&item->position[0], &sprite.center);
        sprite.width = 500.0f * (0.15f + effect->extent / 300.0f);
        sprite.height = 500.0f * (0.15f + effect->extent / 300.0f);
        effect_building_b_03_smoke_draw_puff((const Sprite_327a00 *)&sprite, packet);
    }

    if ((effect->alpha -= 3.75f * frame_get_seconds()) < 0.0f)
        effect->alpha = 0.0f;
    effect->color[3] = (unsigned int)effect->alpha;
    sceVif1PkCloseGifTag(packet);
    if (!((effect->extent += 30.0f * frame_get_seconds()) < 64.0f))
        ++progress->stage;
}

void effect_building_b_03_smoke_draw_puff(const Sprite_327a00 *sprite, unsigned char *volatile *cursor)
{
    TextureQ texture;
    PackedVector first, second;
    PackedVector *later;
    Matrix projection;
    Vector setup, transformed, corner;
    int clip;

    texture.q = 1.0f;
    effect_get_ambient_color(&setup);
    sh3_vu_transform4(&transformed, camera_get_view_matrix(), &sprite->center);
    corner.v[0] = transformed.v[0] - sprite->width / 2.0f;
    corner.v[1] = transformed.v[1] - sprite->height / 2.0f;
    corner.v[2] = transformed.v[2];
    corner.v[3] = 1.0f;
    effect_get_projection_matrix(&projection);
    if (effect_project_point(&first, &clip, camera_get_screen_matrix(), &projection, &corner))
        return;

    corner.v[0] = transformed.v[0] + sprite->width / 2.0f;
    corner.v[1] = transformed.v[1] + sprite->height / 2.0f;
    if (effect_project_point(later = &second, &clip, camera_get_screen_matrix(), &projection, &corner))
        return;

    first.lanes.flags = 0;
    second.lanes.flags = 0;
    first.lanes.z += 480;
    second.lanes.z += 480;

    *(__int128 *)*cursor = 0x56;
    *cursor += 16;
    *(__int128 *)*cursor = sprite->color;
    *cursor += 16;
    *(unsigned long long *)*cursor = sprite->firstUv;
    *cursor += 8;
    /* The packet consumes only the initialized Q lane. */
    *(unsigned long long *)*cursor = texture.word;
    *cursor += 8;
    *(__int128 *)*cursor = first.quad;
    *cursor += 16;
    *(unsigned long long *)*cursor = sprite->secondUv;
    *cursor += 8;
    *(unsigned long long *)*cursor = texture.word;
    *cursor += 8;
    *(__int128 *)*cursor = later->quad;
    *cursor += 16;
}
