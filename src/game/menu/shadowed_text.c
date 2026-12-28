/* menu/shadowed_text: 0x002b9af0 to 0x002b9f10. The grouping is likely. */

#include "game/menu/shadowed_text.h"

/* Draws a UTF-16-style text string with an optional shadow pass.
 * Operands occupy eight-byte slots, as in a variable argument list.
 * Field names are inferred. */
typedef union {
    unsigned long long packed;
    int word;
    unsigned short *text;
} TextArg;
/* The callback returns an advanced argument cursor. This wrapper uses the allocator for the callback side effects. */
/* EE register save area. Remaining arguments occupy 8-byte slots. */
typedef const TextArg *(*Callback)(void *, unsigned short *, const TextArg *);

extern void *message_convert_text(void *);
extern void message_draw_string(unsigned short *, int, int);
extern void message_set_color(unsigned char, unsigned char, unsigned char, unsigned char);
extern void message_set_bottom_color(unsigned char, unsigned char, unsigned char);
extern void *message_get_entry(void *, int);
extern void message_use_small_font(void);
extern void message_use_normal_font(void);
extern const TextArg *message_draw_styled_args(void *context, unsigned short *buffer, const TextArg *args);
extern void memory_call_with_stack_buffer(int, Callback, const TextArg *);

static inline void setColor(int red, int green, int blue, int mode)
{
    message_set_color(red, green, blue, mode);
}
static inline void setSecondColor(int red, int green, int blue)
{
    message_set_bottom_color(red, green, blue);
}
void message_set_packed_color(unsigned long long packed)
{
    int blue = packed & 0xff;
    int green = (packed >> 8) & 0xff;
    int red = (packed >> 16) & 0xff;
    int mode = (packed >> 24) & 0xff;

    message_set_color(red, green, blue, mode);
    packed >>= 32;
    if (packed & 0xff000000ULL) {
        blue = packed & 0xff;
        green = (packed >> 8) & 0xff;
        red = (packed >> 16) & 0xff;
        message_set_bottom_color(red, green, blue);
    }
}

const TextArg *message_draw_styled_args(void *context, unsigned short *buffer, const TextArg *args)
{
    unsigned short *text;
    int x;
    int y;
    unsigned long long color;
    unsigned long long shadow;
    int start;
    int offset;
    int style;
    int extra;

    text = (++args - 1)->text;
    x = (++args - 1)->word;
    y = (++args - 1)->word;
    color = (++args - 1)->packed;
    shadow = (++args - 1)->packed;
    start = (++args - 1)->word;
    offset = (++args - 1)->word;
    style = (++args - 1)->word;
    extra = (++args - 1)->word;

    if (shadow != 0 || color != 0) {
        if (start != 0)
            message_use_small_font();
        /* A negative style omits its prefix character. */
        if (style >= 0 || extra != 0) {
            unsigned short *out = buffer + 2;
            while ((*out++ = *text++) != 0xffff)
                ;
            text = buffer + 2;
            if (style >= 0) {
                if (style > 0)
                    *--text = 0xfffc;
                else
                    *--text = 0xfffb;
            }
            if (extra != 0)
                *--text = 0xfffa;
        }
        if (shadow != 0) {
            int low;
            message_set_packed_color(shadow);
            low = offset < 0 ? offset : 0;
            message_draw_string(text, x + 0x100 - low, y + 0x100 - low);
        }
        if (color != 0) {
            int high;
            message_set_packed_color(color);
            high = offset > 0 ? offset : 0;
            message_draw_string(text, x + 0x100 - high, y + 0x100 - high);
        }
        message_use_normal_font();
    }
    return args;
}

void message_draw_styled(int count, ...)
{
    unsigned char *args = (unsigned char *)__builtin_next_arg(count) -
           (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
    memory_call_with_stack_buffer((count + 2) * 2, message_draw_styled_args, (const TextArg *)args);
}

void message_draw_styled_codes(const unsigned short *codes, int a1, int a2, int a3, int a4,
                  int a5, int a6, int a7, int a8)
{
    int count = 0;
    while (codes[count++] != 0xffff)
        ;
    message_draw_styled(count, codes, a1, a2, a3, a4, a5, a6, a7, a8);
}

void message_draw_styled_string(int a0, int a1, int a2, int a3, int t0, int t1, int t2, int t3, int s0) {
    message_draw_styled_codes((const unsigned short *)(message_convert_text((void *)a0)), a1, a2, a3, t0, t1, t2, t3, s0);
}

void message_draw_styled_entry(int a0, unsigned short a1, int a2, int a3, int t0, int t1, int t2, int t3, int s0, int s1) {
    message_draw_styled_codes((const unsigned short *)(message_get_entry((void *)a0, a1)), a2, a3, t0, t1, t2, t3, s0, s1);
}
