/* Stage file building_b_01. */

#include "sprite.h"
#include "vector.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-store-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "stages/building_b_01.h"
#include "game/cutscene/cutscene_play.h"
#include "game/effect/screen_fade.h"
#include "game/effect/screen_filter.h"
#include "game/event/event_common.h"
#include "game/file/file_server_requests.h"
#include "game/graphics/picture_2d.h"
#include "game/input/pad_manager.h"
#include "game/lighting/shadow_volume.h"
#include "game/main/frame_time.h"
#include "game/main/global_flags.h"
#include "game/map/room_lookup.h"
#include "game/memory/memory_segments.h"
#include "game/player/player_access.h"
#include "game/save/game_data.h"
#include "game/save/save_data.h"
#include "game/sound/sd_sound_control.h"

typedef struct { float time; void *data; } Cue;
typedef struct { int handle, id, token; short flags, pad; } Small;

#define CHECK(n) ((event_flags_0[(n) >> 5] >> ((n) & 31)) & 1)
#define SET(n) (event_flags_0[(n) >> 5] |= 1u << ((n) & 31))
#define CLEAR(n) (event_flags_0[(n) >> 5] &= ~(1u << ((n) & 31)))
typedef struct { char work[0xa8]; int step; } Event;

extern int sound_se_play_at(int, float *, int, int, float, float);
extern int event_play_cutscene(void *, void *);
extern void event_get_locator_matrices(Matrix **, int *, int);
extern int event_play_voiced_scene(int, int, const void *);
extern char *picture_get_sprite(int);
extern void player_get_position(float *);
extern float math_wrap_angle(float);
extern void math_matrix_rotate_x(Matrix *, Matrix *, float);
extern void memory_clear(void *,int);
extern void math_matrix_multiply(Matrix *, const Matrix *, const Matrix *);
extern void background_part_set_matrix(int, const Matrix *);
extern unsigned event_flags_352;
extern unsigned event_flags_384;
extern unsigned event_flags_416;
extern unsigned event_flags_864;
extern unsigned event_flags_1696;
extern unsigned event_flags_2912;
extern void building_b_01_draw_black_screen(void);
extern void building_b_01_draw_page_picture(Small *base,int i);
extern char building_b_01_otherworld_voice_subtitle_times[];
extern Cue building_b_01_faucet_vibration_cues[];
extern char building_b_01_faucet_cutscene_record[];
extern char building_b_01_faucet_cutscene_fades[];
extern char building_b_01_vincent_meeting_cutscene_record[];
extern char building_b_01_vincent_meeting_cutscene_fades[];
extern int building_b_01_elevator_step;
extern float building_b_01_elevator_elapsed_seconds;
extern volatile float building_b_01_tilt_part_amount;
extern int D_01f6f118;
extern int building_b_01_chemistry_book_press_count;
extern Cue *building_b_01_faucet_vibration_cue;
extern int building_b_01_faucet_step;
extern int building_b_01_otherworld_voice_step;

void building_b_01_draw_black_screen(void)
{
    char *p;
    screen_filter_request_letterbox(0);
    p=picture_get_sprite(0);
    memory_clear(p,0x44);
    p[0x2c]=0;
    p[0x2d]=0;
    p[0x2e]=0;
    *(short *)(p+0x42)|=0x10;
    picture_queue_draw(p);
}

int building_b_01_play_otherworld_voice(void)
{
    building_b_01_draw_black_screen();
    switch (building_b_01_otherworld_voice_step) {
    case 0:
        player_request_event_action(2);
        ++building_b_01_otherworld_voice_step;
        screen_fade_start(1, 0.0f);
        global_flag_set(7);
        return 0;
    }
    global_flag_set(7);
    if (pad_is_action_on_in_mode(0, 0, 1, 4)) {
        sound_queued_stream_fade_out(5);
        cutscene_subtitle_stop();
    } else if (!event_play_voiced_scene(11, 62, building_b_01_otherworld_voice_subtitle_times)) {
        return 0;
    }
    global_flag_clear(7);
    player_request_event_action(0);
    event_reset_voiced_scene();
    screen_fade_start(2, 0.0f);
    return 1;
}

int building_b_01_play_faucet_cutscene(void)
{
    int result = 0;
    switch (building_b_01_faucet_step) {
    case 0:
        event_flags_864 |= 1u << 29;
        save_data_store_game(0);
        ++building_b_01_faucet_step;
        building_b_01_faucet_vibration_cue = building_b_01_faucet_vibration_cues;
        screen_fade_start(2, 0.0f);
        break;
    default:
        result = event_play_cutscene(building_b_01_faucet_cutscene_record, building_b_01_faucet_cutscene_fades);
        if (result) {
            sound_stream_play(0x2745, 3, 1, 1.0f);
            event_flags_864 &= ~(1u << 29);
            event_flags_2912 |= 1u << 16;
            screen_fade_start(5, 0.5f);
            pad_vibration_stop(0);
        } else {
            float now = cutscene_get_frame();
            while (building_b_01_faucet_vibration_cue->time > 0.0f) {
                if (building_b_01_faucet_vibration_cue->time > now)
                    break;
                pad_vibration_play(0, 1.0f, building_b_01_faucet_vibration_cue->data);
                ++building_b_01_faucet_vibration_cue;
            }
        }
    }
    return result;
}

void building_b_01_play_vincent_meeting(void)
{
    if(!event_play_cutscene(building_b_01_vincent_meeting_cutscene_record,building_b_01_vincent_meeting_cutscene_fades))
        event_flags_864 |=0x20000000u;
    else
        event_flags_864 &=~0x20000000u;
}

void building_b_01_draw_page_picture(Small *base,int i)
{
    Small *a=base+i;
    Sprite *b=(Sprite *)((int)base + i*sizeof(Sprite) + 0x20);
    a->handle=(int)picture_get_buffer(i);
    a->id=-1;
    a->token=-1;
    a->flags=0;
    picture_queue_upload(a);
    memory_clear(b,sizeof(*b));
    b->texture=(int)picture_get_buffer(i);
    b->unk04=-1;
    b->clut=-1;
    b->flags|=1;
    b->order=1;
    picture_queue_draw(b);
}

/* SH3_RODATA 0x01f6f080 */
int building_b_01_examine_photo_note(void)
{
    extern unsigned event_flags_0[];
    Event *event = memory_segment_get_address(9);
    if (!CHECK(379)) {
        memory_clear(event, sizeof(*event));
        SET(379);
        event->step = 0;
    }
    switch (event->step) {
    case 0:
        player_request_event_action(2);
        if (!event_show_message(64)) return 0;
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        event_reset_message();
        event_reset_background_dim();
        event_start_screen_mode();
        picture_load_to_buffer(13, 0);
        picture_load_to_buffer(12, 1);
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        event->step = 1;
    case 1:
        if (!file_server_is_request_done(0, 1)) break;
        if (!screen_fade_get_state(2)) break;
        screen_fade_start(5, 0.8f);
        event->step = 2;
        break;
    case 2:
        building_b_01_draw_page_picture((Small *)event, 0);
        if (screen_fade_get_state(4)) event->step = 3;
        break;
    case 3:
        building_b_01_draw_page_picture((Small *)event, 0);
        if (pad_is_action_on_in_mode(0, 0, 1, 0x80000)) event->step = 4;
        break;
    case 4:
        building_b_01_draw_page_picture((Small *)event, 0);
        event_dim_background(1);
        if (!event_show_message(65)) return 0;
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        event_reset_message();
        event_reset_background_dim();
        event->step = 5;
        break;
    case 5:
        if (!screen_fade_get_state(2)) break;
        screen_fade_start(5, 0.8f);
        event->step = 6;
        break;
    case 6:
        building_b_01_draw_page_picture((Small *)event, 1);
        if (screen_fade_get_state(4)) event->step = 7;
        break;
    case 7:
        building_b_01_draw_page_picture((Small *)event, 1);
        if (pad_is_action_on_in_mode(0, 0, 1, 0x80000)) event->step = 8;
        break;
    case 8:
        building_b_01_draw_page_picture((Small *)event, 1);
        event_dim_background(1);
        if (!event_show_message(66)) return 0;
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        event_reset_message();
        event->step = 9;
        break;
    case 9:
        if (!screen_fade_get_state(2)) break;
        event->step = 10;
    default:
        event_end_screen_mode();
        screen_fade_start(5, 0.8f);
        SET(1442);
        CLEAR(379);
        player_request_event_action(0);
        return 1;
    }
    return 0;
}

int building_b_01_read_chemistry_book(void)
{
    int index;
    float position[4];
    if (!((event_flags_352 >> 26) & 1)) {
        player_request_event_action(2);
        building_b_01_chemistry_book_press_count = 0;
        event_flags_352 |= 1u << 26;
    }
    index = game_data_get_riddle_level() == 0 ? 0x43 : 0x44;
    if (pad_is_action_on_in_mode(0, 0, 1, 1)) {
        if (building_b_01_chemistry_book_press_count == 1) {
            player_get_position(position);
            sound_se_play_at(0x34bc, position, 0, 0, 1.0f, 10000.0f);
        }
        ++building_b_01_chemistry_book_press_count;
    }
    if (!event_show_message(index))
        return 0;
    if (!((event_flags_416 >> 5) & 1))
        event_flags_416 |= 1u << 5;
    event_flags_352 &= ~(1u << 26);
    player_request_event_action(0);
    return 1;
}

void building_b_01_update_tilt_part(void)
{
    Matrix *models[4];
    int counts[4];
    Matrix pose;
    Matrix rotation;
    Vector position;
    float input;
    float angle;

    event_get_locator_matrices(models, counts, 5);
    sh3_copy_quad(&position, &models[0]->row[3]);
    building_b_01_tilt_part_amount = 0.0f;
    sh3_store_matrix4(models[0], &pose);

    input = building_b_01_tilt_part_amount;
    angle = math_wrap_angle((0.897971928f * (input * input)) / 0.640000045f);
    sh3_vu_identity4(&rotation);
    math_matrix_rotate_x(&rotation, &rotation, angle);
    math_matrix_multiply(&pose, &pose, &rotation);
    background_part_set_matrix(1, &pose);
}

int building_b_01_use_elevator(void)
{
    int result=0;
    if ((event_flags_384 >> 0x16 & 1) == 0) {
        building_b_01_elevator_step = 0;
        event_flags_384 = event_flags_384 | 0x400000;
        building_b_01_elevator_elapsed_seconds = 0.0f;
        screen_fade_start(3,1.5f);
        event_start_screen_mode();
        sound_se_play(0x4a59, 1.0f, 0.0f);
    }
    building_b_01_elevator_elapsed_seconds += frame_get_seconds();
    switch(building_b_01_elevator_step) {
    case 0:
        if (building_b_01_elevator_elapsed_seconds < 0.5f) return 0;
        sound_se_play(0x4a58, 1.0f, 0.0f);
        ++building_b_01_elevator_step;
    case 1:
        if (building_b_01_elevator_elapsed_seconds < 1.5f) return 0;
        event_end_screen_mode();
        ++building_b_01_elevator_step;
        break;
    default:
        result=1;
        event_flags_384 &= 0xffbfffff;
        event_flags_1696 = event_flags_1696 | 0x40;
        event_flags_2912 = event_flags_2912 | 0x80;
        event_flags_384 |= 0x80;
        break;
    }
    return result;
}

void building_b_01_enter_room(void)
{
    extern unsigned event_flags_0;
    switch(map_get_room()){
    case 0x83:
        if(((event_flags_0>>18)&1) && !((event_flags_0>>19)&1)) screen_fade_start(2,0.0f);
        building_b_01_otherworld_voice_step=0;
        building_b_01_faucet_step=0;
        break;
    case 0x84:
        D_01f6f118=0;
        event_flags_2912|=0x20000;
        break;
    case 0x86: event_flags_1696|=0x1000; break;
    }
}

void building_b_01_update_room(void)
{
    switch (map_get_room()) {
    case 0x83:
        break;
    case 0x87:
        if (game_data_get_riddle_level() != 2) {
            event_set_map_part_flag(19);
            event_flags_1696 |= 0x8000;
        } else {
            event_flags_1696 &= ~0x8000u;
        }
        if (!((event_flags_384 >> 14) & 1)) {
            event_set_map_part_flag(18);
            event_flags_1696 |= 0x4000;
        } else {
            shadow_background_hide_begin(0xf1);
            shadow_background_hide_part(0xf1, 15);
            event_flags_1696 &= ~0x4000u;
        }
        break;
    case 0x86:
        if (!((event_flags_352 >> 28) & 1)) {
            event_set_map_part_flag(6);
            event_flags_1696 |= 0x2000;
        } else {
            event_flags_1696 &= ~0x2000u;
        }
        break;
    case 0x84:
        building_b_01_update_tilt_part();
        break;
    }
}
