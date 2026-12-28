/* main/game_init: 0x00195a40 to 0x00195d70. The grouping is likely. */

#include "game/main/game_init.h"
#include "game/animation/cluster_animation.h"
#include "game/animation/skeleton_pool.h"
#include "game/camera/camera_modes.h"
#include "game/camera/camera_view_setup.h"
#include "game/character/character_data_load.h"
#include "game/character/character_model_pool.h"
#include "game/character/character_objects.h"
#include "game/character/character_spawn.h"
#include "game/combat/battle_attack_queue.h"
#include "game/cutscene/cutscene_play.h"
#include "game/cutscene/demo_control.h"
#include "game/effect/effect_packet_queue.h"
#include "game/effect/effect_requests.h"
#include "game/effect/effect_texture_list.h"
#include "game/effect/fog_particles.h"
#include "game/effect/screen_fade.h"
#include "game/enemy/enemy_manager.h"
#include "game/event/event_common.h"
#include "game/event/event_main.h"
#include "game/graphics/graphics_frame.h"
#include "game/graphics/marker_sprites.h"
#include "game/graphics/picture_2d.h"
#include "game/input/pad_manager.h"
#include "game/item/item_popup.h"
#include "game/item/placed_bait.h"
#include "game/main/deferred_callbacks.h"
#include "game/main/game_timer.h"
#include "game/main/global_flags.h"
#include "game/map/map_screen.h"
#include "game/memory/memory_segments.h"
#include "game/menu/item_menu_select.h"
#include "game/menu/message_file.h"
#include "game/menu/message_text.h"
#include "game/menu/title_menu.h"
#include "game/movie/movie_player.h"
#include "game/player/player_main.h"
#include "game/save/game_data.h"
#include "game/save/save_data.h"
#include "game/sound/stage_sound_control.h"
#include "game/texture/texture_cache.h"
#include "game/texture/texture_reload_queue.h"

/* Initializer order is significant. Individual subsystem names remain provisional. */
typedef unsigned char Byte;
/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Callback return and parameter types need independent confirmation. */
typedef int (*Callback)();

extern void *event_get_stage_table(void);
extern void player_get_position(void *);
extern int map_file_init(Byte *, int, Byte *, int);

int game_init_startup(void)
{
    Byte *area;
    int size;
    texture_cache_init((int)effect_get_texture_files(), (int)effect_get_texture_states(), effect_get_texture_count());
    effect_packet_init(texture_cache_get_loaded_table(), texture_cache_get_file_count());
    texture_reload_set_table(texture_cache_get_loaded_table(), texture_cache_get_file_count());
    deferred_callback_init();
    character_reset_next_id();
    character_data_init_memory();
    message_reset_file_state();
    picture_init();
    title_init();
    pad_set_repeat_timing(0, 15, 5);
    pad_set_repeat_timing(1, 15, 5);
    camera_init_debug_state();
    stage_sound_init();
    area = memory_segment_get_address(4);
    size = memory_segment_get_size(4);
    map_file_init(area, 0x880000, area + 0x880000, size - 0x880000);
    game_data_init();
    save_data_clear_continue();
    movie_player_init();
    map_screen_init();
    fog_particles_init();
    message_load_font_files();
    return message_set_font_bank(0);
}

void game_init_session(void)
{
    texture_cache_close_all();
    texture_reload_queue_init();
    character_model_init_pool();
    cutscene_init();
    item_popup_reset();
    picture_init();
    marker_reset();
    character_clear_suspended_enemies();
    event_sound_reset_loops();
    character_init_pool();
    skeleton_pool_init();
    cluster_anim_init();
    player_reset_work();
    battle_init_attack_queue();
    character_delete_all_enemies();
    enemy_clear_slots();
    screen_fade_init();
    camera_init();
    stage_sound_reset();
    item_menu_reset();
    character_data_discard_unloaded();
    cutscene_data_init();
    game_timer_start();
    game_data_reset_session();
    message_reset_style();
    global_flag_clear(10);
    global_flag_clear(0xb);
    global_flag_set(0xc);
    global_flag_clear(0xf);
    global_flag_clear(0x12);
}

/* Signature provisional. */ void game_area_change_hook_empty(void) {  }

/* Signature provisional. */ void game_stage_table_change_hook_empty(void) {  }

void game_init_map(void)
{
    int lVar1;
    int uVar2;

    lVar1 = global_flag_is_set(0xf);
    if (lVar1 == 0) {
        event_sound_reset_loops();
    }
    event_item_build_room_list();
    character_request_placement();
    uVar2 = (int)event_get_stage_table();
    if (*(int *)((int)uVar2 + 0x1c) != 0) {
        uVar2 = (int)event_get_stage_table();
        (**(Callback *)((int)uVar2 + 0x1c))();
    }
    lVar1 = global_flag_is_set(0xf);
    if (lVar1 == 0) {
        lVar1 = placed_bait_get_restore_flag();
        if (lVar1 == 0) {
            placed_bait_clear_all();
        }
        else {
            placed_bait_prune();
        }
    }
    effect_request_player_weapon_spray();
}

void game_init_after_load(void)
{
    unsigned char auStack_10 [16];

    camera_reset_axis_vectors();
    player_get_position(auStack_10);
    player_setup_after_load();
    graphics_set_default_projection();
    graphics_reset_scene();
    character_update_placement();
}
