/* menu/game_over_screen: 0x002f4510 to 0x002f48b0. The grouping is well supported. */

#include "sprite.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-integer-v1.h"
#include "ps2-helpers/vu-fixed4-v1.h"
#include "game/menu/game_over_screen.h"
#include "game/effect/screen_fade.h"
#include "game/file/file_server_requests.h"
#include "game/graphics/picture_2d.h"
#include "game/input/pad_manager.h"
#include "game/main/frame_time.h"
#include "game/main/game_timer.h"
#include "game/main/global_flags.h"
#include "game/main/mode_stack.h"
#include "game/map/room_lookup.h"
#include "game/menu/message_file.h"
#include "game/menu/message_text.h"
#include "game/save/game_data.h"
#include "game/sound/sd_sound_control.h"

extern Sprite *picture_get_upload(int);
extern Sprite *picture_get_sprite(int);
extern int game_data_get_game_over_points(void);
extern float math_random_float(void);
extern void memory_clear(void *, unsigned);
extern float game_over_screen_picture_corners;
extern float game_over_screen_picture_corners_top;
extern float game_over_screen_picture_corners_right;
extern float game_over_screen_picture_corners_bottom;
extern short game_over_screen_upper_half_uv;
extern short game_over_screen_upper_half_uv_v0;
extern short game_over_screen_upper_half_uv_u1;
extern short game_over_screen_upper_half_uv_v1;
extern short game_over_screen_lower_half_uv;
extern short game_over_screen_lower_half_uv_v0;
extern short game_over_screen_lower_half_uv_u1;
extern short game_over_screen_lower_half_uv_v1;

int game_over_screen_run(void)
{
    int done = 0;
    mode_stack_push();
    switch (mode_stack_get()) {
    case 0:
        if (map_get_room() == 221 || map_get_room() == 222 || map_get_room() == 223)
            global_flag_set(13);
        sound_noise_fade_out(3);
        sound_se_stop_all();
        picture_load_to_buffer(116, 0);
        picture_load_to_buffer(117, 4);
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        if ((sound_stream_get_id(0) != 1 || !sound_stream_is_not_fading(0)) &&
            (sound_stream_get_id(1) != 1 || !sound_stream_is_not_fading(1)))
            sound_stream_play(2, 3, 1, 1.0f);
        mode_stack_set(1);
        break;
    case 1:
        if (file_server_is_request_done(0, 1) && screen_fade_get_state(2)) {
            screen_fade_start(5, 0.8f);
            game_over_screen_reset_timers();
            game_timer_control(2);
            mode_stack_set(2);
        }
        break;
    case 2: {
        int skip = 0;
        game_over_screen_draw();
        if (pad_is_action_on_in_mode(0, 0, 1, 1) || pad_is_action_on_in_mode(0, 0, 1, 2) || pad_is_action_on_in_mode(0, 0, 1, 4)) {
            screen_fade_start(2, 0.0f);
            skip = 1;
        }
        if (game_timer_has_passed(8.0f)) screen_fade_start(4, 2.5f);
        if (skip || sound_stream_is_stopped(2)) {
            game_data_add_game_over_points();
            if (game_data_get_game_over_points() >= 12 && !game_data_is_extra_available(11)) {
                global_flag_set(1);
                mode_stack_set(3);
            } else {
                sound_stream_fade_out(2, 6);
                done = 1;
            }
        }
        break;
    }
    case 3:
        if (message_load_file(5)) {
            message_show((void *)((int)message_get_common_file()), 68);
            mode_stack_set(4);
        }
        break;
    case 4:
        if (message_get_choice() != -1) {
            message_reset_style();
            game_data_set_extra_flag(11);
            global_flag_set(14);
            global_flag_clear(1);
            sound_stream_fade_out(2, 6);
            done = 1;
        }
        break;
    }
    mode_stack_pop();
    return done;
}

void game_over_screen_reset_timers(void)
{
    extern int game_over_screen_elapsed_seconds;
    extern int game_over_screen_left_shift_timer_seconds;
    extern int game_over_screen_left_copy_offset;
    extern int game_over_screen_right_shift_timer_seconds;
    extern int game_over_screen_right_copy_offset;
    game_over_screen_elapsed_seconds = 0;
    game_over_screen_left_shift_timer_seconds = 0;
    game_over_screen_left_copy_offset = 0;
    game_over_screen_right_shift_timer_seconds = 0;
    game_over_screen_right_copy_offset = 0;
}

static inline void setup_sprite(Sprite *sprite, int texture, int layer)
{
    memory_clear(sprite, sizeof(*sprite));
    (*(void **)&sprite->texture) = picture_get_buffer(texture);
    sprite->unk04 = -1;
    sprite->clut = -1;
    sprite->flags |= 1;
    sprite->order = layer;
}
static inline void finish_sprite(Sprite *sprite,
                                 const short *u0, const short *v0,
                                 const short *u1, const short *v1,
                                 int alpha, int fixedBlend)
{
    sprite->flags |= 2;
    sprite->coordinate[0] = *u0;
    sprite->coordinate[1] = *v0;
    sprite->coordinate[2] = *u1;
    sprite->coordinate[3] = *v1;
    sprite->flags &= ~8;
    sprite->flags |= 4;
    sprite->color[3] = alpha;
    (*(unsigned char *)&sprite->blend) = 0;
    (*(unsigned char *)&sprite->blend[1]) = 1;
    (*(unsigned char *)&sprite->blend[2]) = 0;
    (*(unsigned char *)&sprite->blend[3]) = 1;
    sprite->blend_fix = fixedBlend;
    sprite->flags |= 0x20;
    picture_queue_draw(sprite);
}
void game_over_screen_draw(void)
{
    extern float game_over_screen_elapsed_seconds;
    extern float game_over_screen_left_shift_timer_seconds;
    extern float game_over_screen_left_copy_offset;
    extern float game_over_screen_right_shift_timer_seconds;
    extern float game_over_screen_right_copy_offset;
    Sprite *entry;
    Sprite *base;
    float xJitter, yJitter, elapsed, sample, excess;
    int alpha;
    Sprite *sprite;

    entry = picture_get_upload(0);
    (*(void **)&entry->texture) = picture_get_buffer(0);
    entry->unk04 = -1;
    entry->clut = -1;
    entry->corner[0][0] = 0;
    picture_queue_upload(entry);

    sprite = picture_get_sprite(0);
    setup_sprite(sprite, 0, 1);
    picture_queue_draw(sprite);

    xJitter = math_random_float() - 0.5f;
    yJitter = math_random_float() - 0.5f;
    elapsed = frame_get_seconds();
    game_over_screen_elapsed_seconds = game_over_screen_elapsed_seconds + elapsed;
    elapsed = frame_get_seconds();
    game_over_screen_left_shift_timer_seconds = game_over_screen_left_shift_timer_seconds + elapsed;
    sample = math_random_float();
    if (!(game_over_screen_left_shift_timer_seconds / 4.0f <= sample)) {
        game_over_screen_left_shift_timer_seconds = 0.0f;
        excess = sh3_fpu_max(0.0f, game_over_screen_elapsed_seconds - 3.5f);
        sample = math_random_float();
        game_over_screen_left_copy_offset = sample * (8.0f + excess / 2.0f);
    }
    elapsed = frame_get_seconds();
    game_over_screen_right_shift_timer_seconds = game_over_screen_right_shift_timer_seconds + elapsed;
    sample = math_random_float();
    if (!(game_over_screen_right_shift_timer_seconds / 4.0f <= sample)) {
        game_over_screen_right_shift_timer_seconds = 0.0f;
        excess = sh3_fpu_max(0.0f, game_over_screen_elapsed_seconds - 3.5f);
        sample = math_random_float();
        game_over_screen_right_copy_offset = sample * (8.0f + excess / 2.0f);
    }

    entry = picture_get_upload(1);
    (*(void **)&entry->texture) = picture_get_buffer(4);
    entry->unk04 = -1;
    entry->clut = -1;
    entry->corner[0][0] = 2;
    picture_queue_upload(entry);

    if (!(game_over_screen_elapsed_seconds <= 0.5f)) {
        alpha = sh3_int_min(sh3_fpu_to_int(128.0f * (game_over_screen_elapsed_seconds - 0.5f) / 2.5f), 128);
        sprite = picture_get_sprite(1);
        setup_sprite(sprite, 4, 3);
        sprite->corner[0][0] = sh3_fixed4_from_float(game_over_screen_picture_corners + xJitter);
        sprite->corner[0][1] = sh3_fixed4_from_float(game_over_screen_picture_corners_top + yJitter);
        sprite->corner[1][0] = sh3_fixed4_from_float(game_over_screen_picture_corners_right + xJitter);
        sprite->corner[1][1] = sh3_fixed4_from_float(game_over_screen_picture_corners_bottom + yJitter);
        finish_sprite(sprite, &game_over_screen_upper_half_uv, &game_over_screen_upper_half_uv_v0, &game_over_screen_upper_half_uv_u1, &game_over_screen_upper_half_uv_v1, alpha, 0);
    }

    if (!(game_over_screen_elapsed_seconds <= 2.0f)) {
        alpha = sh3_int_min(sh3_fpu_to_int(128.0f * (game_over_screen_elapsed_seconds - 2.0f) / 3.0f), 128);
        sprite = picture_get_sprite(2);
        setup_sprite(sprite, 4, 4);
        sprite->corner[0][0] = sh3_fixed4_from_float((game_over_screen_picture_corners + xJitter) - game_over_screen_left_copy_offset);
        sprite->corner[0][1] = sh3_fixed4_from_float(game_over_screen_picture_corners_top + yJitter);
        sprite->corner[1][0] = sh3_fixed4_from_float((game_over_screen_picture_corners_right + xJitter) - game_over_screen_left_copy_offset);
        sprite->corner[1][1] = sh3_fixed4_from_float(game_over_screen_picture_corners_bottom + yJitter);
        finish_sprite(sprite, &game_over_screen_lower_half_uv, &game_over_screen_lower_half_uv_v0, &game_over_screen_lower_half_uv_u1, &game_over_screen_lower_half_uv_v1, alpha >> 2, 128);

        sprite = picture_get_sprite(3);
        setup_sprite(sprite, 4, 5);
        sprite->corner[0][0] = sh3_fixed4_from_float(game_over_screen_right_copy_offset + (game_over_screen_picture_corners + xJitter));
        sprite->corner[0][1] = sh3_fixed4_from_float(game_over_screen_picture_corners_top + yJitter);
        sprite->corner[1][0] = sh3_fixed4_from_float(game_over_screen_right_copy_offset + (game_over_screen_picture_corners_right + xJitter));
        sprite->corner[1][1] = sh3_fixed4_from_float(game_over_screen_picture_corners_bottom + yJitter);
        finish_sprite(sprite, &game_over_screen_lower_half_uv, &game_over_screen_lower_half_uv_v0, &game_over_screen_lower_half_uv_u1, &game_over_screen_lower_half_uv_v1, alpha >> 2, 128);

        sprite = picture_get_sprite(4);
        setup_sprite(sprite, 4, 6);
        sprite->corner[0][0] = sh3_fixed4_from_float(game_over_screen_picture_corners + xJitter);
        sprite->corner[0][1] = sh3_fixed4_from_float(game_over_screen_picture_corners_top + yJitter);
        sprite->corner[1][0] = sh3_fixed4_from_float(game_over_screen_picture_corners_right + xJitter);
        sprite->corner[1][1] = sh3_fixed4_from_float(game_over_screen_picture_corners_bottom + yJitter);
        finish_sprite(sprite, &game_over_screen_lower_half_uv, &game_over_screen_lower_half_uv_v0, &game_over_screen_lower_half_uv_u1, &game_over_screen_lower_half_uv_v1, alpha, 128);
    }
}
