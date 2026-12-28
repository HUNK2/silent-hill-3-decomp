/* debug/debug_print: 0x001dbb80 to 0x001dbe90. The grouping is likely. */

#include "game/debug/debug_print.h"

extern void debug_printf(const char *, char *);
extern void memcpy(char *, const char *, int);
extern int vsprintf(char *, int, int);
extern int debug_font_line_start_x;
extern int debug_font_cursor_x;
extern int debug_font_cursor_y;
extern int debug_font_char_width;
extern int debug_font_line_height;
extern int debug_font_tab_columns;
extern char debug_font_overflow_format_text[];
extern int debug_font_is_enabled;

int debug_font_copy_segment(const char *a0, const char *a1) {
    int len = a0 - a1;
    char buf[0x80];
    if (len > 0) {
        if ((unsigned int)len >= 0x80) {
            len = 0x7f;
        }
        memcpy(buf, a1, len);
        buf[len] = 0;
    } else {
        len = 0;
    }
    return len;
}

void debug_font_draw_string(unsigned address) {
    const char *start = (const char *)address;
    register const char *str = (const char *)address;
    while (*str != '\0') {
        switch (*str) {
        case 0x0a:
            debug_font_copy_segment(str, start);
            start = str + 1;
            debug_font_cursor_x = debug_font_line_start_x;
            debug_font_cursor_y += debug_font_line_height;
            break;
        case 0x09: {
            int n = debug_font_copy_segment(str, start);
            start = str + 1;
            debug_font_cursor_x += debug_font_char_width * n;
            debug_font_cursor_x += debug_font_char_width * debug_font_tab_columns;
            break;
        }
        case 0x0d:
            debug_font_copy_segment(str, start);
            start = str + 1;
            debug_font_cursor_x = debug_font_line_start_x;
            break;
        case 0x08: {
            int n = debug_font_copy_segment(str, start);
            start = str + 1;
            debug_font_cursor_x += debug_font_char_width * n;
            debug_font_cursor_x -= debug_font_char_width;
            break;
        }
        }
        str++;
    }
    debug_font_copy_segment(str, start);
}

int debug_font_set_enabled(int x) { int y=debug_font_is_enabled; if (x>=0) debug_font_is_enabled=x; return y; }

void debug_font_puts(int arg0)
{
    int value0;

    value0 = debug_font_is_enabled;
    if (value0 != 0) {
        debug_font_draw_string(arg0);
    }
}

int dbfntvsnprintf(void (*arg0)(char *), char *arg1, int arg2, int arg3, int arg4) {
    int len = vsprintf(arg1, arg3, arg4);
    if (len >= arg2) {
        debug_printf(debug_font_overflow_format_text, arg1);
        for (;;) {
        }
    }
    arg0(arg1);
    return len;
}

int debug_font_vprintf(int arg0,int arg1)
{
    int lVar1;
    int uVar2;
    unsigned char auStack_200 [512];

    lVar1 = debug_font_set_enabled(-1);
    if (lVar1 != 0) {
        uVar2 = dbfntvsnprintf((void (*)(char *))debug_font_puts,(char *)auStack_200,0x200,arg0,arg1);
    }
    else {
        uVar2 = 0;
    }
    return uVar2;
}

int debug_font_printf(const char *format, ...)
{
    unsigned char *args = (unsigned char *)__builtin_next_arg(format) -
           (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
    return debug_font_vprintf((int)format, (int)args);
}
