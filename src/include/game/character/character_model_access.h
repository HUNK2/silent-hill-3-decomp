#ifndef SH3_GAME_CHARACTER_CHARACTER_MODEL_ACCESS_H
#define SH3_GAME_CHARACTER_CHARACTER_MODEL_ACCESS_H

/* Functions of game/character/character_model_access.c. */
int character_model_get_texture(int i);
unsigned char character_model_has_transparent_parts(void);
char *character_model_get_channel_address(int i);
int character_model_get_upload_channel(int i);
char *character_model_get_transfer_address(int i);
int character_model_get_transfer_id(int i);
int character_model_count_opaque_groups(void);
int character_model_get_group_start(int i);
int character_model_get_group_texture(int i);
int character_model_count_transparent_groups(void);
int character_model_count_opaque_parts(void);
int character_model_count_transparent_parts(void);
int character_model_get_cluster_count(void);
int character_model_uses_normal_morph(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   character_model_set_current,
   character_model_get_transparent_parts,
   character_model_get_opaque_parts. */

#endif
