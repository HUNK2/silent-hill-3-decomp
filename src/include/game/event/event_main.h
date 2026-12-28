#ifndef SH3_GAME_EVENT_EVENT_MAIN_H
#define SH3_GAME_EVENT_EVENT_MAIN_H

/* Functions of game/event/event_main.c. */
int event_find_triggered(int flag, int kind, int mode);
int event_run_action(int index);
float event_data_read_half_float(const unsigned char *p);
float event_data_read_float(unsigned char *p);
void event_reset(void);
int event_update(void);
int event_trigger_test(int mode, int offset, float *point);
int event_trigger_is_in_circle(unsigned char *data, float *pos);
int event_trigger_is_facing_edge(unsigned char *src, float *p);
int event_trigger_is_in_area(unsigned char *src, float *p);
void event_item_clear_list(void);
void event_item_add_to_list(int id);
void event_item_build_room_list(void);
void event_item_show_map_parts(void);
void event_request_item_use(int arg0);
void event_place_player_at_entry(void);
int event_item_update_pickup(int arg);
void event_load_stage_program(void);
void event_set_stage_table(void);
void event_request_cancel(void);
void event_clear_cancel_request(void);
unsigned char event_is_cancel_requested(void);
int event_list_look_points(void *buffer);
void event_check_wall_after_action(void);
void *event_get_trigger_edge(void);
int room_is_lit_or_flashlight_on(void);
int event_try_death_scene(void);
int event_update_death_scene(void);
void event_set_start_transition(int arg0);
void event_clear_activity_code(void);
void event_set_activity_code(int x);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   event_find_record,
   event_item_find_near,
   event_trigger_is_level_with,
   event_item_is_placed_here,
   event_record_get_position,
   event_item_load_pickup,
   event_get_stage_table,
   event_get_death_scene_placement. */

#endif
