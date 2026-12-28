#ifndef SH3_GAME_ANIMATION_CLUSTER_ANIMATION_H
#define SH3_GAME_ANIMATION_CLUSTER_ANIMATION_H

/* Functions of game/animation/cluster_animation.c. */
float cluster_anim_curve_default(int unused1, int unused2, int unused3, float unused4);
float cluster_anim_curve_none(void);
void cluster_anim_init(void);
void cluster_anim_free_work(unsigned char *p, int x);
void cluster_anim_attach_character(int arg0, int arg1);
void cluster_anim_set_character(int arg0, int arg1);
void cluster_anim_set_by_id(int arg0, int arg1, int arg2);
void cluster_anim_clear_by_id(int arg0);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   cluster_anim_set,
   cluster_anim_get_frame_count,
   cluster_anim_get_curve,
   cluster_anim_clear_weights,
   cluster_anim_eval_curve,
   cluster_anim_init_work,
   cluster_anim_update,
   cluster_anim_copy_weights. */

#endif
