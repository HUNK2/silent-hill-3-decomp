/* CRI SJ stream padding. Fills up to two free chunks with silent ADX frames. */
typedef struct {
    void *data;
    int size;
} Chunk;

typedef struct Stream Stream;
typedef struct {
    char reserved[0x18];
    void (*getChunk)(Stream *, int, int, Chunk *);
    void (*ungetChunk)(Stream *, int, Chunk *);
    void (*putChunk)(Stream *, int, Chunk *);
} StreamOps;

struct Stream {
    const StreamOps *ops;
};

typedef struct {
    char reserved[0x14];
    Stream *stream;
} Context;

extern void sj_split_chunk(const Chunk *, int, Chunk *, Chunk *);
extern void *memset(void *, int, unsigned int);

int adxt_insert_silence(Context *context, int channels, int samples)
{
    Stream *stream = context->stream;
    Chunk chunk;
    Chunk rest;
    int frameBytes;
    int request;
    int used;
    int first;

    if (stream == 0) {
        return 0;
    }
    frameBytes = channels * 18;
    request = samples / 32 * frameBytes;
    stream->ops->getChunk(stream, 0, request, &chunk);
    used = chunk.size / frameBytes * frameBytes;
    first = used;
    memset(chunk.data, 0, used);
    sj_split_chunk(&chunk, used, &chunk, &rest);
    stream->ops->putChunk(stream, 1, &chunk);
    stream->ops->ungetChunk(stream, 0, &rest);
    stream->ops->getChunk(stream, 0, request - first, &chunk);
    used = chunk.size / frameBytes * frameBytes;
    memset(chunk.data, 0, used);
    sj_split_chunk(&chunk, used, &chunk, &rest);
    stream->ops->putChunk(stream, 1, &chunk);
    stream->ops->ungetChunk(stream, 0, &rest);
    return (first + used) / frameBytes * 32;
}
