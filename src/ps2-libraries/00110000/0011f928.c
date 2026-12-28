
typedef struct {
    unsigned int unknown;
    int active;
    int id;
    unsigned char reserved[0x324];
} Entry;

extern Entry D_003cff40[];
extern int sceDbcGetDepNumber(int);

int pad_update_dep_number(int index)
{
    int id = sceDbcGetDepNumber(index);
    if (id < 0)
        return id;
    D_003cff40[index].id = id;
    D_003cff40[index].active = 1;
    return id;
}

