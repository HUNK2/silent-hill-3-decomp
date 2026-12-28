#ifndef SH3_STAGES_APART_00_H
#define SH3_STAGES_APART_00_H

#include "vector.h"

/* Functions of stages/apart_00.c. */
void apart_00_slideshow_queue_draw(void *x);
int apart_00_play_third_ending(void);
int apart_00_play_coming_home_scene(void);
int apart_00_play_killer_reveal(void);
int apart_00_play_grief_scene(void);
int apart_00_play_farewell_to_dad(void);
void apart_00_play_map_scene(void);
void apart_00_reset_flicker_lights(void);
void apart_00_update_flicker_light(int index);
int apart_00_is_flicker_light_on(int arg0);
void apart_00_get_flicker_light_position(int index, Vector *position);
void apart_00_enter_room(void);
void apart_00_update_room(void);
void apart_00_set_extra_event_flags(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   apart_00_draw_slideshow_picture,
   apart_00_update_slideshow_fades,
   apart_00_setup_slideshow. */

#endif
