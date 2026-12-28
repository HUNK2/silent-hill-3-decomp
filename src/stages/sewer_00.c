/* Stage file sewer_00. */

#include "vector.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-store-v1.h"
#include "stages/sewer_00.h"
#include "game/camera/camera_control.h"
#include "game/character/event_actor_motion.h"
#include "game/combat/battle_interface.h"
#include "game/cutscene/cutscene_play.h"
#include "game/effect/screen_fade.h"
#include "game/event/event_common.h"
#include "game/input/pad_manager.h"
#include "game/inventory/inventory.h"
#include "game/item/item_popup.h"
#include "game/player/player_access.h"
#include "game/save/game_data.h"
#include "game/save/save_data.h"
#include "game/sound/sd_sound_control.h"

#define CHECK(n) ((event_flags_0[(n) >> 5] >> ((n) & 31)) & 1)
#define SET(n) (event_flags_0[(n) >> 5] |= 1u << ((n) & 31))
#define CLEAR(n) (event_flags_0[(n) >> 5] &= ~(1u << ((n) & 31)))
/* Provisional event, character, and cue types. */
typedef struct { float time; void *data; } Cue;
typedef struct { Vec4 rows[4]; } MatrixView;
/* Room flags and the spawned object's transform fields are provisional. */
typedef union { __int128 alignment; float values[4]; unsigned int words[4]; } Vector_f6e270;
typedef struct { Vector_f6e270 rows[4]; } Matrix_f6e270;
typedef struct {
    unsigned char reserved[0x20];
    Vector_f6e270 position, rotation;
} Entity;

extern void sceVu0UnitMatrix(void *);
extern int character_delete(int, unsigned short);
extern void *character_find(int, int);
extern int event_play_cutscene(void *, void *);
extern void event_get_locator_matrices(Matrix_f6e270 **, Vector_f6e270 *, int);
extern int event_get_character_facing(int, int, const Matrix_f6e270 *, Vector_f6e270 *);
extern void event_sound_update_loop(int, Vector_f6e270 *, int, int, int, float, float);
extern int event_sound_start_loop(int, Vec4 *, int, int, float, float);
extern int map_get_room(void);
extern void collision_add_dynamic_walls(void *);
extern void background_part_set_matrix(int, const void *);
extern void cutscene_move_map_part_by_step(int, Vec4 *, Vec4 *);
extern void character_set_visible(void *, int);
extern unsigned event_flags_0[];
extern unsigned int event_flags_32;
extern unsigned event_flags_864;
extern unsigned char sewer_00_room_81_dynamic_walls[];
extern char sewer_00_cutscene_20_start_vibration[];
extern char sewer_00_cutscene_20_middle_vibration[];
extern char sewer_00_cutscene_20_late_vibration[];
extern char sewer_00_hoist_switch_vibration[];
extern char sewer_00_hoist_cutscene_vibration[];
extern char sewer_00_cutscene_20_record[];
extern char sewer_00_cutscene_20_fades[];
extern char sewer_00_underpass_map_page_sounds[];
extern char sewer_00_hoist_cutscene_record[];
extern char sewer_00_hoist_cutscene_fades[];
extern int sewer_00_ckn_group_a_ids[];
extern int sewer_00_ckn_group_b_ids[];
extern Vector_f6e270 sewer_00_room_84_loop_sound_position;
extern int sewer_00_event_step;
extern Vec4 sewer_00_map_part_rotation_step;
extern int sewer_00_hoist_switch_step;
extern int sewer_00_hoist_cutscene_is_running;
extern int sewer_00_saved_flashlight_setting;
extern Vector_f6e270 sewer_00_character_initial_rotation;
extern int sewer_00_room_is_started;
extern int sewer_00_loop_sound_handle;
extern int sewer_00_oil_bottle_step;
extern unsigned event_flags_256;

static inline void playSound(int id)
{
    sound_se_play(id, 1.0f, 0.0f);
}

/* SH3_RODATA 0x01f6fbe0 */
static const Vec4 origin = {0.0f, 0.0f, 0.0f, 1.0f};
int sewer_00_play_cutscene_20(void)
{
    int result;
    float now;
    switch (sewer_00_event_step) {
    case 0:
        save_data_store_game(0);
        inventory_flag_supply_levels(2);
        screen_fade_start(2, 0.0f);
        ++sewer_00_event_step;
        break;
    }
    result = event_play_cutscene(sewer_00_cutscene_20_record, sewer_00_cutscene_20_fades);
    now = cutscene_get_frame();
    if (now < 64.0f)
        pad_vibration_play(0, 1.0f, sewer_00_cutscene_20_start_vibration);
    switch (sewer_00_event_step) {
    case 1:
        if (now >= 65.0f) {
            pad_vibration_play(0, 1.0f, sewer_00_cutscene_20_middle_vibration);
            ++sewer_00_event_step;
        }
        break;
    case 2:
        if (now >= 98.0f) {
            pad_vibration_play(0, 1.0f, sewer_00_cutscene_20_late_vibration);
            ++sewer_00_event_step;
        }
        break;
    }
    if (cutscene_get_state() == 2) {
        Vec4 point = origin;
        Vec4 facing = sewer_00_map_part_rotation_step;
        cutscene_move_map_part_by_step(1, &point, &facing);
    }
    if (result) {
        pad_vibration_stop(0);
        sewer_00_event_step = 0;
        screen_fade_start(5, 0.8f);
    }
    return result;
}

int sewer_00_take_underpass_map(void)
{
    switch(sewer_00_event_step){
    case 0:
        player_request_event_action(2);
        event_start_page_sounds(sewer_00_underpass_map_page_sounds);
        screen_fade_start(3,0.8f);
        sewer_00_event_step=1;
    case 1:
        if(!screen_fade_get_state(2)) return 0;
        sewer_00_event_step=2;
        screen_fade_start(5,0.8f);
    case 2:
        if(!event_show_picture_with_message(0xc3,0x22)) return 0;
        sewer_00_event_step=3;
        screen_fade_start(5,0.8f);
    case 3:
        player_request_event_action(0);
        break;
    }
    sewer_00_event_step=0;
    return 1;
}

int sewer_00_fill_oil_bottle(void)
{
    switch (sewer_00_oil_bottle_step) {
    case 0:
        event_reset_message();
        player_request_event_action(2);
        ++sewer_00_oil_bottle_step;
        item_popup_load(0x34);
        playSound(0x2b21);
        /* fall through */
    case 1:
        if (!event_show_message(0x45)) return 0;
        event_reset_message();
        ++sewer_00_oil_bottle_step;
        playSound(0x2b21);
        item_popup_show(0x34, 0.2f);
        /* fall through */
    case 2:
        if (!event_show_message(0x46)) return 0;
        player_request_event_action(0);
        sewer_00_oil_bottle_step = 0;
        item_popup_hide(0.2f);
        break;
    }
    return 1;
}

int sewer_00_use_hoist_switch(void)
{
    float matrix[16];
    for (;;) {
        switch (sewer_00_hoist_switch_step) {
        case 0:
            player_request_event_action(2);
            if (CHECK(290)) {
                screen_fade_start(2, 0.0f);
                sewer_00_hoist_switch_step = 3;
                break;
            }
            sewer_00_hoist_switch_step++;
        case 1:
            if (!event_show_message(25)) return 0;
            event_reset_message();
            if (!event_get_message_choice()) {
                if (CHECK(277)) {
                    screen_fade_start(3, 0.8f);
                    sewer_00_hoist_switch_step = 3;
                    pad_vibration_play(0, 1.0f, sewer_00_hoist_switch_vibration);
                    SET(290);
                    save_data_store_game(0);
                    playSound(0x3200);
                    sewer_00_saved_flashlight_setting = inventory_has_light();
                } else sewer_00_hoist_switch_step++;
            } else sewer_00_hoist_switch_step = 4;
            break;
        case 2:
            if (CHECK(280)) {
                if (!event_show_message(27)) return 0;
                event_reset_message();
                sewer_00_hoist_switch_step = 4;
            } else {
                if (!event_show_message(26)) return 0;
                event_reset_message();
                sewer_00_hoist_switch_step = 4;
            }
            break;
        case 3:
            if (!event_play_cutscene(sewer_00_hoist_cutscene_record, sewer_00_hoist_cutscene_fades)) {
                sewer_00_hoist_cutscene_is_running = 1;
                character_set_visible(character_find(0x100, -1), 0);
                if (cutscene_get_frame() >= 10.0f) pad_vibration_play(0, 1.0f, sewer_00_hoist_cutscene_vibration);
                return 0;
            }
            character_set_visible(character_find(0x100, -1), 1);
            event_sound_stop_loop(0x3202, sewer_00_loop_sound_handle);
            sewer_00_loop_sound_handle = -1;
            inventory_set_item_in_use(34, sewer_00_saved_flashlight_setting);
            pad_vibration_stop(0);
            SET(58);
            SET(276);
            sceVu0UnitMatrix(matrix);
            matrix[12] = 0;
            matrix[13] = 0;
            matrix[14] = 0;
            matrix[15] = 0;
            background_part_set_matrix(1, matrix);
            background_part_set_matrix(2, matrix);
            background_part_set_matrix(3, matrix);
            sewer_00_hoist_switch_step = 4;
            screen_fade_start(5, 0.8f);
        case 4:
            sewer_00_hoist_cutscene_is_running = 0;
            event_reset_message();
            player_request_event_action(0);
            sewer_00_hoist_switch_step = 0;
            return 1;
        }
    }
}

int sewer_00_view_flooded_hole(void)
{
    int result=0;
    switch(sewer_00_event_step){
    case 0:
        player_request_event_action(2);
    case 1:
        result=event_show_picture_with_message(0x51,0x2a);
        if(result){
            player_request_event_action(0);
            sewer_00_event_step=0;
        }
        break;
    }
    return result;
}

void sewer_00_remove_extra_ckn(void)
{
    extern void *character_find(int, short);
    int count;
    int *id;
    count = 0;
    for (id = sewer_00_ckn_group_a_ids; *id; ++id) {
        void *actor = character_find(0x201, *id);
        if (actor) {
            if (!battle_is_character_dead(actor))
                ++count;
            if (*id != 0x8f && *id != 0x90) {
                if (!((event_flags_256 >> 18) & 1))
                    character_delete(0x201, *id);
                else if (game_data_get_action_level() >= 2 && count > 3)
                    character_delete(0x201, *id);
            }
        }
    }
    count = 0;
    for (id = sewer_00_ckn_group_b_ids; *id; ++id) {
        void *actor = character_find(0x201, *id);
        if (actor) {
            if (!battle_is_character_dead(actor))
                ++count;
            if (*id != 0x8e) {
                if (!((event_flags_256 >> 18) & 1))
                    character_delete(0x201, *id);
                else if (game_data_get_action_level() >= 3 && count > 1)
                    character_delete(0x201, *id);
            }
        }
    }
}

/* SH3_RODATA 0x01f6fd00 */
void sewer_00_enter_room(void)
{
    sewer_00_room_is_started=0;
    sewer_00_event_step=0;
    switch((short)map_get_room()){
    case 0x47:
        camera_set_shake_level(0);
        pad_vibration_stop(0);
        return;
    case 72: case 73: case 74: case 75: case 76: case 77: case 78: case 79: case 80: case 81: case 82: case 83: case 0x56: break;
    case 0x54:
        sewer_00_hoist_switch_step=0;
        sewer_00_hoist_cutscene_is_running=0;
        if((event_flags_864>>28)&1){
            player_request_event_action(0);
            event_flags_864 &= ~0x10000000u;
        }
        break;
    case 0x55: sewer_00_oil_bottle_step=0; break;
    }
}

/* SH3_RODATA 0x01f6fcb0 */
/* SH3_RODATA 0x01f6fd40 */
static const Vec4 soundPosition = {100150.0f, 2000.0f, -19135.0f, 0.0f};
void sewer_00_start_room(void)
{
    extern void background_part_set_matrix(int, const MatrixView *);
    sewer_00_room_is_started = 1;
    switch ((short)map_get_room()) {
    case 0x47:
        event_actor_play_animation(character_find(0x1024, 0x82), 0x2723, 0);
        return;
    case 0x4f:
        sewer_00_remove_extra_ckn();
        break;
    case 0x54: {
        MatrixView matrix;
        sewer_00_hoist_switch_step = 0;
        sewer_00_hoist_cutscene_is_running = 0;
        sceVu0UnitMatrix(&matrix);
        matrix.rows[3].x = 0.0f;
        matrix.rows[3].y = 0.0f;
        matrix.rows[3].z = 0.0f;
        matrix.rows[3].w = 0.0f;
        background_part_set_matrix(1, &matrix);
        background_part_set_matrix(2, &matrix);
        background_part_set_matrix(3, &matrix);
        if (!((event_flags_32 >> 26) & 1)) {
            Vec4 position = soundPosition;
            sewer_00_loop_sound_handle = event_sound_start_loop(0x3202, &position, 0, 0, 1.0f, 1000.0f);
        } else {
            sewer_00_loop_sound_handle = -1;
        }
        break;
    }
    case 0x55:
        sewer_00_oil_bottle_step = 0;
        break;
    case 0x48: case 0x49: case 0x4a: case 0x4b: case 0x4c: case 0x4d:
    case 0x4e: case 0x50: case 0x51: case 0x52: case 0x53: case 0x56:
        break;
    }
}

/* SH3_RODATA 0x01f6fd80 */
void sewer_00_update_room(void)
{
    extern short map_get_room(void);
    Matrix_f6e270 *transforms[4];
    Vector_f6e270 scratch;
    Matrix_f6e270 pose;
    Vector_f6e270 rotation, soundPoint;

    if (!sewer_00_room_is_started)
        sewer_00_start_room();
    switch (map_get_room()) {
    case 0x47:
        if ((event_flags_32 >> 7) & 1) {
            Entity *spawned;
            Vector_f6e270 *direction;
            rotation = sewer_00_character_initial_rotation;
            event_set_map_part_flag(1);
            direction = &pose.rows[3];
            direction->words[0] = 0;
            pose.rows[3].words[1] = 0;
            pose.rows[3].words[2] = 0;
            pose.rows[3].words[3] = 0;
            background_part_set_matrix(1, &pose);
            spawned = character_find(0x1024, 0x82);
            event_get_locator_matrices(transforms, &scratch, 4);
            sh3_store_matrix4(transforms[0], &pose);
            sh3_copy_quad(&spawned->position, direction);
            event_get_character_facing(0x209, 0, transforms[0], &rotation);
            sh3_copy_quad(&spawned->rotation, &rotation);
            character_set_visible(spawned, 1);
            return;
        }
        break;
    case 0x4e:
        if (!((event_flags_256 >> 15) & 1))
            event_set_map_part_flag(2);
        if (!((event_flags_256 >> 16) & 1))
            event_set_map_part_flag(1);
        break;
    case 0x50:
        if (!((event_flags_256 >> 18) & 1))
            event_set_map_part_flag(9);
        break;
    case 0x51:
        if (player_is_fall_prevented() == 1)
            collision_add_dynamic_walls(sewer_00_room_81_dynamic_walls);
        break;
    case 0x54:
        if (!((event_flags_256 >> 21) & 1))
            event_set_map_part_flag(1);
        else
            event_set_map_part_flag(2);
        if (!sewer_00_hoist_cutscene_is_running)
            event_set_map_part_flag(3);
        if (sewer_00_loop_sound_handle != -1) {
            soundPoint = sewer_00_room_84_loop_sound_position;
            event_sound_update_loop(0x3202, &soundPoint, 0, 0, sewer_00_loop_sound_handle, 1.0f, 1000.0f);
        }
        break;
    case 0x48:
    case 0x49:
    case 0x4a:
    case 0x4b:
    case 0x4c:
    case 0x4d:
    case 0x4f:
    case 0x52:
    case 0x53:
    case 0x55:
    case 0x56:
        break;
    }
}
