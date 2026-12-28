/* file/fswrappedsif: 0x00155450 to 0x00155e20. The grouping is well supported. */

#include "game/file/fswrappedsif.h"
#include "game/file/fs_device_path.h"
#include "game/file/fsserve.h"
#include "game/graphics/vblank_sync.h"
#include "game/memory/block_copy.h"

typedef struct { float value; } Scalar;
typedef struct { Scalar input; Scalar output; } Setting;
typedef struct {
    char storage[0x848];
    Setting streaming, direct, remainder;
} Work;
typedef struct {
    unsigned char pad0[0x20];
    long long f20;
    int f28;
    int f2c;
    long long f30;
} Info;

extern int debug_printf(const char *, ...);
extern int sceSifDmaStat(int);
extern int sceSifSetDma(int);
extern int sceOpen(int, int, int);
extern int sceClose(int);
extern int sceLseek(int,int,int);
extern int sceRead(int,void *,int);
extern int sceWrite(int,const void *,int);
extern int sceDevctl(const char *, int, const void *, int, void *, int);
extern int sceSifInitIopHeap(void);
extern int iopheap_alloc_sys_memory(int, int, int);
extern int sceSifFreeIopHeap(int);
extern int iopheap_query_total_free_size(void);
extern int sceSifLoadModuleBuffer(int, int, int);
extern int sceSifRebootIop(const char *);
extern void DIntr(void);
extern void EIntr(void);
extern char fswrappedsif_open_started_text[];
extern char fswrappedsif_open_finished_text[];
extern const char fswrappedsif_read_started_text[];
extern const char fswrappedsif_read_finished_text[];
extern const char fswrappedsif_write_started_text[];
extern const char fswrappedsif_write_finished_text[];
extern const char fswrappedsif_lseek_started_text[];
extern const char fswrappedsif_lseek_finished_text[];
extern char fswrappedsif_close_started_text[];
extern char fswrappedsif_close_finished_text[];
extern unsigned char fswrappedsif_devctl_started_text[];
extern unsigned char fswrappedsif_devctl_finished_text[];
extern char fswrappedsif_disc_device_text[];
extern char fswrappedsif_open_retry_text[];
extern char fswrappedsif_reboot_iop_trying_text[];
extern unsigned char fswrappedsif_load_buffer_trying_text[];
extern Scalar fswrappedsif_open_devctl_argument;
extern Scalar fswrappedsif_stream_read_devctl_argument;
extern Scalar fswrappedsif_direct_read_devctl_argument;
extern Scalar fswrappedsif_tail_read_devctl_argument;
extern int fswrappedsif_status_text;
extern int fswrappedsif_close_count;
extern int fswrappedsif_open_count;

 void fswrappedsif_raise_priority(int *lock) { fsserve_raise_thread_priority(lock); }

 int fswrappedsif_restore_priority(char *x) { return fsserve_restore_thread_priority((void *)x); }

void fswrappedsif_count_open(void)
{
    int value2;

    DIntr();
    value2 = fswrappedsif_open_count;
    fswrappedsif_open_count = (value2 + 1);
    EIntr();
}

void fswrappedsif_count_close(void)
{
    int value2;

    DIntr();
    value2 = fswrappedsif_close_count;
    fswrappedsif_close_count = (value2 + 1);
    EIntr();
}

void fswrappedsif_set_status_text(int arg0)
{
    DIntr();
    fswrappedsif_status_text = arg0;
    EIntr();
}

int fswrappedsif_open(int arg0, int arg1, int arg2) {
    int lock[2];
    int r;
    fswrappedsif_raise_priority(lock);
    fswrappedsif_set_status_text((int)fswrappedsif_open_started_text);
    r = sceOpen(arg0, arg1, arg2 & 0xFFFF);
    fswrappedsif_set_status_text((int)fswrappedsif_open_finished_text);
    if (r >= 0) {
        fswrappedsif_count_open();
    }
    fswrappedsif_restore_priority((void *)lock);
    return r;
}

int fswrappedsif_read(int file,void *buffer,int size)
{
    int result;
    long long state;
    fswrappedsif_raise_priority((int *)&state);
    fswrappedsif_set_status_text((int)fswrappedsif_read_started_text);
    result=sceRead(file,buffer,size);
    fswrappedsif_set_status_text((int)fswrappedsif_read_finished_text);
    fswrappedsif_restore_priority((void *)(&state));
    return result;
}

int fswrappedsif_write(int file,const void *buffer,int size)
{
    int result;
    long long state;
    fswrappedsif_raise_priority((int *)&state);
    fswrappedsif_set_status_text((int)fswrappedsif_write_started_text);
    result=sceWrite(file,buffer,size);
    fswrappedsif_set_status_text((int)fswrappedsif_write_finished_text);
    fswrappedsif_restore_priority((void *)(&state));
    return result;
}

int fswrappedsif_lseek(int a,int b,int c)
{
    int result;
    long long state;
    fswrappedsif_raise_priority((int *)&state);
    fswrappedsif_set_status_text((int)fswrappedsif_lseek_started_text);
    result=sceLseek(a,b,c);
    fswrappedsif_set_status_text((int)fswrappedsif_lseek_finished_text);
    fswrappedsif_restore_priority((void *)(&state));
    return result;
}

int fswrappedsif_close(int a0) {
    int lock[2];
    int ret;
    fswrappedsif_raise_priority(lock);
    fswrappedsif_set_status_text((int)fswrappedsif_close_started_text);
    ret = sceClose(a0);
    if (ret >= 0) {
        fswrappedsif_count_close();
    }
    fswrappedsif_set_status_text((int)fswrappedsif_close_finished_text);
    fswrappedsif_restore_priority((void *)lock);
    return ret;
}

int
fswrappedsif_devctl(const char *device,int command,const void *input,int input_size,
                        void *output,int output_size)
{
    int uVar1;
    unsigned char auStack_8 [8];

    fswrappedsif_raise_priority((int *)auStack_8);
    fswrappedsif_set_status_text((int)fswrappedsif_devctl_started_text);
    uVar1 = sceDevctl(device,command,input,input_size,output,output_size);
    fswrappedsif_set_status_text((int)fswrappedsif_devctl_finished_text);
    fswrappedsif_restore_priority((void *)auStack_8);
    return uVar1;
}

/* Convert POSIX-style open flags to the device's own flags, then open the
   path, retrying while the device reports error -11. */
int fswrappedsif_open_file(const char *path, unsigned flags, unsigned permissions)
{
    unsigned mode = 0;
    unsigned attributes = 0;
    char path_buffer[0x108];
    Scalar input, output;
    int status;

    switch (flags & 3) {
    default:
        mode |= 1;
        break;
    case 1:
        mode |= 2;
        break;
    case 2:
        mode |= 3;
        break;
    }
    if (flags & 0x80)
        mode |= 0x800;
    if (flags & 0x200)
        mode |= 0x400;
    if (flags & 0x400)
        mode |= 0x100;
    if (flags & 0x2000)
        mode |= 0x8000;
    if (flags & 0x800)
        mode |= 0x10;
    if (flags & 0x40) {
        attributes = permissions & 0xfff;
        mode |= 0x200;
    }

    if (fs_path_get_device_type(path) == 0) {
        input = fswrappedsif_open_devctl_argument;
        status = fswrappedsif_devctl(fswrappedsif_disc_device_text, 0x4325, &input, 4, &output, 4);
        fs_path_convert_for_device(path_buffer, path, 0xff, 0);
        path = path_buffer;
    } else {
        status = 0;
    }
    if (status >= 0) {
        for (;;) {
            status = fswrappedsif_open((int)path, mode, (unsigned short)attributes);
            if (status >= 0)
                break;
            if (status != -11)
                break;
            debug_printf(fswrappedsif_open_retry_text, iopheap_query_total_free_size());
            vblank_wait_end(0);
        }
    }
    return status;
}

int fswrappedsif_read_file(unsigned stream_address, unsigned output_address, int requested)
{
    char *output = (char *)output_address;
    int stream = stream_address;
    int status;
    int count;
    char storage[0x848];
    Scalar stream_input, stream_output, direct_input, direct_output;
    Scalar remainder_input, remainder_output;
    char *buffer = storage + (-(unsigned)storage & 0x3f);
    int size = requested;

    stream_input = fswrappedsif_stream_read_devctl_argument;
    if (output_address & 0x3f) {
        count = 0;
        if (size > 0) {
            do {
                fswrappedsif_devctl(fswrappedsif_disc_device_text, 0x4325, &stream_input, 4,
                             &stream_output, 4);
                status = fswrappedsif_read(stream, buffer, 0x800);
                if (status < 0)
                    goto done;
                memory_copy_block(output + count, buffer, size <= 0x7ff ? size : 0x800);
                count += size <= 0x7ff ? size : 0x800;
                size -= 0x800;
            } while (size > 0);
        }
    } else {
        int aligned;
        unsigned direct_result;
        direct_input = fswrappedsif_direct_read_devctl_argument;
        fswrappedsif_devctl(fswrappedsif_disc_device_text, 0x4325, &direct_input, 4,
                     &direct_output, 4);
        aligned = size & ~0x7ff;
        direct_result = fswrappedsif_read(stream, output, aligned);
        status = (int)direct_result;
        count = (int)direct_result;
        if (status < 0)
            goto done;
        size &= 0x7ff;
        if (size == 0)
            goto done;
        remainder_input = fswrappedsif_tail_read_devctl_argument;
        fswrappedsif_devctl(fswrappedsif_disc_device_text, 0x4325, &remainder_input, 4,
                     &remainder_output, 4);
        status = fswrappedsif_read(stream, buffer, 0x800);
        if (status < 0)
            goto done;
        memory_copy_block(output + aligned, buffer, size);
        count += size;
    }
done:
    if (status < 0)
        return status;
    status = count;
    return status;
}

 int fswrappedsif_write_file(int file, int buffer, int size) { return fswrappedsif_write(file, (const void *)buffer, size); }

int fswrappedsif_seek_file(int a,int b,int c) { switch(c) { case 1: c=1; break; case 2: c=2; break; default: c=0; } return fswrappedsif_lseek(a,b,c); }

 int fswrappedsif_close_file(int x) { return fswrappedsif_close(x); }

int fswrappedsif_fstat(int arg0, Info *arg1) {
    int cur;
    int size;
    int ret;
    if (arg1 == 0) {
        return -1;
    }
    ret = fswrappedsif_lseek(arg0, 0, 1);
    cur = ret;
    if (ret >= 0) {
        ret = fswrappedsif_lseek(arg0, 0, 2);
        if (ret >= 0) {
            size = ret;
            ret = fswrappedsif_lseek(arg0, cur, 0);
            if (ret >= 0) {
                int sz = (int)size;
                arg1->f20 = sz;
                arg1->f28 = 0x800;
                arg1->f30 = (sz + 0x1FF) / 0x200;
            }
        }
    }
    return ret;
}

int fswrappedsif_reboot_iop(const char *name)
{
    extern char fswrappedsif_location_format_text[];
    extern char fswrappedsif_source_file_name_text[];
    char buffer[256];
    debug_printf(fswrappedsif_location_format_text, fswrappedsif_source_file_name_text, 0x22);
    debug_printf(fswrappedsif_reboot_iop_trying_text, name);
    fs_path_convert_for_device(buffer, name, 0xff, 0);
    return sceSifRebootIop(buffer);
}

int fswrappedsif_load_module_buffer(char *arg0, int arg1, char *arg2)
{
    extern unsigned char fswrappedsif_location_format_text[];
    extern unsigned char fswrappedsif_source_file_name_text[];
    extern int debug_printf(int, ...);
    int uVar1;

    debug_printf((int)fswrappedsif_location_format_text,(int)fswrappedsif_source_file_name_text,0x55);
    debug_printf((int)fswrappedsif_load_buffer_trying_text);
    uVar1 = sceSifLoadModuleBuffer((int)arg0,arg1,(int)arg2);
    return uVar1;
}

 int fswrappedsif_get_dma_status(int x) { return sceSifDmaStat(x); }

 int fswrappedsif_set_dma(char *x, int unused2) { return sceSifSetDma((int)x); }

 int fswrappedsif_init_iop_heap(void) { return sceSifInitIopHeap(); }

void *fswrappedsif_alloc_iop_heap(int arg0)
{
    return (void *)(iopheap_alloc_sys_memory(1, arg0, 0));
}

 int fswrappedsif_free_iop_heap(char *x) { return sceSifFreeIopHeap((int)x); }
