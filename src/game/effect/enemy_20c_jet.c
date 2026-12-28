/* effect/enemy_20c_jet: 0x00312360 to 0x00312b70. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "ps2-helpers/vu-transform-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/effect/enemy_20c_jet.h"
#include "game/camera/view_matrix.h"
#include "game/effect/effect_projection.h"
#include "game/main/frame_time.h"

typedef struct Effect Effect;
typedef struct Progress Progress;

typedef struct {
    int f0;
    int f4;
    int f8;
    int fc;
    __int128 f10;
    __int128 f20;
    float f30;
    int f34;
    int f38;
    int f3c;
} Param;
/* Packet handle, word layout, and callee declarations are provisional. */
typedef struct Packet Packet;
typedef union { __int128 whole; unsigned long long halves[2]; } Quadword;
/* Actor and dispatch fields are inferred from the observed offsets. */
/* Particle layout follows the initialization routine at 00312620. */

typedef struct { char opaque[0x20]; Vector position; } Source;
struct Progress {
    char opaque[16];
    Vector position;
    char reserved20[0x10];
    float angle;
    Source *source;
    int updates;
    int event;
};
struct Effect {
    void *active;
    char reserved04[0x3c];
    Vector position[36];
    Vector dimensions[36];
    Vector previous[36];
    Vector matrix[4];
    unsigned char colors[36][4];
    float age[36];
    int image[36];
    int active_8f0[36];
    float opacity[36];
};
typedef struct {
    Vector pad[4];
    Vector position[36];
    Vector dimensions[36];
    Vector previous[36];
    Vector matrix[4];
    unsigned char colors[36][4];
    int lifetime[36];
    int variation[36];
    int active[36];
    float opacity[36];
} Display_312620;
typedef union { unsigned long long word[2]; __int128 packed; } Tag;
typedef struct {
    Vector center;
    int rgba[4];
    unsigned int uv[4];
    float width, height;
} Sprite;
typedef struct { unsigned int u, v; } UV;

typedef struct { int x, y, z, flags; } FixedVector;
typedef union { FixedVector lanes; __int128 quad; } PackedVector;
typedef struct {
    Vector center;
    __int128 color;
    unsigned long long firstUv, secondUv;
    float width, height;
} Sprite_312b70;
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
extern void math_matrix_rotate_y(Vector *, Vector *, float);
extern int math_random_int(void);
extern void effect_create(Param *);
extern void enemy_20c_jet_init(Effect *display, Progress *request);
extern void enemy_20c_jet_init_particle(Display_312620 *display, const Vector *origin, int i);
extern void enemy_20c_jet_update(Effect *effect, Progress *progress);
extern void enemy_20c_jet_draw_sprite(const Sprite_312b70 *sprite, unsigned char *volatile *cursor);
extern const UV enemy_20c_jet_sprite_uv_table[];
extern const Vector enemy_20c_jet_nozzle_offset;
extern int enemy_20c_jet_active_flags[];
extern int enemy_20c_jet_active_flags[];
extern Param enemy_20c_jet_request_template;

void enemy_20c_jet_start(char *arg0, int arg1, float f12) {
    Param p = enemy_20c_jet_request_template;
    p.f34 = (int)arg0;
    p.f30 = f12;
    p.f4 = 0x1F;
    p.f8 = 0;
    p.fc = 0;
    p.f38 = 0;
    p.f3c = arg1;
    effect_create(&p);
    enemy_20c_jet_active_flags[arg1] = 0;
}

void enemy_20c_jet_set_active(int i,int x) { enemy_20c_jet_active_flags[i]=x; }

 int enemy_20c_jet_is_active(int i) { return enemy_20c_jet_active_flags[i]; }

int enemy_20c_jet_begin(void)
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

int enemy_20c_jet_step(Effect *output, Progress *state)
{
    unsigned int outputAddress = (unsigned int)output;
    sh3_copy_quad(&state->position, &state->source->position);
    switch (state->updates) {
    case 0:
        enemy_20c_jet_init(((Effect *)outputAddress), state);
    case 1:
        enemy_20c_jet_update(((Effect *)outputAddress), state);
        break;
    case 2:
        ((Effect *)outputAddress)->active = 0;
        break;
    }
    return 1;
}

void enemy_20c_jet_init(Effect *display, Progress *request)
{
    int i;
    Vector *matrix = display->matrix;

    sh3_vu_identity4(matrix);
    math_matrix_rotate_y(matrix, matrix, request->angle);
    for (i = 0; i < 36; ++i) {
        display->colors[i][0] = 64;
        display->colors[i][1] = 32;
        display->colors[i][2] = 16;
        display->active_8f0[i] = 0;
        enemy_20c_jet_init_particle((Display_312620 *)display, &request->position, i);
    }
    display->active_8f0[0] = 1;
    ++request->updates;
}

void enemy_20c_jet_init_particle(Display_312620 *display, const Vector *origin, int i)
{
    Vector offset;
    const Vector *basis;
    Vector *matrix;
    Vector *result;
    unsigned int alpha;
    float w = 1.0f;

    display->colors[i][3] = 36;
    alpha = ((volatile unsigned char *)display->colors[i])[3];
    display->opacity[i] = (float)alpha;
    display->dimensions[i].v[0] = 0.0f;
    display->dimensions[i].v[1] = 1250.0f;
    display->dimensions[i].v[2] = 1750.0f;
    display->dimensions[i].v[3] = w;
    sh3_transfer_quad(&display->dimensions[i], &display->previous[i]);
    basis = &enemy_20c_jet_nozzle_offset;
    matrix = display->matrix;
    result = &offset;
    sh3_transform_vector(basis, matrix, result);
    display->position[i].v[0] = origin->v[0] + offset.v[0];
    display->position[i].v[1] = origin->v[1] + offset.v[1];
    display->position[i].v[2] = origin->v[2] + offset.v[2];
    display->position[i].v[3] = w;
    display->variation[i] = math_random_int() % 8;
    display->lifetime[i] = 0;
}

void enemy_20c_jet_update(Effect *effect, Progress *progress)
{
    extern void sceVif1PkOpenGifTag(unsigned char *volatile *, __int128);
    extern void sceVif1PkCloseGifTag(unsigned char *volatile *);
    Tag tag;
    Vector velocity;
    Sprite sprite;
    unsigned char *volatile *packet;
    int i, spawned, count, scalarOffset, vectorOffset;

    packet = effect_packet_get_current(1);
    tag.word[1] = 0x424210;
    tag.word[0] = 0x6000000000000000ull;
    sceVif1PkOpenGifTag(packet, tag.packed);

    for (i = 0, spawned = 0, count = 0, scalarOffset = 0, vectorOffset = 0;
         i < 36; ++i, scalarOffset += 4, vectorOffset += 16) {
        Effect *scalar = (Effect *)((char *)effect + scalarOffset);
        int *active = &scalar->active_8f0[0];
        if (scalar->active_8f0[0] == 0) {
            if (!spawned && enemy_20c_jet_is_active(progress->event) == 1) {
                enemy_20c_jet_init_particle((Display_312620 *)effect, &progress->position, i);
                spawned = 1;
                *active = 1;
            }
        } else {
            const UV *uv;
            Effect *item;
            volatile float *age;
            unsigned char *alphaByte;
            float *opacity;
            float fade, updated;
            Vector *matrix, *local, *direction;
            item = (Effect *)((char *)effect + vectorOffset);
            matrix = effect->matrix;
            local = &item->dimensions[0];
            alphaByte = &scalar->colors[0][3];
            direction = &velocity;
            ++count;
            uv = enemy_20c_jet_sprite_uv_table;

            sprite.uv[0] = uv[2 * scalar->image[0]].u;
            sprite.uv[1] = ((const UV *)((unsigned int)uv + scalar->image[0] * 16))->v;
            sprite.uv[2] = ((const UV *)((unsigned int)uv + (2 * scalar->image[0] + 1) * 8))->u;
            sprite.uv[3] = ((const UV *)((unsigned int)uv + (2 * scalar->image[0] + 1) * 8))->v;
            sprite.rgba[0] = scalar->colors[0][0];
            sprite.rgba[1] = scalar->colors[0][1];
            sprite.rgba[2] = scalar->colors[0][2];
            sprite.rgba[3] = *alphaByte;

            sh3_transform_vector(local, matrix, direction);
            item->position[0].v[0] += velocity.v[0] * frame_get_seconds() / 1.5f;
            item->position[0].v[1] += velocity.v[1] * frame_get_seconds() / 2.0f;
            item->position[0].v[2] += velocity.v[2] * frame_get_seconds() / 1.5f;
            item->position[0].v[3] = 1.0f;
            sh3_copy_quad(&sprite.center, &item->position[0]);

            item->dimensions[0].v[0] -= item->previous[0].v[0] * frame_get_seconds();
            item->dimensions[0].v[1] -= 3.0f * (item->previous[0].v[1] * frame_get_seconds());
            item->dimensions[0].v[2] -= 2.0f * (item->previous[0].v[2] * frame_get_seconds());

            age = &scalar->age[0];
            sprite.width = 500.0f * (0.15f + *age / 20.0f);
            sprite.height = 500.0f * (0.15f + *age / 20.0f);
            enemy_20c_jet_draw_sprite((const Sprite_312b70 *)&sprite, packet);

            *age += 30.0f * frame_get_seconds();
            fade = 30.0f * frame_get_seconds();
            opacity = &scalar->opacity[0];
            updated = scalar->opacity[0] - fade;
            scalar->opacity[0] = updated;
            if (updated < 0.0f)
                *opacity = 0.0f;
            *alphaByte = (unsigned int)*opacity;
            if (*alphaByte == 0)
                *active = 0;
        }
    }
    sceVif1PkCloseGifTag(packet);
    if (count == 0)
        enemy_20c_jet_set_active(progress->event, 0);
}

void enemy_20c_jet_draw_sprite(const Sprite_312b70 *sprite, unsigned char *volatile *cursor)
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
