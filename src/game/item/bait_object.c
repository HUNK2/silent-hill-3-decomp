/* item/bait_object: 0x001a9060 to 0x001a94d0. The grouping is likely. */

#include "hit.h"
#include "vector.h"
#include "ps2-helpers/ee-matrix-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "game/item/bait_object.h"
#include "game/item/placed_bait.h"

/* Object fields, collision interpretation and callbacks are tentative. */

typedef struct {
    int pool_index, flags, update_step;
    unsigned short kind, id;
    Vector prev, position;
    char unknown[0xf4-0x30];
    float speed;
    char data[0x10c-0xf8];
    float vertical_speed;
    char data2[0x134-0x110];
    float time;
} Object;
typedef struct { int a,b,type; } Material;

typedef float VectorView[4] __attribute__((aligned(16)));
typedef VectorView MatrixView[4];
typedef struct Bone {
    unsigned int reserved;
    struct Bone *next;
    MatrixView transform;
} Bone;
typedef struct {
    unsigned char pad00[0x40];
    MatrixView world_matrix;
    Bone *first_joint;
} Actor;

extern void sceVu0ApplyMatrix(VectorView *, const MatrixView *, const VectorView *);
extern void collision_ray_test(Hit *, void *, Vector *, Vector *, int);
extern void bait_object_update(Object *obj);
extern void character_set_scale_by_id(int,int,float,float,float);
extern void character_set_animation_disabled(Object *,int);
extern void character_set_airborne(Object *,int);
extern void character_set_update_callback(void *, void (*)(Object *));
extern void character_set_cutscene_callback(void *, void (*)(Object *));
extern int placed_bait_spawn(const VectorView *);
extern void placed_bait_set_position(int,Vector *);
extern int player_frame_step;
extern float player_frame_seconds;
extern int player_is_slowed_by_armor;
extern unsigned char player_worn_item_flags;
extern Actor *player_character;

void bait_object_update(Object *obj)
{
    int falling=0;
    switch(obj->update_step) {
    case 0:
        character_set_animation_disabled(obj,1);
        character_set_airborne(obj,1);
        placed_bait_set_amount((void *)obj->id, 100.0f);
        obj->vertical_speed=0;
        obj->time=0;
        obj->update_step++;
        break;
    case 1: {
        float alpha=placed_bait_get_amount((void *)obj->id)/100.0f;
        if(!(0.3f<=alpha)) alpha=0.3f;
        character_set_scale_by_id(obj->kind,obj->id,1,1,alpha);
        if(obj->time<20 && (obj->flags&0x400)) {
            Vector start,end;
            Hit result;
            sh3_copy_quad(&start, &obj->position);
            sh3_copy_quad(&end, &obj->position);
            start.v[1]-=250.0f;
            end.v[1]+=10000.0f;
            collision_ray_test(&result, 0, &start, &end, 0x108);
            if(result.kind) {
                if(!(result.point.v[1] <= obj->position.v[1]-(-15.0f)) || (*(Material **)&result.surface)->type==0x20000)
                    falling=1;
                else {
                    obj->position.v[1]=-15.0f+result.point.v[1];
                    character_set_airborne(obj,0);
                }
                placed_bait_set_position(obj->id,&obj->position);
            } else falling=1;
            if(falling) {
                obj->time+=player_frame_seconds;
                obj->vertical_speed+=9.8f*player_frame_seconds*player_frame_seconds;
                obj->speed=player_frame_step ? obj->vertical_speed : 0.0f;
                obj->position.v[1]+=500.0f*obj->speed;
            }
        }
        break;
    }
    }
}

void player_damage_reduce_by_armor(void)
{
    if ((player_worn_item_flags & 4) != 0) {
        float decay=0.85f, half=0.5f;
        *(float *)(((int)player_character) + 0x178) = *(float *)(((int)player_character) + 0x178) * decay;
        *(float *)(((int)player_character) + 0x17c) = *(float *)(((int)player_character) + 0x17c) * half;
    }
}

 void player_update_armor_slowdown(void) { if (player_worn_item_flags & 4) player_is_slowed_by_armor=1; else player_is_slowed_by_armor=0; }

static inline Bone *findBone(Bone *bone, int number)
{
    int index;

    for (index = 0; index < number; ++index)
        bone = bone->next;
    return bone;
}
static inline void setVector(float *v, float x, float y, float z, float w)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = w;
}
void bait_place_from_hand(void)
{
    MatrixView root, local;
    VectorView point;
    Actor *actor = player_character;
    Bone *bone = actor->first_joint;

    sh3_copy_matrix4(&root, &actor->world_matrix);
    bone = findBone(bone, 39);
    sh3_copy_matrix4(&local, &bone->transform);
    local[3][3] = 1.0f;
    local[3][2] = 0.0f;
    local[3][1] = 0.0f;
    local[3][0] = 0.0f;
    setVector(point, 52.0f, -6.0f, 27.0f, 0.0f);
    sceVu0ApplyMatrix(&point, &local, &point);
    point[0] += bone->transform[3][0];
    point[1] += bone->transform[3][1];
    point[2] += bone->transform[3][2];
    point[3] = bone->transform[3][3];
    sceVu0ApplyMatrix(&point, &root, &point);
    point[1] += -15.0f;
    placed_bait_spawn(&point);
}

 void bait_object_install_handlers(void *p) {
    character_set_update_callback(p, bait_object_update); character_set_cutscene_callback(p, bait_object_update); }
