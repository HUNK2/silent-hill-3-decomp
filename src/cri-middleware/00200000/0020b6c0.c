/* Update the selected object's entries, recording the completed operation. */
typedef struct {
    unsigned char opaque0[0x10];
    int entries[5];
    unsigned char opaque1[2];
    signed char entryCount;
    unsigned char opaque2[0x21];
    unsigned char mode, updated;
} Context;

extern void dtr_stop(int);

void ps2rna_set_transfer_switch(Context *context, int mode)
{
    int i, count;

    context->mode = mode;
    count = context->entryCount;
    if (mode == 1)
        return;
    for (i = 0; i < count; i++) {
        dtr_stop(context->entries[i]);
        context->updated = 1;
        context->mode = 0;
    }
}
