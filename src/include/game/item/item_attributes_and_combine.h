#ifndef SH3_GAME_ITEM_ITEM_ATTRIBUTES_AND_COMBINE_H
#define SH3_GAME_ITEM_ITEM_ATTRIBUTES_AND_COMBINE_H

/* Functions of game/item/item_attributes_and_combine.c. */
int item_is_hard_riddle_level(void);
short item_get_message_numbers(int a0, int *a1, int *a2, int *a3);
unsigned int item_get_attributes(unsigned int a0);
int item_get_combine_result(const int *tokens);
int item_get_gun_ammo_pair(int a0, int *a1, int *a2);
int item_get_count_text(int item, int *ids, int *counts, int *size, char *text);
int item_is_use_effective(int mode);
int item_get_text_page(int id, int offset);
int item_get_use_failure_message(int id);

#endif
