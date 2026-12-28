#ifndef SH3_GAME_TEXTURE_BACKGROUND_TEXTURE_H
#define SH3_GAME_TEXTURE_BACKGROUND_TEXTURE_H

#include "basic.h"

/* Functions of game/texture/background_texture.c. */
void texture_file_get_image_and_palette(u8 *a0, u8 **a1, u8 **a2);
void background_texture_upload(int arg0, unsigned char *object1);
int background_texture_get_global_count(void);
int FUN_001ab800(int *p);
int background_texture_get_transparent_count(void);
void background_texture_upload_global(int index);
void background_texture_upload_local(int index, unsigned char *table);
int background_texture_get_global_transfer(int i);
unsigned int background_texture_get_local_transfer(int i, unsigned int *p);
int background_texture_get_global_channel(int i);
unsigned int background_texture_get_local_channel(int i, unsigned int *p);
void *background_texture_get_global_entry(int arg0, int arg1);
void *background_texture_get_global_handle(int i);
void *background_texture_get_local_handle(int i, int *p);
void *background_texture_transparent_handle(int i);
void background_texture_load_local(char *arg0, char *arg1);
int background_texture_get_local_table(int arg0);
void background_texture_reset(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   background_texture_create_all,
   background_texture_free_all,
   background_texture_get_local_entry,
   background_texture_load_global,
   background_texture_load_transparent. */

#endif
