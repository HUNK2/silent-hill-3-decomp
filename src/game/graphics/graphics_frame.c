/* graphics/graphics_frame: 0x001d8fb0 to 0x001d9a40. The grouping is likely. */

#include "game/graphics/graphics_frame.h"
#include "game/animation/cluster_animation.h"
#include "game/animation/skeleton_pool.h"
#include "game/camera/view_matrix.h"
#include "game/character/character_model_pool.h"
#include "game/character/character_objects.h"
#include "game/character/character_packet_buffers.h"
#include "game/cutscene/cutscene_screen_effects.h"
#include "game/effect/effect_packet_queue.h"
#include "game/effect/light_lens_flare.h"
#include "game/effect/screen_fade_draw.h"
#include "game/effect/screen_filter.h"
#include "game/graphics/character_visibility.h"
#include "game/graphics/dma_list.h"
#include "game/graphics/dma_server.h"
#include "game/graphics/draw_packet_list.h"
#include "game/graphics/gs_display.h"
#include "game/graphics/screen_tile_layer.h"
#include "game/graphics/vif_dma_channels.h"
#include "game/graphics/vram_setup.h"
#include "game/lighting/environment_light.h"
#include "game/lighting/flashlight.h"
#include "game/lighting/light_manager.h"
#include "game/lighting/shadow_settings.h"
#include "game/lighting/shadow_volume.h"
#include "game/main/global_flags.h"
#include "game/map/background_model.h"
#include "game/map/background_node.h"
#include "game/map/background_visibility.h"
#include "game/map/map_draw_records.h"
#include "game/map/map_vu_program.h"
#include "game/memory/asc_heap.h"
#include "game/memory/work_buffers.h"
#include "game/model/model_draw_setup.h"
#include "game/stage/scene_environment.h"
#include "game/texture/background_texture.h"
#include "game/texture/character_texture_requests.h"
#include "game/texture/noise_texture_layers.h"
#include "game/texture/texture_resource.h"
#include "game/texture/texture_upload.h"
#include "game/unknown/unknown_001d1d80.h"

extern void memset(void *, int, int);
extern void map_vu_update_view(void *, void *, void *);
extern int scene_set_background_color(float *);
extern void screen_fade_get_color(float *);
extern void *dma_list_finish(void);
extern void gs_display_set_clear_color(unsigned, unsigned, unsigned, unsigned);
extern void *screen_filter_draw(void *);
extern void *noise_layer_update(void *);
extern unsigned char graphics_clear_color_fade_state_alt;
extern unsigned char graphics_saved_background_color_alt[];
extern float graphics_saved_background_color[4];

void graphics_begin_buffer(int arg0)
{
    int lVar1;
    int uVar2;

    graphics_clear_color_update();
    dma_list_reset();
    if (!((arg0 == 0) || (lVar1 = global_flag_is_set(2), lVar1 == 0))) {
        gs_display_begin_frame(1);
    }
    else {
        gs_display_begin_frame(0);
    }
    uVar2 = (int)gs_display_get_state_packet();
    dma_list_add_packet((void *)uVar2);
    uVar2 = (int)dma_list_finish();
    dma_server_queue_packet(1, (void *)uVar2);
    character_texture_apply_requests();
}

void graphics_update_background_view(void)
{
    unsigned char auStack_c0 [64];
    unsigned char auStack_80 [64];
    unsigned char auStack_40 [64];

    scene_update_projection();
    background_set_view_matrix();
    scene_get_world_screen_matrix(auStack_c0);
    scene_get_world_clip_matrix(auStack_80);
    scene_get_clip_screen_matrix(auStack_40);
    map_vu_update_view(auStack_c0, auStack_80, auStack_40);
}

void graphics_begin_frame(int arg0)
{
    graphics_begin_buffer(arg0);
    texture_slot_cache_reset();
    gs_display_update_draw_env_copy();
    draw_packet_reset();
    shadow_begin_frame();
}

void graphics_finish_frame(void)
{
    int uVar1;
    int lVar2;
    int uVar3;

    uVar1 = (int)dma_list_get_buffer_end();
    uVar1 = screen_tile_draw_second_pass(uVar1);
    cutscene_effect_run_late();
    uVar1 = (int)screen_filter_draw((void *)uVar1);
    uVar1 = (int)noise_layer_update((void *)uVar1);
    uVar1 = screen_filter_draw_bars(uVar1);
    lVar2 = global_flag_is_set(2);
    if ((lVar2 == 0) && (lVar2 = global_flag_is_set(5), lVar2 == 0)) {
        effect_packet_send_group(3);
    }
    uVar1 = (int)screen_fade_draw_overlay((void *)uVar1);
    gs_display_begin_output();
    uVar3 = (int)dma_list_finish();
    dma_server_queue_packet(1, (void *)uVar3);
    uVar1 = screen_output_draw_final(uVar1);
    loading_noise_draw(uVar1);
    screen_output_swap_bank();
}

void graphics_wait_transfers(void)
{
    dma_server_wait(2, 0, 1);
    dma_server_wait(1, 0, 1);
}

 void graphics_next_buffer(void) { gs_display_next_buffer(); }

void graphics_clear_color_reset(void)
{
    extern signed char graphics_clear_color_fade_state;
    graphics_clear_color_fade_state = 0;
    memset(graphics_saved_background_color_alt, 0, 16);
}

void graphics_clear_color_start_fade(void)
{
    extern unsigned char graphics_clear_color_fade_state;
    unsigned char value0;

    value0 = graphics_clear_color_fade_state;
    if (value0 == 0) {
        graphics_clear_color_fade_state = 1;
    }
}

void graphics_clear_color_end_fade(void)
{
    extern unsigned char graphics_clear_color_fade_state;
    unsigned char value0;

    value0 = graphics_clear_color_fade_state;
    if (value0 != 0) {
        graphics_clear_color_fade_state = 3;
    }
}

void graphics_clear_color_update(void) {
    float tmp[4];
    switch (graphics_clear_color_fade_state_alt) {
    case 0:
        break;
    case 1:
        scene_get_background_color(graphics_saved_background_color);
        graphics_clear_color_fade_state_alt = 2;
        /* fallthrough */
    case 2:
        screen_fade_get_color(tmp);
        scene_set_background_color(tmp);
        gs_display_set_clear_color((int)tmp[0], (int)tmp[1], (int)tmp[2], (int)tmp[3]);
        break;
    case 3:
        scene_set_background_color(graphics_saved_background_color);
        gs_display_set_clear_color((int)graphics_saved_background_color[0], (int)graphics_saved_background_color[1], (int)graphics_saved_background_color[2], (int)graphics_saved_background_color[3]);
        graphics_clear_color_fade_state_alt = 0;
        break;
    }
}

void graphics_init(void)
{
    int lVar1;

    gs_display_init(0, 1, 0x200, 0x200, 2, 0x3a, 1);
    gs_display_init_shadow_env(0x200, 0x200, 2, 0x3a, 1);
    gs_display_init_shadow_work_buffers(0x100, 0x100, 0x3a);
    gs_display_init_state_packets();
    gs_display_update_draw_env_copy();
    screen_output_init();
    screen_filter_init();
    texture_pool_init();
    light_init();
    flashlight_init();
    vif0_dma_init();
    vif1_dma_init();
    model_draw_init_constants();
    asc_heap_init();
    shadow_init();
    graphics_init_hook_empty();
    background_init_slots();
    background_node_init_pool();
    background_material_init_pool();
    background_transparent_record_init_pool();
    background_init_slot_textures();
    character_packet_init(0);
    character_model_init_pool();
    character_init_pool();
    skeleton_pool_init();
    cluster_anim_init();
    character_data_store_segment_address();
    character_visibility_init();
    work_buffer_clear_transparent_lists();
    vram_upload_highlight_texture();
    vram_clear_frame_buffers();
    lens_flare_init_texture();
    lens_flare_reset();
    noise_layer_init_all();
    texture_resource_reset();
    map_vu_init();
    scene_clear_file_id();
    scene_init_view();
    graphics_clear_color_reset();
    lVar1 = global_flag_is_set(0x10);
    if (lVar1 != 0) {
        graphics_init_display_pal();
    }
    else {
        graphics_init_display_ntsc();
    }
}

void graphics_reset(void)
{
    screen_output_init();
    screen_filter_init();
    gs_display_update_draw_env_copy();
    work_buffer_init_map_addresses();
    background_init_slot_textures();
    texture_pool_init();
    texture_resource_reset();
    light_init();
    flashlight_init();
    noise_layer_init_all();
    lens_flare_init_texture();
    lens_flare_reset();
    map_vu_init();
    vif0_dma_init();
    vif1_dma_init();
    asc_heap_init();
    background_texture_reset();
    background_init_slots();
    background_node_init_pool();
    background_material_init_pool();
    background_transparent_record_init_pool();
    work_buffer_clear_transparent_lists();
    character_packet_init(0);
    character_model_init_pool();
    character_init_pool();
    skeleton_pool_init();
    cluster_anim_init();
    character_data_store_segment_address();
    work_buffer_init_map_addresses();
    map_kg2_lv_clear_loaded();
    shadow_init();
    graphics_init_hook_empty();
    scene_clear_file_id();
    scene_init_view();
    graphics_clear_color_reset();
}

void graphics_set_default_projection(void)
{
    int iVar1;
    float fVar2;

    iVar1 = global_flag_is_set(0x10);
    if (iVar1 == 0) {
        scene_set_screen_scale_x(0.88f);
        scene_set_screen_scale_y(1.0f);
    }
    else {
        scene_set_screen_scale_x(0.88f);
        scene_set_screen_scale_y(1.15f);
    }
    scene_set_screen_distance(448.0f);
    scene_set_screen_center_x(2048.0f);
    scene_set_screen_center_y(2048.0f);
    iVar1 = global_flag_is_set(0x14);
    if (iVar1 != 0) {
        fVar2 = scene_get_screen_distance();
        camera_set_screen_distance(fVar2);
    }
}

void graphics_reset_scene(void)
{
    graphics_load_scene_settings(-1, 0);
}

void graphics_init_display_pal(void)
{
    gs_display_init(0, 1, 512, 512, 2, 0x3a, 1);
    scene_set_screen_width(512.0f);
    scene_set_screen_height(448.0f);
    scene_init_view();
    character_visibility_init();
}

void graphics_init_display_ntsc(void)
{
    gs_display_init(0, 1, 512, 512, 2, 0x3a, 1);
    scene_set_screen_width(512.0f);
    scene_set_screen_height(512.0f);
    scene_init_view();
    character_visibility_init();
}

void graphics_apply_scene_colors(int unused1)
{
    float color[4];
    scene_get_background_color(color);
    gs_display_set_clear_color(color[0],color[1],color[2],color[3]);
    scene_get_fog_color(color);
    gs_display_set_fog_color(color[0],color[1],color[2]);
}

void graphics_load_scene_settings(int unused1, int unused2)
{
    environment_clear_colors();
    light_init();
    scene_load_settings(0, 0, 16);
    graphics_apply_scene_colors(1);
    light_load_scene();
}
