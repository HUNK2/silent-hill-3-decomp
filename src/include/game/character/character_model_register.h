#ifndef SH3_GAME_CHARACTER_CHARACTER_MODEL_REGISTER_H
#define SH3_GAME_CHARACTER_CHARACTER_MODEL_REGISTER_H

/* Functions of game/character/character_model_register.c. */
int character_model_free(unsigned address);
int character_model_unregister(int arg0);
int character_model_link_character(int a0);
void character_model_link_all(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   character_model_build_texture_groups,
   character_model_attach_file,
   character_model_register. */

#endif
