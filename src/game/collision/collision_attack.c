/* collision/collision_attack: 0x001a29f0 to 0x001a5090. The grouping is well supported. */

#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/vu-components-v1.h"
#include "ps2-helpers/vu-metric-v1.h"
#include "ps2-helpers/vu-metric-volatile-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/collision/collision_attack.h"
#include "game/save/game_data.h"

typedef union Vector Vector;

/* Copy the current record and advance the next insertion index. */
typedef struct { char data[0x50]; } Record;
typedef struct {
    int state;
    const void *key;
    char fields[56];
} Slot;
/* Entry tags and the purposes of the two compact fields are provisional. */
/* Turns the provisional hit list into contact entries. Field names are
   inferred. The entry list is assumed to have room for the new entries. */
union Vector {
    __int128 alignment;
    float axis[4];
    int id;
    unsigned int word;
};
typedef struct {
    char pad00[0xc];
    unsigned short category;
    char pad0e[0x12];
    Vector position;
} Object;
typedef struct {
    char pad00[8];
    unsigned flags;
} Surface;
typedef union {
    Vector vector;
    Object *object;
} HitPosition;
typedef struct {
    int kind;
    HitPosition position;
    Vector normal;
    Surface *surface;
} Hit;
typedef struct {
    unsigned short test_kind, attack_key;
    unsigned owner;
    char pad08[8];
    Vector first, second, third, fourth;
} Probe;
struct Entry1A {
    int kind;
    char pad04[0xc];
    int f10;
    char pad14[0xc];
    int f20;
    char pad24[0xc];
    struct {
        char pad0[0x8];
        int f08;
    } *surface;
    char pad34[0xc];
};
/* Inferred cancellation of duplicate and linked records. */
typedef struct {
    int state,owner,kind,data[9];
    unsigned short attack_shape,attack_key;
    int extra,other,end;
} Entry;
typedef struct {
    unsigned short test_kind, attack_key;
    unsigned owner;
} Key;
typedef struct {
    unsigned type;
    Vector first, second;
    unsigned value;
} Input;
typedef struct {
    unsigned state, owner, kind;
    Vector position, direction;
    unsigned short attack_shape, attack_key;
    unsigned char hit_option_byte;
    unsigned other;
} Row;
typedef struct { unsigned short test_kind, attack_key; int owner; } Owner;
typedef struct {
    int kind, data[3];
    Vector position, normal;
    union { int id; unsigned char flag; } surface;
    int extra[3];
} Hit_1a3890;
typedef struct {
    int state, owner, kind, pad;
    Vector position, direction;
    unsigned short attack_shape, attack_key;
    unsigned char hit_option_byte, bytes[3];
    int other, extra;
} Entry_1a3890;
typedef float Vec4[4] __attribute__((aligned(16)));
typedef struct {
    int kind;
    char other[0x3c];
} Hit_1a3b20;
typedef float Vector_1a3eb0[4] __attribute__((aligned(16)));
typedef struct {
    unsigned char type, has_fourth;
    unsigned char pad02[6];
    unsigned int flags;
    Vector_1a3eb0 vertex[4];
} Polygon;
typedef struct {
    int kind;
    Vector_1a3eb0 position;
    Vector_1a3eb0 normal;
    const Polygon *surface;
} Hit_1a3eb0;
typedef struct {
    unsigned char kind, quadrilateral;
    char beforeFlags[6];
    unsigned int flags;
    char beforePoints[4];
    Vec4 points[4];
} Polygon_1a4070;
typedef struct {
    int count;
    const Polygon_1a4070 *lists[32];
} Table;
typedef struct {
    int kind;
    Vec4 position, normal;
    const Polygon_1a4070 *surface;
} Hit_1a4070;
typedef struct {
    int count;
    const Polygon_1a4070 *lists[16];
} Table_1a4330;
typedef struct {
    int kind;
    char data[0x3c];
} Result;
typedef struct {
    char beforeLists[0x20];
    int listA[16], listB[16], listC[32], listD[16];
    int geometryA, geometryB, geometryC, other, geometryD;
} Model;
typedef struct {
    const char *model;
    unsigned char slot;
    char reserved[3];
} Entry_1a49d0;
typedef struct {
    int kind;
    Vector_1a3eb0 position;
    Vector_1a3eb0 normal;
    const void *object;
} Hit_1a5090;
/* One recorded contact. Unnamed bytes are unknown. */
typedef struct {
    int kind;
    unsigned char pad0[12];
    int id;
    unsigned char pad1[12];
    Vector_1a3eb0 position;
    Vector_1a3eb0 normal;
} RecordedHit;
/* One collision target. Two banks of 32 entries are stored back to back. */
typedef struct {
    unsigned char pad00[0x40];
    Vector_1a3eb0 volume[2];
    int id;
    unsigned char pad64[0xae];
    short active;
    unsigned char pad114[0xc];
} Target;
typedef struct {
    int kind;
    char data[0x3c];
} Result_1a4d20;
typedef struct {
    char beforeLists[0x20];
    int listA[16], listB[16], listC[32], listD[16];
    int geometryA, geometryB, geometryC, other, geometryD;
} Model_1a4d20;
typedef struct {
    const Model_1a4d20 *model;
    unsigned char slot;
    char reserved[3];
} Entry_1a4d20;

extern void *memcpy(void *, const void *, unsigned);
extern void collision_polygon_plane(const void *, Vector_1a3eb0 *);
extern int collision_segment_quad_test(void *, const Vector_1a3eb0 *, const Vector_1a3eb0 *, const Vector_1a3eb0 *, const Vector_1a3eb0 *, const Vector_1a3eb0 *, const Vector_1a3eb0 *);
extern int collision_segment_triangle_test(void *, const Vector_1a3eb0 *, const Vector_1a3eb0 *, const Vector_1a3eb0 *, const Vector_1a3eb0 *, const Vector_1a3eb0 *);
extern int collision_segment_cylinder_test(Hit_1a5090 *, const Vector_1a3eb0 *, const Vector_1a3eb0 *, const Vector_1a3eb0 *);
extern void collision_attack_record_hit(const Key *key, const Input *input, const Vector *block);
extern void collision_attack_record_hits(Owner *owner, Vector *pos);
extern void collision_attack_test_swing(Hit_1a3b20 *out, const void *context, const Vec4 *start, const Vec4 *end, const Vec4 *targetStart, const Vec4 *targetEnd);
extern void collision_attack_test_sphere_path(Hit_1a3b20 *out, const void *context, int mode, const void *options, const Vec4 *start, const Vec4 *end, int restricted, int filter);
extern void collision_ray_test_mesh(Hit_1a3eb0 *out, const Vector_1a3eb0 *start, const Vector_1a3eb0 *end, float *best, const Polygon *polygons, const volatile int *indices, unsigned int skip_flags, int filter);
extern void collision_ray_test_dynamic_walls(Hit_1a4070 *out, const Vec4 *start, const Vec4 *end, float *best, unsigned int mask, int filter);
extern void collision_ray_test_dynamic_floors(Hit_1a4070 *out, const Vec4 *start, const Vec4 *end, float *best, unsigned int mask, int filter);
extern void collision_ray_test_dynamic_extra(Hit_1a4070 *out, const Vec4 *start, const Vec4 *end, float *best, unsigned int mask, int filter);
extern void collision_attack_test_swing_all(const void *filter, const Vec4 *start, const Vec4 *end, const Vec4 *targetStart, const Vec4 *targetEnd);
extern int collision_attack_ray_test_all(const void *filter, const Vec4 *start, const Vec4 *end);
extern void collision_attack_ray_test_pass_through(const void *filter, const Vec4 *start, const Vec4 *end);
extern void FUN_001a4d30(const void *filter, const Vec4 *start, const Vec4 *end, unsigned int flags);
extern void collision_attack_ray_test_bodies(const Vector_1a3eb0 *start, const Vector_1a3eb0 *end, int ignore, float limit);
extern const Entry_1a49d0 *collision_map_get_cells_on_segment(const Vec4 *, const Vec4 *);
extern void collision_ray_test(void *, const void *, const void *, const void *, int);
extern void collision_ray_test_all(Hit_1a3b20 *, const void *, const Vec4 *, const Vec4 *, int);
extern void collision_ray_test_sphere_bodies(void *, int, void *, void *, void *, int, int);
extern void collision_sphere_test(Hit_1a3b20 *, const void *, const void *, const Vec4 *, const Vec4 *, int, int);
extern void collision_ray_test_cylinders(Result *, const Vec4 *, const Vec4 *, float *, const void *, const void *);
extern int collision_ray_passes_through(int, unsigned int);
extern void effect_request_bullet_impact(const void *, const void *, int);
extern void effect_bullet_hit_hook_empty(const Vector *, const Vector *, int);
extern void effect_set_beam_blade_hit_flash(void);
extern const float collision_attack_swing_fractions[5];
extern const float collision_attack_sphere_path_fractions[5];
extern const float collision_attack_swing_all_fractions[10];
extern Slot collision_hit_empty_record;
extern int collision_attack_queue_count;
extern struct Entry1A collision_attack_ray_hits_alt[];
extern int collision_attack_ray_hit_count;
extern Table_1a4330 collision_dynamic_extra_lists[2];
extern int collision_dynamic_extra_write_bank;
extern Table_1a4330 collision_dynamic_floor_lists[2];
extern int collision_dynamic_floor_write_bank;
extern Table collision_dynamic_wall_lists[2];
extern int collision_dynamic_wall_write_bank;
extern Target collision_bodies[2][32];
extern int collision_body_counts[2];
extern int collision_body_write_bank;
extern int collision_hit_count;
extern int collision_attack_ray_hit_count;

Record *collision_attack_queue_add(const Record *record)
{
    extern Record collision_attack_queue[];
    Record *result = memcpy(&collision_attack_queue[collision_attack_queue_count], record, sizeof *record);
    ++collision_attack_queue_count;
    return result;
}

Slot *collision_attack_get_next_hit(const void *key, const Slot *previous)
{
    extern Slot collision_hits[128];
    int count, i, offset;
    if (!previous)
        i = 0;
    else
        i = 1 - previous->state;
    count = collision_hit_count;
    offset = i * sizeof(Slot);
    goto check;
scan:
    {
        Slot *slot = (Slot *)((char *)collision_hits + offset);
        if (key == slot->key && slot->state > 0) {
            Slot *found = &collision_hits[i];
            found->state = -i;
            return found;
        }
    }
    offset += sizeof(Slot);
    ++i;
check:
    if (i < count)
        goto scan;
    return &collision_hit_empty_record;
}

/* SH3_RODATA 0x003bf350 */
void collision_attack_update(void)
{
    extern Probe collision_attack_queue[];
    Hit hit;
    Vector difference;
    int i, offset;

    collision_hit_count = 0;
    for (offset = 0, i = 0; i < collision_attack_queue_count; offset += sizeof(Probe), ++i) {
        Probe *probe = (Probe *)((char *)collision_attack_queue + offset);
        switch (probe->test_kind) {
        case 3: {
            const Vector *start = &probe->first;
            const Vector *end = &probe->fourth;

            collision_attack_test_swing((Hit_1a3b20 *)&hit, (void *)probe->owner, (float (*)[4])start, (float (*)[4])&probe->second, (float (*)[4])&probe->third, (float (*)[4])end);
            if (!hit.kind)
                break;
            sh3_vec_direction(start, end, &difference);
            collision_attack_record_hit((Key *)probe, (Input *)&hit, &difference);
            if (hit.kind != 3 && probe->attack_key == 0x25 && (hit.surface->flags & 0x40ea3)) {
                const Vector *normal;
                sh3_vec_direction(end, start, &difference);
                normal = &hit.normal;
                effect_request_bullet_impact(normal, &difference, 1);
                effect_request_bullet_impact(normal, &difference, 1);
                effect_request_bullet_impact(normal, &difference, 1);
                effect_request_bullet_impact(normal, &difference, 1);
            }
            break;
        }
        case 4: {
            const Vector *start = &probe->first;
            const Vector *end = &probe->second;

            collision_attack_ray_test(&hit, (const void *)probe->owner, start, end, 0);
            if (!hit.kind)
                break;
            sh3_vec_direction(start, end, &difference);
            collision_attack_record_hit((Key *)probe, (Input *)&hit, &difference);
            if (hit.kind == 1) {
                if (hit.surface->flags & 0x40ea3) {
                    effect_request_bullet_impact(&hit.position.vector, &hit.normal, 0);
                    effect_bullet_hit_hook_empty(&hit.position.vector, &hit.normal, 0);
                }
            } else if (hit.kind == 2) {
                if (hit.surface->flags & 0x40ea3) {
                    sh3_vec_direction(end, start, &difference);
                    effect_request_bullet_impact(&hit.position.vector, &difference, 0);
                    effect_bullet_hit_hook_empty(&hit.position.vector, &hit.normal, 0);
                }
            }
            break;
        }
        case 15: {
            const Vector *start = &probe->first;
            const Vector *end = &probe->second;

            collision_attack_ray_test(&hit, (const void *)probe->owner, start, end, 1);
            if (hit.kind) {
                sh3_vu_sub4(&difference, end, start);
                collision_attack_record_hit((Key *)probe, (Input *)&hit, &difference);
            }
            break;
        }
        case 5: {
            const Vector *start = &probe->first;
            const Vector *end = &probe->second;

            collision_attack_ray_test(&hit, (const void *)probe->owner, start, end, 0);
            if (!hit.kind)
                break;
            sh3_vec_direction(start, end, &difference);
            collision_attack_record_hit((Key *)probe, (Input *)&hit, &difference);
            if (hit.kind == 1) {
                if (hit.surface->flags & 0x40ea3)
                    effect_request_bullet_impact(&hit.position.vector, &hit.normal, 0);
            } else if (hit.kind == 2) {
                if (hit.surface->flags & 0x40ea3) {
                    sh3_vec_direction(end, start, &difference);
                    effect_request_bullet_impact(&hit.position.vector, &difference, 0);
                }
            }
            break;
        }
        case 6: {
            const Vector *start = &probe->first;
            const Vector *end = &probe->second;

            collision_attack_ray_test(&hit, (const void *)probe->owner, start, end, 1);
            if (hit.kind) {
                sh3_vu_sub4(&difference, end, start);
                collision_attack_record_hit((Key *)probe, (Input *)&hit, &difference);
            }
            break;
        }
        case 7:
        case 8: {
            const Vector *start = &probe->first;
            const Vector *end = &probe->second;

            collision_attack_ray_test(&hit, (const void *)probe->owner, start, end, 0);
            if (hit.kind == 3 && hit.position.object->category != 0x100 &&
                hit.position.object->category != 0x180)
                break;
            if (hit.kind) {
                sh3_vu_sub4(&difference, end, start);
                collision_attack_record_hit((Key *)probe, (Input *)&hit, &difference);
            }
            break;
        }
        case 2: {
            const Vector *first = &probe->first;
            const Vector *second = &probe->second;
            const Vector *fourth = &probe->fourth;

            collision_attack_test_swing_all((void *)probe->owner, (float (*)[4])first, (float (*)[4])second, (float (*)[4])&probe->third, (float (*)[4])fourth);
            if (probe->attack_key == 0x28 || probe->attack_key == 0x29 ||
                probe->attack_key == 0x2a || probe->attack_key == 0x2b ||
                probe->attack_key == 0x2e || probe->attack_key == 0x2f) {
                sh3_vec_direction(second, first, &difference);
                collision_attack_beam_hit_effects((int *)&difference);
            }
            sh3_vec_direction(second, fourth, &difference);
            collision_attack_record_hits((Owner *)probe, &difference);
            break;
        }
        case 9: {
            const Vector *start = &probe->first;
            const Vector *end = &probe->second;

            collision_attack_ray_test_pass_through((const void *)probe->owner, (const Vec4 *)start, (const Vec4 *)end);
            sh3_vec_direction(end, start, &difference);
            sh3_vec_direction(start, end, &difference);
            collision_attack_record_hits((Owner *)probe, &difference);
            break;
        }
        case 11: {
            const Vector *start = &probe->second;
            const Vector *end = &probe->third;

            collision_attack_ray_test_thick((void *)(&hit), probe->owner, 1, (void *)(&probe->first), (void *)start, (void *)end, 0);
            if (hit.kind) {
                sh3_vu_sub4(&difference, end, start);
                collision_attack_record_hit((Key *)probe, (Input *)&hit, &difference);
            }
            break;
        }
        case 12: {
            const Vector *start = &probe->second;
            const Vector *end = &probe->third;

            collision_attack_test_sphere_path((Hit_1a3b20 *)&hit, (void *)probe->owner, 1, &probe->first, (float (*)[4])start, (float (*)[4])end, 1, 1);
            if (hit.kind) {
                sh3_vu_sub4(&difference, end, start);
                collision_attack_record_hit((Key *)probe, (Input *)&hit, &difference);
            }
            break;
        }
        case 13: {
            const Vector *end = &probe->third;

            collision_attack_test_sphere_path((Hit_1a3b20 *)&hit, (void *)probe->owner, 1, &probe->first, (float (*)[4])&probe->second, (float (*)[4])end, 0, 1);
            if (hit.kind) {
                sh3_vec_direction(end, &hit.position.object->position, &difference);
                collision_attack_record_hit((Key *)probe, (Input *)&hit, &difference);
            }
            break;
        }
        case 14: {
            const Vector *start = &probe->second;
            const Vector *end = &probe->third;

            collision_attack_test_sphere_path((Hit_1a3b20 *)&hit, (void *)probe->owner, 1, &probe->first, (float (*)[4])start, (float (*)[4])end, 1, 0);
            if (hit.kind) {
                sh3_vu_sub4(&difference, end, start);
                collision_attack_record_hit((Key *)probe, (Input *)&hit, &difference);
            }
            break;
        }
        }
    }

    collision_attack_resolve_trades();
}

void collision_attack_beam_hit_effects(int *a0) {
    int i;
    for (i = 0; i < collision_attack_ray_hit_count; i++) {
        struct Entry1A *e = &collision_attack_ray_hits_alt[i];
        switch (e->kind) {
        case 1:
            if (e->surface->f08 & 0x40ea3) {
                effect_request_bullet_impact(&e->f10, &e->f20, 0);
            }
            effect_set_beam_blade_hit_flash();
            break;
        case 2:
            if (e->surface->f08 & 0x40ea3) {
                effect_request_bullet_impact(&e->f10, a0, 0);
            }
            effect_set_beam_blade_hit_flash();
            break;
        case 3: {
            int j;
            for (j = 0; j < i; j++) {
                if (e->f10 == collision_attack_ray_hits_alt[j].f10) {
                    j = -1;
                    break;
                }
            }
            if (j != -1) {
                effect_request_bullet_impact(&e->f20, a0, 0);
            }
            break;
        }
        }
    }
}

void collision_attack_resolve_trades(void)
{
    extern Entry collision_hits[];
    int i,j,k;
    for (i=0;i<collision_hit_count;++i) {
        if(collision_hits[i].state<=0) continue;
        if((collision_hits[i].attack_shape==8 || collision_hits[i].attack_shape==7) && collision_hits[i].kind==1) {
            for(j=0;j<collision_hit_count;++j) {
                if(collision_hits[j].state>0 && i!=j && collision_hits[j].kind==4 && collision_hits[i].owner==collision_hits[j].owner) {
                    collision_hits[i].state=-1;
                    break;
                }
            }
            if(collision_hits[i].state==-1) {
                for(j=0;j<collision_hit_count;++j) {
                    if(collision_hits[j].state>0 && i!=j && collision_hits[j].kind==4 && collision_hits[i].owner==collision_hits[j].other)
                        collision_hits[j].state=-1;
                }
            }
        }
        if(collision_hits[i].kind==4 && (collision_hits[i].attack_shape==8 || collision_hits[i].attack_shape==7) && collision_hits[i].state>0) {
            for(j=0;j<collision_hit_count;++j) {
                if(collision_hits[j].state>0 && i!=j && collision_hits[j].kind==4 && collision_hits[i].owner==collision_hits[j].owner) {
                    collision_hits[i].state=-1;
                    for(k=0;k<collision_hit_count;++k) {
                        if(collision_hits[k].state>0 && i!=k && (collision_hits[k].attack_shape==8 || collision_hits[k].attack_shape==7) &&
                           collision_hits[k].kind==1 && collision_hits[k].other==collision_hits[i].owner)
                            collision_hits[k].state=-1;
                    }
                }
            }
        }
    }
}

void collision_attack_record_hit(const Key *key, const Input *input, const Vector *block)
{
    extern Row collision_hits[];
    switch (input->type) {
    case 1:
        collision_hits[collision_hit_count].state = 1;
        collision_hits[collision_hit_count].owner = key->owner;
        collision_hits[collision_hit_count].kind = 2;
        collision_hits[collision_hit_count].attack_shape = key->test_kind;
        collision_hits[collision_hit_count].attack_key = key->attack_key;
        sh3_copy_quad(&collision_hits[collision_hit_count].position, &input->first);
        collision_hits[collision_hit_count].other = input->value;
        ++collision_hit_count;
        break;
    case 2:
        collision_hits[collision_hit_count].state = 1;
        collision_hits[collision_hit_count].owner = key->owner;
        collision_hits[collision_hit_count].kind = 3;
        collision_hits[collision_hit_count].attack_shape = key->test_kind;
        collision_hits[collision_hit_count].attack_key = key->attack_key;
        sh3_copy_quad(&collision_hits[collision_hit_count].position, &input->first);
        collision_hits[collision_hit_count].other = input->value;
        ++collision_hit_count;
        break;
    case 3:
        collision_hits[collision_hit_count].state = 1;
        collision_hits[collision_hit_count].owner = key->owner;
        collision_hits[collision_hit_count].kind = 1;
        sh3_copy_quad(&collision_hits[collision_hit_count].position, &input->second);
        collision_hits[collision_hit_count].attack_shape = key->test_kind;
        collision_hits[collision_hit_count].attack_key = key->attack_key;
        collision_hits[collision_hit_count].other = input->first.word;
        collision_hits[collision_hit_count].hit_option_byte = input->value;
        ++collision_hit_count;

        collision_hits[collision_hit_count].state = 1;
        collision_hits[collision_hit_count].owner = input->first.word;
        collision_hits[collision_hit_count].kind = 4;
        sh3_copy_quad(&collision_hits[collision_hit_count].position, &input->second);
        sh3_copy_quad(&collision_hits[collision_hit_count].direction, block);
        collision_hits[collision_hit_count].attack_shape = key->test_kind;
        collision_hits[collision_hit_count].attack_key = key->attack_key;
        collision_hits[collision_hit_count].other = key->owner;
        collision_hits[collision_hit_count].hit_option_byte = input->value;
        ++collision_hit_count;
        break;
    }
}

void collision_attack_record_hits(Owner *owner, Vector *pos)
{
    extern Entry_1a3890 collision_hits[];
    extern Hit_1a3890 collision_attack_ray_hits[];
    int i, j;

    for (i = 0; i < collision_attack_ray_hit_count; i++) {
        switch (collision_attack_ray_hits[i].kind) {
        case 1:
            collision_hits[collision_hit_count].state = 1;
            collision_hits[collision_hit_count].owner = owner->owner;
            collision_hits[collision_hit_count].kind = 2;
            collision_hits[collision_hit_count].attack_shape = owner->test_kind;
            collision_hits[collision_hit_count].attack_key = owner->attack_key;
            sh3_copy_quad(&collision_hits[collision_hit_count].position, &collision_attack_ray_hits[i].position);
            collision_hits[collision_hit_count].other = collision_attack_ray_hits[i].surface.id;
            ++collision_hit_count;
            break;
        case 2:
            collision_hits[collision_hit_count].state = 1;
            collision_hits[collision_hit_count].owner = owner->owner;
            collision_hits[collision_hit_count].kind = 3;
            collision_hits[collision_hit_count].attack_shape = owner->test_kind;
            collision_hits[collision_hit_count].attack_key = owner->attack_key;
            sh3_copy_quad(&collision_hits[collision_hit_count].position, &collision_attack_ray_hits[i].position);
            collision_hits[collision_hit_count].other = collision_attack_ray_hits[i].surface.id;
            ++collision_hit_count;
            break;
        case 3:
            /* Skip an id that an earlier hit already reported. */
            for (j = 0; j < i; j++) {
                if (collision_attack_ray_hits[i].position.id == collision_attack_ray_hits[j].position.id) {
                    j = -1;
                    break;
                }
            }
            if (j == -1)
                break;
            collision_hits[collision_hit_count].state = 1;
            collision_hits[collision_hit_count].owner = owner->owner;
            collision_hits[collision_hit_count].kind = 1;
            sh3_copy_quad(&collision_hits[collision_hit_count].position, &collision_attack_ray_hits[i].normal);
            collision_hits[collision_hit_count].other = collision_attack_ray_hits[i].position.id;
            collision_hits[collision_hit_count].attack_shape = owner->test_kind;
            collision_hits[collision_hit_count].attack_key = owner->attack_key;
            collision_hits[collision_hit_count].hit_option_byte = collision_attack_ray_hits[i].surface.flag;
            ++collision_hit_count;
            collision_hits[collision_hit_count].state = 1;
            collision_hits[collision_hit_count].owner = collision_attack_ray_hits[i].position.id;
            collision_hits[collision_hit_count].kind = 4;
            sh3_copy_quad(&collision_hits[collision_hit_count].position, &collision_attack_ray_hits[i].normal);
            sh3_copy_quad(&collision_hits[collision_hit_count].direction, pos);
            collision_hits[collision_hit_count].attack_shape = owner->test_kind;
            collision_hits[collision_hit_count].attack_key = owner->attack_key;
            collision_hits[collision_hit_count].other = owner->owner;
            collision_hits[collision_hit_count].hit_option_byte = collision_attack_ray_hits[i].surface.flag;
            ++collision_hit_count;
            break;
        }
    }
}

void collision_attack_test_swing(Hit_1a3b20 *out, const void *context, const Vec4 *start, const Vec4 *end,
                  const Vec4 *targetStart, const Vec4 *targetEnd)
{
    Vec4 currentStart, currentEnd, delta;
    Vec4 *first, *second;
    int i = 0;
    int offset = 0;
    do {
        float fraction;
        sh3_vu_sub4(&delta, targetStart, start);
        fraction = *(const float *)((const char *)collision_attack_swing_fractions + offset);
        sh3_vu_scale4(&delta, &delta, fraction);
        sh3_vu_add4(first = &currentStart, &delta, start);
        sh3_vu_sub4(&delta, targetEnd, end);
        sh3_vu_scale4(&delta, &delta, fraction);
        sh3_vu_add4(second = &currentEnd, &delta, end);
        collision_ray_test_all(out, context, first, second, 0);
        if (game_data_get_action_level() >= 3) {
            if (out->kind == 3)
                break;
        } else if (out->kind != 0) {
            break;
        }
        ++i;
        offset += sizeof(float);
    } while (i < 5);
}

void collision_attack_test_sphere_path(Hit_1a3b20 *out, const void *context, int mode, const void *options,
                  const Vec4 *start, const Vec4 *end, int restricted, int filter)
{
    Vec4 point, delta;
    Vec4 *sample;
    int i = 0;
    int offset = 0;
    do {
        sh3_vu_sub4(&delta, end, start);
        sh3_vu_scale4(&delta, &delta, *(const float *)((const char *)collision_attack_sphere_path_fractions + offset));
        sh3_vu_add4(sample = &point, &delta, start);
        if (restricted) {
            switch (mode) {
            case 1:
                collision_sphere_test(out, context, options, start, sample, 0x1b9a00, filter);
                break;
            case 0:
                collision_sphere_test(out, context, options, start, sample, 0x1b9000, filter);
                break;
            }
            if (out->kind)
                break;
        } else {
            collision_sphere_test(out, context, options, start, sample, -1, filter);
            if (out->kind)
                break;
        }
        ++i;
        offset += sizeof(float);
    } while (i < 5);
}

void collision_attack_ray_test_thick(char *arg0, int arg1, int arg2, char *arg3, char *arg4, char *arg5, int arg6)
{
    switch (arg2) {
    case 1:
        collision_ray_test_sphere_bodies((void *)arg0, arg1, (void *)arg3, (void *)arg4, (void *)arg5, 0x1b9a00, arg6);
        break;
    case 0:
        collision_ray_test_sphere_bodies((void *)arg0, arg1, (void *)arg3, (void *)arg4, (void *)arg5, 0x1b9000, arg6);
        break;
    }
}

void collision_attack_ray_test(void *a, const void *b, const void *c, const void *d, int flag) {
    unsigned int v = 0;
    if (flag != 0) {
        v |= 0x0100041f;
    } else {
        v |= 0x0100021f;
    }
    collision_ray_test(a, b, c, d, v);
}

static inline int testTriangle(Hit_1a3eb0 *result, const Vector_1a3eb0 *start, const Vector_1a3eb0 *end, const Polygon *poly)
{
    return collision_segment_triangle_test(result, start, end, &poly->vertex[0],
                                 &poly->vertex[1], &poly->vertex[2]);
}
static inline int testQuad(Hit_1a3eb0 *result, const Vector_1a3eb0 *start, const Vector_1a3eb0 *end, const Polygon *poly)
{
    return collision_segment_quad_test(result, start, end, &poly->vertex[0],
                                 &poly->vertex[1], &poly->vertex[2], &poly->vertex[3]);
}
void collision_ray_test_mesh(Hit_1a3eb0 *out, const Vector_1a3eb0 *start, const Vector_1a3eb0 *end,
                  float *best, const Polygon *polygons, const volatile int *indices,
                  unsigned int skip_flags, int filter)
{
    Hit_1a3eb0 hit;
    float distance;
    for (; *indices != -1; ++indices) {
        unsigned int offset = *indices * sizeof(Polygon);
        const Polygon *first = (const Polygon *)(offset + (unsigned int)polygons);
        unsigned int flags = first->flags;
        const Polygon *poly;
        int found;
        if ((skip_flags & flags) != 0 || collision_ray_passes_through(filter, flags))
            continue;

        offset = *indices * sizeof(Polygon);
        poly = (const Polygon *)(offset + (unsigned int)polygons);
        found = poly->has_fourth == 0 ? testTriangle(&hit, start, end, poly)
                                      : testQuad(&hit, start, end, poly);
        if (found) {
            const Vector_1a3eb0 *position = &hit.position;
            sh3_metric_squared3(&distance, start, position);
            if (distance < *best) {
                *best = distance;
                out->kind = 1;
                sh3_copy_quad(&out->position, position);
                collision_polygon_plane(&polygons[*indices], &out->normal);
                out->surface = &polygons[*indices];
            }
        }
    }
}

void collision_ray_test_dynamic_walls(Hit_1a4070 *out, const Vec4 *start, const Vec4 *end,
                  float *best, unsigned int mask, int filter)
{
    Hit_1a4070 hit;
    float distance;
    int i, j, bank;
    /* This copy of end was chosen to fit the registers. */
    const Vec4 *target = end;

    if (collision_dynamic_wall_write_bank != 0)
        bank = 0;
    else
        bank = 1;

    for (i = 0; i < collision_dynamic_wall_lists[bank].count; ++i) {
        for (j = 0; collision_dynamic_wall_lists[bank].lists[i][j].kind != 0; ++j) {
            unsigned int flags = collision_dynamic_wall_lists[bank].lists[i][j].flags;
            if ((mask & flags) == 0 && !collision_ray_passes_through(filter, flags)) {
                const Polygon_1a4070 *polygon = collision_dynamic_wall_lists[bank].lists[i];
                int found;
                if (polygon[j].quadrilateral == 0) {
                    found = collision_segment_triangle_test(&hit, start, target,
                                        &polygon[j].points[0], &polygon[j].points[1],
                                        &polygon[j].points[2]);
                } else {
                    found = collision_segment_quad_test(&hit, start, target,
                                        &polygon[j].points[0], &polygon[j].points[1],
                                        &polygon[j].points[2], &polygon[j].points[3]);
                }
                if (found) {
                    const Vec4 *position = &hit.position;
                    sh3_metric_squared3_volatile(&distance, start, position);
                    if (distance < *best) {
                        *best = distance;
                        out->kind = 1;
                        sh3_copy_quad(&out->position, position);
                        collision_polygon_plane(&collision_dynamic_wall_lists[bank].lists[i][j], &out->normal);
                        out->surface = &collision_dynamic_wall_lists[bank].lists[i][j];
                    }
                }
            }
        }
    }
}

void collision_ray_test_dynamic_floors(Hit_1a4070 *out, const Vec4 *start, const Vec4 *end,
                  float *best, unsigned int mask, int filter)
{
    Hit_1a4070 hit;
    float distance;
    int i, j, bank;
    /* This copy of end was chosen to fit the registers. */
    const Vec4 *target = end;

    if (collision_dynamic_floor_write_bank != 0)
        bank = 0;
    else
        bank = 1;

    for (i = 0; i < collision_dynamic_floor_lists[bank].count; ++i) {
        for (j = 0; collision_dynamic_floor_lists[bank].lists[i][j].kind != 0; ++j) {
            unsigned int flags = collision_dynamic_floor_lists[bank].lists[i][j].flags;
            if ((mask & flags) == 0 && !collision_ray_passes_through(filter, flags)) {
                const Polygon_1a4070 *polygon = collision_dynamic_floor_lists[bank].lists[i];
                int found;
                if (polygon[j].quadrilateral == 0) {
                    found = collision_segment_triangle_test(&hit, start, target,
                                        &polygon[j].points[0], &polygon[j].points[1],
                                        &polygon[j].points[2]);
                } else {
                    found = collision_segment_quad_test(&hit, start, target,
                                        &polygon[j].points[0], &polygon[j].points[1],
                                        &polygon[j].points[2], &polygon[j].points[3]);
                }
                if (found) {
                    const Vec4 *position = &hit.position;
                    sh3_metric_squared3_volatile(&distance, start, position);
                    if (distance < *best) {
                        *best = distance;
                        out->kind = 1;
                        sh3_copy_quad(&out->position, position);
                        collision_polygon_plane(&collision_dynamic_floor_lists[bank].lists[i][j], &out->normal);
                        out->surface = &collision_dynamic_floor_lists[bank].lists[i][j];
                    }
                }
            }
        }
    }
}

void collision_ray_test_dynamic_extra(Hit_1a4070 *out, const Vec4 *start, const Vec4 *end,
                  float *best, unsigned int mask, int filter)
{
    Hit_1a4070 hit;
    float distance;
    int i, j, bank;
    /* This copy of end was chosen to fit the registers. */
    const Vec4 *target = end;

    if (collision_dynamic_extra_write_bank != 0)
        bank = 0;
    else
        bank = 1;

    for (i = 0; i < collision_dynamic_extra_lists[bank].count; ++i) {
        for (j = 0; collision_dynamic_extra_lists[bank].lists[i][j].kind != 0; ++j) {
            unsigned int flags = collision_dynamic_extra_lists[bank].lists[i][j].flags;
            if ((mask & flags) == 0 && !collision_ray_passes_through(filter, flags)) {
                const Polygon_1a4070 *polygon = collision_dynamic_extra_lists[bank].lists[i];
                int found;
                if (polygon[j].quadrilateral == 0) {
                    found = collision_segment_triangle_test(&hit, start, target,
                                        &polygon[j].points[0], &polygon[j].points[1],
                                        &polygon[j].points[2]);
                } else {
                    found = collision_segment_quad_test(&hit, start, target,
                                        &polygon[j].points[0], &polygon[j].points[1],
                                        &polygon[j].points[2], &polygon[j].points[3]);
                }
                if (found) {
                    const Vec4 *position = &hit.position;
                    sh3_metric_squared3_volatile(&distance, start, position);
                    if (distance < *best) {
                        *best = distance;
                        out->kind = 1;
                        sh3_copy_quad(&out->position, position);
                        collision_polygon_plane(&collision_dynamic_extra_lists[bank].lists[i][j], &out->normal);
                        out->surface = &collision_dynamic_extra_lists[bank].lists[i][j];
                    }
                }
            }
        }
    }
}

void collision_attack_test_swing_all(const void *filter, const Vec4 *start, const Vec4 *end,
                  const Vec4 *targetStart, const Vec4 *targetEnd)
{
    Vec4 currentStart, currentEnd, delta;
    Vec4 *first, *second;
    int i = 0;
    int offset;
    collision_attack_ray_hit_count = 0;
    offset = 0;
    do {
        float fraction;
        sh3_vu_sub4(&delta, targetStart, start);
        fraction = *(const float *)((const char *)collision_attack_swing_all_fractions + offset);
        sh3_vu_scale4(&delta, &delta, fraction);
        sh3_vu_add4(first = &currentStart, &delta, start);
        sh3_vu_sub4(&delta, targetEnd, end);
        sh3_vu_scale4(&delta, &delta, fraction);
        sh3_vu_add4(second = &currentEnd, &delta, end);
        if (collision_attack_ray_test_all(filter, first, second))
            break;
        ++i;
        offset += sizeof(float);
    } while (i < 10);
}

int collision_attack_ray_test_all(const void *filter, const Vec4 *start, const Vec4 *end)
{
    extern Result collision_attack_ray_hits[];
    /* The declaration order of these locals was chosen to fit the registers. */
    float limit;
    const Entry_1a49d0 *entry;
    const Entry_1a49d0 *entries;
    int found = 0;

    sh3_metric_squared3_volatile(&limit, start, end);
    collision_attack_ray_hits[collision_attack_ray_hit_count].kind = 0;
    entry = collision_map_get_cells_on_segment(start, end);
    entries = entry;
    collision_ray_test_dynamic_walls((Hit_1a4070 *)&collision_attack_ray_hits[collision_attack_ray_hit_count], start, end, &limit, 0x199000, 0);
    collision_ray_test_dynamic_floors((Hit_1a4070 *)&collision_attack_ray_hits[collision_attack_ray_hit_count], start, end, &limit, 0x21000, 0);
    collision_ray_test_dynamic_extra((Hit_1a4070 *)&collision_attack_ray_hits[collision_attack_ray_hit_count], start, end, &limit, 0x1000, 0);
    if (entry->model) {
        for (; entry->model; ++entry) {
            const void *polygons;
            const void *rows;
            int slot;
            const char *model;

            model = entry->model;
            slot = entry->slot;
            polygons = model + ((const Model *)model)->geometryA;
            rows = model + ((const Model *)model)->listA[slot];
            collision_ray_test_mesh((Hit_1a3eb0 *)&collision_attack_ray_hits[collision_attack_ray_hit_count], start, end, &limit, polygons, rows, 0x1a1000, 0);
        }
        for (entry = entries; entry->model; ++entry) {
            const void *polygons;
            const void *rows;
            int slot;
            const char *model;

            model = entry->model;
            slot = entry->slot;
            polygons = model + ((const Model *)model)->geometryB;
            rows = model + ((const Model *)model)->listB[slot];
            collision_ray_test_mesh((Hit_1a3eb0 *)&collision_attack_ray_hits[collision_attack_ray_hit_count], start, end, &limit, polygons, rows, 0x189000, 0);
        }
        for (entry = entries; entry->model; ++entry) {
            const void *polygons;
            const void *rows;
            int slot;
            const char *model;

            model = entry->model;
            slot = entry->slot;
            polygons = model + ((const Model *)model)->geometryC;
            rows = model + ((const Model *)model)->listC[slot];
            collision_ray_test_mesh((Hit_1a3eb0 *)&collision_attack_ray_hits[collision_attack_ray_hit_count], start, end, &limit, polygons, rows, 0x181000, 0);
        }
        for (entry = entries; entry->model; ++entry) {
            const void *polygons;
            const void *rows;
            int slot;
            const char *model;

            model = entry->model;
            slot = entry->slot;
            polygons = model + ((const Model *)model)->geometryD;
            rows = model + ((const Model *)model)->listD[slot];
            collision_ray_test_cylinders(&collision_attack_ray_hits[collision_attack_ray_hit_count], start, end, &limit, polygons, rows);
        }
    }
    if (collision_attack_ray_hits[collision_attack_ray_hit_count].kind) {
        ++collision_attack_ray_hit_count;
        found = 1;
    }
    collision_attack_ray_test_bodies((const Vector_1a3eb0 *)start, (const Vector_1a3eb0 *)end, (int)filter, limit);
    return found;
}

/* SH3_TAIL_ENTRY 0x001a4d30 */
void collision_attack_ray_test_pass_through(const void *filter, const Vec4 *start, const Vec4 *end)
{
    collision_attack_ray_hit_count = 0;
    FUN_001a4d30(filter, start, end, 0x1000000u);
}

void FUN_001a4d30(const void *filter, const Vec4 *start, const Vec4 *end, unsigned int flags)
{
    extern Result_1a4d20 collision_attack_ray_hits[];
    /* The declaration order of these locals was chosen to fit the registers. */
    float limit;
    const Entry_1a4d20 *entry;
    const Entry_1a4d20 *entries;
    int include_models;

    sh3_metric_squared3_volatile(&limit, start, end);
    collision_attack_ray_hits[collision_attack_ray_hit_count].kind = 0;
    entry = (const Entry_1a4d20 *)collision_map_get_cells_on_segment(start, end);
    entries = entry;
    if (flags & 0x1000000u)
        include_models = 1;
    else
        include_models = 0;
    collision_ray_test_dynamic_walls((Hit_1a4070 *)(&collision_attack_ray_hits[collision_attack_ray_hit_count]), start, end, &limit, 0x199a00, include_models);
    collision_ray_test_dynamic_floors((Hit_1a4070 *)(&collision_attack_ray_hits[collision_attack_ray_hit_count]), start, end, &limit, 0x1a9a00, include_models);
    collision_ray_test_dynamic_extra((Hit_1a4070 *)(&collision_attack_ray_hits[collision_attack_ray_hit_count]), start, end, &limit, 0x1a00, include_models);
    if (entry->model) {
        for (; entry->model; ++entry) {
            const void *polygons;
            const void *rows;
            int slot;
            const char *model;

            model = (const char *)entry->model;
            slot = entry->slot;
            polygons = model + ((const Model_1a4d20 *)model)->geometryA;
            rows = model + ((const Model_1a4d20 *)model)->listA[slot];
            collision_ray_test_mesh((Hit_1a3eb0 *)(&collision_attack_ray_hits[collision_attack_ray_hit_count]), (const Vector_1a3eb0 *)start, (const Vector_1a3eb0 *)end, &limit, (const Polygon *)polygons, (const volatile int *)rows, 0x1a9a00, include_models);
        }
        for (entry = entries; entry->model; ++entry) {
            const void *polygons;
            const void *rows;
            int slot;
            const char *model;

            model = (const char *)entry->model;
            slot = entry->slot;
            polygons = model + ((const Model_1a4d20 *)model)->geometryB;
            rows = model + ((const Model_1a4d20 *)model)->listB[slot];
            collision_ray_test_mesh((Hit_1a3eb0 *)(&collision_attack_ray_hits[collision_attack_ray_hit_count]), (const Vector_1a3eb0 *)start, (const Vector_1a3eb0 *)end, &limit, (const Polygon *)polygons, (const volatile int *)rows, 0x189a00, include_models);
        }
        for (entry = entries; entry->model; ++entry) {
            const void *polygons;
            const void *rows;
            int slot;
            const char *model;

            model = (const char *)entry->model;
            slot = entry->slot;
            polygons = model + ((const Model_1a4d20 *)model)->geometryC;
            rows = model + ((const Model_1a4d20 *)model)->listC[slot];
            collision_ray_test_mesh((Hit_1a3eb0 *)(&collision_attack_ray_hits[collision_attack_ray_hit_count]), (const Vector_1a3eb0 *)start, (const Vector_1a3eb0 *)end, &limit, (const Polygon *)polygons, (const volatile int *)rows, 0x189a00, include_models);
        }
        for (entry = entries; entry->model; ++entry) {
            const void *polygons;
            const void *rows;
            int slot;
            const char *model;

            model = (const char *)entry->model;
            slot = entry->slot;
            polygons = model + ((const Model_1a4d20 *)model)->geometryD;
            rows = model + ((const Model_1a4d20 *)model)->listD[slot];
            collision_ray_test_cylinders((Result *)(&collision_attack_ray_hits[collision_attack_ray_hit_count]), start, end, &limit, polygons, rows);
        }
    }
    if (collision_attack_ray_hits[collision_attack_ray_hit_count].kind)
        ++collision_attack_ray_hit_count;
    collision_attack_ray_test_bodies((const Vector_1a3eb0 *)start, (const Vector_1a3eb0 *)end, (int)filter, limit);
}

void collision_attack_ray_test_bodies(const Vector_1a3eb0 *start, const Vector_1a3eb0 *end, int ignore, float limit)
{
    extern RecordedHit collision_attack_ray_hits[64];
    Hit_1a5090 hit;
    float distance;
    int i, bank;

    if (collision_body_write_bank)
        bank = 0;
    else
        bank = 1;

    for (i = 0; i < collision_body_counts[bank]; i++) {
        if (ignore != collision_bodies[bank][i].id && collision_bodies[bank][i].active) {
            if (collision_segment_cylinder_test(&hit, start, end, collision_bodies[bank][i].volume)) {
                sh3_metric_squared3_volatile(&distance, start, &hit.position);
                if (distance < limit) {
                    collision_attack_ray_hits[collision_attack_ray_hit_count].kind = 3;
                    sh3_copy_quad(&collision_attack_ray_hits[collision_attack_ray_hit_count].position, &hit.position);
                    collision_attack_ray_hits[collision_attack_ray_hit_count].id = collision_bodies[bank][i].id;
                    collision_attack_ray_hit_count++;
                }
            }
        }
    }
}
