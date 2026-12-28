typedef struct {
    int first;
    int reserved0[4];
    int start;
    int reserved1;
    int steps, offset;
} Section;

typedef struct {
    int reserved0[2];
    int context;
    int reserved1[15];
    Section section;
} Object;

extern void adxdec_entry_stereo(int, int, int, int, int);
extern void adxdec_start(int);

void adxb_start_adx_stereo(Object *object, int size)
{
    Section *section = &object->section;
    int context = object->context;
    int start = section->start + section->offset * 2;
    adxdec_entry_stereo(context, section->first, size * 2, start,
        start + section->steps * 2);
    adxdec_start(context);
}
