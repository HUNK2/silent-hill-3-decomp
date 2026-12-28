#ifndef SH3_GAME_EFFECT_EFF_BLOOD_SPRAY_H
#define SH3_GAME_EFFECT_EFF_BLOOD_SPRAY_H

/* Functions of game/effect/eff_blood_spray.c. */
void blood_spray_choose_player(int *object0, int *object1, unsigned char *object2);
void blood_spray_init_particles(int arg0);
void blood_spray_draw(int arg0, int arg1);
void blood_spray_draw_sprites(void *source, void *unused2);
void blood_spray_draw_oriented_quads(void *source, void *unused2);
int blood_spray_begin(void);
int blood_spray_end(void);
int blood_spray_step(unsigned int address, void *a1);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   blood_spray_choose_enemy,
   blood_spray_start,
   blood_spray_start_mall_f_00,
   blood_spray_init,
   blood_spray_init_type_0,
   blood_spray_init_type_1,
   blood_spray_init_type_2,
   blood_spray_init_type_3,
   blood_spray_init_type_4,
   blood_spray_init_type_5,
   blood_spray_init_type_6,
   blood_spray_init_type_7,
   blood_spray_move_particles. */

#endif
