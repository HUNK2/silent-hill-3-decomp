/* graphics/character_visibility: 0x0023caa0 to 0x0023d500. The grouping is well supported. */

#include "vector.h"
#include "ps2-helpers/ee-magnitude-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-spatial-v1.h"
#include "ps2-helpers/ee-unary-v1.h"
#include "ps2-helpers/vu-transform-v1.h"
#include "game/graphics/character_visibility.h"
#include "game/character/character_packet_buffers.h"
#include "game/character/current_character.h"
#include "game/cutscene/cutscene_screen_effects.h"
#include "game/graphics/room_draw_programs.h"
#include "game/main/global_flags.h"
#include "game/stage/scene_environment.h"

typedef struct Obj Obj;
typedef struct Item Item;

/* Three fixed vectors transformed using a local copy of a 4 x 4 matrix. */

struct Obj {
    int data[3];
    unsigned short kind;
    unsigned short id;
    char reserved10[0x10];
    Vector position;
};
/* Inferred projection and radius check. The final distance calculation
 * uses PS2 accumulator operations in the original. */

typedef struct { short id,other; } E;
 typedef struct { int count; E entries[]; } S;
typedef struct Node {
    unsigned char pad0[0xC];
    unsigned short kind;
    unsigned short id;
    unsigned char pad10[0xAC];
    struct Node *next;
} Node;
typedef struct {
    unsigned short a;
    unsigned short b;
} Pair;
typedef struct {
    int count;
    Pair pairs[1];
} Table;
/* Table entries are pairs of unsigned 16-bit values. */
typedef struct {
    unsigned short first, second;
} Record;
typedef struct {
    int count;
    Record entries[];
} Table_23d430;

struct Item {
    int pool_index;
    unsigned int flags;
    int update_step;
    unsigned short kind;
    char reservedE[18];
    Vector position;
    char reserved30[140];
    Item *next;
};

typedef struct { Item *item; float depth; } Entry;
typedef struct { short id[3]; } SpecialTypes;

extern void qsort(void *, int, int, int (*)(const void *, const void *));
extern void sceVu0ApplyMatrix(void *, const void *, const void *);
extern float sceVu0InnerProduct(float *,float *);
extern void sceVu0InversMatrix(Matrix *, const Matrix *);
extern void sceVu0AddVector(void *, void *, void *);
extern void sceVu0SubVector(float *,float *,float *);
extern void sceVu0ScaleVector(float *,float *,float);
extern Item *character_get_first(void);
extern void camera_get_position(void *);
extern Obj *current_character_get(void);
extern Vector character_visibility_view_right_axis;
extern Vector character_visibility_view_up_axis;
extern Vector character_visibility_view_forward_axis;
extern Vector character_visibility_selected_center_offset;
extern Vector character_visibility_test_center_offset;
extern Vector character_visibility_screen_center;
extern const SpecialTypes character_draw_fixed_order_kinds;
extern Matrix character_visibility_inverse_view_matrix;
extern Vector character_visibility_camera_right_axis;
extern float character_visibility_current_radius;
extern float character_visibility_rejected_screen_radius;
extern int character_visibility_screen_min_x;
extern int character_visibility_screen_min_y;
extern int character_visibility_screen_max_x;
extern int character_visibility_screen_max_y;
extern float character_visibility_screen_half_diagonal;
extern float character_visibility_screen_half_height;
extern Vector character_visibility_current_center;
extern Table character_visibility_hidden_list_alt;
extern float sqrtf(float);
extern Obj *character_visibility_current_character;

float character_get_visible_radius(int id)
{
    float scale;
    if(id < 0x185){
        scale=1.25f;
        switch(id){
        case 0x100:
            switch(cutscene_effect_get_scene()){
            case 0x2f: return -2.0f;
            case 0x4e: if(cutscene_effect_get_frame()<=600.0f) return -2.0f;
            }
            break;
        case 0x101: case 0x181:
            scale=1.55f;
            break;
        }
        return 500.0f*scale;
    }
    if(id < 0x217){
        switch(id){
        case 0x202: case 0x205: case 0x215: return 750.0f;
        case 0x204: case 0x203: return 900.0f;
        case 0x207: case 0x210: case 0x211: case 0x213: case 0x212: case 0x214: return -2.0f;
        default: return 550.0f;
        }
    }
    if(id < 0x981) return 550.0f;
    switch(id){
    case 0x101e: case 0x1008: case 0x1020: case 0x1009: case 0x1034: case 0x1024:
    case 0x100a: case 0x1016: case 0x103a: case 0x104e: case 0x103d: case 0x101c:
    case 0x104f: return -2.0f;
    case 0x1048: case 0x1049: case 0x104a: case 0x104b: case 0x104c: return 2000.0f;
    case 0x101f:
        switch(room_draw_get_room()){
        case 0xc5: case 0xf4: case 0xfb: return -2.0f;
        default: return 900.0f;
        }
    default: return 550.0f;
    }
}

void character_visibility_update_screen_size(void)
{
    float xx, yy;

    xx = scene_get_screen_scale_x();
    xx *= xx;
    yy = scene_get_screen_scale_y();
    yy *= yy;
    if (!global_flag_is_set(16)) {
        character_visibility_screen_half_diagonal = 0.5f * sh3_magnitude_sqrt(262144.0f * xx + 200704.0f * yy);
        character_visibility_screen_half_height = 224.0f;
    } else {
        character_visibility_screen_half_diagonal = 0.5f * sh3_magnitude_sqrt(262144.0f * xx + 262144.0f * yy);
        character_visibility_screen_half_height = 256.0f;
    }
}

void character_visibility_init(void)
{
    extern int character_visibility_hidden_list;
    int lVar1;

    character_visibility_screen_min_x = 0x44e00000;
    character_visibility_screen_max_x = 0x45100000;
    lVar1 = global_flag_is_set(0x10);
    if (lVar1 == 0) {
        character_visibility_screen_min_y = 0x44e40000;
        character_visibility_screen_max_y = 0x450e0000;
    }
    else {
        character_visibility_screen_min_y = 0x44e00000;
        character_visibility_screen_max_y = 0x45100000;
    }
    character_visibility_update_screen_size();
    character_visibility_hidden_list = 0;
}

void character_visibility_update_view(void)
{
    extern Matrix character_visibility_world_screen_matrix;
    extern Vector character_visibility_camera_up_axis;
    extern Vector character_visibility_camera_forward_axis;
    extern unsigned char character_visibility_camera_position[];
    Matrix current;
    Vector a = character_visibility_view_right_axis;
    Vector b = character_visibility_view_up_axis;
    Vector c = character_visibility_view_forward_axis;
    character_visibility_update_screen_size();
    scene_get_world_screen_matrix(&character_visibility_world_screen_matrix);
    scene_get_view_matrix(&current);
    sceVu0InversMatrix(&character_visibility_inverse_view_matrix, &current);
    sceVu0ApplyMatrix(&character_visibility_camera_right_axis, &character_visibility_inverse_view_matrix, &a);
    sceVu0ApplyMatrix(&character_visibility_camera_up_axis, &character_visibility_inverse_view_matrix, &b);
    sceVu0ApplyMatrix(&character_visibility_camera_forward_axis, &character_visibility_inverse_view_matrix, &c);
    camera_get_position(character_visibility_camera_position);
}

void character_visibility_select_current(void) {
    Vector v = character_visibility_selected_center_offset;
    Obj *o = current_character_get();
    character_visibility_current_character = o;
    sceVu0AddVector(&character_visibility_current_center, &v, &o->position);
    character_visibility_current_radius = character_get_visible_radius(o->kind);
}

/* Signature and global addresses provisional. */  float character_visibility_get_radius(void) { return *(float *)0x1f2f8f0; }

int character_is_on_screen(void *unused1, void *unused2, void *unused3, int unused4)
{
    extern float character_visibility_camera_position[];
    extern float character_visibility_camera_forward_axis[];
    extern float character_visibility_camera_up_axis[];
    extern float character_visibility_world_screen_matrix[];
    extern int character_visibility_hidden_list;
    Vector offset=character_visibility_test_center_offset,center=character_visibility_screen_center;
    float a[4],b[4],pos[4],top[4],v[4],radius,distance;
    const float *frameCenter, *projected;
    Obj *actor=current_character_get();
    character_visibility_current_character=actor;
    character_visibility_current_radius=character_get_visible_radius(actor->kind);
    if(character_visibility_current_radius<0)return 1;
    if(character_visibility_hidden_list && character_visibility_is_hidden(actor->kind,actor->id))return 0;
    current_character_get_position(pos);
    sceVu0AddVector(pos,pos,offset.v);
    sceVu0SubVector(v,pos,character_visibility_camera_position);
    if(sceVu0InnerProduct(v,character_visibility_camera_forward_axis)<0)return sqrtf(sceVu0InnerProduct(v,v))<character_visibility_current_radius;
    if(sqrtf(sceVu0InnerProduct(v,v))>=scene_get_far_distance())return 0;
    sceVu0ScaleVector(v,character_visibility_camera_up_axis,character_visibility_current_radius);
    sceVu0AddVector(top,v,pos);
    pos[3]=1;
    sceVu0ApplyMatrix(a,character_visibility_world_screen_matrix,pos);
    sceVu0ScaleVector(a,a,1.0f/a[3]);
    top[3]=1;
    sceVu0ApplyMatrix(b,character_visibility_world_screen_matrix,top);
    sceVu0ScaleVector(b,b,1.0f/b[3]);
    a[2]=0;
    b[2]=0;
    a[3]=0;
    b[3]=0;
    radius=sh3_unary_abs(a[1]-b[1]);
    distance=sh3_spatial_distance(projected=a,frameCenter=center.v);
    if(distance<=character_visibility_screen_half_diagonal+radius)return 1;
    character_visibility_rejected_screen_radius=radius;
    return 0;
}

/* Ghidra draft. Types, field offsets and prototypes are provisional. */

int character_draw_compare_depth(const void *arg0,const void *arg1)
{
    return *(const float *)((const char *)arg0 + 4) >= *(const float *)((const char *)arg1 + 4);
}

void character_visibility_hide_kind(int id,int skip) {
    extern volatile S character_visibility_hidden_list; if (!skip) { int n=character_visibility_hidden_list.count; volatile E *e=&character_visibility_hidden_list.entries[n]; e->id=id; e->other=0; character_visibility_hidden_list.count++; } }

/* The table's extent and the node keys are inferred from access widths. */
void character_visibility_hide_type(int key, int skip)
{
    if (!skip) {
        Node *node = (Node *)character_get_first();
        if (node) {
            do {
                if (node->kind == key) {
                    Pair *pair = &character_visibility_hidden_list_alt.pairs[character_visibility_hidden_list_alt.count];
                    pair->a = key;
                    pair->b = node->id;
                    character_visibility_hidden_list_alt.count++;
                }
                node = node->next;
            } while (node);
        }
    }
}

/* Signature and global addresses provisional. */  void character_visibility_clear_hidden(void) { *(int *)0x1f2f930 = 0; }

int character_visibility_is_hidden(int first, int second)
{
    extern Table_23d430 character_visibility_hidden_list;
    int count = character_visibility_hidden_list.count;
    if (count) {
        const char *base;
        int index = 0;
        const Record *entry;
        int offset = 0;
        base = (const char *)&character_visibility_hidden_list;
        goto check;
next: {
            const Table_23d430 *slot = (const Table_23d430 *)(base + offset);
            entry = slot->entries;
            if (entry->first == first && entry->second == second)
                return 1;
            offset += sizeof(Record);
            ++index;
        }
check:
        if (index < count)
            goto next;
    }
    return 0;
}

Item *character_find_first_by_type(int a0) {
    Item *p = character_get_first();
    while (p != 0) {
        if (p->kind == a0) {
            return p;
        }
        p = p->next;
    }
    return 0;
}

int character_build_draw_list(Entry *entries)
{
    int count = 0;
    int unusual = 0;
    Item *item;
    Item *head = (item = character_get_first());
    Matrix view;
    Vector position;
    int i;

    scene_get_view_matrix(&view);
    while (item) {
        if (!(item->flags & 8) || (item->kind == 0x900 && global_flag_is_set(5))) {
            item = item->next;
            continue;
        }
        if (item->kind < 0x185 && item->kind != 0x100 && item->kind != 0x180)
            unusual = item->kind;
        entries[count].item = item;
        sh3_copy_quad(&position, &item->position);
        position.v[3] = 1.0f;
        sh3_transform_vector(&position, &view, &position);
        entries[count].depth = position.v[2];
        ++count;
        item = item->next;
    }
    if (global_flag_is_set(5)) {
        switch (cutscene_effect_get_scene()) {
        case 0x4d:
        case 0x11:
        case 0x41:
            break;
        case 0x12: {
            SpecialTypes types = character_draw_fixed_order_kinds;
            Item *chosen[3];

            for (i = 0; i < 3; ++i) {
                for (item = head; item; item = item->next) {
                    if (item->kind == types.id[i]) {
                        chosen[i] = item;
                        break;
                    }
                }
            }
            entries[0].item = chosen[1];
            entries[1].item = chosen[0];
            entries[2].item = chosen[2];
            break;
        }
        default:
            qsort(entries, count, sizeof(Entry), character_draw_compare_depth);
            break;
        }
    } else if (unusual && unusual != 0x100 && unusual != 0x180) {
        character_packet_request_mode(2);
    }
    return count;
}
