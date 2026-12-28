typedef struct {
    char reserved0[0x14];
    int length;
    char reserved1[0x18];
    int position;
} Context;

void adxstm_set_end_sector(Context *context, int position)
{
    if (position >= 0) {
        context->position = position;
    } else {
        int length = context->length;
        int sectors = length / 2048;
        context->position = sectors;
        if (length - sectors * 2048 > 0)
            context->position = sectors + 1;
    }
}
