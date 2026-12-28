/* sound/adx_stream_setup: 0x001e2670 to 0x001e2c30. The grouping is well supported. */

#include "game/sound/adx_stream_setup.h"
#include "game/graphics/vblank_sync.h"
#include "game/sound/adx_thread_wrapper.h"
#include "game/sound/stage_sound_control.h"

extern void debug_printf(const char *, ...);
extern void *memset(void *, int, unsigned);
extern int callback_queue_add(void *, int (*)(void *), void *, int);
extern void adx_vblank_callback(void);
extern char *sound_driver_malloc_ee(int, int);
extern int adx_mt_load_dir_info(void *);
extern void *adx_mt_stream_create(int, char *, unsigned);
extern void adx_mt_setup_threads(int *);
extern const char adx_partition_load_return_code_text[];
extern const char adx_partition_load_fatal_text[];
extern const char adx_partition_load_internal_error_text[];
extern const char adx_partition_load_parameter_error_text[];
extern const char adx_partition_load_afs_file_error_text[];
extern const char adx_partition_load_failed_text[];
extern char adx_dir_cache_memory_text[];
extern char adx_dir_list_disc_path[];
extern char adx_dir_cache_size_text[];
extern char adx_setup_thread_text[];
extern char adx_stream_buffer_0_text[];
extern char adx_stream_buffer_1_text[];
extern char adx_stream_create_error_text[];
extern int adx_mt_is_initialized;
extern int adx_thread_priorities[5];
extern void *adx_dir_cache_buffer;
extern struct { char *file_name; int count; void *buffer; int buffer_size; } adx_dir_info_request;

 void * adx_get_stream_handles(void) {
    extern char adx_stream_handles; return &adx_stream_handles; }

/* Signature provisional. */ void adx_init_hook_empty(void) {  }

void adx_load_partition_wait(int arg0, char *arg1, char *arg2)
{
    int iVar1;

    adx_load_partition(arg0, (void *)((int)arg1), (void *)((int)arg2));
    iVar1 = adx_mt_get_partition_status(arg0);
    while (iVar1 != 3) {
        vblank_wait(0,0);
        iVar1 = adx_mt_get_partition_status(arg0);
    }
}

void adx_load_partition(int a0, char *a1, char *a2) {
    int err = adx_mt_load_partition(a0, (int)a1, 0, (int)a2);
    if (err != 0) {
        debug_printf(adx_partition_load_return_code_text, err);
        switch (err) {
        case -1:
            debug_printf(adx_partition_load_fatal_text);
            break;
        case -2:
            debug_printf(adx_partition_load_internal_error_text);
            break;
        case -3:
            debug_printf(adx_partition_load_parameter_error_text);
            break;
        case -4:
            debug_printf(adx_partition_load_afs_file_error_text);
            break;
        }
        debug_printf(adx_partition_load_failed_text, (int)a1);
    }
}

int adx_is_partition_loaded(int arg0)
{
    int result0;

    result0 = adx_mt_get_partition_status(arg0);
    return ((unsigned)(result0 ^ 3) < 1);
}

void adx_error_callback_empty(void) {}

void adx_init(void)
{
    extern int debug_printf(char *, ...);
    void **handles = (void **)(int)adx_get_stream_handles();
    char *first, *second;
    adx_mt_setup_mfs(0);
    adx_mt_setup_host_fs(0);
    adx_dir_cache_buffer = sound_driver_malloc_ee(0xc81, 64);
    debug_printf(adx_dir_cache_memory_text, adx_dir_cache_buffer);
    if (sound_is_disc_mode()) {
        adx_mt_setup_dvd_fs(0);
        memset(&adx_dir_info_request, 0, sizeof(adx_dir_info_request));
        adx_dir_info_request.file_name = adx_dir_list_disc_path;
        adx_dir_info_request.count = 24;
        adx_dir_info_request.buffer_size = 0xc81;
        adx_dir_info_request.buffer = adx_dir_cache_buffer;
        adx_mt_load_dir_info(&adx_dir_info_request);
        debug_printf(adx_dir_cache_size_text, adx_dir_info_request.buffer_size);
    }
    debug_printf(adx_setup_thread_text);
    adx_thread_priorities[0] = 2;
    adx_thread_priorities[1] = 8;
    adx_thread_priorities[2] = 16;
    adx_thread_priorities[3] = 32;
    adx_thread_priorities[4] = 34;
    adx_mt_setup_threads(adx_thread_priorities);
    callback_queue_add(vblank_get_callback_queue(0), (int (*)(void *))adx_vblank_callback, 0, 0);
    if (!adx_mt_is_initialized) {
        adx_mt_is_initialized = 1;
        adx_mt_init();
        adx_mt_set_error_callback(adx_error_callback_empty, 0);
    }
    adx_init_hook_empty();
    first = sound_driver_malloc_ee(0x581e4, 64);
    second = sound_driver_malloc_ee(0x581e4, 64);
    debug_printf(adx_stream_buffer_0_text, first, 0x581e4);
    debug_printf(adx_stream_buffer_1_text, second, 0x581e4);
    handles[0] = adx_mt_stream_create(2, first, 0x581e4);
    handles[1] = adx_mt_stream_create(2, second, 0x581e4);
    if (!handles[0]) {
        debug_printf(adx_stream_create_error_text);
        for (;;) {}
    }
}

void adx_run_server(void)
{
    adx_mt_run_main_server();
    adx_mt_run_main_server();
}

void adx_stream_set_volume(int arg0,int arg1)
{
    int iVar1;

    iVar1 = (int)adx_get_stream_handles();
    adx_mt_stream_set_volume(*(int *)(iVar1 + arg0 * 4), arg1);
}

void adx_stream_start_afs(int arg0, int arg1, int arg2)
{
    extern unsigned char adx_stream_handles[];
    int value0;

    value0 = *(int *)((adx_stream_handles + ((unsigned)arg0 << 2)));
    adx_mt_stream_start_afs(value0, arg1, arg2);
}

int adx_stream_get_status(int arg0)
{
    unsigned char * result0;
    int value2;

    result0 = (unsigned char *)(int)adx_get_stream_handles();
    value2 = *(int *)((result0 + ((unsigned)arg0 * 4)));
    return adx_mt_stream_get_status(value2);
}

int adx_stream_get_time(int arg0)
{
    extern unsigned char adx_stream_handles[];
    int iStack_8;
    unsigned char auStack_4 [4];

    adx_mt_stream_get_time((int)*(int *)((int)arg0 * 4 + (int)adx_stream_handles), (int)(int)&iStack_8, (int)(int)auStack_4);
    return (int)iStack_8;
}

void adx_stream_pause(int arg0,int arg1)
{
    int iVar1;

    iVar1 = (int)adx_get_stream_handles();
    adx_mt_stream_pause(*(int *)(iVar1 + arg0 * 4), arg1);
}

void adx_stream_stop(int arg0)
{
    unsigned char * result0;
    int value2;

    result0 = (unsigned char *)(int)adx_get_stream_handles();
    value2 = *(int *)((result0 + ((unsigned)arg0 * 4)));
    adx_mt_stream_stop(value2);
}

void adx_set_mono(int x) { if (x) adx_mt_set_mono(1); else adx_mt_set_mono(0); }
