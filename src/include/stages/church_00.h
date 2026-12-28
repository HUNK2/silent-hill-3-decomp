#ifndef SH3_STAGES_CHURCH_00_H
#define SH3_STAGES_CHURCH_00_H

#include "vector.h"

/* Functions of stages/church_00.c. */
int church_00_view_stained_glass(int index);
void church_00_view_scripture_origin(void);
void church_00_view_scripture_birth(void);
void church_00_view_scripture_salvation(void);
void church_00_view_scripture_creation(void);
void church_00_view_scripture_promise(void);
void church_00_view_scripture_faith(void);
int church_00_examine_stained_glass(void);
void church_00_set_glass_camera(void);
void church_00_glass_camera(Vector *eye, int *eyeSet, Vector *target, int *targetSet, int *mode);
void church_00_enter_room(void);
void church_00_update_room(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   church_00_play_intro_scene. */

#endif
