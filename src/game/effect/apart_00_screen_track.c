/* effect/apart_00_screen_track: 0x00332f00 to 0x00332f20. The grouping is likely. */

#include "game/effect/apart_00_screen_track.h"
#include "game/cutscene/cutscene_play.h"
#include "game/cutscene/cutscene_stream.h"
#include "game/effect/screen_filter_track.h"
#include "game/effect/sewer_scene_water.h"

extern void screen_filter_track_apply(float, void *);
extern char apart_00_screen_filter_keys[];

void effect_apart_00_reset_screen_track(void) { FUN_00326410(); }

void effect_apart_00_end_screen_track(void) { screen_filter_track_end(); }

void effect_apart_00_apply_screen_track(void)
{
    switch (cutscene_get_id()) {
    case 0:
        break;
    case 35: {
        float frame = cutscene_get_frame();
        if (frame == 0.0f)
            frame = cutscene_stream_get_frame();
        screen_filter_track_apply(frame, apart_00_screen_filter_keys);
        break;
    }
    }
}
