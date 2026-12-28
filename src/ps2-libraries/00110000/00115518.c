/* Provisional layout for the stack-backed formatter state. */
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

extern int D_0034c978;
extern int vfprintf(FormatBuffer *, const char *, void *);

int vsprintf(char *out, const char *format, void *arguments)
{
    FormatBuffer buffer;
    int count;
    buffer.remaining = 0x7fffffff;
    buffer.limit = 0x7fffffff;
    buffer.flags = 0x208;
    buffer.cursor = out;
    buffer.base = out;
    buffer.handle = D_0034c978;
    count = vfprintf(&buffer, format, arguments);
    *buffer.cursor = '\0';
    return count;
}




