/* lighting/light_manager: 0x001c6fc0 to 0x001c9c60. The grouping is likely. */

#include "basic.h"
#include "vector.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-position-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/vu-scale-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/lighting/light_manager.h"
#include "game/cutscene/cutscene_screen_effects.h"
#include "game/graphics/room_draw_programs.h"
#include "game/main/frame_time.h"
#include "game/main/global_flags.h"
#include "game/math/effect_math.h"
#include "game/stage/scene_environment.h"

typedef struct List List;
typedef struct Slot Slot;
typedef struct Node Node;
typedef struct Region Region;
typedef struct ListItem ListItem;

/* Two banks with four free lists. Node roles and layout outside link fields provisional. */
typedef struct A { struct A *next; int fields[11]; } A;
typedef struct B { struct B *next; int fields[15]; } B;
typedef struct C { struct C *next; int fields[19]; } C;
typedef struct D { struct D *next; int fields[15]; } D;
struct List {
    char reserved00[0x20];
    ListItem *head;
    ListItem *head_24;
    char reserved28[0x8];
    int count;
    int count_34;
    char reserved38[0x20];
    ListItem *head_58;
    int count_5c;
    char reserved60[0x18];
    A *a;
    B *b;
    C *c;
    D *d;
    int spare[2];
    A nodesA[9];
    B nodesB[12];
    C nodesC[4];
    D nodesD[2];
};
typedef struct { List banks[2]; int active_bank, extra[3]; } Manager;
struct Slot {
    char reserved00[0x58];
    unsigned char *unk58;
    int unk5C;
    char reserved60[0x24];
    ListItem *free_list;
    char reserved88[0x678];
};
typedef struct {
    int w[4];
} Vec;
typedef struct {
    char data[12];
    float blend;
} Object;
typedef union { float value; int id; } Component;
struct Node {
    Node *next;
    int reserved[3];
    Component row[3][4];
};
typedef struct {
    Component row[2][4];
} Sample;
typedef __int128 VectorView;
typedef struct { VectorView coordinate; VectorView other; } Vertex;
typedef struct State {
    char unknown[32];
    float position[4];
} State;
struct ListItem {
    ListItem *next;
    unsigned char pad4[12];
    unsigned char f10[16];
    float f20;
    float f24;
    float f28;
    float f2c;
    unsigned char f30[12];
    int f3c;
};
typedef struct {
    Component row[3][4];
} Sample_1c7ea0;
/* Silent Hill 3 (SLUS_206.22) — 100% RAW BYTE-FOR-BYTE MATCH
 * Function: light_list_point_pointers @ 0x001c7fd0 (48 bytes)
 * Compiler: mwcps2-3.0.3-020716 (-O4,p)
 * Matched by: Agent + Serpentine-27B v2.1 Hybrid
 * SHA256(.text): 57f0641142f73615f0e6e6a17d20297e57b18a904ded86f01a42e0c31eb67f42
 */

typedef unsigned long ulong;

typedef int bool;
#ifndef NULL
#define NULL ((void *)0)
#endif
typedef struct Node_1c7fd0 { struct Node_1c7fd0 *next; u32 pad[3]; u32 data; } Node_1c7fd0;

typedef struct { Vector first, second, third; } Vertex_1c8020;
typedef struct {
    char prefix[0x24];
    float frame, distance;
} State_1c8020;
/* Inferred region view. The position operations leave W intact. */
typedef float Vector_1c8200[4] __attribute__((aligned(16)));
struct Region {
    float position[4];
    float inner;
    float outer;
    unsigned char reserved[8];
    float center[4];
};

typedef struct Node_1c84e0 { struct Node_1c84e0 *next; char pad[0x38]; int flags; } Node_1c84e0;
typedef struct { Component row[4][4]; } Sample_1c8af0;
typedef struct Node_1c8af0 {
    struct Node_1c8af0 *next;
    int reserved[3];
    Sample_1c8af0 sample;
} Node_1c8af0;
typedef struct N1c8bf0 {
    int f0;
    int f4;
    int f8;
    int fc;
    int f10[16];
} N1c8bf0;
typedef struct {
    int x[16];
} B64;

typedef struct {
    char pad0[0x10];
    int f10[4];
    int f20[3];
    int f2C;
} Item;
typedef struct { Vector row[2]; char gap[12]; int flags; } Object_1c9510;
typedef struct {
    unsigned char pad0[0x10];
    unsigned char f10[0x10];
    unsigned char f20[0xC];
    int f2c;
} Obj;
typedef struct {
    unsigned char prefix[0x10];
    unsigned char value[16];
} Entry;

#define CHECK(n) ((event_flags_0[(n) >> 5] >> ((n) & 31)) & 1)
#define SET(n) (event_flags_0[(n) >> 5] |= 1u << ((n) & 31))
#define CLEAR(n) (event_flags_0[(n) >> 5] &= ~(1u << ((n) & 31)))
/* The table records use two adjacent four-float vectors. Field meanings are provisional. */
typedef struct { float first[4], second[4]; } Slot_1c9c60;

extern void *memset(void *, int, unsigned int);
extern float sceVu0InnerProduct(const void *,int);
extern void sceVu0ScaleVector(void *, const void *, float);
extern int sceVu0CopyVector(int, int);
extern State_1c8020 *character_get_player(void);
extern float math_random_float(void);
extern int scene_set_ambient_color(const void *);
extern int scene_set_map_vertex_color_scale(const Vector *);
extern void scene_set_fog_color(Vec *);
extern int scene_get_char_spot_count(void);
extern int scene_get_world_spot_count(void);
extern int scene_get_simple_spot_count(void);
extern int scene_get_shadow_spot_count(void);
extern int scene_get_char_spot_light(void *, int);
extern int scene_get_world_spot_light(void *, int);
extern int scene_get_simple_spot_light(void *, int);
extern int scene_get_shadow_spot_light(Vector *, int);
extern int scene_get_char_point_count(void);
extern int scene_get_world_point_count(void);
extern int scene_get_simple_point_count(void);
extern int scene_get_shadow_point_count(void);
extern void *scene_get_char_point_light(int);
extern char *scene_get_world_point_light(int);
extern char *scene_get_simple_point_light(int);
extern char *scene_get_shadow_point_light(int);
extern int scene_get_char_directional_count(void);
extern int scene_get_world_directional_count(void);
extern Entry *scene_get_char_directional_light(int);
extern Slot_1c9c60 *scene_get_world_directional_light(int);
extern int light_copy_directional(const void *input, Sample *out, int *ids);
static void light_free_directional(int *arg0);
extern void light_add_point_character(char *a0, char *a1, char *a2, int a3);
extern void light_add_point_world(char *a0, char *a1, char *a2, int a3);
extern int light_copy_points(const Node *node, Sample_1c7ea0 *out, int *ids);
extern s32 light_list_point_pointers(Node_1c7fd0 *list, void **array);
extern int light_get_points_room_57(Vertex_1c8020 *vertices, int *mode);
extern int light_get_points_room_59(Region *regions, int *ids);
extern int light_list_has_flag(Node_1c84e0 *p,int mask);
extern int light_find_point_by_id(const Node *node, float out[3][4], int id);
static void light_free_points(int *arg0);
extern void light_add_spot_world(char *a0, char *a1, char *a2, char *a3, int a4);
extern int light_copy_spots(const Node_1c8af0 *node, Sample_1c8af0 *out, int *ids);
extern int light_copy_spot_at(N1c8bf0 *a0, B64 *a1, int a2);
static void light_free_spots(int *arg0);
extern ListItem *light_alloc_local_fog(ListItem *arg0, void *arg1, Vec4 *arg2, Vec4 *arg3, int arg4);
extern int light_copy_local_fog(const Node *node, Sample_1c7ea0 *out, int *ids);
static void light_free_local_fog(int *arg0);
extern unsigned current_character_get_kind(void);
extern void math_spline_catmull_rom(Vector *, const Vector *, float);
extern const unsigned char light_color_luminance_weights[];
extern const Vector light_room_57_extra_light_position;
extern const Vector light_room_57_extra_light_color;
extern float light_room_57_point_light_max_scale;
extern const Vector_1c8200 light_room_59_extra_light_positions[2];
extern const Vector_1c8200 light_room_59_extra_light_colors[2];
extern const float light_room_59_extra_light_near_ranges[2];
extern const float light_room_59_extra_light_far_ranges[2];
extern Vec4 light_room_165_color_with_flag_5;
extern Vec4 light_room_165_color;
extern Vector light_flicker_color_points[];
extern Vector light_flicker_newest_color_point;
extern const Vector light_flicker_base_color;
extern const Vector light_flicker_luminance_weights;
extern const float light_flicker_points_per_second;
extern unsigned char light_room_235_flicker_is_on;
extern unsigned event_flags_0[];
extern unsigned int event_flags_64;
extern unsigned int event_flags_224;
extern unsigned int event_flags_800;
extern short light_cutscene_world_point_count;
extern short light_cutscene_world_point_count;
extern float light_flicker_curve_position;
extern Slot *light_read_bank_alt;
extern Manager light_manager;
extern Slot light_manager_alt[];
extern int light_manager_active_bank;
extern Slot *light_write_bank_alt;

void light_init(void)
{
    extern List *light_write_bank;
    extern List *light_read_bank;
    int j, i;
    List *b;
    memset(&light_manager, 0, sizeof(Manager));
    for (i = 0; i < 2; i++) {
        b = &light_manager.banks[i];
        b->a = b->nodesA;
        b->b = b->nodesB;
        b->c = b->nodesC;
        b->d = b->nodesD;
        for (j = 0; j < 8; j++)
            b->nodesA[j].next = &b->nodesA[j + 1];
        b->nodesA[j].next = 0;
        for (j = 0; j < 11; j++)
            b->nodesB[j].next = &b->nodesB[j + 1];
        b->nodesB[j].next = 0;
        for (j = 0; j < 3; j++)
            b->nodesC[j].next = &b->nodesC[j + 1];
        b->nodesC[j].next = 0;
        for (j = 0; j < 1; j++)
            b->nodesD[j].next = &b->nodesD[j + 1];
        b->nodesD[j].next = 0;
    }
    light_cutscene_world_point_count = 0;
    light_write_bank = &light_manager.banks[light_manager.active_bank];
    light_read_bank = &light_manager.banks[light_manager.active_bank ^ 1];
}

void light_begin_frame(int unused1) {
    Vec v;
    light_manager_active_bank ^= 1;
    light_write_bank_alt = &light_manager_alt[light_manager_active_bank];
    light_read_bank_alt = &light_manager_alt[light_manager_active_bank ^ 1];
    light_clear_spots_world();
    light_clear_points_world();
    light_clear_directional_world();
    light_clear_points_character();
    light_clear_spots_character();
    light_clear_directional_character();
    light_clear_spots_simple();
    light_clear_points_simple();
    light_clear_points_shadow();
    light_clear_spots_shadow();
    light_clear_local_fog();
    if (light_read_bank_alt->unk5C != 0) {
        sceVu0ScaleVector(&v, light_read_bank_alt->unk58 + 0x10, 127.5f);
        scene_set_fog_color(&v);
    }
}

int light_alloc_directional(int arg0,const void *color,const void *direction,int index)
{
    extern int light_write_bank;
    int *puVar1;

    puVar1 = *(int **)(light_write_bank + 0x78);
    *(int *)(light_write_bank + 0x78) = *puVar1;
    sceVu0CopyVector((int)(int)(puVar1 + 4),(int)color);
    sceVu0CopyVector((int)(int)(puVar1 + 8),(int)direction);
    *puVar1 = (int)arg0;
    puVar1[0xb] = index;
    return (int)(int)puVar1;
}

void light_add_directional_character(const void *color,const void *direction,int index)
{
    extern int light_write_bank;
    int uVar1;
    int lVar2;

    lVar2 = light_alloc_directional(*(int *)(light_write_bank),color,direction,index);
    if (lVar2 != 0) {
        uVar1 = *(int *)(light_write_bank);
        *(int **)(light_write_bank) = (int *)lVar2;
        *(int *)lVar2 = uVar1;
        *(int *)(light_write_bank + 0xc) = *(int *)(light_write_bank + 0xc) + 1;
    }
}

void light_add_directional_world(const void *color,const void *direction,int index)
{
    extern int light_write_bank;
    int uVar1;
    int lVar2;

    lVar2 = light_alloc_directional(*(int *)(light_write_bank + 4),color,direction,index);
    if (lVar2 != 0) {
        uVar1 = *(int *)(light_write_bank + 4);
        *(int **)(light_write_bank + 4) = (int *)lVar2;
        *(int *)lVar2 = uVar1;
        *(int *)(light_write_bank + 0x10) = *(int *)(light_write_bank + 0x10) + 1;
    }
}

void light_add_cutscene_directional(Object *object, void *context, int mode)
{
    object->blend = 0.1f;
    if (mode == 5)
        return;
    switch (mode) {
    case 1:
    default:
        light_add_directional_character(object, context, (mode & 0xff) | 0x200);
        return;
    case 2:
        light_add_directional_world(object, context, 2);
        return;
    }
}

static inline void copyRow(Component *out, const volatile Component *in)
{
    float x = in[0].value, y = in[1].value, z = in[2].value, w = in[3].value;
    out[0].value = x;
    out[1].value = y;
    out[2].value = z;
    out[3].value = w;
}
int light_copy_directional(const void *input, Sample *out, int *ids)
{
    int count = 0;
    const Node *node = input;
    if (node) {
        unsigned dataOffset = 0, idOffset = 0;
        do {
            Sample *sample = (Sample *)((char *)out + dataOffset);
            dataOffset += sizeof(Sample);
            copyRow(sample->row[0], node->row[0]);
            copyRow(sample->row[1], node->row[1]);
            *(int *)((char *)ids + idOffset) = node->row[1][3].id;
            idOffset += sizeof(int);
            ++count;
            node = node->next;
            sample->row[1][3].value = 0.0f;
        } while (node);
    }
    return count;
}

 int light_get_directional_character(char *a, char *b) {
     return light_copy_directional((void *)(**(int **)0x1ed1760), (Sample *)a, (int *)b); }

/* The vertex array is passed as an integer address. The type is inferred. */
void light_scale_by_height(int address, int count, float first, float low,
                  float last, float high, float middle, float value)
{
    Vertex *vertices = (Vertex *)address;
    float scale;
    int i;
    const float threshold = 0.01f;

    if (value <= threshold)
        scale = math_remap_clamped(first, threshold, low, middle, value);
    else
        scale = math_remap_clamped(threshold, last, middle, high, value);

    for (i = 0; i < count; ++i)
        sh3_vu_scale3(&vertices[i].coordinate, &vertices[i].coordinate, scale);
}

/* light_scale_by_position is the verified routine that directly precedes this one. It is
   included because MWCC orders float constant loads by what the unit compiled
   before. Its integer and float arguments use separate registers, so how the two
   kinds are interleaved is unknown. This interleaving was chosen only for the
   load order in FUN_001c7700 and does not change the code of light_scale_by_position. */
void light_scale_by_position(float start, float first_scale, float unused14, float unused15,
                  const float *position, float second, float second_scale,
                  float last, int input, float last_scale, int count)
{
    float scale = 1.0f;
    float x = position[0];
    float z;
    Vertex *vertices = (Vertex *)input;
    int i;

    if (!(x < start)) {
        scale = math_remap_clamped(start, 2500.0f + start, scale, first_scale, x);
    } else {
        z = position[2];
        if (!(z < second))
            scale = math_remap_clamped(second, 1000.0f + second, scale, second_scale, z);
        else if (x <= last)
            scale = math_remap_clamped(last, last - 1000.0f, scale, last_scale, z);
    }

    for (i = 0; i < count; ++i)
        sh3_vu_scale3(&vertices[i].coordinate, &vertices[i].coordinate, scale);
}

void light_get_directional_world(char *arg0, char *arg1)
{
    extern unsigned char * light_read_bank;
    unsigned char * value0;
    int value1;

    value0 = light_read_bank;
    value1 = *(int *)(value0 + 4);
    light_copy_directional((void *)value1, (Sample *)arg0, (int *)arg1);
}

static void light_free_directional(int *arg0)
{
    extern int light_write_bank;
    int *puVar1;

    while (arg0 != (int *)0x0) {
        puVar1 = (int *)*arg0;
        *arg0 = *(int *)(light_write_bank + 0x78);
        *(int **)(light_write_bank + 0x78) = arg0;
        arg0 = puVar1;
    }
}

void light_clear_directional_character(void)
{
    extern int light_write_bank;
    light_free_directional(*(int **)light_write_bank);
    *(int *)light_write_bank = 0;
    *(int *)(light_write_bank + 12) = 0;
}

void light_clear_directional_world(void) {
    extern int light_write_bank; light_free_directional(*(int **)(light_write_bank+4)); *(int **)(light_write_bank+4)=0; *(int **)(light_write_bank+16)=0; }

int light_alloc_point(int arg0,int arg1,int arg2,int arg3,
                                  int arg4)
{
    extern int light_write_bank;
    int *puVar1;

    puVar1 = *(int **)(light_write_bank + 0x7c);
    *(int *)(light_write_bank + 0x7c) = *puVar1;
    sceVu0CopyVector((int)(int)(puVar1 + 4),arg1);
    sceVu0CopyVector((int)(int)(puVar1 + 8),arg2);
    sceVu0CopyVector((int)(int)(puVar1 + 0xc),arg3);
    *puVar1 = (int)arg0;
    puVar1[0xf] = (int)arg4;
    return (int)(int)puVar1;
}

void light_add_point_character(char *a0, char *a1, char *a2, int a3){
    extern unsigned char *light_write_bank;
    int *node,*prev;float f=sceVu0InnerProduct(light_color_luminance_weights,(int)a0);if(!(f<0.001f) && (node=(int *)light_alloc_point((int)(*(int **)(light_write_bank+24)),(int)a0,(int)a1,(int)a2,a3))){prev=*(int **)(light_write_bank+24);*(int **)(light_write_bank+24)=node;*(int **)node=prev;++*(int *)(light_write_bank+40);}}

void light_add_point_world(char *a0, char *a1, char *a2, int a3){
    extern unsigned char *light_write_bank;
    int *node,*prev;float f=sceVu0InnerProduct(light_color_luminance_weights,(int)a0);if(!(f<0.001f) && (node=(int *)light_alloc_point((int)(*(int **)(light_write_bank+28)),(int)a0,(int)a1,(int)a2,a3))){prev=*(int **)(light_write_bank+28);*(int **)(light_write_bank+28)=node;*(int **)node=prev;++*(int *)(light_write_bank+44);}}

void light_add_point_simple(char *a, char *b, char *c, int d)
{
    extern List *volatile light_write_bank;
    ListItem *entry=(ListItem *)light_alloc_point((int)light_write_bank->head,(int)a,(int)b,(int)c,d);
    if(entry){
        List *p=light_write_bank;
        ListItem *before=p->head;
        p->head=entry;
        entry->next=before;
        ++light_write_bank->count;
    }
}

void light_add_point_shadow(char *a, char *b, char *c, int d)
{
    extern List *volatile light_write_bank;
    ListItem *entry=(ListItem *)light_alloc_point((int)light_write_bank->head_24,(int)a,(int)b,(int)c,d);
    if(entry){
        List *p=light_write_bank;
        ListItem *before=p->head_24;
        p->head_24=entry;
        entry->next=before;
        ++light_write_bank->count_34;
    }
}

void light_add_cutscene_point(Vector *color, const Vector *range, const Vector *position, int kind) {
    color->v[3] = 0.1f;
    switch (kind) {
    case 0xA:
        light_add_point_character((char *)color, (char *)range, (char *)position, (kind & 0xFF) | 0x200);
        break;
    case 0xB:
        light_cutscene_world_point_count++;
        light_add_point_world((char *)color, (char *)range, (char *)position, (kind & 0xFF) | 0x200);
        break;
    case 0xC:
        break;
    }
}

int light_copy_points(const Node *node, Sample_1c7ea0 *out, int *ids)
{
    int count = 0;
    if (node) {
        unsigned dataOffset = 0, idOffset = 0;
        do {
            Sample_1c7ea0 *sample = (Sample_1c7ea0 *)((char *)out + dataOffset);
            dataOffset += sizeof(Sample_1c7ea0);
            copyRow(sample->row[0], node->row[0]);
            copyRow(sample->row[1], node->row[1]);
            copyRow(sample->row[2], node->row[2]);
            *(int *)((char *)ids + idOffset) = sample->row[2][3].id;
            idOffset += sizeof(int);
            ++count;
            node = node->next;
            sample->row[2][3].value = 1.0f;
        } while (node);
    }
    return count;
}

int light_get_points_character(void *lights, int *ids)
{
    extern unsigned char * light_read_bank;
    unsigned char * value0;
    int value1;

    value0 = light_read_bank;
    value1 = *(int *)(value0 + 24);
    return light_copy_points((Node *)value1, (Sample_1c7ea0 *)lights, ids);
}

int light_get_points_world(char *arg0, char *arg1)
{
    extern unsigned char * light_read_bank;
    unsigned char * value0;
    int value1;

    value0 = light_read_bank;
    value1 = *(int *)(value0 + 28);
    return light_copy_points((Node *)value1, (Sample_1c7ea0 *)arg0, (int *)arg1);
}

void light_get_points_simple(char *arg0, char *arg1)
{
    extern unsigned char * light_read_bank;
    unsigned char * value0;
    int value1;

    value0 = light_read_bank;
    value1 = *(int *)(value0 + 0x20);
    light_copy_points((Node *)value1, (Sample_1c7ea0 *)arg0, (int *)arg1);
}

void light_get_points_shadow(char *arg0, char *arg1)
{
    extern unsigned char * light_read_bank;
    unsigned char * value0;
    int value1;

    value0 = light_read_bank;
    value1 = *(int *)(value0 + 0x24);
    light_copy_points((Node *)value1, (Sample_1c7ea0 *)arg0, (int *)arg1);
}

#define true 1
#define false 0
s32 light_list_point_pointers(Node_1c7fd0 *list, void **array) {
    Node_1c7fd0 *node;
    s32 i = 0;
    for (node = list; node != NULL; node = node->next) {
        array[i] = &node->data;
        i++;
    }
    return i;
}
#undef true
#undef false

int light_get_point_pointers_character(char *arg0)
{
    extern unsigned char * light_read_bank;
    unsigned char * value0;
    int value1;

    value0 = light_read_bank;
    value1 = *(int *)(value0 + 24);
    return light_list_point_pointers((Node_1c7fd0 *)value1, (void **)arg0);
}

static inline float scale_at(float end, float start, float low, float high, float frame)
{
    return math_remap_clamped(start, end, low, high, frame);
}
int light_get_points_room_57(Vertex_1c8020 *vertices, int *mode)
{
    State_1c8020 *state = character_get_player();
    int count = light_get_points_character(vertices, mode);
    Vector color, third, first;
    float scale, first_frame;
    float *blue;
    float *green;
    int i;
    unsigned int lighting_flag;

    scene_get_ambient_color(&color);
    blue = &color.v[2];
    green = &color.v[1];
    *blue = 0.15f;
    *green = 0.15f;
    color.v[0] = 0.15f;
    scene_set_ambient_color(&color);
    if (global_flag_is_set(5))
        return count;

    if (state->distance < 59530.0f) {
        third = light_room_57_extra_light_position;
        first = light_room_57_extra_light_color;
        sh3_position_copy(&vertices[0].first, &first);
        sh3_position_copy(&vertices[0].third, &third);
        vertices[0].second.v[0] = 1000.0f;
        vertices[0].second.v[1] = 3000.0f;
        *mode = 0;
        return 1;
    }
    scale = scale_at(-500.0f, first_frame = 0.01f, light_room_57_point_light_max_scale, 0.0001f, state->frame);
    for (i = 0; i < count; ++i)
        sh3_vu_scale3(&vertices[i].first, &vertices[i].first, scale);
    lighting_flag = event_flags_224 >> 14;
    lighting_flag &= 1;
    if (lighting_flag) {
        color.v[0] = 0.2f;
        *blue = 0.225f;
        *green = 0.225f;
        scene_set_ambient_color(&color);
    }
    return count;
}

int light_get_points_room_59(Region *regions, int *ids)
{
    State_1c8020 *listener = character_get_player();
    int result = light_get_points_character(regions, ids);
    float color[4];
    float *blue, *green;
    int i, regionOffset, vectorOffset, parameterOffset;

    scene_get_ambient_color(color);
    blue = &color[2];
    *blue = 0.15f;
    green = &color[1];
    *green = 0.15f;
    color[0] = 0.15f;
    scene_set_ambient_color(color);

    if (global_flag_is_set(5) != 0)
        return result;
    if (!(listener->distance < 20000.0f)) {

    i = 0;
    regionOffset = 0;
    vectorOffset = 0;
    parameterOffset = 0;
    for (; i < 2; ++i) {
        Region *region = (Region *)((char *)regions + regionOffset);
        sh3_position_copy(region->position, (const char *)light_room_59_extra_light_colors + vectorOffset);
        sh3_position_copy(region->center, (const char *)light_room_59_extra_light_positions + vectorOffset);
        region->inner = *(const float *)((const char *)light_room_59_extra_light_near_ranges + parameterOffset);
        region->outer = *(const float *)((const char *)light_room_59_extra_light_far_ranges + parameterOffset);
        *(int *)((char *)ids + parameterOffset) = i;
        regionOffset += sizeof(Region);
        vectorOffset += sizeof(Vector_1c8200);
        parameterOffset += sizeof(int);
    }
    if ((event_flags_224 >> 14) & 1) {
        color[0] = 0.2f;
        *green = *blue = 0.225f;
        scene_set_ambient_color(color);
    }
    }
    return result;
}

int light_get_points_char_by_room(Region *a0, char *a1) {
    extern void sceVu0CopyVector(Region *, Vec4 *);
    switch (room_draw_get_room()) {
    case 0xf3:
        if ((event_flags_800 >> 28) & 1) {
            return 0;
        }
        break;
    case 0xa5:
        if ((event_flags_64 >> 31) & 1) {
            int s0 = light_get_points_character(a0, (int *)a1);
            if (global_flag_is_set(5) != 0) {
                Vec4 v = light_room_165_color_with_flag_5;
                sceVu0CopyVector(a0, &v);
            } else {
                Vec4 v = light_room_165_color;
                sceVu0CopyVector(a0, &v);
            }
            a0->inner = 1250.0f;
            a0->outer = 4000.0f;
            return s0;
        }
        break;
    case 0x39:
        return light_get_points_room_57((Vertex_1c8020 *)a0, (int *)(int)a1);
    case 0x3b:
        return light_get_points_room_59(a0, (int *)(int)a1);
    }
    return light_get_points_character(a0, (int *)a1);
}

int light_list_has_flag(Node_1c84e0 *p,int mask) { while (p) { if (p->flags & mask) return 1; p=p->next; } return 0; }

int light_has_fog_point(void)
{
    extern unsigned char * light_read_bank;
    unsigned char * value0;
    int value1;

    value0 = light_read_bank;
    value1 = *(int *)(value0 + 28);
    return light_list_has_flag((Node_1c84e0 *)value1, 0x400);
}

static inline void copyRow_1c8540(float *out, const volatile Component *in)
{
    float x = in[0].value, y = in[1].value, z = in[2].value, w = in[3].value;
    out[0] = x;
    out[1] = y;
    out[2] = z;
    out[3] = w;
}
int light_find_point_by_id(const Node *node, float out[3][4], int id)
{
    if (node) {
        do {
            if (id == node->row[2][3].id) {
                copyRow_1c8540(out[0], node->row[0]);
                copyRow_1c8540(out[1], node->row[1]);
                copyRow_1c8540(out[2], node->row[2]);
                return 1;
            }
            node = node->next;
        } while (node);
    }
    return 0;
}

void light_get_fog_point(char *arg0, int arg1)
{
    extern unsigned char * light_read_bank;
    unsigned char * value0;
    int value1;

    value0 = light_read_bank;
    value1 = *(int *)(value0 + 28);
    light_find_point_by_id((Node *)value1, (float (*)[4])arg0, (arg1 | 0x400));
}

static void light_free_points(int *arg0)
{
    extern int light_write_bank;
    int *puVar1;

    while (arg0 != (int *)0x0) {
        puVar1 = (int *)*arg0;
        *arg0 = *(int *)(light_write_bank + 0x7c);
        *(int **)(light_write_bank + 0x7c) = arg0;
        arg0 = puVar1;
    }
}

void light_clear_points_character(void) {
    extern int light_write_bank; light_free_points(*(int **)(light_write_bank+24)); *(int **)(light_write_bank+24)=0; *(int **)(light_write_bank+40)=0; }

void light_clear_points_world(void) {
    extern int light_write_bank;
  light_free_points(*(int **)(light_write_bank+28));
  *(int **)(light_write_bank + 28)=0;
  *(int **)(light_write_bank + 44)=0;
  light_cutscene_world_point_count=0;
}

void light_clear_points_simple(void) {
    extern int light_write_bank; light_free_points(*(int **)(light_write_bank+32)); *(int **)(light_write_bank+32)=0; *(int **)(light_write_bank+48)=0; }

void light_clear_points_shadow(void) {
    extern int light_write_bank; light_free_points(*(int **)(light_write_bank+36)); *(int **)(light_write_bank+36)=0; *(int **)(light_write_bank+52)=0; }

int light_alloc_spot(int arg0,int arg1,int arg2,int arg3,
                                  int arg4,int arg5)
{
    extern int light_write_bank;
    int *puVar1;

    puVar1 = *(int **)(light_write_bank + 0x80);
    *(int *)(light_write_bank + 0x80) = *puVar1;
    sceVu0CopyVector((int)(int)(puVar1 + 4),arg1);
    sceVu0CopyVector((int)(int)(puVar1 + 8),arg2);
    sceVu0CopyVector((int)(int)(puVar1 + 0xc),arg3);
    sceVu0CopyVector((int)(int)(puVar1 + 0x10),arg4);
    *puVar1 = (int)arg0;
    puVar1[0x13] = (int)arg5;
    return (int)(int)puVar1;
}

void light_add_spot_character(char *a0, char *a1, char *a2, char *a3, int a4){
    extern unsigned char *light_write_bank;
    int *node,*prev;float f=sceVu0InnerProduct(light_color_luminance_weights,(int)a0);if(!(f<0.01f) && (node=(int *)light_alloc_spot((int)(*(int **)(light_write_bank+56)),(int)a0,(int)a1,(int)a2,(int)a3,a4))){prev=*(int **)(light_write_bank+56);*(int **)(light_write_bank+56)=node;*(int **)node=prev;++*(int *)(light_write_bank+72);}}

void light_add_spot_world(char *a0, char *a1, char *a2, char *a3, int a4){
    extern unsigned char *light_write_bank;
    int *node,*prev;float f=sceVu0InnerProduct(light_color_luminance_weights,(int)a0);if(!(f<0.01f) && (node=(int *)light_alloc_spot((int)(*(int **)(light_write_bank+64)),(int)a0,(int)a1,(int)a2,(int)a3,a4))){prev=*(int **)(light_write_bank+64);*(int **)(light_write_bank+64)=node;*(int **)node=prev;++*(int *)(light_write_bank+76);}}

void light_add_spot_simple(char *arg0, char *arg1, char *arg2, char *arg3, int arg4)
{
    extern int light_write_bank;
    int uVar1;
    int lVar2;

    lVar2 = light_alloc_spot(*(int *)(light_write_bank + 0x3c),(int)arg0,(int)arg1,(int)arg2,(int)arg3,arg4)
    ;
    if (lVar2 != 0) {
        uVar1 = *(int *)(light_write_bank + 0x3c);
        *(int **)(light_write_bank + 0x3c) = (int *)lVar2;
        *(int *)lVar2 = uVar1;
        *(int *)(light_write_bank + 0x50) = *(int *)(light_write_bank + 0x50) + 1;
    }
}

void light_add_spot_shadow(char *arg0, char *arg1, char *arg2, char *arg3, int arg4)
{
    extern int light_write_bank;
    int uVar1;
    int lVar2;

    lVar2 = light_alloc_spot(*(int *)(light_write_bank + 0x44),(int)arg0,(int)arg1,(int)arg2,(int)arg3,arg4)
    ;
    if (lVar2 != 0) {
        uVar1 = *(int *)(light_write_bank + 0x44);
        *(int **)(light_write_bank + 0x44) = (int *)lVar2;
        *(int *)lVar2 = uVar1;
        *(int *)(light_write_bank + 0x54) = *(int *)(light_write_bank + 0x54) + 1;
    }
}

void light_add_cutscene_spot(Vector *color, const Vector *shape, const Vector *position, const Vector *direction, int kind) {
    color->v[3] = 0.1f;
    switch (kind) {
    case 0xD:
        light_add_spot_character((char *)color, (char *)shape, (char *)position, (char *)direction, (kind & 0xFF) | 0x200);
        break;
    case 0xE:
        light_add_spot_world((char *)color, (char *)shape, (char *)position, (char *)direction, 0xE);
        break;
    case 0xF:
        break;
    }
}

int light_copy_spots(const Node_1c8af0 *node, Sample_1c8af0 *out, int *ids)
{
    int count = 0;
    if (node) {
        unsigned dataOffset = 0, idOffset = 0;
        do {
            Sample_1c8af0 *sample = (Sample_1c8af0 *)((char *)out + dataOffset);
            *sample = node->sample;
            *(int *)((char *)ids + idOffset) = node->sample.row[3][3].id;
            dataOffset += sizeof(Sample_1c8af0);
            idOffset += sizeof(int);
            sample->row[2][3].value = 1.0f;
            node = node->next;
            ++count;
        } while (node);
    }
    return count;
}

void light_get_spots_character(char *arg0, char *arg1)
{
    extern unsigned char * light_read_bank;
    unsigned char * value0;
    int value1;

    value0 = light_read_bank;
    value1 = *(int *)(value0 + 0x38);
    light_copy_spots((Node_1c8af0 *)value1, (Sample_1c8af0 *)arg0, (int *)arg1);
}

void light_get_spots_world(char *arg0, char *arg1)
{
    extern unsigned char * light_read_bank;
    unsigned char * value0;
    int value1;

    value0 = light_read_bank;
    value1 = *(int *)(value0 + 0x40);
    light_copy_spots((Node_1c8af0 *)value1, (Sample_1c8af0 *)arg0, (int *)arg1);
}

void light_get_spots_simple(char *arg0, char *arg1)
{
    extern unsigned char * light_read_bank;
    unsigned char * value0;
    int value1;

    value0 = light_read_bank;
    value1 = *(int *)(value0 + 0x3c);
    light_copy_spots((Node_1c8af0 *)value1, (Sample_1c8af0 *)arg0, (int *)arg1);
}

void light_get_spots_shadow(char *arg0, char *arg1)
{
    extern unsigned char * light_read_bank;
    unsigned char * value0;
    int value1;

    value0 = light_read_bank;
    value1 = *(int *)(value0 + 0x44);
    light_copy_spots((Node_1c8af0 *)value1, (Sample_1c8af0 *)arg0, (int *)arg1);
}

int light_copy_spot_at(N1c8bf0 *a0, B64 *a1, int a2) {
    int i = 0;
    while (a0 != 0) {
        if (i == a2) {
            *a1 = *(B64 *)a0->f10;
            return 1;
        }
        i++;
    }
    return 0;
}

int light_get_spot_world_at(char *arg0, int arg1)
{
    extern unsigned char * light_read_bank;
    unsigned char * value0;
    int value1;

    value0 = light_read_bank;
    value1 = *(int *)(value0 + 0x40);
    return light_copy_spot_at((N1c8bf0 *)value1, (B64 *)arg0, arg1);
}

int light_get_spot_shadow_at(char *arg0, int arg1)
{
    extern unsigned char * light_read_bank;
    unsigned char * value0;
    int value1;

    value0 = light_read_bank;
    value1 = *(int *)(value0 + 0x44);
    return light_copy_spot_at((N1c8bf0 *)value1, (B64 *)arg0, arg1);
}

static void light_free_spots(int *arg0)
{
    extern int light_write_bank;
    int *puVar1;

    while (arg0 != (int *)0x0) {
        puVar1 = (int *)*arg0;
        *arg0 = *(int *)(light_write_bank + 0x80);
        *(int **)(light_write_bank + 0x80) = arg0;
        arg0 = puVar1;
    }
}

void light_clear_spots_character(void) {
    extern int light_write_bank; light_free_spots(*(int **)(light_write_bank+56)); *(int **)(light_write_bank+56)=0; *(int **)(light_write_bank+72)=0; }

void light_clear_spots_world(void) {
    extern int light_write_bank; light_free_spots(*(int **)(light_write_bank+64)); *(int **)(light_write_bank+64)=0; *(int **)(light_write_bank+76)=0; }

void light_clear_spots_simple(void) {
    extern int light_write_bank; light_free_spots(*(int **)(light_write_bank+60)); *(int **)(light_write_bank+60)=0; *(int **)(light_write_bank+80)=0; }

void light_clear_spots_shadow(void) {
    extern int light_write_bank; light_free_spots(*(int **)(light_write_bank+68)); *(int **)(light_write_bank+68)=0; *(int **)(light_write_bank+84)=0; }

ListItem *light_alloc_local_fog(ListItem *arg0, void *arg1, Vec4 *arg2, Vec4 *arg3, int arg4) {
    extern void sceVu0CopyVector(void *, void *);
    ListItem *n = light_write_bank_alt->free_list;
    light_write_bank_alt->free_list = n->next;
    sceVu0CopyVector(n->f10, arg1);
    n->f28 = (arg2->y * arg2->x * (arg2->z - arg2->w)) / (arg2->y - arg2->x);
    n->f2c = arg2->z - n->f28 / arg2->x;
    n->f20 = arg2->z;
    n->f24 = arg3->w;
    sceVu0CopyVector(n->f30, arg3);
    n->next = arg0;
    n->f3c = arg4;
    return n;
}

void light_add_local_fog(char *a, char *b, char *c, int d)
{
    extern List *volatile light_write_bank;
    ListItem *entry=light_alloc_local_fog(light_write_bank->head_58,(void *)a,(Vec4 *)b,(Vec4 *)c,d);
    if(entry){
        List *p=light_write_bank;
        ListItem *before=p->head_58;
        p->head_58=entry;
        entry->next=before;
        ++light_write_bank->count_5c;
    }
}

int light_copy_local_fog(const Node *node, Sample_1c7ea0 *out, int *ids)
{
    int count = 0;
    if (node) {
        unsigned dataOffset = 0, idOffset = 0;
        do {
            Sample_1c7ea0 *sample = (Sample_1c7ea0 *)((char *)out + dataOffset);
            dataOffset += sizeof(Sample_1c7ea0);
            copyRow(sample->row[0], node->row[0]);
            copyRow(sample->row[1], node->row[1]);
            copyRow(sample->row[2], node->row[2]);
            *(int *)((char *)ids + idOffset) = sample->row[2][3].id;
            idOffset += sizeof(int);
            ++count;
            node = node->next;
            sample->row[2][3].value = 1.0f;
        } while (node);
    }
    return count;
}

void light_get_local_fog(char *arg0, char *arg1)
{
    extern unsigned char * light_read_bank;
    unsigned char * value0;
    int value1;

    value0 = light_read_bank;
    value1 = *(int *)(value0 + 0x58);
    light_copy_local_fog((Node *)value1, (Sample_1c7ea0 *)arg0, (int *)arg1);
}

static void light_free_local_fog(int *arg0)
{
    extern int light_write_bank;
    int *puVar1;

    while (arg0 != (int *)0x0) {
        puVar1 = (int *)*arg0;
        *arg0 = *(int *)(light_write_bank + 0x84);
        *(int **)(light_write_bank + 0x84) = arg0;
        arg0 = puVar1;
    }
}

void light_clear_local_fog(void) {
    extern int light_write_bank; light_free_local_fog(*(int **)(light_write_bank+88)); *(int **)(light_write_bank+88)=0; *(int **)(light_write_bank+92)=0; }

/* Global type and signature provisional. */ int light_count_spots_world(void) { return (*(int **)0x1ed1760)[19]; }

/* Global type and signature provisional. */ int light_count_points_world(void) { return (*(int **)0x1ed1760)[11]; }

int light_count_shadow_sources(void)
{
    extern unsigned char * light_read_bank;
    unsigned char * value0;
    int value1;
    int value2;
    int value3;
    int value4;
    int value5;
    int value6;
    int value7;

    value0 = light_read_bank;
    value1 = *(int *)(value0 + 0x4c);
    value2 = *(int *)(value0 + 0x48);
    value3 = *(int *)(value0 + 0x2c);
    value4 = *(int *)(value0 + 0x28);
    value5 = *(int *)(value0 + 0x34);
    value6 = *(int *)(value0 + 0x54);
    value7 = *(int *)(value0 + 20);
    return (value7 + (value6 + (value5 + (value4 + (value3 + (value1 + value2))))));
}

/* Global type and signature provisional. */ int light_count_spots_character(void) { return (*(int **)0x1ed1760)[18]; }

/* Global type and signature provisional. */ int light_count_points_character(void) { return (*(int **)0x1ed1760)[10]; }

/* Global type and signature provisional. */ int light_count_directional_world(void) { return (*(int **)0x1ed1760)[4]; }

/* Global type and signature provisional. */ int light_count_directional_character(void) { return (*(int **)0x1ed1760)[3]; }

/* Global type and signature provisional. */ int light_count_spots_simple(void) { return (*(int **)0x1ed1760)[20]; }

/* Global type and signature provisional. */ int light_count_points_simple(void) { return (*(int **)0x1ed1760)[12]; }

/* Global type and signature provisional. */ int light_count_spots_shadow(void) { return (*(int **)0x1ed1760)[21]; }

/* Global type and signature provisional. */ int light_count_points_shadow(void) { return (*(int **)0x1ed1760)[13]; }

/* Global type and signature provisional. */ int light_count_local_fog(void) { return (*(int **)0x1ed1760)[23]; }

int light_is_limited_fog_room(void)
{
    int result0;

    result0 = room_draw_get_room();
    switch (result0) {
    case 0xff:
    case 0x103:
        return 1;
    default:
        return 0;
    }
}

int light_fog_affects_unlit_map(int x) { if (x!=8) return light_is_limited_fog_room(); return 0; }

int light_fog_affects_lit_map(void)
{
    int result0;

    result0 = light_is_limited_fog_room();
    return ((result0 != 0) ^ 1);
}

int light_fog_affects_character(void)
{
    extern List *light_read_bank;
    if (light_read_bank->count_5c != 0) {
        unsigned id;

        if (light_is_limited_fog_room() == 0)
            return 1;
        id = current_character_get_kind();
        if (id == 0x100 || (id >= 0x800u && id <= 0x893u))
            goto blocked;
        if (id < 0x200u)
            goto allowed;
        if (id >= 0x217u)
            goto allowed;
    blocked:
        return 0;
    allowed:
        return 1;
    }
    return 0;
}

void light_load_points_character(void) {
    extern void light_add_point_character(char *a0, char *a1, char *a2, int a3);
    int i;
    int n = scene_get_char_point_count();
    for (i = 0; i < n; i++) {
        char *p = scene_get_char_point_light(i);
        *(int *)(p + 0x2c) |= i;
        light_add_point_character((void *)p, (void *)(p + 0x10), (void *)(p + 0x20), (unsigned char)i);
    }
}

void light_load_points_world(void) {
    extern void light_add_point_world(char *a0, char *a1, char *a2, int a3);
    int i;
    int n = scene_get_world_point_count();
    for (i = 0; i < n; i++) {
        char *p = scene_get_world_point_light(i);
        *(int *)(p + 0x2c) |= i;
        light_add_point_world((void *)p, (void *)(p + 0x10), (void *)(p + 0x20), (unsigned char)i);
    }
}

void light_load_points_shadow(void) {
    int i;
    int n = scene_get_shadow_point_count();
    for (i = 0; i < n; i++) {
        char *p = scene_get_shadow_point_light(i);
        light_add_point_shadow((void *)p, (void *)(p + 0x10), (void *)(p + 0x20), (unsigned char)i | 0x300);
    }
}

void light_load_points_simple(void) {
    int i;
    int n = scene_get_simple_point_count();
    for (i = 0; i < n; i++) {
        char *p = scene_get_simple_point_light(i);
        light_add_point_simple((void *)p, (void *)(p + 0x10), (void *)(p + 0x20), (unsigned char)i);
    }
}

void light_load_point_as_simple(int target, float scale) {
    float tmp[4];
    int i;
    int n;
    Item *it;

    n = scene_get_char_point_count();
    for (i = 0; i < n; i++) {
        it = scene_get_char_point_light(i);
        if (i == target) {
            sceVu0ScaleVector(tmp, it, scale);
            it->f2C |= i;
            light_add_point_simple((void *)tmp, (void *)(it->f10), (void *)(it->f20), (unsigned char)i);
        }
    }
}

void light_load_flickering_point(int flags, float unused, float time)
{
    extern short scene_get_char_point_count(void);
    Object_1c9510 *obj;
    Vector position, extent, axis;
    float scale, projection, phase, dot;
    Vector *pointer;
    int i;
    scene_get_char_point_count();
    obj = scene_get_char_point_light(flags);
    sceVu0ScaleVector(pointer = &position, &obj->row[0], 1.0f);
    obj->flags |= flags;
    axis = light_flicker_luminance_weights;
    phase = light_flicker_curve_position + time * light_flicker_points_per_second;
    light_flicker_curve_position = phase;
    if (!(phase <= 1.0f)) {
        Vector *destination;
        const Vector *source;
        for (i = 0; i < 3; ++i)
            sh3_copy_quad(&light_flicker_color_points[i], &light_flicker_color_points[i+1]);
        scale = 0.85f + 0.6f * math_random_float();
        destination = &light_flicker_newest_color_point;
        source = &light_flicker_base_color;
        sh3_scale_xyzw(source, destination, scale);
        light_flicker_curve_position -= 1.0f;
    }
    math_spline_catmull_rom(&position, light_flicker_color_points, light_flicker_curve_position);
    dot = sh3_fpu_dot3((pointer = &axis)->v, position.v);
    dot = 4.0f * dot;
    projection = dot / 0.76f;
    scene_get_map_vertex_color_scale(&extent);
    extent.v[0] = projection;
    extent.v[1] = projection;
    extent.v[2] = projection;
    scene_set_map_vertex_color_scale(&extent);
    light_add_point_simple((void *)((int)&position), (void *)((int)&obj->row[1]), (void *)((int)((char *)obj + 0x20)), 3);
}

void light_load_point_as_shadow(int arg0) {
    int i;
    int count = scene_get_char_point_count();
    for (i = 0; i < count; i++) {
        Obj *o = scene_get_char_point_light(i);
        o->f2c |= i;
        if (i == arg0) {
            o->f2c |= i;
            light_add_point_shadow((void *)((int)o), (void *)((int)o->f10), (void *)((int)o->f20), (i & 0xFF) | 0x300);
        }
    }
}

void light_load_directional_character(void)
{
    int index;
    int count;
    count = scene_get_char_directional_count();
    index = 0;
    if (0 < count) {
        do {
            Entry *entry = scene_get_char_directional_light(index);
            if (entry != 0) {
                light_add_directional_character(entry, entry->value, (unsigned char)index);
            }
            ++index;
        } while (index < count);
    }
}

void light_load_spots_character(void)
{
    int i;
    int count=scene_get_char_spot_count();
    __int128 vectors[4];
    for(i=0;i<count;++i){
        scene_get_char_spot_light(vectors, i);
        light_add_spot_character((void *)vectors, (void *)(vectors+1), (void *)(vectors+2), (void *)(vectors+3), (unsigned char)i);
    }
}

void light_load_spots_world(void)
{
    extern void light_add_spot_world(char *a0, char *a1, char *a2, char *a3, int a4);
    int i;
    int count=scene_get_world_spot_count();
    __int128 vectors[4];
    for(i=0;i<count;++i){
        scene_get_world_spot_light(vectors, i);
        light_add_spot_world((void *)vectors, (void *)(vectors+1), (void *)(vectors+2), (void *)(vectors+3), (unsigned char)i);
    }
}

void light_load_spots_simple(void)
{
    int i;
    int count=scene_get_simple_spot_count();
    __int128 vectors[4];
    for(i=0;i<count;++i){
        scene_get_simple_spot_light(vectors, i);
        light_add_spot_simple((void *)vectors, (void *)(vectors+1), (void *)(vectors+2), (void *)(vectors+3), (unsigned char)i);
    }
}

void light_load_spots_shadow(void)
{
    int index;
    int count;
    Vector first;
    Vector second;
    Vector third;
    Vector fourth;

    count = scene_get_shadow_spot_count();
    index = 0;
    if (0 < count) {
        do {
            scene_get_shadow_spot_light(&first, index);
            light_add_spot_shadow((void *)(&first), (void *)(&second), (void *)(&third), (void *)(&fourth), (unsigned char)index | 0x300u);
            ++index;
        } while (index < count);
    }
}

int light_is_player_above(float arg0)
{
    State_1c8020 *state = character_get_player();

    return state->frame < arg0;
}

/* Slot and level meanings inferred. */
void light_load_scene(void)
{
    switch (room_draw_get_room()) {
    case 70:
        light_load_points_character();
        light_load_points_shadow();
        light_load_points_simple();
        break;
    case 54:
        light_load_points_character();
        light_load_points_world();
        light_load_points_shadow();
        if (!light_is_player_above(-10.0f)) light_load_points_simple();
        break;
    case 235:
        if (global_flag_is_set(5)) light_load_points_character();
        else if (!light_room_235_flicker_is_on) light_load_point_as_simple(0, 0.5f);
        else {
            float level = 0.5f;
            light_load_flickering_point(0, level, frame_get_seconds());
        }
        light_load_points_shadow();
        light_load_points_simple();
        break;
    case 227:
        if (global_flag_is_set(5)) {
            light_load_point_as_shadow(0);
            switch (cutscene_effect_get_scene()) {
            case 52: light_load_point_as_simple(0, 0.35f); break;
            case 62: light_load_point_as_simple(0, 0.5f); break;
            }
        } else light_load_points_character();
        light_load_points_shadow();
        light_load_points_simple();
        break;
    case 243:
        if (!CHECK(828)) {
            light_load_points_character();
            light_load_points_world();
        }
        light_load_points_shadow();
        light_load_points_simple();
        break;
    default:
        light_load_points_character();
        light_load_points_world();
        light_load_points_shadow();
        light_load_points_simple();
        break;
    }
    light_load_directional_character();
    light_load_spots_character();
    light_load_spots_world();
    light_load_spots_simple();
    light_load_spots_shadow();
}

void light_load_directional_world(void)
{
    int index, count;
    count = scene_get_world_directional_count();
    for (index = 0; index < count; ++index) {
        Slot_1c9c60 *slot = scene_get_world_directional_light(index);
        light_add_directional_world(slot->first, slot->second, (unsigned char)index);
    }
}
