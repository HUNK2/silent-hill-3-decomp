/* effect/fixed_place_smoke: 0x00310ab0 to 0x00311140. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/effect/fixed_place_smoke.h"
#include "game/camera/view_matrix.h"
#include "game/effect/effect_projection.h"
#include "game/main/frame_time.h"

typedef struct Obj Obj;
typedef struct View View;

/* Packet handle, word layout, and callee declarations are provisional. */
typedef struct Packet Packet;
typedef union { __int128 whole; unsigned long long halves[2]; } Quadword;

struct Obj {
    char reserved00[0x40];
    int f40[128];
    unsigned char f240[128][4];
    Vec4 f440[128];
    Vec4 fc40[128];
    unsigned char used[128];
    int f14c0[128];
    float f16c0[128];
};
struct View {
    char pad0[56];
    int visible;
};
/* Inferred particle system and render packet. */

typedef struct {
    int state[16];
    float age[128];
    unsigned char color[128][4];
    float pos[128][4],velocity[128][4];
    unsigned char active[128];
    volatile int frame[128];
    float alpha[128];
} Particles;
typedef struct { Vector pos; int color[4],uv[4]; float w,h; } Sprite;
typedef union { __int128 q; unsigned long long d[2]; } Tag;
typedef struct {int u,v;} UV;

typedef struct { int x, y, z, flags; } FixedVector;
typedef union { FixedVector lanes; __int128 quad; } PackedVector;
typedef struct {
    Vector center;
    __int128 color;
    unsigned long long firstUv, secondUv;
    float width, height;
} Sprite_311140;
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
extern int math_random_int(void);
extern float math_random_float(void);
extern void fixed_place_puffs_init_particle(Obj *obj, int unused, int idx);
extern void fixed_place_puffs_update_particle(Particles *p, View *view, int n);
extern void fixed_place_puffs_draw_sprite(const Sprite_311140 *sprite, unsigned char *volatile *cursor);
extern UV fixed_place_puffs_uv_table[];

int fixed_place_puffs_begin(void)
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

int fixed_place_puffs_step(unsigned int address, View *a1) {
    Obj *a0 = (Obj *)address;
    int j;
    int i;
    if (a1->visible == 0) {
        for (i = 0; i < 128; i++) {
            a0->used[i] = 0;
        }
        for (j = 0; j < 64; j++) {
            int spawned;
        for (i = 0, spawned = 0; i < 128; i++) {
                if (a0->used[i] == 0 && spawned == 0) {
                    fixed_place_puffs_init_particle(a0, (int)a1, i);
                    spawned++;
                } else if (a0->used[i] != 0) {
                    fixed_place_puffs_update_particle((Particles *)a0, a1, i);
                }
            }
        }
        a1->visible = 1;
    } else {
        int index;
        int spawned;
        for (index = 0, spawned = 0; index < 128; index++) {
            if (a0->used[index] == 0 && spawned == 0) {
                fixed_place_puffs_init_particle(a0, (int)a1, index);
                spawned++;
            } else if (a0->used[index] != 0) {
                fixed_place_puffs_update_particle((Particles *)a0, a1, index);
            }
        }
    }
    return 1;
}

void fixed_place_puffs_init_particle(Obj *obj, int unused, int idx) {
    int i;
    obj->f240[idx][0] = 0x80;
    obj->f240[idx][1] = 0x80;
    obj->f240[idx][2] = 0x80;
    obj->f240[idx][3] = 0x20;
    obj->f16c0[idx] = 32.0f;
    for (i = idx; i < idx + 1; i++) {
        obj->f440[i].x = 18777.146484375f;
        obj->f440[i].y = -1072.5875244140625f;
        obj->f440[i].z = 102401.046875f + 500.0f * (0.03f * math_random_float());
        obj->f440[i].w = 1.0f;
        obj->fc40[i].x = (100.0f * (math_random_float() - 0.5f)) / 4.0f;
        obj->fc40[i].y = 0.0f;
        obj->fc40[i].z = -(25.0f * math_random_float());
        obj->fc40[i].w = 0.0f;
    }
    obj->f14c0[idx] = math_random_int() % 8;
    obj->f40[idx] = 0;
    obj->used[idx] = 1;
}

void fixed_place_puffs_update_particle(Particles *p, View *view, int n)
{
    UV *uv;
    Tag tag;
    Sprite s;
    int i;
    void *packet=effect_packet_get_current(1);
    tag.d[1]=0x424210;
    tag.d[0]=0x6000000000000000ULL;
    sceVif1PkOpenGifTag(packet,tag.q);
    uv = fixed_place_puffs_uv_table;
    s.uv[0] = uv[2 * p->frame[n]].u;
    s.uv[1] = ((volatile UV *)((unsigned int)uv + p->frame[n] * 16))->v;
    s.uv[2] = ((volatile UV *)((unsigned int)uv + (p->frame[n] * 2 + 1) * 8))->u;
    s.uv[3] = ((volatile UV *)((unsigned int)uv + (p->frame[n] * 2 + 1) * 8))->v;
    s.color[0]=p->color[n][0];
    s.color[1]=p->color[n][1];
    s.color[2]=p->color[n][2];
    s.color[3]=p->color[n][3];
    for(i=n;i<n+1;i++) {
        p->pos[i][0]+=p->velocity[i][0]*frame_get_seconds();
        p->pos[i][2]+=p->velocity[i][2]*frame_get_seconds();
        p->pos[i][1]+=125.0f*frame_get_seconds();
        p->pos[i][3]=1.0f;
        sh3_transfer_quad(p->pos[i], &s.pos);
        s.w=500.0f*(0.06f+p->age[n]/600.0f);
        s.h=500.0f*(0.06f+p->age[n]/600.0f);
        if(view->visible) fixed_place_puffs_draw_sprite((const Sprite_311140 *)&s,(unsigned char *volatile *)packet);
    }
    p->alpha[n]-=7.5f*frame_get_seconds();
    if(p->alpha[n]<0.0f) p->alpha[n]=0.0f;
    p->color[n][3]=(unsigned int)p->alpha[n];
    sceVif1PkCloseGifTag(packet);
    p->age[n]+=30.0f*frame_get_seconds();
    if(p->age[n]>=128.0f) p->active[n]=0;
}

void fixed_place_puffs_draw_sprite(const Sprite_311140 *sprite, unsigned char *volatile *cursor)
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
