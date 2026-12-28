/* Stage file city_00. */

#include "vector.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "stages/city_00.h"

typedef struct {
    char pad[0x20];
    Vector position;
    Vector rotation;
} Object;

extern Object *character_find(short, short);
extern int event_get_character_facing(int, int, const Matrix *, Vector *);
extern int background_get_locator_matrices(Matrix **, int *);
extern int city_00_background_props_are_placed;

 void city_00_reset_object_placement(void) {
     city_00_background_props_are_placed=(int)(0); }

void city_00_place_background_props(void)
{
    Matrix *groups[4];
    int values[4];
    Vector facing;
    Matrix *models;
    Object *object;

    city_00_background_props_are_placed = 1;
    background_get_locator_matrices(groups, values);
    models = groups[0];

    object = character_find(0x1048, 0xe7);
    event_get_character_facing(0x1048, 0, &models[1], &facing);
    sh3_transfer_quad(&models[1].row[3], &object->position);
    sh3_transfer_quad(&facing, &object->rotation);

    object = character_find(0x1049, 0xe8);
    event_get_character_facing(0x1049, 0, &models[2], &facing);
    sh3_transfer_quad(&models[2].row[3], &object->position);
    sh3_transfer_quad(&facing, &object->rotation);

    object = character_find(0x104a, 0xe9);
    event_get_character_facing(0x104a, 0, &models[3], &facing);
    sh3_transfer_quad(&models[3].row[3], &object->position);
    sh3_transfer_quad(&facing, &object->rotation);

    object = character_find(0x104b, 0xea);
    event_get_character_facing(0x104b, 0, &models[4], &facing);
    sh3_transfer_quad(&models[4].row[3], &object->position);
    sh3_transfer_quad(&facing, &object->rotation);

    object = character_find(0x104c, 0xeb);
    event_get_character_facing(0x104c, 0, &models[5], &facing);
    sh3_transfer_quad(&models[5].row[3], &object->position);
    sh3_transfer_quad(&facing, &object->rotation);
}

void city_00_update_room(void)
{
    int value0;

    value0 = city_00_background_props_are_placed;
    if (value0 == 0) {
        city_00_place_background_props();
    }
}
