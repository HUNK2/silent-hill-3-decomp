/* Stage file amusement_00. */

#include "sprite.h"
#include "vector.h"
#include "stages/amusement_00.h"
#include "game/character/character_data_load.h"
#include "game/collision/collision_body.h"
#include "game/cutscene/cutscene_play.h"
#include "game/effect/screen_fade.h"
#include "game/effect/screen_filter.h"
#include "game/event/event_common.h"
#include "game/file/file_server_requests.h"
#include "game/input/pad_manager.h"
#include "game/inventory/inventory.h"
#include "game/main/frame_time.h"
#include "game/main/game_timer.h"
#include "game/main/global_flags.h"
#include "game/player/player_access.h"
#include "game/save/save_data.h"
#include "game/sound/sd_sound_control.h"
#include "game/texture/noise_texture_layers.h"

typedef struct { float time; int event; } Cue;
typedef struct { float time; void *data; } Cue_f6d880;
#define CHECK(n) ((event_flags_0[(n) >> 5] >> ((n) & 31)) & 1)
#define SET(n) (event_flags_0[(n) >> 5] |= 1u << ((n) & 31))
#define CLEAR(n) (event_flags_0[(n) >> 5] &= ~(1u << ((n) & 31)))

/* Provisional effect lists and sound locations. */

extern int softfloat_is_double_less(double, double);
extern double float_to_double(float);
extern double softfloat_add_double(double, double);
extern double pow(double, double);
extern int sound_se_play_at(int,const void *,int,int,float,float);
extern int event_play_cutscene(void *,void *);
extern void event_sound_update_loop(int, const Vector *, int, int, int, float, float);
extern int event_sound_start_loop(int, Vector *, int, int, float, float);
extern int picture_load_to_buffer(int, int);
extern void picture_forget_loaded(void);
extern void picture_queue_draw(Sprite *);
extern void picture_queue_upload(Sprite *);
extern void *picture_get_buffer(int);
extern Sprite *picture_get_upload(int);
extern Sprite *picture_get_sprite(int);
extern int map_get_room(void);
extern float math_random_float(void);
extern void memory_clear(void *, int);
extern void camera_get_rotation(float *);
extern unsigned event_flags_0[];
extern unsigned int event_flags_32;
extern char amusement_00_room_210_fall_guard_walls_a[];
extern char amusement_00_room_210_fall_guard_walls_b[];
extern char amusement_00_room_210_fall_guard_walls_c[];
extern char amusement_00_room_210_walls[];
extern char amusement_00_room_210_fall_guard_walls_d[];
extern char amusement_00_room_213_fall_guard_walls_a[];
extern char amusement_00_room_213_fall_guard_walls_b[];
extern char amusement_00_room_215_fall_guard_walls_a[];
extern char amusement_00_room_215_fall_guard_walls_b[];
extern char amusement_00_room_215_fall_guard_walls_c[];
extern char amusement_00_room_214_fall_guard_walls_a[];
extern char amusement_00_room_214_fall_guard_walls_b[];
extern char amusement_00_room_214_fall_guard_walls_c[];
extern char amusement_00_room_214_fall_guard_walls_d[];
extern char amusement_00_room_214_before_walls[];
extern char amusement_00_room_211_fall_guard_walls[];
extern char amusement_00_room_212_after_drop_walls[];
extern char amusement_00_opening_cutscene_record[];
extern char amusement_00_opening_cutscene_fades[];
extern Cue amusement_00_coaster_hit_vibration_cues[];
extern char amusement_00_coaster_hit_cutscene_record[];
extern char amusement_00_coaster_hit_cutscene_fades[];
extern Cue_f6d880 amusement_00_after_hit_vibration_cues[];
extern char amusement_00_after_hit_cutscene_record[];
extern char amusement_00_after_hit_cutscene_fades[];
extern Cue_f6d880 amusement_00_coaster_stopped_vibration_cues[];
extern char amusement_00_coaster_stopped_cutscene_record[];
extern char amusement_00_coaster_stopped_cutscene_fades[];
extern Vector amusement_00_room_214_coaster_sound_position;
extern Vector amusement_00_room_215_coaster_sound_position;
extern int amusement_00_event_step;
extern float amusement_00_drop_trigger_distance;
extern int amusement_00_coaster_sound_is_started;
extern float amusement_00_key_overlay_opacity;
extern int amusement_00_coaster_sound_handle;
extern Cue_f6d880 *amusement_00_coaster_stopped_vibration_cue;
extern float amusement_00_second_still_opacity;
extern int amusement_00_coaster_stopped_scene_is_running;
extern Cue_f6d880 *amusement_00_after_hit_vibration_cue;
extern Cue *amusement_00_coaster_hit_vibration_cue;
extern unsigned event_flags_736;
extern void *amusement_00_first_still_file;
extern void *amusement_00_second_still_file;

int amusement_00_play_opening_cutscene(void)
{
    int result;
    switch (amusement_00_event_step) {
    case 0:
        screen_fade_start(2,0.8f);
        ++amusement_00_event_step;
        break;
    }
    result = event_play_cutscene(amusement_00_opening_cutscene_record,amusement_00_opening_cutscene_fades);
    if (result) {
        screen_fade_start(5,0.8f);
        if (cutscene_was_skipped())
            sound_stream_play(0x272a, 1, 1, 1.0f);
        amusement_00_event_step = 0;
    }
    return result;
}

int amusement_00_play_coaster_hit(void)
{
    int result;
    float time;
    cutscene_get_frame();
    result=event_play_cutscene(amusement_00_coaster_hit_cutscene_record,amusement_00_coaster_hit_cutscene_fades);
    switch(amusement_00_event_step){
    case 0:
        screen_fade_start(3,0.5f);
        amusement_00_coaster_hit_vibration_cue=amusement_00_coaster_hit_vibration_cues;
        ++amusement_00_event_step;
    case 1:
        if(cutscene_is_loaded() && screen_fade_get_state(2)) ++amusement_00_event_step;
        break;
    }
    time=cutscene_get_frame();
    if(!(amusement_00_coaster_hit_vibration_cue->time<=0.0f) && amusement_00_coaster_hit_vibration_cue->time<=time){
        pad_vibration_play(0, 1.0f, (void *)amusement_00_coaster_hit_vibration_cue->event);
        ++amusement_00_coaster_hit_vibration_cue;
    }
    if(result){
        pad_vibration_stop(0);
        player_force_death_finished();
        amusement_00_event_step=0;
    }
    return result;
}

int amusement_00_play_after_hit_scene(void)
{
    int result = 0;
    float frame, now;
    switch (amusement_00_event_step) {
    case 0:
        save_data_store_game(0);
        inventory_flag_supply_levels(5);
        screen_fade_start(2, 0.0f);
        inventory_set_item_in_use(0x22, 0);
        amusement_00_after_hit_vibration_cue = amusement_00_after_hit_vibration_cues;
        ++amusement_00_event_step;
    case 1:
        result = event_play_cutscene(amusement_00_after_hit_cutscene_record, amusement_00_after_hit_cutscene_fades);
        frame = cutscene_get_frame();
        now = cutscene_get_frame();
        if (amusement_00_after_hit_vibration_cue->time > 0.0f && amusement_00_after_hit_vibration_cue->time <= now) {
            pad_vibration_play(0, 1.0f, amusement_00_after_hit_vibration_cue->data);
            ++amusement_00_after_hit_vibration_cue;
        }
        if (frame >= 1032.0f) {
            inventory_set_item_in_use(0x22, 1);
            ++amusement_00_event_step;
        }
        break;
    case 2:
        result = event_play_cutscene(amusement_00_after_hit_cutscene_record, amusement_00_after_hit_cutscene_fades);
        break;
    }
    if (result) {
        amusement_00_event_step = 0;
        pad_vibration_stop(0);
        screen_fade_start(5, 0.8f);
        inventory_set_item_in_use(0x22, 1);
    }
    return result;
}

/* SH3_RODATA 0x01f72c80 */
int amusement_00_play_coaster_stopped_scene(void)
{
    extern void *amusement_00_second_still_file;
    extern void *amusement_00_first_still_file;
    int done = 0;
    float frame;
    switch (amusement_00_event_step) {
    case 0:
        player_request_event_action(2);
        amusement_00_second_still_opacity = 0.0f;
        SET(893);
        amusement_00_coaster_stopped_vibration_cue = amusement_00_coaster_stopped_vibration_cues;
        amusement_00_coaster_stopped_scene_is_running = 1;
        amusement_00_second_still_file = character_data_find_loaded(1, 3);
        amusement_00_first_still_file = character_data_find_loaded(1, 4);
        screen_fade_start(3, 0.5f);
        amusement_00_event_step = 1;
    case 1:
        if (!file_server_is_request_done(0, 1)) break;
        if (!screen_fade_get_state(2)) break;
        amusement_00_event_step = 2;
        sound_stream_fade_out(sound_queued_stream_get_channel() ? 0 : 1, 1);
    case 2:
        event_play_cutscene(amusement_00_coaster_stopped_cutscene_record, amusement_00_coaster_stopped_cutscene_fades);
        if (cutscene_get_state() == 2) {
            screen_fade_start(2, 0.0f);
            screen_fade_start(5, 0.5f);
            game_timer_start();
            amusement_00_event_step = 4;
        }
        break;
    case 4:
        global_flag_set(5);
        sound_queued_stream_start();
        amusement_00_draw_scene_stills(0.0f);
        noise_layer_request_update();
        screen_filter_request_letterbox(0);
        if (pad_is_action_on_in_mode(0, 0, 1, 4)) {
            done = 1;
            screen_fade_start(3, 0.5f);
            sound_queued_stream_fade_out(5);
            cutscene_end();
        } else if (game_timer_has_passed(2.5f)) {
            amusement_00_event_step = 5;
            game_timer_start();
        }
        break;
    case 5:
        global_flag_set(5);
        sound_queued_stream_start();
        amusement_00_second_still_opacity += 4.0f * frame_get_seconds();
        if (amusement_00_second_still_opacity >= 1.0f) {
            amusement_00_second_still_opacity = 1.0f;
            amusement_00_event_step = 6;
        }
        amusement_00_draw_scene_stills(amusement_00_second_still_opacity);
        noise_layer_request_update();
        screen_filter_request_letterbox(0);
        if (pad_is_action_on_in_mode(0, 0, 1, 4)) {
            done = 1;
            screen_fade_start(3, 0.5f);
            sound_queued_stream_fade_out(5);
            cutscene_end();
        }
        break;
    case 6:
        global_flag_set(5);
        sound_queued_stream_start();
        amusement_00_draw_scene_stills(1.0f);
        noise_layer_request_update();
        screen_filter_request_letterbox(0);
        if (pad_is_action_on_in_mode(0, 0, 1, 4)) {
            done = 1;
            screen_fade_start(3, 0.5f);
            sound_queued_stream_fade_out(5);
            cutscene_end();
        } else if (game_timer_has_passed(1.0f)) {
            screen_fade_start(14, 0.0f);
            amusement_00_event_step = 7;
        }
        break;
    case 7:
        done = event_play_cutscene(amusement_00_coaster_stopped_cutscene_record, amusement_00_coaster_stopped_cutscene_fades);
        amusement_00_event_step = 8;
        noise_layer_request_update();
        screen_filter_request_letterbox(0);
        screen_fade_start(1, 0.0f);
        break;
    case 8:
        done = event_play_cutscene(amusement_00_coaster_stopped_cutscene_record, amusement_00_coaster_stopped_cutscene_fades);
        frame = cutscene_get_frame();
        if (amusement_00_coaster_stopped_vibration_cue->time > 0.0f && amusement_00_coaster_stopped_vibration_cue->time <= frame) {
            pad_vibration_play(0, 1.0f, amusement_00_coaster_stopped_vibration_cue->data);
            amusement_00_coaster_stopped_vibration_cue++;
        }
        break;
    }
    if (done) {
        amusement_00_coaster_stopped_scene_is_running = 0;
        picture_forget_loaded();
        player_request_event_action(0);
        pad_vibration_stop(0);
        amusement_00_event_step = 0;
    }
    return done;
}

void amusement_00_draw_scene_stills(float scale)
{
    Sprite *h;
    Sprite *d;
    void *texture;
    h = picture_get_upload(0);
    d = picture_get_sprite(0);
    texture = ((char *)amusement_00_first_still_file) + 64;
    (*(void **)&h->texture) = texture;
    h->unk04 = -1;
    h->clut = -1;
    h->corner[0][0] = 0;
    picture_queue_upload(h);
    memory_clear(d, sizeof(*d));
    (*(void **)&d->texture) = texture;
    d->unk04 = -1;
    d->clut = -1;
    d->flags |= 1;
    d->order = 1;
    picture_queue_draw(d);

    h = picture_get_upload(1);
    d = picture_get_sprite(1);
    texture = ((char *)amusement_00_second_still_file) + 64;
    (*(void **)&h->texture) = texture;
    h->unk04 = -1;
    h->clut = -1;
    h->corner[0][0] = 2;
    picture_queue_upload(h);
    memory_clear(d, sizeof(*d));
    (*(void **)&d->texture) = texture;
    d->unk04 = -1;
    d->clut = -1;
    d->flags |= 1;
    if (scale < 1.0f) {
        d->color[3] = (int)(128.0f * scale);
        ((unsigned char *)&d->blend)[0] = 0;
        ((unsigned char *)&d->blend)[1] = 1;
        ((unsigned char *)&d->blend)[2] = 0;
        ((unsigned char *)&d->blend)[3] = 1;
        ((unsigned char *)&d->blend)[4] = 0;
        d->flags |= 32;
    }
    d->order = 3;
    picture_queue_draw(d);
}

/* SH3_RODATA 0x01f72c10 */
static const Vector position = {{-103802.0f, -5600.0f, 21548.0f, 0.0f}};
int amusement_00_turn_off_coaster(void)
{
    Vector pos = position;
    switch (amusement_00_event_step) {
    case 0:
        player_request_event_action(2);
        ++amusement_00_event_step;
        break;
    }
    if(!event_show_message(0x1a)) return 0;
    if(!event_get_message_choice()){
        event_flags_736|=0x40;
        sound_se_play_at(0x3b61,&pos,0,0,1.0f,10000.0f);
        event_sound_stop_loop(0x3b60,amusement_00_coaster_sound_handle);
        amusement_00_coaster_sound_handle=-1;
    }
    player_request_event_action(0);
    amusement_00_event_step=0;
    return 1;
}

/* SH3_RODATA 0x01f72cb0 */
int amusement_00_take_coaster_key(void)
{
    switch (amusement_00_event_step) {
    case 0:
        player_request_event_action(0);
        player_request_event_action(5);
        amusement_00_key_overlay_opacity = 1.0f;
        amusement_00_event_step = 1;
    case 1:
        if (!player_is_event_action_done()) return 0;
        screen_fade_start(3, 0.8f);
        amusement_00_event_step = 2;
    case 2:
        picture_load_to_buffer(73, 0);
        picture_load_to_buffer(72, 4);
        amusement_00_event_step = 3;
    case 3:
        if (!file_server_is_request_done(0, 1) || !screen_fade_get_state(2)) return 0;
        amusement_00_event_step = 4;
    case 4:
        if (screen_fade_get_state(4)) {
            event_dim_background(1);
            amusement_00_event_step = 5;
        } else if (!screen_fade_get_state(3)) {
            event_dim_background(0);
            screen_fade_start(5, 0.8f);
            event_start_screen_mode();
            return 0;
        }
        amusement_00_draw_key_overlay(1.0f);
        return 0;
    case 5:
        amusement_00_event_step = 6;
        SET(747);
        inventory_add_item(69);
        sound_se_play(0x2b21, 1.0f, 0.0f);
    case 6:
        event_dim_background(1);
        amusement_00_draw_key_overlay(1.0f);
        if (!event_show_message(62)) return 0;
        amusement_00_event_step = 7;
        return 0;
    case 7:
        event_dim_background(0);
        amusement_00_key_overlay_opacity -= 0.8f * frame_get_seconds();
        if (amusement_00_key_overlay_opacity < 0.0f) {
            amusement_00_key_overlay_opacity = 0.0f;
            amusement_00_event_step = 8;
            screen_fade_start(3, 0.8f);
        }
        amusement_00_draw_key_overlay(amusement_00_key_overlay_opacity);
        return 0;
    case 8:
        event_dim_background(0);
        amusement_00_draw_key_overlay(0.0f);
        if (screen_fade_get_state(2)) amusement_00_event_step = 9;
        return 0;
    case 9:
        event_end_screen_mode();
        screen_fade_start(5, 0.8f);
        player_request_event_action(6);
        amusement_00_event_step = 10;
    case 10:
        if (!player_is_event_action_done()) return 0;
        player_request_event_action(0);
        amusement_00_event_step = 0;
        break;
    }
    return 1;
}

void amusement_00_draw_key_overlay(float alpha)
{
    Sprite *h = picture_get_upload(4);
    Sprite *d = picture_get_sprite(4);
    (*(void **)&h->texture) = picture_get_buffer(4);
    h->unk04 = -1;
    h->clut = -1;
    h->corner[0][0] = 2;
    picture_queue_upload(h);
    memory_clear(d, sizeof(*d));
    (*(void **)&d->texture) = picture_get_buffer(4);
    d->unk04 = -1;
    d->clut = -1;
    d->flags |= 1;
    d->color[3] = (int)(128.0f * alpha);
    ((unsigned char *)&d->blend)[0] = 0;
    ((unsigned char *)&d->blend)[1] = 1;
    ((unsigned char *)&d->blend)[2] = 0;
    ((unsigned char *)&d->blend)[3] = 1;
    ((unsigned char *)&d->blend)[4] = 0;
    d->flags |= 32;
    d->corner[0][0] = -117 * 16;
    d->corner[0][1] = -96 * 16;
    d->corner[1][0] = -38 * 16;
    d->corner[1][1] = 79 * 16;
    d->flags |= 2;
    d->coordinate[0] = 16;
    d->coordinate[1] = 16;
    d->coordinate[2] = 80 * 16;
    d->coordinate[3] = 176 * 16;
    d->flags &= ~8;
    d->flags |= 4;
    d->order = 3;
    picture_queue_draw(d);
    event_draw_picture(0, 0, 1.0f);
}

int amusement_00_use_coaster_key(void)
{
    switch(amusement_00_event_step){
    case 0:
        player_request_event_action(2);
        sound_se_play(0x4a51, 1.0f, 0.0f);
        ++amusement_00_event_step;
    case 1:
        if(!event_show_message(0x3f)) return 0;
        screen_fade_start(3,0.5f);
        sound_se_play(0x4a4f, 1.0f, 0.0f);
        ++amusement_00_event_step;
    case 2:
        if(!screen_fade_get_state(2)) return 0;
        event_flags_736|=0x80;
        screen_fade_start(5,0.5f);
        player_request_event_action(0);
        amusement_00_event_step=0;
        break;
    }
    return 1;
}

int amusement_00_exclude_event_line(int selector)
{
    int enabled;
    switch (selector) {
    case 1: enabled = ((event_flags_736 >> 9) & 1) ? 0 : 1; break;
    }
    return enabled;
}

/* SH3_RODATA 0x01f72ce0 */
void amusement_00_enter_room(void)
{
    extern unsigned int event_flags_736;
    amusement_00_coaster_sound_is_started = 0;
    amusement_00_event_step = 0;
    switch ((short)map_get_room()) {
    case 0xd1:
    case 0xd3:
    case 0xd5:
    case 0xd6:
        break;
    case 0xd2:
        if ((event_flags_32 >> 30) & 1)
            break;
        inventory_add_item(15);
        inventory_add_item(15);
        inventory_add_item(15);
        inventory_add_item(15);
        inventory_add_item(17);
        inventory_add_item(18);
        inventory_add_item(19);
        inventory_add_item(12);
        inventory_add_item(10);
        inventory_add_item(1);
        inventory_add_item(2);
        inventory_add_item(34);
        inventory_set_item_in_use(34, 1);
        inventory_set_item_in_use(31, 1);
        inventory_equip_weapon(1);
        screen_fade_start(2, 0.0f);
        inventory_reload_weapon(15);
        inventory_reload_weapon(17);
        return;
    case 0xd4:
        event_flags_736 &= ~0x400u;
        break;
    case 0xd7:
        amusement_00_coaster_stopped_scene_is_running = 0;
        break;
    }
}

/* SH3_RODATA 0x01f72c20 */
/* SH3_RODATA 0x01f72c30 */
static const Vector first = {{-103802.0f, -4900.0f, 21548.0f, 0.0f}};
static const Vector second = {{-63461.0f, -2600.0f, 8814.0f, 0.0f}};
void amusement_00_start_coaster_sound(void)
{
    extern unsigned event_flags_736;
    amusement_00_coaster_sound_is_started = 1;
    switch ((short)map_get_room()) {
    case 0xd6:
        if (!((event_flags_736 >> 6) & 1)) {
            Vector pos = first;
            amusement_00_coaster_sound_handle = event_sound_start_loop(0x3b60, &pos, 0, 0, 1.0f, 5000.0f);
        } else amusement_00_coaster_sound_handle = -1;
        break;
    case 0xd7:
        if (!((event_flags_736 >> 6) & 1)) {
            Vector pos = second;
            amusement_00_coaster_sound_handle = event_sound_start_loop(0x3b60, &pos, 0, 0, 1.0f, 5000.0f);
        } else amusement_00_coaster_sound_handle = -1;
        break;
    }
}

static inline void updateSound(int key, const Vector *point, float gain, float range, int mode, int pitch, int sound)
{
    event_sound_update_loop(key, point, mode, pitch, sound, gain, range);
}

/* SH3_RODATA 0x01f72d00 */
void amusement_00_update_room(void)
{
    extern short map_get_room(void);
    if (!amusement_00_coaster_sound_is_started) amusement_00_start_coaster_sound();
    switch (map_get_room()) {
    case 210:
        if (!CHECK(1) || CHECK(79)) event_set_map_part_flag(1);
        if (player_is_fall_prevented() == 1) {
            collision_add_dynamic_walls(amusement_00_room_210_fall_guard_walls_a);
            collision_add_dynamic_walls(amusement_00_room_210_fall_guard_walls_b);
            collision_add_dynamic_walls(amusement_00_room_210_fall_guard_walls_c);
            collision_add_dynamic_walls(amusement_00_room_210_fall_guard_walls_d);
        }
        collision_add_dynamic_walls(amusement_00_room_210_walls);
        if (CHECK(62)) event_set_map_part_flag(3);
        break;
    case 211:
        if (player_is_fall_prevented() == 1) {
            collision_add_dynamic_walls(amusement_00_room_211_fall_guard_walls);
        }
        break;
    case 212:
        if (CHECK(746) && amusement_00_drop_sweets_behind()) {
            SET(745);
            CLEAR(746);
        }
        if (CHECK(745)) {
            event_set_map_part_flag(1);
            collision_add_dynamic_walls(amusement_00_room_212_after_drop_walls);
            if (!CHECK(747)) event_set_map_part_flag(22);
        } else event_set_map_part_flag(2);
        break;
    case 213:
        if (player_is_fall_prevented() == 1) {
            collision_add_dynamic_walls(amusement_00_room_213_fall_guard_walls_a);
            collision_add_dynamic_walls(amusement_00_room_213_fall_guard_walls_b);
        }
        break;
    case 214:
        if (CHECK(743)) event_set_map_part_flag(2);
        else {
            event_set_map_part_flag(1);
            collision_add_dynamic_walls(amusement_00_room_214_before_walls);
        }
        if (CHECK(742)) event_set_map_part_flag(3);
        if (player_is_fall_prevented() == 1) {
            collision_add_dynamic_walls(amusement_00_room_214_fall_guard_walls_a);
            collision_add_dynamic_walls(amusement_00_room_214_fall_guard_walls_b);
            collision_add_dynamic_walls(amusement_00_room_214_fall_guard_walls_c);
            collision_add_dynamic_walls(amusement_00_room_214_fall_guard_walls_d);
        }
        if (amusement_00_coaster_sound_handle != -1) {
            Vector point = amusement_00_room_214_coaster_sound_position;
            updateSound(0x3b60, &point, 1.0f, 5000.0f, 0, 0, amusement_00_coaster_sound_handle);
        }
        break;
    case 215:
        if (CHECK(743)) event_set_map_part_flag(2);
        else event_set_map_part_flag(1);
        if (!amusement_00_coaster_stopped_scene_is_running && player_is_fall_prevented() == 1) {
            collision_add_dynamic_walls(amusement_00_room_215_fall_guard_walls_a);
            collision_add_dynamic_walls(amusement_00_room_215_fall_guard_walls_b);
            collision_add_dynamic_walls(amusement_00_room_215_fall_guard_walls_c);
        }
        if (amusement_00_coaster_sound_handle != -1) {
            Vector point = amusement_00_room_215_coaster_sound_position;
            updateSound(0x3b60, &point, 1.0f, 5000.0f, 0, 0, amusement_00_coaster_sound_handle);
        }
        break;
    case 209:
    default: break;
    }
}

static inline void sendSound(int id, float *point, float gain, float range, int mode, int pitch)
{
    sound_se_play_at(id, point, mode, pitch, gain, range);
}
static inline void playAt(int id, float *point, float gain)
{
    sendSound(id, point, gain, 10000.0f, 0, 0);
}
int amusement_00_drop_sweets_behind(void)
{
    extern unsigned event_flags_736;
    float pos[4], direction[4];
    double x, z, distance, radius;
    switch (amusement_00_event_step) {
    case 0:
        if (!((event_flags_736 >> 8) & 1))
            return 0;
        amusement_00_drop_trigger_distance = 1500.0f + 3000.0f * math_random_float();
        ++amusement_00_event_step;
    case 1:
        player_get_position_xz(&pos[0], &pos[2]);
        x = pow(float_to_double(pos[0] - 23000.0f), 2.0);
        z = pow(float_to_double(pos[2] - (-18200.0f)), 2.0);
        distance = softfloat_add_double(x, z);
        radius = pow(float_to_double(amusement_00_drop_trigger_distance), 2.0);
        if (softfloat_is_double_less(distance, radius))
            return 0;
        camera_get_rotation(direction);
        if (!(direction[1] < -1.5707964f && direction[1] > -3.1415927f))
            return 0;
        pos[0] = 23000.0f;
        pos[1] = 0.0f;
        pos[2] = -18200.0f;
        playAt(0x3b62, pos, 1.0f);
        amusement_00_event_step = 0;
        break;
    }
    return 1;
}
