/* Temporarily select the debug output callback for variadic formatting. */
typedef void (*Output)(int);
extern Output D_0034950c;
extern void deci2_buffer_put_char(int);
extern void kernel_format_print(const char *, const void *);

void kernel_tty_printf(const char *format, ...)
{
    Output previous = D_0034950c;
    D_0034950c = deci2_buffer_put_char;
    /* The EE ABI spills seven remaining register arguments before the stack area. */
    kernel_format_print(format, (char *)__builtin_next_arg(format) - 7 * sizeof(long long));
    D_0034950c = previous;
}
