#ifndef SH3_GAME_MODEL_MODEL_VERTEX_MORPH_H
#define SH3_GAME_MODEL_MODEL_VERTEX_MORPH_H

/* Functions of game/model/model_vertex_morph.c. */
void model_vertex_morph_load_program(void *unused1);
void model_vertex_morph_build_base_packet(unsigned arg0, int arg1, unsigned arg2);
void model_vertex_morph_build_delta_packet(unsigned int a0, int s1, int s0, float f12);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   model_vertex_morph_load_base,
   model_vertex_morph_add_target,
   model_vertex_morph_apply. */

#endif
