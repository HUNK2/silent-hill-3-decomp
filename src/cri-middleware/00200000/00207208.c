/* SH3_RODATA 0x003c2d80 */
/* Handle and descriptor field meanings are provisional. */
typedef struct Handle Handle;
typedef struct {
    signed char active, tag;
    signed char status;
    unsigned char reserved[25];
    int position;
    int unknown;
    int amount;
    int completed;
    Handle *handle;
} Descriptor;

extern void svm_lock(void), svm_unlock(void);
extern int srd_get_stat(Handle *);
extern void SRD_Destroy(Handle *);

void htci_update_handle(Descriptor *descriptor)
{
    if (descriptor->handle == 0)
        return;
    svm_lock();
    switch (srd_get_stat(descriptor->handle)) {
    case 9:
        descriptor->status = 3;
        SRD_Destroy(descriptor->handle);
        descriptor->handle = 0;
        break;
    case 3:
        descriptor->completed = descriptor->amount;
        descriptor->position += descriptor->amount;
        descriptor->status = 1;
        SRD_Destroy(descriptor->handle);
        descriptor->handle = 0;
        break;
    case 0:
        descriptor->status = 0;
        SRD_Destroy(descriptor->handle);
        descriptor->handle = 0;
        break;
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        break;
    }
    svm_unlock();
}
