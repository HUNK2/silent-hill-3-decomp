/* effect/water_surface_29ac70: 0x0029ac70 to 0x0029f310. The grouping is likely. */

#include "basic.h"
#include "vector.h"
#include "game/effect/water_surface_29ac70.h"
#include "game/cutscene/cutscene_play.h"
#include "game/effect/player_water_reflection.h"
#include "game/graphics/gs_display.h"
#include "game/main/frame_time.h"
#include "game/map/room_lookup.h"
#include "game/model/character_texture_layer.h"
#include "game/stage/scene_environment.h"

typedef struct Obj Obj;
typedef union Packet2 Packet2;

typedef struct S29ad10 {
    char pad00[0x10];
    unsigned char f10;
    char pad11[0xf];
    char f20[0x10];
    char f30[0x40];
    char f70[0x40];
    char fb0[0x50];
    float f100;
    char pad104[0xc];
    char f110[0x10];
} S29ad10;
typedef struct {
    short f0;
    unsigned char pad2[0x2];
    float f4;
    float f8;
    float fc;
    float f10;
    unsigned char pad14[0xc];
} Box;
typedef struct {
    int end;
    float step, x0, z0, x1, z1;
    short dx, dz;
} Segment;
typedef struct Entry {
    short type;
    short mode;
    float f4;
    unsigned char pad8[4];
    float fc;
    unsigned char pad10[0x1C];
} Entry;
typedef struct { float minX, minZ, maxX, maxZ; } Rectangle_29e5e0;
typedef struct {
    float x0;
    float z0;
    float x1;
    float z1;
} Rect;
struct Obj {
    float min_x;
    float min_z;
    float max_x;
    float max_z;
    float level;
    float reflected_wall_top_height;
    float character_fade_depth;
    float f1c;
    int fades_characters;
    Segment *wall_segments;
    int spawn_rect_count;
    Rect rects[1];
    char reserved3c[0x20];
    int sink_rect_count;
    Rectangle_29e5e0 rects_60[1];
    char reserved70[0x24];
    int flow_vectors;
    Box *flow_cells;
    Entry *surface_features;
};
typedef struct {
    char pad[0xc];
    unsigned short id;
    unsigned short value;
} Item;
typedef struct {
    int pad0;
    float minX;
    float minY;
    float maxX;
    float maxY;
    unsigned char idx[9];
} Grid;
typedef struct {
    char pad0[0x90];
    float flow_scale;
    float (*flow_vectors)[2];
} Mesh;
/* Packet cursor and two aligned transfers. */
typedef struct { __int128 *cursor; } Packet;

/* The footer contains two 64-bit words and advances the packet cursor. water_surface_draw_mask_plane uses separate integer and floating argument banks, so declaration order is provisional. */

typedef unsigned long u64_long;
typedef struct {
    u64_long d0, d8, d10, d18, d20, d28, d30, d38;
    int w40, w44, w48, w4c;
    int w50, w54, w58, w5c;
    int w60, w64, w68, w6c;
    int w70, w74, w78, w7c;
    int w80, w84, w88, w8c;
} S29b580;
/* Build the GIF packet header, then patch its emitted quadword count. */

typedef union {
    u64 words[12];
    unsigned int halves[24];
} Header;
/* Clip two quads against a transformed plane, then emit projected vertices.
   Geometry and packet fields inferred. The second argument is unused. */
typedef union { __int128 quad; float f[4]; int i[4]; } Vec_29b7a0;
typedef struct { Vec_29b7a0 data, pos, extra; } Vertex;
typedef struct {
    unsigned long long d[8];
    unsigned int w[20];
} Pkt9ba;
/* Strip projection. Texture and vertex fields inferred. */
/* Strip projection. Depth bias and vertex fields inferred. */
union Packet2 {
    unsigned int u[4];
    float f[4];
    unsigned long long q[2];
};
typedef struct { float step, x0,y0,z0, x1,y1,z1, dx,dz; } Edge;
typedef struct { float data[4], matrix[16], extra[16], camera[20], time; } Context;
typedef struct { float radius, opacity; } Band;
/* The planar fields and radius are inferred from their use in the coordinate bounds. */
typedef struct { float x, y, z; char pad[0x8c]; float radius; } Region;
typedef struct { float data[4], matrix[16]; } Context_29d550;

typedef union { Vector vectors[2]; float f[8]; } Pair;
/* Randomized effects around a center. Angular and size roles inferred. */
typedef struct {
    unsigned char kind;
    float angle, scale;
    int frame, flags;
    float age;
    int unused[2];
    float pos[4], corner[4];
} Particle;
typedef struct { Particle particles[200]; int count; } Effect;
typedef struct { char data[0xb0]; float pos[4]; } Center;
typedef struct {
    short end, reserved;
    float minX, minZ, maxX, maxZ;
    unsigned char extra[12];
} Rectangle;
typedef struct { unsigned char fields[0x98]; const Rectangle *flow_cells; } State;
struct Vec2 {
    float x;
    float z;
};
struct Item29E {
    char pad0[0xc];
    int f0c;
    float f10;
    float f14;
    char pad18[0x8];
    float f20;
    float f24;
    float f28;
    char pad2c[0x14];
};
struct ObjA29E {
    struct Item29E items[0xc8];
    int count;
};
struct ObjC29E {
    char pad0[0x90];
    char f90;
    char pad91[0x4f];
    float fe0;
};
typedef struct {
    unsigned char data[64];
} Record;
typedef struct {
    Record entries[200];
    int count;
} Records;
/* Inferred projected decal. All four corners must pass the clip tests. */
typedef struct {
    unsigned char type, fields[15];
    float brightness,time,data[2],center[4],axis[4];
} Decal;
typedef struct { float work[4],projection[16]; } View;
typedef union {
    unsigned long long tag[2];
    unsigned words[4];
    float stq[4];
    int xyz[4];
} QuadView;

#define PROJECT(x,z,dst) do { \
    world[0]=(x); world[1]=d->center[1]; world[2]=(z); \
    sceVu0ApplyMatrix(screen,view->projection,world); \
    if(screen[3]<200.0f || screen[2]<=0.0f) return out; \
    sceVu0ScaleVectorXYZ(screen,screen,1.0f/screen[3]); \
    if(screen[0]<500.0f || screen[0]>3596.0f || \
       screen[1]<500.0f || screen[1]>3596.0f) return out; \
    sceVu0FTOI4Vector(dst,screen); \
} while(0)
#define RECT(x,y,x2,y2) do { \
    u0=(x)/1024.0f; v0=(y)/1024.0f; \
    u1=(x2)/1024.0f; v1=(y2)/1024.0f; \
} while(0)
#define EMIT(i,u,v,xyzIn,flags) do { \
    out[i].stq[0]=(u); out[i].stq[1]=(v); out[i].stq[2]=1.0f; \
    out[(i)+1].xyz[0]=(xyzIn)[0]; out[(i)+1].xyz[1]=(xyzIn)[1]; \
    out[(i)+1].xyz[2]=(xyzIn)[2]; out[(i)+1].xyz[3]=(flags); \
} while(0)

extern int abs(int);
extern unsigned char rand(void);
extern unsigned char rand(void);
extern void sceVu0ApplyMatrix(void *, float *, void *);
extern void sceVu0CopyVector(float *,float *);
extern void sceVu0FTOI4Vector(void *, void *);
extern void sceVu0ScaleVectorXYZ(void *, void *, float);
extern int character_list_active(Item **);
extern void *effect_packet_get_current(int);
extern void *effect_packet_open(int, int, int);
extern int game_data_is_extra_new_game(void);
extern float math_sin(float);
extern float math_cos(float);
extern float math_random_float(void);
extern void camera_get_position(char *);
extern void flashlight_get_shown_lamp(float *,float *);
extern void *texture_layer_set_enabled_by_id(unsigned short, unsigned short, int);
extern Box *water_find_flow_cell(int *out, Obj *area, Box *hint, float x, float y);
extern void water_interpolate_flow(float *out, Grid *g, Mesh *m, float x, float y);
extern Obj *water_find_area(Obj **boxes, Vec3 *pos);
extern char *water_surface_clear_mask(S29b580 *a0);
extern unsigned char *water_surface_draw_mask_plane(Header *header, float height, void *unused, float *matrix);
extern Vec_29b7a0 *water_surface_get_mask_vertices(Vec_29b7a0 *out, void *unused, float *matrix, float height);
extern unsigned int *water_surface_reset_mask_depth(Pkt9ba *a0);
extern void water_surface_draw_light_spot(float *surface, Context *ctx);
extern void water_surface_draw_walls(Obj *s, Context *ctx);
extern Packet2 *water_surface_draw_wall_reflection(float *left, float *right, float *normal, Obj *s, Context *ctx, Packet2 *out);
extern Packet2 *water_surface_draw_wall_ripple(float *origin, float *dir, Context *ctx, Packet2 *out);
extern void water_surface_draw_features(Obj *arg0, int arg1);
extern int water_surface_is_in_view_range(const Region *region, float x, float z);
extern Packet2 *water_surface_draw_edge_shade(Edge *edge, Context_29d550 *ctx, Packet2 *out);
extern Packet2 *water_surface_draw_edge_reflection(Edge *e, Context *ctx, Packet2 *out);
extern Packet2 *water_surface_draw_reflection_row(Edge *e, float *ground, Context *ctx, Packet2 *out);
extern void water_debris_init(Effect *effect, void *area, Center *center);
extern int water_debris_is_on_water(State *state, float x, float z);
extern void water_debris_update(struct ObjA29E *a0, Obj *a1, struct ObjC29E *a2);
extern int water_debris_is_in_sink(const float *point, const Obj *bounds);
extern void water_debris_respawn(Vec3 *arg0, Obj *arg1);
extern void water_debris_draw(Records *records, View *view);
extern QuadView *water_debris_draw_piece(Decal *d,View *view,QuadView *out);
extern void effect_get_flashlight(void *);
extern int effect_calc_light_at_point(float *, void *, void *);
extern int math_plane_slice_solid(Vec_29b7a0 *,int,Vertex *,int,Vec_29b7a0 *);
extern float water_fourth_area_flow_scale;
extern unsigned char water_area_list[];
extern char water_area_list_alt[];
extern Vertex water_mask_view_solid[];
extern Vec_29b7a0 water_mask_plane_point;
extern float water_light_spot_size;
extern int water_light_spot_color_extra_new_game[];
extern int water_light_spot_color[];
extern Band water_light_spot_rings[];
extern float water_wall_normal[];
extern Pair water_reflection_row_end_template;
extern float water_reflection_elapsed_seconds;
extern Obj *volatile water_current_area;
extern int water_current_area_alt;

/* Signature provisional. */ void player_action_effects_hook_empty(int unused1, int unused2, int unused3) {  }

 void water_set_flow_scale(float x) { water_fourth_area_flow_scale=x; }

int water_get_current_ambient(void)
{
    int uVar1;

    if (water_current_area_alt == 0) {
        uVar1 = 0;
    }
    else {
        uVar1 = *(int *)(water_current_area_alt + 0x1c);
    }
    return uVar1;
}

int water_get_flow_at(float *outX, float *outY, float x, float y)
{
    float out[2];
    int result = (int)water_find_flow_cell((int *)out, ((void *)water_current_area_alt), 0, x, y);
    *outX = out[0];
    *outY = out[1];
    return result;
}

int water_surface_step(S29ad10 *a0) {
    Obj *s1, *previous;
    float time;

    switch (a0->f10) {
    case 0:
        water_surface_clear_area((int *)&water_current_area);
        a0->f10++;
        break;
    }
    water_surface_add_frame_packet();
    scene_get_world_screen_matrix(a0->f30);
    scene_get_view_matrix(a0->f70);
    effect_get_flashlight(a0->fb0);
    camera_get_position(a0->f20);
    time = a0->f100;
    time += (5.0f / 6.0f) * frame_get_seconds();
    if (!(time <= 1.0f))
        time -= 1.0f;
    a0->f100 = time;
    s1 = water_find_area((Obj **)water_area_list_alt, (Vec3 *)a0->f20);
    if (s1 == 0) {
        water_current_area = 0;
        return 1;
    }
    if (s1->fades_characters != 0) {
        water_surface_fade_characters(s1->level, s1->character_fade_depth);
    }
    previous = water_current_area;
    if (s1 != previous) {
        water_current_area = s1;
        water_debris_init((Effect *)a0->f110, water_current_area, (Center *)a0->f20);
    } else {
        water_surface_draw_mask((int)a0->f30, (int)a0->f70, previous->level);
        water_surface_disable_depth_write();
        water_surface_draw_walls(water_current_area, (Context *)a0->f20);
        water_surface_draw_features(water_current_area, (int)a0->f20);
        water_debris_update((struct ObjA29E *)a0->f110, water_current_area, (struct ObjC29E *)a0->f20);
        water_debris_draw((Records *)a0->f110, (View *)a0->f20);
    }
    water_surface_draw_reflection((int)a0->fb0);
    water_surface_draw_light_spot((float *)water_current_area, (Context *)a0->f20);
    water_surface_disable_depth_write();
    return 1;
}

/* Signature provisional. */ void water_surface_clear_area(int *p) { p[0] = 0; }

static inline void drawSpan(float aspect, unsigned int id, unsigned short value,
                            float start, float end, float maximum)
{
    texture_layer_start_fade(id, value, start, end, maximum, aspect);
}
void water_surface_fade_characters(float start, float length)
{
    Item *list[32];
    int i;
    int count = character_list_active(list);
    int offset;

    if ((i = 0) < count) {
        offset = 0;
        do {
            Item *item = *(Item **)((char *)list + offset);
            unsigned int id = item->id;
            switch (id) {
            case 0x208:
                texture_layer_set_enabled_by_id((unsigned short)id, item->value, 0);
                break;
            default: {
                float aspect;
                float end = start;
                end += length;
                drawSpan(aspect = 3.0f, id, item->value, start, end, 128.0f);
                break;
            }
            }
            ++i;
            offset += sizeof(*list);
        } while (i < count);
    }
}

Box *water_find_flow_cell(int *out, Obj *area, Box *hint, float x, float y) {
    Box *b;
    if (area == 0 || area->flow_vectors == 0) {
        out[1] = 0;
        out[0] = 0;
        return 0;
    }
    if (hint != 0) {
        if (x >= hint->f4 && x <= hint->fc && y >= hint->f8 && y <= hint->f10) {
            water_interpolate_flow((float *)out, (Grid *)hint, (Mesh *)area, x, y);
            return hint;
        }
    }
    b = area->flow_cells;
    goto condition;
next:
    {
        float lower = b->f4;
        float upper = b->fc;
        if (!(x < lower) && x <= upper && !(y < b->f8) && y <= b->f10) {
            water_interpolate_flow((float *)out, (Grid *)b, (Mesh *)area, x, y);
            return b;
        }
        b++;
    }
condition:
    if (b->f0 == 0)
        goto next;
    out[1] = 0;
    out[0] = 0;
    return 0;
}

void water_interpolate_flow(float *out, Grid *g, Mesh *m, float x, float y) {
    float u;
    float v;
    float b, a;
    register float tu;
    register float tv;
    float *p00;
    float *p10;
    float *p01;
    float *p11;

    u = (x - g->minX) / (g->maxX - g->minX);
    v = (y - g->minY) / (g->maxY - g->minY);
    if (u < 0.5f) {
        tu = 2.0f * u;
        if (v < 0.5f) {
            tv = 2.0f * v;
            p00 = m->flow_vectors[g->idx[3]];
            p10 = m->flow_vectors[g->idx[4]];
            p01 = m->flow_vectors[g->idx[6]];
            p11 = m->flow_vectors[g->idx[7]];
        } else {
            tv = 2.0f * (v - 0.5f);
            p00 = m->flow_vectors[g->idx[0]];
            p10 = m->flow_vectors[g->idx[1]];
            p01 = m->flow_vectors[g->idx[3]];
            p11 = m->flow_vectors[g->idx[4]];
        }
    } else {
        tu = 2.0f * (u - 0.5f);
        if (v < 0.5f) {
            tv = 2.0f * v;
            p00 = m->flow_vectors[g->idx[4]];
            p10 = m->flow_vectors[g->idx[5]];
            p01 = m->flow_vectors[g->idx[7]];
            p11 = m->flow_vectors[g->idx[8]];
        } else {
            tv = 2.0f * (v - 0.5f);
            p00 = m->flow_vectors[g->idx[1]];
            p10 = m->flow_vectors[g->idx[2]];
            p01 = m->flow_vectors[g->idx[4]];
            p11 = m->flow_vectors[g->idx[5]];
        }
    }
    a = 1.0f - tu;
    b = 1.0f - tv;
    out[0] = (a * p01[0] + tu * p11[0]) * b + (a * p00[0] + tu * p10[0]) * tv;
    out[0] *= m->flow_scale;
    out[1] = (a * p00[1] + tu * p10[1]) * tv + (a * p01[1] + tu * p11[1]) * b;
    out[1] *= m->flow_scale;
}

void water_surface_add_frame_packet(void)
{
    Packet *packet = effect_packet_get_current(1);
    __int128 *dest = packet->cursor;
    const __int128 *src = gs_display_get_frame_packet();
    dest[0] = src[0];
    dest[1] = src[1];
    packet->cursor = dest + 2;
}

void water_surface_draw_reflection(int arg0)
{
    float fVar1;
    __int128 auStack_50[5];

    fVar1 = (float)frame_get_seconds();
    water_reflection_elapsed_seconds = water_reflection_elapsed_seconds + fVar1;
    effect_get_flashlight(auStack_50);
    player_water_reflection_draw((void *)(arg0 + 0x20), *(float *)(arg0 + 8), water_reflection_elapsed_seconds);
}

void water_surface_disable_depth_write(void) {
    int *s0 = effect_packet_get_current(1);
    unsigned long long *s1 = (unsigned long long *)*s0;
    s1[0] = 0x2000000000008001ULL;
    s1[1] = 0x0eeeeeeeULL;
    s1[2] = (unsigned long long)(long long)gs_display_get_zbuf_page() | (1ULL << 32) | 0x0a000000ULL;
    s1[3] = 0x4eULL;
    s1[4] = 0x70000ULL;
    s1[5] = 0x47ULL;
    *s0 = (int)(s1 + 6);
}

void *water_get_surface_height(char *arg0)
{
    int iVar1;
    int lVar2;

    lVar2 = (int)water_find_area((Obj **)((int)water_area_list),(Vec3 *)arg0);
    if (lVar2 == 0) {
        iVar1 = 0;
    }
    else {
        iVar1 = (int)lVar2 + 0x10;
    }
    return (void *)iVar1;
}

Obj *water_find_area(Obj **boxes, Vec3 *pos) {
    int i;
    Obj *b;

    for (i = 0; (b = boxes[i]) != 0; i++) {
        if (pos->x >= b->min_x && pos->z >= b->min_z && pos->x < b->max_x && pos->z < b->max_z) {
            return b;
        }
    }
    return 0;
}

void water_surface_draw_mask(int a, int b, float amount)
{
    u64 **cursor = effect_packet_get_current(1);
    u64 *packet = (unsigned long long *)water_surface_clear_mask((S29b580 *)(*cursor));
    packet = (unsigned long long *)water_surface_draw_mask_plane((Header *)packet, amount, (void *)a, (float *)b);
    packet = (unsigned long long *)water_surface_reset_mask_depth((Pkt9ba *)packet);
    packet[0] = 0x70000;
    packet[1] = 0x47;
    *cursor = packet + 2;
}

char *water_surface_clear_mask(S29b580 *a0) {
    a0->d0 = 0x8026400000000001UL;
    a0->d8 = 0x44441eeeUL;
    a0->d10 = 0x30000UL;
    a0->d18 = 0x47;
    a0->d20 = (u64_long)gs_display_get_zbuf_page() | 0x10a000000UL;
    a0->d28 = 0x4e;
    a0->d30 = 0x48;
    a0->d38 = 0x42;
    a0->w48 = 0; a0->w44 = 0; a0->w40 = 0; a0->w4c = 0;
    a0->w50 = 0x6bc0; a0->w54 = 0x6fc0; a0->w58 = 0; a0->w5c = 0x8800;
    a0->w60 = 0x9440; a0->w64 = 0x6fc0; a0->w68 = 0; a0->w6c = 0x8800;
    a0->w70 = 0x6bc0; a0->w74 = 0x9040; a0->w78 = 0; a0->w7c = 0x800;
    a0->w80 = 0x9440; a0->w84 = 0x9040; a0->w88 = 0; a0->w8c = 0x800;
    return (char *)a0 + 0x90;
}

unsigned char *water_surface_draw_mask_plane(Header *header, float height, void *unused, float *matrix)
{
    unsigned int *count;
    unsigned char *start;

    header->words[0] = 0x4000000000000001ULL;
    header->words[1] = 0x1eee;
    header->words[2] = 0x70000;
    header->words[3] = 0x47;
    header->words[4] = (long long)gs_display_get_zbuf_page() | 0x0a000000;
    header->words[5] = 0x4e;
    header->words[6] = 0x2000000064ULL;
    header->words[7] = 0x42;

    header->halves[18] = 0;
    header->halves[17] = 0;
    header->halves[16] = 0;
    header->halves[19] = 0x80;
    header->words[10] = 0x1026c00000000000ULL;
    header->words[11] = 4;
    count = &header->halves[20];
    header = (Header *)(unsigned char *)water_surface_get_mask_vertices((Vec_29b7a0 *)(start = (unsigned char *)(header + 1)), unused, matrix, height);
    *count = ((unsigned char *)header - start) / 16;
    return (unsigned char *)header;
}

Vec_29b7a0 *water_surface_get_mask_vertices(Vec_29b7a0 *out, void *unused, float *matrix, float height)
{
    float m[16];
    Vec_29b7a0 clip[12], plane, origin, point, v;
    float x, y;
    int n, i, j;
    scene_get_screen_matrix(m);
    x = m[11] * (0.55f * scene_get_screen_width()) / m[0];
    y = m[11] * (0.55f * scene_get_screen_height()) / m[5];
    for (i = 0; i < 8; i += 4) {
        Vertex *q = water_mask_view_solid + i;
        float z, dx, dy;
        if (i < 4) z = 100.0f; else z = 6000.0f;
        dx = z*x; dy = z*y;
        q[0].pos.f[0] = -dx; q[0].pos.f[1] = -dy;
        q[1].pos.f[0] = dx; q[1].pos.f[1] = -dy;
        q[2].pos.f[0] = dx; q[2].pos.f[1] = dy;
        q[3].pos.f[0] = -dx; q[3].pos.f[1] = dy;
        q[0].pos.f[2] = q[1].pos.f[2] = q[2].pos.f[2] = q[3].pos.f[2] = z;
        q[0].pos.f[3] = q[1].pos.f[3] = q[2].pos.f[3] = q[3].pos.f[3] = 1.0f;
    }
    plane.f[0] = -matrix[4];
    plane.f[1] = -matrix[5];
    plane.f[2] = -matrix[6];
    origin = water_mask_plane_point;
    origin.f[1] = height;
    sceVu0ApplyMatrix(&point,matrix,&origin);
    plane.f[3] = -(plane.f[0]*point.f[0] + plane.f[1]*point.f[1] + plane.f[2]*point.f[2]);
    n = math_plane_slice_solid(clip,12,water_mask_view_solid,8,&plane);
    for (j = 0; j < n; ++j) {
        sceVu0ApplyMatrix(&v,m,&clip[j]);
        sceVu0ScaleVectorXYZ(&v,&v,1.0f / v.f[3]);
        sceVu0FTOI4Vector(out,&v);
        if (j < 2) out->i[3] = 0x8800;
        else out->i[3] = 0x800;
        ++out;
    }
    return out;
}

unsigned int *water_surface_reset_mask_depth(Pkt9ba *a0) {
    a0->d[0] = 0x8026400000000001ULL;
    a0->d[1] = 0x44441eeeULL;
    a0->d[2] = 0x3c000ULL;
    a0->d[3] = 0x47ULL;
    a0->d[4] = (unsigned long long)(long long)gs_display_get_zbuf_page() | 0x0a000000ULL;
    a0->d[5] = 0x4eULL;
    a0->d[6] = 0x48ULL;
    a0->d[7] = 0x42ULL;
    a0->w[2] = 0;
    a0->w[1] = 0;
    a0->w[0] = 0;
    a0->w[3] = 0;
    a0->w[4] = 0x6bc0;
    a0->w[5] = 0x6fc0;
    a0->w[6] = 0x20;
    a0->w[7] = 0x8800;
    a0->w[8] = 0x9440;
    a0->w[9] = 0x6fc0;
    a0->w[10] = 0x20;
    a0->w[11] = 0x8800;
    a0->w[12] = 0x6bc0;
    a0->w[13] = 0x9040;
    a0->w[14] = 0x20;
    a0->w[15] = 0x800;
    a0->w[16] = 0x9440;
    a0->w[17] = 0x9040;
    a0->w[18] = 0x20;
    a0->w[19] = 0x800;
    return &a0->w[20];
}

void water_surface_draw_light_spot(float *surface, Context *ctx)
{
    Packet2 *out;
    int flags, j;
    int k;
    Packet2 **cursor = effect_packet_get_current(1);
    float eye[4], dir[4], center[2][2], p[4], v[4];
    float scale, angle, delta;
    int i;
    out = *cursor;
    if (ctx->camera[4] == 0.0f) return;
    {
        int scene = cutscene_get_id();
        int room = map_get_room();
        if (scene == 81) return;
        if (room == 87) return;
    }
    flashlight_get_shown_lamp(eye,dir);
    delta = eye[1] - surface[4];
    if (delta < -850.0f) {
        scale = 1.0f - (-0.0008f) * (delta - (-850.0f));
        if (scale < 0.6f) scale = 0.6f;
    } else if (delta > 0.0f) scale = 0.5f;
    else scale = 1.0f;
    out[0].q[0] = 0x3000000000000001ULL;
    out[0].q[1] = 0xeeeeeeeeULL;
    out[1].q[0] = 0x1ff001fffULL;
    out[1].q[1] = 8;
    out[2].q[0] = 0x44;
    out[2].q[1] = 0x42;
    out[3].q[0] = 0x50002;
    out[3].q[1] = 0x47;
    out[4].q[0] = 0x202640000000804eULL;
    out[4].q[1] = 0x41;
    out += 5;
    for (i = 0; i < 3; ++i) {
        Band *pair;
        float a,b;
        pair = water_light_spot_rings + i;
        a = water_light_spot_size * (0.3f + 0.5f * water_light_spot_rings[i].radius);
        center[0][0] = eye[0] + dir[0] * a;
        center[0][1] = eye[2] + dir[2] * a;
        b = water_light_spot_size * (0.3f + 0.5f * water_light_spot_rings[i+1].radius);
        center[1][0] = eye[0] + dir[0] * b;
        center[1][1] = eye[2] + dir[2] * b;
        k = 0;
        flags = 6;
        for (; k < 13; ++k) {
            for (j = 0; j < 2; ++j, flags <<= 1) {
                Band *band = &pair[j];
                int *color = game_data_is_extra_new_game() ? water_light_spot_color_extra_new_game : water_light_spot_color;
                out[0].u[0] = color[0];
                out[0].u[1] = color[1];
                out[0].u[2] = color[2];
                out[0].u[3] = scale * (color[3] * band->opacity);
                if (k == 12) angle = 0.0f;
                else angle = 0.5235987901687622f * k;
                p[0] = center[j][0] + water_light_spot_size * band->radius * math_sin(angle);
                p[1] = surface[4];
                p[2] = center[j][1] + water_light_spot_size * band->radius * math_cos(angle);
                p[3] = 1.0f;
                sceVu0ApplyMatrix(v,ctx->matrix,p);
                if (v[3] < 200.0f || v[2] <= 0.0f) flags |= 1;
                sceVu0ScaleVectorXYZ(v,v,1.0f/v[3]);
                if (v[0] < 500.0f || v[0] > 3596.0f || v[1] < 500.0f || v[1] > 3596.0f) flags |= 1;
                sceVu0FTOI4Vector(out+1,v);
                if (flags & 7) out[1].u[3] = 0x8800;
                else out[1].u[3] = 0x800;
                out += 2;
            }
        }
    }
    *cursor = out;
}

void water_surface_draw_walls(Obj *s, Context *ctx)
{
    Segment *edge;
    int count;
    Packet2 *out;
    int length, j;
    Packet2 **cursor = effect_packet_open(1,8,1);
    Packet2 *tag;
    float a[4], b[4], point[2];
    out = *cursor;
    out[0].q[0] = 0x3000000000000001ULL;
    out[0].q[1] = 0xeeeeeeeeULL;
    out[1].q[0] = 0x1ff001fffULL;
    out[1].q[1] = 8;
    out[2].q[0] = 0x44;
    out[2].q[1] = 0x42;
    out[3].q[0] = 0x50002;
    out[3].q[1] = 0x47;
    tag = out + 4;
    out[4].q[0] = 0x302e400000008000ULL;
    out[4].q[1] = 0x421;
    out += 5;
    count = 0;
    for (edge = s->wall_segments; !edge->end; ++edge) {
        length = water_surface_clip_wall(point,(float *)edge,(float *)ctx);
        if (!length) continue;
        water_wall_normal[0] = edge->dx;
        water_wall_normal[2] = edge->dz;
        a[0] = b[0] = point[0];
        a[1] = b[1] = s->level;
        a[2] = b[2] = point[1];
        a[3] = b[3] = 1.0f;
        for (j = 0; j < length; ++j) {
            Packet2 *next;
            if (edge->x0 == edge->x1) {
                a[2] = b[2];
                b[2] += edge->step;
            } else if (edge->z0 == edge->z1) {
                a[0] = b[0];
                b[0] += edge->step;
            }
            next = water_surface_draw_wall_reflection(a,b,water_wall_normal,s,ctx,out);
            if (next != out) count += 6;
            out = next;
        }
        a[0] = b[0] = point[0];
        a[2] = b[2] = point[1];
        a[1] = b[1] = s->level;
        a[3] = b[3] = 1.0f;
        for (j = 0; j < length; ++j) {
            Packet2 *next;
            if (edge->x0 == edge->x1) {
                a[2] = b[2];
                b[2] += edge->step;
            } else if (edge->z0 == edge->z1) {
                a[0] = b[0];
                b[0] += edge->step;
            }
            next = water_surface_draw_wall_ripple(a,water_wall_normal,ctx,out);
            if (next != out) count += 6;
            out = next;
        }
    }
    tag->u[0] |= count;
    *cursor = out;
}

/* Tentative geometry types. Input segments must be axis aligned. */
int water_surface_clip_wall(float *out, float *line, float *view)
{
    float r = view[38];
    int index;
    float hi, lo, dist, start, end;
    if (line[2] == line[4]) {
        hi = line[3] - view[2];
        lo = line[5] - view[2];
        dist = line[2] - view[0];
    } else if (line[3] == line[5]) {
        hi = line[2] - view[0];
        lo = line[4] - view[0];
        dist = line[3] - view[2];
    }
    if (dist <= -r || dist >= r) return 0;
    if (hi < -r) return 0;
    if (hi > r) {
        end = r;
        if (lo > r) return 0;
        if (lo < -r) start = -r;
        else start = lo;
    } else {
        end = hi;
        if (lo > r) return 0;
        if (lo < -r) start = -r;
        else start = lo;
    }
    if (line[2] == line[4]) {
        out[0] = line[2];
        index = (int)((start + view[2] - line[5]) / line[1]);
        out[1] = line[5] + index * line[1];
        return (int)((end + view[2] - out[1] + 0.9f * line[1]) / line[1]);
    } else {
        out[1] = line[3];
        index = (int)((start + view[0] - line[4]) / line[1]);
        out[0] = line[4] + index * line[1];
        return (int)((end + view[0] - out[0] + 0.9f * line[1]) / line[1]);
    }
}

/* SH3_RODATA 0x003c6610 */
/* SH3_RODATA 0x003c6630 */
/* SH3_RODATA 0x003c6650 */
/* SH3_RODATA 0x003c6670 */
Packet2 *water_surface_draw_wall_reflection(float *left, float *right, float *normal, Obj *s, Context *ctx, Packet2 *out)
{
    Packet2 vertices[6];
    float ends[2][4], p[4], v[4];
    int i, al, ar, bl, br;
    float *a = ends[0], *b;
    float waveA,waveB,noiseA,noiseB,shiftA,shiftB,amount;
    sceVu0CopyVector(a,left);
    b = ends[1];
    sceVu0CopyVector(b,right);
    a[1] = ((float *)ends)[5] = s->level;
    al = effect_calc_light_at_point(a,normal,ctx->camera);
    ar = effect_calc_light_at_point(b,normal,ctx->camera);
    a[1] = ((float *)ends)[5] = s->reflected_wall_top_height;
    bl = effect_calc_light_at_point(a,normal,ctx->camera);
    br = effect_calc_light_at_point(b,normal,ctx->camera);
    if (!(br | (bl | (al | ar)))) return out;
    noiseA = water_get_wave_phase(left[0],left[2]);
    noiseB = water_get_wave_phase(right[0],right[2]);
    waveA = water_get_wave_sine(ctx->time + noiseA);
    waveB = water_get_wave_sine(ctx->time + noiseB);
    shiftA = water_get_wave_cosine(ctx->time + noiseA);
    shiftB = water_get_wave_cosine(ctx->time + noiseB);
    for (i = 0; i < 6; ++i) {
        amount = (1.0f/6.0f) * (s->level - s->reflected_wall_top_height);
        switch (i) {
        case 0: default:
            sceVu0CopyVector(p,left);
            p[1] += -20.0f + (-15.0f) * waveA;
            break;
        case 1:
            sceVu0CopyVector(p,right);
            p[1] += -20.0f + (-15.0f) * waveB;
            break;
        case 2:
            sceVu0CopyVector(p,left);
            p[1] += 15.0f * waveA;
            break;
        case 3:
            sceVu0CopyVector(p,right);
            p[1] += 15.0f * waveB;
            break;
        case 4:
            sceVu0CopyVector(p,left);
            p[1] = 2.0f * s->level - s->reflected_wall_top_height + amount * shiftA;
            break;
        case 5:
            sceVu0CopyVector(p,right);
            p[1] = 2.0f * s->level - s->reflected_wall_top_height + amount * shiftB;
            break;
        }
        sceVu0ApplyMatrix(v,ctx->matrix,p);
        if (v[3] < 200.0f || v[2] <= 0.0f) return out;
        sceVu0ScaleVectorXYZ(v,v,1.0f/v[3]);
        v[2] *= 1.003f;
        if (v[0] < 500.0f || v[0] > 3596.0f || v[1] < 500.0f || v[1] > 3596.0f) return out;
        sceVu0FTOI4Vector(&vertices[i],v);
    }
    for (i = 0; i < 6; ++i) {
        switch (i) {
        case 0: default:
            out[0].u[0] = out[0].u[1] = out[0].u[2] = 0.7f * (0.5f * (al + bl));
            out[0].u[3] = 70;
            break;
        case 1:
            out[0].u[0] = out[0].u[1] = out[0].u[2] = 0.7f * (0.5f * (ar + br));
            out[0].u[3] = 70;
            break;
        case 2:
            out[0].u[0] = out[0].u[1] = out[0].u[2] = 0.7f * al;
            out[0].u[3] = 100;
            break;
        case 3:
            out[0].u[0] = out[0].u[1] = out[0].u[2] = 0.7f * ar;
            out[0].u[3] = 100;
            break;
        case 4:
            out[0].u[0] = out[0].u[1] = out[0].u[2] = 0.7f * bl;
            out[0].u[3] = 45;
            break;
        case 5:
            out[0].u[0] = out[0].u[1] = out[0].u[2] = 0.7f * br;
            out[0].u[3] = 45;
            break;
        }
        switch (i) {
        case 0: default:
            out[1].f[0] = 149.0f / 1024.0f;
            out[1].f[1] = 131.0f / 1024.0f;
            break;
        case 1:
            out[1].f[0] = 235.0f / 1024.0f;
            out[1].f[1] = 131.0f / 1024.0f;
            break;
        case 2:
            out[1].f[0] = 149.0f / 1024.0f;
            out[1].f[1] = 153.0f / 1024.0f;
            break;
        case 3:
            out[1].f[0] = 235.0f / 1024.0f;
            out[1].f[1] = 153.0f / 1024.0f;
            break;
        case 4:
            out[1].f[0] = 149.0f / 1024.0f;
            out[1].f[1] = 255.0f / 1024.0f;
            break;
        case 5:
            out[1].f[0] = 235.0f / 1024.0f;
            out[1].f[1] = 255.0f / 1024.0f;
            break;
        }
        out[1].f[2] = 1.0f;
        out[2].u[0] = vertices[i].u[0];
        out[2].u[1] = vertices[i].u[1];
        out[2].u[2] = vertices[i].u[2];
        switch (i) {
        case 0: case 1: out[2].u[3] = 0x8800; break;
        case 2: case 3: case 4: case 5: out[2].u[3] = 0x800; break;
        }
        out += 3;
    }
    return out;
}

/* SH3_RODATA 0x003c6690 */
/* SH3_RODATA 0x003c66b0 */
Packet2 *water_surface_draw_wall_ripple(float *origin, float *dir, Context *ctx, Packet2 *out)
{
    Packet2 vertices[6];
    float p[4], v[4];
    float x,z,wx,wz,dx,dz,phase;
    float noise = water_get_wave_phase(origin[0],origin[2]);
    float shift = 200.0f * (noise - 0.5f);
    int i;
    x = origin[0] + shift * dir[2];
    z = origin[2] + shift * dir[0];
    phase = noise + ctx->time;
    if (phase > 1.0f) phase -= 1.0f;
    wx = 0.5f * (300.0f * dir[2]) * (1.0f + phase);
    wz = 0.5f * (-300.0f * dir[0]) * (1.0f + phase);
    dx = 500.0f * dir[0] * phase;
    dz = 500.0f * dir[2] * phase;
    for (i = 0; i < 6; ++i) {
        p[1] = origin[1];
        p[3] = 1.0f;
        switch (i) {
        case 0: default: p[0] = x + wx; p[2] = z + wz; break;
        case 1: p[0] = dx + (x + wx); p[2] = dz + (z + wz); break;
        case 2: p[0] = x; p[2] = z; break;
        case 3: p[0] = x + dx; p[2] = z + dz; break;
        case 4: p[0] = x - wx; p[2] = z - wz; break;
        case 5: p[0] = dx + (x - wx); p[2] = dz + (z - wz); break;
        }
        sceVu0ApplyMatrix(v,ctx->matrix,p);
        if (v[3] < 200.0f || v[2] <= 0.0f) return out;
        sceVu0ScaleVectorXYZ(v,v,1.0f/v[3]);
        if (v[0] < 500.0f || v[0] > 3596.0f || v[1] < 500.0f || v[1] > 3596.0f) return out;
        sceVu0FTOI4Vector(&vertices[i],v);
    }
    for (i = 0; i < 6; ++i) {
        int alpha, skip;
        float u,t;
        alpha = (int)(200.0f * (1.0f - phase));
        if (alpha > 170) alpha = 170;
        switch (i) {
        case 0: default: alpha = 0; u = 0.2978515625f; t = 0.158203125f; skip = 1; break;
        case 1: alpha = 0; u = 0.2529296875f; t = 0.158203125f; skip = 1; break;
        case 2: u = 0.2978515625f; t = 0.1875f; skip = 0; break;
        case 3: u = 0.2529296875f; t = 0.1875f; skip = 0; break;
        case 4: alpha = 0; u = 0.2978515625f; t = 0.220703125f; skip = 0; break;
        case 5: alpha = 0; u = 0.2529296875f; t = 0.220703125f; skip = 0; break;
        }
        out[0].u[0] = out[0].u[1] = out[0].u[2] = 0;
        out[0].u[3] = alpha;
        out[1].f[0] = u;
        out[1].f[1] = t;
        out[1].f[2] = 1.0f;
        out[2].u[0] = vertices[i].u[0];
        out[2].u[1] = vertices[i].u[1];
        out[2].u[2] = vertices[i].u[2];
        if (skip) out[2].u[3] = 0x8800;
        else out[2].u[3] = 0x800;
        out += 3;
    }
    return out;
}

void water_surface_draw_features(Obj *arg0, int arg1) {
    Entry *e;
    unsigned char **pp;
    unsigned char *cur;

    pp = effect_packet_open(1, 8, 1);
    cur = *pp;
    e = arg0->surface_features;
    while (e->type != 0) {
        unsigned long long reg;
        unsigned long long *p = (unsigned long long *)cur;
        switch (e->mode) {
        default:
            reg = 0x48;
            break;
        case 1:
            reg = 0x44;
            break;
        case 2:
            reg = 0x42;
            break;
        }
        p[0] = 0x1000000000000001ULL;
        p[1] = 0xEEEEEEEEULL;
        p[2] = reg;
        p[3] = 0x42;
        cur += 0x20;
        switch (e->type) {
        default:
            return;
        case 1:
            if (water_surface_is_in_view_range((const Region *)arg1, e->f4, e->fc) != 0) {
                cur = (unsigned char *)water_surface_draw_edge_shade((Edge *)e, (Context_29d550 *)arg1, (Packet2 *)cur);
                cur = (unsigned char *)water_surface_draw_edge_reflection((Edge *)e, (Context *)arg1, (Packet2 *)cur);
            }
            break;
        case 2:
            cur = (unsigned char *)water_surface_draw_reflection_row((Edge *)e, (float *)arg0, (Context *)arg1, (Packet2 *)cur);
            break;
        }
        e++;
    }
    *pp = cur;
}

int water_surface_is_in_view_range(const Region *region, float x, float z)
{
    int distance;
    unsigned result;
    float radius = region->radius;

    distance = abs((int)(x - region->x));
    if (!((float)distance <= radius)) {
        result = 0;
    } else {
        distance = abs((int)(z - region->z));
        result = ((float)distance > radius) ^ 1;
    }
    return result;
}

/* SH3_RODATA 0x003c66d0 */
Packet2 *water_surface_draw_edge_shade(Edge *edge, Context_29d550 *ctx, Packet2 *out)
{
    int side, flags, i;
    float p[4], v[4];
    out->q[0] = 0x202640000000000cULL;
    out->q[1] = 0x41;
    ++out;
    for (side = 0; side < 2; ++side) {
        i = 0;
        p[3] = 1.0f;
        flags = 6;
        for (; i < 6; ++i) {
            float d;
            int alpha;
            switch (side) {
            case 0: default:
                p[0] = edge->x0;
                p[2] = edge->z0;
                break;
            case 1:
                p[0] = edge->x1;
                p[2] = edge->z1;
                break;
            }
            switch (i) {
            case 0: default: d = 0.0f; alpha = 24; break;
            case 1: d = 0.0f; alpha = 24; break;
            case 2: d = 600.0f; alpha = 96; break;
            case 3: d = 600.0f; alpha = 80; break;
            case 4: d = 1900.0f; alpha = 128; break;
            case 5: d = 1900.0f; alpha = 128; break;
            }
            p[0] += d * edge->dx;
            p[2] += d * edge->dz;
            if (!(i & 1)) p[1] = 0.0f;
            else p[1] = 100.0f + edge->y1;
            out->u[0] = out->u[1] = out->u[2] = 0;
            out->u[3] = alpha;
            sceVu0ApplyMatrix(v,ctx->matrix,p);
            if (v[3] < 200.0f || v[2] <= 0.0f) flags |= 1;
            sceVu0ScaleVectorXYZ(v,v,1.0f/v[3]);
            if (v[0] < 500.0f || v[0] > 3596.0f || v[1] < 500.0f || v[1] > 3596.0f) flags |= 1;
            v[2] *= 1.003f;
            sceVu0FTOI4Vector(out+1,v);
            if (flags & 7) out[1].u[3] = 0x8800;
            else out[1].u[3] = 0x800;
            out += 2;
            flags <<= 1;
        }
    }
    return out;
}

Packet2 *water_surface_draw_edge_reflection(Edge *e, Context *ctx, Packet2 *out)
{
    float p[4], v[4], ground[4];
    float dx, dz, u, t;
    int i, flags, high;
    out->q[0] = 0x302e40000000000eULL;
    out->q[1] = 0x421;
    ++out;
    dx = (1.0f/6.0f) * (e->x1 - e->x0);
    dz = (1.0f/6.0f) * (e->z1 - e->z0);
    p[0] = e->x0 + 22.5f * e->dz;
    p[2] = e->z0 + 22.5f * -e->dx;
    p[3] = 1.0f;
    i = 0;
    flags = 6;
    for (; i < 14; ++i) {
        int shade, alpha;
        high = i & 1;
        if (!high) {
            p[1] = e->y0;
            t = 0.1640625f;
        } else {
            float x, z;
            switch (i & 28) {
            case 0: case 12:
                x = p[0]; z = p[2];
                break;
            default:
                x = 2.1f * p[0]; z = 2.1f * p[2];
                break;
            }
            p[1] = e->y1 + 80.0f * water_get_wave_cosine(ctx->time + water_get_wave_phase(x,z));
            t = 0.2421875f;
        }
        switch (i & 6) {
        case 0: u = 0.630859375f; break;
        case 2: case 6: u = 0.6875f; break;
        case 4: u = 0.744140625f; break;
        }
        sceVu0ApplyMatrix(v,ctx->matrix,p);
        if (v[3] < 200.0f || v[2] <= 0.0f) flags |= 1;
        sceVu0ScaleVectorXYZ(v,v,1.0f/v[3]);
        if (v[0] < 500.0f || v[0] > 3596.0f || v[1] < 500.0f || v[1] > 3596.0f) flags |= 1;
        sceVu0FTOI4Vector(out+2,v);
        if (flags & 7) out[2].u[3] = 0x8800;
        else out[2].u[3] = 0x800;

        if (!high) {
            shade = effect_calc_light_at_point(p,0,ctx->camera);
            alpha = 110;
        } else {
            sceVu0CopyVector(ground,p);
            ground[1] = 0.0f;
            shade = effect_calc_light_at_point(ground,0,ctx->camera);
            alpha = 40;
        }
        out[0].u[0] = out[0].u[1] = out[0].u[2] = 0.7f * (0.4f * shade);
        out[0].u[3] = alpha;
        out[1].f[0] = u;
        out[1].f[1] = t;
        out[1].f[2] = 1.0f;
        if (high) {
            p[0] += dx;
            p[2] += dz;
        }
        out += 3;
        flags <<= 1;
    }
    return out;
}

/* SH3_RODATA 0x003c66f0 */
Packet2 *water_surface_draw_reflection_row(Edge *e, float *ground, Context *ctx, Packet2 *out)
{
    int i, flags, j, shade, count;
    float dx, dz, phase, u, x, y, z;
    float p[4];
    Pair ends;
    float v[4];
    float length = e->x0;
    dx = 175.0f * e->dz;
    dz = 175.0f * -e->dx;
    count = (int)(0.1f + length);
    x = e->z0;
    y = e->y0;
    z = e->x1;
    for (i = 0; i < count; ++i) {
        int other;
        ends = water_reflection_row_end_template;
        ends.f[0] = x - dx;
        ends.f[1] = ground[4];
        ends.f[2] = z - dz;
        ends.f[4] = x + dx;
        ends.f[5] = ground[4];
        ends.f[6] = z + dz;
        shade = effect_calc_light_at_point(ends.f,0,ctx->camera);
        other = effect_calc_light_at_point((float *)((char *)&ends + 16),0,ctx->camera);
        shade = other < shade ? shade : other;
        if (shade) {
            flags = 6;
            out->q[0] = 0x302e400000000006ULL;
            out->q[1] = 0x421;
            j = 0;
            p[3] = 1.0f;
            ++out;
            for (; j < 6; ++j) {
                float ox, oz, h, t;
                switch (j) {
                case 0: case 1: default:
                    u = 0.501953125f;
                    ox = -dx; oz = -dz;
                    break;
                case 2: case 3:
                    u = 0.5625f;
                    ox = oz = 0.0f;
                    break;
                case 4: case 5:
                    u = 0.623046875f;
                    ox = dx; oz = dz;
                    break;
                }
                p[0] = x + ox;
                p[2] = z + oz;
                if (!(j & 1)) {
                    phase = ctx->time + water_get_wave_phase(p[0],p[2]);
                    h = -175.0f + 10.0f * water_get_wave_sine(phase) + 2.0f * water_get_wave_cosine(phase);
                    t = 0.126953125f;
                } else {
                    h = 210.00001525878906f + 60.0f * water_get_wave_cosine(phase);
                    t = 0.248046875f;
                }
                p[1] = y + h;
                out[0].u[0] = out[0].u[1] = out[0].u[2] = 0.5f * shade;
                out[0].u[3] = 120;
                out[1].f[0] = u;
                out[1].f[1] = t;
                out[1].f[2] = 1.0f;
                sceVu0ApplyMatrix(v,ctx->matrix,p);
                if (v[3] < 200.0f || v[2] <= 0.0f) flags |= 1;
                sceVu0ScaleVectorXYZ(v,v,1.0f/v[3]);
                if (v[0] < 500.0f || v[0] > 3596.0f || v[1] < 500.0f || v[1] > 3596.0f) flags |= 1;
                v[2] *= 1.005f;
                sceVu0FTOI4Vector(out+2,v);
                if (flags & 7) out[2].u[3] = 0x8800;
                else out[2].u[3] = 0x800;
                out += 3;
                flags <<= 1;
            }
        }
        x += e->y1;
        z += e->z1;
    }
    return out;
}

void water_debris_init(Effect *effect, void *area, Center *center)
{
    int i;
    Particle *p;
    int j;
    float r, x, y;
    effect->count = 200;
    for (i = 0; i < effect->count; ++i) {
        p = &effect->particles[i];
        p->kind = ((rand() & 255) * 13) >> 8;
        p->flags = 0;
        p->frame = 0;
        p->angle = 6.2831853f * (math_random_float() - 0.5f);
        r = math_random_float();
        p->scale = 12.5f + r * (12.5f * r * r);
        x = p->scale * math_cos(p->angle);
        y = p->scale * math_sin(p->angle);
        p->corner[0] = -x - y;
        p->corner[1] = -y + x;
        p->corner[2] = x - y;
        p->corner[3] = y + x;
        p->pos[1] = center->pos[1];
        p->pos[3] = 1.0f;
        for (j = 0; j < 16; ++j) {
            p->pos[0] = center->pos[0] + 15000.0f * (2.0f * math_random_float() - 1.0f);
            p->pos[2] = center->pos[2] + 15000.0f * (2.0f * math_random_float() - 1.0f);
            if (water_debris_is_on_water(area,p->pos[0],p->pos[2])) break;
        }
        if (j == 16) p->age = -60.0f * math_random_float();
        else p->age = 0.001f;
    }
}

int water_debris_is_on_water(State *state, float x, float z)
{
    const Rectangle *area;
    for (area = state->flow_cells; area->end == 0; ++area) {
        if (!(x <= area->minX) && x < area->maxX &&
            !(z <= area->minZ) && z < area->maxZ)
            return 1;
    }
    return 0;
}

void water_debris_update(struct ObjA29E *a0, Obj *a1, struct ObjC29E *a2) {
    struct Vec2 v;
    int i;
    for (i = 0; i < a0->count; i++) {
        struct Item29E *s1 = &a0->items[i];
        if (s1->f14 < 0.0f) {
            s1->f14 += frame_get_seconds();
            if (s1->f14 >= 0.0f) {
                water_debris_respawn((Vec3 *)&s1->f20, a1);
            }
        } else {
            s1->f14 += frame_get_seconds();
            if (water_debris_is_in_sink(&s1->f20, a1) != 0) {
                water_debris_respawn((Vec3 *)&s1->f20, a1);
            }
        }
        s1->f0c = (int)water_find_flow_cell((int *)&v, a1, (Box *)s1->f0c, s1->f20, s1->f28);
        s1->f20 += v.x * frame_get_seconds();
        s1->f28 += v.z * frame_get_seconds();
        s1->f24 = a1->level + 12.5f * water_get_wave_sine(a2->fe0 + water_get_wave_phase(s1->f20, s1->f28));
        s1->f10 = 0.6f * (float)effect_calc_light_at_point(&s1->f20, 0, &a2->f90);
    }
}

int water_debris_is_in_sink(const float *point, const Obj *bounds) {
    int i;
    for (i = 0; i < bounds->sink_rect_count; i++) {
        const Rectangle_29e5e0 *rect = &bounds->rects_60[i];
        if (rect->minX <= point[0] && rect->maxX >= point[0] &&
            rect->minZ <= point[2] && rect->maxZ >= point[2]) {
            return 1;
        }
    }
    return 0;
}

void water_debris_respawn(Vec3 *arg0, Obj *arg1) {
    if (arg1->spawn_rect_count != 0) {
        int idx = (arg1->spawn_rect_count * rand()) >> 8;
        Rect *r = &arg1->rects[idx];
        arg0->x = r->x0 + (r->x1 - r->x0) * math_random_float();
        arg0->z = r->z0 + (r->z1 - r->z0) * math_random_float();
        if (arg0->x > r->x1) arg0->x = r->x1;
        if (arg0->x < r->x0) arg0->x = r->x0;
        if (arg0->z > r->z1) arg0->z = r->z1;
        if (arg0->z < r->z0) arg0->z = r->z0;
    }
}

void water_debris_draw(Records *records, View *view)
{
    int i;
    int shapeCount;
    unsigned long long **cursor;
    unsigned long long *packet;
    unsigned long long *tag;
    unsigned long long *end;

    cursor = effect_packet_open(1, 8, 0);
    packet = *cursor;
    packet[0] = 0x3000000000000001ULL;
    packet[1] = 0xeeeeeeeeULL;
    packet[2] = 0x00000001ff001fffULL;
    packet[3] = 8;
    packet[4] = 0x0000008000000044ULL;
    packet[5] = 0x42;
    packet[6] = 0x50002;
    packet[7] = 0x47;
    tag = &packet[8];
    i = 0;
    packet[8] = 0x902e400000008000ULL;
    packet[9] = 0x0000000424242421ULL;
    packet += 10;

    for (shapeCount = 0; i < records->count; i++) {
        end = (unsigned long long *)water_debris_draw_piece((Decal *)&records->entries[i], view, (QuadView *)packet);
        if (end != packet)
            shapeCount++;
        packet = end;
    }
    *tag |= (long long)shapeCount;
    *cursor = packet;
}

/* SH3_RODATA 0x003c6710 */
QuadView *water_debris_draw_piece(Decal *d,View *view,QuadView *out)
{
    float world[4],screen[4];
    int a[4],b[4],c[4],e[4];
    float x0=d->axis[0],z0=d->axis[1],x1=d->axis[2],z1=d->axis[3];
    float v0,v1,u0,u1;
    if(d->time<0 || d->brightness<=0.002f) return out;
    world[3]=1.0f;
    PROJECT(d->center[0]+x0,d->center[2]+z0,a);
    PROJECT(d->center[0]+x1,d->center[2]+z1,b);
    PROJECT(d->center[0]-x1,d->center[2]-z1,c);
    PROJECT(d->center[0]-x0,d->center[2]-z0,e);
    switch(d->type){
    default: return out;
    case 0: RECT(1,1,63,63); break;
    case 1: RECT(65,1,127,63); break;
    case 2: RECT(129,65,191,127); break;
    case 3: RECT(225,1,255,31); break;
    case 4: RECT(1,65,63,127); break;
    case 5: RECT(65,65,127,127); break;
    case 6: RECT(129,1,191,63); break;
    case 7: RECT(129,1,191,63); break;
    case 8: RECT(129,1,191,63); break;
    case 9: RECT(129,1,191,63); break;
    case 10: RECT(129,1,191,63); break;
    case 11: RECT(193,1,223,31); break;
    case 12: RECT(193,33,223,63); break;
    }
    out->words[0]=d->brightness;
    out->words[1]=0.88f*d->brightness;
    out->words[2]=0.8f*d->brightness;
    out->words[3]=115;
    EMIT(1,u0,v0,a,0x8800);
    EMIT(3,u0,v1,b,0x8800);
    EMIT(5,u1,v0,c,0x800);
    EMIT(7,u1,v1,e,0x800);
    return out+9;
}

/* Maps a cosine from [-1, 1] to [0, 1]. The helper is inferred. */
static inline float unitRange(float value)
{
    return (1.0f + value) * 0.5f;
}
float water_get_wave_phase(float x, float y)
{
    return unitRange(math_sin(0.004937282f * x) * math_sin(0.004937282f * y));
}

float water_get_wave_sine(float a0) {
    return 0.9f * math_sin(6.2831855f * a0) + 0.1f * math_sin(18.849556f * a0);
}

float water_get_wave_cosine(float scale0)
{
    return math_cos((6.2831855f * scale0));
}
