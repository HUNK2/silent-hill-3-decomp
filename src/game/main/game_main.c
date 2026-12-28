/* main/game_main: 0x00193f10 to 0x00195a30. The grouping is well supported. */

#include "basic.h"
#include "game/main/game_main.h"
#include "game/camera/camera_modes.h"
#include "game/character/character_core.h"
#include "game/character/character_data_load.h"
#include "game/character/character_draw_all.h"
#include "game/character/character_spawn.h"
#include "game/collision/collision_attack.h"
#include "game/collision/collision_body.h"
#include "game/combat/battle_interface.h"
#include "game/cutscene/cutscene_play.h"
#include "game/debug/debug_mode_hooks.h"
#include "game/effect/effect_packet_queue.h"
#include "game/effect/effect_system.h"
#include "game/effect/fog_draw.h"
#include "game/effect/fog_particles.h"
#include "game/effect/light_lens_flare.h"
#include "game/effect/screen_fade.h"
#include "game/effect/screen_filter.h"
#include "game/enemy/enemy_manager.h"
#include "game/event/event_common.h"
#include "game/event/event_flags.h"
#include "game/event/event_main.h"
#include "game/file/file_server_requests.h"
#include "game/graphics/dma_server.h"
#include "game/graphics/draw_packet_list.h"
#include "game/graphics/frame_draw.h"
#include "game/graphics/graphics_frame.h"
#include "game/graphics/gs_display.h"
#include "game/graphics/picture_2d.h"
#include "game/graphics/vblank_sync.h"
#include "game/input/pad_manager.h"
#include "game/inventory/inventory.h"
#include "game/inventory/item_menu_run.h"
#include "game/lighting/flashlight.h"
#include "game/lighting/shadow_composite.h"
#include "game/main/deferred_callbacks.h"
#include "game/main/frame_time.h"
#include "game/main/game_init.h"
#include "game/main/game_timer.h"
#include "game/main/global_flags.h"
#include "game/main/main.h"
#include "game/main/mode_stack.h"
#include "game/map/map_file_loader.h"
#include "game/map/map_resource_callbacks.h"
#include "game/map/map_screen.h"
#include "game/map/room_lookup.h"
#include "game/menu/coming_soon_screen.h"
#include "game/menu/game_over_screen.h"
#include "game/menu/memo_screen.h"
#include "game/menu/message_file.h"
#include "game/menu/message_text.h"
#include "game/menu/options_screen.h"
#include "game/menu/player_gauges.h"
#include "game/menu/result_screen.h"
#include "game/menu/title_menu.h"
#include "game/movie/movie_player.h"
#include "game/player/player_main.h"
#include "game/save/game_data.h"
#include "game/save/save_data.h"
#include "game/save/save_menu.h"
#include "game/sound/adx_file.h"
#include "game/sound/radio_noise.h"
#include "game/sound/sd_sound_control.h"
#include "game/sound/stage_sound_control.h"
#include "game/texture/area_texture_select.h"
#include "game/texture/noise_texture_layers.h"

#define CHECK(n) ((event_flags_0[(n) >> 5] >> ((n) & 31)) & 1)
#define SET(n) (event_flags_0[(n) >> 5] |= 1u << ((n) & 31))
#define CLEAR(n) (event_flags_0[(n) >> 5] &= ~(1u << ((n) & 31)))
/* Modal display loop. State meanings and helper prototypes inferred from register use. */

#define EMIT(value) ((draw_packet_write_cursor += 1)[-1] = (value))

extern int debug_printf(int, ...);
extern void gs_packet_open(u64,u64,int,int);
extern void message_set_color(unsigned char, unsigned char, unsigned char, unsigned char);
extern void player_get_position(float *);
extern float math_sin(float);
extern int map_resource_get_state(int, void **, void *);
extern int movie_player_get_movie_number(void);
extern int movie_player_get_from_title(void);
extern int map_screen_get_from_menu(void);
extern int options_get_return_target(void);
extern int save_data_get_request_type(void);
extern unsigned char game_main_init_global_log_text[];
extern unsigned char game_main_init_map_log_text[];
extern int game_main_background_draw_is_enabled;
extern int game_pause_band_half_height;
extern int game_loading_noise_is_running;
extern u64 *draw_packet_write_cursor;
extern unsigned event_flags_0[];
extern int game_main_previous_map_area;
extern int game_pause_is_active;
extern int game_pause_state;
extern int game_main_boot_card_check_was_started;
extern float game_pause_blink_seconds;
extern float game_loading_noise_delay_seconds;
extern int game_loading_is_in_progress;
extern unsigned int game_loading_noise_is_skipped_alt;
extern int game_loading_noise_is_skipped;
extern int sound_seq_bank_is_loading;
extern int sound_seq_state;

/* SH3_RODATA 0x003bef00 */
int game_main_load_start(void)
{
    int done, stage;
    float position[4];
    mode_stack_push();
    done = 0;
    switch (mode_stack_get()) {
    case 0:
        if (!main_mount_stage_archives(map_get_area_name(map_get_area()))) break;
        mode_stack_advance();
    case 1:
        player_reset_on_room_load();
        radio_noise_reset();
        battle_reset_frame_lists();
        stage_sound_stop_before_connect();
        mode_stack_advance();
    case 2:
        if (sound_stream_is_not_fading(2) && !sound_seq_bank_is_loading && sound_seq_state != 4)
            mode_stack_advance();
        break;
    case 3:
        if (!adx_streams_are_buffered()) break;
        adx_set_reload_sector(1);
        mode_stack_advance();
    case 4:
        mode_stack_advance();
    case 5:
        effect_system_init();
        effect_system_start_stage_effects();
        mode_stack_advance();
    case 6:
        area_texture_update();
        mode_stack_advance();
    case 7:
        event_load_stage_program();
        mode_stack_advance();
    case 8:
        if (!file_server_is_request_done(0, 1)) break;
        event_set_stage_table();
        stage = map_get_area();
        player_get_position(position);
        if (map_file_set_stage(stage)) {
            map_screen_forget_pictures();
            fog_particles_init();
        }
        map_file_set_position(position);
        mode_stack_advance();
    case 9:
        if (!map_load_step(1, 1)) break;
        game_main_init_global();
        mode_stack_advance();
    case 10:
        game_main_init_map();
        mode_stack_advance();
    case 11:
        if (stage_sound_apply_reverb()) mode_stack_advance();
        break;
    default:
        adx_set_reload_sector(0);
        done = 1;
    }
    mode_stack_pop();
    return done;
}

int game_main_reload_step(void) {
    int ret;
    mode_stack_push();
    ret = 0;
    switch (mode_stack_get()) {
    case 0:
        if (adx_streams_are_buffered() == 0) {
            break;
        }
        adx_set_reload_sector(1);
        mode_stack_advance();
    case 1:
        if (character_data_load_update() == 0) {
            break;
        }
        mode_stack_advance();
    case 2:
        if (message_load_area_file() == 0) {
            break;
        }
        mode_stack_advance();
    case 3:
        if (stage_sound_load_stage_se() == 0) {
            break;
        }
        mode_stack_advance();
    case 4:
        if (stage_sound_load_enemy_se() == 0) {
            break;
        }
        mode_stack_advance();
    default:
        character_create_weapon_and_mirrors();
        if (global_flag_is_set(0xf) != 0) {
            character_resume_suspended_enemies();
            global_flag_clear(0xf);
        }
        game_init_after_load();
        map_resource_apply_cam_list();
        adx_set_reload_sector(0);
        ret = 1;
        break;
    }
    mode_stack_pop();
    return ret;
}

void game_main_init_global(void)
{
    int lVar1;
    int uVar2;
    int lVar3;

    lVar3 = (int)game_main_previous_map_area;
    lVar1 = map_get_area();
    if (lVar3 != lVar1) {
        debug_printf((int)game_main_init_global_log_text);
        uVar2 = map_get_area();
        character_delete_enemies_on_map_change(uVar2, (int)game_main_previous_map_area);
        uVar2 = map_get_area();
        game_main_previous_map_area = (int)uVar2;
        game_area_change_hook_empty();
    }
}

void game_main_init_map(void)
{
    debug_printf((int)game_main_init_map_log_text);
    flashlight_set_by_room();
    game_init_map();
}

/* SH3_RODATA 0x003bef30 */
int game_main_reload_map(int a0) {
    int ret;
    int saved;
    int t;
    float buf[4] __attribute__((aligned(16)));
    mode_stack_push();
    saved = a0;
    ret = 0;
    switch (mode_stack_get()) {
    case 0:
        if (!saved) {
            mode_stack_set(5);
            break;
        }
    case 1:
        if (adx_streams_are_buffered()) {
            adx_set_reload_sector(1);
            mode_stack_advance();
            goto case2;
        }
        mode_stack_push();
        t = mode_stack_get();
        switch (t) {
        case 0:
        case 0x3c:
            mode_stack_set(1);
            break;
        }
        mode_stack_advance();
        mode_stack_pop();
        break;
    case 2:
    case2:
        if (!file_server_is_request_done(0, 1))
            break;
        else {
            int x = map_get_area();
            player_get_position(buf);
            map_file_set_stage(x);
            map_file_set_position(buf);
            mode_stack_advance();
        }
    case 3:
        if (!map_load_step(1, 1))
            break;
        map_resource_apply_cam_list();
        mode_stack_advance();
    case 4:
        adx_set_reload_sector(0);
        mode_stack_advance();
    case 5:
        t = global_flag_is_set(0xf);
        ret = 1;
        if (!t)
            break;
        event_end_movie();
    default:
        ret = 1;
        break;
    }
    mode_stack_pop();
    return ret;
}

/* SH3_RODATA 0x003bef50 */
/* SH3_RODATA 0x003bef70 */
void game_main_update(void)
{
    float pos[4];
    int status, next, transition;
    void *data;
    mode_stack_push();
    switch (mode_stack_get()) {
    case 0:
        game_loading_update_noise(0);
        event_reset();
        inventory_reset();
        event_flags_clear();
        character_ensure_player();
        mode_stack_advance();
        map_resource_release_all();
        picture_init();
        global_flag_clear(7);
        global_flag_clear(5);
        if (!game_main_boot_card_check_was_started) {
            game_main_boot_card_check_was_started = 1;
            mode_stack_set(21);
            break;
        }
    case 1:
        game_loading_update_noise(0);
        status = title_update();
        if (status != 1) mode_stack_set(status);
        debug_run_mode_hook(1);
        frame_draw_submit_packets();
        break;
    case 2:
        game_loading_update_noise(1);
        if (game_main_load_start()) {
            mode_stack_advance();
            camera_reset(0);
        }
        break;
    case 3:
        game_loading_update_noise(1);
    case 7:
        if (!game_main_reload_step()) break;
        if (mode_stack_get() == 3) stage_sound_fade_marked_streams();
        mode_stack_advance();
        global_flag_set(18);
        break;
    case 8:
        if (!screen_fade_get_state(0)) break;
        if (screen_fade_get_state(7)) screen_fade_start(13, 0.8f);
        else if (screen_fade_get_state(6)) screen_fade_start(9, 0.8f);
        else screen_fade_start(5, 0.8f);
        message_reset_style();
        mode_stack_set(4);
    case 4:
        if (!map_load_step(2, 1)) {
            game_loading_update_noise(1);
            break;
        }
        global_flag_clear(12);
        global_flag_clear(2);
        mode_stack_advance();
    case 5:
        if (!map_load_step(2, 0)) {
            while (!map_load_step(2, 1)) {}
        } else game_loading_update_noise(0);
        deferred_callback_run_numbered(0);
        if (!global_flag_is_set(2)) {
            frame_draw_update_view();
            if (!global_flag_is_set(5)) {
                player_get_position(pos);
                map_file_set_position(pos);
            }
            if (game_main_background_draw_is_enabled) frame_draw_background();
            character_draw_all();
            deferred_callback_run_numbered(1);
            debug_run_mode_hook(3);
            collision_begin_frame();
            battle_begin_attack_frame();
            effect_system_update();
            effect_packet_send_group(0);
            shadow_composite_draw_frame();
            fog_save_camera();
        }
        debug_run_mode_hook(4);
        effect_packet_send_group(1);
        global_flags_clear_frame();
        gauge_show_player();
        status = event_update();
        if (option_get_life_display() != 1 || global_flag_is_set(6) || global_flag_is_set(2)) gauge_hide_player();
        if (status != 5) {
            mode_stack_set(status);
            collision_begin_frame();
            switch (status) {
            case 19: screen_fade_start(11, 2.4f); break;
            case 6:
                screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
                screen_filter_request_snapshot();
                break;
            }
        } else {
            if (!global_flag_is_set(6) && !global_flag_is_set(18) && !cutscene_is_loading()) game_pause_check();
            if (!global_flag_is_set(5)) {
                if (!global_flag_is_set(7)) {
                    character_update_placement_by_distance();
                    battle_reset_targets();
                    character_run_update_callbacks();
                    enemy_update_all();
                    collision_body_update_all();
                    character_update_all_animations();
                    character_run_late_callbacks();
                    battle_update_attacks();
                    collision_attack_update();
                } else character_update_all_animations();
            } else {
                character_run_cutscene_callbacks();
                character_update_all_cutscene_poses();
                character_run_cutscene_late_callbacks();
            }
        }
        global_flag_clear(18);
        if (!global_flag_is_set(2)) {
            frame_draw_transparent();
            lens_flare_draw();
        } else frame_draw_submit_packets();
        debug_run_mode_hook(1);
        effect_packet_send_group(2);
        switch (status) {
        case 2: event_place_player_at_entry(); break;
        case 5: break;
        }
        break;
    case 6:
        switch (item_menu_run()) {
        case 0: break;
        case 1: mode_stack_set(7); break;
        case 2: map_screen_set_from_menu(1); mode_stack_set(9); break;
        case 3: mode_stack_set(10); break;
        case 4: options_set_return_target(1); mode_stack_set(14); break;
        }
        frame_draw_submit_packets();
        break;
    case 9:
        if (map_screen_run()) {
            if (map_screen_get_from_menu() == 1) mode_stack_set(6);
            else mode_stack_set(5);
        }
        debug_run_mode_hook(1);
        frame_draw_submit_packets();
        break;
    case 10:
        if (memo_screen_run()) mode_stack_set(6);
        debug_run_mode_hook(1);
        frame_draw_submit_packets();
        break;
    case 14:
        if (options_screen_run()) {
            if (!options_get_return_target()) {
                if (global_flag_is_set(14)) {
                    global_flag_clear(14);
                    save_data_set_request_type(3);
                    mode_stack_set(19);
                } else mode_stack_set(1);
            } else if (options_get_return_target() == 2) mode_stack_set(5);
            else if (global_flag_is_set(14)) {
                global_flag_clear(14);
                save_data_set_request_type(4);
                mode_stack_set(19);
            } else mode_stack_set(6);
        }
        debug_run_mode_hook(1);
        frame_draw_submit_packets();
        break;
    case 11:
        collision_begin_frame();
        status = event_update();
        if (status != 11) mode_stack_set(status);
        frame_draw_submit_packets();
        break;
    case 12:
        if (screen_fade_get_state(5)) screen_fade_start(2, 0.0f);
        if (screen_fade_get_state(6)) screen_fade_start(6, 0.0f);
        if (screen_fade_get_state(7)) screen_fade_start(10, 0.0f);
        if (sound_suspend(movie_player_get_movie_number())) {
            map_screen_forget_pictures();
            mode_stack_set(13);
        }
        break;
    case 13:
        status = 0;
        mode_stack_push();
        switch (mode_stack_get()) {
        case 0:
            screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
            map_file_set_stage(99);
            mode_stack_advance();
            graphics_clear_color_start_fade();
            break;
        case 1:
            if (!map_load_step(2, 0)) break;
            mode_stack_advance();
        case 2:
            if (!map_load_step(2, 1)) break;
            map_resource_get_state(2, &data, 0);
            if (!data) break;
            movie_player_prepare(data);
            mode_stack_advance();
        case 3:
            movie_player_play();
            mode_stack_advance();
            break;
        case 4:
            sound_resume(1);
            screen_fade_start(3, 1.2f);
            mode_stack_advance();
            graphics_clear_color_end_fade();
        default:
            if (game_main_reload_map(movie_player_get_from_title() == 0 && !CHECK(890))) status = 1;
            break;
        }
        mode_stack_pop();
        if (status) {
            screen_fade_start(5, 0.8f);
            if (!movie_player_get_from_title()) {
                if (CHECK(890)) {
                    screen_fade_start(2, 0.0f);
                    result_set_next_mode(19);
                    mode_stack_set(22);
                } else {
                    screen_fade_start(2, 0.0f);
                    global_flag_set(18);
                    mode_stack_set(4);
                }
            } else mode_stack_set(1);
        }
        break;
    case 16:
        if (game_over_screen_run()) {
            if (global_flag_is_set(14)) {
                global_flag_clear(14);
                save_data_set_request_type(6);
                mode_stack_set(19);
            } else global_flag_set(10);
        }
        frame_draw_submit_packets();
        break;
    case 17:
        if (coming_soon_screen_run()) global_flag_set(10);
        frame_draw_submit_packets();
        break;
    case 18:
        global_flag_set(1);
        switch (save_menu_run_load(0)) {
        case 0: break;
        case 2:
            if (screen_fade_get_state(5) || screen_fade_get_state(0)) {
                screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
                global_flag_clear(1);
                if (CHECK(890)) {
                    result_set_next_mode(mode_stack_get());
                    mode_stack_set(22);
                } else mode_stack_set(2);
            }
            break;
        case 1: default:
            global_flag_clear(1);
            mode_stack_set(24);
            break;
        }
        frame_draw_submit_packets();
        break;
    case 19: case 20: case 25:
        next = -1;
        transition = 3;
        global_flag_set(1);
        switch (save_data_get_request_type()) {
        case 0: case 5: default:
            status = save_menu_run_clear_save(mode_stack_get() == 25);
            break;
        case 1:
            status = save_menu_run_save(0);
            transition = 11;
            next = 7;
            break;
        case 3: status = save_menu_run_system_save(0); next = 1; break;
        case 2: status = save_menu_run_system_save(1); next = 1; break;
        case 4: status = save_menu_run_system_save(2); next = 6; break;
        case 6: status = save_menu_run_system_save(3); break;
        }
        switch (status) {
        case 0: break;
        case 3: case 1: case 2: default:
            if (screen_fade_get_state(0)) {
                screen_fade_start(transition, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
                global_flag_clear(1);
                if (next < 0) mode_stack_set(24);
                else mode_stack_set(next);
            }
            break;
        case 4:
            if (screen_fade_get_state(0)) mode_stack_set(25);
            break;
        }
        frame_draw_submit_packets();
        break;
    case 24:
        if (screen_fade_get_state(0)) global_flag_set(10);
        frame_draw_submit_packets();
        break;
    case 21:
        global_flag_set(1);
        switch (save_menu_run_load(1)) {
        case 0: break;
        case 2: case 1:
            if (screen_fade_get_state(0)) {
                screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
                global_flag_clear(1);
                mode_stack_set(1);
            }
            break;
        }
        frame_draw_submit_packets();
        break;
    case 22: case 23:
        if (result_screen_run()) {
            status = result_get_next_mode();
            switch (status) {
            case 18: case 20: mode_stack_set(status); break;
            default: mode_stack_set(status); break;
            }
        }
        frame_draw_submit_packets();
        break;
    case 15: default: break;
    }
    stage_sound_update();
    screen_fade_update();
    message_update_style_reset();
    game_timer_update();
    game_main_loop_end_hook_empty();
    mode_stack_pop();
}

void game_pause_clear(void) { game_pause_is_active=0; game_pause_state=0; }

void game_pause_check(void)
{
    int lVar1;

    game_pause_clear();
    lVar1 = global_flag_is_set(6);
    if (lVar1 == 0) {
        lVar1 = pad_is_ready(0);
        if (lVar1 == 0) {
            game_pause_is_active = 1;
            game_pause_state = 1;
        }
        else {
            lVar1 = pad_is_action_on(0,1,0x8000);
            if (lVar1 != 0) {
                game_pause_is_active = 1;
                game_pause_state = 2;
            }
        }
    }
}

void game_pause_run(void)
{
    int active = 0;
    unsigned char intensity;
    if (game_pause_is_active) {
        sound_queued_stream_pause();
        active = 1;
    }
    while (game_pause_is_active) {
        vblank_wait_frame_start(0);
        pad_update_all();
        message_reset_style();
        if (global_flag_is_set(16)) game_pause_blink_seconds += 1.0f / 25.0f;
        else game_pause_blink_seconds += 1.0f / 30.0f;
        intensity = (int)(64.0f + 64.0f * math_sin(3.14159265f * (2.0f * game_pause_blink_seconds) / 4.0f));
        message_set_color(intensity, intensity, intensity, 128);
        if (game_pause_state) switch (game_pause_state) {
        case 1:
            message_show((void *)((int)message_get_common_file()), 22);
            game_pause_band_half_height = 48;
            if (pad_is_ready(0)) game_pause_state = 2;
            break;
        case 2:
            message_show((void *)((int)message_get_common_file()), 21);
            if (pad_is_ready(0)) {
                if (pad_is_action_on(0, 1, 0x8000)) {
                    game_pause_clear();
                    message_reset_style();
                    game_pause_blink_seconds = 0.0f;
                    game_pause_band_half_height = 16;
                }
                if (pad_is_button_on(0, 2, 3) || pad_is_button_on(0, 2, 0xc3)) {
                    global_flag_set(10);
                    game_pause_clear();
                }
            } else game_pause_state = 1;
            break;
        }
        draw_packet_reset();
        gs_packet_open(0x1000000000008000ULL, 14, -65536, 0);
        EMIT(0x30003);
        EMIT(0x47);
        EMIT((u64)gs_display_get_shown_page() | 0x80000);
        EMIT(0x4c);
        EMIT(6);
        EMIT(0);
        EMIT(0x80000000ULL);
        EMIT(1);
        EMIT(0xff0000007000ULL | ((u64)((2048 - game_pause_band_half_height) * 16) << 16));
        EMIT(5);
        EMIT(0xff0000009000ULL | ((u64)((2048 + game_pause_band_half_height) * 16) << 16));
        EMIT(5);
        gs_packet_close();
        frame_draw_submit_packets();
        message_render();
        dma_server_wait(1, 0, 1);
        dma_server_wait(2, 0, 1);
    }
    if (active) {
        vblank_wait_frame_start(0);
        sound_queued_stream_start();
        global_flag_clear(2);
        gs_display_previous_buffer();
    }
}

void game_loading_update_noise(int active) {
    if (active) {
        if (!game_loading_is_in_progress) {
            game_loading_noise_delay_seconds = 0.0f;
            active = 0;
            game_loading_is_in_progress = 1;
        } else if (game_loading_noise_delay_seconds < 4.0f) {
            active = 0;
            game_loading_noise_delay_seconds += frame_get_seconds();
        }
    } else if (game_loading_is_in_progress) {
        game_loading_is_in_progress = 0;
    }

    if (active) {
        if (!game_loading_noise_is_running) {
            game_loading_noise_is_running = 1;
            if (!game_loading_noise_is_skipped) {
                loading_noise_start();
            }
        }
    } else if (game_loading_noise_is_running) {
        loading_noise_stop();
        game_loading_noise_is_running = 0;
        game_loading_noise_is_skipped = 0;
    }
}

void game_loading_skip_noise(void) { game_loading_noise_is_skipped_alt = 1; }
