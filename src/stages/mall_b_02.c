/* Stage file mall_b_02. */

#include "ps2-helpers/ee-store-v1.h"
#include "stages/mall_b_02.h"
#include "game/cutscene/cutscene_play.h"
#include "game/effect/screen_fade.h"
#include "game/effect/screen_filter.h"
#include "game/event/event_common.h"
#include "game/event/event_main.h"
#include "game/input/pad_manager.h"
#include "game/input/player_input.h"
#include "game/inventory/inventory.h"
#include "game/item/item_popup.h"
#include "game/main/frame_time.h"
#include "game/player/player_access.h"
#include "game/save/save_data.h"

typedef struct { float time; void *data; } Cue;
typedef struct {
    int work[2], step, afterimage_alpha;
    float afterimage_ramp, elapsed_seconds, duration_seconds;
} Event;
typedef union { float v[4]; __int128 packed; } Vector;
typedef struct { Vector row[4]; } Matrix;

extern void *character_find(int, int);
extern int sound_se_play(int, float, float);
extern int sound_se_play_at(int, float *, int, int, float, float);
extern void sound_stream_play(int, int, int, float);
extern void sound_stream_fade_out(int, int);
extern int event_play_cutscene(void *, void *);
extern void event_get_locator_matrices(Matrix **, int *, int);
extern int map_get_room(void);
extern void player_get_position(float *);
extern void memory_clear(void *, int);
extern void background_part_set_matrix(int, const Matrix *);
extern void character_set_visible(void *, int);
extern void battle_set_character_active(int, int, int);
extern void screen_filter_set_afterimage_alpha(int);
extern unsigned event_flags_864;
extern unsigned int event_flags_1600;
extern unsigned event_flags_2720;
extern Cue mall_b_02_boss_intro_vibration_cues[];
extern char mall_b_02_boss_intro_cutscene_record[];
extern char mall_b_02_boss_intro_cutscene_fades[];
extern int mall_b_02_cooked_key_step;
extern int mall_b_02_two_messages_step;
extern unsigned int mall_b_02_boss_state;
extern int mall_b_02_moonstone_step;
extern Cue *mall_b_02_boss_intro_vibration_cue;
extern int mall_b_02_boss_intro_step;
extern unsigned event_flags_0;
extern unsigned event_flags_192;

int mall_b_02_play_boss_intro(void)
{
    int result;
    void *actor;
    float now;
    switch (mall_b_02_boss_intro_step) {
    case 0:
        screen_fade_start(2, 0.0f);
        actor = character_find(0x210, 0x5b);
        battle_set_character_active(0x210, 0x5b, 0);
        character_set_visible(actor, 0);
        mall_b_02_boss_intro_vibration_cue = mall_b_02_boss_intro_vibration_cues;
        player_request_event_action(2);
        ++mall_b_02_boss_intro_step;
        break;
    }
    result = event_play_cutscene(mall_b_02_boss_intro_cutscene_record, mall_b_02_boss_intro_cutscene_fades);
    now = cutscene_get_frame();
    if (mall_b_02_boss_intro_vibration_cue->time > 0.0f && mall_b_02_boss_intro_vibration_cue->time <= now) {
        pad_vibration_play(0, 1.0f, mall_b_02_boss_intro_vibration_cue->data);
        ++mall_b_02_boss_intro_vibration_cue;
    }
    if (result) {
        actor = character_find(0x210, 0x5b);
        battle_set_character_active(0x210, 0x5b, 1);
        character_set_visible(actor, 1);
        player_request_event_action(0);
        screen_fade_start(5, 0.5f);
        pad_vibration_stop(0);
        if (cutscene_was_skipped())
            sound_stream_play(0x2738, 3, 1, 1.0f);
    }
    return result;
}

int mall_b_02_take_cooked_key(void)
{
    if (!(event_flags_192 & 1)) {
        item_popup_load(0x2f);
        mall_b_02_cooked_key_step = 0;
        event_flags_192 |= 0x1;
        player_request_event_action(2);
    }
    switch (mall_b_02_cooked_key_step) {
    case 0:
        if (!event_show_message(0x1a))
            return 0;
        if (event_is_cancel_requested())
            goto finish;
        ++mall_b_02_cooked_key_step;
        item_popup_show(0x2f, 0.2f);
        event_flags_192 |= 2;
        event_reset_message();
        sound_se_play(0x2b21, 1.0f, 0.0f);
        break;
    }
    if (!event_show_message(0x21))
        return 0;
    item_popup_hide(0.2f);
    inventory_add_item(0x2f);
finish:
    player_request_event_action(0);
    event_flags_192 &= ~0x1u;
    return 1;
}

int mall_b_02_show_two_messages(void)
{
    if (!((event_flags_192 >> 2) & 1)) {
        event_flags_192 |= 4;
        mall_b_02_two_messages_step = 0;
        player_request_event_action(2);
    }
    switch (mall_b_02_two_messages_step) {
    case 0:
        if (!event_show_message(0))
            return 0;
        if (event_is_cancel_requested())
            goto finish;
        ++mall_b_02_two_messages_step;
        event_reset_message();
        break;
    }
    if (!event_show_message(0x19))
        return 0;
finish:
    player_request_event_action(0);
    if (!((event_flags_2720 >> 8) & 1))
        event_flags_2720 |= 0x100;
    event_flags_192 &= ~4u;
    return 1;
}

static inline void sendSound(int id, float *point, float gain, float range, int flags, int pitch)
{
    sound_se_play_at(id, point, flags, pitch, gain, range);
}
static inline void playAt(int id, float *point, float gain)
{
    sendSound(id, point, gain, 10000.0f, 0, 0);
}
int mall_b_02_use_moonstone(void)
{
    float pos[4];
    switch (mall_b_02_moonstone_step) {
    case 0:
        player_get_position(pos);
        sound_se_play(0x3070, 1.0f, 0.0f);
        screen_fade_start(3, 0.5f);
        event_start_screen_mode();
        event_flags_192 |= 8;
        player_request_event_action(2);
        ++mall_b_02_moonstone_step;
        /* fall through */
    case 1:
        if (!screen_fade_get_state(2)) return 0;
        screen_fade_start(5, 0.5f);
        event_end_screen_mode();
        ++mall_b_02_moonstone_step;
        break;
    }
    if (!event_show_message(0x22)) return 0;
    player_get_position(pos);
    playAt(0x4a51, pos, 1.0f);
    player_request_event_action(0);
    return 1;
}

int mall_b_02_run_boss_end_effect(void)
{
    extern Event mall_b_02_boss_event;
    Event *e = &mall_b_02_boss_event;
    switch (mall_b_02_boss_event.step) {
    case 0:
        sound_stream_fade_out(2, 1);
        screen_filter_set_mode(1);
        screen_filter_set_alpha_test(0);
        screen_filter_set_dest_alpha_test(0);
        player_input_clear();
        e->elapsed_seconds = 0.0f;
        e->duration_seconds = 9.0f;
        ++e->step;
    case 1:
        e->elapsed_seconds += frame_get_seconds();
        e->afterimage_ramp = 30.0f * e->elapsed_seconds / 2.0f;
        if (e->afterimage_ramp > 30.0f)
            e->afterimage_alpha = 30;
        else
            e->afterimage_alpha = (int)e->afterimage_ramp;
        screen_filter_set_afterimage_alpha(e->afterimage_alpha);
        if (player_is_dead()) {
            screen_filter_set_mode(0);
            event_flags_864 &= ~(1u << 29);
            return 1;
        }
        if (e->elapsed_seconds < e->duration_seconds)
            return 0;
        screen_fade_start(8, 3.0f);
        event_flags_864 |= 1u << 29;
        ++e->step;
        break;
    }
    screen_filter_set_afterimage_alpha(e->afterimage_alpha);
    if (!screen_fade_get_state(2))
        return 0;
    event_flags_192 |= 0x20;
    screen_filter_set_mode(0);
    event_flags_864 &= ~(1u << 29);
    pad_vibration_stop(0);
    return 1;
}

unsigned int mall_b_02_get_boss_state(void) { return mall_b_02_boss_state; }

void mall_b_02_set_boss_state(unsigned int x) { mall_b_02_boss_state=x; }

void mall_b_02_reset_boss_event(void)
{
    extern unsigned char mall_b_02_boss_event[];
    memory_clear(mall_b_02_boss_event, 28);
    mall_b_02_set_boss_state(1);
}

void mall_b_02_update_boss_event(void)
{
    if(mall_b_02_get_boss_state()==2 && !((event_flags_192>>14)&1)) event_flags_192|=0x4000;
}

void mall_b_02_enter_room(void)
{
    switch(map_get_room()){
    case 0x2a: mall_b_02_moonstone_step=0; break;
    case 0x2d:
        mall_b_02_reset_boss_event();
        if(!((event_flags_0>>10)&1)){
            save_data_store_game(0);
            if((event_flags_192>>4)&1){
                screen_fade_start(2,0.0f);
                mall_b_02_boss_intro_step=0;
            }
        }
        break;
    }
}

void mall_b_02_update_room(void)
{
    Matrix *models[4];
    int counts[4];
    Matrix pose;

    switch (map_get_room()) {
    case 42:
        if ((event_flags_192 >> 3) & 1u)
            event_set_map_part_flag(1);
        break;
    case 45: {
        Matrix **modelsOut = models;
        if ((event_flags_0 >> 10) & 1u) {
            event_get_locator_matrices(modelsOut, counts, 4);
            sh3_store_matrix4(models[0], &pose);
            background_part_set_matrix(1, &pose);
            event_get_locator_matrices(models, counts, 5);
            sh3_store_matrix4(models[0], &pose);
            background_part_set_matrix(2, &pose);
            event_set_map_part_flag(1);
        }
        mall_b_02_update_boss_event();
        break;
    }
    case 43:
        if (((event_flags_192 >> 1) & 1u) == 0) {
            event_set_map_part_flag(1);
            event_flags_1600 |= 2u;
        } else {
            event_flags_1600 &= ~2u;
        }
        break;
    }
}
