/* character/character_claudia: 0x00241310 to 0x00241560. The grouping is well supported. */

#include "vector.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "game/character/character_claudia.h"
#include "game/character/character_core.h"

typedef struct {
    unsigned char fields[8];
    int update_step;
    unsigned char reserved0c[0x14];
    Vector position;
    unsigned char reserved30[0x60];
    Vector body_center;
    unsigned char reserveda0[0xe8];
    unsigned short hit_state;
    unsigned char reserved18a[0x12];
    float health;
    float max_health;
    float health_percent;
    unsigned char reserved1a8[0x164];
    int animation_data;
} Model;

extern int collision_add_body(const void *, const void *, void *, void (*)(void), int);
extern void *character_get_animation_data(Model *);
extern void character_set_update_callback(void *, void (*)(Model *));
extern void character_set_cutscene_callback(void *, void (*)(Model *));
extern void character_start_animation(Model *, int, int, const void *, void *);
extern void battle_collect_hits(Model *);
extern void claudia_update_cutscene(Model *model);
extern void claudia_update(Model *model);
extern const unsigned char claudia_start_animation_clip[];
extern unsigned char claudia_collision_cylinder;
extern unsigned char claudia_collision_cylinder_shape_kind;
extern int claudia_collision_cylinder_priority;
extern int claudia_collision_cylinder_flags;
extern float claudia_collision_cylinder_position;
extern float claudia_collision_cylinder_position_y;
extern float claudia_collision_cylinder_position_z;
extern float claudia_collision_cylinder_position_w;
extern float claudia_collision_cylinder_top;
extern float claudia_collision_cylinder_top_y;
extern float claudia_collision_cylinder_top_z;
extern float claudia_collision_cylinder_radius;
extern int claudia_was_hit_flag;

int claudia_init_cutscene(int arg0)
{
    character_set_object_flag_2((void *)arg0, 0);
    return 0;
}

void claudia_update_cutscene(Model *model)
{
    switch(model->update_step){
    case 0:
        claudia_init_cutscene((int)model);
        ++model->update_step;
    case 1:
        break;
    }
}

void claudia_update(Model *model)
{
    switch (model->update_step) {
    case 0:
        if (model->animation_data)
            character_start_animation(model, 0, 0, claudia_start_animation_clip, (void *)(character_get_animation_data(model)));
        sh3_copy_quad(&model->body_center, &model->position);
        model->body_center.v[1] = -750.0f;
        model->health = 100.0f;
        model->max_health = 100.0f;
        model->health_percent = 100.0f;
        claudia_collision_cylinder = 1;
        claudia_collision_cylinder_priority = 4;
        claudia_collision_cylinder_shape_kind = 3;
        claudia_collision_cylinder_flags = 0;
        claudia_collision_cylinder_position = model->position.v[0];
        claudia_collision_cylinder_position_y = -50.0f + model->position.v[1];
        claudia_collision_cylinder_position_z = model->position.v[2];
        claudia_collision_cylinder_position_w = 1.0f;
        claudia_collision_cylinder_top = 0.0f;
        claudia_collision_cylinder_top_y = -750.0f + model->position.v[1];
        claudia_collision_cylinder_top_z = 0.0f;
        claudia_collision_cylinder_radius = 175.0f;
        claudia_was_hit_flag = 0;
        ++model->update_step;
        break;
    case 1:
        battle_collect_hits(model);
        if (model->hit_state)
            claudia_was_hit_flag = 1;
        break;
    }
    model->body_center.v[0] = model->position.v[0];
    model->body_center.v[1] = -750.0f + model->position.v[1];
    model->body_center.v[2] = model->position.v[2];
    claudia_collision_cylinder_position_y = -50.0f + model->position.v[1];
    claudia_collision_cylinder_top_y = -750.0f + model->position.v[1];
    collision_add_body(&claudia_collision_cylinder, &claudia_collision_cylinder, model, 0, 0);
}

 unsigned int claudia_was_hit(void) {
     return ((unsigned int)claudia_was_hit_flag); }

void claudia_install_callbacks(char *arg0)
{
    character_set_cutscene_callback((void *)arg0, claudia_update_cutscene);
    character_set_update_callback((void *)arg0, claudia_update);
}
