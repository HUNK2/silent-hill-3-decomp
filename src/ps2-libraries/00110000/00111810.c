/* Submit a text segment followed by the one-byte terminator segment. */
typedef struct {
    const char *data;
    int length;
} Segment;
typedef struct {
    Segment *segments;
    int count;
    int total;
} Request;
typedef struct {
    Request request;
    unsigned int reserved;
    Segment segments[2];
} Work;
typedef struct {
    unsigned int reserved[2];
    void *output;
} Stream;

extern const char D_003bb7e0[];
extern int strlen(const char *);
extern int __sfvwrite(void *, Request *);

int _puts_r(Stream *stream, const char *text)
{
    Work work;
    int length = strlen(text);
    work.segments[0].data = text;
    work.segments[0].length = length;
    work.segments[1].data = D_003bb7e0;
    work.segments[1].length = 1;
    work.request.total = length + 1;
    work.request.segments = work.segments;
    work.request.count = 2;
    return __sfvwrite(stream->output, &work.request) ? -1 : 10;
}

