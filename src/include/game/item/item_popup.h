#ifndef SH3_GAME_ITEM_ITEM_POPUP_H
#define SH3_GAME_ITEM_ITEM_POPUP_H

/* Functions of game/item/item_popup.c. */
void item_popup_set_for_item(int id, int alternate);
int item_popup_get_picture(int id);
void item_popup_setup_sprite(int arg0);
int item_popup_reset(void);
int item_popup_load(int id);
void item_popup_show(int arg0, float scale0);
void item_popup_hide(float x);
void item_popup_update(int mode);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   item_popup_draw_sprite. */

#endif
