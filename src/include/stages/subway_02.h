#ifndef SH3_STAGES_SUBWAY_02_H
#define SH3_STAGES_SUBWAY_02_H

#include "vector.h"

/* Functions of stages/subway_02.c. */
void subway_02_enter_room(void);
void subway_02_update_room(void);
void subway_02_init_train_scroll(int id);
void subway_02_update_train_scroll(int a, int b, int c);
void subway_02_add_train_lights(Vector *points);
void subway_02_update_train_lights(void *p);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   subway_02_play_train_death_scene. */

#endif
