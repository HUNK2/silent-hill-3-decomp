#ifndef SH3_GAME_EFFECT_EFFECT_SYSTEM_H
#define SH3_GAME_EFFECT_EFFECT_SYSTEM_H

/* Functions of game/effect/effect_system.c. */
void effect_system_allocate(unsigned address);
void effect_system_add_begin_state(void);
void effect_system_add_end_state(void);
int effect_class_delete_all(int x);
void effect_system_update(void);
int effect_system_init(void);
void effect_system_start_stage_effects(void);
void *effect_system_get(void);
int effect_class_is_available(int arg0);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   effect_create. */

#endif
