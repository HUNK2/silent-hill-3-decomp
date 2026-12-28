/* model/character_texture_layer: 0x0025b250 to 0x0025cf20. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "game/model/character_texture_layer.h"
#include "game/lighting/character_lights.h"
#include "game/main/global_flags.h"
#include "game/save/game_data.h"

typedef struct Sub Sub;
typedef struct Node25 Node25;

typedef struct {
    int w[4];
} __attribute__((aligned(16))) Qw;
struct Sub {
    char reserved00[0x2];
    unsigned short texture_source;
    char reserved04[0x8];
    unsigned char draw_type;
    unsigned short noise_layer;
    unsigned char pad10[64];
    Qw texture_register;
};
typedef struct {
    unsigned char f0;
    unsigned char f1;
    short f2;
    short f4;
    unsigned char pad6[8];
    unsigned short fe;
    unsigned char pad10[0x10];
    unsigned long long f20;
    unsigned long long f28;
    unsigned long long f30;
    unsigned long long f38;
    int f40;
    int f44;
    int f48;
    int f4c;
    unsigned char f50[0x10];
    float f60;
    float f64;
    float f68;
    float f6c;
    float f70;
    float f74;
    float f78;
    float f7c;
    float f80;
    float f84;
    float f88;
    float f8c;
} Obj;
typedef struct {
    unsigned char modes[2];
    short texture_source;
    char beforeType[10];
    short noise_layer;
    char beforeWords[16];
    unsigned long long words[2];
    char beforeExtents[16];
    int extents[3];
    char beforeAlpha[28];
    float alpha;
} Packet;
typedef struct {
    unsigned char is_active;
    unsigned char is_requested;
    short texture_source;
    unsigned char pad4[0xa];
    short noise_layer;
    unsigned char pad10[0x10];
    long long blend_alpha;
    long long blend_register_number;
    unsigned char pad30[0x10];
    int f40;
    int f44;
    int f48;
    unsigned char pad4c[0x14];
    float offset_u;
    float offset_v;
    float texture_scale;
} Obj_25b5d0;
typedef struct Node {
    unsigned char pad0[0x10];
    struct Node *next;
    unsigned char pad14[0x7C];
} Node;
typedef struct {
    int active_count;
    int f4;
    int first_active;
    Node *first_free;
    Node layers[0x20];
} Pool;
/* Types and field meanings are inferred from register use. */
typedef union {
    __int128 quad;
    struct {
        unsigned char pad0[4];
        unsigned char reservedLow : 2;
        unsigned char flag : 1;
    } bits;
} Vec;
typedef struct {
    volatile unsigned char f0;
    unsigned char f1;
    unsigned short f2;
    unsigned short f4;
    unsigned char pad6[0x8];
    unsigned short fe;
    unsigned char pad10[0x40];
    Vec f50;
    unsigned char pad60[0x10];
    float f70;
    float f74;
    float f78;
    float f7c;
    float f80;
    float f84;
    float f88;
    float f8c;
} Obj_25b940;
/* Node field offsets and initializer interfaces are provisional. */
struct Node25 {
    unsigned char prefix[6];
    unsigned short sub;
    unsigned int f08;
    unsigned int flags;
    Node25 *next;
    unsigned char unknown[0x2c];
    float position[4];
};
typedef struct Node_25bb50 {
    unsigned char fields[6];
    unsigned short character_id;
    int character_kind, unused;
    struct Node_25bb50 *next;
} Node_25bb50;
/* Three equal-sized records. The second receives an extra zero argument. */
typedef struct { char bytes[0x90]; } Object;
typedef unsigned int quad __attribute__((mode(TI)));
/* Quadword fields are opaque and require 16-byte alignment. */

/* 16-byte field at offset 32. Type 1 clears bits 4 and 5. */
typedef union {
    __int128 q;
    struct { unsigned char low:4, mode:2, high:2; } bits;
} Attribute;
typedef struct { int id; unsigned short type; unsigned char state[26]; Attribute attr; } Node_25c000;
typedef struct {
    unsigned char is_active;
    unsigned char is_requested;
    unsigned short texture_source;
    unsigned short draw_mode;
    unsigned char pad6[6];
    unsigned char draw_type;
    unsigned char padD;
    short noise_layer;
    unsigned char pad10[0x10];
    unsigned long long blend_alpha;
    unsigned long long blend_register_number;
    unsigned char pad30[0x50];
    float near_alpha;
    float far_alpha;
    float far_depth;
    float near_depth;
} Packet_25c290;
/* Inferred effect preset and GS ALPHA register pair. */
typedef struct {
    unsigned char active,is_requested;
    short limit,time;
    char data[6],mode,pad;
    short param;
    int fields[4];
    unsigned long long alpha,reg;
    int work[4],r,g,b,a;
    float more[6],scale;
} Effect;
#define SET(scaleArg,R,G,B,A,fix,blend) do { \
    p->scale=scaleArg; p->r=R; p->g=G; p->b=B; p->a=A; \
    p->reg=0x42; p->alpha=((unsigned long long)(fix)<<32)|(blend); \
} while(0)
typedef struct {
    unsigned char f0;
    unsigned char is_requested;
    short f2;
    short f4;
    char pad6[0x8];
    short fE;
    char pad10[0x10];
    unsigned long long f20;
    unsigned long long f28;
    char pad30[0x10];
    int f40;
    int f44;
    int f48;
    char pad4C[0x14];
    float f60;
    float f64;
    float f68;
} State;
typedef struct { unsigned char a; } Node_25c7a0;
typedef struct Node_25c8c0 { char a,b,pad[6]; int character_kind,unknown; struct Node_25c8c0 *next; } Node_25c8c0;
/* Callback parameter types inferred from adjacent uses. */
typedef void (*Draw)(void *, void *);
typedef void (*Prepare)(void *, void *, void *);
typedef void (*Init)(void *);
/* Select the transfer path using the model's lookup byte. */
typedef struct {
    int index;
    int offset;
} Lookup;
typedef struct {
    unsigned char prefix[0x38];
    int offset;
} State_25cb30;

extern void *memset(void *, int, unsigned);
extern int math_random_int(void);
extern float math_random_float(void);
extern void model_transparent_build_layered_part(void *);
extern void model_draw_layered_part(void *, void *, int);
extern void model_transparent_build_part(void *);
extern void model_draw_part(void *, void *, void *);
extern void model_vu1_add_layered_part(void *,void *);
extern void model_vu1_add_part(void *,void *);
extern Vec *noise_layer_get_target_texture(void);
extern void noise_layer_get_texture(void *);
extern void noise_layer_select(unsigned short);
extern void noise_layer_restore(void);
extern void texture_layer_load_texture(Sub *arg0);
extern void texture_layer_init_defaults(Obj *arg0);
extern void texture_layer_init_nse(Packet *packet, int resource);
extern void texture_layer_init_bg_spi(Packet *packet, int resource);
extern void texture_layer_init_aid(Obj_25b5d0 *obj, unsigned int id);
extern void texture_layer_init_lix(unsigned char *arg0, int unused2);
extern void texture_layer_update(Obj_25b940 *obj);
static Node25 *texture_layer_find_in_list(unsigned id,unsigned sub);
static Node25 *texture_layer_find(unsigned id,unsigned sub);
extern void texture_layer_select(int arg0, int arg1);
static Node25 *texture_layer_find_own(unsigned id,unsigned sub);
static unsigned char texture_layer_bhr_part_has_layer(State_25cb30 *state, int slot, int flags);
extern void texture_layer_bhr_add_part(State_25cb30 *state, void *out);
extern unsigned char texture_layer_claudia_part_flags[];
extern unsigned char texture_layer_claudia_part_0_1_has_layer;
extern unsigned char texture_layer_claudia_part_0_3_has_layer;
extern unsigned char texture_layer_claudia_part_0_4_has_layer;
extern char texture_layer_player_part_flags[];
extern unsigned char texture_layer_player_part_2_6_has_layer;
extern char texture_layer_late_costume_part_flags[];
extern unsigned char texture_layer_late_costume_part_2_2_has_layer;
extern char texture_layer_costume_3_part_flags[];
extern unsigned char texture_layer_bhr_part_flags[][9];
extern unsigned event_flags_800;
extern int texture_layer_saved_selection;
extern unsigned char * texture_layer_player_current_part_flags_alt;
extern void *texture_layer_player_current_part_flags;
extern Draw texture_layer_opaque_part_builder;
extern Init texture_layer_transparent_part_builder;
extern signed char texture_layer_shared_is_requested;
extern unsigned char texture_layer_shared_draw_type;
extern char texture_layer_mirror_player_alt[];
extern signed char texture_layer_mirror_player_is_requested;
extern State texture_layer_player_alt;
extern signed char texture_layer_player_is_requested;
extern int texture_layer_pool_alt;
extern Node25 *texture_layer_active_list;
extern Node_25bb50 *texture_layer_free_list;
extern Node25 *texture_layer_free_list_alt;
extern Draw texture_layer_opaque_part_builder;
extern Init texture_layer_transparent_part_builder;
extern Prepare texture_layer_transparent_part_emitter;
extern Prepare texture_layer_transparent_part_emitter;
extern Node25 *texture_layer_active_list;

static Node25 *texture_layer_find_in_list(unsigned id,unsigned sub) {
     Node25 *p; for(p=texture_layer_active_list;p;p=p->next) { if(p->f08==id && p->sub==sub) return p; } return 0; }

static Node25 *texture_layer_find(unsigned id,unsigned sub) {
    extern Node25 texture_layer_player[];
    extern Node25 texture_layer_mirror_player[];
    extern Node25 texture_layer_shared[]; Node25 *p; switch(id) { case 0x100: return texture_layer_player; case 0x180: return texture_layer_mirror_player; } if ((id>=0x200 && id<0x216) || id>=0x1033 || id==0x101f) { p=texture_layer_find_in_list(id,sub); if(p) return p; return 0; } return texture_layer_shared; }

static Node25 *texture_layer_find_own(unsigned id,unsigned sub)
{
    extern Node25 texture_layer_shared[];
    Node25 *node = texture_layer_find(id, sub);
    if (node == texture_layer_shared)
        node = 0;
    return node;
}

int texture_layer_set_alpha_by_id(int a,int b,int c) { int p=(int)texture_layer_find_own(a,b); if(!p) return -1; *(char *)(p+0x24)=c; return c; }

static unsigned char texture_layer_bhr_part_has_layer(State_25cb30 *state, int slot, int flags)
{
    extern Lookup *texture_layer_part_index_table;
    unsigned short index = *(unsigned short *)((unsigned char *)state + state->offset);
    Lookup *entry = &texture_layer_part_index_table[index];
    return texture_layer_bhr_part_flags[entry->index][entry->offset];
}

void texture_layer_bhr_add_part(State_25cb30 *state, void *out)
{
    extern void model_vu1_add_layered_part(State_25cb30 *, void *);
    extern void model_vu1_add_part(State_25cb30 *, void *);
    if (texture_layer_bhr_part_has_layer(state, 0, 0))
        model_vu1_add_layered_part(state, out);
    else
        model_vu1_add_part(state, out);
}

void texture_layer_load_texture(Sub *arg0) {
    noise_layer_select(arg0->noise_layer);
    if (arg0->texture_source != 2) {
        noise_layer_get_texture((void *)((int)&arg0->texture_register));
    } else {
        arg0->texture_register = *(Qw *)noise_layer_get_target_texture();
    }
    noise_layer_restore();
}

void texture_layer_init_defaults(Obj *arg0) {
    arg0->f28 = 0x42;
    arg0->f20 = 0x8000000062ULL;
    arg0->f38 = 0x47;
    arg0->f30 = 0x5001C;
    arg0->f48 = 0xA0;
    arg0->f44 = 0xA0;
    arg0->f40 = 0xA0;
    arg0->f4c = 0x80;
    arg0->f64 = 0.0f;
    arg0->f60 = 0.0f;
    arg0->f68 = 1.0f;
    arg0->f6c = 0.35714287f;
    arg0->f0 = 0;
    arg0->f1 = 0;
    arg0->f4 = 0;
    arg0->f2 = 1;
    arg0->fe = 0;
    noise_layer_select(arg0->fe);
    noise_layer_get_texture((void *)((int)arg0->f50));
    noise_layer_restore();
    arg0->f80 = 128.0f;
    arg0->f84 = 3.0f;
    arg0->f88 = -700.0f;
    arg0->f8c = -150.0f;
    arg0->f70 = arg0->f80;
    arg0->f74 = arg0->f84;
    arg0->f78 = (-arg0->f80 * arg0->f88 + arg0->f84 * arg0->f8c) / (arg0->f8c - arg0->f88);
    arg0->f7c = (arg0->f80 - arg0->f84) / (arg0->f8c - arg0->f88);
}

/* Field types and callback signatures are inferred from register use. */

void texture_layer_init_zbb(unsigned char * object0)
{
    *(int *)(object0 + 0x68) = 0x3fc00000;
    *(signed char *)(object0) = 1;
    *(signed char *)(object0 + 1) = 1;
    *(short *)(object0 + 2) = 1;
    *(short *)(object0 + 14) = 1;
}

/* Ghidra draft. Types, field offsets and prototypes are provisional. */

void texture_layer_init_bhr(unsigned char *arg0,int arg1)
{
    *arg0 = 1;
    arg0[1] = 1;
    *(unsigned short *)(arg0 + 2) = 1;
    *(unsigned short *)(arg0 + 0xe) = 2;
    *(int *)(arg0 + 0x4c) = 0x80;
    if (arg1 == 0) {
        *(int *)(arg0 + 0x40) = 100;
        *(int *)(arg0 + 0x48) = 0xa0;
        *(int *)(arg0 + 0x44) = 0xa0;
        *(int *)(arg0 + 0x68) = 0x4009999a;
    }
    else {
        *(int *)(arg0 + 0x40) = 0x50;
        *(int *)(arg0 + 0x48) = 0x82;
        *(int *)(arg0 + 0x44) = 0x82;
        *(int *)(arg0 + 0x68) = 0x3fa66666;
    }
}

void texture_layer_init_mirror_player(char *arg0, int unused2)
{
    *(unsigned char *)arg0 = 0;
    *(unsigned char *)(arg0 + 1) = 0;
    *(unsigned short *)(arg0 + 2) = 1;
    *(unsigned short *)(arg0 + 0xe) = 0;
    noise_layer_select((unsigned)*(unsigned short *)(arg0 + 0xe));
    noise_layer_get_texture((void *)(arg0 + 0x50));
    noise_layer_restore();
    *(int *)(arg0 + 0x40) = 0x80;
    *(int *)(arg0 + 0x60) = 0x3f000000;
    *(int *)(arg0 + 100) = 0x3e800000;
    *(int *)(arg0 + 0x68) = 0x3f800000;
}

void texture_layer_init_nse(Packet *packet, int resource)
{
    if (resource == 0x152) {
        packet->modes[0] = 0;
        packet->modes[1] = 0;
        packet->words[1] = 0x42;
        packet->words[0] = 0x7800000061ULL;
        packet->extents[0] = 0x64;
        packet->extents[1] = 0xa0;
        packet->extents[2] = 0xa0;
        packet->noise_layer = 2;
        packet->texture_source = 1;
    }
}

void texture_layer_init_bg_spi(Packet *packet, int resource)
{
    if (resource == 0x151) {
        packet->words[1] = 0x42;
        packet->words[0] = 0x7800000061ULL;
    } else {
        packet->words[1] = 0x42;
        packet->words[0] = 0x4000000069ULL;
        packet->alpha = 0.8f;
    }
    packet->modes[0] = 0;
    packet->modes[1] = 0;
    packet->extents[0] = 0x50;
    packet->extents[1] = 0x82;
    packet->extents[2] = 0x82;
    packet->noise_layer = 2;
    packet->texture_source = 1;
}

void texture_layer_init_aid(Obj_25b5d0 *obj, unsigned int id) {
    if ((id >= 0x1c1 && id <= 0x1c6) || id == 0x19c || id == 0x19d) {
        obj->texture_source = 1;
        obj->is_active = 1;
        obj->is_requested = 1;
        obj->noise_layer = 1;
        obj->offset_u = 0.5f * math_random_float();
        obj->offset_v = 0.5f * math_random_float();
        obj->texture_scale = 1.2f * (1.0f + 0.15f * math_random_float());
        obj->f40 = 0x69;
        obj->f44 = 0xa0;
        obj->f48 = 0xbe;
        obj->blend_register_number = 0x42LL;
        obj->blend_alpha = 0x0000004000000061LL;
        texture_layer_load_texture((Sub *)obj);
    } else {
        obj->is_active = 0;
        obj->is_requested = 0;
    }
}

void texture_layer_init_lix(unsigned char *arg0, int unused2) {
    *(short *)(arg0 + 0x2) = 2;
    *(short *)(arg0 + 0xE) = 0;
    *(float *)(arg0 + 0x60) = 0.5f * math_random_float();
    *(float *)(arg0 + 0x64) = 0.5f * math_random_float();
    *(float *)(arg0 + 0x68) = 1.0f;
    *(int *)(arg0 + 0x40) = 0x64;
    *(int *)(arg0 + 0x48) = 0xA0;
    *(int *)(arg0 + 0x44) = 0xA0;
    *(unsigned long long *)(arg0 + 0x28) = 0x42;
    *(unsigned long long *)(arg0 + 0x20) = 0x8000000061ULL;
    texture_layer_load_texture((Sub *)arg0);
}

void texture_layer_init_pool(void) {
    extern Pool texture_layer_pool;
    int i;
    memset(&texture_layer_pool, 0, 0x1210);
    texture_layer_pool.first_active = 0;
    texture_layer_pool.first_free = &texture_layer_pool.layers[0];
    texture_layer_pool.active_count = 0;
    for (i = 0; i < 0x17; i += 8) {
        texture_layer_pool.layers[i + 0].next = &texture_layer_pool.layers[i + 1];
        texture_layer_pool.layers[i + 1].next = &texture_layer_pool.layers[i + 2];
        texture_layer_pool.layers[i + 2].next = &texture_layer_pool.layers[i + 3];
        texture_layer_pool.layers[i + 3].next = &texture_layer_pool.layers[i + 4];
        texture_layer_pool.layers[i + 4].next = &texture_layer_pool.layers[i + 5];
        texture_layer_pool.layers[i + 5].next = &texture_layer_pool.layers[i + 6];
        texture_layer_pool.layers[i + 6].next = &texture_layer_pool.layers[i + 7];
        texture_layer_pool.layers[i + 7].next = &texture_layer_pool.layers[i + 8];
    }
    for (; i < 0x1F; i++) {
        texture_layer_pool.layers[i].next = &texture_layer_pool.layers[i + 1];
    }
    texture_layer_pool.layers[i].next = 0;
}

void texture_layer_update(Obj_25b940 *obj) {
    extern void noise_layer_get_texture(void *);
    extern void noise_layer_restore(void);
    Vec *flags;

    obj->f0 = obj->f1;
    if (obj->f0 == 0) {
        return;
    }
    noise_layer_select(obj->fe);
    switch (obj->f2) {
    case 0:
    case 1:
        noise_layer_get_texture((void *)(&obj->f50));
        break;
    case 2:
        obj->f50 = *noise_layer_get_target_texture();
        break;
    }
    noise_layer_restore();
    flags = &obj->f50;
    switch (obj->f4) {
    case 0:
        break;
    case 1:
        obj->f70 = obj->f80;
        obj->f74 = obj->f84;
        obj->f78 = (-obj->f80 * obj->f88 + obj->f84 * obj->f8c) / (obj->f8c - obj->f88);
        obj->f7c = (obj->f80 - obj->f84) / (obj->f8c - obj->f88);
        flags->bits.flag = 0;
        break;
    }
}

int texture_layer_remove(int identifier, int type)
{
    Node_25bb50 *node, *previous;
    for (node = ((Node_25bb50 *)texture_layer_active_list), previous = 0; node; previous = node, node = node->next) {
        if (node->character_kind == identifier && node->character_id == type) {
            if (previous) previous->next = node->next;
            else texture_layer_active_list = (Node25 *)(node->next);
            node->next = texture_layer_free_list;
            texture_layer_free_list = node;
            --texture_layer_pool_alt;
            return 1;
        }
    }
    return -1;
}

void texture_layer_add(unsigned int a0, unsigned int a1) {
    extern int texture_layer_pool;
    extern void texture_layer_init_lix(Node25 *, int);
    Node25 *s0;
    if (texture_layer_find_in_list(a0, a1) == 0) {
        s0 = texture_layer_free_list_alt;
        texture_layer_free_list_alt = s0->next;
        s0->next = texture_layer_active_list;
        texture_layer_active_list = s0;
        texture_layer_init_defaults((Obj *)s0);
        switch (a0) {
        case 0x215:
            texture_layer_init_bhr((unsigned char *)s0, a1);
            break;
        case 0x103d:
            texture_layer_init_zbb((unsigned char *)s0);
            break;
        case 0x202:
            texture_layer_init_aid((Obj_25b5d0 *)s0, a1);
            break;
        case 0x20b:
            texture_layer_init_lix(s0, a1);
            break;
        case 0x203:
            texture_layer_init_nse((Packet *)s0, a1);
            break;
        case 0x101f:
            texture_layer_init_bg_spi((Packet *)s0, a1);
            break;
        }
        s0->f08 = a0;
        s0->sub = (unsigned short)a1;
        texture_layer_pool++;
    }
}

void texture_layer_init_all(void)
{
    extern Object texture_layer_player;
    extern Object texture_layer_mirror_player;
    extern Object texture_layer_shared;
    memset(&texture_layer_player, 0, sizeof(Object));
    memset(&texture_layer_mirror_player, 0, sizeof(Object));
    memset(&texture_layer_shared, 0, sizeof(Object));
    texture_layer_init_defaults((Obj *)&texture_layer_player);
    texture_layer_init_defaults((Obj *)&texture_layer_mirror_player);
    texture_layer_init_mirror_player((void *)(&texture_layer_mirror_player), 0);
    texture_layer_init_defaults((Obj *)&texture_layer_shared);
    texture_layer_init_pool();
}

void texture_layer_update_all(void)
{
    extern unsigned char texture_layer_player[];
    extern unsigned char texture_layer_mirror_player[];
    extern unsigned char texture_layer_shared[];
    int iVar1;

    iVar1 = ((int)texture_layer_active_list);
    texture_layer_update((Obj_25b940 *)((int)texture_layer_player));
    texture_layer_update((Obj_25b940 *)((int)texture_layer_mirror_player));
    texture_layer_update((Obj_25b940 *)((int)texture_layer_shared));
    for (; iVar1 != 0; iVar1 = *(int *)(iVar1 + 0x10)) {
        texture_layer_update((Obj_25b940 *)iVar1);
    }
}

void texture_layer_remove_for_character(unsigned arg0,int arg1)
{
    if ((arg0 != 0x100) && (arg0 != 0x180)) {
        if (!((arg0 < 0x200) || (0x215 < arg0))) {
            texture_layer_remove(arg0,arg1);
        }
        else {
            if ((0x1032 < arg0) || (arg0 == 0x101f)) {
                texture_layer_remove(arg0,arg1);
            }
        }
    }
}

void texture_layer_add_for_character(unsigned int a0, unsigned int a1) {
    if (a0 == 0x100) {
        return;
    }
    if (a0 == 0x180) {
        texture_layer_init_mirror_player((void *)texture_layer_mirror_player_alt, 0);
        return;
    }
    if (a0 >= 0x200 && a0 < 0x216) {
        texture_layer_add(a0, a1);
    } else if (a0 >= 0x1033 || a0 == 0x101F) {
        texture_layer_add(a0, a1);
    }
}

 void texture_layer_get_texture(quad *p) {
    extern quad *texture_layer_selected; *p = texture_layer_selected[5]; }

void texture_layer_set_texture(const Vector *src) {
    extern Vector *texture_layer_selected; texture_layer_selected[5]=*src; }

void texture_layer_refresh_texture(void) {
    extern Sub *texture_layer_selected;
    Qw tmp;
    noise_layer_select(texture_layer_selected->noise_layer);
    switch (texture_layer_selected->texture_source) {
    case 2:
        texture_layer_selected->texture_register = *(Qw *)noise_layer_get_target_texture();
        break;
    default:
        noise_layer_get_texture((void *)((int)&tmp));
        texture_layer_selected->texture_register = tmp;
    }
    noise_layer_restore();
}

 void texture_layer_get_blend(quad *p) {
    extern quad *texture_layer_selected; *p = texture_layer_selected[2]; }

void texture_layer_get_draw_blend(Attribute *out)
{
    extern Node_25c000 *texture_layer_selected;
    Attribute value;
    switch (texture_layer_selected->type) {
    case 0:
    case 2:
        *out = texture_layer_selected->attr;
        break;
    case 1:
        value = texture_layer_selected->attr;
        value.bits.mode = 0;
        *out = value;
        break;
    }
}

void texture_layer_set_blend(const Vector *src) {
    extern Vector *texture_layer_selected; texture_layer_selected[2]=*src; }

/* Global type and signature provisional. */ unsigned short texture_layer_get_draw_mode(void) { return (*(unsigned short **)0x393f00)[2]; }

/* Global type and signature provisional. */ void texture_layer_set_draw_mode(short x) { (*(short **)0x393f00)[2] = x; }

/* Global type and signature provisional. */ void texture_layer_set_noise_layer(short x) { (*(short **)0x393f00)[7] = x; }

 void texture_layer_get_color(quad *p) {
    extern quad *texture_layer_selected; *p = texture_layer_selected[4]; }

void texture_layer_set_color(const Vector *src) {
    extern Vector *texture_layer_selected; texture_layer_selected[4]=*src; }

 void texture_layer_get_texcoord_transform(quad *p) {
    extern quad *texture_layer_selected; *p = texture_layer_selected[6]; }

void texture_layer_set_texcoord_transform(const Vector *src) {
    extern Vector *texture_layer_selected; texture_layer_selected[6]=*src; }

void texture_layer_get_scaled_transform(float *arg0)
{
    extern int texture_layer_selected;
    *arg0 = *(float *)(texture_layer_selected + 0x60) * *(float *)(texture_layer_selected + 0x6c);
    arg0[1] = *(float *)(texture_layer_selected + 100) * *(float *)(texture_layer_selected + 0x6c);
    arg0[2] = *(float *)(texture_layer_selected + 0x68) * *(float *)(texture_layer_selected + 0x6c);
}

 void texture_layer_get_fade_params(quad *p) {
    extern quad *texture_layer_selected; *p = texture_layer_selected[7]; }

/* Global type and signature provisional. */ unsigned char texture_layer_is_enabled(void) { return (*(unsigned char **)0x393f00)[0]; }

/* Global type and signature provisional. */ void texture_layer_set_enabled(char x) { (*(char **)0x393f00)[1] = x; }

/* Global type and signature provisional. */ void texture_layer_set_texture_source(short x) { (*(short **)0x393f00)[1] = x; }

/* Global type and signature provisional. */ void texture_layer_set_type(char x) { (*(char **)0x393f00)[12] = x; }

void texture_layer_select(int arg0, int arg1)
{
    extern int texture_layer_selected;
    int value0;
    int result1;

    value0 = texture_layer_selected;
    texture_layer_saved_selection = value0;
    result1 = (int)texture_layer_find(arg0, arg1);
    texture_layer_selected = result1;
}

void texture_layer_restore(void) {
    extern int texture_layer_selected; texture_layer_selected=texture_layer_saved_selection; }

float texture_layer_get_fade_start(void) {
    extern float *texture_layer_selected; return texture_layer_selected[34]; }

void texture_layer_set_fade_start(float x) {
    extern float *texture_layer_selected; texture_layer_selected[34] = x; }

float texture_layer_get_fade_end(void) {
    extern float *texture_layer_selected; return texture_layer_selected[35]; }

void texture_layer_set_fade_end(float x) {
    extern float *texture_layer_selected; texture_layer_selected[35] = x; }

void texture_layer_start_fade(int id, int value, float arg0, float arg1, float arg2, float arg3) {
    extern Packet_25c290 *texture_layer_selected;
    texture_layer_select(id, value);
    texture_layer_selected->near_alpha = arg2;
    texture_layer_selected->far_depth = arg0;
    texture_layer_selected->far_alpha = arg3;
    texture_layer_selected->near_depth = arg1;
    texture_layer_selected->is_active = 1;
    texture_layer_selected->is_requested = 1;
    texture_layer_selected->noise_layer = 1;
    texture_layer_selected->draw_mode = 1;
    texture_layer_selected->texture_source = 1;
    texture_layer_selected->draw_type = 0;
    texture_layer_selected->blend_register_number = 0x42;
    texture_layer_selected->blend_alpha = 0x8000000054ULL;
    texture_layer_restore();
}

void texture_layer_start_event_preset(int id,int param,int limit)
{
    extern Effect texture_layer_player;
    Effect *p=&texture_layer_player;
    int random=math_random_int()&256;
    texture_layer_player.param=param;
    texture_layer_player.limit=limit;
    texture_layer_player.active=1;
    texture_layer_player.is_requested=1;
    texture_layer_player.time=0;
    if(random) p->mode=2;
    else p->mode=0;
    switch(id){
    case 254: case 258:
        SET(1,110,130,205,127,160,0x62);
        break;
    case 265:
        SET(1.25f,75,150,190,127,128,0x61);
        break;
    case 243:
        if((event_flags_800>>28)&1) SET(1.25f,100,140,140,127,100,0x62);
        else SET(1.25f,75,150,190,127,128,0x61);
        break;
    case 194: case 200:
        SET(1,70,160,160,110,160,0x61);
        break;
    case 252:
        SET(2,100,140,140,127,128,0x61);
        break;
    case 197:
        SET(1,128,128,128,128,128,0x61);
        break;
    }
    texture_layer_select(256,0);
    texture_layer_refresh_texture();
    texture_layer_restore();
}

/* Global structure and mode-field meanings are provisional. */
void texture_layer_start_random_preset(int unused, int a1, int a2, int mode)
{
    State *state;
    texture_layer_player_alt.fE = a1;
    texture_layer_player_alt.f2 = a2;
    texture_layer_player_alt.f4 = 0;
    texture_layer_player_alt.f0 = 1;
    texture_layer_player_alt.is_requested = 1;
    state = &texture_layer_player_alt;
    switch (mode) {
    case 1:
        state->f68 = 1.0f;
        state->f40 = 0x46;
        state->f48 = 0x80;
        state->f44 = 0x80;
        break;
    case 2:
    default:
        state->f60 = 0.1375f;
        state->f64 = -0.025f;
        state->f68 = 2.0f;
        state->f48 = 0xa0;
        state->f44 = 0xa0;
        state->f40 = 0xa0;
        break;
    }
    state->f28 = 0x42;
    state->f20 = 0x8000000062ULL;
    texture_layer_select(0x100, 0);
    texture_layer_refresh_texture();
    texture_layer_restore();
}

Node25 *texture_layer_set_enabled_by_id(unsigned a,unsigned b,int c) { Node25 *p=texture_layer_find(a,b); if(p) p->prefix[1]=c; return p; }

int texture_layer_is_enabled_by_id(unsigned a,unsigned b) { Node_25c7a0 *p=(Node_25c7a0 *)texture_layer_find(a,b); if (p) return p->a; return 0; }

void texture_layer_disable_all(void)
{
    int iVar1;

    for (iVar1 = ((int)texture_layer_active_list); iVar1 != 0; iVar1 = *(int *)(iVar1 + 0x10)) {
        *(unsigned char *)(iVar1 + 1) = 0;
    }
    texture_layer_player_is_requested = 0;
    texture_layer_mirror_player_is_requested = 0;
    texture_layer_shared_is_requested = 0;
}

void texture_layer_set_color_by_id(unsigned id, unsigned sub, const float *position)
{
    Node25 *node = texture_layer_find_own(id, sub);
    if (node)
        sh3_copy_quad(node->position, position);
}

void texture_layer_set_enabled_by_kind(int id,char value) {
     Node_25c8c0 *p=((Node_25c8c0 *)texture_layer_active_list); while(p) { if (p->character_kind==id) { p->b=value; p->a=value; } p=p->next; } }

void texture_layer_set_part_table(char *p) {
    extern char *texture_layer_part_index_table; texture_layer_part_index_table = p + *(int *)(p+60); }

unsigned char texture_layer_claudia_part_has_layer(unsigned char * object0, int unused2, int unused3)
{
    extern unsigned char * texture_layer_part_index_table;
    int value0;
    unsigned char * value1;
    unsigned short value2;
    int value3;
    int value4;
    unsigned char value5;

    value0 = *(int *)(object0 + 0x38);
    value1 = texture_layer_part_index_table;
    value2 = *(unsigned short *)((object0 + value0));
    value3 = *(int *)((value1 + ((unsigned)value2 * 8)));
    value4 = *(int *)((value1 + ((unsigned)value2 * 8)) + 4);
    value5 = *(unsigned char *)((value4 + (texture_layer_claudia_part_flags + ((unsigned)value3 * 8))));
    return value5;
}

void texture_layer_claudia_add_part(void *p,void *view){
    if(texture_layer_claudia_part_has_layer(p,0,0)){model_vu1_add_layered_part(p,view);return;} model_vu1_add_part(p,view);}

void texture_layer_claudia_select_draw(void)
{
    switch (texture_layer_shared_draw_type) {
    case 0:
        texture_layer_claudia_part_0_4_has_layer = 1;
        texture_layer_opaque_part_builder = texture_layer_claudia_add_part;
        texture_layer_transparent_part_emitter = model_draw_part;
        texture_layer_transparent_part_builder = model_transparent_build_part;
        texture_layer_claudia_part_0_3_has_layer = 1;
        texture_layer_claudia_part_0_1_has_layer = 1;
        break;
    case 1:
        texture_layer_opaque_part_builder = model_vu1_add_layered_part;
        texture_layer_transparent_part_emitter = model_draw_part;
        texture_layer_transparent_part_builder = model_transparent_build_part;
        break;
    case 2:
        texture_layer_claudia_part_0_3_has_layer = 0;
        texture_layer_claudia_part_0_1_has_layer = 1;
        texture_layer_claudia_part_0_4_has_layer = 0;
        break;
    }
}

unsigned char texture_layer_player_part_has_layer(unsigned char * object0, int unused2, int unused3)
{
    extern unsigned char * texture_layer_part_index_table;
    int value0;
    unsigned char * value1;
    unsigned short value2;
    unsigned char * value3;
    int value4;
    int value5;
    unsigned char value6;

    value0 = *(int *)(object0 + 0x38);
    value1 = texture_layer_part_index_table;
    value2 = *(unsigned short *)((object0 + value0));
    value3 = texture_layer_player_current_part_flags_alt;
    value4 = *(int *)((value1 + ((unsigned)value2 * 8)));
    value5 = *(int *)((value1 + ((unsigned)value2 * 8)) + 4);
    value6 = *(((value3 + ((unsigned)value4 * 8)) + value5));
    return value6;
}

void texture_layer_player_add_part(void *p,void *view){
    if(texture_layer_player_part_has_layer(p,0,0)){model_vu1_add_layered_part(p,view);return;} model_vu1_add_part(p,view);}

void texture_layer_player_select_draw(void) {
    extern Sub *texture_layer_selected;
    unsigned int v;

    v = game_data_get_costume();
    if (v < 3u) {
        texture_layer_player_current_part_flags = texture_layer_player_part_flags;
    } else if (v == 3) {
        texture_layer_player_current_part_flags = texture_layer_costume_3_part_flags;
    } else {
        texture_layer_player_current_part_flags = texture_layer_late_costume_part_flags;
    }
    switch (texture_layer_selected->draw_type) {
        case 0:
            texture_layer_player_part_2_6_has_layer = 1;
            texture_layer_opaque_part_builder = model_vu1_add_layered_part;
            texture_layer_transparent_part_emitter = (Prepare)model_draw_layered_part;
            texture_layer_transparent_part_builder = model_transparent_build_layered_part;
            texture_layer_late_costume_part_2_2_has_layer = 1;
            break;
        case 1:
            texture_layer_player_part_2_6_has_layer = 1;
            texture_layer_opaque_part_builder = texture_layer_player_add_part;
            texture_layer_transparent_part_emitter = (Prepare)model_draw_layered_part;
            texture_layer_transparent_part_builder = model_transparent_build_layered_part;
            texture_layer_late_costume_part_2_2_has_layer = 1;
            break;
        case 2:
            texture_layer_player_part_2_6_has_layer = 0;
            texture_layer_opaque_part_builder = texture_layer_player_add_part;
            texture_layer_transparent_part_emitter = model_draw_part;
            texture_layer_transparent_part_builder = model_transparent_build_part;
            texture_layer_late_costume_part_2_2_has_layer = 0;
            break;
    }
}

/* Signature and global addresses provisional. */  unsigned char texture_layer_get_player_type(void) { return *(unsigned char *)0x1f4561c; }

void texture_layer_select_draw_funcs(char *a0, int a1, int unused3) {
    extern unsigned char *texture_layer_selected;
    if (*texture_layer_selected == 0) {
            texture_layer_opaque_part_builder = model_vu1_add_part;
            texture_layer_transparent_part_emitter = model_draw_part;
            texture_layer_transparent_part_builder = model_transparent_build_part;
        character_lights_set_ambient_w_plain();
        return;
    }
    texture_layer_set_part_table(a0);
    if (a1 >= 0x100 && a1 < 0x185) {
        if (global_flag_is_set(5) != 0) {
            switch (a1) {
            case 0x102:
            case 0x182:
                texture_layer_claudia_select_draw();
                goto activate;
            case 0x100:
            case 0x180:
                texture_layer_player_select_draw();
                goto activate;
            default:
                texture_layer_opaque_part_builder = model_vu1_add_part;
                texture_layer_transparent_part_emitter = model_draw_part;
                texture_layer_transparent_part_builder = model_transparent_build_part;
            }
        } else {
            texture_layer_player_select_draw();
        }
    } else {
        switch (a1) {
        case 0x215:
            texture_layer_opaque_part_builder = (Draw)texture_layer_bhr_add_part;
            texture_layer_transparent_part_emitter = model_draw_part;
            texture_layer_transparent_part_builder = model_transparent_build_part;
            goto activate;
        default:
            texture_layer_opaque_part_builder = model_vu1_add_layered_part;
            texture_layer_transparent_part_emitter = (Prepare)model_draw_layered_part;
            texture_layer_transparent_part_builder = model_transparent_build_layered_part;
        }
    }
activate:
    character_lights_set_ambient_w_layered();
}

/* Signature and global addresses provisional. */  int texture_layer_get_opaque_builder(void) { return *(int *)0x1f454d8; }

/* Signature and global addresses provisional. */  int texture_layer_get_transparent_emitter(void) { return *(int *)0x1f454e0; }

/* Signature and global addresses provisional. */  int texture_layer_get_transparent_builder(void) { return *(int *)0x1f454dc; }

 int texture_layer_has_layered_transparent(void) {
     return (texture_layer_transparent_part_emitter == model_draw_part) ^ 1; }
