/* cutscene/demo_file: 0x0019c2d0 to 0x0019c620. The grouping is well supported. */

#include "game/cutscene/demo_file.h"
#include "game/sound/adx_file.h"

typedef struct {
    const char *name;
    int value;
} Entry;

extern void debug_printf(const char *);
extern void memset(void *, int, int);
extern void puts(void *, ...);
extern int strcmp(const char *, const char *);
extern const char *strrchr(const char *, int);
static int cutscene_file_find_free_slot(void);
extern int adx_file_close(int, unsigned, unsigned);
extern Entry cutscene_file_partition_table[];
extern char cutscene_file_slots_full_text;
extern const char cutscene_file_read_size_text[];
extern unsigned char cutscene_file_slots[];
extern char cutscene_file_slots_alt[];
extern int cutscene_file_handles_alt[];

/* Signature and global addresses provisional. */ void cutscene_file_clear_unread_word(void) { *(int *)0x1d8c52c = 0; }

int cutscene_file_find_number(const char *path)
{
    const char *name;
    int i;
    int offset;

    name = strrchr(path, '/');
    if (!name)
        name = path;
    else
        ++name;
    i = 0;
    offset = 0;
    goto test;
lookup:
    {
        Entry *entry = (Entry *)((unsigned char *)cutscene_file_partition_table + offset);
        if (strcmp(name, entry->name) == 0)
            return cutscene_file_partition_table[i].value;
    }
    offset += sizeof(Entry);
    ++i;
test:
    if (i == 0)
        goto lookup;
    return 0;
}

int cutscene_file_load_partition(int arg0)
{
    int result0;

    result0 = cutscene_file_find_number((const char *)arg0);
    adx_partition_change_wait(result0);
    return 0;
}

void cutscene_file_clear_slots(void)
{
    memset(cutscene_file_slots, 0, 0x14b8);
}

static int cutscene_file_find_free_slot(void)
{
    int iVar1;
    int iVar2;

    iVar1 = 1;
    iVar2 = 0x138;
    do {
        if (*(signed char *)((int)cutscene_file_slots + iVar2) == '\0') {
            return iVar1;
        }
        iVar1 = iVar1 + 1;
        iVar2 = iVar2 + 0x138;
    } while (iVar1 < 0x11);
    return -1;
}

int cutscene_file_open(unsigned int a0, int unused2) {
    unsigned int id;
    int idx;

    if ((unsigned long long)a0 < 10000ULL) {
        id = a0;
    } else {
        a0 = cutscene_file_load_partition(a0);
        id = a0;
    }
    idx = cutscene_file_find_free_slot();
    if (idx == -1) {
        puts(&cutscene_file_slots_full_text);
        return 0;
    }
    cutscene_file_slots_alt[idx * 0x138] = 1;
    cutscene_file_handles_alt[idx] = adx_file_open(id, 1);
    return idx;
}

void cutscene_file_close(int arg0)
{
    extern unsigned char cutscene_file_handles[];
    int value0;

    *(signed char *)((cutscene_file_slots + ((unsigned)arg0 * 0x138))) = 0;
    value0 = *(int *)((cutscene_file_handles + ((unsigned)arg0 * 4)));
    adx_file_close(value0, ((unsigned)arg0 * 0x28), ((unsigned)arg0 * 4));
}

unsigned int demo_file_read(void *destination, unsigned int bytes, int index)
{
    extern unsigned int cutscene_file_handles[];
    if (bytes & 0x7ff)
        debug_printf(cutscene_file_read_size_text);
    bytes = (bytes + 0x7ff) >> 11;
    return adx_file_read(cutscene_file_handles[index], bytes, destination) << 11;
}

int cutscene_file_seek(int id, int offset, int mode)
{
    extern int cutscene_file_handles[];
    int *slot = &cutscene_file_handles[id];
    int sector;
    if (mode == 2)
        sector = (offset + 2047) / 2048;
    else
        sector = offset / 2048;
    return (int)((unsigned)adx_file_seek(*slot, sector, mode) << 11);
}

int demo_file_is_read_done(int arg0)
{
    extern unsigned char cutscene_file_handles[];
    int value0;

    value0 = *(int *)((cutscene_file_handles + ((unsigned)arg0 << 2)));
    return adx_file_is_read_done(value0, 0);
}
