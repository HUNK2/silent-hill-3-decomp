/* animation/cluster_animation: 0x001403d0 to 0x00140c30. The grouping is well supported. */

#include "game/animation/cluster_animation.h"
#include "game/cutscene/cutscene_cluster_animation.h"
#include "game/cutscene/cutscene_stream.h"
#include "game/model/character_model_draw.h"

typedef union {
    unsigned magic;
    unsigned short words[5];
} Header;
typedef struct {
    const Header *header;
    char reserved0;
    unsigned char count;
    char reserved1;
    unsigned char loaded;
    int position;
    int *values;
} Table;
typedef struct { int h[4]; int off[]; } S;
typedef struct { char pad[5]; unsigned char count; char extra[6]; int *values; } Table_140430;
typedef struct {
    unsigned short x;
    short y;
} Key;
typedef struct {
    unsigned short count;
    Key keys[1];
} Curve;
typedef struct { int f0; signed char f4; signed char f5; short f6; int f8; unsigned char *fC; } Entry;
struct Sub140A {
    char pad0[0x4];
    unsigned short f04;
};
struct Obj140 {
    struct Sub140A *f00;
    unsigned char f04;
    char pad05[0x2];
    unsigned char f07;
    int f08;
    float *f0c;
};
struct Param140 {
    char pad0[0xc];
    unsigned short kind;
    unsigned short id;
};
typedef float (*InterpFn)(int, int, int, float);
typedef struct { char pad[5]; unsigned char count; char extra[6]; float *values; } Table_140a50;

extern void debug_printf(const char *, ...);
extern int abs(int value);
extern void memset(void *, int, int);
extern void *character_find(int, int);
static unsigned cluster_anim_get_magic(const Header *header);
static unsigned cluster_anim_get_cluster_count(const Header *header);
extern unsigned short cluster_anim_get_frame_count(unsigned short *p);
extern char *cluster_anim_get_curve(S *p,int i);
extern void cluster_anim_clear_weights(Table_140430 *p);
extern Entry *cluster_anim_init_work(int type, int idx);
extern void cluster_anim_set(Table *table, const Header *data);
extern InterpFn cluster_anim_curve_table[];
extern const char cluster_anim_illegal_data_text[];
extern const char cluster_anim_count_mismatch_text[];

static unsigned cluster_anim_get_magic(const Header *header)
{
    return header->magic;
}

static unsigned cluster_anim_get_cluster_count(const Header *header)
{
    return header->words[4];
}

void cluster_anim_set(Table *table, const Header *data)
{
    if (table) {
        if (data == 0) {
            table->header = 0;
            cluster_anim_clear_weights((Table_140430 *)table);
        } else {
            unsigned magic = cluster_anim_get_magic(data);
            if (magic != 0x29843918u && magic != 0x29853918u) {
                debug_printf(cluster_anim_illegal_data_text);
            } else {
                unsigned count = cluster_anim_get_cluster_count(data);
                if (count != table->count) {
                    debug_printf(cluster_anim_count_mismatch_text);
                } else {
                    table->header = data;
                    table->position = 0;
                    table->loaded = 1;
                }
            }
        }
    }
}

/* Signature provisional. */ unsigned short cluster_anim_get_frame_count(unsigned short *p) { return p[6]; }

 char *cluster_anim_get_curve(S *p,int i) { return (char *)p+p->off[i]; }

/* Field types and callback signatures are inferred from register use. */

float cluster_anim_curve_default(int unused1, int unused2, int unused3, float unused4)
{
    return 0.0f;
}

void cluster_anim_clear_weights(Table_140430 *p)
{
    int *values;
    int count, i;
    if (!p) return;
    count = p->count;
    values = p->values;
    for (i = 0; i < count; ++i) values[i] = 0;
}

/* Field types and callback signatures are inferred from register use. */

float cluster_anim_curve_none(void)
{
    return 0.0f;
}

 /* Integer absolute value. */

static inline int isBefore(int first, int second)
{
    return first < second;
}
/* Interpolates a 1/4096 fixed-point curve at the given frame. */
float cluster_anim_eval_curve(Curve *curve, int frame, int maxFrame, float fraction)
{
    Key *keys = curve->keys;
    int low = 0;
    int high = curve->count - 1;
    int middle = (low + high) >> 1;
    int next;
    float t;

    if (curve->count <= 0)
        return 0.0f;
    if (curve->count < 2)
        return (1.0f / 4096.0f) * keys[0].y;
    if (frame == maxFrame - 1) {
        middle = high;
        next = 0;
        t = 0.0f;
        t += fraction;
    } else {
        while (isBefore(frame, keys[middle].x) || isBefore(keys[middle + 1].x, frame)) {
            if (frame < keys[middle].x)
                high = middle;
            else
                low = middle;
            middle = (low + high) >> 1;
        }
        next = middle + 1;
        if (frame - keys[middle].x == keys[next].x - keys[middle].x) {
            middle = next;
            next++;
        }
        {
            int start = keys[middle].x;
            int end = keys[next].x;
            float elapsed = (float)(frame - start);
            float duration = (float)(end - start);

            t = elapsed / duration;
        }
        {
            float duration = abs(keys[next].x - keys[middle].x);
            float step = 1.0f / duration;

            /* Advance by the fraction of the frame already elapsed. */
            t += step * fraction;
        }
    }
    return (1.0f / 4096.0f) * ((1.0f - t) * keys[middle].y + t * keys[next].y);
}

void cluster_anim_init(void)
{
    extern unsigned char cluster_anim_work_pool[];
    memset(cluster_anim_work_pool, 0, 0x1600);
}

Entry *cluster_anim_init_work(int type, int idx) {
    extern Entry cluster_anim_work_pool[];
    Entry *e = &cluster_anim_work_pool[idx];
    memset(e, 0, 0x10);
    e->f4 = 1;
    e->f5 = type;
    if (type != 0) {
        e->fC = (unsigned char *)cluster_anim_work_pool + idx * 0xa0 + 0x200;
    }
    return e;
}

void cluster_anim_free_work(unsigned char *p,int x){
    extern unsigned char cluster_anim_work_pool[];if(p&&p[4])memset(cluster_anim_work_pool+x*160+512,0,160);}

void cluster_anim_update(struct Obj140 *a0, struct Param140 *a1)
{
    extern int cluster_anim_get_frame_count(struct Sub140A *);
    struct Obj140 *obj = a0;
    int max;
    struct Sub140A *sub;
    int idx;
    InterpFn fn = 0;
    int n, i;
    int has;
    float pos, frac;
    if (obj == 0)
        return;
    if (obj->f04 == 0)
        return;
    {
        cutscene_cluster_get_animation(a1->kind, a1->id, &has, &pos);
        sub = obj->f00;
        if (sub == 0)
            return;
        if (has == 0)
            return;
        {
            max = cluster_anim_get_frame_count(sub);
            if (obj->f07 != 0) {
                frac = 0.0f;
                obj->f07 = 0;
            } else {
                obj->f08 = (int)pos;
                frac = pos - (float)obj->f08;
                if (!(frac <= 0.01f) && cutscene_stream_is_at_cut() != 0) {
                    frac = 0.0f;
                    obj->f08++;
                }
            }
            if (obj->f08 >= max - 1) {
                frac = 0.0f;
                obj->f08 = max - 1;
            }
            if (obj->f08 < 0) {
                frac = 0.0f;
                obj->f08 = 0;
            }
            idx = obj->f08;
            {
                unsigned kind = sub->f04;
                if (kind < 2)
                    fn = cluster_anim_curve_table[kind];
            }
            if (fn == 0)
                fn = cluster_anim_curve_default;
            n = cluster_anim_get_cluster_count((Header *)sub);
            i = 0;
            if (i < n) {
                unsigned offset = 0;
                do {
                    *(float *)((char *)obj->f0c + offset) = fn((int)cluster_anim_get_curve((S *)obj->f00, i), idx, max, frac);
                    ++i;
                    offset += sizeof(float);
                } while (i < n);
            }

        }
    }
}

float *cluster_anim_copy_weights(Table_140a50 *table, float *out)
{
    int count = table->count;
    int i;
    for (i = 0; i < count; ++i) out[i] = table->values[i];
    return out;
}

void cluster_anim_attach_character(int arg0,int arg1)
{
    int iVar1;

    if (*(int *)(arg0 + 0x2f0) != 0) {
        cluster_anim_free_work((unsigned char *)(*(int *)(arg0 + 0x2f0)),arg1);
        *(int *)(arg0 + 0x2f0) = 0;
    }
    if (*(int *)(arg0 + 0x2f4) != 0) {
        iVar1 = model_data_get_cluster_count((void *)(*(int *)(arg0 + 0x2f4)));
        iVar1 = (int)cluster_anim_init_work(iVar1,arg1);
        *(int *)(arg0 + 0x2f0) = iVar1;
    }
}

void cluster_anim_set_character(int arg0,int arg1)
{
    cluster_anim_set((Table *)((int)*(int *)((int)arg0 + 0x2f0)),(Header *)arg1);
    *(int *)((int)arg0 + 0x310) = (int)arg1;
}

void cluster_anim_set_by_id(int arg0,int arg1,int arg2)
{
    int uVar1;

    uVar1 = (int)character_find((int)(short)arg0, (int)(short)arg1);
    cluster_anim_set_character(uVar1,arg2);
}

void cluster_anim_clear_by_id(int arg0)
{
    int lVar1;

    lVar1 = (int)character_find((int)(short)arg0, -1);
    if (lVar1 != 0) {
        *(int *)((int)lVar1 + 0x310) = 0;
    }
}
