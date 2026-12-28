#ifndef SH3_GAME_COLLISION_COLLISION_ATTACK_H
#define SH3_GAME_COLLISION_COLLISION_ATTACK_H

/* Functions of game/collision/collision_attack.c. */
void collision_attack_update(void);
void collision_attack_beam_hit_effects(int *a0);
void collision_attack_resolve_trades(void);
void collision_attack_ray_test_thick(char *arg0, int arg1, int arg2, char *arg3, char *arg4, char *arg5, int arg6);
void collision_attack_ray_test(void *a, const void *b, const void *c, const void *d, int flag);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   collision_attack_queue_add,
   collision_attack_get_next_hit,
   collision_attack_record_hit,
   collision_attack_record_hits,
   collision_attack_test_swing,
   collision_attack_test_sphere_path,
   collision_ray_test_mesh,
   collision_ray_test_dynamic_walls,
   collision_ray_test_dynamic_floors,
   collision_ray_test_dynamic_extra,
   collision_attack_test_swing_all,
   collision_attack_ray_test_all,
   collision_attack_ray_test_pass_through,
   FUN_001a4d30,
   collision_attack_ray_test_bodies. */

#endif
