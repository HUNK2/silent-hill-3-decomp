/* enemy/enemy_spi: 0x002fe080 to 0x002fe1a0. The grouping is well supported. */

#include "game/enemy/enemy_spi.h"
#include "game/player/player_access.h"

struct Obj2FE {
    char pad0[0x8];
    int update_step;
    char pad0c[0x14];
    int f20;
    char pad24[0xc];
    int f30;
    float f34;
};
struct Entry2FE {
    int f00;
    int f04;
    int f08;
};

extern void event_actor_update(struct Obj2FE *);
extern int player_get_facing_side(void);
extern float math_wrap_angle(float);
extern void *character_get_animation_data(struct Obj2FE *);
extern void character_set_update_callback(struct Obj2FE *, void (*)(struct Obj2FE *));
extern void character_set_cutscene_callback(struct Obj2FE *, void (*)(struct Obj2FE *));
extern void character_start_animation(struct Obj2FE *, int, int, const void *, void *);
extern void battle_get_player_position(int *);
extern void battle_get_player_rotation(int *);
extern void spi_update_callback(struct Obj2FE *);
extern struct Entry2FE spi_animation_clips[];

void spi_update_callback(struct Obj2FE *a0) {
    const void *entry;

    switch (a0->update_step) {
    case 0: {
        entry = spi_animation_clips;
        character_start_animation(a0, 0, 0, entry, character_get_animation_data(a0));
        a0->update_step++;
        break;
    }
    case 1:
        if ((unsigned char)player_get_death_scene_state() == 1) {
            entry = &spi_animation_clips[1 - (unsigned char)player_get_facing_side()];
            character_start_animation(a0, 0, 0, entry, character_get_animation_data(a0));
            if (player_get_facing_side() == 0) {
                a0->f34 = math_wrap_angle(3.1415927f + a0->f34);
            }
        }
        battle_get_player_position(&a0->f20);
        battle_get_player_rotation(&a0->f30);
        break;
    }
}

void spi_init(struct Obj2FE *arg0)
{
    character_set_update_callback(arg0, spi_update_callback);
    character_set_cutscene_callback(arg0, event_actor_update);
}
