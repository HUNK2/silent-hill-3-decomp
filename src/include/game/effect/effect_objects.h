#ifndef SH3_GAME_EFFECT_EFFECT_OBJECTS_H
#define SH3_GAME_EFFECT_EFFECT_OBJECTS_H

#include "basic.h"

/* Functions of game/effect/effect_objects.c. */
int effect_request_queue_pop(int *arg0, int *arg1);
int effect_objects_get_entry_id(int *p, int x);
int effect_entry_list_count(int arg0, int arg1);
int effect_entry_list_has_free(int *p);
int effect_class_pool_has_free(int *p);
int effect_class_pool_reset(int arg0, int arg1);
int effect_class_pool_reset_all(int arg0);
int effect_objects_init_state(s32 *a0);
int effect_objects_set_request_memory(char *p, int a, int b);
int effect_objects_set_class_tables(void **out, void *first, void *second, void *third, void *fourth);
s32 effect_objects_set_entry_memory(s32 *a0, s32 a1, s32 a2, s32 a3);
int effect_objects_reset(char *p);
int effect_objects_count_class(char *arg0, int arg1);
int effect_objects_get_class_object_id(char *arg0, int arg1, int arg2);
void *effect_objects_get_request(char *p, unsigned i);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   effect_objects_delete_entry,
   effect_objects_delete_oldest,
   effect_objects_process_requests,
   effect_objects_step_classes,
   effect_objects_clear_all_class_flags,
   effect_request_queue_reset,
   effect_entry_list_get_id,
   effect_objects_create,
   effect_entry_list_take_free,
   effect_entry_list_put_free,
   effect_entry_list_link,
   effect_class_pool_take,
   effect_class_pool_put,
   effect_objects_delete_class,
   effect_entry_list_reset,
   effect_objects_submit_request,
   effect_objects_update,
   effect_objects_delete_all_of_class,
   effect_objects_delete_by_id,
   effect_objects_unblock_class,
   effect_objects_get_state. */

#endif
