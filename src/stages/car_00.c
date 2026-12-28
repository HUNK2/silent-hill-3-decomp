/* Stage file car_00. */

#include "vector.h"
#include "stages/car_00.h"
#include "game/cutscene/cutscene_play.h"
#include "game/effect/screen_fade.h"
#include "game/input/pad_manager.h"
#include "game/inventory/inventory.h"
#include "game/player/player_access.h"
#include "game/sound/sd_sound_control.h"

#define CHECK(n) ((event_flags_0[(n) >> 5] >> ((n) & 31)) & 1)
#define SET(n) (event_flags_0[(n) >> 5] |= 1u << ((n) & 31))
#define CLEAR(n) (event_flags_0[(n) >> 5] &= ~(1u << ((n) & 31)))
/* Provisional timeline control, cue and aligned vector types. */

typedef struct { float time; void *data; } Cue;

extern int event_play_cutscene(void *, void *);
extern void cutscene_move_map_part_by_step(int, Vector *, Vector *);
extern unsigned event_flags_0[];
extern Cue car_00_scene_vibration_cues[];
extern Vector car_00_scene_map_part_position_step;
extern char car_00_scene_cutscene_record[];
extern char car_00_scene_cutscene_fades[];
extern Vector car_00_scene_map_part_rotation_step;
extern Cue *car_00_scene_vibration_cue;
extern int car_00_scene_sound_skip_was_requested;
extern int car_00_scene_step;

int car_00_play_scene(void)
{
    Vector a = car_00_scene_map_part_position_step;
    Vector b = car_00_scene_map_part_rotation_step;
    int done;
    float frame;
    switch (car_00_scene_step) {
    case 0:
        car_00_scene_vibration_cue = car_00_scene_vibration_cues;
        sound_stream_fade_out(2, 2);
        car_00_scene_sound_skip_was_requested = 0;
        ++car_00_scene_step;
        SET(893);
        player_request_event_action(2);
    case 1:
        done = event_play_cutscene(car_00_scene_cutscene_record, car_00_scene_cutscene_fades);
        if (cutscene_get_state() == 2) cutscene_move_map_part_by_step(1, &a, &b);
        frame = cutscene_get_frame();
        if (car_00_scene_vibration_cue->time > 0.0f && car_00_scene_vibration_cue->time <= frame) {
            pad_vibration_play(0, 1.0f, car_00_scene_vibration_cue->data);
            ++car_00_scene_vibration_cue;
        }
        if (!done) return 0;
        if (cutscene_was_skipped()) {
            pad_vibration_stop(0);
            CLEAR(893);
            player_request_event_action(0);
            return 1;
        }
        ++car_00_scene_step;
        screen_fade_start(2, 0.0f);
        return 0;
    default:
        if (!car_00_scene_sound_skip_was_requested && pad_is_action_on_in_mode(0, 0, 1, 4)) {
            sound_queued_stream_fade_out(5);
            car_00_scene_sound_skip_was_requested = 1;
        }
        if (!sound_stream_is_stopped(2)) return 0;
        CLEAR(893);
        player_request_event_action(0);
        pad_vibration_stop(0);
        inventory_equip_weapon(0);
        return 1;
    }
}

 void car_00_reset_scene_step(void) {
     car_00_scene_step=(int)(0); }
