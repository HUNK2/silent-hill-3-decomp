/* effect/construct_00_particles: 0x00311a30 to 0x00312120. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/effect/construct_00_particles.h"
#include "game/camera/view_matrix.h"
#include "game/effect/effect_projection.h"
#include "game/main/frame_time.h"

typedef struct Progress Progress;

typedef union { __int128 quad[4]; int words[16]; } Command;
/* Packet handle, word layout, and callee declarations are provisional. */
typedef struct Packet Packet;
typedef union { __int128 whole; unsigned long long halves[2]; } Quadword;
struct Progress {
    unsigned char reserved[56];
    int stage;
};

struct Obj311 {
    char pad0[0x40];
    unsigned char b40[100][4];
    char pad1d0[0x30];
    Vec4 v200[100];
    Vec4 v840[100];
    float f_e80[100];
    int f_1010[100];
    float f_11a0[100];
};
/* Timers and particle lanes are inferred from accesses to the effect buffer. */

typedef union { unsigned long long word[2]; __int128 packed; } Tag;
typedef struct {
    Vector center;
    int rgba[4];
    unsigned int uv[4];
    float width, height;
} Sprite;
typedef struct {
    char prefix[0x40];
    unsigned char color[100][4];
    char pad1d0[0x30];
    Vector position[100], drift[100];
    volatile float age[100];
    volatile int image[100];
    float alpha[100];
} Effect;
typedef struct { unsigned int u, v; } UV;

typedef struct { int x, y, z, flags; } FixedVector;
typedef union { FixedVector lanes; __int128 quad; } PackedVector;
typedef struct {
    Vector center;
    __int128 color;
    unsigned long long firstUv, secondUv;
    float width, height;
} Sprite_312120;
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
extern int effect_create(Command *);
extern void effect_construct_00_particles_init(struct Obj311 *a0, Progress *a1);
extern void effect_construct_00_particles_update(Effect *effect, Progress *progress);
extern void effect_construct_00_particles_draw_puff(const Sprite_312120 *sprite, unsigned char *volatile *cursor);
extern const UV effect_construct_00_particles_uv_table[];
extern Command effect_construct_00_particles_request_template;

void effect_construct_00_particles_add(void)
{
    Command copy=effect_construct_00_particles_request_template;
    copy.words[1]=30;
    copy.words[2]=0;
    copy.words[3]=0;
    copy.words[14]=0;
    effect_create(&copy);
}

int effect_construct_00_particles_begin(void)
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

int effect_construct_00_particles_step(void *object, void *update)
{
    int *output;
    Progress *input;

    input = update;
    output = object;
    switch (input->stage) {
    case 0:
        effect_construct_00_particles_init((struct Obj311 *)output, input);
        /* fall through */
    case 1:
        effect_construct_00_particles_update((Effect *)output, input);
        break;
    case 2:
        *output = 0;
        break;
    }
    return 1;
}

void effect_construct_00_particles_init(struct Obj311 *a0, Progress *a1) {
    int i;
    for (i = 0; i < 100; i++) {
        a0->b40[i][0] = 0x50;
        a0->b40[i][1] = 0x50;
        a0->b40[i][2] = 0x50;
        a0->b40[i][3] = (unsigned char)((math_random_int() % 32) + 16);
        a0->f_11a0[i] = (float)a0->b40[i][3];
        a0->v840[i].x = (math_random_float() - 0.5f) * 100.0f;
        a0->v840[i].y = 0.0f;
        a0->v840[i].z = (math_random_float() - 0.5f) * 250.0f;
        a0->v840[i].w = 0.0f;
        a0->v200[i].x = 19306.5f + a0->v840[i].x;
        a0->v200[i].y = -(math_random_float() * 0.8f * 500.0f);
        a0->v200[i].z = 21829.0f + a0->v840[i].z;
        a0->v200[i].w = 1.0f;
        a0->f_1010[i] = math_random_int() % 8;
        a0->f_e80[i] = (float)(math_random_int() % 8);
    }
    a1->stage++;
}

void effect_construct_00_particles_update(Effect *effect, Progress *progress)
{
    extern void sceVif1PkOpenGifTag(unsigned char *volatile *, __int128);
    extern void sceVif1PkCloseGifTag(unsigned char *volatile *);
    Tag tag;
    Sprite sprite;
    unsigned char *volatile *packet;
    int i, active, scalarOffset, vectorOffset;

    packet = effect_packet_get_current(1);
    tag.word[1] = 0x424210;
    tag.word[0] = 0x6000000000000000ull;
    sceVif1PkOpenGifTag(packet, tag.packed);

    for (i = 0, active = 0, scalarOffset = 0, vectorOffset = 0; i < 100;
         ++i, scalarOffset += 4, vectorOffset += 16) {
        Effect *scalar = (Effect *)((char *)effect + scalarOffset);
        unsigned char *alphaByte = &scalar->color[0][3];
        if (*alphaByte > 0) {
            const UV *uv = effect_construct_00_particles_uv_table;
            Effect *item;
            float random, delta, tick, adjustment;
            float *y, *alpha;
            ++active;
            item = (Effect *)((char *)effect + vectorOffset);

            sprite.uv[0] = ((const UV *)((unsigned int)uv + scalar->image[0] * 16))->u;
            sprite.uv[1] = ((const UV *)((unsigned int)uv + scalar->image[0] * 16))->v;
            sprite.uv[2] = ((const UV *)((unsigned int)uv + (2 * scalar->image[0] + 1) * 8))->u;
            sprite.uv[3] = ((const UV *)((unsigned int)uv + (2 * scalar->image[0] + 1) * 8))->v;
            sprite.rgba[0] = scalar->color[0][0];
            sprite.rgba[1] = scalar->color[0][1];
            sprite.rgba[2] = scalar->color[0][2];
            sprite.rgba[3] = *alphaByte;

            random = math_random_float();
            random = 0.05f * random;
            random = 500.0f * random;
            delta = item->drift[0].v[0] + random;
            item->position[0].v[0] += delta * frame_get_seconds();

            random = math_random_float();
            random = 0.05f * random;
            random = 500.0f * random;
            delta = item->drift[0].v[2] + random;
            item->position[0].v[2] += delta * frame_get_seconds();

            delta = 500.0f * (0.5f - 0.4f * math_random_float());
            tick = frame_get_seconds();
            adjustment = delta * tick;
            y = &item->position[0].v[1];
            if (!((item->position[0].v[1] += adjustment) < 0.0f))
                *y = 0.0f;
            item->position[0].v[3] = 1.0f;
            sh3_copy_quad(&sprite.center, &item->position[0]);

            item = (Effect *)&scalar->age[0];
            sprite.width = 500.0f * (0.15f + scalar->age[0] / 200.0f);
            sprite.height = 500.0f * (0.15f + scalar->age[0] / 200.0f);
            *(float *)item += 30.0f * frame_get_seconds();
            effect_construct_00_particles_draw_puff((const Sprite_312120 *)&sprite, packet);

            tick = frame_get_seconds();
            alpha = &scalar->alpha[0];
            delta = 15.0f * tick;
            if ((scalar->alpha[0] -= delta) < 0.0f)
                *alpha = 0.0f;

            *alphaByte = (unsigned int)*alpha;
        }
    }
    sceVif1PkCloseGifTag(packet);
    if (active == 0)
        ++progress->stage;
}

void effect_construct_00_particles_draw_puff(const Sprite_312120 *sprite, unsigned char *volatile *cursor)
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
