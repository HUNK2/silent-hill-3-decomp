/* file/fsserve: 0x00152b00 to 0x001552a0. The grouping is well supported. */

#include "ps2-helpers/ee-barrier-v1.h"
#include "game/file/fsserve.h"
#include "game/file/fs_path_rules.h"
#include "game/file/fsmfar.h"
#include "game/file/fswrappedsif.h"
#include "game/main/thread_control_import.h"
#include "game/unknown/string_utils.h"

/* --O0 from argument home slots and unscheduled calls. Callback signatures provisional.
   The MWCC variadic prologue initializes the argument cursor but does not consume arguments here. */
typedef void Handler();
/* 00153930 calls only after proving id >= 0, so this check short-circuits.
   The name must be readable for the copy. The original compound guard
   checks the pointer for zero before testing its first character. */
typedef struct { signed char name[32]; int handle; unsigned char *read_address; int read_length, read_result; } Record;
/* SIF transfer arguments inferred from the two SDK wrappers.
   The result counts waits in the submission and completion loops. */
typedef struct { const void *src; void *dst; int size, attr; } Transfer;
typedef struct { int fields[24]; } Stat;
/* --O0 inferred from argument spills and call slots. File API names and types provisional. */
typedef int Transfer_1542c0(int, void *, int);

extern int debug_printf(const char *, ...);
extern void FlushCache(int);
extern void DIntr(void);
extern void EIntr(void);
extern int memory_copy_block(void *, const void *, unsigned);
extern int string_length(char *);
extern int string_count_until(const signed char *, int (*)(const signed char *));
extern int fsmfar_fstat(int, void *);
extern int fsmfar_stat(char *, Stat *);
extern int fs_path_add_alias(void *, void *);
extern char fs_path_has_device[];
extern char fsserve_init_alt[];
extern char fsserve_add_path_rule_alt[];
extern char fsserve_clear_path_rules_alt[];
extern char fsserve_open_alt[];
extern char fsserve_read_alt[];
extern char fsserve_write_alt[];
extern char fsserve_lseek_alt[];
extern char fsserve_close_alt[];
extern int fsserve_stat_unlocked(const char *name, Stat *stat);
extern Handler fs_thread_create;
extern Handler fs_semaphore_create;
extern Handler fs_thread_get_status_field;
extern int fswrappedsif_set_dma(Transfer *, int);
extern int fs_path_rules_init(char *, int);
extern int fs_path_rules_resolve(int,void(*)(void),int,int,int,int);
extern int thread_import_set(int, Handler *);
extern int thread_import_set_alarm(unsigned short, void (*)(int, int, int), int);
extern Handler semaphore_delete;
extern Handler semaphore_poll;
extern Handler semaphore_wait_event;
extern Handler semaphore_isignal;
extern Handler semaphore_signal;
extern Handler thread_delete;
extern Handler thread_start;
extern Handler thread_sleep;
extern Handler thread_get_id;
extern Handler thread_change_priority;
extern Handler alarm_set;
extern int fsAdxfInit(char *, int, int, int *, int *);
extern int fsserve_path_lock_semaphore;
extern int fsserve_request_lock_semaphore;
extern char fsserve_adxf_init_result_text[];
extern const char fsserve_ok_status_text[];
extern const char fsserve_init_iop_heap_result_text[];
extern char fsserve_path_ignored_warning_text[];
extern char fsserve_path_rules_appended_text[];
extern int fsserve_history_semaphore;
extern char fsserve_open_missing_file_text[];
extern char fsserve_line_format_text[];
extern unsigned char *fsserve_read_buffer;
extern char fsserve_stat_trace_text[];
extern const char fsserve_load_trace_text[];
extern char fsserve_empty_text[];
extern char fsserve_resolve_bad_limit_text[];
extern char fsserve_resolve_null_real_path_text[];
extern char fsserve_resolve_failed_format_text[];
extern char fsserve_heap_module_trying_text[];
extern char fsserve_not_prefix_text[];
extern char fsserve_file_found_format_text[];
extern char fsserve_resolved_path_format_text[];
extern char fsserve_alloc_iop_heap_text[];
extern char fsserve_success_status_text[];
extern char fsserve_heap_module_read_failed_text[];
extern char fsserve_heap_module_load_retry_text[];
extern char fsserve_free_iop_heap_failed_text[];
extern char fsserve_free_iop_heap_success_text[];
extern char fsserve_heap_module_failed_text[];
extern char fsserve_load_archive_trace_text[];
extern const char fsserve_registered_file_count_text[];
extern int fsserve_history_is_initialized;
extern unsigned char fsserve_default_read_buffer[];
extern int fsserve_history_latest_index;
extern Record fsserve_open_history[];
extern char fsserve_adxf_pool_memory[];
extern char fsserve_famfar_work_memory[];
extern char fsserve_path_rule_memory[];
extern unsigned fsserve_read_buffer_size;

#pragma optimization_level 0
int fsserve_create_path_lock(void){int result=0;result=thread_import_create_sema(1,1,0);if(result>=0)fsserve_path_lock_semaphore=result;return result;}
#pragma optimization_level reset

#pragma optimization_level 0
 void fsserve_lock_paths(void) {
     int x=0; thread_import_wait_sema(fsserve_path_lock_semaphore); }
#pragma optimization_level reset

#pragma optimization_level 0
 void fsserve_unlock_paths(void) { int x=0; thread_import_signal_sema(fsserve_path_lock_semaphore); }
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_create_request_lock(void){int result=0;result=thread_import_create_sema(1,1,0);if(result>=0)fsserve_request_lock_semaphore=result;return result;}
#pragma optimization_level reset

#pragma optimization_level 0
 void fsserve_lock_requests(void) {
     int x=0; thread_import_wait_sema(fsserve_request_lock_semaphore); }
#pragma optimization_level reset

#pragma optimization_level 0
 void fsserve_unlock_requests(void) { int x=0; thread_import_signal_sema(fsserve_request_lock_semaphore); }
#pragma optimization_level reset

#pragma optimization_level 0
void fsserve_raise_thread_priority(int *p)
{
    p[0] = thread_import_get_thread_id();
    thread_import_refer_thread_status(p[0], 6, p + 1);
    thread_import_change_thread_priority(p[0], 2);
}
#pragma optimization_level reset

#pragma optimization_level 0
 int fsserve_restore_thread_priority(int *p) { return thread_import_change_thread_priority(p[0],p[1]); }
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_init(int a, ...)
{
    extern char *fsserve_path_rules;
    extern int debug_printf(char *, ...);
    char *ap;
    int second, first, poolSize;
    char *pool;
    int blocks, entries, cacheSize;
    char *cache;
    int alignment, result;
    char *table;
    ap = (char *)__builtin_next_arg(a) - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
    table = fsserve_path_rule_memory;
    entries = 100;
    cache = fsserve_famfar_work_memory;
    cacheSize = 0x19000;
    alignment = 16;
    poolSize = 0x2240;
    pool = fsserve_adxf_pool_memory;
    blocks = 16;
    thread_import_set(1, fs_thread_create);
    thread_import_set(2, thread_delete);
    thread_import_set(5, thread_start);
    thread_import_set(6, thread_sleep);
    thread_import_set(7, thread_get_id);
    thread_import_set(8, fs_thread_get_status_field);
    thread_import_set(9, thread_change_priority);
    thread_import_set(10, fs_semaphore_create);
    thread_import_set(11, semaphore_delete);
    thread_import_set(12, semaphore_signal);
    thread_import_set(13, semaphore_wait_event);
    thread_import_set(14, semaphore_poll);
    thread_import_set(12, semaphore_signal);
    thread_import_set(15, semaphore_isignal);
    thread_import_set(16, alarm_set);
    fs_path_rules_pre_init_true();
    if (fs_path_rules_init(table, entries)) fsserve_path_rules = table;
    fsserve_create_request_lock();
    fsserve_create_path_lock();
    fsmfar_init(cache, cacheSize, alignment);
    result = fsAdxfInit(pool, poolSize, blocks, &first, &second);
    debug_printf(fsserve_adxf_init_result_text, result, first, second);
    return 1;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_init_iop_heap(void)
{
    extern void debug_printf(const char *, ...);
    extern const char fsserve_failed_status_text[];
    int result = fswrappedsif_init_iop_heap();
    const char *status;
    if (result < 0) status = fsserve_failed_status_text;
    else status = fsserve_ok_status_text;
    debug_printf(fsserve_init_iop_heap_result_text, status);
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_add_path_rule(const char *path)
{
    extern volatile int fsserve_path_rules;
    int result;
    fsserve_lock_paths();
    result = fs_path_add_alias((void *)fsserve_path_rules, (void *)path);
    fsserve_unlock_paths();
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_is_line_end(const signed char *s)
{
    switch (*s) {
    case 0:
    case 10:
    case 13:
    case 12:
    case 11:
        return 1;
    default:
        return 0;
    }
}
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_add_path_rules_from_text(const signed char *text, int limit)
{
    extern void *fsserve_path_rules;
    extern int fs_path_add_alias(void *, void *);
    int length;
    int offset, added;
    added = 0;
    offset = 0;
    if (!text) return 0;
    fsserve_lock_paths();
    for (; ; offset += length + 1) {
        length = string_count_until(text + offset, fsserve_is_line_end);
        if (length > 0) {
            if (offset + length > limit) break;
            if (text[offset] != '#') {
                if (0 < fs_path_add_alias((void *)fsserve_path_rules, (void *)(text + offset))) ++added;
                else if (length > 0)
                    debug_printf(fsserve_path_ignored_warning_text, length, length, text + offset);
            }
        }
    }
    fsserve_unlock_paths();
    debug_printf(fsserve_path_rules_appended_text, added);
    return added;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_clear_path_rules(void){
    extern int fsserve_path_rules;int result;fsserve_lock_paths();result=fs_path_rules_clear((void *)fsserve_path_rules);fsserve_unlock_paths();return result;}
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_get_path_candidate(int a,int b,int c,int d)
{
    extern int fsserve_path_rules;
    int result = fs_path_rules_resolve(fsserve_path_rules, (void (*)(void))fs_path_has_device, a, b, c, d);
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_history_init(void)
{
    int initialized = 0;
    DIntr();
    if (!fsserve_history_is_initialized) {
        fsserve_history_is_initialized = 1;
        initialized = 1;
    }
    EIntr();
    if (initialized) fsserve_history_semaphore = thread_import_create_sema(1, 1, 0);
    return initialized;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_history_add_open(const signed char *name, int id)
{
    int result;
    if (id < 0 && name == 0 && name[0] == 0) return 0;
    fsserve_history_init();
    if (thread_import_wait_sema(fsserve_history_semaphore) < 0) {
        result = 0;
    } else {
        fsserve_history_latest_index++;
        fsserve_history_latest_index %= 16;
        fsserve_open_history[fsserve_history_latest_index].handle = id;
        string_copy_limited((char *)fsserve_open_history[fsserve_history_latest_index].name, (const char *)name, 31);
        fsserve_open_history[fsserve_history_latest_index].read_address = 0;
        fsserve_open_history[fsserve_history_latest_index].read_length = 0;
    }
    thread_import_signal_sema(fsserve_history_semaphore);
    return 1;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_history_set_read(int id, unsigned char *address, int length)
{
    int slot, n, result;
    if (id < 0) return 0;
    fsserve_history_init();
    if (thread_import_wait_sema(fsserve_history_semaphore) < 0) {
        result = 0;
    } else {
        result = 0;
        for (n = 16; n > 0; --n) {
            slot = (fsserve_history_latest_index + n) % 16;
            if (id == fsserve_open_history[slot].handle && fsserve_open_history[slot].name[0] != 0) {
                fsserve_open_history[slot].read_address = address;
                fsserve_open_history[slot].read_length = length;
                fsserve_open_history[slot].read_result = 0;
                result = 1;
                break;
            }
        }
    }
    thread_import_signal_sema(fsserve_history_semaphore);
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_history_set_result(int id, int value)
{
    int slot, n, result;
    if (id < 0) return 0;
    fsserve_history_init();
    if (thread_import_wait_sema(fsserve_history_semaphore) < 0) {
        result = 0;
    } else {
        result = 0;
        for (n = 16; n > 0; --n) {
            slot = (fsserve_history_latest_index + n) % 16;
            if (id == fsserve_open_history[slot].handle && fsserve_open_history[slot].name[0] != 0) {
                fsserve_open_history[slot].read_result = value;
                result = 1;
                break;
            }
        }
    }
    thread_import_signal_sema(fsserve_history_semaphore);
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
/* The original stride is 16 even though the byte formula uses i modulo 8. */
int fsserve_mark_read_buffer(signed char *buffer, int length)
{
    int i;
    if (length < 0) return 0;
    for (i = 0; i < length; i += 16)
        buffer[i] = (signed char)((i % 8) * 17 + 18);
    return length;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_open(const char *name, int flags, int mode)
{
    int result;
    fsserve_lock_requests();
    result = fsserve_open_unlocked(name, flags, mode);
    fsserve_unlock_requests();
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_open_unlocked(const char *name, int flags, int mode)
{
    extern char fsserve_error_location_format_text[];
    extern char fsserve_source_file_name_text[];
    int handle, index, length;
    int trace = flags & 0x200000;
    char path[512];
    flags &= ~0x200000;
    index = 0;
    fsserve_lock_paths();
    for (;;) {
        length = fsserve_get_path_candidate((int)path, (int)name, 512, index);
        if (length > 0) {
            handle = fsmfar_open(path, flags, mode);
            if (handle < 0) {
                ++index;
                continue;
            }
            fsserve_history_add_open((const signed char *)name, handle);
        } else {
            debug_printf(fsserve_error_location_format_text, fsserve_source_file_name_text, 532);
            debug_printf(fsserve_open_missing_file_text, name, handle);
            handle = -1;
        }
        if (trace) debug_printf(fsserve_line_format_text, path);
        break;
    }
    fsserve_unlock_paths();
    return handle;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_read(int file, void *dst, int length)
{
    int result;
    fsserve_lock_requests();
    result = fsserve_read_unlocked(file, (unsigned char *)dst, length);
    fsserve_unlock_requests();
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_copy_to_iop(void *dst, const void *src, int size)
{
    int retries = 0;
    int id;
    Transfer block;
    block.src = src;
    block.dst = dst;
    block.size = size;
    block.attr = 0;
    FlushCache(0);
    while ((id = fswrappedsif_set_dma(&block, 1)) == 0) {
        fsserve_sleep(10);
        ++retries;
    }
    while (fswrappedsif_get_dma_status(id) >= 0) {
        fsserve_sleep(10);
        ++retries;
    }
    return retries;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_set_read_buffer_unlocked(unsigned char *buffer, unsigned length)
{
    int valid = 1;
    unsigned offset;
    if (!buffer) {
        buffer = fsserve_default_read_buffer;
        length = 0x4000;
    } else {
        if ((unsigned)buffer & 63) valid = 0;
        if (length & 0x7ff) valid = 0;
        offset = (unsigned)buffer & 63;
        length -= offset;
        buffer += offset;
        length &= ~0x7ffu;
        if (length <= 0x4000) valid = 0;
        if (!valid) {
            buffer = fsserve_default_read_buffer;
            fsserve_read_buffer_size = 0x4000;
        }
    }
    fsserve_read_buffer = buffer;
    fsserve_read_buffer_size = length;
    return valid;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_set_read_buffer(volatile int a,volatile int b){
    int result;fsserve_lock_requests();result=fsserve_set_read_buffer_unlocked((unsigned char *)a,b);fsserve_unlock_requests();return result;}
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_read_unlocked(int file, unsigned char *dst, int length)
{
    int chunk, offset;
    unsigned char *buffer;
    int mode, result;
    if (((unsigned)dst & 0xf0000000) == 0xd0000000) {
        dst = (unsigned char *)((unsigned)dst & 0x0fffffff);
        mode = 2;
    } else if ((int)((unsigned)dst + length) >= 0x2000000) mode = 1;
    else mode = 0;
    if (mode <= 1) {
        fsserve_mark_read_buffer((signed char *)dst, length);
        fsserve_history_set_read(file, dst, length);
    }
    if (mode) {
        buffer = fsserve_read_buffer;
        for (offset = 0; (chunk = length - offset) > 0; offset += ((int)fsserve_read_buffer_size)) {
            if (((int)fsserve_read_buffer_size) < chunk) chunk = ((int)fsserve_read_buffer_size);
            fsmfar_read(file, buffer, chunk);
            switch (mode) {
            case 1:
            default:
                memory_copy_block(dst + offset, buffer, chunk);
                break;
            case 2:
                fsserve_copy_to_iop(dst + offset, buffer, chunk);
                break;
            }
        }
        result = length;
    } else result = fsmfar_read(file, dst, length);
    fsserve_history_set_result(file, result);
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_write(volatile int arg1, volatile int arg2, volatile int arg3)
{
    int result;
    fsserve_lock_requests();
    result = fsserve_write_unlocked(arg1, arg2, arg3);
    fsserve_unlock_requests();
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
 int fsserve_write_unlocked(int a,int b,int c) { return fsmfar_write(a,b,c); }
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_lseek(volatile int arg1, volatile int arg2, volatile int arg3)
{
    int result;
    fsserve_lock_requests();
    result = fsserve_lseek_unlocked(arg1, arg2, arg3);
    fsserve_unlock_requests();
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
 int fsserve_lseek_unlocked(int a,int b,int c) { return fsmfar_lseek(a,b,c); }
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_close(volatile int a){int result;fsserve_lock_requests();result=fsserve_close_unlocked(a);fsserve_unlock_requests();return result;}
#pragma optimization_level reset

#pragma optimization_level 0
 int fsserve_close_unlocked(int a) { return fsmfar_close(a); }
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_fstat(int file, void *stat){int result;fsserve_lock_requests();result=fsserve_fstat_unlocked(file, stat);fsserve_unlock_requests();return result;}
#pragma optimization_level reset

#pragma optimization_level 0
 int fsserve_fstat_unlocked(int a,void *b) { return fsmfar_fstat(a, b); }
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_stat(const char *name, void *stat)
{
    int result;
    fsserve_lock_requests();
    result = fsserve_stat_unlocked(name, (Stat *)stat);
    fsserve_unlock_requests();
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_stat_unlocked(const char *name, Stat *stat)
{
    int result;
    int index = 0;
    int length;
    char path[512];
    debug_printf(fsserve_stat_trace_text);
    fsserve_lock_paths();
    for (;;) {
        length = fsserve_get_path_candidate((int)path, (int)name, 512, index);
        if (length > 0) {
            result = fsmfar_stat(path, stat);
            if (result < 0) {
                ++index;
                continue;
            }
            debug_printf(fsserve_line_format_text, path);
        } else result = -1;
        break;
    }
    fsserve_unlock_paths();
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_transfer_file(const char *path, int flags, int mode, int offset, void *buffer, int size)
{
    int result;
    fsserve_lock_requests();
    result = fsserve_transfer_file_unlocked(path, flags, mode, offset, buffer, size);
    fsserve_unlock_requests();
    return result;
}
#pragma optimization_level reset

/* Signature provisional. */ void fsserve_on_error(void) {}

#pragma optimization_level 0
int fsserve_transfer_file_unlocked(const char *path, int flags, int mode, int offset, void *buffer, int size)
{
    extern Transfer_1542c0 fsserve_read_unlocked;
    extern Transfer_1542c0 fsserve_write_unlocked;
    Transfer_1542c0 *transfer;
    int closed;
    int start, fd, result;
    switch (flags & 3) {
    case 0:
        transfer = fsserve_read_unlocked;
        break;
    case 1:
        if (size < 0) return -1;
        transfer = fsserve_write_unlocked;
        break;
    default:
        return -1;
    }
    fd = fsserve_open_unlocked(path, flags, mode);
    if (fd < 0) {
        fsserve_on_error();
        result = fd;
        goto done;
    }
    if (size < 0) {
        start = fsserve_lseek_unlocked(fd, 0, 1);
        if (start < 0) {
            fsserve_on_error();
            result = start;
            goto check;
        }
        result = fsserve_lseek_unlocked(fd, 0, 2);
        if (result < 0) {
            fsserve_on_error();
            goto check;
        }
        size = result + 1 + size - (start + offset);
        if (size < 0) {
            fsserve_on_error();
            result = -1;
            goto check;
        }
        result = fsserve_lseek_unlocked(fd, start + offset, 0);
    } else result = fsserve_lseek_unlocked(fd, offset, 1);
check:
    if (result < 0) {
        fsserve_on_error();
        goto close;
    }
    result = transfer(fd, buffer, size);
close:
    closed = fsserve_close_unlocked(fd);
    if (closed < 0) {
        fsserve_on_error();
        result = closed;
    }
done:
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_load_file_range(const char *path, int flags, int offset, void *buffer, int size)
{
    int result;
    fsserve_lock_requests();
    result = fsserve_load_file_range_unlocked(path, flags, offset, buffer, size);
    fsserve_unlock_requests();
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_load_file_range_unlocked(const char *path,int flags,int offset,void *buffer,int size)
{
    extern void debug_printf(const char *, ...);
    int result;
    flags &= ~0x26c0;
    flags &= ~3;
    if (!offset) {
        debug_printf(fsserve_load_trace_text);
        flags |= 0x200000;
    }
    result=fsserve_transfer_file_unlocked(path,flags,0,offset,buffer,size);
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_load_range_to_iop_unlocked(const char *path, int flags, int offset, unsigned address, int size)
{
    address |= 0xd0000000U;
    return fsserve_load_file_range_unlocked(path, flags, offset, (void *)address, size);
}
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_load_file(const char *path,int flags,void *buffer)
{
    int uVar1;
    int iVar2;

    for (iVar2 = 0; path[iVar2] != '\0'; iVar2 = iVar2 + 1) {
    }
    fsserve_lock_requests();
    uVar1 = fsserve_load_file_unlocked(path,flags,buffer);
    fsserve_unlock_requests();
    return uVar1;
}
#pragma optimization_level reset

#pragma optimization_level 0
 int fsserve_load_file_unlocked(const char *path,int flags,void *buffer) { return fsserve_load_file_range_unlocked(path,flags,0,buffer,-1); }
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_load_file_to_iop_unlocked(const char *path, int flags, void *buffer)
{
    buffer = (void *)((unsigned)buffer | 0xd0000000U);
    return fsserve_load_file_unlocked(path, flags, buffer);
}
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_load_file_to_iop(const char *path, int flags, void *buffer)
{
    int result;
    fsserve_lock_requests();
    result = fsserve_load_file_to_iop_unlocked(path, flags, buffer);
    fsserve_unlock_requests();
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_file_exists(const char *name)
{
    int result;
    fsserve_lock_requests();
    result = fsserve_file_exists_unlocked(name);
    fsserve_unlock_requests();
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_file_exists_unlocked(const char *name) {
     char data[0x60]; return fsserve_stat_unlocked(name,(Stat *)data)>=0; }
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_get_file_size(const char *name)
{
    int result;
    fsserve_lock_requests();
    result = fsserve_get_file_size_unlocked(name);
    fsserve_unlock_requests();
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_get_file_size_unlocked(const char *name)
{
    extern void debug_printf(const char *, ...);
    extern const char fsserve_error_location_format_text[];
    extern const char fsserve_source_file_name_text[];
    extern const char fsserve_missing_file_text[];
    int info[24];
    if (fsserve_stat_unlocked(name, (Stat *)info) < 0) {
        debug_printf(fsserve_error_location_format_text, fsserve_source_file_name_text, 0x475);
        debug_printf(fsserve_missing_file_text, name);
    }
    return info[8];
}
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_resolve_path(const char *path, char *realpath, int limit)
{
    int result;
    fsserve_lock_requests();
    result = fsserve_resolve_path_unlocked(path, realpath, limit);
    fsserve_unlock_requests();
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_resolve_path_unlocked(const char *path, char *realpath, int limit)
{
    int result;
    int index = 0;
    int length;
    Stat *p;
    Stat info;
    if (realpath && limit > 0) {
        fsserve_lock_paths();
        for (;;) {
            length = fsserve_get_path_candidate((int)realpath, (int)path, limit, index);
            if (length > 0) {
                p = &info;
                result = fsmfar_stat(realpath, p);
                if (result < 0) {
                    index++;
                    continue;
                }
                result = string_length(realpath);
                break;
            }
            result = -1;
            break;
        }
        fsserve_unlock_paths();
    } else {
        debug_printf(fsserve_resolve_failed_format_text, realpath ? fsserve_empty_text : fsserve_resolve_null_real_path_text,
                     limit > 0 ? fsserve_empty_text : fsserve_resolve_bad_limit_text);
        result = -1;
    }
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_reboot_iop(const char *name)
{
    int result;
    fsserve_lock_requests();
    result = fsserve_reboot_iop_unlocked(name);
    fsserve_unlock_requests();
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_reboot_iop_unlocked(const char *name)
{
    extern char fsserve_error_location_format_text[];
    extern char fsserve_source_file_name_text[];
    extern char fsserve_missing_file_text[];
    int result = 0;
    int index = 0;
    int length;
    char path[512];
    fsserve_lock_paths();
    for (;;) {
        length = fsserve_get_path_candidate((int)path, (int)name, 512, index);
        if (length > 0) {
            result = fswrappedsif_reboot_iop(path);
            if (!result) {
                index++;
                continue;
            }
            break;
        }
        debug_printf(fsserve_error_location_format_text, fsserve_source_file_name_text, 1266);
        debug_printf(fsserve_missing_file_text, name);
        result = -1;
        break;
    }
    fsserve_unlock_paths();
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_load_module(const char *path, int argc, char *argv)
{
    int result;
    fsserve_lock_requests();
    result = fsserve_load_module_unlocked(path, argc, argv);
    fsserve_unlock_requests();
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
 int fsserve_load_module_unlocked(const char *path,int argc,char *argv) {
     return fsserve_load_module_via_iop_heap((char *)path,argc,argv); }
#pragma optimization_level reset

#pragma optimization_level 0
void fsserve_sleep_alarm_handler(int unused0, int unused1, int handle)
{
    int argument = handle;
    thread_import_isignal_sema(argument);
    sh3_barrier_enable();
}
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_sleep(unsigned short delay)
{
    int handle;
    int result = 0;
    handle = thread_import_create_sema(1, 0, 0);
    if (handle >= 0) {
        if (thread_import_set_alarm(delay, fsserve_sleep_alarm_handler, handle) >= -1) {
            thread_import_wait_sema(handle);
            result = 1;
        }
        thread_import_delete_sema(handle);
    }
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_load_module_via_iop_heap(char *path, int argc, char *argv)
{
    extern char fsserve_error_location_format_text[];
    extern char fsserve_source_file_name_text[];
    extern char fsserve_failed_status_text[];
    extern int debug_printf(char *, ...);
    char storage[2048+64];
    char name[160];
    char *aligned;
    int retry, attempts, size;
    void *iop;
    int result;
    aligned = (-(int)storage & 63) + storage;
    debug_printf(fsserve_error_location_format_text, fsserve_source_file_name_text, 0x569);
    debug_printf(fsserve_heap_module_trying_text, path);
    result = fsserve_file_exists_unlocked(path);
    debug_printf(fsserve_file_found_format_text, path, result ? fsserve_empty_text : fsserve_not_prefix_text);
    if (!result) {
        result = -1;
        goto done;
    }
    fsserve_resolve_path_unlocked(path, name, 159);
    debug_printf(fsserve_resolved_path_format_text, name);
    size = fsserve_get_file_size_unlocked(path);
    size += -size & 2047;
    debug_printf(fsserve_alloc_iop_heap_text, size);
    iop = fswrappedsif_alloc_iop_heap(size);
    debug_printf(fsserve_line_format_text, iop ? fsserve_success_status_text : fsserve_failed_status_text);
    if (iop) {
        for (;;) {
            retry = 0;
            while ((result = fsserve_load_range_to_iop_unlocked(path, 0, 0, (unsigned int)iop, size)) < 0) {
                debug_printf(fsserve_heap_module_read_failed_text, result);
                fsserve_sleep(100);
            }
            if (result < 0) continue;
            result = fswrappedsif_load_module_buffer(iop, argc, argv);
            if (result >= 0) break;
            debug_printf(fsserve_heap_module_load_retry_text, result);
            fsserve_sleep(1000);
        }
        attempts = 0;
        while (fswrappedsif_free_iop_heap(iop) < 0) {
            debug_printf(fsserve_free_iop_heap_failed_text, attempts++);
            fsserve_sleep(0xf690);
        }
        debug_printf(fsserve_free_iop_heap_success_text, attempts);
    }
done:
    if (result < 0) debug_printf(fsserve_heap_module_failed_text);
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_load_archive(const char *name)
{
    int result;
    fsserve_lock_requests();
    result = fsserve_load_archive_unlocked(name);
    fsserve_unlock_requests();
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_load_archive_unlocked(const char *name)
{
    extern char fsserve_error_location_format_text[];
    extern char fsserve_source_file_name_text[];
    extern char fsserve_missing_file_text[];
    int result;
    int index, length;
    int blockSize = 2048;
    unsigned char *aligned;
    unsigned char work[2048 + 64];
    char path[512];
    result = -1;
    aligned = (unsigned char *)(((unsigned)work + 63) & ~63);
    index = 0;
    debug_printf(fsserve_load_archive_trace_text);
    fsserve_lock_paths();
    for (;;) {
        length = fsserve_get_path_candidate((int)path, (int)name, 512, index);
        if (length > 0) {
            result = fsmfar_load_archive(path, aligned, blockSize);
            if (result < 0) {
                index++;
                continue;
            }
            break;
        }
        debug_printf(fsserve_error_location_format_text, fsserve_source_file_name_text, 1501);
        debug_printf(fsserve_missing_file_text, name);
        return result;
    }
    debug_printf(fsserve_line_format_text, path);
    fsMfArReport();
    fsserve_unlock_paths();
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_sort_archive_entries(void)
{
    int uVar1;

    fsserve_lock_requests();
    uVar1 = fsserve_sort_archive_entries_unlocked();
    fsserve_unlock_requests();
    return uVar1;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fsserve_sort_archive_entries_unlocked(void)
{
    extern void debug_printf(const char *, ...);
    int result=fsmfar_sort_entries();
    debug_printf(fsserve_registered_file_count_text,result);
    return result;
}
#pragma optimization_level reset

unsigned fsserve_sum_function_addresses(void)
{
    return (unsigned)fsserve_init_alt + (unsigned)fsserve_add_path_rule_alt + (unsigned)fsserve_clear_path_rules_alt + (unsigned)fsserve_open_alt + (unsigned)fsserve_read_alt + (unsigned)fsserve_write_alt + (unsigned)fsserve_lseek_alt + (unsigned)fsserve_close_alt;
}
