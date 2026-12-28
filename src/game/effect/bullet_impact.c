/* effect/bullet_impact: 0x001f1400 to 0x001f2390. The grouping is likely. */

#include "effect_request.h"
#include "vector.h"
#include "ps2-helpers/ee-integer-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/vu-scale-v1.h"
#include "ps2-helpers/vu-transform-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/effect/bullet_impact.h"
#include "game/camera/view_matrix.h"
#include "game/effect/effect_projection.h"
#include "game/lighting/environment_light.h"
#include "game/main/frame_time.h"
#include "game/map/room_lookup.h"

typedef struct Source Source;
typedef union QuadView QuadView;

/* Inferred particle and sprite fields. */

/* Packet handle, word layout, and callee declarations are provisional. */
typedef struct Packet Packet;
typedef union { __int128 whole; unsigned long long halves[2]; } Quadword;
/* Phase zero selects setup and falls through to the current update. */
struct Source {
    char reserved00[0x20];
    Vector orientation;
    unsigned char pad30[8];
    int state;
    int mode;
};
typedef struct {
    unsigned char initial[0x40];
    Vector points[8];
    Vector startPoints[8];
    int frame;
    unsigned char pad144[12];
    unsigned char color[4];
    unsigned char pad154[12];
    Vector axes[4];
    unsigned char pad1a0[0x20];
    Vector offset[1];
    unsigned char accent[4];
    int variant;
    int mode;
    float opacity;
    float accentOpacity;
} Effect;
typedef struct { unsigned u, v; } UV;
typedef struct {
    Vector origin;
    int color[4];
    UV uv[2];
    float width, height;
} Sprite;
typedef struct {
    char unused00[0x40];
    Vector particle[8];
    Vector velocity[8];
    float age;
    char unused144[0xc];
    unsigned char color[4];
    char unused154[0xc];
    Vector matrix[4];
    char unused1a0[0x20];
    Vector secondary[1];
    unsigned char tint[4];
    int variant;
    int reflected;
    float opacity, secondaryOpacity;
} Effect_1f1c10;
typedef struct {
    char unused00[0x10];
    Vector offset;
    char unused20[0x18];
    int status;
} Anchor;
typedef union { __int128 quad; unsigned long long halves[2]; } Tag;
union QuadView {
    __int128 whole;
    int word[4];
    struct { int x; int y; int z; int alpha; } vertex;
    float coordinate[4];
};
typedef union {
    __int128 alignment;
    long long raw;
    float q;
} TexCoord;
typedef struct {
    QuadView origin, color;
    long long uv[2];
} Sprite_1f21e0;
typedef struct {
    unsigned char *volatile cursor;
} Packet_1f21e0;
typedef struct {
    QuadView origin, color;
    long long uv[2];
    float width, height;
} Sprite_1f2390;

extern void sceVif1PkOpenGifTag(Packet *packet, __int128 word);
extern void sceVif1PkCloseGifTag(Packet *packet);
extern void sceVif1PkAddGsAD(Packet *packet, int reg, unsigned long long value);
extern Packet *effect_packet_get_current(int);
extern Packet *effect_packet_open(int first, int second, int third);
extern int effect_project_point(QuadView *, float *, const QuadView *, const QuadView *, const QuadView *);
extern int effect_get_ambient_color(QuadView *);
extern void math_matrix_rotate_x(Vector *, const Vector *, float);
extern void math_matrix_rotate_y(Vector *, const Vector *, float);
extern void math_matrix_rotate_z(Vector *, const Vector *, float);
extern int math_random_int(void);
extern float math_random_float(void);
extern float camera_vector_to_angles(Vector *, const Vector *);
extern int effect_create(EffectRequest *);
extern void effect_bullet_impact_init_gray(Effect *effect, Source *source);
extern void effect_bullet_impact_init_blue(Effect *effect, Source *source);
extern void effect_bullet_impact_draw_fragment(const Sprite_1f21e0 *sprite, Packet_1f21e0 *packet);
extern void effect_bullet_impact_draw_puff(const Sprite_1f2390 *sprite, unsigned char *volatile *cursor);
extern const UV effect_bullet_impact_uv_table[];
extern unsigned int event_flags_704;
extern EffectRequest effect_bullet_impact_request_template;

void effect_request_bullet_impact(const Vector *origin, const Vector *direction, int index)
{
    EffectRequest request = effect_bullet_impact_request_template;
    Vector normal;

    request.effect_class = 25;
    request.object_id = 0;
    request.id_output = 0;
    sh3_copy_quad(&request.position, origin);
    sh3_vu_normalize3(&normal, direction);
    normal.v[0] *= -1.0f;
    normal.v[1] *= -1.0f;
    normal.v[2] *= -1.0f;
    sh3_copy_quad(&request.direction, &normal);
    request.index = index;
    request.variant = 0;
    effect_create(&request);
}

int effect_bullet_impact_begin(void)
{
    Packet *packet = effect_packet_open(2, 4, 0);
    Quadword tag;
    if (map_get_room() == 0xcd)
        packet = effect_packet_get_current(1);
    tag.halves[1] = 0xe;
    tag.halves[0] = 0x1000000000000000ULL;
    sceVif1PkOpenGifTag(packet, tag.whole);
    sceVif1PkAddGsAD(packet, 0x42, 0x8000000044ULL);
    sceVif1PkAddGsAD(packet, 0x47, 0x70003ULL);
    sceVif1PkCloseGifTag(packet);
    return 1;
}

int effect_bullet_impact_step(void *object, void *update)
{
    int *output;
    Source *input;

    input = update;
    output = object;
    switch (input->state) {
    case 0:
        if (input->mode == 0)
            effect_bullet_impact_init_gray((Effect *)output, input);
        else
            effect_bullet_impact_init_blue((Effect *)output, input);
        /* fall through */
    case 1:
        effect_bullet_impact_update((void *)output, (void *)input);
        break;
    case 2:
        *output = 0;
        break;
    }
    return 1;
}

void effect_bullet_impact_init_gray(Effect *effect, Source *source)
{
    Vector angles;
    Vector matrix[4];
    int i;
    camera_vector_to_angles(&angles, &source->orientation);
    angles.v[1] += 3.1415927f;
    sh3_vu_identity4(matrix);
    math_matrix_rotate_z(effect->axes, matrix, angles.v[2]);
    math_matrix_rotate_y(effect->axes, effect->axes, angles.v[1]);
    math_matrix_rotate_x(effect->axes, effect->axes, angles.v[0]);

    effect->color[0] = 128;
    effect->color[1] = 128;
    effect->color[2] = 128;
    effect->color[3] = 128;
    effect->opacity = (unsigned int)effect->color[3];

    for (i = 0; i < 8; ++i) {
        effect->points[i].v[0] = 50.0f * (math_random_float() - 0.5f);
        effect->points[i].v[1] = 50.0f * (math_random_float() - 0.5f);
        effect->points[i].v[2] = 100.0f * math_random_float();
        effect->points[i].v[3] = 1.0f;
        sh3_copy_quad(&effect->startPoints[i], &effect->points[i]);
    }

    effect->accent[0] = 96;
    effect->accent[1] = 96;
    effect->accent[2] = 96;
    effect->accent[3] = math_random_int() % 8 + 33;
    effect->accentOpacity = (unsigned int)effect->accent[3];

    for (i = 0; i < 1; ++i) {
        effect->offset[i].v[0] = 100.0f * (math_random_float() - 0.5f);
        effect->offset[i].v[1] = 100.0f * (math_random_float() - 0.5f);
        effect->offset[i].v[2] = 0.0f;
        effect->offset[i].v[3] = 1.0f;
        effect->variant = math_random_int() % 8;
    }

    if (map_get_room() == 205 && ((event_flags_704 >> 11) & 1) == 0 &&
        ((event_flags_704 >> 12) & 1) == 1) {
        effect->mode = 0;
    } else {
        effect->mode = map_is_mirror_room(0);
    }
    effect->frame = 0;
    ++source->state;
}

void effect_bullet_impact_init_blue(Effect *effect, Source *source)
{
    Vector angles;
    Vector matrix[4];
    int i;
    camera_vector_to_angles(&angles, &source->orientation);
    angles.v[1] += 3.1415927f;
    sh3_vu_identity4(matrix);
    math_matrix_rotate_z(effect->axes, matrix, angles.v[2]);
    math_matrix_rotate_y(effect->axes, effect->axes, angles.v[1]);
    math_matrix_rotate_x(effect->axes, effect->axes, angles.v[0]);

    effect->color[0] = 48;
    effect->color[1] = 48;
    effect->color[2] = 128;
    effect->color[3] = 128;
    effect->opacity = (unsigned int)effect->color[3];

    for (i = 0; i < 8; ++i) {
        effect->points[i].v[0] = 50.0f * (math_random_float() - 0.5f);
        effect->points[i].v[1] = 50.0f * (math_random_float() - 0.5f);
        effect->points[i].v[2] = 100.0f * math_random_float();
        effect->points[i].v[3] = 1.0f;
        sh3_copy_quad(&effect->startPoints[i], &effect->points[i]);
    }

    effect->accent[0] = 0;
    effect->accent[1] = 0;
    effect->accent[2] = 1;
    effect->accent[3] = math_random_int() % 8 + 33;
    effect->accentOpacity = (unsigned int)effect->accent[3];

    for (i = 0; i < 1; ++i) {
        effect->offset[i].v[0] = 100.0f * (math_random_float() - 0.5f);
        effect->offset[i].v[1] = 100.0f * (math_random_float() - 0.5f);
        effect->offset[i].v[2] = 0.0f;
        effect->offset[i].v[3] = 1.0f;
        effect->variant = math_random_int() % 8;
    }

    if (map_get_room() == 205 && ((event_flags_704 >> 11) & 1) == 0 &&
        ((event_flags_704 >> 12) & 1) == 1) {
        effect->mode = 0;
    } else {
        effect->mode = map_is_mirror_room(0);
    }
    effect->frame = 0;
    ++source->state;
}

static inline const UV *frame_corner(const Effect_1f1c10 *effect, int corner)
{
    return &effect_bullet_impact_uv_table[2 * effect->variant + corner];
}
void effect_bullet_impact_update(void *self, void *context)
{
    int i;
    int j;
    Anchor *anchor = context;
    Effect_1f1c10 *effect = self;
    Packet *packet;
    Tag tag;
    Vector point;
    Sprite sprite;

    packet = effect_packet_get_current(2);
    if (map_get_room() == 0xcd)
        packet = effect_packet_get_current(1);
    tag.halves[1] = 0x00424210;
    tag.halves[0] = 0x6000000000000000ULL;
    sceVif1PkOpenGifTag(packet, tag.quad);

    if (effect->age < 0.27f) {
        sprite.uv[0].u = effect_bullet_impact_uv_table[0].u;
        sprite.uv[0].v = effect_bullet_impact_uv_table[0].v;
        sprite.uv[1].u = effect_bullet_impact_uv_table[3].u;
        sprite.uv[1].v = effect_bullet_impact_uv_table[3].v;
        for (i = 0; i < 8; ++i) {
            sh3_scale_xyzw(&effect->velocity[i], &point, 6.0f * frame_get_seconds());
            sh3_vu_add4(&effect->particle[i], &effect->particle[i], &point);
            sh3_transform_vector(&effect->particle[i], effect->matrix, &point);
            point.v[0] += anchor->offset.v[0];
            point.v[1] += anchor->offset.v[1] + 30.0f * (500.0f * (0.25f * effect->age)) * frame_get_seconds();
            point.v[2] += anchor->offset.v[2];
            point.v[3] = 1.0f;
            sh3_copy_quad(&sprite.origin, &point);
            sprite.color[0] = effect->color[0];
            sprite.color[1] = effect->color[1];
            sprite.color[2] = effect->color[2];
            sprite.color[3] = effect->color[3];
            effect_bullet_impact_draw_fragment((const Sprite_1f21e0 *)&sprite, (Packet_1f21e0 *)packet);
            if (effect->reflected) {
                map_mirror_position(&sprite.origin, &sprite.origin);
                effect_bullet_impact_draw_fragment((const Sprite_1f21e0 *)&sprite, (Packet_1f21e0 *)packet);
            }
        }
        effect->opacity -= 300.0f * frame_get_seconds();
        if (effect->opacity < 0.0f)
            effect->opacity = 0.0f;
        effect->color[3] = effect->opacity;
    }

    sprite.uv[0].u = frame_corner(effect, 4)->u;
    sprite.uv[0].v = frame_corner(effect, 4)->v;
    sprite.uv[1].u = frame_corner(effect, 5)->u;
    sprite.uv[1].v = frame_corner(effect, 5)->v;
    sprite.color[0] = effect->tint[0];
    sprite.color[1] = effect->tint[1];
    sprite.color[2] = effect->tint[2];
    sprite.color[3] = effect->tint[3];
    for (j = 0; j < 1; ++j) {
        sh3_transform_vector(&effect->secondary[j], effect->matrix, &point);
        point.v[0] += anchor->offset.v[0];
        point.v[1] += anchor->offset.v[1];
        point.v[2] += anchor->offset.v[2];
        point.v[3] = 1.0f;
        sh3_copy_quad(&sprite.origin, &point);
        sprite.width = 500.0f * (0.1f + effect->age);
        sprite.height = 500.0f * (0.1f + effect->age);
        effect_bullet_impact_draw_puff((const Sprite_1f2390 *)&sprite, (unsigned char *volatile *)packet);
        if (effect->reflected) {
            map_mirror_position(&sprite.origin, &sprite.origin);
            effect_bullet_impact_draw_puff((const Sprite_1f2390 *)&sprite, (unsigned char *volatile *)packet);
        }
        effect->secondary[j].v[1] += 149.99998474121094f * frame_get_seconds();
    }

    effect->tint[3] -= 60.0f * frame_get_seconds();
    effect->secondaryOpacity -= 60.0f * frame_get_seconds();
    if (effect->secondaryOpacity < 0.0f)
        effect->secondaryOpacity = 0.0f;
    effect->tint[3] = effect->secondaryOpacity;
    sceVif1PkCloseGifTag(packet);
    effect->age += frame_get_seconds();
    if (!(effect->age < 0.54f))
        ++anchor->status;
}

static inline void write_quad(Packet_1f21e0 *packet, __int128 value)
{
    *(__int128 *)packet->cursor = value;
    packet->cursor += sizeof(__int128);
}
static inline void write_word_pair(Packet_1f21e0 *packet, long long value)
{
    *(long long *)packet->cursor = value;
    packet->cursor += sizeof(long long);
}
static inline void translate_position(volatile int *right, int *rightY, int x, volatile int *left, int amount)
{
    right[0] = x + amount;
    *rightY = left[1] + amount;
}
void effect_bullet_impact_draw_fragment(const Sprite_1f21e0 *sprite, Packet_1f21e0 *packet)
{
    TexCoord texture;
    QuadView start, end;
    register volatile int *endPointer;
    register volatile int *depthPointer;
    QuadView view[4];
    float scale;
    register int upper;
    register int lower;
    register int alpha;
    int packedAlpha;
    int x;

    texture.q = 1.0f;
    effect_get_clip_matrix(view);
    if (effect_project_point(&start, &scale, camera_get_world_screen_matrix(), view, &sprite->origin) != 0)
        return;

    {
        float base = environment_get_fog_offset();
        alpha = (int)(base + scale * environment_get_fog_scale());
        lower = 0;
        upper = 255;
    }
    alpha = sh3_int_clamp(alpha, lower, upper);
    x = start.word[0];

    alpha &= 255;
    packedAlpha = alpha << 4;
    translate_position(endPointer = end.word, &end.word[1], x, start.word, 50);
    depthPointer = &start.word[2];
    *depthPointer += 496;
    end.word[2] = *depthPointer;
    start.word[3] = packedAlpha;
    end.word[3] = packedAlpha;

    write_quad(packet, 0x76);
    write_quad(packet, sprite->color.whole);
    write_word_pair(packet, sprite->uv[0]);
    write_word_pair(packet, texture.raw);
    write_quad(packet, start.whole);
    write_word_pair(packet, sprite->uv[1]);
    write_word_pair(packet, texture.raw);
    write_quad(packet, *(volatile __int128 *)endPointer);
}

static inline void write_quad_1f2390(unsigned char *volatile *cursor, __int128 value)
{
    *(__int128 *)(*cursor) = value;
    (*cursor) += sizeof(__int128);
}
static inline void write_word_pair_1f2390(unsigned char *volatile *cursor, long long value)
{
    *(long long *)(*cursor) = value;
    (*cursor) += sizeof(long long);
}
void effect_bullet_impact_draw_puff(const Sprite_1f2390 *sprite, unsigned char *volatile *cursor)
{
    TexCoord texture;
    QuadView start, end;
    QuadView view[4], initial, center, corner;
    float scale;
    register QuadView *endPointer;
    register int upper;
    register int lower;
    register int alpha;
    int packedAlpha;

    texture.q = 1.0f;
    effect_get_ambient_color(&initial);
    sh3_vu_transform4(&center, camera_get_view_matrix(), sprite);

    {
        corner.coordinate[0] = center.coordinate[0] - sprite->width / 2.0f;
        corner.coordinate[1] = center.coordinate[1] - sprite->height / 2.0f;
        corner.coordinate[2] = center.coordinate[2];
        corner.coordinate[3] = 1.0f;
        effect_get_projection_matrix(view);
        if (effect_project_point(&start, &scale, camera_get_screen_matrix(), view, &corner))
            return;

        corner.coordinate[0] = center.coordinate[0] + sprite->width / 2.0f;
        corner.coordinate[1] = center.coordinate[1] + sprite->height / 2.0f;
        if (effect_project_point(endPointer = &end, &scale, camera_get_screen_matrix(), view, &corner))
            return;
    }

    {
        float base = environment_get_fog_offset();
        alpha = (int)(base + scale * environment_get_fog_scale());
        lower = 0;
        upper = 255;
    }
    alpha = sh3_int_clamp(alpha, lower, upper);
    packedAlpha = (alpha & 255) << 4;
    start.vertex.alpha = packedAlpha;
    end.vertex.alpha = packedAlpha;
    start.vertex.z += 4080;
    end.vertex.z += 4080;

    write_quad_1f2390(cursor, 0x76);
    write_quad_1f2390(cursor, sprite->color.whole);
    write_word_pair_1f2390(cursor, sprite->uv[0]);
    write_word_pair_1f2390(cursor, texture.raw);
    write_quad_1f2390(cursor, start.whole);
    write_word_pair_1f2390(cursor, sprite->uv[1]);
    write_word_pair_1f2390(cursor, texture.raw);
    write_quad_1f2390(cursor, endPointer->whole);
}
