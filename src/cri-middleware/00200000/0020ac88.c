/* Field names and the ignored argument are inferred from the update order. */
typedef struct {
    signed char used;
    char unknown[31];
    void *id;
    signed char on;
    signed char oldOn;
    signed char count;
    signed char oldCount;
    int value;
    int oldValue;
    int index;
    int oldIndex;
    int data[2];
    int oldData[2];
    char unknown2[2];
    signed char oldMode;
    signed char mode;
    char unknown3[12];
} Slot;

typedef struct {
    short code;
    void *id;
    int value;
    int arg;
} Change;

typedef struct {
    int count;
    int reserved[3];
    Change change[128];
} Buffer;

extern Slot D_00380d40[];
extern int D_0037d960[];

void ps2rna_dtx_make_commands(int unused, Buffer *out)
{
    int i;
    int j;
    int n = 0;
    Change *changes = out->change;

    for (i = 0; i < 16; i++) {
        Slot *slot = &D_00380d40[i];

        if (slot->used != 1) {
            continue;
        }
        if (n == 128) {
            goto finish;
        }
        if (slot->mode != slot->oldMode) {
            changes[n].code = 8;
            changes[n].id = slot->id;
            changes[n].value = slot->mode;
            n++;
            slot->oldMode = slot->mode;
        }
        if (n == 128) {
            goto finish;
        }
        if (slot->on == 0 && slot->oldOn == 1) {
            changes[n].code = 2;
            changes[n].id = slot->id;
            changes[n].value = slot->on;
            n++;
            slot->oldOn = slot->on;
        }
        if (n == 128) {
            goto finish;
        }
        if (slot->count != slot->oldCount) {
            changes[n].code = 3;
            changes[n].id = slot->id;
            changes[n].value = slot->count;
            n++;
            slot->oldCount = slot->count;
        }
        if (n == 128) {
            goto finish;
        }
        if (slot->value != slot->oldValue) {
            changes[n].code = 4;
            changes[n].id = slot->id;
            changes[n].value = slot->value;
            n++;
            slot->oldValue = slot->value;
        }
        if (n == 128) {
            goto finish;
        }
        if (slot->index != slot->oldIndex) {
            changes[n].code = 5;
            changes[n].id = slot->id;
            changes[n].arg = D_0037d960[-slot->index];
            changes[n].value = 0;
            n++;
            slot->oldIndex = slot->index;
        }
        if (n == 128) {
            goto finish;
        }
        if (n == 127) {
            goto finish;
        }
        for (j = 0; j < slot->count; j++) {
            if (slot->data[j] != slot->oldData[j]) {
                changes[n].code = 9;
                changes[n].id = slot->id;
                changes[n].value = j;
                changes[n].arg = slot->data[j];
                n++;
                slot->oldData[j] = slot->data[j];
            }
        }
        if (n == 128) {
            goto finish;
        }
        if (slot->on == 1 && slot->oldOn == 0) {
            changes[n].code = 2;
            changes[n].id = slot->id;
            changes[n].value = slot->on;
            n++;
            slot->oldOn = slot->on;
        }
        if (n == 128) {
            goto finish;
        }
    }
finish:
    out->count = n;
}
