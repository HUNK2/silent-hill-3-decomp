/* file/adxf_file_device: 0x00281e60 to 0x002834e0. The grouping is well supported. */

#include "game/file/adxf_file_device.h"
#include "game/file/fsserve.h"
#include "game/file/fswrappedsif.h"
#include "game/main/thread_control_import.h"
#include "game/sound/adx_thread_wrapper.h"

typedef struct Item Item;
typedef struct Pool Pool;

typedef struct { int pad[3]; void (*close)(Item *); } Ops;
/* --O0 matches stack arguments, separate address arithmetic and unscheduled calls.
   Provisional pool with 2048-byte blocks. */
/* The lookup table uses 48-byte records and a generation counter.
   Field roles follow the open, seek and stat helpers. */
struct Item {
    int index;
    Ops *ops;
    char reserved08[0x4];
    int semaphore;
    unsigned int generation;
    int nonblocking;
    int size;
    int device;
    int position;
    int reserved;
    unsigned char *buffer;
    int sector;
};
struct Pool {
    int uses_mt;
    int table_semaphore;
    int free_file_semaphore;
    int file_count;
    int id_index_bits;
    Item *files;
};
/* --O0 from the unscheduled calls and argument spills. File descriptor layout is provisional.
   The original assumes valid paths of sufficient length for suffix checks and a 256-byte buffer. */
typedef struct {
    int id;
    void *ops;
    int fd, work[2], async, size;
    void *file;
    int offset, index, state, sector;
} Handle;
typedef struct { int a,b,c; } S;
typedef struct {
    int fields[8];
    long long size;
    int blockSize, reserved;
    long long blocks;
} Info;
typedef struct Entry Entry;
typedef int (*Operation)();
struct Entry { int id; Operation *ops; };
typedef struct { int fields[10]; char *scratch; int index; } Handle_282e80;

extern void InvalidDCache(void *, void *);
extern void *memcpy(void *, const void *, unsigned);
extern char *strcat(char *, char *);
extern char *strcpy(char *, char *);
extern int strncmp(char *, char *, unsigned);
extern int fswrappedsif_open_file(char *, int, int);
extern int fswrappedsif_fstat(int, void *);
extern int adx_mt_file_read(int, int, unsigned char *);
extern Handle *adxf_file_alloc(int);
extern int adxf_file_lock(Item *file, int id);
extern Item *adxf_file_find(int id);
extern int adxf_file_mt_read_in_sector(Item *file, unsigned char *dst, int start, int end);
extern int adxf_file_mt_read_unbuffered(Handle_282e80 *p,unsigned char *dst,int start,int end);
extern int adxf_file_mt_read_sectors(Item *file, unsigned char *dst, int start, int end);
extern char adxf_file_sif_operations[];
extern char adxf_file_mt_operations[];
extern char adxf_host_path_prefix_text[];
extern char adxf_disc_path_prefix_text[];
extern char adxf_host_stream_prefix_text[];
extern char adxf_disc_version_suffix_text[];
extern Pool *adxf_file_pool;

#pragma optimization_level 0
int fsAdxfInit(unsigned char *buffer, int size, int count, int *used, int *remaining)
{
    int result;
    int blocks = 0;
    Pool *pool;
    unsigned char *data;
    int capacity;
    unsigned char *cursor;
    Item *items;
    int i;

    if (adxf_file_pool) result = 0;
    else {
        cursor = buffer;
        cursor += -(unsigned)cursor & 15;
        pool = (Pool *)cursor;
        cursor = (unsigned char *)(pool + 1);
        items = (Item *)cursor;
        cursor = (unsigned char *)(items + count);
        cursor += -(unsigned)cursor & 63;
        size -= (int)cursor - (int)buffer;
        if (size < 0) result = 0;
        else {
            pool->table_semaphore = thread_import_create_sema(1, 1, 0);
            pool->free_file_semaphore = thread_import_create_sema(count, count, 0);
            pool->file_count = count;
            capacity = 1;
            /* Original branch repeats for capacity >= count. Valid counts are assumed above one. */
            while (capacity >= count) capacity <<= 1;
            pool->id_index_bits = capacity;
            pool->files = items;
            data = cursor;
            for (i = 0; i < count; ++i) {
                if (size >= 2048) {
                    size -= 2048;
                    data += 2048;
                    blocks++;
                    items[i].buffer = data;
                }
                items[i].index = -1;
                items[i].semaphore = -1;
            }
            adxf_file_pool = pool;
            result = 1;
        }
    }
    if (used) *used = blocks;
    if (remaining) *remaining = size;
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int adxf_file_set_use_mt(int x) {
     int old=*((int *)adxf_file_pool); *((int *)adxf_file_pool)=x; return old; }
#pragma optimization_level reset

#pragma optimization_level 0
int adxf_file_get_use_mt(void)
{
    register int x = *((int *)adxf_file_pool);
    return x;
}
#pragma optimization_level reset

#pragma optimization_level 0
int adxf_file_lock(Item *file, int id)
{
    int ok, lock;
    thread_import_wait_sema(adxf_file_pool->table_semaphore);
    lock = file->semaphore;
    thread_import_signal_sema(adxf_file_pool->table_semaphore);
    if (file->nonblocking) ok = thread_import_poll_sema(lock) >= 0;
    else ok = thread_import_wait_sema(lock) >= 0;
    if (ok) {
        ok = file->index == id;
        if (!ok) thread_import_signal_sema(lock);
    }
    return ok;
}
#pragma optimization_level reset

#pragma optimization_level 0
void adxf_file_unlock(int *p,int unused)
{
    int handle;
    thread_import_wait_sema(((int *)adxf_file_pool)[1]);
    handle=p[3];
    thread_import_signal_sema((((int *)adxf_file_pool)[1]));
    thread_import_signal_sema(handle);
}
#pragma optimization_level reset

#pragma optimization_level 0
void adxf_file_free(int *p)
{
    int handle;
    thread_import_wait_sema(((int *)adxf_file_pool)[1]);
    handle=p[3];
    p[0]=-1;
    p[3]=-1;
    thread_import_signal_sema((((int *)adxf_file_pool)[1]));
    adxf_file_unlock(p,p[0]);
    thread_import_signal_sema((((int *)adxf_file_pool)[2]));
    thread_import_delete_sema(handle);
}
#pragma optimization_level reset

#pragma optimization_level 0
Item *adxf_file_find(int id)
{
    Item *file = 0;
    int index, shift, count;
    if (adxf_file_pool) {
        count = adxf_file_pool->file_count;
        shift = adxf_file_pool->id_index_bits;
        thread_import_wait_sema(adxf_file_pool->table_semaphore);
        index = id & ((1u << shift) - 1);
        file = &adxf_file_pool->files[index];
        if (file->index != id) file = 0;
        thread_import_signal_sema(adxf_file_pool->table_semaphore);
    }
    return file;
}
#pragma optimization_level reset

#pragma optimization_level 0
int adxf_file_open(char *path, int flags, int mode)
{
    char buf[256];
    int async, disc, fd, host;
    void *file;
    int result = -1;
    Handle *h;
    char *p;
    host = strncmp(adxf_host_path_prefix_text, path, 6) == 0;
    disc = strncmp(adxf_disc_path_prefix_text, path, 7) == 0;
    h = adxf_file_alloc(0);
    if (h) {
        if (!adxf_file_get_use_mt() || (host && (flags & 1))) {
            fd = fswrappedsif_open_file(path, flags, mode);
            if (fd >= 0) {
                h->ops = adxf_file_sif_operations;
                h->fd = fd;
                result = h->id;
            }
        } else if (host || disc) {
            if (host) {
                strcpy(buf, adxf_host_stream_prefix_text);
                strcat(buf, path);
                path = buf;
            } else if (disc) {
                strcpy(buf, path + 7);
                for (p = buf; *p; p++) {
                    if (*p >= 'a' && *p < 'z' + 1) *p -= 32;
                    else if (*p == '/') *p = 92;
                }
                p -= 2;
                if (p[0] != ';' || p[1] != '1') strcpy(p + 2, adxf_disc_version_suffix_text);
                path = buf;
            }
            file = adx_mt_file_open(path, 0);
            if (file) {
                h->file = file;
                async = (flags & 0x2000) != 0;
                h->async = async;
                h->index = -1;
                h->offset = 0;
                h->size = adx_mt_file_get_size(file);
                h->ops = adxf_file_mt_operations;
                h->sector = -1;
                result = h->id;
            }
        }
        if (result < 0) adxf_file_free((int *)h);
    }
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int adxf_file_mt_close(int *p)
{
    adx_mt_file_close(p[7]);
    p[7]=0;
    p[8]=0;
    p[6]=0;
    return 0;
}
#pragma optimization_level reset

#pragma optimization_level 0
int adxf_file_sif_close(S *p) { int r=fswrappedsif_close_file(p->c); return r; }
#pragma optimization_level reset

#pragma optimization_level 0
int adxf_file_close(int id)
{
    Item *p=adxf_file_find(id);
    int result;
    if (!p) result=-1;
    else if (!adxf_file_lock(p,id)) result=-2;
    else {
        p->ops->close(p);
        adxf_file_free((int *)p);
        result=0;
    }
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int adxf_file_sif_stat(int *p,int a)
{
    int result;
    int id=p[0];
    if(!adxf_file_lock((Item *)p,id)) result=-2;
    else {
        result=fswrappedsif_fstat(p[2], (void *)a);
        adxf_file_unlock(p,id);
    }
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int adxf_file_mt_stat(const Item *file, Info *info)
{
    int size = file->size;
    info->size = file->size;
    info->blockSize = 2048;
    info->blocks = (file->size + 511) / 512;
    return size;
}
#pragma optimization_level reset

#pragma optimization_level 0
int adxf_file_sif_seek(int *p,int a,int b)
{
    int result=fswrappedsif_seek_file(p[2],a,b);
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int adxf_file_mt_seek(Item *file, int offset, int origin)
{
    int pos;
    switch (origin) {
    case 0: pos = offset; break;
    case 1: pos = file->position + offset; break;
    case 2: pos = file->size + offset; break;
    default: pos = -1;
    }
    if (pos < 0 || file->size < pos) pos = -1;
    else file->position = pos;
    return pos;
}
#pragma optimization_level reset

#pragma optimization_level 0
int adxf_file_seek(int id,int a,int b)
{
    Entry *p=(Entry *)adxf_file_find(id);
    int result;
    if(!p) result=-1;
    else if(!adxf_file_lock((Item *)p,id)) result=-2;
    else {
        result=p->ops[2](p,a,b);
        adxf_file_unlock((int *)p,id);
    }
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
void adxf_file_wait(void)
{
    fsserve_sleep(0x58);
}
#pragma optimization_level reset

#pragma optimization_level 0
int adxf_file_mt_read_in_sector(Item *file, unsigned char *dst, int start, int end)
{
    int status, bytes;
    if (file->buffer) {
        if (file->sector != start / 2048) {
            do {
                status = 1;
                adx_mt_file_seek(file->device, start / 2048, 0);
                InvalidDCache(file->buffer, file->buffer + 2047);
                adx_mt_file_read(file->device, 1, file->buffer);
                while ((status = adx_mt_file_get_status(file->device)) == 2)
                    adxf_file_wait();
                if (status == 4) {
                    adx_mt_file_stop(file->device);
                    while ((status = adx_mt_file_get_status(file->device)) != 1)
                        adxf_file_wait();
                }
            } while (status != 3);
            file->sector = start / 2048;
        }
        bytes = end - start;
        memcpy(dst, file->buffer + (start & 2047), bytes);
    } else {
        bytes = adxf_file_mt_read_unbuffered((Handle_282e80 *)file, dst, start, end);
    }
    return bytes;
}
#pragma optimization_level reset

#pragma optimization_level 0
int adxf_file_mt_read_unbuffered(Handle_282e80 *p,unsigned char *dst,int start,int end)
{
    char storage[0x840];
    int result;
    char *aligned=storage+(-(unsigned)storage&63);
    p->scratch=aligned;
    p->index=-1;
    result=adxf_file_mt_read_in_sector((Item *)p,dst,start,end);
    p->scratch=0;
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int adxf_file_mt_read_head(int a,int b,int c)
{
    int result;
    int aligned = c + (-c & 0x7ff);
    result = adxf_file_mt_read_in_sector((Item *)a,(unsigned char *)b,c,aligned);
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int adxf_file_mt_read_sectors(Item *file, unsigned char *dst, int start, int end)
{
    int status, first, progress;
    unsigned char *cursor;
    int limit, total;
    first = start / 2048;
    limit = end / 2048;
    total = end - start;
    cursor = dst;
    if ((unsigned)cursor & 63) {
        for (; first < limit; ++first, cursor += 2048)
            adxf_file_mt_read_in_sector(file, cursor, first * 2048, (first + 1) * 2048);
    } else {
        do {
            status = 1;
            adx_mt_file_seek(file->device, first, 0);
            InvalidDCache(cursor, dst + (limit - first) * 2048 - 1);
            adx_mt_file_read(file->device, limit - first, cursor);
            while ((status = adx_mt_file_get_status(file->device)) == 2) {
                progress = adx_mt_file_get_sectors_read(file->device);
                adxf_file_wait();
            }
            if (status == 4) {
                adx_mt_file_stop(file->device);
                while ((status = adx_mt_file_get_status(file->device)) != 1)
                    adxf_file_wait();
            }
        } while (status != 3);
    }
    return total;
}
#pragma optimization_level reset

#pragma optimization_level 0
int adxf_file_mt_read_tail(int a,int b,int c)
{
    int result;
    int aligned = c & ~0x7ff;
    result = adxf_file_mt_read_in_sector((Item *)a,(unsigned char *)b,aligned,c);
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int adxf_file_sif_read(int *p,int a,int b)
{
    int result=fswrappedsif_read_file(p[2],a,b);
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int adxf_file_mt_read(Item *file, unsigned char *dst, int length)
{
    unsigned char *cursor;
    int start, end, bytes, total, size, aligned;
    if (length <= 0) {
        length = 0;
        dst = 0;
    } else if (!dst) length = 0;
    cursor = dst;
    start = file->position;
    end = start + length;
    size = file->size;
    if (size < end) end = size;
    if ((start & ~2047) == ((end - 1) & ~2047)) {
        total = adxf_file_mt_read_in_sector(file, cursor, start, end);
    } else {
        if (start & 2047) {
            bytes = adxf_file_mt_read_head((int)file, (int)cursor, start);
            cursor += bytes;
            aligned = start + bytes;
        } else aligned = start;
        bytes = adxf_file_mt_read_sectors(file, cursor, aligned, end & ~2047);
        cursor += bytes;
        if (end & 2047) {
            bytes = adxf_file_mt_read_tail((int)file, (int)cursor, end);
            cursor += bytes;
        }
        total = (int)((unsigned)cursor - (unsigned)dst);
    }
    file->position += total;
    return total;
}
#pragma optimization_level reset

#pragma optimization_level 0
int adxf_file_read(int id,void *a,int b)
{
    Entry *p=(Entry *)adxf_file_find(id);
    int result;
    if(!p) result=-1;
    else if(!adxf_file_lock((Item *)p,id)) result=-2;
    else {
        result=p->ops[0](p,a,b);
        adxf_file_unlock((int *)p,id);
    }
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int adxf_file_sif_write(int *p,int a,int b)
{
    int result=fswrappedsif_write_file(p[2],a,b);
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int adxf_file_mt_write(int a,int b,int c) { return -4; }
#pragma optimization_level reset

#pragma optimization_level 0
int adxf_file_write(int id,int a,int b)
{
    Entry *p=(Entry *)adxf_file_find(id);
    int result;
    if(!p) result=-1;
    else if(!adxf_file_lock((Item *)p,id)) result=-2;
    else {
        result=p->ops[1](p,a,b);
        adxf_file_unlock((int *)p,id);
    }
    return result;
}
#pragma optimization_level reset
