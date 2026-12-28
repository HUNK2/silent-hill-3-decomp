/* sound/adx_file: 0x0025d190 to 0x0025d730. The grouping is well supported. */

#include "game/sound/adx_file.h"
#include "game/file/fsserve.h"
#include "game/sound/adx_stream_setup.h"
#include "game/sound/adx_thread_wrapper.h"
#include "game/sound/stage_sound_control.h"

extern void debug_printf(void *, ...);
extern void strcat(char *, const char *);
extern void strcpy(char *, const void *);
extern int adx_mt_file_read(int, int, void *);
extern char adx_file_open_error_text;
extern char adx_file_open_ok_text;
extern char adx_file_already_open_text;
extern unsigned char adx_file_read_buffer_text[];
extern char adx_partition_set_text[];
extern char adx_reload_sectors_down_text;
extern char adx_reload_sectors_kept_text;
extern char adx_reload_sectors_up_text;
extern int sound_stream_0;
extern int sound_stream_1;
extern int adx_current_partition;
extern int adx_current_partition;
extern int adx_file_handle;
extern int adx_file_handle;
extern int adx_file_is_open;
extern int adx_file_is_open;

int adx_file_open(int a0, int unused2) {
    if (adx_file_is_open == 0) {
        adx_file_handle = adx_mt_file_open_afs(1, a0);
        if (adx_file_handle == 0) {
            debug_printf(&adx_file_open_error_text);
            return -1;
        }
        adx_file_is_open = 1;
        debug_printf(&adx_file_open_ok_text, a0);
        return 0;
    }
    debug_printf(&adx_file_already_open_text);
    return -1;
}

int adx_file_read(int arg0,int arg1,void *destination)
{
    extern int debug_printf(int, ...);
    int uVar1;

    if (adx_file_is_open == 0) {
        uVar1 = -1;
    }
    else {
        if (((unsigned)destination & 0x3f) != 0) {
            debug_printf((int)adx_file_read_buffer_text,destination);
        }
        uVar1 = adx_mt_file_read((int)adx_file_handle, arg1, destination);
    }
    return uVar1;
}

int adx_file_is_read_done(int a0, int a1) {
    int ret = 0;
    if (adx_file_is_open == 0) {
        return 1;
    }
    if (a1 == 0) {
        if (adx_mt_file_get_status(adx_file_handle) == 3) {
            ret = 1;
        }
    }
    return ret;
}

int adx_file_close(int unused1, int unused2, int unused3)
{
    int uVar1;

    if (adx_file_is_open == 0) {
        uVar1 = 0xffffffff;
    }
    else {
        adx_mt_file_close(adx_file_handle);
        uVar1 = 0;
        adx_file_is_open = 0;
    }
    return uVar1;
}

int adx_file_seek(int unused,int a,int b) { if (adx_file_is_open) return adx_mt_file_seek(adx_file_handle,a,b); return -1; }

void adx_partition_change_wait(int a0) {
    extern char adx_partition_change_busy_text[];
    extern int sound_section_partition_table[];
    extern char adx_partition_disc_path_table[][0x20];
    extern char adx_partition_info_buffer[];
    extern char adx_partition_demo_dir_path[];
    extern char adx_partition_file_name_table[][0x10];
    extern void debug_printf(const char *, ...);
    int i;
    int idx;
    char buf1[0x40];
    char buf2[0x80];

    if (adx_file_is_open != 0) {
        for (i = 0; i < 500; i++) {
            debug_printf(adx_partition_change_busy_text);
        }
    }
    if (sound_is_disc_mode() != 0) {
        adx_load_partition_wait(1, adx_partition_disc_path_table[sound_section_partition_table[a0]], adx_partition_info_buffer);
    } else {
        strcpy(buf1, adx_partition_demo_dir_path);
        strcat(buf1, adx_partition_file_name_table[sound_section_partition_table[a0]]);
        fsserve_resolve_path(buf1, buf2, 0x7F);
        adx_load_partition_wait(1, buf2, adx_partition_info_buffer);
    }
    adx_current_partition = idx = sound_section_partition_table[a0];
    debug_printf(adx_partition_set_text, adx_partition_file_name_table[idx]);
}

void adx_partition_change_start(int a0) {
    extern int sound_section_partition_table[];
    extern char adx_partition_disc_path_table[];
    extern char adx_partition_file_name_table[];
    extern char adx_partition_change_busy_text;
    extern char adx_partition_demo_dir_path;
    extern char adx_partition_info_buffer;
    extern void debug_printf(void *);
    char buf1[0x40];
    char buf2[0x80];

    if (adx_file_is_open != 0) {
        debug_printf(&adx_partition_change_busy_text);
    }
    if (sound_is_disc_mode() != 0) {
        adx_load_partition(1, adx_partition_disc_path_table + (sound_section_partition_table[a0] << 5), &adx_partition_info_buffer);
        return;
    }
    strcpy(buf1, &adx_partition_demo_dir_path);
    strcat(buf1, adx_partition_file_name_table + (sound_section_partition_table[a0] << 4));
    fsserve_resolve_path(buf1, buf2, 0x7F);
    adx_load_partition(1, buf2, &adx_partition_info_buffer);
}

int adx_partition_is_change_needed(int arg0)
{
    extern unsigned char sound_section_partition_table[];
    int value0;
    int value1;

    value0 = adx_current_partition;
    value1 = *(int *)((sound_section_partition_table + ((unsigned)arg0 * 4)));
    return (((unsigned)(value0 ^ value1) < 1) ^ 1);
}

void adx_partition_set_current(int arg0)
{
    extern unsigned char sound_section_partition_table[];
    int value0;

    value0 = *(int *)((sound_section_partition_table + ((unsigned)arg0 * 4)));
    adx_current_partition = value0;
}

void adx_set_reload_sector(int a0) {
    int v;
    int *p;

    p = adx_get_stream_handles();
    if (a0 != 0) {
        if (sound_is_disc_mode() != 0) {
            adx_mt_stream_set_reload_sectors(p[0], 0x19);
            adx_mt_stream_set_reload_sectors(p[1], 0x19);
            debug_printf(&adx_reload_sectors_down_text);
        } else {
            debug_printf(&adx_reload_sectors_kept_text);
        }
    } else {
        float f = 136.014938f;
        v = (int)f;
        adx_mt_stream_set_reload_sectors(p[0], v);
        adx_mt_stream_set_reload_sectors(p[1], v);
        debug_printf(&adx_reload_sectors_up_text, v);
    }
}

int adx_streams_are_buffered(void)
{
    int result;
    int *handles;
    result = 1;
    handles = adx_get_stream_handles();
    if (sound_stream_0 == 2 && !adx_mt_stream_is_buffer_safe(handles[0]))
        result = 0;
    if (sound_stream_1 == 2 && !adx_mt_stream_is_buffer_safe(handles[1]))
        result = 0;
    return result;
}

void adx_file_init(void)
{
    adx_file_is_open = 0;
    adx_file_handle = 0;
    adx_current_partition = -1;
}
