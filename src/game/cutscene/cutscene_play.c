/* cutscene/cutscene_play: 0x00163a20 to 0x00164860. The grouping is likely. */

#include "game/cutscene/cutscene_play.h"
#include "game/camera/camera_modes.h"
#include "game/character/character_core.h"
#include "game/character/character_objects.h"
#include "game/character/character_packet_buffers.h"
#include "game/cutscene/cutscene_scene_apply.h"
#include "game/cutscene/cutscene_stream.h"
#include "game/cutscene/demo_character.h"
#include "game/cutscene/demo_control.h"
#include "game/effect/screen_filter.h"
#include "game/input/pad_manager.h"
#include "game/inventory/inventory.h"
#include "game/main/frame_time.h"
#include "game/main/global_flags.h"
#include "game/map/map_file_loader.h"
#include "game/map/map_screen.h"
#include "game/memory/elmalloc.h"
#include "game/menu/message_file.h"
#include "game/menu/message_text.h"
#include "game/player/player_access.h"
#include "game/sound/sd_sound_control.h"

/* The structure offsets and initialization order are verified. Names are provisional. */
typedef struct { char pad[0xc]; int subtitle_start, subtitle_ranges; signed char id; } Settings;
/* Inferred scene playback, resource IDs and input flags.
 * The active actor must be present in the 32-entry lookup when enabled. */
typedef struct { short kind,id; } Key;
typedef struct { int data_index,sound_stream,skipped_stream,other[2]; short count,flags; Key key[32]; } Scene;
typedef struct { void *actor; unsigned short id; char data[58]; } Slot;
typedef struct { int type; Key key; int extra[2]; float transform[8]; int a,b,rest[2]; } Spawn;
typedef struct S164210 {
    char pad00[0x16];
    short flags;
    short f18;
    unsigned short f1a;
    char pad1c[0x24];
    char player_end_position[0x10];
    float player_end_yaw;
} S164210;
typedef struct Buf164210 {
    int f00;
    unsigned short f04;
    char pad06[0x3a];
} Buf164210;
typedef struct {
    float begin, end;
} Range;

extern void character_list_all(void *);
extern void *character_find(int,int);
extern void *character_spawn(Spawn *);
extern void player_get_position(void *);
extern void player_get_rotation(void *);
extern void player_set_position_and_yaw(char *, float);
extern int option_get_subtitles(void);
extern void character_set_cutscene_track(unsigned short,unsigned short,int);
extern int map_resource_get_state(int, void **, void *);
extern int cutscene_skip_was_pressed;
extern int D_01d30f58;
extern int cutscene_subtitle_state;
extern int cutscene_voice_has_subtitles;
extern int D_01d30f88;
extern int cutscene_flashlight_is_on;
extern int cutscene_manual_playback_is_enabled;
extern unsigned char cutscene_saved_player_rotation[];
extern float cutscene_saved_player_yaw;
extern unsigned char cutscene_saved_player_position[];
extern char cutscene_saved_player_position_alt[];
extern signed char cutscene_stream_frame_is_ready;
extern signed char cutscene_character_total_count;
extern signed char cutscene_character_total_count;
extern signed char cutscene_play_step;
extern signed char cutscene_play_step;
extern signed char cutscene_playing_number;
extern signed char cutscene_playing_number;
extern int cutscene_play_state;
extern int cutscene_play_state;
extern float cutscene_last_frame;
extern S164210 *cutscene_current_record_alt;
extern int cutscene_subtitle_first_message;
extern const Range *cutscene_subtitle_timing_table;
extern Settings *cutscene_current_record;

/* Signature and global addresses provisional. */ void cutscene_set_flashlight(int x) { *(int *)0x1d30f90 = x; }

void cutscene_init(void)
{
    extern int cutscene_current_frame;
    extern int cutscene_subtitle_delay_seconds;
    cutscene_current_record = (Settings *)(0);
    cutscene_play_step = 0;
    cutscene_playing_number = 0;
    cutscene_current_frame = 0;
    cutscene_play_state = 0;
    cutscene_flashlight_is_on = 0;
    cutscene_subtitle_start(-1,0);
    cutscene_subtitle_delay_seconds = 0;
}

void cutscene_start(Settings *settings)
{
    extern int cutscene_current_frame;
    cutscene_current_record = settings;
    cutscene_playing_number = settings->id;
    cutscene_play_step = 0;
    player_get_position(cutscene_saved_player_position);
    player_get_rotation(cutscene_saved_player_rotation);
    player_begin_cutscene();
    cutscene_subtitle_start(cutscene_current_record->subtitle_start, cutscene_current_record->subtitle_ranges);
    global_flag_set(7);
    cutscene_current_frame = 0;
    cutscene_play_state = 0;
    map_screen_forget_pictures();
    sound_se_stop(0x2b3b, 0);
    sound_se_stop(0x2b47, 0);
}

/* SH3_RODATA 0x003be4c0 */
int cutscene_update(void)
{
    extern float cutscene_current_frame;
    int update,done=0;
    void *first,*second;
    if(!(((Scene *)cutscene_current_record)->flags&8))sound_noise_fade_out(3);
    cutscene_draw_letterbox(0);
    switch(cutscene_play_step){
    case 0:
        cutscene_manual_playback_is_enabled=0;
        cutscene_play_step=1;
        cutscene_play_state=1;
        if(((Scene *)cutscene_current_record)->sound_stream==0x7fffffff){
            cutscene_play_step=3;
            goto prepare;
        }
    case 1:
        if(cutscene_skip_was_pressed && ((Scene *)cutscene_current_record)->skipped_stream!=0x7fffffff)sound_queued_stream_prepare(((Scene *)cutscene_current_record)->skipped_stream, 3);
        else sound_queued_stream_prepare(((Scene *)cutscene_current_record)->sound_stream, 3);
        cutscene_skip_was_pressed=0;
        cutscene_play_step=2;
    case 2:
        if(!sound_queued_stream_is_ready())break;
        cutscene_play_step=3;
    case 3:
    prepare:
        map_resource_get_state(1, &first, 0);
        elmalloc_init(first,map_resource_get_size(1),32);
        map_resource_get_state(1, &second, 0);
        cutscene_data_start(second, map_resource_get_size(1), ((Scene *)cutscene_current_record)->data_index, 0);
        cutscene_play_step=4;
    case 4:
        if(!cutscene_data_is_ready())break;
        cutscene_play_step=5;
    case 5:{
        Spawn spawn;
        int i;
        if(!cutscene_stream_update(0))break;
        character_packet_request_mode(2);
        cutscene_apply_init();
        if(inventory_get_weapon()){
            Slot slots[32];
            int i;
            for(character_list_all(slots),i=0;i<32;i++)
                if(slots[i].id==inventory_get_weapon_kind())break;
            character_set_visible(slots[i].actor,0);
        }
        cutscene_character_total_count=cutscene_character_get_count();
        for(i=0;i<cutscene_character_total_count;i++){
            void *p=character_find(((Scene *)cutscene_current_record)->key[i].kind,((Scene *)cutscene_current_record)->key[i].id);
            if(!p){
                spawn.key.kind=((Scene *)cutscene_current_record)->key[i].kind;
                spawn.key.id=((Scene *)cutscene_current_record)->key[i].id;
                spawn.a=0;
                spawn.b=0;
                player_get_position(spawn.transform);
                p=character_spawn(&spawn);
            }
            {
                int kind=((volatile Scene *)((Scene *)cutscene_current_record))->key[i].kind;
                character_set_cutscene_track(((Scene *)cutscene_current_record)->key[i].kind,((Scene *)cutscene_current_record)->key[i].id,
                    cutscene_character_find_track(kind,((volatile Scene *)((Scene *)cutscene_current_record))->key[i].id));
            }
            character_set_visible(p,1);
        }
        cutscene_last_frame=cutscene_stream_get_frame_count()-1.0f;
        camera_set_mode(1, 0);
        cutscene_current_frame=-30;
        cutscene_stream_frame_is_ready=1;
        if(cutscene_flashlight_is_on)inventory_set_item_in_use(34, 1);
        else inventory_set_item_in_use(34, 0);
        cutscene_play_step=6;
    }
    case 6:
        cutscene_play_state=2;
        global_flag_set(5);
        if(pad_is_action_on_in_mode(0,0,1,4)){
            cutscene_skip_was_pressed=1;
            sound_queued_stream_fade_out(5);
            done=1;
        }
        update=1;
        if(cutscene_stream_frame_is_ready){
            sound_queued_stream_start();
            if(!cutscene_manual_playback_is_enabled)cutscene_current_frame+=30.0f*frame_get_seconds();
            else if(pad_is_action_on_in_mode(1,8,1,0x1000000))cutscene_current_frame+=30.0f*frame_get_seconds();
            else if(pad_is_action_on_in_mode(1,8,1,0x20000))cutscene_current_frame+=1.5f*(30.0f*frame_get_seconds());
            else if(pad_is_action_on_in_mode(1,8,1,0x2000000)){
                cutscene_current_frame-=30;
                cutscene_stream_stop_reading();
                cutscene_stream_seek(cutscene_current_frame);
            }else if(pad_is_action_on_in_mode(1,8,0,0x4000000))cutscene_current_frame+=30.0f*frame_get_seconds();
            else if(pad_is_action_on_in_mode(1,8,1,0x8000000)){
                cutscene_current_frame+=150;
                cutscene_stream_stop_reading();
                cutscene_stream_seek(cutscene_current_frame);
            }else update=0;
            if(cutscene_current_frame>=cutscene_last_frame){
                if(((Scene *)cutscene_current_record)->flags&4){
                    cutscene_current_frame=1;
                    cutscene_stream_stop_reading();
                    cutscene_stream_seek(cutscene_current_frame);
                }else cutscene_current_frame=cutscene_last_frame;
            }
            if(cutscene_current_frame<0)cutscene_current_frame=0;
            cutscene_subtitle_update();
        }else if(!cutscene_skip_was_pressed)sound_queued_stream_pause();
        if(update)cutscene_stream_frame_is_ready=cutscene_stream_update(cutscene_current_frame);
        cutscene_apply_frame();
        if(cutscene_skip_was_pressed && cutscene_subtitle_get_state()==2)cutscene_subtitle_stop_delayed();
        if(cutscene_current_frame>=cutscene_last_frame)done=1;
        break;
    }
    return done;
}

void cutscene_end(void) {
    Buf164210 buf[32];
    int i;
    int offset;
    S164210 *stage;

    character_packet_request_mode(0);
    cutscene_stream_stop_reading();
    cutscene_data_release();
    i = 0;
    offset = 0;
    while (i < cutscene_character_total_count) {
        S164210 *entry = (S164210 *)((unsigned char *)cutscene_current_record_alt + offset);
        int id = entry->f18;
        if (id == 0x100) {
            character_clear_cutscene_track(0x100, 0);
        } else {
            character_delete((unsigned short)id, entry->f1a);
        }
        offset += 4;
        ++i;
    }
    player_end_cutscene();
    stage = cutscene_current_record_alt;
    if (stage->flags & 2) {
        player_set_position_and_yaw(cutscene_saved_player_position_alt, cutscene_saved_player_yaw);
    } else {
        player_set_position_and_yaw(stage->player_end_position, stage->player_end_yaw);
    }
    camera_set_mode(0, 0);
    if ((cutscene_current_record_alt->flags & 2) == 0) {
        camera_reset(0);
    }
    cutscene_subtitle_stop();
    sound_queued_stream_clear();
    global_flag_clear(5);
    global_flag_clear(7);
    if (inventory_get_weapon() != 0) {
        character_list_all(buf);
        i = 0;
        offset = 0;
        do {
            unsigned short id = ((Buf164210 *)((unsigned char *)buf + offset))->f04;
            if (id == inventory_get_weapon_kind()) {
                break;
            }
            ++i;
            offset += sizeof(Buf164210);
        } while (i < 32);
        character_set_visible((void *)buf[i].f00, 1);
    }
    cutscene_play_state = 0;
    cutscene_playing_number = 0;
}

 void cutscene_draw_letterbox(int x) { screen_filter_request_letterbox(x); }

/* Signature and global addresses provisional. */ float cutscene_get_frame(void) { return *(float *)0x1d30ff0; }

 int cutscene_get_id(void) { if (cutscene_play_state==2) return cutscene_playing_number; return 0; }

void cutscene_subtitle_start(int arg0,int arg1)
{
    extern int cutscene_subtitle_clock_frames;
    unsigned uVar1;

    uVar1 = option_get_subtitles();
    if (((uVar1 & 0xff) == 0) || (arg0 == -1)) {
        cutscene_subtitle_stop();
    }
    else {
        message_reset_style();
        D_01d30f88 = 0;
        D_01d30f58 = 0;
        cutscene_subtitle_clock_frames = 0;
        cutscene_subtitle_first_message = arg0;
        cutscene_subtitle_timing_table = (Range *)(arg1);
        cutscene_subtitle_state = 1;
    }
}

void cutscene_subtitle_update(void)
{
    extern float cutscene_subtitle_delay_seconds;
    extern float cutscene_subtitle_clock_frames;
    int i;

    if (!(unsigned char)option_get_subtitles() || cutscene_subtitle_first_message == -1) {
        return;
    }
    {
        cutscene_subtitle_state = 3;
        cutscene_subtitle_advance_clock();
        for (i = 0; cutscene_subtitle_timing_table[i].end > 0.0f; i++) {
            if (30.0f * (cutscene_subtitle_delay_seconds + cutscene_subtitle_timing_table[i].begin) <= cutscene_subtitle_clock_frames &&
                cutscene_subtitle_clock_frames < 30.0f * (cutscene_subtitle_delay_seconds + cutscene_subtitle_timing_table[i].end)) {
                if (cutscene_subtitle_state != 2)
                    message_show((void *)((int)message_get_common_file()), cutscene_subtitle_first_message + i);
                cutscene_subtitle_state = 2;
                break;
            }
        }
        if (cutscene_subtitle_state == 2)
            return;
        message_reset_style();
    }
}

void cutscene_subtitle_advance_clock(void) {
    extern float cutscene_subtitle_clock_frames; cutscene_subtitle_clock_frames+=30.0f*frame_get_seconds(); }

void cutscene_subtitle_stop(void)
{
    extern int cutscene_subtitle_delay_seconds;
    message_reset_style();
    D_01d30f58 = 0;
    cutscene_subtitle_first_message = 0xffffffff;
    cutscene_subtitle_timing_table = (Range *)(0);
    cutscene_subtitle_delay_seconds = 0;
    cutscene_subtitle_state = 0;
}

void cutscene_subtitle_stop_delayed(void)
{
    extern int cutscene_subtitle_delay_seconds;
    D_01d30f58 = 0;
    cutscene_subtitle_timing_table = (Range *)(0);
    cutscene_subtitle_first_message = -1;
    cutscene_subtitle_delay_seconds = 0;
    cutscene_subtitle_state = 0;
    message_request_style_reset();
}

/* Signature and global addresses provisional. */ int cutscene_subtitle_get_state(void) { return *(int *)0x1d30f78; }

 void cutscene_subtitle_set_delay(float x) {
    extern float cutscene_subtitle_delay_seconds; cutscene_subtitle_delay_seconds=x; }

/* Signature and global addresses provisional. */ int cutscene_was_skipped(void) { return *(int *)0x1d30f50; }

int cutscene_is_loaded(void)
{
    signed char value0;

    value0 = cutscene_play_step;
    return ((value0 < 5) ^ 1);
}

/* Signature and global addresses provisional. */ int cutscene_get_state(void) { return *(int *)0x1d30fe0; }

void cutscene_voice_start(int arg0, int arg1)
{
    cutscene_play_step = 0;
    cutscene_voice_has_subtitles = 0;
    if (arg0 != -1) {
        cutscene_subtitle_start(arg0, arg1);
        cutscene_voice_has_subtitles = 1;
    }
    cutscene_play_state = 0;
}

int cutscene_voice_update(int a0) {
    int ret;

    ret = 0;
    switch (cutscene_play_step) {
        case 0:
            cutscene_play_state = 1;
            sound_queued_stream_prepare(a0, 3);
            cutscene_play_step = 2;
        case 2:
            if (sound_queued_stream_is_ready() == 0) {
                break;
            }
            cutscene_play_step = 6;
        case 6:
            cutscene_play_state = 2;
            sound_queued_stream_start();
            cutscene_subtitle_update();
            if (sound_queued_stream_is_active() == 0) {
                ret = 1;
            }
            break;
    }
    return ret;
}

void cutscene_voice_stop(void)
{
    int value2;

    sound_queued_stream_clear();
    value2 = cutscene_voice_has_subtitles;
    if (value2 != 0) {
        cutscene_subtitle_stop();
        cutscene_voice_has_subtitles = 0;
    }
    cutscene_play_state = 0;
}

int cutscene_is_loading(void) { return cutscene_play_state == 1; }
