#ifndef SH3_GAME_GRAPHICS_SCREEN_SPRITE_GRID_H
#define SH3_GAME_GRAPHICS_SCREEN_SPRITE_GRID_H

/* Functions of game/graphics/screen_sprite_grid.c. */
void screen_grid_build(int width, int height, int dx, int dy, unsigned *rgba);
void *screen_grid_get_color_list(int *p);
unsigned char *screen_grid_get_gray_list(unsigned char *object0);
unsigned char *screen_grid_get_gray_7f_list(unsigned char *object0);

#endif
