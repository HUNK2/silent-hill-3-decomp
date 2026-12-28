#ifndef SH3_GAME_MENU_SHADOWED_TEXT_H
#define SH3_GAME_MENU_SHADOWED_TEXT_H

/* Functions of game/menu/shadowed_text.c. */
void message_set_packed_color(unsigned long long packed);
void message_draw_styled(int count, ...);
void message_draw_styled_codes(const unsigned short *codes, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8);
void message_draw_styled_string(int a0, int a1, int a2, int a3, int t0, int t1, int t2, int t3, int s0);
void message_draw_styled_entry(int a0, unsigned short a1, int a2, int a3, int t0, int t1, int t2, int t3, int s0, int s1);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   message_draw_styled_args. */

#endif
