#ifndef SH3_GAME_INPUT_PAD_VIBRATION_H
#define SH3_GAME_INPUT_PAD_VIBRATION_H

/* Functions of game/input/pad_vibration.c. */
void pad_vibration_apply_level_keys(unsigned char *arg0, unsigned char *arg1);
void pad_vibration_apply_level_list(int arg0, int arg1);
int pad_vibration_node_is_finished(float *p);
int pad_vibration_node_get_state(int *p);
void pad_vibration_node_set_state(int *p, int x);
void pad_vibration_node_add_time(float *p, float x);
void pad_vibration_node_set_time(float *p, float x);
void pad_vibration_node_set_strength(float *p, float x);
int pad_vibration_validate_header(int *p);
void FUN_0013ca90(int *p);
void pad_vibration_queue_init(int *p);
void pad_vibration_stop_all(char *arg0);
void pad_vibration_set_motor_scale(float *p, int i, float x);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   pad_vibration_load_set,
   pad_vibration_update_nodes,
   pad_vibration_apply_switch_keys,
   pad_vibration_apply_switch_list,
   pad_vibration_node_get_kind,
   pad_vibration_reset_pool,
   pad_vibration_free_node,
   pad_vibration_get_node,
   pad_vibration_validate_set,
   pad_vibration_lerp_array_level,
   pad_vibration_lerp_list_level,
   pad_vibration_find_current_key,
   pad_vibration_find_list_key,
   pad_vibration_run_commands,
   pad_vibration_queue_command,
   pad_vibration_queue_push,
   pad_vibration_queue_pop,
   pad_vibration_start,
   pad_vibration_init,
   pad_vibration_update,
   pad_vibration_get_level. */

#endif
