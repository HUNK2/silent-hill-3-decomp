/* main/main: 0x0012bbc0 to 0x0012cef0. The grouping is well supported. */

#include "game/main/main.h"
#include "game/debug/debug_mode_hooks.h"
#include "game/effect/effect_packet_queue.h"
#include "game/file/adxf_file_device.h"
#include "game/file/cdrom_devctl.h"
#include "game/file/file_server_requests.h"
#include "game/file/fsserve.h"
#include "game/graphics/dma_interrupt_sync.h"
#include "game/graphics/dma_server.h"
#include "game/graphics/graphics_frame.h"
#include "game/graphics/gs_display_setup.h"
#include "game/graphics/vblank_sync.h"
#include "game/input/pad_manager.h"
#include "game/main/frame_time.h"
#include "game/main/game_init.h"
#include "game/main/game_main.h"
#include "game/main/global_flags.h"
#include "game/main/interrupt_sync_init.h"
#include "game/main/mode_stack.h"
#include "game/main/semaphore_thread_wrappers.h"
#include "game/main/system_init.h"
#include "game/memory/memory_segments.h"
#include "game/memory/thread_stacks.h"
#include "game/menu/message_text.h"
#include "game/sound/adx_stream_setup.h"
#include "game/sound/adx_thread_wrapper.h"
#include "game/sound/sd_sound_control.h"
#include "game/sound/sound_driver_ee.h"
#include "game/sound/stage_sound_control.h"
#include "game/unknown/string_utils.h"
#include "game/unknown/unknown_0019e6b0.h"

/* Globals are named by storage address. Their full declarations and the
   caller's path and buffer length contracts require integration checks. */
typedef union {
    __int128 alignment;
    char text[256];
} PathBuffer;
typedef struct {
    char text[7];
} Prefix;
typedef union {
    unsigned long long word;
    char text[8];
} DevicePrefix;
#define COUNTER (*(volatile unsigned *)0x10000000)
typedef struct {
    int type;
    const void *name;
    unsigned field2, field3, field4, field5, field6, field7;
} Descriptor;
/* Fixed descriptor layout reconstructed from thread and segment queries. */
typedef struct { unsigned flags; char *name; int info[3], address, size, priority; } Request;

extern void dma_sync_channel(int, int, int);
extern void debug_printf(const char *, ...);
extern void sceSifInitRpc(int);
extern void sceFsReset(void);
extern void sceSifLoadFileReset(void);
extern int sceSifSyncIop(void);
extern int DIntr(void);
extern void EIntr(void);
extern void *memset(void *, int, unsigned);
extern char *strcat(char *, const char *);
extern int strcmp(char *, char *);
extern char *strcpy(char *, const char *);
extern int strlen(const char *);
extern char *strstr(const char *, const char *);
extern int sceDmaGetChan(int);
extern int sceDmaReset(int);
extern int sceGsResetGraph(int, int, int, int);
extern int sceGsResetPath(void);
extern int sceVpu0Reset(void);
extern void file_server_init(Descriptor *);
extern int fsserve_add_path_rules_from_text(const char *, int);
extern int dma_server_open(int, Descriptor *);
extern int mc_server_init(Request *);
extern char main_sio2man_module_path_text[];
extern char main_sio2d_module_path_text[];
extern char main_mcman_module_path_text[];
extern char main_mcserv_module_path_text[];
extern char main_dbcman_module_path_text[];
extern char main_ds2u_module_path_text[];
extern char main_libsd_module_path_text[];
extern char main_sdrdrv_module_path_text[];
extern char main_cri_adxi_module_path_text[];
extern char main_adxi_module_argument_text[];
extern char main_libsmf2_module_path_text[];
extern char main_sd_call_module_path_text[];
extern char main_cwd_path_rule_text[];
extern char main_bin_path_rule_text[];
extern char main_disc_fallback_path_rule_text[];
extern char main_path_rule_text[];
extern char main_path_rule_text_last_byte;
extern const Prefix main_host_path_prefix_text;
extern const DevicePrefix main_disc_path_prefix_text;
extern const char *main_boot_archive_table[];
extern const char *main_disc_boot_archive_table[];
extern const char main_iop_image_path_text[];
extern const char main_path_definition_file_path_text[];
extern const char main_boot_file_log_text[];
extern const char main_device_match_log_text[];
extern const char main_network_folder_log_text[];
extern const char main_disc_device_name_text[];
extern const char main_no_device_log_text[];
extern const char main_host_current_folder_text[];
extern const char main_path_result_log_text[];
extern const char main_overlay_folder_text[];
extern const char main_bin_path_log_text[];
extern const char main_boot_path_log_text[];
extern const char main_cwd_path_log_text[];
extern const char main_sif_rpc_init_log_text[];
extern const char main_cd_init_log_text[];
extern const char main_cd_init_failed_log_text[];
extern const char main_cd_media_mode_log_text[];
extern const char main_cd_media_mode_ok_text[];
extern const char main_cd_media_mode_failed_text[];
extern const char main_cd_default_module_log_text[];
extern const char main_iop_image_replaced_log_text[];
extern const char main_iop_sync_passed_log_text[];
extern const char main_path_file_missing_log_text[];
extern const char main_stage_rule_source_folder_text[];
extern const char main_stage_rule_disc_prefix_text[];
extern const char main_stage_rule_archive_suffix_text[];
extern const char main_stage_path_rules_log_text[];
extern const char main_path_rules_dump_format_text[];
extern const char main_binary_search_path_log_text[];
extern const char main_regular_path_rules_log_text[];
extern const char main_system_config_file_path_text[];
extern char main_stage_archive_folder_text[];
extern char main_stage_archive_extension_text[];
extern const char main_vif1_dma_server_name_text[];
extern const char main_gif_dma_server_name_text[];
extern const char main_file_server_name_text[];
extern char main_mc_server_name_text[];
extern const PathBuffer main_boot_path_initial_contents;
extern int main_stage_archive_load_request;
extern char main_stage_archive_paths[][128];
extern char main_stage_path_rule_text[];
extern unsigned main_mounted_stage_archive_mask;
extern int main_soft_reset_is_pending;
extern unsigned main_frame_total_hblank_count;
extern unsigned main_frame_work_hblank_count;
extern unsigned main_memory_size_bytes;
extern const Descriptor main_vif1_dma_server_params_template;
extern const Descriptor main_gif_dma_server_params_template;
extern const Descriptor main_file_server_params_template;
extern Request main_mc_server_params_template;

void main_stop_vif0_dma(void) {
    int intr;
    volatile int dummy;
    volatile int mask;
    volatile int val;
    intr = DIntr();
    mask = *(volatile int *)0x1000F520;
    if ((mask & 0x10000) == 0) {
        *(volatile int *)0x1000F590 = mask | 0x10000;
    }
    val = *(volatile int *)0x10008000;
    dummy = *(volatile int *)0x1000E000;
    *(volatile int *)0x10008000 = val & ~0x100;
    *(volatile int *)0x1000F590 = mask & 0xFFFEFFFF;
    if (intr != 0) {
        EIntr();
    }
}

 int main_reset_dma(void) { return sceDmaReset(1); }

/* Volatile device register widths are inferred from the observed accesses. */

void main_reset_gs(void)
{
    sceGsResetPath();
    sceGsResetGraph(0,1,2,0);
    (*(volatile unsigned long long *)0x12001010) = -257;
    (*(volatile unsigned long long *)0x12001080) = 0;
    (*(volatile unsigned long long *)0x12001000) = 3;
    (*(volatile unsigned int *)0x10003010) = 4;
    (*(volatile unsigned long long *)0x12000000) = 0x62;
    (*(volatile unsigned long long *)0x12000020) = 2;
    (*(volatile unsigned long long *)0x12000090) = 0x1000000009000;
    (*(volatile unsigned long long *)0x120000a0) = 0x37f9ff0203228c;
}

/* Volatile device register widths are inferred from the observed accesses. */

void main_reset_vif1(void)
{
    sceVpu0Reset();
    (*(volatile unsigned int *)0x10003c30) = 0;
    (*(volatile unsigned int *)0x10003c20) = 6;
}

void main_start_timers(void) {
    *(volatile int *)0x10000010 = 131;
    *(volatile int *)0x10000810 = 131;
}

void main_init_hardware(void)
{
    main_reset_dma();
    main_reset_gs();
    main_reset_vif1();
    main_start_timers();
}

void main_reset_vif_transfers(void)
{
    main_reset_vif1();
    main_stop_vif0_dma();
}

void main_load_iop_modules(const char *argument) {
    main_init_file_system(argument);
    file_server_load_module(main_sio2man_module_path_text, 0, 0);
    file_server_load_module(main_sio2d_module_path_text, 0, 0);
    file_server_load_module(main_mcman_module_path_text, 0, 0);
    file_server_load_module(main_mcserv_module_path_text, 0, 0);
    file_server_load_module(main_dbcman_module_path_text, 0, 0);
    file_server_load_module(main_ds2u_module_path_text, 0, 0);
    file_server_load_module(main_ds2u_module_path_text, 0, 0);
    file_server_load_module(main_libsd_module_path_text, 0, 0);
    file_server_load_module(main_sdrdrv_module_path_text, 0, 0);
    {
        int r;
        if (sound_is_adxi_only() != 0) {
            r = file_server_load_module(main_cri_adxi_module_path_text, 0x0B, main_adxi_module_argument_text);
        } else {
            file_server_load_module(main_libsmf2_module_path_text, 0, 0);
            file_server_load_module(main_sd_call_module_path_text, 0, 0);
            r = file_server_load_module(main_cri_adxi_module_path_text, 0x0B, main_adxi_module_argument_text);
        }
        file_server_wait_request(r, 0);
    }
}

void main_init_file_system(const char *argument)
{
    extern const char *main_stage_archive_table[];
    extern const char main_path_separator_text[];
    char *alternate;
    const char *config, *media_file;
    int i;
    const char *input;
    const char **table;
    const char *entry, *file, *value;
    char *write;
    int length, extra_files;
    int last;
    PathBuffer path;
    char text[2048];
    Prefix prefix;
    DevicePrefix device;

    extra_files = 0;
    input = argument;
    alternate = main_cwd_path_rule_text;
    config = main_iop_image_path_text;
    media_file = main_path_definition_file_path_text;
    debug_printf(main_boot_file_log_text, input);
    path = main_boot_path_initial_contents;
    for (i = 0; input[i]; ++i) {
        if (input[i] == ':' && input[i - 1] >= '0' && input[i - 1] <= '9')
            break;
    }
    if (input[i] == ':' && input[i - 1] >= '0' && input[i - 1] <= '9') {
        debug_printf(main_device_match_log_text);
        if (input[i + 1] == '\\' && input[i + 2] == '\\') {
            i += 2;
            debug_printf(main_network_folder_log_text);
        }
        ++i;
        strcpy(path.text, input);
        if (strstr(path.text, main_disc_device_name_text) == path.text)
            extra_files = 1;
    } else {
        prefix = main_host_path_prefix_text;
        debug_printf(main_no_device_log_text);
        alternate = main_bin_path_rule_text;
        strcpy(path.text, (const char *)&prefix);
        i = 7;
        strcat(path.text, input);
        last = -1;
        for (; path.text[i]; ++i) {
            if (path.text[i] == '\\')
                path.text[i] = '/';
            if (path.text[i] == '/')
                last = i;
        }
        if (last == -1) {
            strcat(alternate, main_host_current_folder_text);
        } else {
            path.text[last + 1] = 0;
            debug_printf(main_path_result_log_text, path.text);
            strcat(alternate, path.text);
        }
        strcat(alternate, main_overlay_folder_text);
        debug_printf(main_bin_path_log_text, alternate);
        device = main_disc_path_prefix_text;
        strcpy(path.text, device.text);
        i = 8;
        strcpy(path.text, main_path_separator_text);
    }
    debug_printf(main_boot_path_log_text, path.text);
    last = -1;
    for (; path.text[i]; ++i) {
        if (path.text[i] == '\\')
            path.text[i] = '/';
        if (path.text[i] == '/')
            last = i;
    }
    if (last == -1) {
        strcat(main_cwd_path_rule_text, main_host_current_folder_text);
    } else {
        path.text[last + 1] = 0;
        debug_printf(main_path_result_log_text, path.text);
        strcat(main_cwd_path_rule_text, path.text);
    }
    debug_printf(main_cwd_path_log_text, main_cwd_path_rule_text);
    debug_printf(main_sif_rpc_init_log_text);
    sceSifInitRpc(0);
    debug_printf(main_cd_init_log_text);
    switch (cdrom_init(0)) {
    case 0:
        debug_printf(main_cd_init_failed_log_text);
        break;
    case 1:
        debug_printf(main_cd_media_mode_log_text, cdrom_set_media_mode(2) ? main_cd_media_mode_ok_text : main_cd_media_mode_failed_text);
        break;
    case 2:
        debug_printf(main_cd_default_module_log_text);
        break;
    }
    sceSifLoadFileReset();
    sceFsReset();
    fsserve_add_path_rule(main_cwd_path_rule_text);
    fsserve_add_path_rules_from_text(main_disc_fallback_path_rule_text, 20);
    fsserve_reboot_iop(config);
    debug_printf(main_iop_image_replaced_log_text);
    while (!sceSifSyncIop()) {
    }
    debug_printf(main_iop_sync_passed_log_text);
    sceSifInitRpc(0);
    sceSifLoadFileReset();
    sceFsReset();
    fsserve_init_iop_heap();
    debug_printf(main_cd_init_log_text);
    switch (cdrom_init(0)) {
    case 0:
        debug_printf(main_cd_init_failed_log_text);
        break;
    case 1:
        debug_printf(main_cd_media_mode_log_text, cdrom_set_media_mode(2) ? main_cd_media_mode_ok_text : main_cd_media_mode_failed_text);
        break;
    case 2:
        debug_printf(main_cd_default_module_log_text);
        break;
    }
    if (!fsserve_file_exists(media_file)) {
        debug_printf(main_path_file_missing_log_text, media_file);
        main_path_rule_text_last_byte = 0;
        length = strlen(main_path_rule_text);
    } else {
        memset(main_path_rule_text, 0, 4096);
        length = fsserve_load_file_range(media_file, 0, 0, main_path_rule_text, 4096);
    }
    main_path_rule_text[length] = 0;
    fsserve_clear_path_rules();
    table = main_stage_archive_table;
    write = main_stage_path_rule_text;
    while ((entry = *table++) != 0) {
        value = *table++;
        while ((file = *table++) != 0) {
            write += string_copy_get_length(write, main_stage_rule_source_folder_text);
            write += string_copy_get_length(write, entry);
            write += string_copy_get_length(write, main_stage_rule_disc_prefix_text);
            write += string_copy_get_length(write, value);
            write += string_copy_get_length(write, main_path_separator_text);
            write += string_copy_get_length(write, file);
            write += string_copy_get_length(write, main_stage_rule_archive_suffix_text);
        }
    }
    fsserve_add_path_rules_from_text(main_stage_path_rule_text, write - main_stage_path_rule_text);
    debug_printf(main_stage_path_rules_log_text);
    debug_printf(main_path_rules_dump_format_text, main_stage_path_rule_text);
    if (alternate != main_cwd_path_rule_text) {
        fsserve_add_path_rule(alternate);
        debug_printf(main_binary_search_path_log_text, alternate);
    }
    fsserve_add_path_rules_from_text(main_path_rule_text, length);
    debug_printf(main_regular_path_rules_log_text);
    debug_printf(main_path_rules_dump_format_text, main_path_rule_text);
    fsserve_add_path_rule(main_cwd_path_rule_text);
    fsserve_add_path_rules_from_text(main_disc_fallback_path_rule_text, 20);
    if (fsserve_file_exists(main_system_config_file_path_text)) {
        memset(text, 0, sizeof(text));
        fsserve_load_file_range(main_system_config_file_path_text, 0, 0, text, sizeof(text));
        debug_printf(main_path_rules_dump_format_text, text);
    }
    for (table = main_boot_archive_table; *table; ++table) {
        if (fsserve_file_exists(*table))
            fsserve_load_archive(*table);
    }
    if (extra_files) {
        for (table = main_disc_boot_archive_table; *table; ++table) {
            if (fsserve_file_exists(*table))
                fsserve_load_archive(*table);
        }
    }
    fsserve_sort_archive_entries();
}

int main_mount_stage_archives(char *name)
{
    extern char *main_stage_archive_table[];
    extern char main_path_separator_text[];
    char paths[8][128];
    char **list = main_stage_archive_table;
    char *dir, *file, *cursor, *key;
    int count, i, j, stage = 0;
    while ((key = *list++) != 0) {
        dir = *list++;
        count = 0;
        while ((file = *list++) != 0) {
            cursor = paths[count];
            cursor += string_copy_get_length(cursor, main_stage_archive_folder_text);
            cursor += string_copy_get_length(cursor, dir);
            cursor += string_copy_get_length(cursor, main_path_separator_text);
            cursor += string_copy_get_length(cursor, file);
            string_copy_get_length(cursor, main_stage_archive_extension_text);
            ++count;
        }
        if (!strcmp(key, name)) {
            if (main_stage_archive_load_request) {
                if (!file_server_is_request_done(main_stage_archive_load_request, 0)) return 0;
                fsserve_sort_archive_entries();
                main_stage_archive_load_request = 0;
            }
            if (main_mounted_stage_archive_mask & (1u << stage)) return 1;
            for (i = 0, j = 0; i < count; ++j) {
                strcpy(main_stage_archive_paths[i], paths[j]);
                if (fsserve_file_exists(main_stage_archive_paths[i])) ++i;
                else --count;
            }
            for (i = 0; i < count; ++i) main_stage_archive_load_request = file_server_load_archive(main_stage_archive_paths[i]);
            main_mounted_stage_archive_mask |= (1u << stage);
            return 0;
        }
        ++stage;
    }
    return 0;
}

void main_init_system(void)
{
    interrupt_sync_init_all();
    main_init_system_config();
    system_init_hardware();
}

int main_check_soft_reset(void) {
    int ret = 0;
    int active = !global_flag_is_set(1);
    int flag;
    if (active)
        active = pad_is_button_on(0, 2, 3) || pad_is_button_on(0, 2, 0xc3);
    flag = active || global_flag_is_set(10);
    if (flag) {
        main_soft_reset_is_pending = 1;
    }
    if (flag || main_soft_reset_is_pending) {
        if (sound_can_interrupt()) {
            ret = 1;
            main_soft_reset_is_pending = 0;
        }
    }
    return ret;
}

int main(int argc, char **argv)
{
    int running = 1;
    global_flags_reset();
    main_memory_size_bytes = 0x2000000;
    memory_print_segment_sizes();
    sound_set_disc_mode();
    main_init_hardware();
    main_init_system();
    main_start_core_servers();
    graphics_init();
    boot_logo_show();
    main_load_iop_modules(argv[0]);
    system_init_pad_vsync();
    main_start_mc_server();
    memory_segments_init(0);
    memory_segments_allocate();
    adx_mt_start(thread_stack_get_address(7), thread_stack_get_size(7));
    sound_driver_init(0);
    adx_init();
    sound_driver_alloc_iop_buffers();
    adxf_file_set_use_mt(1);
    game_init_startup();
    main_init_game_systems();
    while (running) {
        COUNTER = 0;
        switch (mode_stack_get()) {
        case 0:
            global_flag_clear(19);
            global_flag_clear(20);
            main_reset_vif_transfers();
            graphics_reset();
            main_reset_enemy_work();
            game_init_session();
            global_flag_clear(19);
            mode_stack_set(2);
            break;
        case 2:
            graphics_begin_frame(1);
            COUNTER = 0;
            sound_driver_update();
            game_main_update();
            debug_run_mode_hook(2);
            debug_run_mode_hook(0);
            graphics_finish_frame();
            message_render();
            graphics_wait_transfers();
            game_pause_run();
            effect_packet_reset();
            main_frame_work_hblank_count = COUNTER;
            memory_segments_check_all();
            thread_stacks_check_all();
            vblank_wait_frame_start(0);
            frame_time_update(vblank_get_frame_ticks());
            graphics_next_buffer();
            pad_update_all();
            main_frame_total_hblank_count = COUNTER;
            if (main_check_soft_reset()) mode_stack_set(3);
            break;
        case 3:
            if (file_server_is_request_done(0, 1)) {
                dma_server_wait(1, 0, 1);
                dma_server_wait(2, 0, 1);
                dma_sync_channel(sceDmaGetChan(0), 0, 0);
                global_flag_clear(10);
                mode_stack_set(0);
                if (global_flag_is_set(17)) running = 0;
            }
            break;
        case 4: break;
        }
    }
    return 0;
}

int main_start_servers(void)
{
    thread_change_priority(thread_get_id(), 32);
    intc_sync_open(2);
    intc_sync_open(3);
    {
        Descriptor first __attribute__((aligned(16))) = main_vif1_dma_server_params_template;
        Descriptor second __attribute__((aligned(16))) = main_gif_dma_server_params_template;
        Descriptor third __attribute__((aligned(16)));

        first.name = main_vif1_dma_server_name_text;
        first.field2 = command_queue_get_server_object(0);
        first.field3 = command_queue_get_server_buffer(0);
        first.field4 = command_queue_get_server_length(0);
        first.field5 = thread_stack_get_address(1);
        first.field6 = thread_stack_get_size(1);
        first.field7 = 6;

        second.name = main_gif_dma_server_name_text;
        second.field2 = command_queue_get_server_object(1);
        second.field3 = command_queue_get_server_buffer(1);
        second.field4 = command_queue_get_server_length(1);
        second.field5 = thread_stack_get_address(2);
        second.field6 = thread_stack_get_size(2);
        second.field7 = 6;
        dma_server_open(1, &first);
        dma_server_open(2, &second);

        third = main_file_server_params_template;
        third.name = main_file_server_name_text;
        third.field2 = command_queue_get_server_object(2);
        third.field3 = command_queue_get_server_buffer(2);
        third.field4 = command_queue_get_server_length(2);
        third.field5 = thread_stack_get_address(3);
        third.field6 = thread_stack_get_size(3);
        third.field7 = 28;
        file_server_init(&third);
    }
    vblank_start_threads(3, 3);
    return 1;
}

 int main_start_core_servers(void) { main_start_servers(); return 1; }

int main_start_mc_server(void)
{
    Request r = main_mc_server_params_template;
    r.name = main_mc_server_name_text;
    r.info[0] = command_queue_get_server_object(3);
    r.info[1] = command_queue_get_server_buffer(3);
    r.info[2] = command_queue_get_server_length(3);
    r.address = thread_stack_get_address(4);
    r.size = thread_stack_get_size(4);
    r.priority = 26;
    mc_server_init(&r);
    return 1;
}
