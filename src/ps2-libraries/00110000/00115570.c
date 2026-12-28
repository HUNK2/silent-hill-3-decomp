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

int _vsprintf_r(int handle, char *out, const char *format, void *arguments)
{
    FormatBuffer buffer;
    int count;
    buffer.flags = 0x208;
    buffer.handle = handle;
    buffer.remaining = 0x7fffffff;
    buffer.cursor = out;
    buffer.base = out;
    buffer.limit = 0x7fffffff;
    count = vfprintf(&buffer, format, arguments);
    *buffer.cursor = '\0';
    return count;
}








