/* Formatter state uses the provisional layout of its nonvariadic sibling. */
typedef struct {
    char *cursor;
    int unknown;
    int remaining;
    short flags;
    short reserved;
    char *base;
    int limit;
    int padding[15];
    int handle;
} FormatBuffer;
extern int vfprintf(FormatBuffer *, const char *, void *);
extern int D_0034c978;

int sprintf(char *out, const char *format, ...)
{
    FormatBuffer buffer;
    int count;
    buffer.remaining = 0x7fffffff;
    buffer.limit = 0x7fffffff;
    buffer.flags = 0x208;
    buffer.cursor = out;
    buffer.base = out;
    buffer.handle = D_0034c978;
    /* The six optional integer argument slots are saved below the incoming stack pointer. */
    count = vfprintf(&buffer, format,
                        (void *)((unsigned)__builtin_next_arg(format) - 6 * 8));
    *buffer.cursor = '\0';
    return count;
}

