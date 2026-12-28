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

int _sprintf_r(int handle, char *out, const char *format, ...)
{
    FormatBuffer buffer;
    int count;
    buffer.handle = handle;
    buffer.remaining = 0x7fffffff;
    buffer.cursor = out;
    buffer.base = out;
    buffer.flags = 0x208;
    buffer.limit = 0x7fffffff;
    /* The five optional integer argument slots are saved below the incoming stack pointer. */
    count = vfprintf(&buffer, format,
                        (void *)((unsigned)__builtin_next_arg(format) - 5 * 8));
    *buffer.cursor = '\0';
    return count;
}






