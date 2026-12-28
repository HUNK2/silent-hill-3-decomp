/* Stage file motel_00. */

#include "stages/motel_00.h"
#include "game/cutscene/cutscene_play.h"
#include "game/effect/screen_fade.h"
#include "game/event/event_common.h"
#include "game/input/pad_manager.h"
#include "game/lighting/shadow_volume.h"
#include "game/main/frame_time.h"
#include "game/main/game_timer.h"
#include "game/map/map_part_transform.h"
#include "game/player/player_access.h"
#include "game/save/save_data.h"
#include "game/sound/sd_sound_control.h"

extern int event_play_cutscene(void *,void *);
extern unsigned event_flags_544;
extern unsigned event_flags_864;
extern unsigned event_flags_1504;
extern char motel_00_douglas_cutscene_record[];
extern char motel_00_douglas_cutscene_fades[];
extern unsigned char motel_00_claudia_cutscene_record[];
extern unsigned char motel_00_claudia_cutscene_fades[];
extern char motel_00_vincent_cutscene_record[];
extern char motel_00_vincent_cutscene_fades[];
extern int motel_00_cutscene_step;

int motel_00_play_cutscene_41_douglas(void)
{
    int ready=event_play_cutscene(motel_00_douglas_cutscene_record,motel_00_douglas_cutscene_fades);
    event_hide_map_part(5);
    switch(motel_00_cutscene_step){
    case 0:
        player_request_event_action(2);
        save_data_store_game(0);
        screen_fade_start(2,0.0f);
        ++motel_00_cutscene_step;
        break;
    }
    if(ready){
        event_flags_1504 |= 0x800;
        screen_fade_start(5,0.8f);
        player_request_event_action(0);
        motel_00_cutscene_step=0;
    }
    return ready;
}

int motel_00_play_cutscene_48_claudia(void)
{
    int done = 0;
    switch (motel_00_cutscene_step) {
    case 0:
        screen_fade_start(2, 0.0f);
        event_flags_864 |= 0x20000000;
        ++motel_00_cutscene_step;
        /* fall through */
    case 1:
        done = event_play_cutscene(motel_00_claudia_cutscene_record, motel_00_claudia_cutscene_fades);
        if (cutscene_get_state() == 2) {
            game_timer_start();
            ++motel_00_cutscene_step;
        }
        break;
    case 2:
        if (pad_is_action_on_in_mode(0, 0, 1, 4)) {
            motel_00_cutscene_step = 4;
            sound_queued_stream_fade_out(5);
            cutscene_end();
        } else {
            cutscene_voice_update(7);
            if (game_timer_has_passed(31.489f - 7.0f * frame_get_seconds())) ++motel_00_cutscene_step;
        }
        break;
    case 3:
        done = event_play_cutscene(motel_00_claudia_cutscene_record, motel_00_claudia_cutscene_fades);
        if (done) motel_00_cutscene_step = 0;
        break;
    case 4:
        motel_00_cutscene_step = 0;
        done = 1;
        event_flags_864 &= ~0x20000000u;
        break;
    }
    return done;
}

void motel_00_play_cutscene_49_vincent(void)
{
    if(event_play_cutscene(motel_00_vincent_cutscene_record,motel_00_vincent_cutscene_fades))
        event_flags_864 &=~0x20000000u;
    else
        event_flags_864 |=0x20000000u;
}

void motel_00_enter_room(void)
{
    extern int motel_00_rotating_part_angle;
    motel_00_rotating_part_angle = 0;
    motel_00_cutscene_step = 0;
}

void motel_00_update_room(void)
{
    extern float motel_00_rotating_part_angle;
    if (!cutscene_get_id()) event_set_map_part_flag(1);
    if (((event_flags_544 >> 3) & 1) == 0) event_set_map_part_flag(4);
    else event_set_map_part_flag(5);
    motel_00_rotating_part_angle += 45.0f * frame_get_seconds();
    if (motel_00_rotating_part_angle > 180.0f) motel_00_rotating_part_angle -= 360.0f;
    background_part_rotate_y(1, 0.017453292f * motel_00_rotating_part_angle);
    shadow_background_move_begin(31);
    shadow_background_move_part(31, 0, 1);
}
