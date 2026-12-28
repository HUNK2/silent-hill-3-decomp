/* character/attached_and_mirror_actors: 0x00142e30 to 0x001430c0. The grouping is likely. */

#include "game/character/attached_and_mirror_actors.h"
#include "game/player/player_value_helpers.h"

typedef struct {
    unsigned char pad0[0x8];
    int update_step;
    unsigned short kind;
    unsigned char pade[0x12];
    float f20;
    float f24;
    float f28;
    unsigned char pad2c[0x8];
    float f34;
    float f38;
} Obj;

extern Obj *character_find(short, int);
extern void mirror_actor_update(Obj *obj);
extern void skeleton_reset_rest_pose(int *, float);
extern void character_set_object_flag_2(void *, int);
extern void character_set_mirrored(void *, int);
extern unsigned short character_get_kind(int *);
extern void character_set_update_callback(void *, void (*)(void));
extern void character_set_cutscene_callback(void *, void (*)(void));

void character_hold_rest_pose(int *p)
{
    switch(p[2]){
    case 0:
        character_get_kind(p);
        character_set_object_flag_2(p, 1);
        skeleton_reset_rest_pose(p, 1.0f);
        ++p[2];
        /* Case 0 completes through the same exit as case 1. */
    case 1:
        break;
    }
}

 void character_install_rest_pose_callbacks(void *p) {
    character_set_update_callback(p, (void (*)(void))character_hold_rest_pose); character_set_cutscene_callback(p, (void (*)(void))character_hold_rest_pose); }

int mirror_actor_init_flags(int arg0)
{
    character_set_object_flag_2((void *)arg0, 0);
    character_set_mirrored((void *)arg0, 1);
    return 0;
}

void mirror_actor_update(Obj *obj) {
    Obj *other;
    float axis;
    switch (obj->update_step) {
    case 0:
        mirror_actor_init_flags((int)obj);
        obj->update_step++;
        break;
    case 1:
        other = character_find((short)(obj->kind - 0x80), -1);
        axis = player_get_mirror_coordinate();
        if (other != 0) {
            switch (player_get_mirror_axis()) {
            case 0:
                obj->f20 = axis + (axis - other->f20);
                obj->f24 = other->f24;
                obj->f28 = other->f28;
                obj->f34 = -other->f34;
                break;
            case 1:
                obj->f20 = other->f20;
                obj->f24 = axis + (axis - other->f28);
                obj->f28 = other->f28;
                obj->f34 = other->f34;
                obj->f38 = 3.1415927f;
                break;
            case 2:
                obj->f20 = other->f20;
                obj->f24 = other->f24;
                obj->f28 = axis + (axis - other->f28);
                if (other->f34 >= 0.0f) {
                    obj->f34 = 3.1415927f - other->f34;
                } else {
                    obj->f34 = -3.1415927f - other->f34;
                }
                break;
            }
        }
        break;
    }
}

 void mirror_actor_install_callbacks(void *p) {
    character_set_update_callback(p, (void (*)(void))mirror_actor_update); character_set_cutscene_callback(p, (void (*)(void))mirror_actor_update); }
