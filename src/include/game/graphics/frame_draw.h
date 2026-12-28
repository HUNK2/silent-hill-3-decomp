#ifndef SH3_GAME_GRAPHICS_FRAME_DRAW_H
#define SH3_GAME_GRAPHICS_FRAME_DRAW_H

/* Functions of game/graphics/frame_draw.c. */
void frame_draw_submit_packets(void);
int frame_draw_lock_alpha(void);
int frame_draw_unlock_alpha(void);
void frame_draw_transparent(void);
void frame_draw_update_view(void);
void frame_draw_background(void);

#endif
