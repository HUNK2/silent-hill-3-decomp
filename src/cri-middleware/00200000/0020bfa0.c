/* Descriptor fields and callback parameter types are provisional. */
typedef struct {
    int reserved[3];
    int value;
    int other[3];
    void (*callback)(void *, int);
    void *context;
} Descriptor;

int sj_mem_get_num_data(Descriptor *descriptor, int mode)
{
    if (mode == 1)
        return descriptor->value;
    if (mode != 0 && descriptor->callback != 0)
        descriptor->callback(descriptor->context, -3);
    return 0;
}
