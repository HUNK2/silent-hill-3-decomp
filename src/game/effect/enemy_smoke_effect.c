/* effect/enemy_smoke_effect: 0x00303900 to 0x00304120. The grouping is likely. */

#include "effect_request.h"
#include "vector.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/vu-components-v1.h"
#include "ps2-helpers/vu-transform-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/effect/enemy_smoke_effect.h"
#include "game/camera/view_matrix.h"
#include "game/effect/effect_projection.h"
#include "game/main/frame_time.h"

typedef struct Owner Owner;


/* Packet handle, word layout, and callee declarations are provisional. */
typedef struct Packet Packet;
typedef union { __int128 whole; unsigned long long halves[2]; } Quadword;

struct Owner {
    char reserved00[0x10];
    Vec4 position;
    char pad20[16];
    float yaw;
    int pad34;
    int issued;
};
typedef struct {
    char unk[0x40]; int tick; char pad44[12]; unsigned char state[4];
    char pad54[44]; Vec4 points[16]; int variant; float initial, limit;
} Effect;
typedef Vector MatrixView[4];
typedef union { unsigned long long w[2]; __int128 bits; } Tag;
typedef struct { int u,v; } UV;
typedef struct {
    Vector center;
    int color[4];
    UV first,second;
    float width,height;
} Sprite;
typedef struct {
    char pad00[0x40]; float tick;
    char pad44[12]; unsigned char color[4]; char pad54[44];
    Vector points[16];
    volatile int variant;
    float previous,limit;
} Effect_303c40;
typedef struct {
    char pad00[0x10]; Vector position; char pad20[0x18]; int counter;
} Owner_303c40;

typedef struct { int x, y, z, flags; } FixedVector;
typedef union { FixedVector lanes; __int128 quad; } PackedVector;
typedef struct {
    Vector center;
    __int128 color;
    unsigned long long firstUv, secondUv;
    float width, height;
} Sprite_304120;
typedef union {
    float q;
    unsigned long long word;
    __int128 aligned;
} TextureQ;

extern void sceVif1PkOpenGifTag(void *, __int128);
extern void sceVif1PkCloseGifTag(void *);
extern void sceVif1PkAddGsAD(Packet *packet, int reg, unsigned long long value);
extern void *effect_packet_get_current(int);
extern Packet *effect_packet_open(int first, int second, int third);
extern int effect_project_point(PackedVector *, int *, const Matrix *, const Matrix *, const Vector *);
extern int effect_get_ambient_color(Vector *);
extern void math_matrix_rotate_y(void *, void *, float);
extern int math_random_int(void);
extern float math_random_float(void);
extern float math_normalize_angle(float);
extern int effect_create(EffectRequest *);
extern void bhr_red_puffs_init(Effect *effect, Owner *owner);
extern void bhr_red_puffs_update(Effect_303c40 *effect,Owner_303c40 *owner);
extern void bhr_red_puffs_draw_sprite(const Sprite_304120 *sprite, unsigned char *volatile *cursor);
extern const UV bhr_red_puffs_uv_table[];
extern EffectRequest bhr_red_puffs_request_template;
extern float OVL_01f6f540(void);

/* The vector source and request member are 16-byte aligned. */
void bhr_red_puffs_start(const Vector *position, float angle)
{
    EffectRequest request = bhr_red_puffs_request_template;
    request.effect_class = 0x1a;
    request.object_id = 0;
    request.id_output = 0;
    sh3_copy_quad(&request.position, position);
    request.intensity = angle;
    request.variant = 0;
    effect_create(&request);
}

int bhr_red_puffs_begin(void)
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

int bhr_red_puffs_step(void *object, void *update)
{
    int *output;
    Owner *input;

    input = update;
    output = object;
    switch (input->issued) {
    case 0:
        bhr_red_puffs_init((Effect *)output, input);
        /* fall through */
    case 1:
        bhr_red_puffs_update((Effect_303c40 *)output, (Owner_303c40 *)input);
        break;
    case 2:
        *output = 0;
        break;
    }
    return 1;
}

void bhr_red_puffs_init(Effect *effect, Owner *owner)
{
    Vec4 matrix[4], sample;
    int i;
    effect->state[0]=24;
    effect->state[1]=0;
    effect->state[2]=0;
    effect->state[3]=64;
    effect->limit=64.0f;
    sh3_vu_identity4(matrix);
    math_matrix_rotate_y(matrix,matrix,1.5707963267948966f+owner->yaw);
    for (i=0; i<16; ++i) {
        sample.x=1000.0f*(math_random_float()-0.5f);
        sample.y=500.0f*(math_random_float()/7.0f);
        sample.z=500.0f*(math_random_float()-0.5f);
        sh3_transform_vector(&sample,matrix,&effect->points[i]);
        effect->points[i].x+=owner->position.x;
        effect->points[i].z+=owner->position.z;
        effect->points[i].w=1.0f;
        effect->variant=math_random_int()%8;
    }
    effect->tick=0;
    effect->initial=OVL_01f6f540();
    ++owner->issued;
}

static inline const UV *corner(const UV *table,int index)
{
    return table+index;
}
void bhr_red_puffs_update(Effect_303c40 *effect,Owner_303c40 *owner)
{
    int i;
    void *packet;
    Tag tag;
    Vector origin,delta;
    MatrixView rotation;
    Sprite sprite;
    float angle,rate;
    packet=effect_packet_get_current(1);
    tag.w[1]=0x00424210;
    tag.w[0]=0x6000000000000000ULL;
    sceVif1PkOpenGifTag(packet,tag.bits);
    sprite.first.u=corner(bhr_red_puffs_uv_table,2*effect->variant+4)->u;
    sprite.first.v=corner(bhr_red_puffs_uv_table,2*effect->variant+4)->v;
    sprite.second.u=corner(bhr_red_puffs_uv_table,2*effect->variant+5)->u;
    sprite.second.v=corner(bhr_red_puffs_uv_table,2*effect->variant+5)->v;
    sprite.color[0]=effect->color[0];
    sprite.color[1]=effect->color[1];
    sprite.color[2]=effect->color[2];
    sprite.color[3]=effect->color[3];
    angle=math_normalize_angle(OVL_01f6f540()-effect->previous);
    sh3_vu_identity4(rotation);
    math_matrix_rotate_y(rotation,rotation,angle/4.0f);
    effect->previous=OVL_01f6f540();
    origin.v[0]=20000.0f;
    origin.v[1]=0.0f;
    origin.v[2]=-100000.0f;
    origin.v[3]=1.0f;
    for (i=0;i<16;++i) {
        sh3_vec_sub(&effect->points[i],&origin,&delta);
        sh3_transform_vector(&delta,rotation,&delta);
        sh3_vec_add(&origin,&delta,&effect->points[i]);
        rate=500.0f*(-0.2f-0.5f*math_random_float());
        effect->points[i].v[1]+=rate*frame_get_seconds();
        effect->points[i].v[3]=1.0f;
        sh3_copy_quad(&sprite.center,&effect->points[i]);
        if (!(effect->points[i].v[0]<=owner->position.v[0])) {
            rate=500.0f*(0.1f+0.1f*math_random_float());
            effect->points[i].v[0]+=rate*frame_get_seconds();
        } else {
            rate=500.0f*(0.1f+0.1f*math_random_float());
            effect->points[i].v[0]-=rate*frame_get_seconds();
        }
        if (!(effect->points[i].v[2]<=owner->position.v[2])) {
            rate=500.0f*(0.1f+0.1f*math_random_float());
            effect->points[i].v[2]+=rate*frame_get_seconds();
        } else {
            rate=500.0f*(0.1f+0.1f*math_random_float());
            effect->points[i].v[2]-=rate*frame_get_seconds();
        }
        sprite.width=500.0f*(0.1f+effect->tick/40.0f);
        sprite.height=500.0f*(0.1f+effect->tick/40.0f);
        bhr_red_puffs_draw_sprite((const Sprite_304120 *)&sprite,(unsigned char *volatile *)packet);
    }
    effect->limit-=60.0f*frame_get_seconds();
    if (effect->limit<0.0f)
        effect->limit=0.0f;
    effect->color[3]=(unsigned)effect->limit;
    sceVif1PkCloseGifTag(packet);
    if (!((effect->tick+=30.0f*frame_get_seconds())<32.0f))
        ++owner->counter;
}

void bhr_red_puffs_draw_sprite(const Sprite_304120 *sprite, unsigned char *volatile *cursor)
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
