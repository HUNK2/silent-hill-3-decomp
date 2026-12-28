/* character/character_douglas: 0x0024c9a0 to 0x0024ca90. The grouping is well supported. */

#include "game/character/character_douglas.h"

/* Field meaning and linked declarations are provisional. */
typedef struct { int unknown[2]; int update_step; char data[0x300]; unsigned animation_data; } Object;

extern void character_set_object_flag_2(void *, int);
extern void *character_get_animation_data(Object *);
extern void character_set_update_callback(Object *, void (*)(Object *));
extern void character_set_cutscene_callback(Object *, void (*)(Object *));
extern void character_start_animation(Object *, int, int, const char *, void *);
extern int douglas_init_cutscene(Object *object);
extern void douglas_update_cutscene(Object *object);
extern void douglas_update(Object *object);
extern const char douglas_start_animation_clip[];

int douglas_init_cutscene(Object *object)
{
    character_set_object_flag_2(object, 0);
    return 0;
}

void douglas_update_cutscene(Object *object)
{
    switch (object->update_step){
    case 0:
        douglas_init_cutscene(object);
        ++object->update_step;
    case 1:
        break;
    }
}

void douglas_update(Object *object)
{
    switch (object->update_step) {
    case 0:
        if (object->animation_data)
            character_start_animation(object, 0, 0, douglas_start_animation_clip, (void *)(character_get_animation_data(object)));
        ++object->update_step;
        break;
    case 1:
        break;
    }
}

void douglas_install_callbacks(Object *object)
{
    character_set_cutscene_callback(object, douglas_update_cutscene);
    character_set_update_callback(object, douglas_update);
}
