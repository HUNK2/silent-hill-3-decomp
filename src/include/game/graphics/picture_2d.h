#ifndef SH3_GAME_GRAPHICS_PICTURE_2D_H
#define SH3_GAME_GRAPHICS_PICTURE_2D_H

/* Functions of game/graphics/picture_2d.c. */
void picture_init(void);
void picture_load(int arg0);
int picture_load_to_address(int a0, void *buffer);
int picture_load_to_buffer(int a0, int a1);
void picture_forget_loaded(void);
void picture_queue_draw(void *p);
void picture_queue_upload(void *p);
void *picture_get_first_image(void);
char *picture_get_buffer(int i);
int picture_get_loaded_id(int i);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   picture_draw,
   picture_upload,
   picture_get_upload,
   picture_get_sprite. */

#endif
