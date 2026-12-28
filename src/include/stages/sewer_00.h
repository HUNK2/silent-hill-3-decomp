#ifndef SH3_STAGES_SEWER_00_H
#define SH3_STAGES_SEWER_00_H

/* Functions of stages/sewer_00.c. */
int sewer_00_take_underpass_map(void);
int sewer_00_fill_oil_bottle(void);
int sewer_00_use_hoist_switch(void);
int sewer_00_view_flooded_hole(void);
void sewer_00_remove_extra_ckn(void);
void sewer_00_enter_room(void);
void sewer_00_start_room(void);
void sewer_00_update_room(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   sewer_00_play_cutscene_20. */

#endif
