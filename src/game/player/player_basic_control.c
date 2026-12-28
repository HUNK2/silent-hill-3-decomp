/* player/player_basic_control: 0x001dc420 to 0x001dc610. The grouping is a guess. */

#include "hit.h"
#include "vector.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "game/player/player_basic_control.h"
#include "game/character/character_core.h"
#include "game/combat/weapon_trail.h"
#include "game/effect/effect_ground_and_light.h"
#include "game/effect/effect_system.h"
#include "game/effect/special_weapon_effects.h"

  
typedef struct {
    char prefix[0x20];
    Vector position;
    char gap[0xf0];
    Vec4 ground_normal;
    float ground_height;
} Object;

extern void memory_clear(void *, int);
extern void collision_ray_test_floor(Hit *, Object *, const Vector *, const Vector *);
extern long long model_set_visible_parts(void *, int, int, int, int);
extern void player_basic_find_ground(Object *object);
extern void character_set_cutscene_callback(void *, void (*)(unsigned char *));
extern void character_set_cutscene_late_callback(void *, void (*)(unsigned char *));
extern unsigned inventory_owned_items_32;
extern int player_character;
extern float player_floor_or_water_height;
extern unsigned char player_is_over_water[];

void player_basic_show_parts(int x) { model_set_visible_parts((void *)x, 1, 4, 3, ((inventory_owned_items_32>>2)&1)?32:0); }

int player_basic_init(int arg0)
{
    character_set_object_flag_2((void *)arg0, 0);
    return 0;
}

void player_basic_update(unsigned char * object0)
{
    int value0;
    int value3;

    value0 = *(int *)(object0 + 8);
    switch (value0) {
    case 0:
        player_basic_init((int)object0);
        value3 = *(int *)(object0 + 8);
        *(int *)(object0 + 8) = (value3 + 1);
        break;
    case 1:
        player_basic_show_parts((int)object0);
        player_basic_find_ground((Object *)object0);
        break;
    }
}

void player_basic_update_effects(unsigned char *unused1)
{
    int iVar1;

    player_floor_or_water_height = effect_get_ground_height((void *)player_is_over_water, *(float *)(player_character + 0x20), *(float *)(player_character + 0x28));
    iVar1 = effect_class_is_available(0x29);
    if (iVar1 != 0) {
        player_update_water_contact();
    }
    special_weapon_reset_draw_flag();
    special_weapon_reset_charge();
    special_weapon_reset_attack();
}

void player_basic_find_ground(Object *object)
{
    Vector start, end;
    Hit result;

    sh3_copy_quad(&start, &object->position);
    sh3_copy_quad(&end, &start);
    start.v[1] -= 250.0f;
    end.v[1] += 1500.0f;
    collision_ray_test_floor(&result, object, &start, &end);
    if (result.kind == 1) {
        object->ground_height = result.point.v[1];
        object->ground_normal = (*(Vec4 *)&result.normal);
    } else {
        object->ground_height = 0.0f;
        memory_clear(&object->ground_normal, 16);
    }
}

void player_basic_install_handlers(char *arg0)
{
    character_set_cutscene_callback((void *)arg0, player_basic_update);
    character_set_cutscene_late_callback((void *)arg0, player_basic_update_effects);
}
