/* event/event_common: 0x0016bab0 to 0x0016d5b0. The grouping is likely. */

#include "sprite.h"
#include "vector.h"
#include "ps2-helpers/ee-pair-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "game/event/event_common.h"
#include "game/character/character_data_load.h"
#include "game/character/character_spawn.h"
#include "game/cutscene/cutscene_play.h"
#include "game/cutscene/cutscene_stream.h"
#include "game/effect/screen_fade.h"
#include "game/file/file_server_requests.h"
#include "game/graphics/picture_2d.h"
#include "game/input/pad_manager.h"
#include "game/main/frame_time.h"
#include "game/main/global_flags.h"
#include "game/main/mode_stack.h"
#include "game/map/map_part_flags.h"
#include "game/menu/message_file.h"
#include "game/menu/message_text.h"
#include "game/movie/movie_player.h"
#include "game/sound/sd_sound_control.h"

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    short unkC;
} S2;
typedef struct {
    int unk0;
    int unk4;
    int unk8;
    unsigned char padC[0x23];
    signed char unk2F;
    signed char unk30;
    signed char unk31;
    signed char unk32;
    signed char unk33;
    signed char unk34;
    unsigned char pad35[0xB];
    short unk40;
    short unk42;
} S0;
typedef struct {
    int f0;
    int f4;
    int f8;
    float fC;
    int f10;
    float f14;
    unsigned char f18 : 1;
} State;
/* Inferred sequence states and transition timing in seconds. */
typedef struct {
    int intro,outro;
    float start,inDuration,end,outDuration;
    unsigned char flags;
} Params;

typedef struct {
    Quad lane[2];
} Pair;
typedef struct {
    Pair pair[2];
} MatrixView;
typedef struct {
    int frame;
    int id;
} Cue;
/* Remove the matching entry from the eight-slot table. Keys are provisional. */
typedef struct {
    unsigned char position[0x10];
    int sound_id;
    unsigned char reserved1[0x10];
    int handle;
    unsigned char reserved2[8];
} Entry;
typedef unsigned int Quad_16d170 __attribute__((mode(TI)));
typedef struct {
    Quad_16d170 lane;
} Payload;
/* Names describe the observed storage and comparisons. */
typedef struct {
    Payload position;
    int sound_id;
    float volume;
    float range;
    int position_mode;
    int pitch;
    int handle;
    unsigned int unknown[2];
} Entry_16d170;
typedef struct {
    Quad position;
    int sound_id;
    float volume, range;
    int position_mode, pitch, handle;
    unsigned int reserved[2];
} Entry_16d240;
typedef struct {
    int value;
    int reserved[11];
} WordColumn;
typedef struct {
    float value;
    int reserved[11];
} FloatColumn;
typedef struct {
    char position[0x10];
    int sound_id;
    int pad14;
    float range;
    int position_mode;
    int pitch;
    int handle;
    char pad28[8];
} Entry_16d390;
typedef struct { char position[0x10]; int sound_id; float volume; float range; int position_mode; char pitch[4]; int handle; char pad3[8]; } E16d;

extern int sound_se_play_at(int, const Quad *, float, int, float, int);
extern int sound_se_update_at(int, float, const Payload *, int, int, int, float);
extern void cutscene_start(void *);
extern int event_is_cancel_requested(void);
extern int event_play_cutscene(void *seq,Params *p);
extern S2 *picture_get_upload(int);
extern S0 *picture_get_sprite(int);
extern int memory_clear(void *, int);
extern void math_matrix_multiply(MatrixView *, const MatrixView *, const MatrixView *);
extern int background_get_locator_matrices(void *, void *);
extern int math_matrix_to_angles_negated(const MatrixView *, float *);
extern void movie_player_select(int, void *, int);
extern State *event_faded_cutscene_fades;
extern const MatrixView event_facing_half_turn_matrix;
extern int event_page_sounds_picture_step;
extern int event_page_sounds_picture_step;
extern int event_current_movie_number;
extern int event_wait_is_running;
extern int event_message_mode_stack_depth;
extern int event_message_mode_stack_depth;
extern int event_cutscene_mode_stack_depth;
extern float event_cutscene_previous_frame;
extern int event_page_sounds_are_active;
extern int event_page_sounds_are_active;
extern int event_voiced_scene_step;
extern Entry_16d390 event_sound_loops_alt[8];
extern WordColumn event_sound_loop_ids[];
extern FloatColumn event_sound_loop_volumes[];
extern FloatColumn event_sound_loop_ranges[];
extern WordColumn event_sound_loop_modes[];
extern WordColumn event_sound_loop_pitches[];
extern WordColumn event_sound_loop_handles[];
extern int event_page_sounds_press_count;
extern int event_page_sounds_press_count;
extern int event_page_sounds_cue_index;
extern int event_page_sounds_cue_index;
extern int event_page_sounds_cue_list_alt;
extern Cue *event_page_sounds_cue_list;
extern float event_cutscene_hold_elapsed_seconds;
extern float event_cutscene_hold_seconds;
extern int event_cutscene_fade_out_base_frame;
extern Sprite event_background_dim_sprite;
extern float event_wait_elapsed_seconds;
extern float event_background_dim_amount;
extern unsigned event_flags_0_alt[];
extern unsigned int event_flags_96;
extern unsigned int event_screen_mode_is_on;

void event_reset_common(void)
{
    event_reset_background_dim();
    event_screen_mode_is_on = (unsigned int)(0);
    event_reset_movie();
    event_page_sounds_picture_step = 0;
    event_reset_voiced_scene();
}

int event_wait_seconds(int arg0, float arg1) {
    extern int event_flags_0[];
    int ret = 0;
    if (event_wait_is_running == 0) {
        event_wait_elapsed_seconds = 0.0f;
        event_wait_is_running++;
        if (arg0 != 0) {
            event_flags_0[arg0 >> 5] &= ~(1 << (arg0 & 0x1F));
        }
    } else {
        event_wait_elapsed_seconds += frame_get_seconds();
        if (event_wait_elapsed_seconds > arg1) {
            ret = 1;
            event_wait_is_running = 0;
            if (arg0 != 0) {
                event_flags_0[arg0 >> 5] |= (1 << (arg0 & 0x1F));
            }
        }
    }
    return ret;
}

/* Signature and global addresses provisional. */ void event_reset_background_dim(void) { *(int *)0x1d31638 = 0; }

void event_dim_background(int on) {
    if (on) {
        event_background_dim_amount += 4.0f * frame_get_seconds();
        if (event_background_dim_amount > 1.0f) {
            event_background_dim_amount = 1.0f;
        }
    } else {
        event_background_dim_amount -= 4.0f * frame_get_seconds();
        if (event_background_dim_amount < 0.0f) {
            event_background_dim_amount = 0.0f;
        }
    }
    if (event_background_dim_amount > 0.0f) {
        memory_clear(&event_background_dim_sprite, 0x44);
        event_background_dim_sprite.color[0] = 0;
        event_background_dim_sprite.color[3] = 0x80;
        event_background_dim_sprite.color[1] = 0;
        event_background_dim_sprite.color[2] = 0;
        (*(unsigned char *)&event_background_dim_sprite.blend) = 2;
        (*(unsigned char *)&event_background_dim_sprite.blend[2]) = 2;
        (*(unsigned char *)&event_background_dim_sprite.blend[1]) = 1;
        (*(unsigned char *)&event_background_dim_sprite.blend[3]) = 1;
        event_background_dim_sprite.flags |= 0x10;
        event_background_dim_sprite.flags |= 0x20;
        event_background_dim_sprite.blend_fix = (int)(64.0f * event_background_dim_amount);
        event_background_dim_sprite.order = 8;
        picture_queue_draw(&event_background_dim_sprite);
    }
}

void event_draw_picture(int arg0, int arg1, float arg2) {
    S2 *s2 = picture_get_upload(arg0);
    S0 *s0 = picture_get_sprite(arg0);
    s2->unk0 = (int)picture_get_buffer(arg0);
    s2->unk4 = -1;
    s2->unk8 = -1;
    s2->unkC = (short)arg1;
    picture_queue_upload(s2);
    memory_clear(s0, 0x44);
    s0->unk0 = (int)picture_get_buffer(arg0);
    s0->unk4 = -1;
    s0->unk8 = -1;
    s0->unk42 |= 1;
    if (arg2 < 1.0f) {
        s0->unk2F = (signed char)(128.0f * arg2);
        s0->unk30 = 0;
        s0->unk31 = 1;
        s0->unk32 = 0;
        s0->unk33 = 1;
        s0->unk34 = 0;
        s0->unk42 |= 0x20;
    }
    s0->unk40 = (short)(arg1 + 1);
    picture_queue_draw((Sprite *)s0);
}

void event_draw_main_picture(void)
{
    event_draw_picture(0, 0, 1.0f);
}

int event_show_picture_with_message(int data, int message)
{
    int done;
    mode_stack_push();
    done = 0;
    switch (mode_stack_get()) {
    case 0:
        picture_load(data);
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        event_reset_background_dim();
        event_reset_page_sounds();
        mode_stack_set(2);
    case 2:
        if (file_server_is_request_done(0, 1) && screen_fade_get_state(2)) mode_stack_set(3);
        break;
    case 3:
        if (screen_fade_get_state(4)) mode_stack_set(4);
        else if (!screen_fade_get_state(3)) {
            screen_fade_start(5, 0.8f);
            event_start_screen_mode();
            event_update_page_sounds();
            break;
        }
        event_draw_main_picture();
        break;
    case 4:
        event_draw_main_picture();
        if (pad_is_action_on_in_mode(0, 0, 1, 0x80000)) {
            event_update_page_sounds();
            if (message == -1) mode_stack_set(7);
            else mode_stack_set(6);
        }
        break;
    case 6:
        event_draw_main_picture();
        event_dim_background(1);
        event_update_page_sounds();
        if (event_show_message(message)) mode_stack_set(7);
        break;
    case 7:
        event_draw_main_picture();
        event_dim_background(1);
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        if (screen_fade_get_state(2)) mode_stack_set(11);
        break;
    case 11:
        event_end_screen_mode();
        screen_fade_start(5, 0.8f);
        event_clear_page_sounds();
        done = 1;
        break;
    }
    mode_stack_pop();
    return done;
}

int event_is_screen_mode_on(void) {
     return event_screen_mode_is_on != 0; }

void event_start_screen_mode(void) {
     event_screen_mode_is_on = 1; }

/* Signature and global addresses provisional. */ void event_end_screen_mode(void) { *(int *)0x1d313c0 = 0; }

int event_show_message(int a0) {
    extern unsigned int event_flags_0[];
    int s0;
    mode_stack_push();
    event_message_mode_stack_depth = mode_stack_get_depth();
    s0 = 0;
    switch (mode_stack_get()) {
    case 0:
        message_show((void *)((int)message_get_common_file()), a0);
        event_flags_96 &= ~0x2000u;
        event_flags_96 &= ~0x4000u;
        event_flags_96 &= ~0x8000u;
        event_flags_96 &= ~0x10000u;
        mode_stack_set(8);
        break;
    case 8: {
        int s1 = message_get_choice();
        if (s1 == -1 && event_is_cancel_requested() == 0) {
            break;
        }
        if (s1 >= 0 && event_is_cancel_requested() == 0) {
            int bit = s1 + 0x6d;
            event_flags_96 &= ~0x2000u;
            event_flags_96 &= ~0x4000u;
            event_flags_96 &= ~0x8000u;
            event_flags_96 &= ~0x10000u;
            event_flags_0[bit >> 5] |= 1u << (bit & 0x1f);
        }
        mode_stack_set(0xb);
        break;
    }
    case 0xb:
        message_reset_style();
        s0 = 1;
        break;
    }
    mode_stack_pop();
    return s0;
}

void event_reset_message(void)
{
    int now = mode_stack_get_depth();
    int deadline = event_message_mode_stack_depth;

    if (deadline == 0 || !(now < deadline))
        return;

    mode_stack_set_depth(deadline);
    event_message_mode_stack_depth = 0;
    mode_stack_set(0);
    mode_stack_set_depth(now);
}

int event_play_faded_cutscene(void *a0, int a1, int a2, int a3) {
    if (a1 != 0) {
        event_faded_cutscene_fades->f0 = 5;
    } else {
        event_faded_cutscene_fades->f0 = 0;
    }
    if (a2 != 0) {
        event_faded_cutscene_fades->f4 = 3;
    } else {
        event_faded_cutscene_fades->f4 = 0;
    }
    event_faded_cutscene_fades->f8 = 0;
    event_faded_cutscene_fades->fC = 0.8f;
    event_faded_cutscene_fades->f10 = 0;
    event_faded_cutscene_fades->f14 = file_server_is_request_done(0, 1) ? 0.8f : 1.2f;
    event_faded_cutscene_fades->f18 = a3;
    return event_play_cutscene(a0, (Params *)event_faded_cutscene_fades);
}

int event_play_cutscene(void *seq,Params *p)
{
    int done;
    mode_stack_push();
    event_cutscene_mode_stack_depth=mode_stack_get_depth();
    done=0;
    switch(mode_stack_get()){
    case 0:
        cutscene_set_flashlight(p->flags&1);
        cutscene_start(seq);
        event_cutscene_hold_seconds=0;
        event_cutscene_hold_elapsed_seconds=0;
        if(p->end<0) event_cutscene_hold_seconds=-(p->outDuration+p->end);
        event_cutscene_fade_out_base_frame=10000;
        if(p->intro) mode_stack_set(2);
        else mode_stack_set(9);
        event_cutscene_previous_frame=cutscene_get_frame();
        break;
    case 2:
        if(cutscene_update()){
            if(p->outro) mode_stack_set(10);
            else mode_stack_set(12);
            break;
        }
        if(event_cutscene_previous_frame!=cutscene_get_frame() && cutscene_get_frame()>=30.0f*p->start){
            screen_fade_start(p->intro,p->inDuration);
            mode_stack_set(9);
        }
        break;
    case 9:
        if(cutscene_update()){
            if(p->outro) mode_stack_set(10);
            else mode_stack_set(12);
        }
        if(cutscene_get_frame()>event_cutscene_previous_frame) event_cutscene_fade_out_base_frame=cutscene_stream_get_frame_count();
        if(p->outro && cutscene_get_frame()>event_cutscene_fade_out_base_frame+30.0f*p->end) mode_stack_set(10);
        event_cutscene_previous_frame=cutscene_get_frame();
        break;
    case 10:
        if(cutscene_was_skipped()){
            if(p->outro==12 || p->outro==11) screen_fade_start(11,0.8f);
            else if(p->outro==8 || p->outro==7) screen_fade_start(7,0.8f);
            else screen_fade_start(3,file_server_is_request_done(0,1)?0.8f:1.2f);
        }else screen_fade_start(p->outro,p->outDuration);
        cutscene_update();
        mode_stack_set(12);
        break;
    case 12:
        if(p->outro && !screen_fade_get_state(0)){
            cutscene_update();
            break;
        }
        if(cutscene_was_skipped() && sound_queued_stream_is_active()){
            cutscene_update();
            break;
        }
        if(!cutscene_was_skipped() && event_cutscene_hold_seconds!=0){
            event_cutscene_hold_elapsed_seconds+=frame_get_seconds();
            if(event_cutscene_hold_seconds>event_cutscene_hold_elapsed_seconds){
                global_flag_set(5);
                break;
            }
        }
        mode_stack_set(11);
        cutscene_end();
        break;
    case 11:
        done=1;
        break;
    }
    mode_stack_pop();
    return done;
}

int event_play_faded_cutscene_lit(void *arg0, int arg1, int arg2)
{
    return event_play_faded_cutscene(arg0, arg1, arg2, 1);
}

void event_reset_cutscene(void)
{
    int current = mode_stack_get_depth();
    int active = event_cutscene_mode_stack_depth;
    if (active == 0 || !(current < active))
        return;

    mode_stack_set_depth(active);
    event_cutscene_mode_stack_depth = 0;
    mode_stack_set(0);
    mode_stack_set_depth(current);
}

void event_clear_map_part_flags(void)
{
    extern int event_map_part_flags;
    event_map_part_flags = 0;
    background_set_part_flags(0);
}

 void event_set_map_part_flag(int n) {
    extern unsigned int event_map_part_flags[]; n--; event_map_part_flags[n>>5] |= 1u << (n&31); }

void event_clear_map_part_flag(int i) {
    extern unsigned event_map_part_flags[]; int n=i-1; event_map_part_flags[n>>5] &= ~(1u << (n&31)); }

void event_apply_map_part_flags(void)
{
    extern int event_map_part_flags;
    int result0;
    int value2;

    result0 = background_get_part_flags();
    value2 = event_map_part_flags;
    background_set_part_flags((value2 | result0));
}

void event_show_map_part(unsigned short i) {
     unsigned flags=background_get_part_flags(); background_set_part_flags((1u << (i-1)) | flags); }

/* The game supplies a one-based flag number from 1 through 32. */
void event_hide_map_part(unsigned int index)
{
    index = ~(1u << ((unsigned short)index - 1));
    background_set_part_flags(index & background_get_part_flags());
}

int event_get_message_choice(void)
{
    int bit;

    for (bit = 0x6d; bit <= 0x70; ++bit) {
        if ((event_flags_0_alt[bit >> 5] >> (bit & 31)) & 1)
            return bit - 0x6d;
    }
    return -1;
}

void event_get_locator_matrices(void *arg0, char *arg1, int arg2)
{
    int iVar1;
    int iVar2;
    int iVar3;
    int *piVar4;

    background_get_locator_matrices(arg0, (void *)arg1);
    iVar2 = 0;
    iVar3 = 0;
    do {
        piVar4 = (int *)((unsigned char *)arg0 + iVar3);
        iVar1 = *piVar4;
        if ((iVar1 != 0) && (arg2 > 0)) {
            *piVar4 = iVar1 + ((int)arg2 + -1) * 0x40;
        }
        iVar2 = iVar2 + 1;
        iVar3 = iVar3 + 4;
    } while (iVar2 < 4);
}

/* Both matrix input and local matrices are quadword aligned. */
int event_get_character_facing(int kind, int skip, const MatrixView *input, float *out)
{
    MatrixView base = event_facing_half_turn_matrix;
    MatrixView working;

    if (character_data_get_animation_file(kind, skip)) {
        math_matrix_multiply(&working, &base, input);
    } else {
        MatrixView *target;
        sh3_copy_pair(target = &working, input);
        sh3_copy_pair(&target->pair[1], &input->pair[1]);
    }
    return math_matrix_to_angles_negated(&working, out);
}

void event_start_page_sounds(char *arg0)
{
    event_page_sounds_cue_list_alt = (int)arg0;
    event_page_sounds_cue_index = 0;
    event_page_sounds_are_active = 1;
    event_page_sounds_press_count = 0;
}

void event_reset_page_sounds(void)
{
    int value0;

    value0 = event_page_sounds_are_active;
    if (value0 == 0) {
        event_page_sounds_cue_list_alt = 0;
        event_page_sounds_cue_index = 0;
    }
}

void event_clear_page_sounds(void) { event_page_sounds_cue_list_alt=0; event_page_sounds_cue_index=0; event_page_sounds_are_active=0; }

static inline void playCue(float pan, float volume, int id)
{
    sound_se_play(id, volume, pan);
}
void event_update_page_sounds(void) {
    float pan;
    if (event_page_sounds_are_active == 0) {
        return;
    }
    if (event_page_sounds_press_count == 0) {
        if (event_page_sounds_cue_list[event_page_sounds_cue_index].frame == 0 && event_page_sounds_cue_list[event_page_sounds_cue_index].id != 0) {
            playCue(pan = 0.0f, 1.0f, event_page_sounds_cue_list[event_page_sounds_cue_index].id);
            event_page_sounds_cue_index++;
            goto end_check;
        }
    }
    if (pad_is_action_on_in_mode(0, 0, 1, 1) || pad_is_action_on_in_mode(0, 0, 1, 2)) {
        event_page_sounds_press_count++;
        if (event_page_sounds_press_count == event_page_sounds_cue_list[event_page_sounds_cue_index].frame) {
            playCue(pan = 0.0f, 1.0f, event_page_sounds_cue_list[event_page_sounds_cue_index].id);
            event_page_sounds_cue_index++;
        }
    }
end_check:
    if (event_page_sounds_cue_list[event_page_sounds_cue_index].id == 0) {
        event_page_sounds_are_active = 0;
    }
}

int event_show_picture_with_sounds(int a0, int a1, void *a2) {
    int *st = &event_page_sounds_picture_step;
    switch (*st) {
    case 0:
        event_start_page_sounds(a2);
        (*st)++;
    case 1:
        if (event_show_picture_with_message(a0, a1) != 0) {
            *st = 0;
            return 1;
        }
        break;
    default:
        *st = 0;
        break;
    }
    return 0;
}

/* Signature and global addresses provisional. */ void event_reset_voiced_scene(void) { *(int *)0x1d31400 = 0; }

int event_play_voiced_scene(int a0, int a1, char *a2) {
    int ret;

    ret = 0;
    switch (event_voiced_scene_step) {
        case 0:
            event_voiced_scene_step = 1;
        case 1:
            cutscene_voice_start(a1, (int)a2);
            event_voiced_scene_step = 9;
        case 9:
            if (cutscene_voice_update(a0) == 0) {
                break;
            }
            event_voiced_scene_step = 0xC;
        case 0xC:
            cutscene_voice_stop();
            event_voiced_scene_step = 0xB;
        case 0xB:
            ret = 1;
            break;
    }
    return ret;
}

/* SH3_RODATA 0x003be620 */
int event_item_get_message(int code)
{
    switch (code) {
    case 15: return 12;
    case 16: return 13;
    case 17: return 14;
    case 14: return 11;
    case 18: return 15;
    case 19: return 16;
    case 20: return 17;
    case 21: return 18;
    default: return 24;
    }
}

 int event_sound_reset_loops(void) {
    extern char event_sound_loops;
     return memory_clear(&event_sound_loops, 0x180); }

void event_sound_stop_loop(int first, int second)
{
    extern Entry event_sound_loops[8];
    int i = 0;
    do {
        if (first == event_sound_loops[i].sound_id && second == event_sound_loops[i].handle)
            break;
        ++i;
    } while (i < 8);
    if (i < 8) {
        sound_se_stop(first, second);
        memory_clear((unsigned char *)&event_sound_loops[i], sizeof(Entry));
    }
}

void event_sound_update_loop(int key, const Payload *data, int value, int flags, int group,
                 float first, float second)
{
    extern Entry_16d170 event_sound_loops[8];
    int i;
    if (key == 0)
        return;

    for (i = 0; i < 8; ++i) {
        if (event_sound_loops[i].sound_id == key && event_sound_loops[i].handle == group)
            break;
    }
    if (i < 8) {
        event_sound_loops[i].volume = first;
        event_sound_loops[i].range = second;
        event_sound_loops[i].position_mode = value;
        event_sound_loops[i].pitch = flags;
        sh3_copy_quad(&event_sound_loops[i].position, data);
        sound_se_update_at(key, first, data, value, flags, group, second);
    }
}

/* The payload argument and table entries are quadword aligned. */
int event_sound_start_loop(int key, const Quad *data, int value, int flags, float first, float second)
{
    extern Entry_16d240 event_sound_loops[8];
    int i;
    for (i = 0; i < 8; ++i) {
        if (event_sound_loops[i].sound_id == 0)
            break;
    }
    if (i >= 8)
        return -1;

    event_sound_loop_handles[i].value = sound_se_play_at(key, data, first, value, second, flags);
    event_sound_loop_ids[i].value = key;
    event_sound_loop_volumes[i].value = first;
    event_sound_loop_ranges[i].value = second;
    event_sound_loop_modes[i].value = value;
    event_sound_loop_pitches[i].value = flags;
    sh3_copy_quad(&event_sound_loops[i].position, data);
    return event_sound_loop_handles[i].value;
}

void event_sound_mute_loops(void)
{
    int i = 0;
    int offset = 0;
    do {
        Entry_16d390 *entry;
        int *count;
        int *identifier;
        int id;
        entry = (Entry_16d390 *)((unsigned char *)event_sound_loops_alt + offset);
        id = entry->sound_id;
        identifier = &entry->sound_id;
        if (id == 0)
            goto next;
        count = &entry->handle;
        if (entry->handle <= 0)
            goto next;
        if (id != 0x300f || event_get_movie() != 2)
            sound_se_update_at(*identifier, 0.0f, (const Payload *)entry, entry->position_mode, 0, *count, entry->range);
next:
        ++i;
        offset += sizeof(Entry_16d390);
    } while (i < 8);
}

void event_sound_restore_loops(void){
    extern E16d event_sound_loops[8];
    extern void sound_se_update_at(int, float, E16d*, int, int, int, float);int i;for(i=0;i<8;i++){E16d*p=&event_sound_loops[i];if(p->sound_id!=0&&p->handle>0)sound_se_update_at(p->sound_id, p->volume, p, p->position_mode, 0, p->handle, p->range);}}

void event_reset_movie(void)
{
    global_flag_clear(15);
    character_clear_suspended_enemies();
    event_current_movie_number = 0;
}

void event_start_movie(int arg0, int arg1, char *arg2)
{
    global_flag_set(0xf);
    character_suspend_active_enemies();
    movie_player_set_from_title(0);
    movie_player_select((signed char)arg0, (void *)arg2, arg1);
    event_current_movie_number = arg0;
}

void event_end_movie(void)
{
    character_resume_suspended_enemies();
    global_flag_clear(15);
    event_sound_restore_loops();
    event_current_movie_number = 0;
}

/* Signature and global addresses provisional. */ int event_get_movie(void) { return *(int *)0x1d313d0; }
