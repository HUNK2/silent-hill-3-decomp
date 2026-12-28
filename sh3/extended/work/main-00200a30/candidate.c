typedef struct Source Source;
typedef struct {
    char reserved[0x24];
    int (*position)(Source *, int);
} SourceOps;
struct Source {
    SourceOps *ops;
};

typedef struct {
    char reserved0, state;
    char reserved1[2];
    void *decoder;
    char reserved2[0x10];
    Source *sources[8];
    char reserved3[0x70];
    int offset;
} Context;

extern int D_00378210;
extern int D_00378214;
extern int FUN_001fc0d0(void *);
extern int FUN_001fcb20(void *);

void FUN_00200a30(Context *context)
{
    int count, i;

    if (FUN_001fc0d0(context->decoder) == 3) {
        count = FUN_001fcb20(context->decoder);
        D_00378210 = count;
        for (i = 0; i < count; i++) {
            Source *source = context->sources[i];

            D_00378214 = source->ops->position(source, 1);
            if (D_00378214 >= 64)
                break;
        }
        if (i == count) {
            context->offset = 0;
            context->state = 4;
        }
    }
}
