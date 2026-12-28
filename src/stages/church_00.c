/* Stage file church_00. */

#include "vector.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "stages/church_00.h"
#include "game/camera/camera_modes.h"
#include "game/cutscene/cutscene_play.h"
#include "game/effect/light_sprite_trails.h"
#include "game/effect/screen_fade.h"
#include "game/event/event_common.h"
#include "game/inventory/inventory.h"
#include "game/main/frame_time.h"
#include "game/main/game_timer.h"
#include "game/player/player_access.h"
#include "game/sound/sd_sound_control.h"

/* Provisional event, character, and cue types. */
typedef struct { float time; void *data; } Cue;

extern int pad_is_action_on_in_mode(int,int,int,int);
extern void pad_vibration_play(int, float, void *);
extern void pad_vibration_stop(int);
extern int event_play_cutscene(void *, void *);
extern void camera_set_callback(void *, int, int);
extern void save_data_store_game(int);
extern unsigned event_flags_32;
extern unsigned event_flags_800;
extern unsigned char church_00_glass_camera_alt[];
extern Cue church_00_intro_vibration_cues[];
extern Cue church_00_intro_loop_vibration_cues[];
extern char church_00_intro_cutscene_record[];
extern char church_00_intro_cutscene_fades[];
extern short church_00_stained_glass_pictures[];
extern short church_00_stained_glass_messages[];
extern int church_00_event_step;
extern int church_00_intro_cutscene_frame;
extern float church_00_intro_loop_vibration_frames;
extern Cue *church_00_intro_loop_vibration_cue;
extern Cue *church_00_intro_vibration_cue;

static inline void sendSound(int id, float volume, float pan)
{
    sound_se_play(id, volume, pan);
}

static inline void playSound(int id)
{
    sendSound(id, 1.0f, 0.0f);
}

int church_00_play_intro_scene(void)
{
    int done = 0;
    switch (church_00_event_step) {
    case 0:
        player_request_event_action(2);
        save_data_store_game(0);
        inventory_flag_supply_levels(6);
        church_00_intro_cutscene_frame = 0;
        church_00_intro_vibration_cue = church_00_intro_vibration_cues;
        church_00_intro_loop_vibration_cue = church_00_intro_loop_vibration_cues;
        church_00_intro_loop_vibration_frames = 0.0f;
        screen_fade_start(2, 0.0f);
        church_00_event_step++;
    case 1:
        if (!event_play_cutscene(church_00_intro_cutscene_record, church_00_intro_cutscene_fades)) {
            church_00_intro_cutscene_frame = cutscene_get_frame();
            if (church_00_intro_cutscene_frame < 2193 && church_00_intro_cutscene_frame > 1162) light_sprite_trails_skip_frame();
            if (church_00_intro_vibration_cue->time > 0.0f && church_00_intro_vibration_cue->time <= church_00_intro_cutscene_frame) {
                pad_vibration_play(0, 1.0f, church_00_intro_vibration_cue->data);
                church_00_intro_vibration_cue++;
            }
            if (church_00_intro_cutscene_frame >= 4780.0f) {
                if (0.0f == church_00_intro_loop_vibration_cue->time) {
                    church_00_intro_loop_vibration_frames = 0.0f;
                    church_00_intro_loop_vibration_cue = church_00_intro_loop_vibration_cues;
                }
                church_00_intro_loop_vibration_frames += 30.0f * frame_get_seconds();
                if (church_00_intro_loop_vibration_cue->time <= church_00_intro_loop_vibration_frames) {
                    pad_vibration_play(0, 1.0f, church_00_intro_loop_vibration_cue->data);
                    church_00_intro_loop_vibration_cue++;
                }
            }
        } else {
            if (cutscene_was_skipped()) done = 1;
            else playSound(0x4a38);
            church_00_event_step++;
            game_timer_start();
        }
        break;
    case 2:
        if (!game_timer_has_passed(1.2f)) break;
        church_00_event_step++;
        game_timer_start();
        sound_se_play(0x4a39, 1.0f, 0.0f);
    case 3:
        if (game_timer_has_passed(3.0f)) done = 1;
        break;
    }
    if (done) {
        player_request_event_action(0);
        pad_vibration_stop(0);
        church_00_event_step = 0;
        screen_fade_start(5, 0.8f);
    }
    return done;
}

int church_00_view_stained_glass(int index)
{
    switch(church_00_event_step) {
    case 0:
        player_request_event_action(2);
        screen_fade_start(3,0.8f);
        church_00_event_step=1;
    case 1:
        if(!screen_fade_get_state(2)) return 0;
        church_00_event_step=2;
        screen_fade_start(5,0.8f);
    case 2:
        if(!event_show_picture_with_message(church_00_stained_glass_pictures[index],church_00_stained_glass_messages[index])) return 0;
        church_00_event_step=3;
        screen_fade_start(5,0.8f);
    case 3:
        if(!screen_fade_get_state(4)) return 0;
        player_request_event_action(0);
        break;
    }
    church_00_event_step=0;
    return 1;
}

 void church_00_view_scripture_origin(void) {
     church_00_view_stained_glass(0); }

 void church_00_view_scripture_birth(void) {
     church_00_view_stained_glass(0x1); }

 void church_00_view_scripture_salvation(void) {
     church_00_view_stained_glass(0x2); }

 void church_00_view_scripture_creation(void) {
     church_00_view_stained_glass(0x3); }

 void church_00_view_scripture_promise(void) {
     church_00_view_stained_glass(0x4); }

 void church_00_view_scripture_faith(void) {
     church_00_view_stained_glass(0x5); }

int church_00_examine_stained_glass(void)
{
    int result=0;
    switch(church_00_event_step){
    case 0:
        player_request_event_action(2);
        game_timer_start();
        church_00_set_glass_camera();
        church_00_event_step=1;
        break;
    case 1:
        if(game_timer_has_passed(0.5f)) {
            if((event_flags_800>>14)&1) church_00_event_step=3;
            else church_00_event_step=2;
        }
        break;
    case 2:
        if(event_show_message(0x43)) church_00_event_step=4;
        break;
    case 3:
        if(pad_is_action_on_in_mode(0,0,1,1) || pad_is_action_on_in_mode(0,0,1,2)) church_00_event_step=4;
        break;
    case 4:
        event_flags_800|=0x4000;
        camera_end_callback(0);
        player_request_event_action(0);
        result=1;
        church_00_event_step=0;
        break;
    }
    return result;
}

void church_00_set_glass_camera(void)
{
    camera_set_callback(church_00_glass_camera_alt, 0xf423f, 0);
}

/* SH3_RODATA 0x01f6e570 */
/* SH3_RODATA 0x01f6e580 */
static const Vector eyePosition = {{20000.0f, -700.0f, 23100.0f, 1.0f}};
static const Vector targetPosition = {{20000.0f, -1820.0f, 24700.0f, 1.0f}};
void church_00_glass_camera(Vector *eye, int *eyeSet, Vector *target, int *targetSet, int *mode)
{
    Vector localEye = eyePosition;
    Vector localTarget = targetPosition;
    sh3_copy_quad(eye, &localEye);
    *eyeSet = 0;
    sh3_copy_quad(target, &localTarget);
    *targetSet = 0;
    *mode = 0;
}

void church_00_enter_room(void)
{
    church_00_event_step=0;
    if(!((event_flags_32>>24)&1)){
        inventory_equip_weapon(10);
        inventory_set_item_in_use(24, 0);
    }
}

void church_00_update_room(void)
{
    if((event_flags_32>>24)&1){
        event_set_map_part_flag(1);
        event_set_map_part_flag(12);
        event_set_map_part_flag(2);
    }
    if(!((event_flags_800>>13)&1)) event_set_map_part_flag(13);
}
