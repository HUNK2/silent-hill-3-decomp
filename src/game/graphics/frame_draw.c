/* graphics/frame_draw: 0x001ab310 to 0x001ab5b0. The grouping is likely. */

#include "vector.h"
#include "game/graphics/frame_draw.h"
#include "game/camera/camera_view_setup.h"
#include "game/character/character_packet_buffers.h"
#include "game/cutscene/cutscene_screen_effects.h"
#include "game/effect/billboards_and_beam_blade.h"
#include "game/graphics/draw_packet_list.h"
#include "game/graphics/graphics_frame.h"
#include "game/lighting/environment_light.h"
#include "game/main/deferred_callbacks.h"
#include "game/main/global_flags.h"
#include "game/map/background_visibility.h"
#include "game/map/map_draw.h"
#include "game/memory/work_buffers.h"
#include "game/stage/scene_environment.h"
#include "game/texture/texture_reload_queue.h"

/* DMA packet containing an A+D data quadword between the two tags. */

typedef struct {
    unsigned tag, addr, pad, command, count, flags, desc, reserved;
    Vector item;
    unsigned end, next;
    unsigned long long tail;
} Packet;

extern int SyncDCache(int, int);
extern int InvalidDCache(int, int);
extern int dma_server_queue_packet(int, void *);
extern void map_vu_write_end_tag(void *);
extern void map_vu_write_program_upload(void *);
extern void map_vu_write_matrices(void *);
extern void map_vu_write_constants(void *);
extern const Vector *gs_display_get_rgb_frame_reg(void);
extern const Vector *gs_display_get_full_frame_reg(void);
extern Packet frame_draw_unlock_alpha_packet;
extern Packet frame_draw_lock_alpha_packet;

void frame_draw_submit_packets(void)
{
    int result4;

    global_flag_set(2);
    deferred_callback_run_frame();
    result4 = draw_packet_finish();
    dma_server_queue_packet(1, (void *)result4);
}

 /* The channel transports this as an EE address. */

int frame_draw_lock_alpha(void)
{
    frame_draw_lock_alpha_packet.addr = 0;
    frame_draw_lock_alpha_packet.pad = 0;
    frame_draw_lock_alpha_packet.reserved = 0;
    frame_draw_lock_alpha_packet.tag = 0x10000002;
    frame_draw_lock_alpha_packet.flags = 0x10000000;
    frame_draw_lock_alpha_packet.command = 0x50000002;
    frame_draw_lock_alpha_packet.desc = 14;
    frame_draw_lock_alpha_packet.count = 0x8001;
    frame_draw_lock_alpha_packet.item = *gs_display_get_rgb_frame_reg();
    frame_draw_lock_alpha_packet.end = 0x70000000;
    frame_draw_lock_alpha_packet.next = 0;
    frame_draw_lock_alpha_packet.tail = 0;
    return dma_server_queue_packet(1, &frame_draw_lock_alpha_packet);
}

 /* The channel transports this as an EE address. */

int frame_draw_unlock_alpha(void)
{
    frame_draw_unlock_alpha_packet.addr = 0;
    frame_draw_unlock_alpha_packet.pad = 0;
    frame_draw_unlock_alpha_packet.reserved = 0;
    frame_draw_unlock_alpha_packet.tag = 0x10000002;
    frame_draw_unlock_alpha_packet.flags = 0x10000000;
    frame_draw_unlock_alpha_packet.command = 0x50000002;
    frame_draw_unlock_alpha_packet.desc = 14;
    frame_draw_unlock_alpha_packet.count = 0x8001;
    frame_draw_unlock_alpha_packet.item = *gs_display_get_full_frame_reg();
    frame_draw_unlock_alpha_packet.end = 0x70000000;
    frame_draw_unlock_alpha_packet.next = 0;
    frame_draw_unlock_alpha_packet.tail = 0;
    return dma_server_queue_packet(1, &frame_draw_unlock_alpha_packet);
}

void frame_draw_transparent(void){
    int filter=5;background_transparent_upload_textures();if(character_packet_wait_all())draw_packet_reset();if(global_flag_is_set(filter))frame_draw_lock_alpha();texture_reload_upload();background_transparent_sync_textures();background_transparent_draw();deferred_callback_run_frame();dma_server_queue_packet(1,(void *)draw_packet_finish());background_transparent_release_textures();texture_reload_release();if(global_flag_is_set(filter))frame_draw_unlock_alpha();}

void frame_draw_update_view(void)
{
    cutscene_effect_update();
    scene_update_zoom();
    camera_update_with_scene();
    environment_update_lights(1);
    environment_apply_colors();
    graphics_update_background_view();
}

void frame_draw_background(void)
{
    int uVar1;
    int iVar2;
    int uVar3;
    int auStack_10 [4];

    auStack_10[0] = (int)work_buffer_get_background_packet();
    uVar1 = auStack_10[0];
    map_vu_write_program_upload(auStack_10);
    map_vu_write_matrices(auStack_10);
    map_vu_write_constants(auStack_10);
    map_vu_write_end_tag(auStack_10);
    dma_server_queue_packet(1,(void *)uVar1);
    uVar3 = (int)work_buffer_get_background_chain(0);
    iVar2 = work_buffer_get_background_sync_size();
    SyncDCache(uVar3,(int)uVar3 + iVar2);
    iVar2 = work_buffer_get_background_sync_size();
    InvalidDCache(uVar3,(int)uVar3 + iVar2);
    auStack_10[0] = background_draw(auStack_10[0]);
    effect_draw_billboards();
}
