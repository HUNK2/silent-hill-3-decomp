#ifndef SH3_GAME_MODEL_MODEL_DRAW_SETUP_H
#define SH3_GAME_MODEL_MODEL_DRAW_SETUP_H

/* Functions of game/model/model_draw_setup.c. */
void model_draw_init_constants(void);
void model_draw_set_clip_range(float scale0, float scale1);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   model_draw_upload_textures,
   model_draw_setup_bone_matrices,
   model_draw_setup_blend_matrices. */

#endif
