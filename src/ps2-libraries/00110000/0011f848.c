/* The table contains a descriptor for each packed field. */
typedef struct {
    int type;
    int width;
    int offset;
    int bit;
} Field;
typedef struct {
    unsigned char reserved[0x10];
    Field fields[50];
} Table;
extern Table D_003cff40[];

int pad_get_button_value(int table, const unsigned char *buffer, int item)
{
    Field field = D_003cff40[table].fields[item];
    unsigned char value;

    if (field.type != 0) {
        switch (field.width) {
        case 1:
            if ((buffer[field.offset] >> field.bit) & 1)
                return 0;
            return 1;
        case 8:
            value = buffer[field.offset] >> field.bit;
            if (field.bit)
                value |= buffer[++field.offset] << (field.width - field.bit);
            return value;
        default:
            return -1;
        }
    }
    return -1;
}
