/* collision/collision_map: 0x001a5270 to 0x001a7a40. The grouping is likely. */

#include "hit.h"
#include "vector.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-magnitude-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-select-zero-v1.h"
#include "ps2-helpers/ee-unary-v1.h"
#include "ps2-helpers/ee-zero-v1.h"
#include "ps2-helpers/vu-metric-v1.h"
#include "ps2-helpers/vu-metric-volatile-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/collision/collision_map.h"
#include "game/collision/collision_body.h"
#include "game/map/room_lookup.h"

typedef struct Tile Tile;
typedef struct Mesh2 Mesh2;
typedef struct Polygon Polygon;
typedef struct Visible Visible;
typedef struct MeshEntry MeshEntry;

struct Tile {
    float x;
    float z;
    char fields[20];
    int state;
};
struct Visible {
    Tile *entry;
    unsigned char cell;
};

typedef union {
    int indices[5];
    struct {
        __int128 first __attribute__((aligned(4)));
        float last;
    } blocks;
} EdgeSequence;

/* The mesh and region locals affect load order only. */
typedef float Vector_1a5e20[4] __attribute__((aligned(16)));

/* Offsets are relative to the start of the mesh. */
typedef struct {
    char reserved00[0x20];
    int first[16], second[16], third[16], fourth[16], fifth[16];
    int polygons[5];
} Mesh;
typedef struct {
    const Mesh *data;
    unsigned char region;
    char pad[3];
} MeshRef;

/* The segment vectors must be quadword aligned. List and mesh types are
   provisional, based on the collision subroutines' observed accesses. */
struct Mesh2 {
    unsigned char reserved0[32];
    unsigned int index_a[16];
    unsigned int index_b[16];
    unsigned int index_c[16];
    unsigned char reserved1[64];
    unsigned int surfaces[16];
    unsigned int vertices0;
    unsigned int vertices1;
    unsigned int vertices2;
    unsigned int reserved2;
    unsigned int vertices3;
};
struct MeshEntry {
    Mesh2 *mesh;
    unsigned char cell;
};
typedef struct {
    unsigned char pad0[16];
    Vector_1a5e20 bounds[2];
} Shape;
typedef struct {
    int kind;
    Vector_1a5e20 position;
    Vector_1a5e20 normal;
    const Shape *surface;
} Hit_1a69f0;
typedef struct {
    int kind;
    Vector_1a5e20 position, normal;
    const void *material;
} Hit_1a6b10;
typedef struct {
    int kind;
    int reserved[3];
    unsigned int id;
    Vector_1a5e20 position;
    unsigned char type;
} Output;
typedef struct {
    unsigned char reserved[0x40];
    Vector_1a5e20 bounds[2];
    unsigned char tail[0xc0];
} Shape_1a6b10;
typedef struct { unsigned int value; unsigned char tail[0x11c]; } WordColumn;
typedef struct { short value; unsigned char tail[0x11e]; } ShortColumn;
typedef struct { unsigned char value; unsigned char tail[0x11f]; } ByteColumn;
/* Finds the nearest polygon hit through an index list. Names are inferred.
   Solved siblings 001a7250 and 001a7450 use the same three-argument test. */
typedef float Vec4_1a6f70[4] __attribute__((aligned(16)));
struct Polygon {
    unsigned char active;
    char beforeFlags[7];
    unsigned int flags;
    char afterFlags[68];
};
typedef struct {
    int kind;
    Vec4_1a6f70 position, plane;
    const Polygon *polygon;
} Hit_1a6f70;
typedef struct {
    int kind;
    Vec4_1a6f70 position, plane;
    const Polygon *polygon;
} Hit_1a7250;
typedef struct {
    int count;
    const Polygon *lists[32];
} PolygonBank;
typedef struct {
    int count;
    const Polygon *volatile lists[16];
} PolygonBank_1a7450;
typedef struct { int first, second; } Pair;
typedef struct {
    char pad0[0x10];
    char shape[0x50];
    int id;
    char pad64[0xbc];
} Entry_1a7930;

extern float math_random_float(void);
extern void collision_polygon_plane(const Polygon *, Vec4_1a6f70 *);
extern int collision_point_in_polygon(const Polygon *, const Vec4_1a6f70 *, const Vec4_1a6f70 *);
extern int collision_segment_cylinder_test(void *, const Vector_1a5e20 *, const Vector_1a5e20 *, const Vector_1a5e20 *);
extern int collision_sphere_cylinder_test(void *, const Vector_1a5e20 *, const Vector_1a5e20 *);
extern int collision_cylinder_cylinder_test(void *, const char *, const char *);
static int collision_body_is_pair_excluded(int first, int second);
extern void collision_ray_test_mesh(void *, const Vector_1a5e20 *, const Vector_1a5e20 *, float *, const void *, const int *, unsigned int, int);
extern void collision_ray_test_dynamic_walls(void *, const Vector_1a5e20 *, const Vector_1a5e20 *, float *, unsigned int, int);
extern void collision_ray_test_dynamic_floors(void *, const Vector_1a5e20 *, const Vector_1a5e20 *, float *, unsigned int, int);
extern void collision_ray_test_dynamic_extra(void *, const Vector_1a5e20 *, const Vector_1a5e20 *, float *, unsigned int, int);
extern Visible *collision_map_get_cells_on_segment(const void *start, const void *end);
extern Visible *collision_map_get_subcells_on_segment(float *p,float *q);
extern Visible *collision_map_get_whole_cells_on_segment(int unused1, int unused2);
extern int collision_segment_misses_quad_bounds(float *,float *,float *,float *,float *,float *);
extern int collision_map_get_subcells_near(int);
extern Visible *collision_map_get_whole_cells_near(int unused1);
extern void collision_ray_test(Hit *out, const void *object, const Vector_1a5e20 *start, const Vector_1a5e20 *end, int flags);
extern void collision_ray_test_cylinders(Hit_1a69f0 *out, const Vector_1a5e20 *start, const Vector_1a5e20 *end, float *best, const Shape *shapes, const volatile int *indices);
extern void collision_ray_test_bodies(Output *out, const Vector_1a5e20 *start, const Vector_1a5e20 *end, float *best, unsigned int excluded);
extern void collision_sphere_test_bodies(Output *out, const Vector_1a5e20 *query, const Vector_1a5e20 *origin, const Vector_1a5e20 *center, float *best, unsigned int ignore, int include_first);
extern void collision_sphere_test_mesh(Hit_1a6f70 *out, const Vec4_1a6f70 *extent, const Vec4_1a6f70 *point, float *best, const Polygon *polygons, const volatile int *indices, unsigned int mask);
extern void collision_sphere_test_cylinders(Hit_1a69f0 *out, const Vector_1a5e20 *query, const Vector_1a5e20 *origin, const Vector_1a5e20 *center, const float *limit, const Shape *shapes, const volatile int *indices);
extern void collision_sphere_test_dynamic_walls(Hit_1a7250 *out, const Vec4_1a6f70 *extent, const Vec4_1a6f70 *point, float *best, unsigned int mask);
extern void collision_sphere_test_dynamic_floors(Hit_1a7250 *out, const Vec4_1a6f70 *extent, const Vec4_1a6f70 *point, float *best, unsigned int mask);
extern void collision_sphere_test_dynamic_extra(Hit_1a7250 *out, const Vec4_1a6f70 *extent, const Vec4_1a6f70 *point, float *best, unsigned int mask);
extern unsigned char collision_room_body_offset_table[];
extern const EdgeSequence collision_quad_corner_order;
extern PolygonBank_1a7450 collision_dynamic_extra_lists[2];
extern PolygonBank_1a7450 collision_dynamic_floor_lists[2];
extern int collision_dynamic_floor_write_bank;
extern PolygonBank collision_dynamic_wall_lists[2];
extern int collision_dynamic_wall_write_bank;
extern unsigned int collision_body_excluded_pair_count;
extern Pair collision_body_excluded_pairs[];
extern Shape_1a6b10 collision_bodies[][32];
extern Entry_1a7930 collision_bodies_alt[][32];
extern WordColumn collision_bodies_hit_cylinder_flags[][32];
extern WordColumn collision_bodies_owner[][32];
extern ShortColumn collision_bodies_hit_is_active[][32];
extern ByteColumn collision_bodies_hit_option_byte[][32];
extern int collision_body_counts[];
extern int collision_body_counts[];
extern int collision_body_write_bank;
extern int collision_body_write_bank;
extern int collision_map_is_enabled;

Visible *collision_map_get_cells_on_segment(const void *start, const void *end)
{
    if (map_is_area_12(0) != 0)
        return collision_map_get_subcells_on_segment((float *)start, (float *)end);
    return collision_map_get_whole_cells_on_segment((int)start, (int)end);
}

Visible *collision_map_get_subcells_on_segment(float *p,float *q)
{
    extern Tile *collision_map_data_slots[];
    extern Visible collision_map_cell_list[];
    int i,j,k,n=0;
    float points[4][4];
    if(collision_map_is_enabled){
        for(i=0;i<16;i++){
            Tile *t=collision_map_data_slots[i];
            if(t && !t->state){
                float x=t->x,z=t->z;
                points[0][0]=x;
                points[0][2]=z;
                points[1][0]=x;
                points[1][2]=20000.0f+z;
                points[2][0]=20000.0f+x;
                points[2][2]=20000.0f+z;
                points[3][0]=20000.0f+x;
                points[3][2]=z;
                if(!collision_segment_misses_quad_bounds(p,q,points[0],points[1],points[2],points[3]) && collision_segment_overlaps_quad_xz((const Vector *)(points[0]),(const Vector *)p,(const Vector *)q)){
                    for(j=0;j<4;j++){
                        for(k=0;k<4;k++){
                            points[0][0]=x+5000.0f*k;
                            points[0][2]=z+5000.0f*j;
                            points[1][0]=points[0][0];
                            points[1][2]=5000.0f+points[0][2];
                            points[2][0]=5000.0f+points[0][0];
                            points[2][2]=5000.0f+points[0][2];
                            points[3][0]=5000.0f+points[0][0];
                            points[3][2]=points[0][2];
                            if(!collision_segment_misses_quad_bounds(p,q,points[0],points[1],points[2],points[3]) && collision_segment_overlaps_quad_xz((const Vector *)(points[0]),(const Vector *)p,(const Vector *)q)){
                                collision_map_cell_list[n].entry=t;
                                collision_map_cell_list[n].cell=k+j*4;
                                n++;
                            }
                        }
                    }
                }
            }
        }
    }
    collision_map_cell_list[n].entry=0;
    return collision_map_cell_list;
}

Visible *collision_map_get_whole_cells_on_segment(int unused1, int unused2)
{
    extern Tile *collision_map_data_slots[16];
    extern Visible collision_map_cell_list[17];
    int i;
    int count = 0;
    Tile *entry;
    int src, dest;
    if (collision_map_is_enabled) {
        for (i = 0, src = 0, dest = 0; i < 16; ++i, src += sizeof(Tile *)) {
            entry = *(Tile **)((char *)collision_map_data_slots + src);
            if (entry && !entry->state) {
                Visible *record = (Visible *)((char *)collision_map_cell_list + dest);
                ++count;
                record->entry = entry;
                dest += sizeof(Visible);
                record->cell = 0;
            }
        }
    }
    collision_map_cell_list[count].entry = 0;
    return collision_map_cell_list;
}

int collision_segment_overlaps_quad_xz(const Vector *polygon, const Vector *begin, const Vector *end)
{
    Vector edge, displacement;
    EdgeSequence order __attribute__((aligned(16)));
    int count;
    float cross;

    order = collision_quad_corner_order;
    for (count = 0; count < 4; ++count) {
        sh3_vu_sub4(&edge, &polygon[order.indices[count + 1]], &polygon[order.indices[count]]);
        sh3_vu_sub4(&displacement, begin, &polygon[count]);
        cross = edge.f.x * displacement.f.z - edge.f.z * displacement.f.x;
        if (!(cross <= 0.0f))
            break;
    }
    if (count == 4)
        return 1;
    for (count = 0; count < 4; ++count) {
        sh3_vu_sub4(&edge, &polygon[order.indices[count + 1]], &polygon[order.indices[count]]);
        sh3_vu_sub4(&displacement, end, &polygon[count]);
        if (!(cross <= 0.0f))
            break;
    }
    if (count == 4)
        return 1;
    for (count = 0; count < 4; ++count) {
        if (collision_segments_cross_xz((const float *)begin, (const float *)end, (const float *)(&polygon[order.indices[count]]), (const float *)(&polygon[order.indices[count + 1]])))
            return 1;
    }
    return 0;
}

/* Do the XZ segments a-b and c-d intersect? */
int collision_segments_cross_xz(const float *a, const float *b, const float *c, const float *d)
{
    Vector ab;
    Vector ac;
    Vector ad;
    float crossC, crossD, product;

    sh3_vu_sub4(&ab, b, a);
    sh3_vu_sub4(&ac, c, a);
    sh3_vu_sub4(&ad, d, a);
    crossC = ab.v[0] * ac.v[2] - ab.v[2] * ac.v[0];
    crossD = ab.v[0] * ad.v[2] - ab.v[2] * ad.v[0];
    /* Collinear: test each end point against the other segment bounds. */
    if (crossC == 0.0f && crossD == 0.0f) {
        if ((a[0] <= sh3_fpu_max(c[0], d[0]) && !(a[0] < sh3_fpu_min(c[0], d[0])) && a[2] <= sh3_fpu_max(c[2], d[2]) && !(a[2] < sh3_fpu_min(c[2], d[2])))
            || (b[0] <= sh3_fpu_max(c[0], d[0]) && !(b[0] < sh3_fpu_min(c[0], d[0])) && b[2] <= sh3_fpu_max(c[2], d[2]) && !(b[2] < sh3_fpu_min(c[2], d[2])))
            || (c[0] <= sh3_fpu_max(a[0], b[0]) && !(c[0] < sh3_fpu_min(a[0], b[0])) && c[2] <= sh3_fpu_max(a[2], b[2]) && !(c[2] < sh3_fpu_min(a[2], b[2])))
            || (d[0] <= sh3_fpu_max(a[0], b[0]) && !(d[0] < sh3_fpu_min(a[0], b[0])) && d[2] <= sh3_fpu_max(a[2], b[2]) && !(d[2] < sh3_fpu_min(a[2], b[2]))))
            return 1;
        return 0;
    }
    product = crossC * crossD;
    if (!(product < 0.0f))
        return 0;

    sh3_vu_sub4(&ab, d, c);
    sh3_vu_sub4(&ac, a, c);
    sh3_vu_sub4(&ad, b, c);
    /* The second pair of cross products is never formed. The first product
     * is tested again, as in the original code. */
    return !(product >= 0.0f);
}

Visible *collision_map_get_cells_near(char *arg0)
{
    extern Visible *collision_map_get_whole_cells_near(int unused1);
    int lVar1;

    lVar1 = map_is_area_12(0);
    if (lVar1 != 0) {
        return (Visible *)collision_map_get_subcells_near((int)arg0);
    } else {
        return collision_map_get_whole_cells_near((int)arg0);
    }
}

Visible *collision_map_get_whole_cells_near(int unused1)
{
    extern Tile *collision_map_data_slots[16];
    extern Visible collision_map_cell_list[17];
    int i;
    int count = 0;
    Tile *entry;
    int src, dest;
    if (collision_map_is_enabled) {
        for (i = 0, src = 0, dest = 0; i < 16; ++i, src += sizeof(Tile *)) {
            entry = *(Tile **)((char *)collision_map_data_slots + src);
            if (entry && !entry->state) {
                Visible *record = (Visible *)((char *)collision_map_cell_list + dest);
                ++count;
                record->entry = entry;
                dest += sizeof(Visible);
                record->cell = 0;
            }
        }
    }
    collision_map_cell_list[count].entry = 0;
    return collision_map_cell_list;
}

void collision_ray_test(Hit *out, const void *object, const Vector_1a5e20 *start,
                  const Vector_1a5e20 *end, int flags)
{
    extern const MeshRef *collision_map_get_cells_on_segment(const Vector_1a5e20 *, const Vector_1a5e20 *);
    /* The declaration order of these locals was chosen to fit the registers. */
    float best;
    const MeshRef *cursor, *refs;
    int special;
    unsigned exclude;

    sh3_metric_squared3_volatile(&best, start, end);
    out->kind = 0;
    cursor = collision_map_get_cells_on_segment(start, end);
    refs = cursor;
    if (flags & 0x1000000)
        special = 1;
    else
        special = 0;
    if (flags & 2) {
        if (flags & 0x400)
            collision_ray_test_dynamic_walls(out, start, end, &best, 0x199a00, special);
        else if (flags & 0x200)
            collision_ray_test_dynamic_walls(out, start, end, &best, 0x199000, special);
        else if (flags & 0x100)
            collision_ray_test_dynamic_walls(out, start, end, &best, 0x8000, special);
        else if (flags & 0x800)
            collision_ray_test_dynamic_walls(out, start, end, &best, 0x100000, special);
        else if (flags & 0x1000)
            collision_ray_test_dynamic_walls(out, start, end, &best, 0, special);
    }
    if (flags & 8) {
        if (flags & 0x400)
            collision_ray_test_dynamic_floors(out, start, end, &best, 0x1b9a00, special);
        else if (flags & 0x200)
            collision_ray_test_dynamic_floors(out, start, end, &best, 0x1a9000, special);
        else if (flags & 0x100)
            collision_ray_test_dynamic_floors(out, start, end, &best, 0x18000, special);
        else if (flags & 0x800)
            collision_ray_test_dynamic_floors(out, start, end, &best, 0x100000, special);
        else if (flags & 0x1000)
            collision_ray_test_dynamic_floors(out, start, end, &best, 0, special);
    }
    if (flags & 8) {
        if (flags & 0x400)
            collision_ray_test_dynamic_extra(out, start, end, &best, 0x1a00, special);
        else if (flags & 0x200)
            collision_ray_test_dynamic_extra(out, start, end, &best, 0x1000, special);
        else if (flags & 0x100)
            collision_ray_test_dynamic_extra(out, start, end, &best, 0, special);
        else if (flags & 0x800)
            collision_ray_test_dynamic_extra(out, start, end, &best, 0, special);
        else if (flags & 0x1000)
            collision_ray_test_dynamic_extra(out, start, end, &best, 0, special);
    }
    /* Callers are expected to supply a collision-mode flag for mesh tests. */
    if (flags & 0x400)
        exclude = 0x1a9a00;
    else if (flags & 0x200)
        exclude = 0x1a9000;
    else if (flags & 0x100)
        exclude = 0x188000;
    else if (flags & 0x800)
        exclude = 0x100000;
    else if (flags & 0x1000)
        exclude = 0;

    if (cursor->data) {
        if (flags & 8) {
            for (; cursor->data; ++cursor) {
                const char *mesh = (const char *)cursor->data;
                int region = cursor->region;

                collision_ray_test_mesh(out, start, end, &best, mesh + ((const Mesh *)mesh)->polygons[0],
                             (const int *)(mesh + ((const Mesh *)mesh)->first[region]), exclude, special);
            }
        }
        cursor = refs;
        if (flags & 2) {
            for (; cursor->data; ++cursor) {
                const char *mesh = (const char *)cursor->data;
                int region = cursor->region;

                collision_ray_test_mesh(out, start, end, &best, mesh + ((const Mesh *)mesh)->polygons[1],
                             (const int *)(mesh + ((const Mesh *)mesh)->second[region]), exclude, special);
            }
        }
        cursor = refs;
        if (flags & 32) {
            for (; cursor->data; ++cursor) {
                const char *mesh = (const char *)cursor->data;
                int region = cursor->region;

                collision_ray_test_mesh(out, start, end, &best, mesh + ((const Mesh *)mesh)->polygons[3],
                             (const int *)(mesh + ((const Mesh *)mesh)->fourth[region]), exclude, special);
            }
        }
        cursor = refs;
        if (flags & 4) {
            for (; cursor->data; ++cursor) {
                const char *mesh = (const char *)cursor->data;
                int region = cursor->region;

                collision_ray_test_mesh(out, start, end, &best, mesh + ((const Mesh *)mesh)->polygons[2],
                             (const int *)(mesh + ((const Mesh *)mesh)->third[region]), exclude, special);
            }
        }
        cursor = refs;
        if (flags & 16) {
            for (; cursor->data; ++cursor) {
                const char *mesh = (const char *)cursor->data;
                int region = cursor->region;

                collision_ray_test_cylinders((Hit_1a69f0 *)out, start, end, &best, (const Shape *)(mesh + ((const Mesh *)mesh)->polygons[4]),
                             ((const int *)(mesh + ((const Mesh *)mesh)->fifth[region])));
            }
        }
    }
    if (flags & 1)
        collision_ray_test_bodies((Output *)out, start, end, &best, (unsigned int)object);
}

void collision_ray_test_all(char *a0, char *a1, char *a2, char *a3, int a4) {
    int v = 0;
    v |= 0x1f;
    switch (a4) {
    case 1: v |= 0x400; break;
    case 0: v |= 0x200; break;
    case 2: v |= 0x100; break;
    }
    collision_ray_test((Hit *)a0, (const void *)a1, (const Vector_1a5e20 *)a2, (const Vector_1a5e20 *)a3, v);
}

void collision_ray_test_floor(char *arg0, char *arg1, char *arg2, char *arg3)
{
    collision_ray_test((Hit *)arg0, (const void *)arg1, (const Vector_1a5e20 *)arg2, (const Vector_1a5e20 *)arg3, 0x208);
}

void collision_ray_test_floor_solid(char *arg0, int arg1, char *arg2, char *arg3)
{
    collision_ray_test((Hit *)arg0, (const void *)arg1, (const Vector_1a5e20 *)arg2, (const Vector_1a5e20 *)arg3, 0x408);
}

void collision_ray_test_walls(char *arg0, char *arg1, char *arg2)
{
    collision_ray_test((Hit *)arg0, (const void *)0, (const Vector_1a5e20 *)arg1, (const Vector_1a5e20 *)arg2, 0x216);
}

void collision_ray_test_sphere_bodies(Hit *out, unsigned int exclude, const Vector_1a5e20 *query,
                  const Vector_1a5e20 *start, const Vector_1a5e20 *end,
                  int flags, int include_first)
{
    extern const MeshEntry *collision_map_get_cells_on_segment(const Vector_1a5e20 *, const Vector_1a5e20 *);
    const MeshEntry *entry;
    float best;
    const MeshEntry *first;

    /* The original computes this distance, then replaces it unread. */
    sh3_metric_squared3_volatile(&best, start, end);
    best = 3.402823466e38f;
    out->kind = 0;
    entry = collision_map_get_cells_on_segment(start, end);
    first = entry;
    collision_ray_test_dynamic_walls(out, start, end, &best, flags, 0);
    collision_ray_test_dynamic_floors(out, start, end, &best, flags, 0);
    collision_ray_test_dynamic_extra(out, start, end, &best, flags, 0);

    if (entry->mesh != 0) {
        for (; entry->mesh != 0; ++entry) {
            const Mesh2 *mesh = entry->mesh;
            unsigned int part = entry->cell;
            collision_ray_test_mesh(out, start, end, &best,
                         (const char *)mesh + mesh->vertices0,
                         (const int *)((const char *)mesh + ((const unsigned int *)mesh)[part + 0x20 / 4]), flags, 0);
        }
        for (entry = first; entry->mesh != 0; ++entry) {
            const Mesh2 *mesh = entry->mesh;
            unsigned int part = entry->cell;
            collision_ray_test_mesh(out, start, end, &best,
                         (const char *)mesh + mesh->vertices1,
                         (const int *)((const char *)mesh + ((const unsigned int *)mesh)[part + 0x60 / 4]), flags, 0);
        }
        for (entry = first; entry->mesh != 0; ++entry) {
            const Mesh2 *mesh = entry->mesh;
            unsigned int part = entry->cell;
            collision_ray_test_mesh(out, start, end, &best,
                         (const char *)mesh + mesh->vertices2,
                         (const int *)((const char *)mesh + ((const unsigned int *)mesh)[part + 0xa0 / 4]), flags, 0);
        }
        for (entry = first; entry->mesh != 0; ++entry) {
            const Mesh2 *mesh = entry->mesh;
            unsigned int part = entry->cell;
            collision_ray_test_cylinders((Hit_1a69f0 *)out, start, end, &best,
                         (const Shape *)((const char *)mesh + mesh->vertices3),
                         ((const int *)((const char *)mesh + ((const unsigned int *)mesh)[part + 0x120 / 4])));
        }
    }
    collision_sphere_test_bodies((Output *)out, query, start, end, &best, exclude, include_first);
}

void collision_sphere_test(int *hit, const void *result, const void *shape,
                  const void *start, const void *end, unsigned mask, int mode)
{
    extern MeshEntry *collision_map_get_cells_on_segment(const void *, const void *);
    float limit;
    MeshEntry *entry, *first;
    /* One index-list pointer serves all four passes. Its function scope and the
       vertices-then-faces order were chosen because they fix the registers. */
    const void *faces;

    /* The original computes this distance, then replaces it unread. */
    sh3_metric_squared3_volatile(&limit, start, end);
    limit = 3.4028234663852886e38f;
    *hit = 0;
    entry = collision_map_get_cells_on_segment(start, end);
    first = entry;

    collision_sphere_test_dynamic_walls((Hit_1a7250 *)hit, (const Vec4_1a6f70 *)shape, (const Vec4_1a6f70 *)end, &limit, mask);
    collision_sphere_test_dynamic_floors((Hit_1a7250 *)hit, (const Vec4_1a6f70 *)shape, (const Vec4_1a6f70 *)end, &limit, mask);
    collision_sphere_test_dynamic_extra((Hit_1a7250 *)hit, (const Vec4_1a6f70 *)shape, (const Vec4_1a6f70 *)end, &limit, mask);

    if (entry->mesh) {
        for (; entry->mesh; ++entry) {
            Mesh2 *mesh = entry->mesh;
            unsigned cell = entry->cell;
            const void *vertices = (char *)mesh + mesh->vertices0;
            faces = (char *)mesh + ((unsigned *)mesh)[cell + 8];
            collision_sphere_test_mesh((Hit_1a6f70 *)hit, (const Vec4_1a6f70 *)shape, (const Vec4_1a6f70 *)end, &limit, (const Polygon *)vertices, (const volatile int *)faces, mask);
        }
        for (entry = first; entry->mesh; ++entry) {
            Mesh2 *mesh = entry->mesh;
            unsigned cell = entry->cell;
            const void *vertices = (char *)mesh + mesh->vertices1;
            faces = (char *)mesh + ((unsigned *)mesh)[cell + 24];
            collision_sphere_test_mesh((Hit_1a6f70 *)hit, (const Vec4_1a6f70 *)shape, (const Vec4_1a6f70 *)end, &limit, (const Polygon *)vertices, (const volatile int *)faces, mask);
        }
        for (entry = first; entry->mesh; ++entry) {
            Mesh2 *mesh = entry->mesh;
            unsigned cell = entry->cell;
            const void *vertices = (char *)mesh + mesh->vertices2;
            faces = (char *)mesh + ((unsigned *)mesh)[cell + 40];
            collision_sphere_test_mesh((Hit_1a6f70 *)hit, (const Vec4_1a6f70 *)shape, (const Vec4_1a6f70 *)end, &limit, (const Polygon *)vertices, (const volatile int *)faces, mask);
        }
        for (entry = first; entry->mesh; ++entry) {
            Mesh2 *mesh = entry->mesh;
            unsigned cell = entry->cell;
            const void *vertices = (char *)mesh + mesh->vertices3;
            faces = (char *)mesh + ((unsigned *)mesh)[cell + 72];
            collision_sphere_test_cylinders((Hit_1a69f0 *)hit, (const Vector_1a5e20 *)shape, (const Vector_1a5e20 *)start, (const Vector_1a5e20 *)end, &limit, (const Shape *)vertices, (const volatile int *)faces);
        }
    }

    collision_sphere_test_bodies((Output *)hit, (const Vector_1a5e20 *)shape, (const Vector_1a5e20 *)start, (const Vector_1a5e20 *)end, &limit, (unsigned int)result, mode);
}

void collision_ray_test_cylinders(Hit_1a69f0 *out, const Vector_1a5e20 *start, const Vector_1a5e20 *end,
                  float *best, const Shape *shapes, const volatile int *indices)
{
    Hit_1a69f0 hit;
    float distance;
    for (; *indices != -1; ++indices) {
        if (collision_segment_cylinder_test(&hit, start, end, shapes[*indices].bounds)) {
            const Vector_1a5e20 *position = &hit.position;
            sh3_metric_squared3(&distance, start, position);
            if (distance < *best) {
                *best = distance;
                out->kind = 2;
                sh3_copy_quad(&out->position, position);
                sh3_zero_quad(&out->normal);
                out->surface = &shapes[*indices];
            }
        }
    }
}

void collision_ray_test_bodies(Output *out, const Vector_1a5e20 *start, const Vector_1a5e20 *end,
                  float *best, unsigned int excluded)
{
    Hit_1a6b10 hit;
    float distance;
    int index, bank;

    if (collision_body_write_bank)
        bank = 0;
    else
        bank = 1;

    for (index = 0; index < collision_body_counts[bank]; ++index) {
        if (excluded == collision_bodies_owner[bank][index].value)
            continue;
        if (collision_bodies_hit_is_active[bank][index].value == 0)
            continue;
        if (collision_segment_cylinder_test(&hit, start, end, collision_bodies[bank][index].bounds)) {
            const Vector_1a5e20 *position = &hit.position;
            sh3_metric_squared3_volatile(&distance, start, position);
            if (distance < *best) {
                *best = distance;
                out->kind = 3;
                sh3_copy_quad(&out->position, position);
                out->position[3] = collision_bodies_hit_cylinder_flags[bank][index].value;
                out->id = collision_bodies_owner[bank][index].value;
                out->type = collision_bodies_hit_option_byte[bank][index].value;
            }
        }
    }
}

void collision_sphere_test_bodies(Output *out, const Vector_1a5e20 *query, const Vector_1a5e20 *origin,
                  const Vector_1a5e20 *center, float *best, unsigned int ignore,
                  int include_first)
{
    /* The declaration order of these locals was chosen to fit the registers. */
    Hit_1a6b10 hit;
    Vector_1a5e20 sphere;
    float distance;
    int index, bank;

    index = 0;
    if (!include_first)
        index = 1;
    bank = collision_body_write_bank ? 0 : 1;
    for (; index < collision_body_counts[bank]; ++index) {
        sh3_copy_quad(&sphere, center);
        sphere[3] = (*query)[3];
        if (ignore != collision_bodies_owner[bank][index].value
            && collision_bodies_hit_is_active[bank][index].value != 0
            && collision_sphere_cylinder_test(&hit, &sphere, collision_bodies[bank][index].bounds)) {
            const Vector_1a5e20 *position = &hit.position;
            sh3_metric_squared3_volatile(&distance, origin, position);
            if (distance < *best) {
                *best = distance;
                out->kind = 3;
                sh3_copy_quad(&out->position, position);
                out->position[3] = collision_bodies_hit_cylinder_flags[bank][index].value;
                out->id = collision_bodies_owner[bank][index].value;
                out->type = collision_bodies_hit_option_byte[bank][index].value;
            }
        }
    }
}

static inline float length3(const float *v)
{
    return sh3_unary_sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}
static inline float dot3(const float *a, const float *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}
void collision_sphere_test_mesh(Hit_1a6f70 *out, const Vec4_1a6f70 *extent, const Vec4_1a6f70 *point,
                  float *best, const Polygon *polygons, const volatile int *indices,
                  unsigned int mask)
{
    Vec4_1a6f70 plane;
    int i;
    for (; (i = *indices) != -1; ++indices) {
        const Polygon *polygon = &polygons[i];
        if ((mask & polygon->flags) == 0) {
            collision_polygon_plane(polygon, &plane);
            sh3_vu_scale4(&plane, &plane, -1.0f);
            if (collision_point_in_polygon(&polygons[*indices], point, &plane)) {
                float length = length3(plane);
                float distance = (plane[3] + dot3(plane, *point)) / length;
                if (sh3_magnitude_abs(distance) <= (*extent)[3] && distance < *best) {
                    *best = distance;
                    out->kind = 1;
                    sh3_copy_quad(&out->position, point);
                    sh3_copy_quad(&out->plane, &plane);
                    out->polygon = &polygons[*indices];
                }
            }
        }
    }
}

void collision_sphere_test_cylinders(Hit_1a69f0 *out, const Vector_1a5e20 *query, const Vector_1a5e20 *origin,
                  const Vector_1a5e20 *center, const float *limit,
                  const Shape *shapes, const volatile int *indices)
{
    Hit_1a69f0 hit;
    Vector_1a5e20 sphere;
    float distance;
    for (; *indices != -1; ++indices) {
        sh3_copy_quad(&sphere, center);
        sphere[3] = (*query)[3];
        if (collision_sphere_cylinder_test(&hit, &sphere, shapes[*indices].bounds)) {
            const Vector_1a5e20 *position = &hit.position;
            sh3_metric_squared3(&distance, origin, position);
            if (distance < *limit) {
                out->kind = 2;
                sh3_copy_quad(&out->position, position);
                sh3_zero_quad(&out->normal);
                out->surface = &shapes[*indices];
            }
        }
    }
}

void collision_sphere_test_dynamic_walls(Hit_1a7250 *out, const Vec4_1a6f70 *extent, const Vec4_1a6f70 *point,
                  float *best, unsigned int mask)
{
    int bank = 0;
    int i, j;

    bank = collision_dynamic_wall_write_bank ? 0 : 1;
    for (i = 0; i < collision_dynamic_wall_lists[bank].count; ++i) {
        for (j = 0; collision_dynamic_wall_lists[bank].lists[i][j].active; ++j) {
            if ((mask & collision_dynamic_wall_lists[bank].lists[i][j].flags) == 0) {
                Vec4_1a6f70 plane;
                collision_polygon_plane(&collision_dynamic_wall_lists[bank].lists[i][j], &plane);
                sh3_vu_scale4(&plane, &plane, -1.0f);
                if (collision_point_in_polygon(&collision_dynamic_wall_lists[bank].lists[i][j], point, &plane)) {
                    float distance = (plane[3] + (plane[0] * (*point)[0] + plane[1] * (*point)[1]
                        + plane[2] * (*point)[2]))
                        / sh3_unary_sqrt(plane[0] * plane[0] + plane[1] * plane[1] + plane[2] * plane[2]);
                    if (sh3_magnitude_abs(distance) <= (*extent)[3] && distance < *best) {
                        *best = distance;
                        out->kind = 1;
                        sh3_copy_quad(&out->position, point);
                        sh3_copy_quad(&out->plane, &plane);
                        out->polygon = &collision_dynamic_wall_lists[bank].lists[i][j];
                    }
                }
            }
        }
    }
}

static inline float length3_1a7450(const float *a)
{
    return sh3_unary_sqrt(a[0] * a[0] + a[1] * a[1] + a[2] * a[2]);
}
void collision_sphere_test_dynamic_floors(Hit_1a7250 *out, const Vec4_1a6f70 *extent, const Vec4_1a6f70 *point,
                  float *best, unsigned int mask)
{
    Vec4_1a6f70 plane;
    PolygonBank_1a7450 *table;
    int entryOffset;
    int i = 0;
    int listOffset = 0;
    int bank = 0;
    int selectOther = 1;
    int selector = collision_dynamic_floor_write_bank;

    bank = sh3_select_zero(selector, selectOther, bank);
    for (; i < (table = &collision_dynamic_floor_lists[bank])->count; listOffset += sizeof(void *), ++i) {
        const Polygon *polygon;
        const Polygon *volatile *list;
        unsigned int tableAddress = (unsigned int)table;
        for (entryOffset = 0; list = ((PolygonBank_1a7450 *)(tableAddress + listOffset))->lists,
               polygon = (const Polygon *)((const char *)*list + entryOffset),
               polygon->active; entryOffset += sizeof(Polygon)) {
            if ((mask & polygon->flags) == 0) {
                collision_polygon_plane(polygon, &plane);
                sh3_vu_scale4(&plane, &plane, -1.0f);
                if (collision_point_in_polygon((const Polygon *)((const char *)*list + entryOffset), point, &plane)) {
                    float distance = (plane[3] + dot3(plane, *point)) / length3_1a7450(plane);
                    if (distance <= (*extent)[3] && distance < *best) {
                        *best = distance;
                        out->kind = 1;
                        sh3_copy_quad(&out->position, point);
                        sh3_copy_quad(&out->plane, &plane);
                        out->polygon = (const Polygon *)((const char *)*list + entryOffset);
                    }
                }
            }
        }
    }
}

void collision_sphere_test_dynamic_extra(Hit_1a7250 *out, const Vec4_1a6f70 *extent, const Vec4_1a6f70 *point,
                  float *best, unsigned int mask)
{
    Vec4_1a6f70 plane;
    PolygonBank_1a7450 *table;
    int entryOffset;
    int i = 0;
    int listOffset = 0;
    int bank = 0;
    int selectOther = 1;
    int selector = collision_dynamic_floor_write_bank;
    bank = sh3_select_zero(selector, selectOther, bank);
    for (; i < (table = &collision_dynamic_extra_lists[bank])->count; listOffset += sizeof(void *), ++i) {
        const Polygon *polygon;
        const Polygon *volatile *list;
        unsigned int tableAddress = (unsigned int)table;
        for (entryOffset = 0; list = ((PolygonBank_1a7450 *)(tableAddress + listOffset))->lists,
               polygon = (const Polygon *)((const char *)*list + entryOffset),
               polygon->active; entryOffset += sizeof(Polygon)) {
            if ((mask & polygon->flags) == 0) {
                collision_polygon_plane(polygon, &plane);
                sh3_vu_scale4(&plane, &plane, -1.0f);
                if (collision_point_in_polygon((const Polygon *)((const char *)*list + entryOffset), point, &plane)) {
                    float distance = (plane[3] + dot3(plane, *point)) / length3_1a7450(plane);
                    if (distance <= (*extent)[3] && distance < *best) {
                        *best = distance;
                        out->kind = 1;
                        sh3_copy_quad(&out->position, point);
                        sh3_copy_quad(&out->plane, &plane);
                        out->polygon = (const Polygon *)((const char *)*list + entryOffset);
                    }
                }
            }
        }
    }
}

unsigned char collision_room_allows_body_offsets(void)
{
    int result0;
    unsigned char value2;

    result0 = map_get_room();
    value2 = *(unsigned char *)((collision_room_body_offset_table + result0));
    return value2;
}

int collision_ray_passes_through(int a0, int a1) {
    float t;

    if (a0 == 0) {
        return 0;
    }
    if (a1 == 0x200) {
        t = 0.5f;
    } else if (a1 == 0x800) {
        t = 0.2f;
    } else {
        return 0;
    }
    return math_random_float() < t;
}

static int collision_body_is_pair_excluded(int first, int second)
{
    unsigned int i, offset;
    const Pair *pair;
    for (i = 0, offset = 0;
         pair = (const Pair *)((const unsigned char *)collision_body_excluded_pairs + offset), i < collision_body_excluded_pair_count;
         offset += sizeof(Pair), ++i) {
        if ((pair->first == first && pair->second == second) ||
            (pair->second == first && pair->first == second))
            return 1;
    }
    return 0;
}
int collision_body_overlaps_any(char *id, const char *input)
{
    int one = 1;
    int i;
    int bank;
    int active;
    char scratch[0x40];

    active = collision_body_write_bank;
    bank = sh3_select_zero(active, one, 0);
    i = 0;
    for (; i < collision_body_counts[bank]; i++) {
        Entry_1a7930 *entry = &collision_bodies_alt[bank][i];
        int other = entry->id;
        if ((int)id != other && collision_body_is_pair_excluded((int)id, other) == 0) {
            if (collision_cylinder_cylinder_test(scratch, entry->shape, input + 0x10) != 0)
                return 1;
        }

    }
    return 0;
}

void collision_map_set_data(int x,int i) {
    extern int collision_map_data_slots[]; collision_map_data_slots[i]=x; }

int collision_map_is_loaded_at(const float position[4])
{
    extern Tile *collision_map_data_slots[16];
    const Tile *cell;
    float x = position[0], z = position[2];
    int i;
    for (i = 0; i < 16; ++i) {
        cell = collision_map_data_slots[i];
        if (cell && !cell->state) {
            float minX = cell->x, minZ = cell->z;
            float maxX = 20000.0f + minX, maxZ = 20000.0f + minZ;
            if (minX <= x && x < maxX && minZ <= z && z < maxZ)
                return 1;
        }
    }
    return 0;
}
