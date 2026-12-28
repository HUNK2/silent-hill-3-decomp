/* effect/light_sprite_trails: 0x003002d0 to 0x00300e00. The grouping is likely. */

#include "vector.h"
#include "game/effect/light_sprite_trails.h"
#include "game/effect/light_sprite_resource.h"
#include "game/main/frame_time.h"
#include "game/stage/scene_environment.h"

typedef struct MatrixView MatrixView;
typedef struct Vertex Vertex;

/* Object record size depends on its external range. Matrix fields are provisional. */

/* Inferred object projection. Include the adjacent bit-test helper
   to preserve the compiler's caller register knowledge. */
struct MatrixView {
    float m[4][4];
};
typedef struct { char reserved[0x1c]; int entries[]; } Object;
typedef struct Param {
    char pad0[0x10];
    char f10[0x28];
    void (*f38)(void *, void *);
} Param;
typedef struct Obj {
    char pad0[0x10];
    unsigned char f10;
    char pad1[0x3];
    float f14;
    int f18;
    int f1c;
    char pad2[0x3c];
    int *f5c;
    int f60;
} Obj;
/* Inferred vertex format from RGBA, STQ and projected position. */
/* Vertex and output record both advance in 48-byte units. */
struct Vertex {
    float pos[3];
    int flags;
    float color[4];
    float uv[2];
    char tail[8];
};
typedef struct {
    unsigned rgba[4];
    float stq[4];
    int xyz[3], flags;
} Packet;
typedef union {
    unsigned long long pairs[2];
    unsigned int words[4];
} Tag;
typedef struct { __int128 words[3]; } EncodedVertex;
/* Packet records follow a sixteen-byte header. The caller uses the next record. */
typedef struct {
    int remaining;
    char reserved[12];
    unsigned char records[];
} Batch;
typedef struct { int f00; int f04; unsigned int f08; int pad0c; char f10[4]; } Obj_300900;
typedef struct { __int128 row[4]; } AlignedMatrix;
typedef struct {
    int size,count,mode,bit, fields[4];
    MatrixView transform;
} Object_300a20;
struct Obj300 {
    int count;
    char pad04[0xc];
    char items[1];
};

extern void memset(void *, int, int);
extern void sceVu0ApplyMatrix(float *, void *, float *);
extern void sceVu0MulMatrix(MatrixView *,void *,MatrixView *);
extern void sceVu0CopyVector(void *, const void *);
extern void sceVu0CopyMatrix(MatrixView *,MatrixView *);
extern void sceVu0FTOI4Vector(int *,float *);
extern void sceVu0InterVectorXYZ(Vec4 *, Vec4 *, Vec4 *, float);
extern void sceVu0ScaleVectorXYZ(float *,float *,float);
extern unsigned char **effect_packet_get_current(int);
extern unsigned long long **effect_packet_open(unsigned int, int, int);
extern void effect_get_axis_billboard_matrix(MatrixView *,MatrixView *);
extern void light_sprite_trails_init(Object *object);
extern int light_sprite_trails_load(int x);
extern Packet *light_sprite_add_vertex(Vertex *v, Packet *out);
extern Vertex *light_sprite_draw_vertices(Vertex *input, int count);
extern unsigned char *light_sprite_draw_batch(Batch *batch);
extern char *light_sprite_draw_texture_group(Obj_300900 *a0);
static int light_sprite_is_shown(int i);
extern char *light_sprite_draw_object(Object_300a20 *obj,char *base);
extern void light_sprite_trails_draw(struct Obj300 *a0);
extern void math_quaternion_to_rotation_columns(Vec4 *, Vec4 *);
extern void math_quaternion_from_matrix(Vec4 *, const void *);
extern void math_quaternion_blend(Vec4 *, Vec4 *, Vec4 *, float);
extern AlignedMatrix light_sprite_billboard_flip_matrix;
extern int light_sprite_trails_skip_next_draw;
extern Vec4 light_sprite_view_matrix_alt;
extern Vec4 light_sprite_view_translation;
extern Vec4 light_sprite_view_translation;
extern int light_sprite_texture_ids[];
extern Vec4 light_sprite_trails_previous_rotation;
extern Vec4 light_sprite_trails_previous_rotation;
extern Vec4 light_sprite_trails_previous_translation;
extern Vec4 light_sprite_trails_previous_translation;
extern float light_sprite_vertex_alpha;
extern float light_sprite_vertex_alpha;
extern MatrixView light_sprite_view_matrix;

void light_sprite_trails_init(Object *object)
{
    int count, index;
    count = light_sprite_get_count();
    for (index = 0; index < count; ++index) {
        object->entries[index] = light_sprite_get_entry(index);
    }
    light_sprite_trails_skip_next_draw = 0;
    scene_get_view_matrix(&light_sprite_view_matrix);
    math_quaternion_from_matrix(&light_sprite_trails_previous_rotation, &light_sprite_view_matrix);
    sceVu0CopyVector(&light_sprite_trails_previous_translation, &light_sprite_view_translation);
}

 int light_sprite_trails_load(int x) { return light_sprite_load_resource(x); }

void light_sprite_trails_skip_frame(void)
{
    light_sprite_trails_skip_next_draw = 1;
}

int light_sprite_trails_step(Obj *a0, Param *a1) {
    extern char light_sprite_show_bits[0x20];
    extern int light_sprite_trails_load(void);
    char *p = a1->f10;
    int *dst;
    int *end;
    int *src;
    memset(light_sprite_show_bits, 0, 0x20);
    if (*(void (**)(Obj *, char *))(p + 0x28) != 0) {
        (*(void (**)(Obj *, char *))(p + 0x28))(a0, p);
    }
    dst = light_sprite_texture_ids;
    end = dst + a0->f60;
    src = a0->f5c;
    while (dst != end) {
        *dst++ = *src++;
    }
    switch (a0->f10) {
    case 0:
        if (light_sprite_trails_load() != 0) {
            light_sprite_trails_init((Object *)a0);
            a0->f10++;
            light_sprite_set_show_byte(0xff, 0);
        } else {
            a0->f18 = 0;
            goto update;
        }
        break;
    }
    if (light_sprite_trails_skip_next_draw != 0) {
        light_sprite_trails_skip_next_draw = 0;
    } else {
        light_sprite_trails_draw((struct Obj300 *)a0->f1c);
    }
update:
    a0->f14 += frame_get_seconds();
    a0->f18 = 0;
    return 1;
}

void light_sprite_set_show_byte(unsigned char x, int i) {
    extern unsigned char light_sprite_show_bits[]; light_sprite_show_bits[i]=x; }

Packet *light_sprite_add_vertex(Vertex *v, Packet *out)
{
    extern float light_sprite_model_view_matrix[];
    extern float light_sprite_screen_matrix[];
    float view[4], pos[4], screen[4];
    sceVu0CopyVector(pos,v->pos);
    pos[3]=1.0f;
    sceVu0ApplyMatrix(view,light_sprite_model_view_matrix,pos);
    sceVu0ApplyMatrix(screen,light_sprite_screen_matrix,view);
    if(screen[3]<100.0f || screen[2]<=0.0f)
        return out;
    sceVu0ScaleVectorXYZ(screen,screen,1.0f/screen[3]);
    if(screen[0]<500.0f || screen[0]>3596.0f ||
       screen[1]<500.0f || screen[1]>3596.0f)
        return out;
    out->rgba[0]=v->color[0];
    out->rgba[1]=v->color[1];
    out->rgba[2]=v->color[2];
    out->rgba[3]=light_sprite_vertex_alpha;
    out->stq[0]=v->uv[0];
    out->stq[1]=v->uv[1];
    out->stq[2]=1.0f;
    sceVu0FTOI4Vector(out->xyz,screen);
    out->flags=v->flags;
    return out+1;
}

Vertex *light_sprite_draw_vertices(Vertex *input, int count)
{
    int i;
    unsigned char **cursor = effect_packet_get_current(1);
    Tag *out = (Tag *)*cursor;
    Tag *tag = out;

    int quadwords;

    out->pairs[0] = (0x302e4000LL << 32) | 0x8000;
    out->pairs[1] = 0x421;
    i = 0;
    ++out;
    for (; i < count; ++i) {
        out = (Tag *)(EncodedVertex *)light_sprite_add_vertex(input, (Packet *)((EncodedVertex *)out));
        ++input;
    }

    quadwords = ((unsigned char *)out - (unsigned char *)tag) / 16 - 1;
    tag->words[0] |= quadwords / 3;
    *cursor = (unsigned char *)out;
    return input;
}

unsigned char *light_sprite_draw_batch(Batch *batch)
{
    int count;
    unsigned char *record = batch->records;
    int remaining = batch->remaining;

    if (remaining > 0) {
        do {
            count = remaining % 0x556;
            record = (unsigned char *)light_sprite_draw_vertices((Vertex *)record, count);
            remaining -= count;
        } while (remaining > 0);
    }
    return record;
}

char *light_sprite_draw_texture_group(Obj_300900 *a0) {
    char *cur = a0->f10;
    unsigned long long **pp = effect_packet_open(1, light_sprite_texture_ids[a0->f04], a0->f08);
    int i;
    unsigned long long *p = *pp;
    p[0] = 0x2000000000000001ULL;
    p[1] = 0xeeULL;
    p[2] = 0x100000000ULL | 0x00ff001fffULL;
    p[3] = 8;
    p[4] = 0x44;
    p[5] = 0x42;
    *pp = p + 6;
    for (i = 0; i < a0->f00; i++) {
        cur = (char *)light_sprite_draw_batch((Batch *)cur);
    }
    return cur;
}

static int light_sprite_is_shown(int i) {
    extern unsigned char light_sprite_show_bits[]; int n,bit; bit=i&7; n=i>>3; if(i<0) n=(i+7)>>3; return light_sprite_show_bits[n] & (unsigned char)(1<<bit); }

char *light_sprite_draw_object(Object_300a20 *obj,char *base)
{
    extern MatrixView light_sprite_model_view_matrix;
    extern MatrixView light_sprite_screen_matrix;
    char *p=(char *)(obj+1);
    float pos[4];
    int i;
    if(!light_sprite_is_shown(obj->bit)) return base+obj->size;
    light_sprite_model_view_matrix=obj->transform;
    scene_get_screen_matrix(&light_sprite_screen_matrix);
    sceVu0CopyMatrix(&light_sprite_model_view_matrix,&obj->transform);
    sceVu0CopyVector(pos,obj->transform.m[3]);
    sceVu0ApplyMatrix(pos,&light_sprite_view_matrix,pos);
    switch(obj->mode){
    case 0:
        sceVu0MulMatrix(&light_sprite_model_view_matrix,&light_sprite_view_matrix,&light_sprite_model_view_matrix);
        break;
    case 1:
        effect_get_axis_billboard_matrix(&light_sprite_model_view_matrix,&light_sprite_model_view_matrix);
        sceVu0MulMatrix(&light_sprite_model_view_matrix,&light_sprite_view_matrix,&light_sprite_model_view_matrix);
        {
            AlignedMatrix correction=light_sprite_billboard_flip_matrix;
            sceVu0MulMatrix(&light_sprite_model_view_matrix,&correction,&light_sprite_model_view_matrix);
        }
        if(pos[2]<2000.0f && pos[2]>0.0f)
            light_sprite_screen_matrix.m[2][2]+=300.0f;
        break;
    case 2:
        effect_get_axis_billboard_matrix(&light_sprite_model_view_matrix,&light_sprite_model_view_matrix);
        break;
    case 3: break;
    }
    sceVu0CopyVector(light_sprite_model_view_matrix.m[3],pos);
    for(i=0;i<obj->count;i++) p=light_sprite_draw_texture_group((Obj_300900 *)p);
    return p;
}

void light_sprite_trails_draw(struct Obj300 *a0) {
    Vec4 v60;
    Vec4 v70;
    Vec4 v80;
    Vec4 v90;
    int count;
    float f20;
    int i;
    int j;
    char *p;
    p = a0->items;
    count = a0->count;
    f20 = 0.0f;
    scene_get_view_matrix(&light_sprite_view_matrix_alt);
    sceVu0CopyVector(&v60, &light_sprite_view_translation);
    light_sprite_vertex_alpha = 80.0f;
    for (i = 0; i < count; i++) {
        p = light_sprite_draw_object((Object_300a20 *)p, (char *)a0);
    }
    math_quaternion_from_matrix(&v70, &light_sprite_view_matrix_alt);
    light_sprite_vertex_alpha = 30.0f;
    for (j = 0; j < 4; j++) {
        float scale = light_sprite_vertex_alpha;
        float shrink = 0.7f;
        float step = 0.1f;
        f20 += step;
        light_sprite_vertex_alpha = shrink * scale;
        math_quaternion_blend(&v80, &v70, &light_sprite_trails_previous_rotation, f20);
        math_quaternion_to_rotation_columns(&light_sprite_view_matrix_alt, &v80);
        v90.w = 1.0f;
        sceVu0InterVectorXYZ(&v90, &light_sprite_trails_previous_translation, &v60, f20);
        sceVu0CopyVector(&light_sprite_view_translation, &v90);
        {
            char *next = a0->items;
            int k;
            for (k = 0; k < count; k++)
                next = light_sprite_draw_object((Object_300a20 *)next, (char *)a0);
        }
    }
    {
        unsigned int destination = (unsigned int)&light_sprite_trails_previous_rotation;
        unsigned int source = (unsigned int)&v70;
        float w, z, y, x;
        x = *(const volatile float *)(source + 0);
        y = *(const volatile float *)(source + 4);
        z = *(const volatile float *)(source + 8);
        w = *(const volatile float *)(source + 12);
        *(float *)(destination + 0) = x;
        *(float *)(destination + 4) = y;
        *(float *)(destination + 8) = z;
        *(float *)(destination + 12) = w;
    }
    sceVu0CopyVector(&light_sprite_trails_previous_translation, &v60);
}

int light_sprite_trails_begin(void) { return 0x1; }
