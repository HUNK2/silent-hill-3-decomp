/* file/fsmfar: 0x00151510 to 0x001523c0. The grouping is well supported. */

#include "game/file/fsmfar.h"
#include "game/file/adxf_file_device.h"
#include "game/unknown/string_utils.h"

/* Initializing a fixed-length slot pool. Member names inferred. */
typedef struct { int adxf_id, generation, start, size; } Slot;
/* Open a source and initialize its reader. The trailing decoder state is opaque. */
typedef struct {
    int handle, position, end;
    char path[256];
    unsigned char decoder[0x34];
} Reader;
/* Compute the generated record key from its slot and generation. */
typedef struct { int adxf_id, generation, spare[2]; } Record;
typedef struct Handle {
    int adxf_id;
    int generation;
    int start;
    int size;
} Handle;
typedef struct {
    char reserved[0x20];
    long long length;
} Output;
struct Info15 {
    char pad0[0x20];
    long size;
};

extern void debug_printf(const char *, ...);
extern int fsmfar_archive_open(Reader *reader, const char *path);
extern int fsmfar_archive_read(Reader *reader, void *out, int bytes);
static unsigned fsmfar_highest_bit(unsigned value);
static int fsmfar_file_get_id(const Record *entry);
static Record *fsmfar_file_get_by_id(unsigned index);
extern Record *fsmfar_file_alloc(int wait);
static int fsmfar_file_get_device_fd(const Record *entry, int key);
extern void *famfar_init(void *,int);
extern int famfar_read_header_options(void *, void *, const char *, const void *);
extern int famfar_add_archive_entries(void *, void *);
extern int famfar_sort_entries(void *);
extern int famfar_lookup_path(void *, char *, char *, int, int *, int *);
extern int famfar_get_usage(void *, int, int, int *);
extern int thread_import_create_sema(unsigned int,int,int);
extern void thread_import_delete_sema(int);
extern int thread_import_signal_sema(int);
extern int thread_import_wait_sema(int);
extern int thread_import_poll_sema(int);
extern int adxf_file_open(const char *, int, int);
extern int fsmfar_table_semaphore;
extern int fsmfar_free_file_semaphore;
extern int fsmfar_famfar_work_alt;
extern char fsmfar_semaphore_failed_text[];
extern char fsmfar_already_initialised_text[];
extern const char fsmfar_report_heading_text[];
extern const char fsmfar_report_total_size_text[];
extern const char fsmfar_report_name_size_text[];
extern const char fsmfar_report_entry_size_text[];
extern const char fsmfar_report_rule_text[];
extern const char fsmfar_report_free_size_text[];
extern const char fsmfar_report_entry_count_text[];
extern const char fsmfar_report_end_text[];
extern const char fsmfar_already_closed_text[];
extern char fsmfar_no_free_file_text[];
extern const char fsmfar_read_invalid_file_text[];
extern const char fsmfar_write_invalid_file_text[];
extern const char fsmfar_lseek_invalid_file_text[];
extern const char fsmfar_close_invalid_file_text[];
extern const char fsmfar_fstat_invalid_file_text[];

static unsigned fsmfar_highest_bit(unsigned value)
{
    unsigned bits = value;
    while (bits != 0) {
        value = bits;
        bits &= bits - 1;
    }
    return value;
}

static int fsmfar_file_get_id(const Record *entry)
{
    extern unsigned fsmfar_file_slot_count;
    extern Record *fsmfar_file_slots;
    int distance = (int)((unsigned)entry - (unsigned)fsmfar_file_slots);
    int slot = distance / (int)sizeof(*entry);
    unsigned stride = fsmfar_highest_bit(fsmfar_file_slot_count - 1) << 1;
    slot += (int)((unsigned)entry->generation * stride);
    return slot;
}

static Record *fsmfar_file_get_by_id(unsigned index)
{
    extern unsigned fsmfar_file_slot_count;
    extern Record *fsmfar_file_slots;
    unsigned mask = (fsmfar_highest_bit(fsmfar_file_slot_count - 1) << 1) - 1;
    index &= mask;
    return &fsmfar_file_slots[index];
}

static int fsmfar_file_get_device_fd(const Record *entry, int key)
{
    if (fsmfar_file_get_id(entry) != key)
        return -1;
    if (entry->adxf_id < 0)
        return -1;
    return entry->adxf_id;
}

int fsmfar_read(int key, void *out, int bytes)
{
    extern const char fsmfar_location_format_text[];
    extern const char fsmfar_source_file_name_text[];
    extern int debug_printf(const char *, ...);
    Record *record = fsmfar_file_get_by_id(key);
    key = fsmfar_file_get_device_fd(record, key);
    if (key < 0) {
        debug_printf(fsmfar_location_format_text, fsmfar_source_file_name_text, 458);
        debug_printf(fsmfar_read_invalid_file_text);
        return -1;
    }
    if (record->spare[1] >= 0) {
        int length = record->spare[1];
        int start = record->spare[0];
        int position = adxf_file_seek(key, 0, 1);
        if (start + length < position + bytes)
            bytes = start + length - position;
    }
    return adxf_file_read(key, out, bytes);
}

int fsmfar_write(int key, int mode, int flags)
{
    extern const char fsmfar_location_format_text[];
    extern const char fsmfar_source_file_name_text[];
    Record *record = fsmfar_file_get_by_id(key);
    key = fsmfar_file_get_device_fd(record, key);
    if (key < 0) {
        debug_printf(fsmfar_location_format_text, fsmfar_source_file_name_text, 484);
        debug_printf(fsmfar_write_invalid_file_text);
        return -1;
    }
    if (record->spare[1] >= 0)
        return -1;
    return adxf_file_write(key, mode, flags);
}

int fsmfar_lseek(int key, int offset, int origin)
{
    extern const char fsmfar_location_format_text[];
    extern const char fsmfar_source_file_name_text[];
    Record *record = fsmfar_file_get_by_id(key);
    int base;
    int length;
    key = fsmfar_file_get_device_fd(record, key);
    if (key < 0) {
        debug_printf(fsmfar_location_format_text, fsmfar_source_file_name_text, 508);
        debug_printf(fsmfar_lseek_invalid_file_text);
        return -1;
    }
    length = record->spare[1];
    if (length < 0) {
        base = 0;
    } else {
        base = record->spare[0];
        switch (origin) {
        case 0:
            offset += base;
            break;
        case 1:
            break;
        case 2:
            origin = 0;
            offset += base + length;
            break;
        }
    }
    return adxf_file_seek(key, offset, origin) - base;
}

int fsmfar_close(int key)
{
    extern const char fsmfar_location_format_text[];
    extern const char fsmfar_source_file_name_text[];
    Record *record = fsmfar_file_get_by_id(key);
    int result;
    key = fsmfar_file_get_device_fd(record, key);
    if (key < 0) {
        debug_printf(fsmfar_location_format_text, fsmfar_source_file_name_text, 543);
        debug_printf(fsmfar_close_invalid_file_text);
        return -1;
    }
    result = adxf_file_close(key);
    fsmfar_file_free((int *)record);
    return result;
}

int fsmfar_fstat(int key, Output *out)
{
    extern const char fsmfar_location_format_text[];
    extern const char fsmfar_source_file_name_text[];
    Record *record;
    if (!out)
        return -1;
    record = fsmfar_file_get_by_id(key);
    key = fsmfar_file_get_device_fd(record, key);
    if (key < 0) {
        debug_printf(fsmfar_location_format_text, fsmfar_source_file_name_text, 564);
        debug_printf(fsmfar_fstat_invalid_file_text);
        return -1;
    }
    if (record->spare[1] >= 0) {
        out->length = record->spare[1];
    } else {
        int position = adxf_file_seek(key, 0, 1);
        out->length = adxf_file_seek(key, 0, 2);
        adxf_file_seek(key, position, 0);
    }
    return 0;
}

void fsmfar_lock(void)
{
    int value0;

    value0 = fsmfar_table_semaphore;
    thread_import_wait_sema(value0);
}

void fsmfar_unlock(void)
{
    int value0;

    value0 = fsmfar_table_semaphore;
    thread_import_signal_sema(value0);
}

int fsmfar_init(void *mem, unsigned length, unsigned slots)
{
    extern int fsmfar_file_slot_count;
    extern void *fsmfar_famfar_work;
    extern Slot *fsmfar_file_slots;
    extern char fsmfar_location_format_text[];
    extern char fsmfar_source_file_name_text[];
    extern void debug_printf(char *,...);
    int size=length;
    int count=slots;
    char *buf=mem;
    int lock;
    int result = -1;
    if (fsmfar_table_semaphore < 0) {
        lock = thread_import_create_sema(1, 1, 0);
        if (lock < 0) {
            debug_printf(fsmfar_location_format_text,fsmfar_source_file_name_text,87);
            debug_printf(fsmfar_semaphore_failed_text);
            return result;
        }
        result = thread_import_create_sema(count, count, 0);
        if (result < 0) {
            debug_printf(fsmfar_location_format_text,fsmfar_source_file_name_text,94);
            debug_printf(fsmfar_semaphore_failed_text);
            thread_import_delete_sema(lock);
            result = -1;
            goto done;
        }
        {
            size -= count * sizeof(Slot);
            fsmfar_famfar_work = famfar_init(buf, size);
            fsmfar_table_semaphore = lock;
            fsmfar_free_file_semaphore = result;
            fsmfar_file_slots = (Slot *)(buf + size);
            for (result = 0; result < count; ++result) {
                Slot *s = &fsmfar_file_slots[result];
                s->adxf_id = -1;
                s->generation = 0;
                s->start = 0;
                s->size = 0;
            }
            fsmfar_file_slot_count = count;
            result = 0;
        }
    } else {
        debug_printf(fsmfar_location_format_text,fsmfar_source_file_name_text,119);
        debug_printf(fsmfar_already_initialised_text);
    }
done:
    return result;
}

int fsmfar_archive_open(Reader *reader, const char *path)
{
    int handle = -1;
    if (fsmfar_table_semaphore >= 0) {
        handle = adxf_file_open(path, 0, 0);
        if (handle < 0)
            return handle;
        reader->handle = handle;
        reader->position = 0;
        reader->end = 0;
        string_copy_limited(reader->path, path, sizeof(reader->path));
        handle = 0;
    }
    return handle;
}

int fsmfar_archive_read(Reader *reader, void *out, int bytes)
{
    extern void *fsmfar_famfar_work;
    int handle, end, position, result;
    position = reader->position;
    handle = reader->handle;
    end = reader->end;
    if (position == 0) {
        end = adxf_file_seek(handle, 0, 2);
        adxf_file_seek(handle, 0, 0);
        reader->end = end;
    }
    result = 0;
    if (position < end) {
        adxf_file_seek(handle, position, 0);
        result = end - position;
    }
    if (result > 0) {
        result = adxf_file_read(handle, out, bytes);
        if (result >= 0) {
            if (position == 0) {
                fsmfar_lock();
                famfar_read_header_options(fsmfar_famfar_work, reader->decoder, reader->path, out);
                fsmfar_unlock();
            }
            position += bytes;
            reader->position = position;
            result = end - position;
        }
    }
    return result;
}

int fsmfar_archive_add_entries(int arg0)
{
    extern int fsmfar_famfar_work;
    int iVar1;

    fsmfar_lock();
    iVar1 = famfar_add_archive_entries((void *)fsmfar_famfar_work, (void *)(arg0 + 0x10c));
    fsmfar_unlock();
    *(int *)(arg0 + 4) = *(int *)(arg0 + 4) + iVar1;
    return *(int *)(arg0 + 8) - *(int *)(arg0 + 4);
}

int fsmfar_archive_close(unsigned char * object0)
{
    int value0;

    value0 = *(int *)(object0);
    adxf_file_close(value0);
    return 0;
}

int fsmfar_sort_entries(void)
{
    extern int fsmfar_famfar_work;
    int value2;
    int result3;

    fsmfar_lock();
    value2 = fsmfar_famfar_work;
    result3 = famfar_sort_entries((void *)value2);
    fsmfar_unlock();
    return result3;
}

/* No return statement, yet FUN_001550d0 tests the result: it gets
 * whatever the last call left behind. */
int fsmfar_load_archive(const char *a0, void *a1, int a2) {
    char buf[0x140];
    if (fsmfar_archive_open((Reader *)buf, a0) >= 0) {
        do {
            fsmfar_archive_read((Reader *)buf, a1, a2);
        } while (fsmfar_archive_add_entries((int)buf) > 0);
        fsmfar_archive_close((unsigned char *)buf);
    }
}

int fsMfArReport(void) {
    extern int fsmfar_famfar_work;
    int a, b, c, d, e;
    famfar_get_usage((void *)fsmfar_famfar_work, 0, 0, &a);
    famfar_get_usage((void *)fsmfar_famfar_work, 1, 0, &b);
    famfar_get_usage((void *)fsmfar_famfar_work, 2, 0, &c);
    famfar_get_usage((void *)fsmfar_famfar_work, 3, 0, &d);
    e = (a - b) - c;
    debug_printf(fsmfar_report_heading_text);
    debug_printf(fsmfar_report_total_size_text, a, a);
    debug_printf(fsmfar_report_name_size_text, b, b);
    debug_printf(fsmfar_report_entry_size_text, c, c);
    debug_printf(fsmfar_report_rule_text);
    debug_printf(fsmfar_report_free_size_text, e, e);
    debug_printf(fsmfar_report_entry_count_text, d);
    debug_printf(fsmfar_report_end_text);
    return 0;
}

Record *fsmfar_file_alloc(int wait)
{
    extern Record *fsmfar_file_slots;
    extern int fsmfar_file_slot_count;
    Record *result = 0;
    int (*acquire)(int);
    if (wait != 0)
        acquire = thread_import_wait_sema;
    else
        acquire = thread_import_poll_sema;
    if (0 <= acquire(fsmfar_free_file_semaphore)) {
        int freeRecord = -1;
        int i;
        unsigned offset;
        Record *table;

        fsmfar_lock();
        i = 0;
        table = fsmfar_file_slots;
        offset = 0;

        goto check;
    scan:
        {
            Record *entry = (Record *)((unsigned char *)table + offset);
            if (entry->adxf_id == freeRecord) {
                result = &table[i];
                result->adxf_id = -2;
                goto done;
            }
            offset += sizeof(*table);
        }
        ++i;
    check:
        if (i < fsmfar_file_slot_count)
            goto scan;
    done:
        fsmfar_unlock();
    }
    return result;
}

int fsmfar_file_free(int *arg0)
{
    extern const char fsmfar_location_format_text[];
    extern const char fsmfar_source_file_name_text[];
    extern int debug_printf(const char *, ...);
    int lVar1;

    fsmfar_lock();
    lVar1 = *arg0;
    if (lVar1 != -1) {
        *arg0 = -1;
    }
    else {
        debug_printf(fsmfar_location_format_text,fsmfar_source_file_name_text,0x15b);
        debug_printf(fsmfar_already_closed_text);
    }
    fsmfar_unlock();
    if (lVar1 != -1) {
        thread_import_signal_sema(fsmfar_free_file_semaphore);
    }
    return lVar1;
}

int fsmfar_open(char *a0, int a1, int a2) {
    extern char fsmfar_location_format_text[];
    extern char fsmfar_source_file_name_text[];
    extern int fsmfar_famfar_work;
    extern void debug_printf(char *, ...);
    char path[0x200];
    int start;
    int size;
    int fd;
    Handle *h;
    int pos;
    h = (Handle *)fsmfar_file_alloc((a1 & 0x40000) != 0);
    if (h == 0) {
        debug_printf(fsmfar_location_format_text, fsmfar_source_file_name_text, 0x171);
        debug_printf(fsmfar_no_free_file_text);
        return -0xfa018;
    }
    fsmfar_lock();
    famfar_lookup_path((void *)fsmfar_famfar_work, a0, path, 0x200, &start, &size);
    fsmfar_unlock();
    if (string_find_char(path, 0x25) < 0) {
        fd = adxf_file_open(path, a1, a2);
    } else {
        fd = -2;
    }
    if (fd < 0) {
        fsmfar_file_free((int *)h);
        return fd;
    }
    if (size < 0) {
        if ((a1 & 3) == 0) {
            pos = adxf_file_seek(fd, 0, 1);
            size = adxf_file_seek(fd, 0, 2);
            adxf_file_seek(fd, pos, 0);
        }
        start = -1;
    }
    if (start >= 0) {
        adxf_file_seek(fd, start, 0);
    } else {
        start = 0;
        if ((a1 & 3) != 0) {
            size = -1;
        }
    }
    h->adxf_id = fd;
    h->generation++;
    h->start = start;
    h->size = size;
    return fsmfar_file_get_id((const Record *)h);
}

int fsmfar_stat(char *a0, struct Info15 *a1) {
    char path[0x200];
    int size;
    int err;
    int ret;
    int fd;
    int r;
    if (a1 == 0) {
        return -1;
    }
    fsmfar_lock();
    r = famfar_lookup_path((void *)fsmfar_famfar_work_alt, a0, path, 0x200, &err, &size);
    fsmfar_unlock();
    ret = 0;
    if (r < 0) {
        if (string_find_char(path, 0x25) < 0) {
            fd = adxf_file_open(path, 0x40000, 0);
        } else {
            fd = -2;
        }
        if (fd < 0) {
            ret = fd;
        } else {
            size = adxf_file_seek(fd, 0, 2);
            adxf_file_close(fd);
        }
    }
    if (ret == 0) {
        if (r == 0 && err < 0) {
            ret = -2;
        } else {
            a1->size = size;
        }
    }
    return ret;
}
