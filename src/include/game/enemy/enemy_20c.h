#ifndef SH3_GAME_ENEMY_ENEMY_20C_H
#define SH3_GAME_ENEMY_ENEMY_20C_H

/* Functions of game/enemy/enemy_20c.c. */
void enemy_20c_model_update(void);
void enemy_20c_body_callback(void);
void enemy_20c_action_start(unsigned char *object0);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   enemy_20c_init,
   enemy_20c_get_jet_points,
   enemy_20c_update,
   enemy_20c_handle_damage,
   enemy_20c_update_collision,
   enemy_20c_action_jet,
   enemy_20c_action_dead,
   enemy_20c_request_blood_hit. */

#endif
