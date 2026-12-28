#ifndef SH3_GAME_CHARACTER_CHARACTER_ORDERING_TABLE_H
#define SH3_GAME_CHARACTER_CHARACTER_ORDERING_TABLE_H

/* Functions of game/character/character_ordering_table.c. */
void character_ot_begin(void);
char *character_ot_get_table(void);
void *character_ot_alloc_packet(int arg0);
int character_ot_is_empty(void);
void character_ot_finish(void);
int character_ot_send(unsigned int address);
int character_ot_send_empty(void);
int character_ot_kick(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   character_ot_add. */

#endif
