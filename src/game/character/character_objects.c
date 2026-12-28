/* character/character_objects: 0x0012ee60 to 0x001301b0. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "game/character/character_objects.h"
#include "game/animation/cluster_animation.h"
#include "game/animation/skeleton_pool.h"
#include "game/character/attached_and_mirror_actors.h"
#include "game/combat/player_weapon.h"
#include "game/enemy/enemy_manager.h"
#include "game/item/bait_object.h"
#include "game/memory/asc_heap.h"
#include "game/model/character_model_draw.h"
#include "game/model/character_texture_layer.h"
#include "game/model/model_instance.h"
#include "game/player/player_basic_control.h"
#include "game/player/player_main.h"
#include "game/player/player_mirror.h"

typedef struct Node Node;
typedef struct Object Object;

typedef struct Input Input;
typedef struct Record2 Record2;

struct Node {
    char reserved00[0xc];
    unsigned short kind;
    char reserved[170];
    Node *previous;
    Node *next;
};

/* Provisional object header and dispatch callback types. */
struct Object {
    unsigned int fields[3];
    unsigned short kind;
    unsigned short id;
    unsigned short pose_variant;
    unsigned char reserved1[14];
    Vector position;
    Vector rotation;
    unsigned char reserved2[80];
    Vector body_center;
    char reserveda0[0x1c];
    Object *next;
    int left;
    int type_variant;
    char reservedc8[0x4];
    int state;
    Vector previous_position;
    unsigned char reserved4[188];
    float params[5];
    unsigned char reserved5[16];
    unsigned int status_flags;
};
/* The allocator removes the first object from a singly linked free list. */
struct Input {
    char reserved00[0x4];
    unsigned short id;
    unsigned short id_6;
    char pad08[8];
    Vector position;
    Vector orientation;
    int left;
    int right;
};
typedef struct {
    char pad00[0xc];
    short kind;
    unsigned short id;
    char pad10[0x10];
    Vector position, rotation;
    char pad40[0x90];
    Vector previous_position, previous_rotation, frame_step;
    char pad100[0xc0];
    unsigned status_flags;
} Object_12f310;
typedef struct Node_1300f0 { int field; struct Node_1300f0 *next; char reserved[8]; float matrix[4][4]; } Node_1300f0;
/* Copy the selected record's two vectors and scalar if it exists. */

struct Record2 {
    char pad0[12];
    unsigned short kind;
    unsigned short id;
    char reserved10[0x10];
    Vector position;
    char rotation[0x10];
    float world_matrix[4][4];
    Node_1300f0 *first_joint;
    char reserved84[0x38];
    Record2 *next;
    char reservedc0[0x60];
    Vector ground_normal;
    float ground_height;
};
typedef struct {
    unsigned char pad0[0x18];
    int header;
    int animation;
    int f20;
} Info;
typedef struct Obj {
    unsigned char pad0[0xc];
    unsigned short kind;
    unsigned char pade[0x12];
    unsigned char position[0x10];
    unsigned char f30[0x50];
    int first_joint;
    unsigned char pad84[0x1c];
    void (*update_callback)(struct Obj *);
    unsigned char pada4[0x11c];
    int status_flags;
    unsigned char pad1c4[0x9c];
    int body_joints;
    int body_keys;
    unsigned char pad268[0x8c];
    int f2f4;
    int f2f8;
    Info *model_record;
    int model_instance;
    unsigned char pad304[0x4];
    int model_data;
    int animation_data;
    int cluster_animation_data;
} Obj;
typedef struct {
    int id;
    unsigned short kind;
    unsigned short animation;
    unsigned char reserved0[8];
    Vector position;
    Vector rotation;
    Vector direction;
    unsigned short variant;
    unsigned short reserved1;
    int motion;
    int phase;
    int state;
    float timer;
    float params[5];
    unsigned char reserved2[8];
} Record;
typedef struct {
    Record records[32];
    float location[3];
    float counters[2];
    float primary[6];
    float reserved;
    float secondary[2];
    unsigned char flags[3];
    signed char count;
} Snapshot;
typedef struct {
    unsigned char reserved0[4];
    unsigned short kind;
    unsigned short animation;
    unsigned char reserved1[0x28];
    int motion;
    int phase;
} Spawn;
typedef struct Obj_12fa10 {
    int pool_index;
    char pad4[0x8];
    short kind;
    short id;
    short pose_variant;
    short cutscene_track;
    char pad14[0x6C];
    int first_joint;
    char pad84[0x1C];
    int update_callback;
    int cutscene_callback;
    int late_callback_1;
    int late_callback_2;
    int late_callback_3;
    int cutscene_late_callback;
    struct Obj_12fa10 *previous;
    struct Obj_12fa10 *next;
    char padC0[0x8];
    int fC8;
    char padCC[0x194];
    int body_joints;
    char pad264[0x8C];
    int cluster_animation_work;
    char pad2F4[0xC];
    int model_instance;
    int pad304;
    int model_data;
    int animation_data;
    int cluster_animation_data;
} Obj_12fa10;
typedef struct Node_12fb00 {
    int index;
    unsigned char reserved0[0xb8];
    struct Node_12fb00 *next;
    unsigned char reserved1[0x260];
} Node_12fb00;

typedef struct Src12fc80 {
    int f00;
    int f04;
    int f08;
    unsigned short f0c;
    unsigned short f0e;
    char pad10[0x10];
    Vector f20;
    Vector f30;
    char pad40[0x2e0];
} Src12fc80;
typedef struct Dst12fc80 {
    Src12fc80 *f00;
    unsigned short f04;
    unsigned short f06;
    char pad08[0x8];
    Vector f10;
    Vector f20;
    int f30;
    char pad34[0xc];
} Dst12fc80;
typedef struct Actor_12fe30 {
    unsigned char pool_index[4];
    int flags;
    unsigned char update_step[4];
    unsigned short kind;
    unsigned short id;
    unsigned short pose_variant;
    unsigned char reserved2[14];
    Vector position;
    Vector rotation;
    unsigned char reserved3[0x50];
    Vector body_center;
    unsigned char reserved4[0x1c];
    struct Actor_12fe30 *next;
    int motion;
    int type_variant;
    int reserved5;
    int state;
    unsigned char reserved6[0xcc];
    float params[5];
    unsigned char reserved7[0x10];
    unsigned status_flags;
    unsigned char reserved8[0xe0];
    unsigned short *body_current_clip;
} Actor_12fe30;

extern void debug_printf(const char *, ...);
extern void memset(void *, int, unsigned);
extern void sceVu0MulMatrix(float *, float *, float *);
static char *character_take_free(void);
static void character_put_free(char *p);
extern void character_list_insert_sorted(Node *node);
extern void character_list_push_front(Node *node);
static void character_list_unlink(Node *p);
extern void character_install_handler(Object *obj);
extern Node *character_get_first(void);
extern int character_restore_all(const Snapshot *snapshot);
extern Object *character_allocate(const Input *input);
extern void character_free(Obj_12fa10 *o);
extern void character_create_model_instance(Obj *obj, int arg1, int unused3);
extern Record2 *character_find(short a0, short a1);
extern void skeleton_set_joint_list(void *, int);
extern void skeleton_pool_free(void *);
extern void *skeleton_pool_alloc(int, void *);
extern void skeleton_set_rest_pose(void *, void *);
extern void event_actor_install_callbacks(Object *);
extern void player_attach_object(void);
extern int memory_clear(int, int);
extern Info *character_model_find(unsigned short);
extern int model_instance_get_size(void *);
extern void character_build_transform(Obj *, void *, void *);
extern void character_set_visible(Object_12f310 *, int);
extern int character_get_bone_count(int);
extern void character_update_animation(Obj *);
extern void enemy_create(Object *);
extern void enemy_delete(Record2 *);
extern void claudia_install_callbacks(Object *);
extern void douglas_install_callbacks(Object *);
extern void vincent_install_callbacks(Object *);
extern void spi_init(Object *);
extern const char character_new_id_text[];
extern Node_12fb00 character_pool[32];
extern Src12fc80 character_pool_alt[32];
extern Record2 *character_pool_used_list_alt;
extern Obj_12fa10 *character_pool_player_alt;
extern int character_pool_used_count;
extern float player_seconds_since_attack_hit;
extern float player_kill_streak_weapon_bonus;
extern float player_kill_streak_count;
extern unsigned short D_01d87ed8;
extern unsigned short player_kill_streak_enemy_kind;
extern float player_idle_seconds;
extern float player_running_seconds;
extern float player_saved_health;
extern float player_saved_max_health;
extern float player_tiredness;
extern float player_max_tiredness;
extern float player_weapon_beam_extension_limit;
extern float player_no_tiredness_seconds;
extern unsigned char player_weapon_type;
extern unsigned char player_supply_slot;
extern unsigned char player_worn_item_flags;
extern Node_12fb00 *character_pool_free_list;
extern Node *character_pool_used_list;
extern Object *character_pool_player;
extern int character_pool_used_count;

 static char *character_take_free(void) {
     char *p=((char *)character_pool_free_list); if (p) character_pool_free_list=(Node_12fb00 *)(*(char **)(p+0xbc)); return p; }

static void character_put_free(char *p) {
     *(char **)(p+0xbc)=((char *)character_pool_free_list); character_pool_free_list=(Node_12fb00 *)(p); }

void character_list_insert_sorted(Node *node)
{
    Node *current = character_pool_used_list;
    Node *previous;
    if (!current) {
        character_pool_used_list = node;
        node->next = 0;
        node->previous = 0;
        return;
    }

    previous = 0;
    if (((int)character_pool_player)) {
        previous = current;
        current = current->next;
    }
    while (current) {
        if (node->kind <= current->kind) {
            if (previous)
                previous->next = node;
            else
                character_pool_used_list = node;
            current->previous = node;
            node->previous = previous;
            node->next = current;
            return;
        }
        previous = current;
        current = current->next;
    }
    previous->next = node;
    node->previous = previous;
    node->next = 0;
}

void character_list_push_front(Node *node)
{
    if (character_pool_used_list != 0) {
        character_pool_used_list->previous = node;
    }
    node->next = character_pool_used_list;
    node->previous = 0;
    character_pool_used_list = node;
}

 static void character_list_unlink(Node *p) {
     Node *a=p->previous,*b=p->next; if(a) { a->next=b; p->previous=0; } else character_pool_used_list=b; if(b) { b->previous=a; p->next=0; } }

void character_set_player(void *object)
{
    if (object == 0) {
        character_pool_player = (Object *)(object);
        character_pool_used_list = (Node *)(object);
    } else {
        character_pool_player = (Object *)(object);
        character_list_unlink((Node *)object);
        character_list_push_front((Node *)object);
        player_attach_object();
        player_basic_install_handlers(object);
    }
}

void character_init_defaults(int arg0)
{
    int iVar1;

    character_list_insert_sorted((Node *)arg0);
    iVar1 = (int)arg0;
    *(int *)(iVar1 + 4) = 0;
    *(short *)(iVar1 + 0x12) = -1;
    *(int *)(iVar1 + 8) = 0;
    *(int *)(iVar1 + 0x14) = 0x3f800000;
    *(int *)(iVar1 + 0x18) = 0x3f800000;
    *(int *)(iVar1 + 0x1c) = 0x3f800000;
    memory_clear((int)(iVar1 + 0x150),0x80);
    *(int *)(iVar1 + 0x1a8) = 0x3f800000;
    *(int *)(iVar1 + 0x1ac) = 0x3f800000;
}

void character_install_handler(Object *obj)
{
    switch (obj->kind) {
    case 0x100:
        character_set_player((void *)obj);
        break;
    case 0x101:
    case 0x104:
    case 0x105:
        douglas_install_callbacks(obj);
        break;
    case 0x102:
        claudia_install_callbacks(obj);
        break;
    case 0x103:
        vincent_install_callbacks(obj);
        break;
    case 0x180:
        player_mirror_install_handlers(obj);
        break;
    case 0x212:
        spi_init(obj);
        break;
    case 0x200:
    case 0x202:
    case 0x201:
    case 0x203:
    case 0x204:
    case 0x205:
    case 0x206:
    case 0x207:
    case 0x208:
    case 0x209:
    case 0x20a:
    case 0x20b:
    case 0x20c:
    case 0x211:
    case 0x210:
    case 0x213:
    case 0x214:
    case 0x215:
        enemy_create(obj);
        break;
    default:
        switch (obj->kind >> 8) {
        case 4:
            if (obj->kind & 128) mirror_actor_install_callbacks(obj);
            else character_install_rest_pose_callbacks(obj);
            break;
        case 8:
            if (obj->kind & 128) player_weapon_mirror_install(obj);
            else player_weapon_model_install(obj);
            break;
        case 9:
            bait_object_install_handlers(obj);
            break;
        case 3: case 5:
            event_actor_install_callbacks(obj);
            break;
        case 7:
            break;
        case 16: default:
            event_actor_install_callbacks(obj);
            break;
        }
        break;
    }
}

int character_reset_next_id(void) {
    extern short character_next_id; character_next_id=4096; return 0; }

int character_create(const Input *input)
{
    extern unsigned short character_next_id;
    Object_12f310 *object = (Object_12f310 *)character_allocate(input);

    if (object != 0) {
        skeleton_pool_reserve((void *)(character_get_bone_count(object->kind)));
        sh3_copy_quad(&object->position, &input->position);
        sh3_copy_quad(&object->frame_step, &input->position);
        sh3_copy_quad(&object->previous_position, &input->position);
        sh3_copy_quad(&object->rotation, &input->orientation);
        sh3_copy_quad(&object->previous_rotation, &input->orientation);
        object->status_flags |= 0x2000;

        if (input->id_6 != 0xffff) {
            object->id = input->id_6;
        } else {
            object->id = character_next_id;
            debug_printf(character_new_id_text, character_next_id);
            ++character_next_id;
            if (character_next_id == 0x7fff)
                character_next_id = 0x1000;
        }

        character_set_visible(object, 1);
        texture_layer_add_for_character((unsigned short)object->kind, object->id);
        return object->id;
    }
    return -1;
}

int character_delete(int a0, int a1) {
    Record2 *n;
    int found;

    found = 0;
    for (n = character_pool_used_list_alt; n != 0; n = n->next) {
        if (n->kind == (unsigned short)a0 && n->id == (unsigned short)a1) {
            found = 1;
            break;
        }
    }
    if (!found) {
        return 0;
    }
    if ((n->kind >> 8) == 2) {
        enemy_delete(n);
    }
    character_free((Obj_12fa10 *)n);
    texture_layer_remove_for_character((unsigned short)a0, (unsigned short)a1);
    return 1;
}

void character_delete_all_enemies(void) {
    Record2 *n;
    int state;

    state = 1;
    do {
        for (n = character_pool_used_list_alt; n != 0; n = n->next) {
            if ((n->kind >> 8) == 2) {
                character_delete(n->kind, n->id);
                state = 2;
                break;
            }
        }
        if (state == 1) {
            state = 0;
        } else {
            state = 1;
        }
    } while (state != 0);
    enemy_reset_shared_state();
}

/* Global address and signature provisional. */ Node *character_get_first(void) { return *(Node **)0x3dad54; }

/* Signature and global addresses provisional. */ Object *character_get_player(void) { return *(Object **)0x3dad58; }

int character_attach_model(Obj *obj) {
    Info *info;
    if (obj == 0) {
        return 0;
    }
    info = character_model_find(obj->kind);
    if (info == 0) {
        obj->model_record = 0;
        return 0;
    }
    if (obj->model_data == 0) {
        skeleton_pool_unreserve(character_get_bone_count((short)obj->kind));
        character_create_model_instance(obj, info->header, info->animation);
        obj->model_data = info->header;
        obj->animation_data = info->animation;
        obj->cluster_animation_data = info->f20;
        obj->cluster_animation_data = 0;
        obj->body_keys = obj->animation_data + 4;
        obj->model_record = info;
        obj->update_callback(obj);
        if (obj->animation_data != 0) {
            if (obj->status_flags & 0x2000) {
                character_build_transform(obj, obj->f30, obj->position);
                character_update_animation(obj);
            }
        }
    } else {
        obj->model_data = info->header;
        obj->animation_data = info->animation;
        obj->cluster_animation_data = 0;
        obj->body_keys = obj->animation_data + 4;
        obj->f2f4 = obj->model_data;
        obj->f2f8 = obj->model_data;
        obj->model_record = info;
    }
    return 1;
}

int character_restore_all(const Snapshot *snapshot)
{
    int index = 0;
    Object *actor;
    int offset = 0;

    while (index < snapshot->count) {
        const Record *record = (const Record *)((const unsigned char *)snapshot + offset);
        Spawn spawn;
        const unsigned short *animation;

        spawn.kind = record->kind;
        spawn.animation = record->animation;
        animation = &record->animation;
        if (spawn.kind == 0x100) {
            actor = character_pool_player;
        } else {
            spawn.motion = record->motion;
            spawn.phase = record->phase;
            actor = character_allocate((const Input *)&spawn);
            skeleton_pool_reserve((void *)((void *)character_get_bone_count((short)actor->kind)));
        }
        actor->id = *animation;
        *(int *)((unsigned char *)actor + 4) = record->id;
        actor->pose_variant = record->variant;
        sh3_copy_quad(&actor->position, &record->position);
        sh3_copy_quad(&actor->previous_position, &record->position);
        sh3_copy_quad(&actor->rotation, &record->rotation);
        sh3_copy_quad(&actor->body_center, &record->direction);
        actor->state = record->state;
        actor->status_flags = (unsigned)record->timer;
        actor->params[0] = record->params[0];
        actor->params[1] = record->params[1];
        actor->params[2] = record->params[2];
        actor->params[3] = record->params[3];
        actor->params[4] = record->params[4];
        texture_layer_add_for_character(actor->kind, actor->id);
        offset += sizeof(Record);
        ++index;
    }
    enemy_restore_all();
    player_seconds_since_attack_hit = snapshot->location[0];
    player_kill_streak_weapon_bonus = snapshot->location[1];
    player_kill_streak_count = snapshot->location[2];
    D_01d87ed8 = (unsigned)snapshot->counters[0];
    player_kill_streak_enemy_kind = (unsigned)snapshot->counters[1];
    player_idle_seconds = snapshot->primary[0];
    player_running_seconds = snapshot->primary[1];
    player_saved_health = snapshot->primary[2];
    player_saved_max_health = snapshot->primary[3];
    player_tiredness = snapshot->primary[4];
    player_max_tiredness = snapshot->primary[5];
    player_weapon_beam_extension_limit = snapshot->secondary[0];
    player_no_tiredness_seconds = snapshot->secondary[1];
    player_weapon_type = snapshot->flags[0];
    player_supply_slot = snapshot->flags[1];
    player_worn_item_flags = snapshot->flags[2];
    return 0;
}

Object *character_allocate(const Input *input)
{
    /* The caller reserves an object in the free list. */
    Object *object = (Object *)character_take_free();
    object->kind = input->id;
    character_init_defaults((int)object);
    object->left = input->left;
    object->type_variant = input->right;
    character_install_handler(object);
    ++character_pool_used_count;
    return object;
}

void character_free(Obj_12fa10 *o) {
    if (o == 0) {
        return;
    }
    if (o == character_pool_player_alt) {
        character_set_player((void *)0);
    }
    if (o->model_data == 0) {
        skeleton_pool_unreserve(character_get_bone_count(o->kind));
    } else {
        skeleton_pool_free((void *)o->first_joint);
    }
    o->body_joints = 0;
    o->model_data = 0;
    asc_heap_free((void *)o->model_instance);
    o->model_instance = 0;
    cluster_anim_free_work((void *)o->cluster_animation_work, o->pool_index);
    o->cluster_animation_work = 0;
    o->cluster_animation_data = 0;
    character_list_unlink((Node *)o);
    o->id = o->kind = 0;
    o->cutscene_track = -1;
    o->pose_variant = 0;
    o->first_joint = 0;
    o->previous = 0;
    o->next = 0;
    o->update_callback = 0;
    o->cutscene_callback = 0;
    o->late_callback_1 = 0;
    o->late_callback_2 = 0;
    o->late_callback_3 = 0;
    o->fC8 = 0;
    character_put_free((char *)o);
    character_pool_used_count--;
}

void character_init_pool(void)
{
    int i;
    Node_12fb00 *node;
    memset(character_pool, 0, 0x6410);
    node = character_pool;
    i = 0;
    character_pool_free_list = node;
    do {
        node->next = node + 1;
        ++node;
        ++i;
    } while (i < 31);
    node->next = 0;
    for (i = 0; i < 32; ++i)
        character_pool[i].index = i;
}

void character_create_model_instance(Obj *obj, int arg1, int unused3)
{
    int iVar1;
    int iVar2;

    if (arg1 != 0) {
        if (obj->body_joints == 0) {
            iVar1 = model_data_get_bone_count((void *)arg1);
            iVar2 = model_data_get_bone_parents(arg1);
            iVar1 = (int)skeleton_pool_alloc(iVar1, (void *)iVar2);
            skeleton_set_joint_list(&obj->body_joints, iVar1);
            obj->first_joint = obj->body_joints;
        }
        iVar1 = model_instance_get_size((void *)arg1);
        iVar1 = asc_heap_alloc(iVar1);
        obj->model_instance = iVar1;
        model_instance_init(arg1, obj->model_instance);
        skeleton_set_rest_pose((void *)obj->first_joint, (void *)obj->model_instance);
    }
    obj->f2f4 = arg1;
    obj->f2f8 = arg1;
    cluster_anim_attach_character((int)obj, *(int *)obj);
}

void character_list_all(Dst12fc80 *a0) {
    int i;
    for (i = 0; i < 32; ++i, ++a0) {
        Src12fc80 *s = &character_pool_alt[i];
        if (s->f0c != 0) {
            a0->f00 = s;
            a0->f04 = s->f0c;
            a0->f06 = s->f0e;
            sh3_copy_quad(&a0->f10, &s->f20);
            sh3_copy_quad(&a0->f20, &s->f30);
            a0->f30 = s->f04;
        } else {
            a0->f00 = s;
            a0->f04 = 0;
            a0->f06 = 0;
        }
    }
}

int character_list_active(int *arg0)
{
    int iVar1;
    int iVar2;

    iVar2 = 0;
    for (iVar1 = ((int)character_pool_used_list); iVar1 != 0; iVar1 = *(int *)(iVar1 + 0xbc)) {
        if ((*(unsigned short *)(iVar1 + 0xc) == 0x100) || ((*(unsigned *)(iVar1 + 0x1c0) & 0x2000) != 0)) {
            *arg0 = iVar1;
            arg0 = arg0 + 1;
            iVar2 = iVar2 + 1;
        }
    }
    return iVar2;
}

unsigned int character_count_free(void) {
     return 32 - ((unsigned int)character_pool_used_count); }

Record2 *character_find(short a0, short a1) {
    extern Record2 *character_get_first(void);
    Record2 *n;

    n = character_get_first();
    if (n == 0) {
        return 0;
    }
    for (; n != 0; n = n->next) {
        if (n->kind == a0 && (a1 == -1 || a1 == n->id)) {
            return n;
        }
    }
    return 0;
}

void character_before_update_empty(void) {}

void character_save_all(Snapshot *snapshot)
{
    extern Actor_12fe30 *character_get_first(void);
    int count = 0;
    Actor_12fe30 *actor = character_get_first();
    unsigned offset = 0;

    while (actor) {
        unsigned short kind = actor->kind;
        Record *record;
        switch (kind >> 8) {
        case 1:
            switch (kind) {
            case 0x100:
                goto copy_record;
            default:
                goto next;
            }
        case 2:
        case 9:
copy_record:
            break;
        default:
            goto save_player;
        }
        record = (Record *)((unsigned char *)snapshot + offset);
        record->id = actor->flags;
        record->kind = actor->kind;
        record->animation = actor->id;
        sh3_copy_quad(&record->position, &actor->position);
        sh3_copy_quad(&record->rotation, &actor->rotation);
        sh3_copy_quad(&record->direction, &actor->body_center);
        if (actor->body_current_clip)
            record->variant = *actor->body_current_clip;
        else
            record->variant = actor->pose_variant;
        record->motion = actor->motion;
        record->phase = actor->type_variant;
        record->state = actor->state;
        record->timer = (float)actor->status_flags;
        offset += sizeof(*record);
        ++count;
        record->params[0] = actor->params[0];
        record->params[1] = actor->params[1];
        record->params[2] = actor->params[2];
        record->params[3] = actor->params[3];
        record->params[4] = actor->params[4];

save_player:
        if (actor->kind == 0x100) {
            snapshot->location[0] = player_seconds_since_attack_hit;
            snapshot->location[1] = player_kill_streak_weapon_bonus;
            snapshot->location[2] = player_kill_streak_count;
            snapshot->counters[0] = (float)(unsigned)D_01d87ed8;
            snapshot->counters[1] = (float)(unsigned)player_kill_streak_enemy_kind;
            snapshot->primary[0] = player_idle_seconds;
            snapshot->primary[1] = player_running_seconds;
            snapshot->primary[2] = player_saved_health;
            snapshot->primary[3] = player_saved_max_health;
            snapshot->primary[4] = player_tiredness;
            snapshot->primary[5] = player_max_tiredness;
            snapshot->secondary[0] = player_weapon_beam_extension_limit;
            snapshot->secondary[1] = player_no_tiredness_seconds;
            snapshot->flags[0] = player_weapon_type;
            snapshot->flags[1] = player_supply_slot;
            snapshot->flags[2] = player_worn_item_flags;
        }
next:
        actor = actor->next;
    }
    snapshot->count = count;
}

void character_restore_from_save(char *arg0)
{
    character_restore_all((Snapshot *)arg0);
    player_init_common();
}

void character_get_joint_matrix(float *out, short kind, short id, unsigned index)
{
    int i;
    Record2 *actor = character_find(kind, id);
    if (actor) {
        Node_1300f0 *p = actor->first_joint;
        for (i = 0; i < index; ++i) p = p->next;
        sceVu0MulMatrix(out, &actor->world_matrix[0][0], &p->matrix[0][0]);
    }
}

void character_get_ground_info(Vector *first, Vector *second, float *scale, int row, int column)
{
    const Record2 *record = character_find((short)row, (short)column);
    if (record != 0) {
        sh3_copy_quad(first, &record->position);
        sh3_copy_quad(second, &record->ground_normal);
        *scale = record->ground_height;
    }
}
