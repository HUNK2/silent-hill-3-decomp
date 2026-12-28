#ifndef SH3_GAME_CUTSCENE_CUTSCENE_CLUSTER_ANIMATION_H
#define SH3_GAME_CUTSCENE_CUTSCENE_CLUSTER_ANIMATION_H

/* Functions of game/cutscene/cutscene_cluster_animation.c. */
void cutscene_cluster_init(void);
void cutscene_cluster_reset_current(void);
void cutscene_cluster_add_track(int *arg0);
void cutscene_cluster_poll_load(void);
void cutscene_cluster_update(void);
void cutscene_cluster_get_animation(int id, int a1, int *out1, float *out2);
void cutscene_cluster_release(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   cutscene_cluster_begin_load. */

#endif
