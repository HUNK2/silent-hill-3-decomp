/* character/character_vincent: 0x0025cf40 to 0x0025d150. The grouping is well supported. */

#include "vector.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "game/character/character_vincent.h"
#include "game/character/character_core.h"

typedef struct {
    unsigned char fields[8];
    int update_step;
    unsigned char reserved0c[0x14];
    Vector position;
    unsigned char reserved30[0x60];
    Vector body_center;
    unsigned char reserveda0[0xfc];
    float health;
    float max_health;
    float health_percent;
    unsigned char reserved1a8[0x164];
    int animation_data;
} Model;

extern int collision_add_body(void *, void *, Model *, void (*)(void), int);
extern void *character_get_animation_data(Model *);
extern void character_set_update_callback(void *, void (*)(void *));
extern void character_set_cutscene_callback(void *, void (*)(void *));
extern void character_start_animation(Model *, int, int, const void *, void *);
extern void vincent_update_cutscene();
extern void vincent_update();
extern const unsigned char vincent_start_animation_clip[];
extern unsigned char vincent_collision_cylinder;
extern unsigned char vincent_collision_cylinder_shape_kind;
extern int vincent_collision_cylinder_priority;
extern int vincent_collision_cylinder_flags;
extern float vincent_collision_cylinder_position;
extern float vincent_collision_cylinder_position_y;
extern float vincent_collision_cylinder_position_z;
extern float vincent_collision_cylinder_position_w;
extern float vincent_collision_cylinder_top;
extern float vincent_collision_cylinder_top_y;
extern float vincent_collision_cylinder_top_z;
extern float vincent_collision_cylinder_radius;

int vincent_init_cutscene(int arg0)
{
    character_set_object_flag_2((void *)arg0, 0);
    return 0;
}

void vincent_update_cutscene(int *p)
{
    switch(p[2]){
    case 0:
        vincent_init_cutscene((int)p);
        ++p[2];
    case 1:
        break;
    }
}

void vincent_update(Model *model)
{
    switch (model->update_step) {
    case 0:
        if (model->animation_data)
            character_start_animation(model, 0, 0, vincent_start_animation_clip, (void *)(character_get_animation_data(model)));
        sh3_copy_quad(&model->body_center, &model->position);
        model->body_center.v[1] = -50.0f;
        model->health = 0.0f;
        model->max_health = 0.0f;
        model->health_percent = 0.0f;
        vincent_collision_cylinder = 1;
        vincent_collision_cylinder_priority = 4;
        vincent_collision_cylinder_shape_kind = 3;
        vincent_collision_cylinder_flags = 0;
        vincent_collision_cylinder_position = model->position.v[0];
        vincent_collision_cylinder_position_y = -25.0f + model->position.v[1];
        vincent_collision_cylinder_position_z = model->position.v[2];
        vincent_collision_cylinder_position_w = 1.0f;
        vincent_collision_cylinder_top = 0.0f;
        vincent_collision_cylinder_top_y = -125.0f + model->position.v[1];
        vincent_collision_cylinder_top_z = 0.0f;
        vincent_collision_cylinder_radius = 175.0f;
        ++model->update_step;
    case 1:
        break;
    }
    model->body_center.v[0] = model->position.v[0];
    model->body_center.v[1] = -50.0f + model->position.v[1];
    model->body_center.v[2] = model->position.v[2];
    vincent_collision_cylinder_position_y = -25.0f + model->position.v[1];
    vincent_collision_cylinder_top_y = -100.0f + model->position.v[1];
    collision_add_body(&vincent_collision_cylinder, &vincent_collision_cylinder, model, 0, 0);
}

void vincent_install_callbacks(char *arg0)
{
    extern void vincent_update_cutscene();
    extern void vincent_update();
    character_set_cutscene_callback(arg0, vincent_update_cutscene);
    character_set_update_callback(arg0, vincent_update);
}
