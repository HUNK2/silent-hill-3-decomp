/* character/character_core: 0x001dc650 to 0x001ddda0. The grouping is likely. */

#include "basic.h"
#include "vector.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-store-v1.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/character/character_core.h"
#include "game/animation/skeleton_animation.h"
#include "game/character/character_objects.h"
#include "game/lighting/flashlight_mirror.h"
#include "game/lighting/flashlight_position.h"
#include "game/model/character_model_draw.h"
#include "game/player/player_access.h"
#include "game/player/player_animation.h"
#include "game/player/player_mirror.h"

typedef struct S S;
typedef struct Transform Transform;
typedef struct Slot2 Slot2;
typedef struct Owner Owner;

#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct { Vec4 row[4]; } MatrixView;
/* Address-based names and inferred types are provisional. */
struct Transform {
    char pool_index[0x4];
    unsigned int flags;
    char update_step[0x4];
    unsigned short kind;
    char reserved0e[0x12];
    int start;
    int beforeEnd[3];
    int end;
    char reserved34[0xc];
    MatrixView world_matrix;
    char reserved80[0x20];
    void (*update_callback)(Transform *);
    void (*cutscene_callback)(Transform *);
    void (*late_callback_1)(Transform *);
    void (*late_callback_2)(Transform *);
    void (*late_callback_3)(Transform *);
    void (*cutscene_late_callback)(Transform *);
    int previous;
    Transform *next;
    char reservedc0[0x110];
    int upper_joints;
    char pad1d4[140];
    int body_joints;
    char pad264[0xa8];
    void *animation_data;
};
typedef __int128 VectorView;
typedef struct { char prefix[0x14]; float scale[3]; char between[0x20]; VectorView row[3]; } Object;

typedef struct {
    unsigned char prefix[0x20];
    Quad position;
    unsigned char middle[0xa0];
    Quad previous_position;
} Destination;

typedef struct { Vector prefix[2], position; } Object_1dc840;
struct S {
    unsigned int pool_index;
    unsigned int flags;
};
/* Silent Hill 3 (SLUS_206.22) — 100% RAW BYTE-FOR-BYTE MATCH
 * Function: character_set_animation_disabled @ 0x001dc980 (48 bytes)
 * Compiler: mwcps2-3.0.3-020716 (-O4,p)
 * Matched by: Agent + Serpentine-27B v2.1 Hybrid
 * SHA256(.text): 61d5e3200f8dcfa0b67f5947486118e95f88c99a6fb244a32d69730887e73c05
 */

typedef unsigned long ulong;

typedef int bool;

typedef struct { Quad row[4]; } Matrix_1dd020;
typedef struct Node {
    int unknown;
    struct Node *next;
    char reserved[8];
    Matrix_1dd020 transform;
    Quad tail;
} Node;
typedef struct {
    char before_kind[0x0c];
    unsigned short kind;
    char before_original[0x1c2];
    Node *upper_joints;
    char before_current[0x8c];
    Node *body_joints;
    char before_model[0x8c];
    void *cluster_animation_work;
} Object_1dd020;
typedef struct Node_1dd1d0 {
    unsigned char pool_index[0x4];
    int flags;
    unsigned char update_step[0x4];
    unsigned short kind;
    unsigned char pade[0x4];
    short cutscene_track;
    unsigned char pad14[0xa8];
    struct Node_1dd1d0 *next;
    unsigned char padc0[0x1a0];
    char f260[0x90];
    int cluster_animation_work;
    unsigned char pad2f4[0x14];
    int model_data;
} Node_1dd1d0;
typedef void (*Callback)(Transform *);
 typedef void (*Callback_1dd3b0)(Transform *);
typedef struct {
    unsigned char pad0[0x4];
    short f4;
    unsigned short f6;
    unsigned short f8;
} Param;
typedef struct {
    unsigned char pad0[0x4];
    int f4;
    int f8;
    int fc;
    int f10;
    int f14;
    int f18;
    int f1c;
    int f20;
    short f24;
    short f26;
    short f28;
    short f2a;
    unsigned short f2c;
    volatile unsigned short f2e;
    char f30;
    unsigned char pad31[0xf];
    Param *f40;
    Param *f44;
} Slot;
typedef struct {
    unsigned char pad0[0xc];
    unsigned short kind;
    unsigned char pade[0x1c2];
    Slot s1;
    unsigned char pad218[0x48];
    Slot s0;
} Obj_1dd490;
/* The caller supplies a nonnegative index within the node list. Pose field names are provisional. */
typedef struct Node_1dd650 { int unknown; struct Node_1dd650 *next; char pad[0x98]; float v[3]; } Node_1dd650;
typedef struct { char prefix[0x260]; Node_1dd650 *body_joints; } Entity_1dd650;
typedef struct Node_1dd6f0 {
    int unknown;
    struct Node_1dd6f0 *next;
    char data[0xb8];
    VectorView position;
} Node_1dd6f0;
typedef struct { char prefix[0x260]; Node_1dd6f0 *body_joints; } List;
typedef struct Sub {
    char pad0[0x30];
    signed char f30;
} Sub;
typedef struct Obj_1dd7c0 {
    char pad0[0x1d0];
    Sub f1d0;
    char pad1[0x5f];
    Sub f260;
} Obj_1dd7c0;
typedef struct Sub_1dd800 {
    char pad0[0x24];
    short f24;
} Sub_1dd800;
typedef struct Obj_1dd800 {
    char pad0[0x1d0];
    Sub_1dd800 f1d0;
    char pad1[0x6a];
    Sub_1dd800 f260;
} Obj_1dd800;
typedef struct { char data[0x30]; signed char state; } Slot_1dd8f0;
typedef struct { char first[0x1d0]; Slot_1dd8f0 first_slot; char between[0x260-0x1d0-sizeof(Slot_1dd8f0)]; Slot_1dd8f0 second_slot; } Entity_1dd8f0;
typedef struct {
    int pad0,base,address,unused[2],step,position,fraction;
    char pad20[12];
    unsigned short frame,previous;
    signed char state;
    char pad31[19];
    unsigned short *entry;
} Slot_1dd950;
typedef struct {
    char prefix[0x1d0];
    Slot_1dd950 first;
    char gap[0x90-sizeof(Slot_1dd950)];
    Slot_1dd950 second;
} Entity_1dd950;
typedef struct {
    char pad0[6];
    unsigned short f6;
    unsigned short f8;
    unsigned char fA;
} Meta;
typedef struct {
    char pad0[0x18];
    int f18;
    char pad1C[0xC];
    short f28;
    char pad2A[0x1A];
    Meta *f44;
} Sub_1dda00;
typedef struct {
    char pad0[0x1D0];
    Sub_1dda00 f1D0;
    char pad218[0x48];
    Sub_1dda00 f260;
} Obj_1dda00;
typedef struct { char data[0x44]; unsigned short *entry; } Slot_1dda90;
typedef struct { char first[0x1d0]; Slot_1dda90 first_slot; char between[0x260-0x1d0-sizeof(Slot_1dda90)]; Slot_1dda90 second_slot; } Entity_1dda90;
typedef struct {
    char before_position[6];
    unsigned short position;
    char unknown[2];
    unsigned char reversed;
} Track;
typedef struct {
    char before_range[0x2c];
    unsigned short first, last;
    signed char mode;
    char before_tracks[15];
    Track *track_a, *track_b;
} Segment;
typedef struct {
    char before_a[0x1d0];
    Segment a;
    char before_b[0x260 - 0x1d0 - sizeof(Segment)];
    Segment b;
} Group;
struct Slot2 {
    unsigned char prefix[64];
    int value;
    int value_44;
    unsigned char suffix[72];
};
struct Owner {
    unsigned char prefix[464];
    Slot2 slots[2];
};

extern int debug_printf(const char *, ...);
extern void sceVu0RotMatrixY(MatrixView *, const MatrixView *, float);
extern void sceVu0RotMatrix(MatrixView *, const MatrixView *, const Vec4 *);
extern Transform *character_get_first(void);
extern void *character_find(int, int);
extern void player_apply_foot_motion(Transform *);
extern void skeleton_update_animation(int *, int);
extern void skeleton_set_joint_pose(Node_1dd6f0 *, void *, const VectorView *);
extern void skeleton_apply_cutscene_pose(void *, int, int);
extern void skeleton_rotate_selected_joints(int *);
extern void cluster_anim_update(void *, Node_1dd1d0 *);
extern int player_get_frame_size_variant(void);
extern int player_get_weapon(void);
extern int player_mirror_is_finished(Object_1dd020 *);
extern void player_weapon_attach_to_hand(void *, int);
static void character_apply_scale(Object *o);
extern void character_build_transform(Transform *object, const Vec4 *orientation, const Vec4 *position);
extern void character_update_animation(Transform *a0);
extern void character_update_mirror_pose(Object_1dd020 *object);
extern signed char character_get_slot_animation_mode(Obj_1dd7c0 *a0, int a1);
extern int character_is_slot_animation_finished(Obj_1dda00 *o, int a1);
extern unsigned short character_get_slot_animation_frame(Group *group, int select);
extern void *character_get_slot_animation_entry(Owner *owner, int mode);
extern MatrixView character_identity_matrix;
extern char character_animation_slot_error_text[];
extern unsigned char character_bone_count_10xx_shifted_base[];
extern unsigned char character_bone_count_088x_shifted_base[];
extern unsigned char character_bone_count_08xx_shifted_base[];
extern unsigned char character_bone_count_05xx_shifted_base[];
extern unsigned char camera_look_at_close_speeds[];
extern unsigned char character_bone_count_03xx_shifted_base[];
extern unsigned char character_bone_count_02xx_shifted_base[];
extern unsigned char character_bone_count_018x_shifted_base[];
extern unsigned char character_bone_count_01xx_shifted_base[];

void character_build_all_transforms(void)
{
    Transform *link=character_get_first();
    if(link) do {
        character_build_transform(link,(Vec4 *)&link->end,(Vec4 *)&link->start);
        link=link->next;
    } while(link);
}

static void character_apply_scale(Object *o)
{
    sh3_vu_scale4(&o->row[0], &o->row[0], o->scale[0]);
    sh3_vu_scale4(&o->row[1], &o->row[1], o->scale[1]);
    sh3_vu_scale4(&o->row[2], &o->row[2], o->scale[2]);
}

void character_build_transform(Transform *object, const Vec4 *orientation,
                  const Vec4 *position)
{
    Vec4 local;
    local.x = orientation->x;
    local.y = 0.0f;
    local.z = orientation->z;
    local.w = 1.0f;
    sceVu0RotMatrix(&object->world_matrix, &character_identity_matrix, &local);
    sceVu0RotMatrixY(&object->world_matrix, &object->world_matrix, orientation->y);
    object->world_matrix.row[3].x = position->x;
    object->world_matrix.row[3].y = position->y;
    object->world_matrix.row[3].z = position->z;
    object->world_matrix.row[3].w = 1.0f;
    character_apply_scale((Object *)object);
}

void character_get_position(Quad *destination, int index, int kind)
{
    const unsigned char *record = character_find((short)index, (short)kind);
    sh3_copy_quad(destination, record + 0x20);
}

void character_get_rotation(Quad *destination, int index, int kind)
{
    const unsigned char *record = character_find((short)index, (short)kind);
    sh3_copy_quad(destination, record + 0x30);
}

void character_set_position(Destination *destination, const Quad *source)
{
    sh3_copy_quad(&destination->position, source);
    sh3_copy_quad(&destination->previous_position, source);
}

void character_move_by(Object_1dc840 *object, const Vector *delta)
{
    sh3_vu_add4(&object->position, &object->position, delta);
    object->position.v[3] = 1.0f;
}

/* Signature provisional. */ void character_set_heading(float *p, float x) { p[13] = x; }

void character_set_cutscene_track(int arg0,int arg1,int arg2)
{
    char *uVar1;

    uVar1 = character_find((short)arg0,(short)arg1);
    *(unsigned short *)(uVar1 + 0x12) = (unsigned short)arg2;
}

void character_clear_cutscene_track(short a0, short a1) {
    ((short *)character_find(a0, a1))[9] = -1; }

void character_set_scale_by_id(int arg0,int arg1,float arg2,float arg3,float arg4)
{
    char *iVar1;

    iVar1 = character_find((short)arg0,(short)arg1);
    *(float *)(iVar1 + 0x14) = arg2;
    *(float *)(iVar1 + 0x18) = arg3;
    *(float *)(iVar1 + 0x1c) = arg4;
}

void character_set_flashlight_override(S *p,int enabled) { if (enabled) p->flags|=0x200; else p->flags&=~0x200; }

#define true 1
#define false 0
void character_set_animation_disabled(u32 *a0, s32 a1) {
    if (a1 != 0) {
        a0[1] |= 0x20;
    } else {
        a0[1] &= ~0x20;
    }
}
#undef true
#undef false

#define true 1
#define false 0
void character_set_object_flag_2(u32 *a0, int a1) {
    if (a1 != 0) {
        a0[1] |= 2;
    } else {
        a0[1] &= ~2;
    }
}
#undef true
#undef false

#define true 1
#define false 0
void character_set_visible(u32 *a0, s32 a1) {
    if (a1 != 0) {
        a0[1] |= 8;
    } else {
        a0[1] &= ~8;
    }
}
#undef true
#undef false

#define true 1
#define false 0
void character_set_airborne(u32 *a0, int a1) {
    if (a1) {
        a0[1] |= 0x400;
    } else {
        a0[1] &= ~0x400;
    }
}
#undef true
#undef false

#define true 1
#define false 0
void character_set_mirrored(S *a0, s32 a1) {
    if (a1) {
        a0->flags |= 0x2000;
    } else {
        a0->flags &= ~0x2000;
    }
}
#undef true
#undef false

void character_set_lit(unsigned *p,int b) { if (b) p[1]|=0x8000u; else p[1]&=~0x8000u; }

void *character_get_animation_data(Transform *object) { return object->animation_data; }

/* Signature provisional. */ unsigned short character_get_kind(unsigned short *p) { return p[6]; }

int character_get_bone_count(short id)
{
    switch (id >> 8) {
    case 1: {
        int value;
        if (id & 0x80)
            value = character_bone_count_018x_shifted_base[id];
        else
            value = character_bone_count_01xx_shifted_base[id];
        return value;
    }
    case 2:
        return character_bone_count_02xx_shifted_base[id];
    case 3:
        return character_bone_count_03xx_shifted_base[id];
    case 8: {
        int value;
        if (id & 0x80)
            value = character_bone_count_088x_shifted_base[id];
        else
            value = character_bone_count_08xx_shifted_base[id];
        return value;
    }
    case 9:
        return 1;
    case 4:
        return camera_look_at_close_speeds[id];
    case 5:
        return character_bone_count_05xx_shifted_base[id];
    case 6:
    case 7:
        return 1;
    case 16:
        return character_bone_count_10xx_shifted_base[id];
    }
    return 0;
}

int character_get_animation_frame_size(unsigned short code)
{
    unsigned short result;
    switch (code) {
    case 0x100:
        switch (player_get_frame_size_variant()) {
        case 0: result = 0x108; break;
        case 1: result = 0; break;
        case 2: result = 0; break;
        }
        break;
    case 0x101:
        result = 0; break;
    case 0x104:
        result = 0x1f6; break;
    case 0x102:
        result = 0x2de; break;
    case 0x103:
        result = 0x1e0; break;
    case 0x212:
        result = 0x11c; break;
    case 0x200:
        result = 0xbe; break;
    case 0x201:
        result = 0x68; break;
    case 0x202:
        result = 0x90; break;
    case 0x203:
        result = 0xdc; break;
    case 0x204:
        result = 0x96; break;
    case 0x205:
        result = 0x86; break;
    case 0x207:
        result = 0x74; break;
    case 0x208:
        result = 0x22; break;
    case 0x209:
        result = 0x2e; break;
    case 0x210:
        result = 0xf0; break;
    case 0x206:
    case 0x211:
        result = 0xd0; break;
    case 0x213:
        result = 0xd0; break;
    case 0x214:
        result = 0x22e; break;
    case 0x215:
        result = 0x116; break;
    case 0x20a:
        result = 0x8a; break;
    case 0x20b:
        result = 0x7a; break;
    case 0x101f:
        result = 0x11c; break;
    case 0x101e:
        result = 0x8a; break;
    case 0x1038:
        result = 0x2e; break;
    case 0x103e:
        result = 0x46; break;
    case 0x1020:
        result = 0x46; break;
    case 0x103d:
        result = 0x80; break;
    case 0x1043:
        result = 0x34; break;
    case 0x1024:
        result = 0x92; break;
    case 0x1033:
        result = 0x16; break;
    case 0x104e:
        result = 0x16; break;
    case 0x104f:
        result = 0xa8; break;
    case 0x101c:
        result = 0x22; break;
    default: result = 0; break;
    }
    return result;
}

void character_update_animation(Transform *a0) {
    void *p;

    switch (a0->kind) {
    case 0x100:
        player_detach_extra_joints();
        skeleton_select_lower_joints((void *)a0->body_joints);
        skeleton_update_animation(&a0->body_joints, 2);
        skeleton_select_upper_joints((void *)a0->upper_joints);
        skeleton_update_animation(&a0->upper_joints, 1);
        skeleton_select_rotated_joints((void *)a0->upper_joints);
        skeleton_rotate_selected_joints(&a0->upper_joints);
        skeleton_select_all_joints((void *)a0->upper_joints);
        player_attach_extra_joints();
        player_apply_foot_motion(a0);
        player_store_eye_positions();
        break;
    default:
        skeleton_update_animation(&a0->body_joints, 0);
        break;
    }

    switch (a0->kind) {
    case 0x100:
        if ((p = character_find((short)((player_get_weapon() & 0xff) + 0x800), -1)) != 0) {
            player_weapon_attach_to_hand(p, a0->kind);
        }
        break;
    }

    switch (a0->kind) {
    case 0x100:
        flashlight_update();
        break;
    }
}

void character_update_mirror_pose(Object_1dd020 *object)
{
    extern unsigned char player_get_weapon(void);
    extern void player_weapon_attach_to_hand(void *, int);
    Object_1dd020 *source;
    Node *from, *to;
    if (!player_mirror_is_stopped()) {
        source = character_find((short)(object->kind - 0x80), -1);
        object->body_joints = source->body_joints;
        object->cluster_animation_work = source->cluster_animation_work;
        switch (object->kind) {
        case 0x180:
            if ((source = character_find((short)(0x880 + player_get_weapon()), -1)) != 0)
                player_weapon_attach_to_hand((void *)source, object->kind);
            break;
        }
        switch (object->kind) {
        case 0x180:
            if (player_mirror_can_reflect_light_never())
                flashlight_reflect_in_mirror();
            break;
        }
    } else if (player_mirror_is_finished(object)) {
        from = object->body_joints;
        to = object->upper_joints;
        while (from) {
            sh3_store_matrix4(&from->transform, &to->transform);
            sh3_transfer_quad(&from->tail, &to->tail);
            from = from->next;
            to = to->next;
        }
        object->body_joints = object->upper_joints;
    }
}

void character_update_all_animations(void)
{
    unsigned uVar1;
    Transform *iVar2;

    for (iVar2 = character_get_first(); iVar2 != 0; iVar2 = iVar2->next) {
        uVar1 = iVar2->flags;
        if (((uVar1 & 8) != 0) && ((uVar1 & 0x20) == 0)) {
            if ((uVar1 & 0x2000) != 0) {
                character_update_mirror_pose((Object_1dd020 *)iVar2);
            }
            else {
                character_update_animation(iVar2);
            }
        }
    }
}

void character_update_all_cutscene_poses(void) {
    extern Node_1dd1d0 *character_get_first(void);
    Node_1dd1d0 *p = character_get_first();
    while (p != 0) {
        int flags = p->flags;
        if (flags & 8) {
            if (p->cutscene_track != -1) {
                skeleton_apply_cutscene_pose(p->f260, p->cutscene_track, model_data_get_bone_count((void *)p->model_data));
                cluster_anim_update((void *)p->cluster_animation_work, p);
                switch (p->kind) {
                case 0x100:
                    flashlight_update_cutscene();
                    break;
                }
            } else if (flags & 0x2000) {
                character_update_mirror_pose((Object_1dd020 *)p);
            }
        }
        p = p->next;
    }
}

void character_set_update_callback(Transform *object, void (*callback)(Transform *)) { object->update_callback = callback; }

void character_set_cutscene_callback(Transform *object, void (*callback)(Transform *)) { object->cutscene_callback = callback; }

void character_set_late_callback_1(Transform *object, void (*callback)(Transform *)) { object->late_callback_1 = callback; }

void character_set_late_callback_2(Transform *object, void (*callback)(Transform *)) { object->late_callback_2 = callback; }

void character_set_late_callback_3(Transform *object, void (*callback)(Transform *)) { object->late_callback_3 = callback; }

void character_set_cutscene_late_callback(Transform *object, void (*callback)(Transform *)) { object->cutscene_late_callback = callback; }

void character_run_update_callbacks(void)
{
    Transform *node;
    character_before_update_empty();
    node = character_get_first();
    if (node) do {
        Transform *next = node->next;
        if (node->update_callback) node->update_callback(node);
        node = next;
    } while (node);
    character_build_all_transforms();
}

void character_run_cutscene_callbacks(void)
{
    Transform *node;
    character_before_update_empty();
    node = character_get_first();
    if (node) do {
        Transform *next = node->next;
        if (node->cutscene_callback) node->cutscene_callback(node);
        node = next;
    } while (node);
    character_build_all_transforms();
}

 void character_run_late_callbacks(void){
    extern Transform *character_get_first(void);Transform *p=character_get_first(),*next;for(;p;p=next){next=p->next;if(p->late_callback_1)p->late_callback_1(p);if(p->late_callback_2)p->late_callback_2(p);if(p->late_callback_3)p->late_callback_3(p);}}

void character_run_cutscene_late_callbacks(void)
{
    Transform *node = character_get_first();
    while (node) {
        Transform *next = node->next;
        if (node->cutscene_late_callback) {
            node->cutscene_late_callback(node);
        }
        node = next;
    }
}

void character_start_animation(Obj_1dd490 *obj, int which, int mode, Param *param, char *t0) {
    Slot *s;
    int start = (int)t0 + 4;
    switch (which) {
    case 0:
    case 2:
        s = &obj->s0;
        break;
    case 1:
        s = &obj->s1;
        break;
    }
    s->fc = s->f4;
    s->f10 = s->f8;
    s->f4 = start;
    s->f14 = character_get_animation_frame_size(obj->kind);
    s->f30 = mode;
    switch ((signed char)mode) {
    case 0:
    case 2:
        s->f18 = 0;
        if (param->f4 < 0) {
            unsigned short value = param->f8;
            s->f2e = value;
            s->f2c = value;
        } else {
            unsigned short value = param->f6;
            s->f2e = value;
            s->f2c = value;
        }
        s->f8 = s->f4 + s->f14 * s->f2e;
        s->f20 = 0;
        s->f1c = 0;
        s->f26 = 0;
        s->f24 = 0;
        s->f40 = param;
        s->f44 = param;
        break;
    case 4:
        if (param->f4 < 0) {
            s->f2e = param->f8;
        } else {
            s->f2e = param->f6;
        }
        s->f18 = 0;
        s->f8 = s->f4 + s->f14 * s->f2e;
        s->f26 = 0;
        s->f24 = 0;
        s->f2a = 0;
        if (s->f40 == 0) {
            s->f40 = param;
        } else {
            s->f40 = s->f44;
        }
        s->f44 = param;
        break;
    case 6:
        s->f2e = s->f2c;
        s->f20 = 0;
        s->f26 = 0xc0;
        s->f2a = 0;
        if (s->f40 != 0) {
            s->f40 = s->f44;
        }
        s->f44 = param;
        break;
    }
}

void character_get_joint_position(Entity_1dd650 *entity, int index, float *pos, float *rot)
{
    int i;
    Node_1dd650 *p = entity->body_joints;
    for (i = 0; i < index; ++i) p = p->next;
    pos[0] = p->v[0];
    pos[1] = p->v[1];
    pos[2] = p->v[2];
    rot[0] = rot[1] = rot[2] = 0.0f;
}

void character_set_joint_pose(List *list, int index, char *kind, const VectorView *position)
{
    int i;
    Node_1dd6f0 *node = list->body_joints;
    for (i = 0; i < index; i++)
        node = node->next;
    skeleton_set_joint_pose(node, (void *)((int)kind), position);
    sh3_copy_quad(&node->position, position);
}

signed char character_get_animation_mode(char *arg0)
{
    return character_get_slot_animation_mode((Obj_1dd7c0 *)arg0, 0);
}

signed char character_get_slot_animation_mode(Obj_1dd7c0 *a0, int a1) {
    Sub *s;
    switch (a1) {
    case 0:
    case 2:
        s = &a0->f260;
        break;
    case 1:
        s = &a0->f1d0;
        break;
    }
    return s->f30;
}

short character_get_slot_animation_speed(Obj_1dd800 *a0, int a1) {
    Sub_1dd800 *s;
    switch (a1) {
    case 0:
    case 2:
        s = &a0->f260;
        break;
    case 1:
        s = &a0->f1d0;
        break;
    }
    return s->f24;
}

void character_set_animation_speed(char *arg0, int arg1)
{
    character_set_slot_animation_speed(arg0, 0, arg1);
}

void character_set_slot_animation_speed(char *p,int i,int x){
 short *a=(short*)(p+0x260),*b=(short*)(p+0x1d0);
 switch(i){case 0:a[18]=x;b[18]=x;break;case 2:a[18]=x;break;case 1:b[18]=x;break;}
}

/* The two subrecords and selected field are provisional. */
void character_set_slot_blend_speed(char *object, int selection, short value)
{
    short *first = (short *)(object + 0x260);
    short *second = (short *)(object + 0x1d0);
    switch (selection) {
    case 0:
        first[19] = value;
        second[19] = value;
        break;
    case 2:
        first[19] = value;
        break;
    case 1:
        second[19] = value;
        break;
    }
}

void FUN_001dd900(Entity_1dd8f0 *p,int mode)
{
    Slot_1dd8f0 *b=&p->second_slot;
    Slot_1dd8f0 *a=&p->first_slot;
    switch(mode){
    case 0:
        b->state=-1;
        a->state=-1;
        break;
    case 2:
        b->state=-1;
        break;
    case 1:
        a->state=-1;
        break;
    }
}
void character_pause_animation(Entity_1dd8f0 *p)
{
    FUN_001dd900(p,0);
}

void FUN_001dd960(Entity_1dd950 *p,int mode)
{
    Slot_1dd950 *b=&p->second;
    Slot_1dd950 *a=&p->first;
    switch(mode){
    case 0:
        if(b->state==-1) b->state=1;
        if(a->state==-1) a->state=1;
        break;
    case 2:
        if(b->state==-1) b->state=1;
        break;
    case 1:
        if(a->state==-1) a->state=1;
        break;
    }
}
void character_resume_animation(Entity_1dd950 *p)
{
    FUN_001dd960(p,0);
}

int character_is_animation_finished(char *arg0)
{
    return character_is_slot_animation_finished((Obj_1dda00 *)arg0, 0);
}

int character_is_slot_animation_finished(Obj_1dda00 *o, int a1) {
    Sub_1dda00 *s;
    Meta *m;

    switch (a1) {
        case 0:
        case 2:
            s = &o->f260;
            break;
        case 1:
            s = &o->f1D0;
            break;
    }
    m = s->f44;
    if (m->fA != 0) {
        return 0;
    }
    if (s->f28 < 0) {
        return s->f18 == 0;
    }
    return s->f18 == ((m->f8 - m->f6) << 12);
}

unsigned FUN_001ddaa0(Entity_1dda90 *p,int mode)
{
    Slot_1dda90 *slot;
    switch(mode){
    case 0:
    case 2:
        slot=&p->second_slot;
        break;
    case 1:
        slot=&p->first_slot;
        break;
    }
    return slot->entry[1];
}
unsigned character_get_animation_length(Entity_1dda90 *p)
{
    return FUN_001ddaa0(p,0);
}

unsigned short character_get_animation_frame(Group *group)
{
    return character_get_slot_animation_frame(group, 0);
}

unsigned short character_get_slot_animation_frame(Group *group, int select)
{
    Segment *segment;
    unsigned short result, first, last;

    switch ((unsigned)select) {
    case 0:
    case 2:
        segment = &group->b;
        break;
    case 1:
        segment = &group->a;
        break;
    }
    switch (segment->mode) {
    case 6:
        last = segment->last;
        first = segment->first;
        if (last - first == 1)
            return first - (short)segment->track_a->position;
        if (segment->track_b->reversed)
            result = first - segment->track_a->position;
        else
            result = last - segment->track_a->position;
        return result;
    case 4:
    case 3:
        return 0;
    default:
        last = segment->last;
        first = segment->first;
        if (last - first == 1)
            return first - (short)segment->track_b->position;
        if (segment->track_b->reversed)
            return first - segment->track_b->position;
        return last - segment->track_b->position;
    }
}

/* Mode is restricted to the slot selectors 0, 1, and 2. */
void FUN_001ddc30(Entity_1dd950 *p,int mode,unsigned short frame)
{
    Slot_1dd950 *slot;
    switch(mode){
    case 0: case 2:
        slot=&p->second;
        break;
    case 1:
        slot=&p->first;
        break;
    }
    slot->frame=frame;
    slot->previous=frame;
    slot->position=(unsigned)frame<<12;
    slot->fraction=0;
    slot->address=slot->base+slot->step*slot->frame;
}
void character_set_animation_frame(Entity_1dd950 *p,unsigned short frame)
{
    FUN_001ddc30(p,0,frame);
}

/* Mode is restricted to the slot selectors 0, 1, and 2. */
void FUN_001ddcb0(Entity_1dd950 *p,int mode,int pos)
{
    Slot_1dd950 *slot;
    int fraction;
    int f;
    switch(mode){
    case 0: case 2:
        slot=&p->second;
        break;
    case 1:
        slot=&p->first;
        break;
    }
    slot->position=pos;
    f=pos>>12;
    slot->previous=f;
    slot->frame=f;
    fraction=pos&0xfff;
    if(pos<0 && fraction!=0) fraction-=4096;
    slot->fraction=fraction;
    slot->address=slot->base+slot->step*(slot->entry[3]+slot->frame);
}
void character_set_animation_position(Entity_1dd950 *p,int pos)
{
    FUN_001ddcb0(p,0,pos);
}

void *character_get_animation_entry(char *arg0)
{
    return (void *)(character_get_slot_animation_entry((Owner *)arg0, 0));
}

void *character_get_slot_animation_entry(Owner *owner, int mode)
{
    Slot2 *slot;
    switch (mode) {
    case 0:
    case 2:
        slot = &owner->slots[1];
        break;
    case 1:
        slot = &owner->slots[0];
        break;
    default:
        debug_printf(character_animation_slot_error_text);
        return 0;
    }
    return (void *)(slot->value_44);
}

void *character_get_slot_previous_animation(Owner *owner, int mode)
{
    Slot2 *slot;
    switch (mode) {
    case 0:
    case 2:
        slot = &owner->slots[1];
        break;
    case 1:
        slot = &owner->slots[0];
        break;
    default:
        debug_printf(character_animation_slot_error_text);
        return 0;
    }
    return (void *)(slot->value);
}
