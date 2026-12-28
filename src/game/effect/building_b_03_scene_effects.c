/* effect/building_b_03_scene_effects: 0x00327c40 to 0x00328470. The grouping is likely. */

#include "effect_request.h"
#include "game/effect/building_b_03_scene_effects.h"
#include "game/character/actor_joint_points.h"
#include "game/cutscene/cutscene_play.h"
#include "game/cutscene/cutscene_stream.h"
#include "game/effect/effect_system.h"
#include "game/effect/screen_filter_track.h"
#include "game/main/frame_time.h"

typedef struct Source Source;

/* --O0 from call slots and float spills. Field roles and callback signatures provisional. */
struct Source {
    int id;
    float time;
    float amount;
    float pos[3];
};
/* --O0 inferred from stack spills and unscheduled calls. Frame ranges and effect fields provisional. */
typedef struct { int data[4]; float match_flame_position[4]; float match_flame_length, match_flame_width, match_flame_alpha; } Effect;
/* Effect command payload and header names are provisional. */
typedef struct { float pos[4], spare[4], a, b; int id; } Payload;

extern void sceVu0CopyVector(__int128 *, const __int128 *);
extern float math_sin(float);
extern float math_cos(float);
extern int effect_create(EffectRequest *);
extern void screen_filter_track_apply(float, void *);
extern int effect_building_b_03_update_match_glow(Effect *e, float frame);
extern void effect_building_b_03_add_burst_cue(const Source *source);
extern void falling_trail_start(void *, void *, float, float, unsigned int);
extern void keyframed_sprites_request(void *, void *, void *, void *);
extern char building_b_03_burn_picture_screen_filter_keys[];
extern Source building_b_03_burn_picture_burst_cues[];
extern float building_b_03_burn_picture_first_burst_cue_frame;
extern char building_b_03_burn_picture_scorch_keys[];
extern char building_b_03_burn_picture_mask_corner_0[];
extern char building_b_03_burn_picture_mask_corner_1[];
extern char building_b_03_burn_picture_mask_corner_2[];
extern int building_b_03_burn_picture_effect_work;
extern float building_b_03_burn_picture_match_flame_y;
extern float building_b_03_burn_picture_match_flame_z;
extern float building_b_03_burn_picture_match_flame_w;
extern float building_b_03_burn_picture_match_flame_length;
extern float building_b_03_burn_picture_match_flame_width;
extern float building_b_03_burn_picture_match_flame_alpha;
extern int building_b_03_burn_picture_scorch_is_pending;

#pragma optimization_level 0
void effect_building_b_03_reset_cues(void)
{
    extern int building_b_03_burn_picture_match_flame_handle;
    extern float building_b_03_burn_picture_match_flame_position;
    building_b_03_burn_picture_effect_work = 0;
    building_b_03_burn_picture_match_flame_handle = 0;
    building_b_03_burn_picture_match_flame_position = building_b_03_burn_picture_match_flame_y = building_b_03_burn_picture_match_flame_z = 0.0f;
    building_b_03_burn_picture_match_flame_w = 1.0f;
    building_b_03_burn_picture_scorch_is_pending = 1;
}
#pragma optimization_level reset

#pragma optimization_level 0
void effect_building_b_03_end_cutscene(void)
{
    screen_filter_track_end();
    effect_class_delete_all(0xe);
}
#pragma optimization_level reset

#pragma optimization_level 0
void effect_building_b_03_run_cutscene(void)
{
    extern char building_b_03_burn_picture_match_flame_handle[];
    extern char building_b_03_burn_picture_match_flame_position[];
    int active, state;
    float frame, time, current;
    state = cutscene_get_id();
    active = state;
    if (active) {
        current = cutscene_get_frame();
        if (0.0f == current) current = cutscene_stream_get_frame();
        time = current;
        frame = time;
        if (effect_building_b_03_update_match_glow((Effect *)&building_b_03_burn_picture_effect_work, frame))
            falling_trail_start(building_b_03_burn_picture_match_flame_handle, building_b_03_burn_picture_match_flame_position, building_b_03_burn_picture_match_flame_length, building_b_03_burn_picture_match_flame_width, (unsigned int)building_b_03_burn_picture_match_flame_alpha);
        if ((int)(0.999f + frame) >= building_b_03_burn_picture_first_burst_cue_frame && building_b_03_burn_picture_scorch_is_pending) {
            building_b_03_burn_picture_scorch_is_pending = 0;
            keyframed_sprites_request(building_b_03_burn_picture_mask_corner_0, building_b_03_burn_picture_mask_corner_1, building_b_03_burn_picture_mask_corner_2, building_b_03_burn_picture_scorch_keys);
        }
        while ((int)(0.999f + frame) > building_b_03_burn_picture_burst_cues[building_b_03_burn_picture_effect_work].time) {
            effect_building_b_03_add_burst_cue((&building_b_03_burn_picture_burst_cues[building_b_03_burn_picture_effect_work]));
            ++building_b_03_burn_picture_effect_work;
        }
        screen_filter_track_apply(frame, building_b_03_burn_picture_screen_filter_keys);
    }
}
#pragma optimization_level reset

#pragma optimization_level 0
int effect_building_b_03_update_match_glow(Effect *e, float frame)
{
    float widthScale, alphaScale;
    if ((int)(0.999f + frame) < 304) {
        e->match_flame_length = 0.0f;
        e->match_flame_width = 0.0f;
        e->match_flame_alpha = 0.0f;
        return 0;
    }
    if ((int)(0.999f + frame) < 320) {
        e->match_flame_length += 200.0f * frame_get_seconds();
        if (e->match_flame_length > 25.0f) e->match_flame_length = 25.0f;
        e->match_flame_width += 150.0f * frame_get_seconds();
        if (e->match_flame_width > 12.5f) e->match_flame_width = 12.5f;
        e->match_flame_alpha = 100.0f;
    } else if ((int)(0.999f + frame) < 392) {
        e->match_flame_length = 25.0f;
        e->match_flame_width = 12.5f;
        e->match_flame_alpha = 90.0f;
    } else if ((int)(0.999f + frame) < 406) {
        e->match_flame_length += 150.0f * frame_get_seconds();
        if (e->match_flame_length > 75.0f) e->match_flame_length = 75.0f;
        e->match_flame_width += 200.0f * frame_get_seconds();
        if (e->match_flame_width > 25.0f) e->match_flame_width = 25.0f;
        e->match_flame_alpha += 300.0f * frame_get_seconds();
        if (e->match_flame_alpha > 127.0f) e->match_flame_alpha = 127.0f;
    } else if ((int)(0.999f + frame) < 417) {
        e->match_flame_length += 50.0f * frame_get_seconds();
        if (e->match_flame_length > 85.0f) e->match_flame_length = 85.0f;
    } else {
        e->match_flame_length = 0.0f;
        e->match_flame_width = 0.0f;
        e->match_flame_alpha = 0.0f;
        effect_class_delete_all(49);
        return 0;
    }
    widthScale = 1.0f + 0.1f * math_sin(0.6283185482025146f * frame)
                      + 0.1f * math_sin(2.094395160675049f * frame);
    alphaScale = 1.0f + 0.15f * math_cos(0.6283185482025146f * frame)
                      + 0.1f * math_cos(2.094395160675049f * frame);
    e->match_flame_length *= widthScale;
    e->match_flame_alpha *= alphaScale;
    if (e->match_flame_alpha > 127.0f) e->match_flame_alpha = 127.0f;
    event_match_get_tip_position(e->match_flame_position);
    return 1;
}
#pragma optimization_level reset

#pragma optimization_level 0
void effect_building_b_03_add_burst_cue(const Source *source)
{
    EffectRequest request;
    float v[4];
    request.effect_class = 14;
    (*(void **)&request.object_id) = 0;
    (*(void **)&request.id_output) = 0;
    v[0] = source->pos[0];
    v[1] = source->pos[1];
    v[2] = source->pos[2];
    v[3] = 1.0f;
    sceVu0CopyVector((__int128 *)(*(Payload *)&request.position).pos, (const __int128 *)v);
    (*(Payload *)&request.position).a = 0.0f;
    (*(Payload *)&request.position).b = source->amount;
    (*(Payload *)&request.position).id = source->id;
    effect_create(&request);
}
#pragma optimization_level reset
