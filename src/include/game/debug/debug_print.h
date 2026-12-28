#ifndef SH3_GAME_DEBUG_DEBUG_PRINT_H
#define SH3_GAME_DEBUG_DEBUG_PRINT_H

/* Functions of game/debug/debug_print.c. */
int debug_font_copy_segment(const char *a0, const char *a1);
void debug_font_draw_string(unsigned address);
int debug_font_set_enabled(int x);
void debug_font_puts(int arg0);
int dbfntvsnprintf(void(*arg0)(char *), char *arg1, int arg2, int arg3, int arg4);
int debug_font_vprintf(int arg0, int arg1);
int debug_font_printf(const char *format, ...);

#endif
