#ifndef SH3_GAME_DEBUG_MAP_LOADER_DEBUG_PRINT_H
#define SH3_GAME_DEBUG_MAP_LOADER_DEBUG_PRINT_H

/* Functions of game/debug/map_loader_debug_print.c. */
int debug_text_init(char *p, int n);
int debug_text_clear(void);
int debug_text_get_length(int unused1, int unused2);
void debug_text_vprintf(int arg0, int arg1);
int debug_map_print_center_mark(float dx, float dy, int x, int y);
int debug_map_print_cell(int id, int unused1, int unused2, int style);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   debug_text_printf. */

#endif
