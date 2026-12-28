#ifndef SH3_GAME_INVENTORY_ITEM_MENU_FRAME_DRAW_H
#define SH3_GAME_INVENTORY_ITEM_MENU_FRAME_DRAW_H

/* Functions of game/inventory/item_menu_frame_draw.c. */
int item_menu_scale_y(int arg0);
int item_menu_queue_health_glow(int *p, int v0, int v1, int v2, int v3, int v4, int v5, float width, float height);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   item_menu_draw_cursor_corners,
   item_menu_draw_cursor_border,
   item_menu_draw_health_glow,
   item_menu_draw_volume_bars,
   item_menu_queue_cursor_corners,
   item_menu_queue_cursor_border,
   item_menu_queue_volume_bars. */

#endif
