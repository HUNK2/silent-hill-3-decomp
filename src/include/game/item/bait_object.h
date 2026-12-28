#ifndef SH3_GAME_ITEM_BAIT_OBJECT_H
#define SH3_GAME_ITEM_BAIT_OBJECT_H

/* Functions of game/item/bait_object.c. */
void player_damage_reduce_by_armor(void);
void player_update_armor_slowdown(void);
void bait_place_from_hand(void);
void bait_object_install_handlers(void *p);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   bait_object_update. */

#endif
