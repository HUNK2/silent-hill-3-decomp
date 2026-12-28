#ifndef SH3_GAME_GRAPHICS_MARKER_SPRITES_H
#define SH3_GAME_GRAPHICS_MARKER_SPRITES_H

/* Functions of game/graphics/marker_sprites.c. */
void marker_reset(void);
void marker_draw_all(void);
int marker_add(int type, int life, unsigned char flag, float x, float y, float z);
void marker_set_scale(int slot, float firstScale, float secondScale);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   marker_upload_texture,
   marker_draw,
   marker_insert_sorted. */

#endif
