/* event/event_main: 0x00164880 to 0x00168df0. The grouping is well supported. */

#include "vector.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "game/event/event_main.h"
#include "game/camera/camera_control.h"
#include "game/cutscene/cutscene_play.h"
#include "game/effect/screen_fade.h"
#include "game/effect/screen_filter.h"
#include "game/event/event_common.h"
#include "game/file/file_server_requests.h"
#include "game/input/pad_manager.h"
#include "game/input/player_input.h"
#include "game/item/item_popup.h"
#include "game/main/frame_time.h"
#include "game/main/game_init.h"
#include "game/main/game_main.h"
#include "game/main/global_flags.h"
#include "game/main/mode_stack.h"
#include "game/main/result_statistics.h"
#include "game/map/map_screen.h"
#include "game/map/room_lookup.h"
#include "game/menu/result_screen.h"
#include "game/player/player_access.h"
#include "game/save/game_data.h"
#include "game/save/save_data.h"
#include "game/save/save_menu.h"
#include "game/save/save_point_text.h"
#include "game/sound/sd_sound_control.h"
#include "game/texture/noise_texture_layers.h"

typedef struct Record Record;
typedef struct Entry Entry;
typedef struct Stage2 Stage2;
typedef struct Actor Actor;
typedef struct Obj Obj;

/* State names and callback prototypes inferred from argument use. */
typedef struct { int fields[8]; void (*update)(void); } Stage;
struct Actor {
    float pos[4];
    float rot[4];
    float position[4];
    float far[4];
};
/* Inferred packed event record. Assumes the record list ends with an all-zero entry. */
struct Record {
    unsigned int words[5];
};
typedef struct { Record *records; } Stage_165220;
typedef struct { unsigned data[128]; unsigned flags[32]; } Progress;
#define FIELD(n) event_record_get_field(event_current_stage_table->records[i].words,n)
#define CHECK(n) ((event_flags_0[(n)>>5] >> ((n)&31))&1)
#define FLAG(n) ((inventory_state.flags[(n)>>5] >> ((n)&31))&1)
typedef float VectorView[4] __attribute__((aligned(16)));
typedef struct { VectorView row[4]; } MatrixView;
struct Entry {
    unsigned short item;
    unsigned short attributes[2];
    unsigned short alternate;
    unsigned short primary;
    char reserved0a[0x6];
    short taken_flag;
};
struct Stage2 {
    char reserved[12];
    Entry *entries;
};
typedef struct { Record *records; void *position_bytes; int (**handlers)(void); } Stage_165970;
typedef struct { short first,second; } Pair;
#define FIELD_165970(n) event_record_get_field(event_current_stage_table->records[index].words,n)
typedef struct {
    unsigned int unknown;
    unsigned char *records;
} RecordTable;
typedef struct {
    float unknown;
    float lower;
} Position;
/* Inferred list of enabled entries. The condition IDs are table indices. */
struct Obj {
    char reserved00[0x2];
    short f2;
    char pad4[8];
    unsigned short fC;
    unsigned short condition;
    short type;
};
typedef struct { int data[3]; Obj *entries; } List;
#define FLAG_1663e0(n) ((event_flags_3232>>(n))&1)
#define ACTIVE ((event_flags_736>>8)&1)
typedef float Position_167af0[4] __attribute__((aligned(16)));
typedef struct {
    const Record *records;
    const unsigned char *position_bytes;
} Stage_167af0;
typedef struct {
    Entry data;
    VectorView position;
    int initialized, mappedCode, elevated;
} Result;
/* Prompt state machine and persistent flag index inferred from accesses. */
typedef struct {
    unsigned short item;
    short data[7];
    short taken_flag;
    short reserved[15];
    int step;
    unsigned short message, extra;
    int is_low;
} Prompt;
typedef struct {
    __int128 basis[3];
    __int128 translation;
} Transform;
typedef struct {
    signed char type, start, end, filter;
    short area;
    unsigned short condition;
} Entry_168450;
typedef struct {
    char reserved[8];
    unsigned short start, end;
    unsigned short reserved2[2];
    short flag;
} Link;
typedef struct {
    char reserved[12];
    const Link *items;
    int placements;
    const Entry_168450 *look_points;
    int (*exclude_look_point)(int);
} Table;
typedef struct {
    signed char type;
    __int128 start, end;
} Result_168450;
typedef struct Info {
    int f00;
    int f04;
    int f08;
    char pad[0x8];
    short f14;
} Info;
typedef struct Vec {
    volatile float x;
    float y;
    volatile float z;
    float w;
} Vec;

struct Sub16 {
    char pad0[0x24];
    Vec4 *death_scene_places;
};
typedef struct {
    char reserved[0x24];
    const VectorView *death_scene_places;
} Stage_168b20;

extern void strcat(int *, const char *);
extern void strcpy(int *, const char *);
extern void message_reset_style(void);
extern void message_show(void *, unsigned short);
extern int message_get_choice(void);
extern int sound_se_play_at(int,float *,int,int,float,float);
extern float event_point_edge_side(float,float,float,float,float,float);
extern int event_find_record(int allow,int mode,int key,int skip,int id,float *point);
extern int event_item_find_near(const Actor *actor);
static int event_record_get_field(const unsigned *p,unsigned mode);
extern int event_ray_crosses_edge(float,float,float,float,float,float,float,float);
extern int event_trigger_is_level_with(const Position *position, float y);
extern int event_item_is_placed_here(Obj *o);
extern void event_record_get_position(Position_167af0 *position, int index, int mode);
extern void event_item_load_pickup(Result *out, int index);
extern void inventory_add_item(int);
extern int inventory_consume_item(int);
extern int inventory_get_weapon(void);
extern void inventory_switch_flashlight(int);
extern int inventory_has_light(void);
extern void inventory_update_flashlight(void);
extern int inventory_set_item_in_use(int, int);
extern void inventory_use_selected_supply(void);
extern void *message_get_common_file(void);
extern int map_room_get_area(int);
extern void player_get_position(void *);
extern void player_get_rotation(void *);
extern void player_set_position_and_yaw(const Position_167af0 *, float);
extern void player_set_position_and_angles(const VectorView *, const VectorView *);
extern void game_data_set_section(int);
extern float math_atan2_xy(float, float);
extern float math_sin(float);
extern float math_cos(float);
extern float math_random_float(void);
extern void memory_clear(void *, unsigned int);
extern int background_get_locator_matrices(const void *, int *);
extern void light_add_point_world(VectorView *, VectorView *, const VectorView *, int);
extern void stage_overlay_load(int *);
extern unsigned char event_record_field_table[];
extern unsigned char event_record_field_shifts[];
extern unsigned short event_record_field_masks[];
extern char *event_stage_program_names[];
extern char event_stage_program_folder_text[];
extern char event_stage_program_suffix_text[];
extern unsigned char event_stage_table_pointers[];
extern Info event_death_scene_placements;
extern VectorView event_death_scene_light_color;
extern VectorView event_death_scene_light_range;
extern Pair event_transition_sound_table[];
extern short event_action_sound_table[];
extern float event_death_scene_seconds;
extern int event_stage_program_path;
extern short event_transition_skips_fade_out;
extern short event_transition_skips_fade_in;
extern short event_transition_fade_kind;
extern short event_action_type;
extern float event_action_sound_position[];
extern short event_transition_sound_kind;
extern short event_start_transition_argument;
extern int event_pending_arrival_record;
extern int event_triggered_id;
extern int event_resume_step;
extern Prompt event_item_pickup_work;
extern float event_trigger_edge_end[];
extern signed char event_loaded_program_section_alt;
extern unsigned char event_loaded_program_section;
extern int event_requested_item_id;
extern struct Sub16 *volatile event_current_stage_table_alt;
extern unsigned int event_flags_160;
extern unsigned event_flags_736;
extern unsigned event_flags_896;
extern Progress inventory_state;
extern unsigned inventory_owned_items_32;
extern unsigned event_flags_864;
extern unsigned event_flags_3232;

int event_find_triggered(int flag, int kind, int mode)
{
    extern int event_current_stage_table;
    extern int event_find_record(int, int, int, int, int, Actor *);
    Actor probe;
    const float *angle;
    int allow, area, result;

    if (!event_current_stage_table)
        return -1;
    player_get_position(probe.pos);
    player_get_rotation(probe.rot);
    angle = &probe.rot[1];
    probe.position[0] = probe.pos[0] + 150.0f * math_sin(*angle);
    probe.position[2] = probe.pos[2] + 150.0f * math_cos(*angle);
    probe.far[0] = 500.0f * math_sin(*angle);
    probe.far[2] = 500.0f * math_cos(*angle);

    allow = 0;
    if (flag && player_accepts_command_button(0))
        allow = 1;

    area = inventory_has_light();
    result = event_find_record(allow, area, kind, mode, 0, &probe);
    if (result != -1)
        return result;
    if (allow && mode == 0) {
        result = event_item_find_near(&probe);
        if (result != -1)
            return result;
    }
    return event_find_record(allow, area, kind, mode, 1, &probe);
}

/* SH3_RODATA 0x003be510 */
int event_find_record(int allow,int mode,int key,int skip,int id,float *point)
{
    extern Stage_165220 *event_current_stage_table;
    extern unsigned event_flags_0[];
    int i;
    unsigned char status;
    if(!event_current_stage_table->records) return -1;
    i=0;
    if(key) i=2;
    for(;;i++){
        if(!event_current_stage_table->records[i].words[0] && !event_current_stage_table->records[i].words[1] &&
           !event_current_stage_table->records[i].words[2] && !event_current_stage_table->records[i].words[3] &&
           !event_current_stage_table->records[i].words[4]) break;
        if(id!=FIELD(0)) continue;
        status=game_data_get_riddle_level();
        switch(FIELD(1)){
        case 1: if(status!=0) continue; break;
        case 2: if(status!=1) continue; break;
        case 3: if(status!=2) continue; break;
        case 4: if(status!=3) continue; break;
        case 5: if(status==2 || status==3) continue; break;
        case 6: if(status==0) continue; break;
        case 7: continue;
        }
        if(!allow && FIELD(7)==1) continue;
        if(FIELD(9)==1 && key!=FIELD(10)) continue;
        if(!mode && FIELD(6)) continue;
        if(FIELD(3) && (CHECK(FIELD(3)) ^ FIELD(2))) continue;
        if(FIELD(5) && (CHECK(FIELD(5)) ^ FIELD(4))) continue;
        if(!event_trigger_test(FIELD(7),FIELD(8),point)) continue;
        if(FIELD(9)==2 && !FLAG(FIELD(10))) continue;
        if(FIELD(9)==3 && FLAG(FIELD(10))) continue;
        if(!skip && FIELD(9) && FIELD(11)) inventory_consume_item(FIELD(10));
        return i;
    }
    return -1;
}

static int event_record_get_field(const unsigned *p,unsigned mode)
{
    unsigned off=4*mode;
    unsigned index=event_record_field_table[off];
    const unsigned char *shift=event_record_field_shifts+off;
    unsigned short mask=event_record_field_masks[2*mode];
    return (p[index]>>*shift)&mask;
}

/* SH3_RODATA 0x003be590 */
static inline void emit(int id,float *position,int mode)
{
    float range=10000.0f;
    sound_se_play_at(id,position,mode,0,1.0f,range);
}
int event_run_action(int index)
{
    extern Stage_165970 *event_current_stage_table;
    extern unsigned char event_transition_is_pending;
    extern unsigned char event_transition_changed_section;
    extern unsigned char event_cancel_was_requested;
    extern unsigned char event_save_was_requested;
    extern float event_arrival_position[];
    extern unsigned event_flags_0[];
    extern unsigned event_flags_3232;
    int run,complete,value;
    mode_stack_push();
    run=1; complete=0;
    event_set_activity_code(1);
    if(event_transition_is_pending){
        mode_stack_set(3);
        event_transition_is_pending=0;
    }
    do {
        switch(mode_stack_get()){
        case 0:
            event_transition_is_pending=0;
            event_transition_changed_section=0;
            event_transition_fade_kind=FIELD_165970(20);
            event_action_type=FIELD_165970(24);
            mode_stack_set(1);
            break;
        case 1:
            if(FIELD_165970(17)){
                mode_stack_set(2);
                if(FIELD_165970(22)==1) break;
                switch(event_transition_fade_kind){
                case 2: screen_fade_start(11,file_server_is_request_done(0,1)?0.8f:1.2f); break;
                case 1: screen_fade_start(7,file_server_is_request_done(0,1)?0.8f:1.2f); break;
                default: screen_fade_start(3,file_server_is_request_done(0,1)?0.8f:1.2f); break;
                }
            } else mode_stack_set(4);
            break;
        case 2:
            if(cutscene_subtitle_get_state()==2) cutscene_subtitle_stop_delayed();
            event_record_get_position((Position_167af0 *)event_action_sound_position,index,0);
            event_transition_sound_kind=FIELD_165970(16);
            event_transition_skips_fade_in=FIELD_165970(21);
            event_transition_skips_fade_out=FIELD_165970(22);
            value=event_transition_sound_table[event_transition_sound_kind].first;
            if(value) sound_se_play_at(value,event_action_sound_position,1,0,1.0f,10000.0f);
            if(FIELD_165970(23)){
                if(FIELD_165970(13)){
                    if(FIELD_165970(12)) event_flags_0[FIELD_165970(13)>>5]|=1u<<(FIELD_165970(13)&31);
                    else event_flags_0[FIELD_165970(13)>>5]&=~(1u<<(FIELD_165970(13)&31));
                }
                if(FIELD_165970(15)){
                    if(FIELD_165970(14)) event_flags_0[FIELD_165970(15)>>5]|=1u<<(FIELD_165970(15)&31);
                    else event_flags_0[FIELD_165970(15)>>5]&=~(1u<<(FIELD_165970(15)&31));
                }
                game_data_set_section((unsigned char)FIELD_165970(23));
                event_transition_changed_section=1;
            }
            event_pending_arrival_record=index;
            camera_request_entry_view((void *)(FIELD_165970(18)));
            if(FIELD_165970(19)==1) game_loading_skip_noise();
            event_transition_is_pending=1;
            run=0;
            break;
        case 3:
            if(event_transition_skips_fade_out!=1 && !screen_fade_get_state(2)){
                run=0;
                break;
            }
            if(event_transition_skips_fade_in!=1){
                switch(event_transition_fade_kind){
                case 2: screen_fade_start(13,file_server_is_request_done(0,1)?0.8f:1.2f); break;
                case 1: screen_fade_start(9,file_server_is_request_done(0,1)?0.8f:1.2f); break;
                default: screen_fade_start(5,file_server_is_request_done(0,1)?0.8f:1.2f); break;
                }
            }
            value=event_transition_sound_table[event_transition_sound_kind].second;
            if(value) sound_se_play_at(value,event_arrival_position,1,0,1.0f,10000.0f);
            if(event_transition_changed_section) mode_stack_set(17);
            else mode_stack_set(5);
            break;
        case 4:
            if(event_is_screen_mode_on()){
                mode_stack_set(5);
                break;
            }
            if(FIELD_165970(16)){
                event_record_get_position((Position_167af0 *)event_action_sound_position,index,1);
                value=event_action_sound_table[FIELD_165970(16)];
                emit(value,event_action_sound_position,0);
            }
            mode_stack_set(5);
            break;
        case 5:
            if(FIELD_165970(28)) item_popup_set_for_item(FIELD_165970(29),0);
            if(FIELD_165970(13) && FIELD_165970(30)){
                if(FIELD_165970(12)) event_flags_0[FIELD_165970(13)>>5]|=1u<<(FIELD_165970(13)&31);
                else event_flags_0[FIELD_165970(13)>>5]&=~(1u<<(FIELD_165970(13)&31));
            }
            if(FIELD_165970(15) && FIELD_165970(31)){
                if(FIELD_165970(14)) event_flags_0[FIELD_165970(15)>>5]|=1u<<(FIELD_165970(15)&31);
                else event_flags_0[FIELD_165970(15)>>5]&=~(1u<<(FIELD_165970(15)&31));
            }
            switch(event_action_type){
            case 0: mode_stack_set(14); break;
            case 1: event_cancel_was_requested=0; mode_stack_set(6); break;
            case 2: mode_stack_set(9); break;
            case 3: event_cancel_was_requested=0; mode_stack_set(12); break;
            case 4: event_cancel_was_requested=0; mode_stack_set(13); break;
            }
            break;
        case 6:
            message_show((void *)(message_get_common_file()), (unsigned short)FIELD_165970(25));
            event_set_activity_code(2);
            player_request_event_action(1);
            mode_stack_set(7);
            run=0;
            break;
        case 7:
            event_set_activity_code(2);
            game_data_add_play_time();
            if(message_get_choice()!=-1 || event_cancel_was_requested){
                event_cancel_was_requested=0;
                player_clear_event_action();
                message_reset_style();
                mode_stack_set(14);
            }
            run=0;
            break;
        case 9:
            player_request_event_action(1);
            value=save_point_get_message(FIELD_165970(26));
            if(value!=-1){
                message_show((void *)(message_get_common_file()), (unsigned short)value);
                run=0;
                mode_stack_set(10);
            } else mode_stack_set(11);
            break;
        case 10:
            game_data_add_play_time();
            if(message_get_choice()!=-1 || event_cancel_was_requested){
                message_reset_style();
                if(event_cancel_was_requested){
                    event_cancel_was_requested=0;
                    player_clear_event_action();
                    mode_stack_set(14);
                } else mode_stack_set(11);
            }
            run=0;
            break;
        case 11:
            save_info_update_location(FIELD_165970(26));
            save_data_set_request_type(1);
            player_clear_event_action();
            mode_stack_set(14);
            event_save_was_requested=1;
            break;
        case 12:
            if(event_current_stage_table->handlers[FIELD_165970(27)]()) mode_stack_set(14);
            else run=0;
            break;
        case 13:
            event_start_movie(5, 0, 0);
            event_flags_3232&=~(1u<<29);
            screen_fade_start(2,0.0f);
            mode_stack_set(14);
            break;
        case 14:
            if(FIELD_165970(13) && !FIELD_165970(30)){
                if(FIELD_165970(12)) event_flags_0[FIELD_165970(13)>>5]|=1u<<(FIELD_165970(13)&31);
                else event_flags_0[FIELD_165970(13)>>5]&=~(1u<<(FIELD_165970(13)&31));
            }
            if(FIELD_165970(15) && !FIELD_165970(31)){
                if(FIELD_165970(14)) event_flags_0[FIELD_165970(15)>>5]|=1u<<(FIELD_165970(15)&31);
                else event_flags_0[FIELD_165970(15)>>5]&=~(1u<<(FIELD_165970(15)&31));
            }
            if(FIELD_165970(28)){
                inventory_add_item((unsigned char)FIELD_165970(29));
                item_popup_set_for_item(FIELD_165970(29),1);
            }
            event_check_wall_after_action();
            mode_stack_set(17);
            break;
        case 17:
            event_transition_is_pending=0;
            complete=1;
            event_transition_changed_section=0;
            run=0;
            event_clear_activity_code();
            break;
        }
    } while(run);
    mode_stack_pop();
    if(global_flag_is_set(6)) event_set_activity_code(4);
    if(global_flag_is_set(2)) event_set_activity_code(6);
    return complete;
}

/* Converts a stored sixteen-bit float (5-bit exponent, 10-bit fraction). */
float event_data_read_half_float(const unsigned char *p)
{
    volatile union {
        int word;
        unsigned char byte[4];
        float value;
    } raw;
    int sign, exponent, fraction, bits;

    raw.word = 0;
    raw.byte[0] = p[0];
    raw.byte[1] = p[1];
    bits = raw.word;
    exponent = (bits >> 10) & 0x1f;
    fraction = bits & 0x3ff;
    sign = (bits >> 15) & 1;
    exponent += 112;
    bits = sign << 31;
    bits |= exponent << 23;

    raw.word = (fraction << 13) | bits;
    return raw.value;
}

float event_data_read_float(unsigned char *p) { union { unsigned char b[4]; float f; } x; x.b[0]=p[0]; x.b[1]=p[1]; x.b[2]=p[2]; x.b[3]=p[3]; return x.f; }

void event_reset(void)
{
    extern int event_current_stage_table;
    extern signed char event_transition_is_pending;
    extern signed char event_transition_changed_section;
    extern signed char event_save_was_requested;
    extern signed char event_cancel_was_requested;
    event_current_stage_table = 0;
    event_requested_item_id = 0;
    event_transition_is_pending = 0;
    event_transition_changed_section = 0;
    event_save_was_requested = 0;
    event_cancel_was_requested = 0;
    event_loaded_program_section_alt = 0;
    event_resume_step = 0;
    event_reset_common();
}

/* SH3_RODATA 0x003be4e0 */
int event_update(void)
{
    extern Stage *event_current_stage_table;
    extern unsigned char event_transition_is_pending;
    extern unsigned char event_save_was_requested;
    extern unsigned event_flags_864;
    extern unsigned event_flags_0;
    int start,run,result;
    mode_stack_push();
    start=event_requested_item_id?0:1;
    run=1;
    result=5;
    event_clear_activity_code();
    map_update_player_lit();
    inventory_update_flashlight();
    event_clear_map_part_flags();
    event_item_show_map_parts();
    if(event_current_stage_table->update) event_current_stage_table->update();
    if(event_transition_is_pending) mode_stack_set(2);
    do {
        switch(mode_stack_get()){
        case 0:
            if(event_resume_step){
                mode_stack_set(event_resume_step);
                event_resume_step=0;
                break;
            }
            if(screen_fade_get_state(1)||screen_fade_get_state(2)){
                if(screen_fade_get_state(5)) screen_fade_start(5,0.8f);
                else if(screen_fade_get_state(6)) screen_fade_start(9,0.8f);
                else screen_fade_start(13,0.8f);
            }
            if((event_flags_736>>12)&1) mode_stack_set(1);
            else if(global_flag_is_set(11)) mode_stack_set(8);
            else if(player_is_dead()) mode_stack_set(6);
            else if(player_accepts_command_button(1)){
                result=6;
                run=0;
            } else if(player_accepts_command_button(3)){
                if(map_screen_has_current_map()){
                    screen_fade_start(3,0.8f);
                    map_screen_set_from_menu(0);
                    result=9;
                    run=0;
                } else {
                    event_triggered_id=0;
                    event_requested_item_id=0;
                    mode_stack_set(2);
                }
            } else if(player_accepts_command_button(4)){
                inventory_use_selected_supply();
                run=0;
            } else mode_stack_set(1);
            break;
        case 1:
            if(event_requested_item_id==21){
                mode_stack_set(4);
                event_requested_item_id=0;
                break;
            }
            player_input_update();
            event_triggered_id=event_find_triggered(start,event_requested_item_id,0);
            event_requested_item_id=0;
            if(event_triggered_id==-1){
                game_data_add_play_time();
                if(player_accepts_command_button(2) && ((inventory_owned_items_32>>2)&1)){
                    inventory_switch_flashlight(1);
                    if(map_room_is_dark(0)) sound_se_play(0x2b24,1.0f,0.0f);
                }
                mode_stack_set(0);
                run=0;
            } else if(event_triggered_id<1024) mode_stack_set(2);
            else mode_stack_set(3);
            break;
        case 2:
            if(event_run_action(event_triggered_id)){
                mode_stack_set(1);
                start=0;
                if(player_is_dead()) mode_stack_set(6);
                if((event_flags_864>>26)&1){
                    result_set_next_mode(19);
                    result=22;
                    run=0;
                    mode_stack_set(0);
                }
                if(event_save_was_requested){
                    event_save_was_requested=0;
                    result=19;
                    mode_stack_set(0);
                    run=0;
                }
            } else {
                run=0;
                if(event_is_screen_mode_on()){
                    event_resume_step=5;
                    result=11;
                    mode_stack_set(5);
                }
                if(event_transition_is_pending){
                    event_set_activity_code(5);
                    result=2;
                }
            }
            break;
        case 4:
            player_request_event_action(12);
            mode_stack_set(0);
            break;
        case 3:
            if(event_item_update_pickup(event_triggered_id-1024)){
                mode_stack_set(1);
                start=0;
            } else run=0;
            break;
        case 5:
            if(event_run_action(event_triggered_id)){
                mode_stack_set(1);
                start=0;
                result=5;
            } else if(!event_is_screen_mode_on()){
                event_resume_step=2;
                result=5;
                mode_stack_set(2);
                run=0;
            } else {
                result=11;
                run=0;
            }
            break;
        case 6:
            if(player_is_death_finished()){
                if(map_room_get_section(map_get_room())==33 && !((event_flags_736>>8)&1)){
                    player_revive();
                    event_flags_0|=2;
                    mode_stack_set(0);
                    screen_fade_start(3,1.0f);
                    sound_stream_fade_out(2,2);
                    break;
                }
                screen_fade_start(3,2.5f);
                area_sound_disable();
                sound_stream_fade_out(2,2);
                sound_stream_fade_out(-1,2);
                if(event_try_death_scene()){
                    global_flag_set(11);
                    event_set_activity_code(5);
                    result=2;
                } else {
                    screen_fade_start(3,file_server_is_request_done(0,1)?0.8f:1.2f);
                    result=16;
                }
            }
            run=0;
            break;
        case 8:
            if(event_update_death_scene()){
                screen_fade_start(3,file_server_is_request_done(0,1)?0.8f:1.2f);
                result=16;
            }
            run=0;
            break;
        }
    } while(run);
    if(global_flag_is_set(15)){
        event_resume_step=mode_stack_get();
        event_sound_mute_loops();
        pad_vibration_stop(0);
        result=12;
    }
    item_popup_update(result);
    event_apply_map_part_flags();
    mode_stack_pop();
    return result;
}

int event_item_find_near(const Actor *actor)
{
    extern const Stage2 *event_current_stage_table;
    extern int event_room_item_list[];
    extern unsigned int event_flags_0[];
    MatrixView *matrices[4];
    int values[4];
    int index, offset;
    switch (map_get_room()) {
    case 0x1a:
        if (((event_flags_160 >> 7) & 1) && inventory_has_light() == 0)
            return -1;
        break;
    case 0x16:
        break;
    case 0x99:
        goto loadMatrices;
    default:
        if (!room_is_lit_or_flashlight_on())
            return -1;
        break;
    }

loadMatrices:
    background_get_locator_matrices(matrices, values);
    for (index = 0, offset = 0; index < 64; ++index, offset += sizeof(int)) {
        const Entry *entry;
        int flag;
        unsigned short primary;
        VectorView position;
        int id = *(const int *)((const char *)event_room_item_list + offset);
        if (id == -1)
            break;

        entry = &event_current_stage_table->entries[id];
        flag = entry->taken_flag;
        if ((event_flags_0[flag >> 5] >> (flag & 31)) & 1)
            continue;

        primary = entry->primary;
        if (primary)
            sh3_copy_quad(&position, &matrices[0][primary - 1].row[3]);
        else
            sh3_copy_quad(&position, &matrices[0][entry->alternate - 1].row[3]);

        if (event_trigger_is_level_with((const Position *)actor, position[1])) {
            float dx = position[0] - actor->position[0];
            float dz = position[2] - actor->position[2];
            float limit = 250.0f;
            limit *= limit;
            dx *= dx;
            dz *= dz;
            if (dx + dz <= limit)
                return id + 1024;
        }
    }
    return -1;
}

/* The first byte selects the packed region representation. */
int event_trigger_test(int mode, int offset, float *point)
{
    extern RecordTable *event_current_stage_table;
    unsigned char *record;
    int type;
    int yes = 1;
    if (mode == 0)
        return yes;

    record = event_current_stage_table->records + offset;
    if (mode == yes) {
        type = *record;
        if (type == 30) goto first_polygon;
        if (type == 29) goto first_polygon;
        if (type == 28) goto first_polygon;
        if (type == 15) goto first_polygon;
        if (type == 14) goto first_polygon;
        if (type == 13) goto first_polygon;
        if (type == 16) goto first_circle;
        if (type == 1) goto first_circle;
        switch (type) {
        case 0:
            return yes;
        first_circle:
            return event_trigger_is_in_circle(record, point);
        first_polygon:
            return event_trigger_is_in_area(record, point);
        default:
            return event_trigger_is_facing_edge(record, point);
        }
    }

    if (mode == 2) {
        type = *record;
        if (type == 30) goto no;
        if (type == 29) goto no;
        if (type == 28) goto no;
        if (type == 15) goto no;
        if (type == 14) goto no;
        if (type == 13) goto no;
        if (type == 0) goto no;
        if (type == 16) goto second_circle;
        switch (type) {
        case 1:
        second_circle:
            return event_trigger_is_in_circle(record, point);
        default:
            return event_trigger_is_facing_edge(record, point);
        }
    }

    type = *record;
    if (type == 30) goto last_polygon;
    if (type == 29) goto last_polygon;
    if (type == 28) goto last_polygon;
    if (type == 15) goto last_polygon;
    if (type == 14) goto last_polygon;
    if (type == 13) goto last_polygon;
    return 0;

last_polygon:
    return event_trigger_is_in_area(record, point);
no:
    return 0;
}

int event_trigger_is_in_circle(unsigned char *data, float *pos) {
    int type;
    float x;
    float z;
    float dx;
    float dz;
    float radius;

    type = *data;
    x = event_data_read_float(data + 1);
    data += 5;
    if (type == 1) {
        if (event_trigger_is_level_with((const Position *)pos, event_data_read_half_float(data)) == 0) {
            return 0;
        }
        data += 2;
    }
    z = event_data_read_float(data);
    dx = x - pos[8];
    dz = z - pos[10];
    radius = 250.0f;
    radius *= radius;
    dx *= dx;
    dz *= dz;
    return dx + dz <= radius;
}

int event_trigger_is_facing_edge(unsigned char *src,float *p)
{
    extern float event_trigger_edge[];
    int type=*src++,n,i;
    float v[16],height=0;
    v[0]=event_data_read_float(src);
    src+=4;
    if(type<16){
        if(!event_trigger_is_level_with((const Position *)p,event_data_read_half_float(src))) return 0;
        height=event_data_read_half_float(src);
        src+=2;
    }else type-=15;
    v[1]=event_data_read_float(src);
    src+=4;
    switch(type){
    case 2: case 3: case 4: case 5:
        n=2;
        v[2]=v[0]; v[3]=v[1];
        switch(type){
        case 2: v[3]-=event_data_read_half_float(src); break;
        case 3: v[3]+=event_data_read_half_float(src); break;
        case 4: v[2]-=event_data_read_half_float(src); break;
        case 5: v[2]+=event_data_read_half_float(src); break;
        }
        break;
    default:
        n=(type-5)*2;
        for(i=0;i<n;i++){
            v[i+2]=v[i&1]+event_data_read_half_float(src);
            src+=2;
        }
    }
    for(i=0;i<n;i+=2){
        if(event_ray_crosses_edge(v[i],v[i+1],v[i+2],v[i+3],p[12],p[14],p[0],p[2])){
            event_trigger_edge[0]=v[i]; event_trigger_edge[2]=v[i+1];
            event_trigger_edge_end[0]=v[i+2]; event_trigger_edge_end[2]=v[i+3];
            if(type<16) event_trigger_edge[1]=height;
            else event_trigger_edge[1]=0;
            event_trigger_edge[3]=0;
            event_trigger_edge_end[3]=0;
            return 1;
        }
    }
    return 0;
}

int event_trigger_is_in_area(unsigned char *src,float *p)
{
    int type=*src++,n;
    int i;
    float v[12];
    v[0]=event_data_read_float(src);
    src+=4;
    if(type<16){
        if(!event_trigger_is_level_with((const Position *)p,event_data_read_half_float(src))) return 0;
        src+=2;
    }else type-=15;
    v[1]=event_data_read_float(src);
    src+=4;
    if(type==13){
        v[2]=v[0]+event_data_read_half_float(src);
        v[3]=v[1]+event_data_read_half_float((src+2));
        if(p[0]<v[0] || p[2]<v[1] || p[0]>=v[2] || p[2]>=v[3]) return 0;
        return 1;
    }else if(type==14) n=4;
    else n=6;
    for(i=0;i<n;i++){
        v[i+2]=v[i&1]+event_data_read_half_float(src);
        src+=2;
    }
    v[i+2]=v[0]; v[i+3]=v[1];
    for(i=0;i<=n;i+=2){
        if(event_point_edge_side(p[0],p[2],v[i],v[i+1],v[i+2],v[i+3])<0) return 0;
    }
    return 1;
}

int event_trigger_is_level_with(const Position *position, float y)
{
    float delta = y - position->lower;
    if (delta < -900.0f || delta > 100.0f) {
        return 0;
    }
    return 1;
}

void event_item_clear_list(void)
{
    extern int event_room_item_list[64];
    int i;
    for(i=0;i<64;i+=8){
        event_room_item_list[i+0]=-1;
        event_room_item_list[i+1]=-1;
        event_room_item_list[i+2]=-1;
        event_room_item_list[i+3]=-1;
        event_room_item_list[i+4]=-1;
        event_room_item_list[i+5]=-1;
        event_room_item_list[i+6]=-1;
        event_room_item_list[i+7]=-1;
    }
}

void event_item_add_to_list(int id)
{
    extern int event_room_item_list[64];
    int i;
    for(i=0;i<64;++i){
        if(event_room_item_list[i]==id) return;
        if(event_room_item_list[i]==-1) break;
    }
    if(i<64) event_room_item_list[i]=id;
}

int event_item_is_placed_here(Obj *o)
{
    int mode, flags;
    if (o->f2 != map_get_room())
        return 0;

    mode = game_data_get_action_level();
    if (mode == 3)
        goto mode_3;
    if (mode == 2)
        goto mode_2;
    switch (mode) {
    case 1:
        flags = o->fC & 0x1000;
        break;
    mode_2:
        flags = o->fC & 0x2000;
        break;
    mode_3:
        flags = o->fC & 0x4000;
        break;
    default:
        if (mode <= 3)
            goto low;
        goto high;
    high:
        flags = o->fC & 0x8000;
        break;
    low:
        flags = o->fC & 0x800;
        break;
    }
    return flags != 0;
}

/* SH3_RODATA 0x003be530 */
void event_item_build_room_list(void)
{
    extern int event_room_item_list[64];
    extern List *event_current_stage_table;
    int i,count;
    for(i=0;i<64;i++) event_room_item_list[i]=-1;
    if(!event_current_stage_table || !event_current_stage_table->entries) return;
    for(i=0,count=0;event_current_stage_table->entries[i].type;i++){
        unsigned short condition;
        int enabled;
        if(!event_item_is_placed_here((&event_current_stage_table->entries[i]))) continue;
        condition=event_current_stage_table->entries[i].condition;
        if(condition){
            enabled=0;
            switch(condition){
            case 1: enabled=0; break;
            case 12: enabled=0; break;
            case 17: if(ACTIVE) enabled=1; else enabled=0; break;
            case 2: if(!FLAG_1663e0(12)) enabled=1; break;
            case 3: if(!FLAG_1663e0(13)) enabled=1; break;
            case 5: if(!FLAG_1663e0(14)) enabled=1; break;
            case 4: if(!FLAG_1663e0(15)) enabled=1; break;
            case 7: if(!FLAG_1663e0(16)) enabled=1; break;
            case 6: if(!FLAG_1663e0(17)) enabled=1; break;
            case 8: if(FLAG_1663e0(17)) enabled=1; break;
            case 11: if(FLAG_1663e0(18)) enabled=1; break;
            case 10: if(!FLAG_1663e0(18)) enabled=1; break;
            case 9: if(!FLAG_1663e0(19)) enabled=1; break;
            case 18: if(FLAG_1663e0(20)) enabled=1; break;
            case 19: if(!FLAG_1663e0(20)) enabled=1; break;
            case 13: if(FLAG_1663e0(21) && ACTIVE) enabled=1; break;
            case 16: if(!FLAG_1663e0(22) && ACTIVE) enabled=1; break;
            case 14: if(FLAG_1663e0(23) && ACTIVE) enabled=1; break;
            case 20: if(FLAG_1663e0(23)) enabled=1; break;
            case 15: if(!FLAG_1663e0(23) && ACTIVE) enabled=1; break;
            case 22: if(FLAG_1663e0(24)) enabled=1; break;
            case 21: if(FLAG_1663e0(25)) enabled=1; break;
            case 23: if(!FLAG_1663e0(26)) enabled=1; break;
            default: enabled=1;
            }
            if(!enabled) continue;
        }
        event_room_item_list[count++]=i;
    }
}

void event_item_show_map_parts(void)
{
    extern unsigned char *event_current_stage_table;
    extern unsigned char event_room_item_list[];
    extern unsigned char event_flags_0[];
    short sVar1;
    int lVar2;
    int iVar3;
    int iVar4;
    int iVar5;

    lVar2 = cutscene_get_state();
    iVar4 = 0;
    if (lVar2 != 2) {
        iVar5 = 0;
        do {
            if (*(int *)((int)event_room_item_list + iVar5) == -1) {
                return;
            }
            iVar3 = *(int *)(event_current_stage_table + 0xc) + *(int *)(iVar5 + (int)event_room_item_list) * 0x12;
            sVar1 = *(short *)(iVar3 + 0x10);
            if ((*(unsigned *)(((int)sVar1 >> 5) * 4 + (int)event_flags_0) >> ((int)sVar1 & 0x1fU) & 1) == 0) {
                event_set_map_part_flag(*(unsigned short *)(iVar3 + 6));
            }
            iVar4 = iVar4 + 1;
            iVar5 = iVar5 + 4;
        } while (iVar4 < 0x40);
    }
}

void event_request_item_use(int arg0)
{
    int value0;

    event_requested_item_id = arg0;
    value0 = ((int)event_flags_3232);
    event_flags_3232 = (unsigned int)((value0 & 0xdfffffff));
}

void event_place_player_at_entry(void)
{
    extern unsigned char event_arrival_position[];
    if (event_pending_arrival_record != -1) {
        event_record_get_position((float (*)[4])((int)event_arrival_position),event_pending_arrival_record,2);
    }
    event_pending_arrival_record = 0xffffffff;
}

void event_record_get_position(Position_167af0 *position, int index, int mode)
{
    extern Stage_167af0 *event_current_stage_table;
    const unsigned char *data;
    Position_167af0 view;
    Position_167af0 rotation; /* only the Y angle is used here */
    int tag;
    int offset;

    if (mode == 0) {
        offset = event_record_get_field((const unsigned *)(event_current_stage_table->records[index].words), 8);
        data = event_current_stage_table->position_bytes + offset;
    } else {
        offset = event_record_get_field((const unsigned *)(event_current_stage_table->records[index].words), 17);
        data = event_current_stage_table->position_bytes + offset;
    }

    tag = *data++;
    switch (tag) {
    default:
        player_get_position(position);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
        (*position)[0] = event_data_read_float((unsigned char *)data);
        data += 4;
        if (tag < 0x10) {
            (*position)[1] = event_data_read_half_float(data);
            data += 2;
        } else {
            (*position)[1] = 0.0f;
        }
        (*position)[2] = event_data_read_float((unsigned char *)data);
        data += 4;

        switch (tag) {
        case 2:
        case 0x11:
            (*position)[2] -= event_data_read_half_float(data) / 2.0f;
            break;
        case 3:
        case 0x12:
            (*position)[2] += event_data_read_half_float(data) / 2.0f;
            break;
        case 4:
        case 0x13:
            (*position)[0] -= event_data_read_half_float(data) / 2.0f;
            break;
        case 5:
        case 0x14:
            (*position)[0] += event_data_read_half_float(data) / 2.0f;
            break;
        case 6:
        case 0x15:
            (*position)[0] += event_data_read_half_float(data) / 2.0f;
            (*position)[2] += event_data_read_half_float(data + 2) / 2.0f;
            break;
        }
        break;
    }

    if (mode == 2) {
        sh3_copy_quad(&view, position);
        switch (tag) {
        default:
            player_get_rotation(&rotation);
            break;
        case 2:
        case 0x11:
            view[0] += 300.0f;
            rotation[1] = 1.5707964f;
            break;
        case 3:
        case 0x12:
            view[0] -= 300.0f;
            rotation[1] = -1.5707964f;
            break;
        case 4:
        case 0x13:
            view[2] -= 300.0f;
            rotation[1] = 3.1415927f;
            break;
        case 5:
        case 0x14:
            view[2] += 300.0f;
            rotation[1] = 0.0f;
            break;
        case 6:
        case 0x15: {
            float z = event_data_read_half_float(data + 2);
            float x = event_data_read_half_float(data);
            rotation[1] = -1.5707964f + math_atan2_xy(z, x);
            view[0] += 300.0f * math_sin(rotation[1]);
            view[2] += 300.0f * math_cos(rotation[1]);
            break;
        }
        }
        view[3] = 0.0f;
        player_set_position_and_yaw(&view, rotation[1]);
        map_update_room_from_player();
    }
}

void event_item_load_pickup(Result *out, int index)
{
    extern const Stage2 *event_current_stage_table;
    MatrixView *matrices[4];
    int values[4];
    VectorView eye;
    unsigned short primary;

    memory_clear((unsigned char *)out, sizeof(*out));
    background_get_locator_matrices(matrices, values);
    out->data = event_current_stage_table->entries[index];

    primary = out->data.primary;
    if (primary) {
        sh3_transfer_quad(&matrices[0][primary - 1].row[3], &out->position);
    } else {
        sh3_transfer_quad(&matrices[0][out->data.alternate - 1].row[3], &out->position);
    }

    out->mappedCode = event_item_get_message(out->data.item);
    player_get_position(&eye);
    if (!(out->position[1] <= eye[1] - 100.0f)) {
        out->elevated = 1;
    } else {
        out->elevated = 0;
    }
    out->initialized = 1;
}

int event_item_update_pickup(int arg)
{
    extern unsigned event_flags_0[];
    extern unsigned char event_cancel_was_requested;
    extern void inventory_add_item(unsigned short);
    extern void *message_get_common_file(void);
    extern void message_show(void *, unsigned short);
    int done = 0;
    Prompt *p = &event_item_pickup_work;
    if (!((event_flags_896 >> 12) & 1)) {
        event_item_load_pickup((Result *)p, arg);
        event_flags_896 |= 0x1000;
    }
    event_set_activity_code(3);
    switch (p->step) {
    case 1:
        if (p->is_low) player_request_event_action(5);
        else player_request_event_action(1);
        p->step = 2;
    case 2:
        if (p->is_low && !player_is_event_action_done()) return 0;
        sound_se_play(0x2b21, 1.0f, 0.0f);
        p->step = 3;
        message_show((void *)(message_get_common_file()), p->message);
        break;
    case 3:
        if (message_get_choice() == -1 && !event_cancel_was_requested) return 0;
        event_cancel_was_requested = 0;
        message_reset_style();
        event_flags_0[p->taken_flag >> 5] |= 1u << (p->taken_flag & 31);
        inventory_add_item(p->item);
        p->step = 4;
        break;
    case 4:
        if (p->is_low) player_request_event_action(6);
        p->step = 5;
    case 5:
        if (p->is_low && !player_is_event_action_done()) return 0;
        p->step = 6;
    default:
        event_flags_896 &= ~0x1000;
        player_request_event_action(0);
        done = 1;
    }
    return done;
}

void event_load_stage_program(void) {
    if (event_loaded_program_section != game_data_get_section()) {
        strcpy(&event_stage_program_path, event_stage_program_folder_text);
        strcat(&event_stage_program_path, event_stage_program_names[game_data_get_section()]);
        strcat(&event_stage_program_path, event_stage_program_suffix_text);
        stage_overlay_load(&event_stage_program_path);
        event_loaded_program_section = game_data_get_section();
    }
}

void event_set_stage_table(void)
{
    extern int event_current_stage_table;
    int iVar1;
    unsigned uVar2;

    iVar1 = event_current_stage_table;
    uVar2 = game_data_get_section();
    if (iVar1 != *(int *)(event_stage_table_pointers + (uVar2 & 0xff) * 4)) {
        uVar2 = game_data_get_section();
        event_current_stage_table = *(int *)(event_stage_table_pointers + (uVar2 & 0xff) * 4);
        game_stage_table_change_hook_empty();
    }
}

Stage *event_get_stage_table(void) {
    extern Stage *event_current_stage_table; return event_current_stage_table; }

void event_request_cancel(void) {
    extern unsigned char event_cancel_was_requested; event_cancel_was_requested = 1; }

 void event_clear_cancel_request(void) {
    extern unsigned char event_cancel_was_requested; event_cancel_was_requested=0; }

/* Signature and global addresses provisional. */ unsigned char event_is_cancel_requested(void) { return *(unsigned char *)0x1d31200; }

static inline unsigned int flag_is_set(int flag)
{
    extern unsigned int event_flags_0[];
    return (event_flags_0[flag >> 5] >> (flag & 31)) & 1;
}
/* Collect the line segments that apply to the current area: first the
   conditional table entries, then the linked pairs. Returns their count. */
int event_list_look_points(void *buffer)
{
    extern const Table *volatile event_current_stage_table;
    extern const int event_room_item_list[64];
    extern unsigned int event_flags_0[];
    /* The order of these declarations selects the saved registers. */
    unsigned int condition;
    const Table *table;
    int i;
    Result_168450 *results = buffer;
    const Entry_168450 *entry;
    const Entry_168450 *entries;
    int count = 0;
    int area;
    const Transform *transforms[4];
    int transform_count[4];

    memory_clear(results, 0x600);
    if (!event_current_stage_table || map_is_area_12(0))
        return 0;
    background_get_locator_matrices(transforms, transform_count);
    area = map_get_room();

    for (i = 0; (entries = event_current_stage_table->look_points) != 0 && (entry = &entries[i])->type; i++) {

        if (area != entry->area)
            continue;
        if (area != 0x1a && !room_is_lit_or_flashlight_on())
            continue;

        /* Reload the table because the call above can replace it. */
        table = event_current_stage_table;
        entry = &table->look_points[i];
        condition = entry->condition;
        if (condition & 0x8000) {
            if (condition && ((event_flags_0[(int)(condition & ~0x8000) >> 5] >> (condition & 31)) & 1))
                continue;
        } else {
            if (condition && !((event_flags_0[(int)(condition & ~0x8000) >> 5] >> (condition & 31)) & 1))
                continue;
        }
        if (table->exclude_look_point && entry->filter && table->exclude_look_point(entry->filter))
            continue;

        results[count].type = event_current_stage_table->look_points[i].type;
        sh3_copy_quad(&results[count].start, &transforms[0][event_current_stage_table->look_points[i].start - 1].translation);
        sh3_copy_quad(&results[count].end, &transforms[0][event_current_stage_table->look_points[i].end - 1].translation);
        count++;
    }

    for (i = 0; i < 64; i++) {
        int link = event_room_item_list[i];

        if (link == -1)
            break;
        if (!flag_is_set(event_current_stage_table->items[link].flag) && room_is_lit_or_flashlight_on()) {
            results[count].type = 3;
            sh3_copy_quad(&results[count].start, &transforms[0][event_current_stage_table->items[link].start - 1].translation);
            sh3_copy_quad(&results[count].end, &transforms[0][event_current_stage_table->items[link].end - 1].translation);
            count++;
        }
    }
    return count;
}

void event_check_wall_after_action(void)
{
    float fVar1;

    if ((event_flags_864 >> 0x17 & 1) != 0) {
        fVar1 = (float)player_get_wall_distance();
        if (fVar1 > 200.0f) {
            event_flags_864 = event_flags_864 & 0xff7fffff;
        }
        else {
            player_request_event_action(7);
            event_flags_864 = event_flags_864 & 0xff7fffff;
        }
    }
}

void * event_get_trigger_edge(void)
{
    extern unsigned char event_trigger_edge[];
    return event_trigger_edge;
}

int room_is_lit_or_flashlight_on(void)
{
    int status;
    int id;

    id = map_get_room();
    status = map_room_get_area(id);
    if (map_room_is_in_lit_check_list(id) != 0 && map_room_get_area_class(id) != 3)
        return 1;
    if (status == 1)
        return 1;
    switch (id) {
    case 0x1a:
        if (((event_flags_160 >> 7) & 1) == 0)
            return 1;
        break;
    case 0xb6:
        return 1;
    }
    if (map_is_player_lit() != 0)
        return 1;
    return inventory_has_light() != 0;
}

/* SH3_RODATA 0x003be5e0 */
Info *event_get_death_scene_placement(void)
{
    extern void player_get_position(volatile float *);
    Vec v;
    float z, x;
    int zi, xi;
    player_get_position(&v.x);
    x = v.x;
    z = v.z;
    xi = (int)x;
    zi = sh3_fpu_to_int(z);
    event_death_scene_placements.f04 = xi;
    event_death_scene_placements.f08 = zi;
       switch (inventory_get_weapon()) {
    case 0:
    case 1:
    case 9:
    case 10:
    default:
        event_death_scene_placements.f14 = 1;
        break;
    case 6:
    case 12:
        event_death_scene_placements.f14 = 2;
        break;
    case 11:
        event_death_scene_placements.f14 = 3;
        break;
    case 2:
    case 7:
    case 8:
        event_death_scene_placements.f14 = 4;
        break;
    case 3:
        event_death_scene_placements.f14 = 5;
        break;
    case 4:
    case 5:
        event_death_scene_placements.f14 = 6;
        break;
    }
    return &event_death_scene_placements;
}

int event_try_death_scene(void)
{
    int pointOrRegion;
    unsigned offset;
    if (player_is_in_death_action() == 0)
        return 0;
    if (event_current_stage_table_alt->death_scene_places == 0)
        return 0;
    if (!(math_random_float() <= 0.35f))
        return 0;
    for (offset = 0; ; offset += sizeof(Vec4)) {
        const Vec4 *probe = (const Vec4 *)((const char *)event_current_stage_table_alt->death_scene_places + offset);

        if (0.0f == probe->x && 0.0f == probe->z)
            break;
        pointOrRegion = (int)((char *)event_current_stage_table_alt->death_scene_places + offset);
        pointOrRegion = map_find_room_at(map_get_area(), ((Vec4 *)pointOrRegion)->x, ((Vec4 *)pointOrRegion)->z);
        if (pointOrRegion == map_get_room()) {
            event_noise_begin(map_get_room());
            return 1;
        }
    }
    return 0;
}

int event_update_death_scene(void)
{
    extern const Stage_168b20 *event_current_stage_table;
    int finished = 0;
    VectorView position, orientation;
    mode_stack_push();
    switch (mode_stack_get()) {
    case 0:
        screen_fade_start(2, 0.0f);
        sound_queued_stream_prepare(1, 3);
        global_flag_set(7);
        mode_stack_set(1);
        break;
    case 1:
        if (sound_queued_stream_is_ready()) {
            register const VectorView *point;
            int index, offset;
            global_flag_clear(7);
            sound_queued_stream_start();
            for (index = 0, offset = 0; ; offset += sizeof(VectorView), ++index) {
                int region;
                point = (const VectorView *)((const char *)event_current_stage_table->death_scene_places + offset);
                region = map_find_room_at(map_get_area(), (*point)[0], (*point)[2]);
                if (region == map_get_room())
                    break;
            }
            sh3_transfer_quad(&event_current_stage_table->death_scene_places[index], &position);
            position[3] = 0.0f;
            memory_clear(&orientation, sizeof(orientation));
            orientation[1] = event_current_stage_table->death_scene_places[index][3];
            player_set_position_and_angles(&position, &orientation);
            player_request_event_action(14);
            camera_hold_on_player();
            inventory_set_item_in_use(34, 0);
            event_death_scene_seconds = 0.0f;
            mode_stack_set(2);
            screen_fade_start(5, 0.8f);
        }
        break;
    case 2:
        player_get_position(&position);
        position[1] -= 500.0f;
        light_add_point_world(&event_death_scene_light_color, &event_death_scene_light_range, &position, 0);
        event_death_scene_seconds += frame_get_seconds();
        if (!(event_death_scene_seconds <= 15.333333f))
            screen_fade_start(4, 2.0f);
        screen_filter_request_letterbox(0);
        if (player_is_death_scene_finished() || pad_is_action_on_in_mode(0, 0, 1, 4)) {
            if (pad_is_action_on_in_mode(0, 0, 1, 4))
                sound_queued_stream_fade_out(5);
            finished = 1;
            event_noise_end();
        }
        break;
    }
    mode_stack_pop();
    return finished;
}

void event_set_start_transition(int arg0)
{
    extern signed char event_transition_is_pending;
    extern signed char event_transition_changed_section;
    event_start_transition_argument = arg0;
    event_transition_sound_kind = 0;
    event_transition_is_pending = 1;
    event_transition_changed_section = 1;
}

/* Signature and global addresses provisional. */ void event_clear_activity_code(void) { *(int *)0x1d31098 = 0; }

/* Signature and global addresses provisional. */ void event_set_activity_code(int x) { *(int *)0x1d31098 = x; }
