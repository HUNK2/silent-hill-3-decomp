/* Descriptor fields and status meanings are provisional. */
typedef struct Resource Resource;
typedef struct {
    unsigned char reserved[24];
    int status;
    int position;
} Record;
typedef struct {
    signed char tag, state;
    unsigned char reserved[30];
    int index;
    int count;
    Resource *file;
    int position;
    unsigned char other[8];
    Record records[16];
} Descriptor;

extern const char D_003c33f8[];
extern void FUN_002098a8(const char *, ...);
extern int FUN_001fd2f0(Resource *), FUN_001fd340(Resource *);

void FUN_00209c28(Descriptor *descriptor)
{
    Resource *file = descriptor->file;
    Record *record;
    int status;
    if (file == 0) {
        FUN_002098a8(D_003c33f8);
        return;
    }

    record = &descriptor->records[descriptor->index];
    status = FUN_001fd2f0(file);
    if (status == 4)
        descriptor->state = 3;
    else if (status == 2)
        record->position = FUN_001fd340(descriptor->file);
    else if (status == 3) {
        int position = descriptor->position;
        record->status = 2;
        record->position = position;
    }
}
