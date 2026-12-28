#ifndef SH3_GAME_INPUT_CONTROLLER_H
#define SH3_GAME_INPUT_CONTROLLER_H

#include "basic.h"

/* Functions of game/input/controller.c. */
int controller_has_input(const unsigned char *flags, int index);
s32 controller_is_stable(u8 *a0);
void controller_clear_motor_levels(unsigned char *object0);
int controller_init_library(void);
int controller_is_ready(char *arg0);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   controller_map_inputs,
   controller_send_vibration,
   controller_set_open_parameters,
   controller_open,
   controller_update,
   controller_get_buttons,
   controller_get_value,
   controller_set_motor_level. */

#endif
