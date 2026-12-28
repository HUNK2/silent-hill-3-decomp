#ifndef SH3_GAME_EFFECT_SPECIAL_WEAPON_EFFECTS_H
#define SH3_GAME_EFFECT_SPECIAL_WEAPON_EFFECTS_H

/* Functions of game/effect/special_weapon_effects.c. */
void special_weapon_turn_angle(float *cur, float target, float a1, float a2, float speed);
void special_weapon_setup_frame(void);
void special_weapon_begin_draw(int unused1);
void special_weapon_charge_init(int arg0, int arg1);
void special_weapon_charge_update(int arg0, int arg1);
void special_weapon_charge_finish(int arg0, int arg1);
void special_weapon_beam_update(int arg0, int arg1);
void special_weapon_orb_finish(void *p, char *q);
void special_weapon_turning_quads_init(int arg0, int arg1);
void special_weapon_reset(void);
void special_weapon_start_charge(int mode);
void special_weapon_stop_charge(void);
void special_weapon_reset_charge(void);
void special_weapon_start_attack(int a0, unsigned char a1);
void special_weapon_fire_orb(int variant);
void special_weapon_fire_beam(int a0);
void special_weapon_stop_attack(void);
void special_weapon_reset_attack(void);
void special_weapon_start_turning_quads(float arg0, int arg1);
void special_weapon_stop_turning_quads(void);
int special_weapon_charge_begin(int x);
int special_weapon_beam_begin(int x);
int special_weapon_beam_hit_begin(int x);
int special_weapon_attack_begin(int x);
int special_weapon_bolt_begin(int x);
int special_weapon_bolt_step(void *first, void *second);
int special_weapon_orb_begin(int x);
int special_weapon_orb_step(void *first, void *second);
int special_weapon_spark_begin(int x);
void special_weapon_set_turning_quad_blend(int a0);
int special_weapon_turning_quads_begin(void);
int special_weapon_draw_sprite(float radius, const float *position, const float *uv, const int *color, int layer, int check_center);
void special_weapon_draw_turning_quad(float *a, float *b, float *c, float *d, float *uv0, float *uv1, int *color, int channel);
void special_weapon_reset_draw_flag(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   special_weapon_bolt_move_draw,
   special_weapon_draw_growing_sprite,
   special_weapon_draw_beam_near_sprite,
   special_weapon_beam_draw,
   special_weapon_charge_draw,
   special_weapon_beam_finish,
   special_weapon_beam_hit_update,
   special_weapon_attack_update,
   special_weapon_bolt_init,
   special_weapon_bolt_follow_target,
   special_weapon_bolt_draw_burst,
   special_weapon_bolt_update,
   special_weapon_bolt_finish,
   special_weapon_orb_init,
   special_weapon_orb_update,
   special_weapon_spark_update,
   special_weapon_turning_quads_update,
   special_weapon_spawn_beam_hit,
   special_weapon_fire_bolt,
   special_weapon_spawn_spark,
   special_weapon_charge_step,
   special_weapon_beam_step,
   special_weapon_beam_hit_step,
   special_weapon_attack_step,
   special_weapon_spark_step,
   special_weapon_turning_quads_step. */

#endif
