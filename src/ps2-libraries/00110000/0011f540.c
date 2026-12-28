typedef struct { int flag, span, row, column; } Field;
typedef struct {
    int active;
    int ready;
    unsigned char reserved[8];
    Field fields[50];
} Slot;
typedef struct {
    unsigned char reserved0[2];
    unsigned char length;
    unsigned char reserved3;
    unsigned int valid;
    unsigned char reserved1[0x14];
    unsigned char data[1];
} Record;
extern Slot D_003cff40[];
extern int pad_update_dep_number(int);
extern Record *pad_get_latest_buffer(int);
extern void *memcpy(void *, const void *, unsigned);
extern int pad_build_button_layout(const unsigned char *, Field *);

int scePad2Read(int index, void *output)
{
    Record *record;
    if (!D_003cff40[index].active)
        return -1;
    if (!D_003cff40[index].ready && pad_update_dep_number(index) < 0)
        return -1;

    record = pad_get_latest_buffer(index);
    if (record->length) {
        const unsigned char *data = record->data;
        if (data) {
            memcpy(output, data, record->length);
            pad_build_button_layout(record->data + record->length, D_003cff40[index].fields);
        }
    }
    if (!record->valid)
        return -1;
    return record->length;
}


