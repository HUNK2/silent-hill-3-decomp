/* Stage file church_03. */

#include "stages/church_03.h"
#include "game/character/character_core.h"
#include "game/cutscene/cutscene_play.h"
#include "game/effect/screen_fade.h"
#include "game/enemy/enemy_manager.h"
#include "game/event/event_common.h"
#include "game/input/pad_manager.h"
#include "game/save/game_data.h"
#include "game/save/save_data.h"
#include "game/sound/sd_sound_control.h"

/* Consume at most two timed entries per update. */
typedef struct { float time; int id; } Cue;

extern void *character_find(int, int);
extern int event_play_cutscene(void *, void *);
extern unsigned event_flags_864;
extern char church_03_boss_intro_cutscene_record[];
extern char church_03_boss_intro_cutscene_fades[];
extern Cue church_03_boss_defeat_vibration_cues[];
extern char church_03_boss_defeat_cutscene_record[];
extern char church_03_boss_defeat_cutscene_fades[];
extern Cue *church_03_boss_defeat_vibration_cue;
extern int church_03_boss_scene_step;

int church_03_play_boss_intro_scene(void)
{
    void *object;
    int result;
    switch (church_03_boss_scene_step) {
    case 0:
        screen_fade_start(2, 0.0f);
        save_data_store_game(0);
        event_flags_864 |= 1u << 29;
        ++church_03_boss_scene_step;
        break;
    }
    object = character_find(0x214, 0x1cd);
    result = event_play_cutscene(church_03_boss_intro_cutscene_record, church_03_boss_intro_cutscene_fades);
    if (result) {
        event_flags_864 &= ~(1u << 29);
        screen_fade_start(5, 0.5f);
        church_03_boss_scene_step = 0;
        sound_stream_play(0x276b, 3, 1, 1.0f);
        if (object)
            character_set_visible(object, 1);
    } else if (object) {
        character_set_visible(object, 0);
    }
    event_show_map_part(1);
    return result;
}

int church_03_play_boss_defeat_scene(void)
{
    void *object;
    int done;
    float now;
    switch (church_03_boss_scene_step) {
    case 0:
        event_flags_864 |= 1u << 29;
        screen_fade_start(3, 0.5f);
        church_03_boss_defeat_vibration_cue = church_03_boss_defeat_vibration_cues;
        ++church_03_boss_scene_step;
        break;
    }
    object = character_find(0x214, 0x1cd);
    done = event_play_cutscene(church_03_boss_defeat_cutscene_record, church_03_boss_defeat_cutscene_fades);
    now = cutscene_get_frame();
    if (church_03_boss_defeat_vibration_cue->time > 0.0f && church_03_boss_defeat_vibration_cue->time <= now) {
        pad_vibration_play(0, 1.0f, (void *)church_03_boss_defeat_vibration_cue->id);
        ++church_03_boss_defeat_vibration_cue;
    }
    if (church_03_boss_defeat_vibration_cue->time > 0.0f && church_03_boss_defeat_vibration_cue->time <= now) {
        pad_vibration_play(0, 1.0f, (void *)church_03_boss_defeat_vibration_cue->id);
        ++church_03_boss_defeat_vibration_cue;
    }
    if (done) {
        pad_vibration_stop(0);
        church_03_boss_scene_step = 0;
        if (object)
            character_set_visible(object, 1);
    } else if (object) {
        character_set_visible(object, 0);
    }
    event_show_map_part(2);
    return done;
}

 void church_03_reset_scene_step(void) {
     church_03_boss_scene_step=(int)(0); }

void church_03_update_room(void)
{
    if(enemy_is_boss_defeated(5) && !((event_flags_864>>7)&1)){
        if(game_data_is_extra_available(8)) event_flags_864|=0x2000000;
        event_flags_864|=0x80;
        sound_stream_fade_out(2,2);
    }
    if((event_flags_864>>7)&1) event_show_map_part(2);
    else event_show_map_part(1);
}
