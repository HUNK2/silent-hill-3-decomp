/* effect/mall_f_01_screen_track: 0x003272c0 to 0x003272e0. The grouping is likely. */

#include "game/effect/mall_f_01_screen_track.h"
#include "game/cutscene/cutscene_play.h"
#include "game/cutscene/cutscene_stream.h"
#include "game/effect/screen_filter_track.h"
#include "game/effect/sewer_scene_water.h"

extern void screen_filter_track_apply(float, void *);
extern char mall_f_01_screen_filter_keys[];

void mall_f_01_reset_screen_track(void) { FUN_00326410(); }

void mall_f_01_end_screen_track(void) { screen_filter_track_end(); }

void mall_f_01_update_screen_track(void)
{
    switch (cutscene_get_id()) {
    case 0:
        break;
    case 7: {
        float frame = cutscene_get_frame();
        if (frame == 0.0f)
            frame = cutscene_stream_get_frame();
        screen_filter_track_apply(frame, mall_f_01_screen_filter_keys);
        break;
    }
    }
}
