/* debug/map_loader_debug_print: 0x0027f080 to 0x0027f270. The grouping is likely. */

#include "game/debug/map_loader_debug_print.h"
#include "game/debug/debug_print.h"
#include "game/map/map_cell_position.h"

/* Four small map cell formats in the original debug display. */
typedef union { const char *line[4]; __int128 alignment; } Formats;

extern int vsprintf(int, int, int);
extern int map_id_unpack(int *, int *, int);
extern const char debug_map_center_mark_text[];
extern const Formats debug_map_cell_format_table;
extern int debug_map_center_cell_x;
extern int debug_map_center_cell_y;
extern char debug_text_default_buffer[];
extern int debug_text_buffer_size;
extern int debug_text_length;
extern char * volatile debug_text_buffer;

int debug_text_init(char *p,int n) {
     if (!p) { p=debug_text_default_buffer; n=0x1000; } debug_text_buffer_size=n; debug_text_buffer=p; debug_text_length=0; *debug_text_buffer=0; return 1; }

int debug_text_clear(void)
{
    int value0;
    unsigned char * value1;

    value0 = debug_text_length;
    value1 = ((unsigned char *)debug_text_buffer);
    debug_text_length = 0;
    *(signed char *)(value1) = 0;
    return value0;
}

 int debug_text_get_length(int unused1, int unused2) {
     char *p=debug_text_buffer; while (*p) p++; return debug_text_length; }

void debug_text_vprintf(int arg0,int arg1)
{
    int iVar1;

    iVar1 = vsprintf(((int)debug_text_buffer) + debug_text_length,arg0,arg1);
    debug_text_length = debug_text_length + iVar1;
}

void debug_text_printf(const char *format, ...)
{
    unsigned char *args = (unsigned char *)__builtin_next_arg(format) -
           (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
    debug_text_vprintf((int)format, (int)args);
}

int debug_map_print_center_mark(float dx, float dy, int x, int y)
{
    debug_font_printf(debug_map_center_mark_text);
    x += (int)map_units_to_distance(-dx);
    y -= (int)map_units_to_distance(-dy);
    debug_map_center_cell_x = x - 24;
    debug_map_center_cell_y = y - 24;
    return 0;
}

int debug_map_print_cell(int id, int unused1, int unused2, int style)
{
    Formats formats = debug_map_cell_format_table;
    int room, stage, number;
    map_id_unpack(&stage, &room, id);
    number = (int)map_cell_get_file_number(stage, (void *)room);
    if (number) debug_font_printf(formats.line[style & 3], room, number);
    return 0;
}
