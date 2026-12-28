/* lighting/shadow_volume: 0x001863a0 to 0x0018b330. The grouping is likely. */

#include "basic.h"
#include "vector.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-length-v1.h"
#include "ps2-helpers/ee-matrix-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-store-v1.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "ps2-helpers/ee-unary-v1.h"
#include "ps2-helpers/vu-components-v1.h"
#include "ps2-helpers/vu-scale-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/lighting/shadow_volume.h"
#include "game/cutscene/cutscene_play.h"
#include "game/lighting/map_shadow.h"
#include "game/lighting/shadow_settings.h"
#include "game/lighting/shadow_stage_rules.h"
#include "game/map/room_lookup.h"
#include "game/memory/work_buffers.h"
#include "game/save/game_data.h"
#include "game/stage/scene_environment.h"

typedef struct Group Group;
typedef struct Index Index;
typedef struct Pair Pair;
typedef struct Context Context;
typedef struct Small Small;
typedef struct State State;
typedef struct Actor Actor;
typedef struct Table Table;
typedef struct Inner Inner;
typedef struct Item2 Item2;
typedef struct Table2 Table2;
typedef struct Record2 Record2;
typedef struct Obj Obj;

struct Group {
    short count;
    short current;
    short entries[22];
};
/* Field names are provisional. */
struct Index {
    short current;
    short entries[32];
};
struct Pair {
    short current;
    short keys[16];
    short second[16];
};
struct Context {
    short fields[16];
    int counters[3];
    int character_casters[16];
    int background_casters[4];
    int link[8];
    int setup_bytes;
};
/* Inferred resource cleanup and reset. Ownership of nested data
   and the saved 128-bit state is provisional. */
typedef struct { int fields[49]; void *data; } Large;
/* Inferred scene lighting update. Positive active count assumes
   at least one live entry and stable activation through callbacks. */
struct Small {
    char reserved00[0x14];
    short enabled;
    short rest[5];
    float a[4];
    float b[4];
    float c[4];
    char reserved50[0x4];
    void *data;
};
struct State {
    short flags[22];
    Large *character_casters[16];
    Small *background_casters[4];
    int ranges[2][2];
};
/* Actor class, effect parameters and allocator layout are inferred. As in the original, a valid free slot and successful allocations are assumed. The count guard appears to permit 16 slots while the search can inspect a seventeenth. */
struct Actor {
    char pool_index[0x4];
    int flags;
    char update_step[0x4];
    unsigned short kind;
    char reserved0e[0xae];
    Actor *next;
    int data[143];
    void **model_record;
};
typedef struct { short fields[2],count,data[5]; } Definition;
typedef struct { int fields[25],used,data[6]; } Element;
typedef struct { int fields[49]; Element *elements; int data[2]; } Effect;
typedef struct { short counts[16]; int costume_data_offset,fields[2]; Effect *items[17]; } Context_186a80;
typedef struct {
    short f0;
    short f2;
    short f4;
    short f6;
    short rest[4];
} Header;
typedef struct {
    unsigned char pad0[0x54];
    void *f54;
} Slot;
typedef struct {
    unsigned char pad0[0xc];
    float fc;
} Arg3;
struct Table {
    short has_casters;
    char reserved02[0xe];
    short character_caster_count;
    char pad12[26];
    Obj *character_casters[16];
    Slot *slots[5];
};
/* Inferred scene entry and resource state. The main entry list is
   assumed null terminated. Category 8 inherits three vector fields. */
typedef struct {
    int header;
    unsigned short type;
    short id;
    int params[4];
    short enabled;
    char data[39];
    signed char kind;
    char info[14];
    __int128 vectors[3];
} Entry_187520;
typedef struct {
    short f[22]; Entry_187520 *character_casters[16]; void *background_casters[4];
    __int128 *ranges[2][2];
    int planned_packet_bytes,planned_chain_bytes,base_packet_bytes,base_chain_bytes,setup_bytes,expected_packet_bytes,expected_chain_bytes,written_packet_bytes,written_chain_bytes;
} State_187520;
/* Layouts are inferred from the renderer's list, actor and matrix accesses. */

typedef struct {
    char reserved[0x18];
    float size;
    char pad1c[4];
    Vector position;
} Owner;
typedef struct {
    Owner *owner;
    unsigned short code, variant;
    char reserved08[0x14];
    short active;
    char reserved1e[0x23];
    signed char mode;
    char reserved42[0xe];
    Vector position, normal, side;
} Actor_187bf0;
typedef struct {
    char reserved00[0x1e];
    short mode;
    Vector position, normal, side;
    char reserved50[4];
    Matrix *transform;
} Light;
typedef struct {
    char reserved00[4];
    short mode_0_character_count, mode_0_background_count, mode_1_2_character_count, mode_3_character_count, mode_3_background_count;
    short mode_4_character_count, character_caster_count;
    char background_caster_count[2];
    short background_near_cap_enabled, character_near_cap_enabled;
    char reserved18[0x14];
    Actor_187bf0 *character_casters[16];
    Light *background_casters[4];
} Scene;
/* Inferred resource limits and per-entry memory costs. The two
   ranges are measured in 16-byte units. */
typedef struct { short amount[8]; } Cost;
typedef struct {
    int header;
    short type,sub;
    char status,enabled,flags[14];
    short doubled,fields[2],special;
    int params[40];
    Cost *cost;
} Entry_188570;
typedef struct {
    short flags[22];
    Entry_188570 *character_casters[16];
    void *background_casters[4];
    __int128 *a,*packet_write_position,*c,*chain_write_position;
    int planned_packet_bytes,planned_chain_bytes,base_packet_bytes,base_chain_bytes,setup_bytes;
} State_188570;
struct Inner {
    char pad0[12];
    short f0c;
};
typedef struct {
    char pad0[0x64];
    int f64;
    char pad68[0x8];
    short f70;
    char pad72[0xE];
} Entry_18a910;
struct Obj {
    Inner *sub;
    unsigned short f4;
    unsigned short f6;
    unsigned char count;
    signed char f9;
    char padA[14];
    short f18;
    char pad1A[4];
    short f1E;
    char pad20[33];
    signed char f41;
    char pad42[126];
    int fc0;
    Entry_18a910 *entries;
};
struct Item2 {
    unsigned char pad0[20];
    short f14;
    short f16;
    short f18;
    short f1a;
    short f1c;
    short f1e;
};
struct Table2 {
    unsigned char pad0[108];
    Item2 *background_casters[4];
};

typedef float Vector_189050[4] __attribute__((aligned(16)));
typedef struct {
    char reserved[0x20];
    Vector_189050 position;
} Body;
typedef struct {
    const Body *body;
    unsigned short kind;
} Actor_189050;
/* Provisional rendering queue. The original forwards the unsourced
   f20 register twice to 00185920. It appears unused by that callee,
   but the corresponding C values are indeterminate. */
typedef union { unsigned w[4]; unsigned long long d[2]; } Packet;
typedef struct { int h[2]; char flags,enabled,data[182]; void *cost; } Entry_189200;
typedef struct { short flags[22]; Entry_189200 *character_casters[16]; void *background_casters[4]; Packet *packet_buffer[2],*chain_buffer[2]; } State_189200;

typedef struct { Vec4 rows[4]; } Matrix_1897d0;
typedef struct {
    char pad0[4];
    unsigned short code, flags;
    char pad1[0x78];
    Matrix_1897d0 transform;
} Item_1897d0;
struct Record2 {
    unsigned short id;
    short key;
    short values[22];
};
typedef struct {
    int f0;
    unsigned short f4;
} I18a6d0;
typedef struct {
    char pad[0x2c];
    I18a6d0 *character_casters[16];
} G18a6d0;
/* Silent Hill 3 (SLUS_206.22) — 100% RAW BYTE-FOR-BYTE MATCH
 * Function: shadow_stats_reset_setup @ 0x0018a770 (24 bytes)
 * Compiler: mwcps2-3.0.3-020716 (-O4,p)
 * Matched by: Agent + Serpentine-27B v2.1 Hybrid
 * SHA256(.text): 386d0d637c4d83ad7e3eff79edd8feadfb80652cb7bccca84e6e2bc38748dcf0
 */

typedef unsigned long ulong;

typedef int bool;
#ifndef NULL
#define NULL ((void *)0)
#endif
typedef struct { int kind; unsigned short scene; unsigned char fields[3]; signed char ready; unsigned char data[22]; signed char active; } Scene_18a7b0;
typedef struct { unsigned char header[0x2c]; Scene_18a7b0 *character_casters[16]; } Registry;
typedef struct { short x[8]; } S8;
typedef struct { float x; short s[2]; float y, z; } H16;
/* Each helper writes two words. The destination retains the low halves. */
typedef union { int word; short half[2]; } Result;
typedef int q128 __attribute__((mode(TI)));

typedef struct Mtx {
    Vec4 r0;
    Vec4 r1;
    Vec4 r2;
    Vec4 r3;
} Mtx;

extern void debug_printf(void *);
extern void sceVu0ScaleVector(Vec4 *, float, Vec4 *);
extern void sceVu0DropShadowMatrix(Matrix *, const Vector *, int, float, float, float);
extern Actor *character_get_first(void);
extern void character_get_joint_matrix(Matrix *, short, short, int);
extern void character_get_ground_info(void *, void *, float *, unsigned short, unsigned short);
extern void shadow_background_init(Slot *, Header *, short, int, const Vector *, const Vector *, const Vector *);
extern void shadow_background_build_packets(Item2 *, int *, float);
extern void shadow_background_build_packets_dir(Item2 *, int *);
extern void shadow_background_build_call_chain(Item2 *, int *);
extern void shadow_background_update(Light *, Vector *);
extern void shadow_background_update_directional(Light *, Vector *);
extern void shadow_character_init(Effect *,Actor *,Definition *,int,__int128 *,__int128 *,__int128 *,int);
extern void shadow_character_build_packets_from_data(Obj *, char *, void *);
extern void shadow_character_build_packets(Obj *, void *);
extern void shadow_character_build_split_packets(Obj *, void *);
extern void shadow_character_build_shared_setup(Obj *, void *);
extern void shadow_character_build_plain_call_chain(void *, void *);
extern void shadow_character_build_call_chain(Obj *, void *);
extern void shadow_character_build_split_call_chain(Obj *, void *);
extern void shadow_character_update_mode_4(Actor_187bf0 *, const Vector *);
extern void shadow_character_update_mode_0(Actor_187bf0 *, const Vector *);
extern void shadow_character_update_directional(Actor_187bf0 *, const Vector *);
extern void shadow_character_build_area_packets(Entry_189200 *,Packet **,void *);
extern void shadow_character_update_area(Item_1897d0 *, const Vec4 *, float);
extern void shadow_packets_init_volume_block(void *);
extern void shadow_packets_set_volume_block(void *, const void *, const Matrix *, int, int);
extern void shadow_packets_write_volume_upload(void *, void *, void *);
extern void shadow_packets_init_cap_block(void *);
extern void shadow_packets_set_cap_block(void *, const void *, const Matrix *, int);
extern void shadow_packets_write_cap_upload(void *, void *, void *);
extern void shadow_packets_init_area_block(void *,Vector *);
extern void shadow_packets_set_area_matrices(void *, const void *);
extern void shadow_packets_write_area_upload(void *,Packet **,void *);
extern int shadow_rules_is_merged_mode(void);
extern void shadow_rules_apply_character(Entry_187520 *);
extern void shadow_rules_apply_background(Small *);
extern void shadow_rules_set_room_light(Actor *,short *,__int128 *,__int128 *,int,int,int);
extern void shadow_rules_set_cutscene_light(Actor *,short *,__int128 *,__int128 *,int,int,int);
extern void shadow_rules_get_area_params(float,float,Vector *,int,int);
extern int shadow_add_caster(Actor *actor,Definition *def,int initial,__int128 *a,__int128 *b,__int128 *c,int arg);
extern int shadow_add_background_caster(unsigned short kindArg, Header *header, int categoryArg, Vector *position, const Vector *rotation, const Vector *scale);
extern float shadow_get_level_facing(const Vector *first, const Vector *origin, const Vector *direction, const Vector *unused4);
extern int shadow_is_caster_between_light_camera(const Actor_189050 *actor);
extern Packet *shadow_build_special_area_frame(void);
extern void shadow_make_draw_plane(Vector_189050 *out, Vector_189050 *axis, const Vector_189050 *direction);
extern void shadow_make_caster_plane(Vector_189050 *out, Vector_189050 *axis, const Vector_189050 *direction);
extern int shadow_hide_part(unsigned short id,short key,short value);
extern void shadow_buffer_init(void **object0, void *arg1);
extern void shadow_buffer_rewind(unsigned char * object0);
extern void shadow_share_part_packets(Obj *dst, Obj *src);
extern void shadow_data_get_reuse_sizes(S8 *a0, int *a1, int *a2);
extern void shadow_get_spot_light(q128 *a0, q128 *a1, Vec4 *a2);
extern void camera_get_position(void *);
extern void *heap_create(void *, int);
extern void *heap_alloc(void *, int);
extern void heap_free(void *);
extern int light_get_spot_world_at(Mtx *, int);
extern int light_get_spot_shadow_at(Mtx *, int);
extern void shadow_get_color(__int128 *);
extern void shadow_set_color(__int128);
extern int shadow_get_view_matrix(float *);
extern int shadow_get_view_clip_matrix(float *);
extern int shadow_get_world_clip_matrix(float *);
extern void shadow_get_clip_screen_matrix(float *);
extern void character_get_position(Vector *, int, int);
extern int flashlight_get_scaled_light(Mtx *);
extern char shadow_volume_vu_program[];
extern char shadow_directional_volume_vu_program[];
extern char shadow_area_vu_program[];
extern char shadow_cap_vu_program[];
extern int shadow_near_cap_is_enabled;
extern char shadow_cutscene_3_background_model[];
extern short shadow_background_near_cap_default;
extern short shadow_character_near_cap_default;
extern int shadow_lone_weapon_hide_is_enabled;
extern int shadow_caster_raise_method;
extern int shadow_mode_3_build_method;
extern Vector shadow_area_caster_light_position;
extern Vector shadow_area_caster_light_direction;
extern const Vec4 shadow_area_projection_light_position;
extern float shadow_area_fade_distance;
extern char shadow_share_mismatch_text;
extern int shadow_rules_room_override;
extern int shadow_rules_area_override;
extern char shadow_character_cap_block[];
extern char shadow_background_cap_block[];
extern char shadow_area_block[];
extern char shadow_mode_4_character_block[];
extern char shadow_mode_1_2_character_block[];
extern char shadow_mode_3_character_block[];
extern char shadow_mode_3_background_block[];
extern char shadow_mode_0_character_block[];
extern char shadow_mode_0_background_block[];
extern int shadow_heap;
extern int shadow_heap;
extern char shadow_packet_memory[];
extern char shadow_chain_memory[];
extern char shadow_heap_memory[];
extern Vector shadow_player_overhead_light_vector;
extern float shadow_camera_position[];
extern float shadow_camera_direction[];
extern float shadow_camera_view_width;
extern float shadow_camera_view_height;
extern float shadow_camera_view_matrix[];
extern float shadow_camera_screen_matrix[];
extern float shadow_camera_view_clip_matrix[];
extern float shadow_camera_world_screen_matrix[];
extern float shadow_camera_world_clip_matrix[];
extern float shadow_camera_clip_screen_matrix[];
extern short shadow_mode_0_background_count;
extern short shadow_mode_3_background_count;
extern short shadow_character_caster_count;
extern short shadow_character_caster_count;
extern short shadow_background_caster_count;
extern Obj *shadow_character_casters[];
extern Slot *shadow_background_casters[5];
extern int shadow_chain_buffer_alt;
extern int shadow_chain_write_position;
extern unsigned int shadow_setup_bytes;
extern unsigned int shadow_character_packet_tag_bytes;
extern unsigned int shadow_character_chain_tag_bytes;
extern unsigned int shadow_background_packet_tag_bytes;
extern unsigned int shadow_background_chain_tag_bytes;
extern unsigned int shadow_character_packet_bytes;
extern unsigned int shadow_character_chain_bytes;
extern unsigned int shadow_background_packet_bytes;
extern unsigned int shadow_background_chain_bytes;
extern short shadow_last_weapon_caster_id;
extern __int128 shadow_frame_start_color;
extern __int128 shadow_color_saved_before_cutscene;
extern int shadow_share_check_is_enabled;
extern int shadow_share_check_expected_entry_word;
extern float sqrtf(float);

void shadow_set_weapon_spray_flag(void) {
    extern unsigned char shadow_weapon_spray_is_active; shadow_weapon_spray_is_active = 1; }

void shadow_init(void)
{
    extern Context shadow_state;
    extern int shadow_camera;
    extern int shadow_player_caster_light_positions[2][4];
    extern Group shadow_hidden_part_lists[];
    extern Group shadow_moved_joint_lists[];
    extern Index shadow_hidden_background_parts[];
    extern Pair shadow_moved_background_parts[];
    extern unsigned char shadow_weapon_caster_slot_is_taken[];
    extern unsigned char shadow_player_caster_is_recorded[];
    extern unsigned char shadow_color_is_saved_for_cutscene[];
    extern short shadow_player_caster_types[];
    extern void shadow_buffer_init(void *,void *);
    int i,j;
    shadow_camera=0;
    for(i=0;i<5;i++) shadow_state.fields[i]=0;
    for(i=5;i<10;i++) shadow_state.fields[i]=0;
    for(i=10;i<15;i++) shadow_state.fields[i]=1;
    for(i=0;i<3;i++) shadow_state.counters[i]=0;
    for(i=0;i<16;i++) shadow_state.character_casters[i]=0;
    for(i=0;i<4;i++) shadow_state.background_casters[i]=0;
    shadow_heap=(int)heap_create(shadow_heap_memory, 0x19000);
    shadow_buffer_init(&shadow_state.link[2],shadow_chain_memory);
    shadow_buffer_init(&shadow_state.link[0],shadow_packet_memory);
    {
        int j;
        for(i=0;i<4;i++){
            shadow_hidden_part_lists[i].count=0;
            shadow_hidden_part_lists[i].current=-1;
            for(j=0;j<22;j++) shadow_hidden_part_lists[i].entries[j]=-1;
        }
    }
    {
        int j;
        for(i=0;i<4;i++){
            shadow_hidden_background_parts[i].current=-1;
            for(j=0;j<32;j++) shadow_hidden_background_parts[i].entries[j]=-1;
        }
    }
    {
        int j;
        for(i=0;i<4;i++){
            shadow_moved_background_parts[i].current=-1;
            for(j=0;j<16;j++){
                shadow_moved_background_parts[i].keys[j]=-1;
                shadow_moved_background_parts[i].second[j]=-1;
            }
    }
    }
    {
        int j;
        for(i=0;i<4;i++){
            shadow_moved_joint_lists[i].count=0;
            shadow_moved_joint_lists[i].current=-1;
            for(j=0;j<22;j++) shadow_moved_joint_lists[i].entries[j]=-1;
        }
    }
    shadow_state.setup_bytes=0;
    shadow_stats_reset_setup((int *)&shadow_state);
    shadow_stats_reset_tag_bytes(&shadow_state);
    shadow_stats_reset_total_bytes((int *)&shadow_state);
    shadow_weapon_caster_slot_is_taken[0]=0;
    shadow_player_caster_is_recorded[0]=0;
    for(j=0;j<4;j++) shadow_player_caster_light_positions[0][j]=0;
    shadow_player_caster_types[0]=-1;
    shadow_weapon_caster_slot_is_taken[1]=0;
    shadow_player_caster_is_recorded[1]=0;
    for(j=0;j<4;j++) shadow_player_caster_light_positions[1][j]=0;
    shadow_player_caster_types[1]=-1;
    shadow_color_is_saved_for_cutscene[0]=0;
    shadow_color_is_saved_for_cutscene[1]=0;
    shadow_last_weapon_caster_id=0;
    map_shadow_init();
}

void shadow_begin_frame(void)
{
    extern State shadow_state;
    extern int shadow_camera;
    extern int shadow_player_caster_light_positions[8];
    extern short shadow_player_caster_types[2];
    extern signed char shadow_weapon_caster_slot_is_taken[];
    extern signed char shadow_player_caster_is_recorded[];
    extern signed char shadow_color_is_saved_for_cutscene;
    extern signed char shadow_weapon_spray_is_active;
    int i;
    shadow_camera=0;
    shadow_state.flags[1]=0;
    for(i=0;i<16;i++){
        if(shadow_state.character_casters[i]){
            heap_free(shadow_state.character_casters[i]->data);
            shadow_state.character_casters[i]->data=0;
            heap_free(shadow_state.character_casters[i]);
            shadow_state.character_casters[i]=0;
        }
    }
    for(i=0;i<4;i++){
        if(shadow_state.background_casters[i]){
            heap_free(shadow_state.background_casters[i]->data);
            shadow_state.background_casters[i]->data=0;
            heap_free(shadow_state.background_casters[i]);
            shadow_state.background_casters[i]=0;
        }
    }
    shadow_state.flags[0]=0;
    shadow_state.flags[2]=0;
    shadow_state.flags[3]=0;
    shadow_state.flags[4]=0;
    shadow_state.flags[7]=0;
    shadow_state.flags[5]=0;
    shadow_state.flags[6]=0;
    shadow_state.flags[8]=0;
    shadow_state.flags[9]=0;
    shadow_state.flags[10]=1;
    shadow_state.flags[11]=1;
    shadow_state.flags[12]=1;
    shadow_state.flags[13]=1;
    shadow_state.flags[14]=1;
    shadow_stats_reset_setup((int *)&shadow_state);
    shadow_stats_reset_tag_bytes(&shadow_state);
    shadow_stats_reset_total_bytes((int *)&shadow_state);
    shadow_buffer_rewind((unsigned char *)shadow_state.ranges[0]);
    shadow_buffer_rewind((unsigned char *)shadow_state.ranges[1]);
    for(i=0;i<2;i++){
        shadow_weapon_caster_slot_is_taken[i]=0;
        shadow_player_caster_is_recorded[i]=0;
        shadow_player_caster_light_positions[i*4]=0; shadow_player_caster_light_positions[i*4+1]=0;
        shadow_player_caster_light_positions[i*4+2]=0; shadow_player_caster_light_positions[i*4+3]=0;
        shadow_player_caster_types[i]=-1;
    }
    shadow_get_color(&shadow_frame_start_color);
    if(cutscene_get_id()){
        if(!shadow_color_is_saved_for_cutscene){
            shadow_color_saved_before_cutscene=shadow_frame_start_color;
            shadow_color_is_saved_for_cutscene=1;
        }
    }else if(shadow_color_is_saved_for_cutscene){
        shadow_color_is_saved_for_cutscene=0;
        shadow_frame_start_color=shadow_color_saved_before_cutscene;
    }
    shadow_set_color(shadow_frame_start_color);
    shadow_weapon_spray_is_active=0;
    shadow_last_weapon_caster_id=0;
    map_shadow_reset();
}

int shadow_add_caster(Actor *actor,Definition *def,int initial,__int128 *a,__int128 *b,__int128 *c,int arg)
{
    extern Context_186a80 shadow_state;
    extern signed char shadow_player_caster_is_recorded[];
    extern signed char shadow_weapon_caster_slot_is_taken[];
    extern __int128 shadow_player_caster_light_positions[];
    extern short shadow_player_caster_types[];
    Definition item;
    __int128 x=*a,y=*b,z=*c;
    int one,two,slot,i;
    short type=initial;
    int code=cutscene_get_id();
    shadow_get_stage_and_room(&one,&two);
    if(code) shadow_rules_set_cutscene_light(actor,&type,&x,&y,code,one,two);
    else shadow_rules_set_room_light(actor,&type,&x,&y,code,one,two);
    if(type==6) return 0;
    if(actor->kind==0x100?1:0){
        if((unsigned char)game_data_get_costume()==1 || (unsigned char)game_data_get_costume()==2){
            if(!shadow_state.costume_data_offset) shadow_state.costume_data_offset=shadow_data_get_size((char *)def);
            if(shadow_rules_uses_costume_data(code)) def+=shadow_state.costume_data_offset;
        }
        if(!shadow_player_caster_is_recorded[0]){
            shadow_player_caster_is_recorded[0]=1;
            shadow_player_caster_light_positions[0]=x;
            shadow_player_caster_types[0]=type;
        } else if(!shadow_player_caster_is_recorded[1]){
            shadow_player_caster_is_recorded[1]=1;
            shadow_player_caster_light_positions[1]=x;
            shadow_player_caster_types[1]=type;
        }
    }
    if(((short)actor->kind>>8)==8?1:0){
        shadow_last_weapon_caster_id=actor->kind;
        if(!shadow_weapon_caster_slot_is_taken[0]) shadow_weapon_caster_slot_is_taken[0]=1;
        else if(!shadow_weapon_caster_slot_is_taken[1]) shadow_weapon_caster_slot_is_taken[1]=1;
        else return 0;
    }
    if(shadow_state.counts[8]>=16) return 0;
    item=*def;
    for(slot=0;slot<=16;slot++) if(!shadow_state.items[slot]) break;
    if(slot==16) return 0;
    if(item.count<=0) return 0;
    shadow_state.items[slot]=heap_alloc((void *)shadow_heap, sizeof(Effect));
    shadow_state.items[slot]->elements=heap_alloc((void *)shadow_heap, item.count*sizeof(Element));
    for(i=0;i<item.count;i++) shadow_state.items[slot]->elements[i].used=0;
    ++shadow_state.counts[8];
    shadow_character_init(shadow_state.items[slot],actor,def,type,&x,&y,&z,arg);
    switch(type){
    case 0: ++shadow_state.counts[2]; break;
    case 1: case 2: ++shadow_state.counts[4]; break;
    case 3: ++shadow_state.counts[5]; break;
    case 4: ++shadow_state.counts[7]; break;
    }
    shadow_state.counts[0]=1;
    return 1;
}

int shadow_add_background_caster(unsigned short kindArg, Header *header, int categoryArg, Vector *position, const Vector *rotation, const Vector *scale)
{
    extern Table shadow_state;
    Header copy;
    int i;
    int count;
    Slot **slot;
    Slot *item;
    void *data;

    if (shadow_background_caster_count >= 4)
        return 0;

    {
        int pairs;
        short *dst;
        const volatile short *src;
        dst = (short *)&copy;
        pairs = 4;
        src = (const volatile short *)header;
        do {
            short first = src[0];
            short second = src[1];
            dst[0] = first;
            src += 2;
            dst[1] = second;
            dst += 2;
        } while (--pairs > 0);
    }
    count = copy.f4;
    i = 0;
    if (count <= 0)
        return 0;

    {
        int offset;
        for (offset = 0; i <= 4; ++i, offset += sizeof(Slot *)) {
            Table *entry = (Table *)((unsigned char *)&shadow_state + offset);
            if (entry->slots[0] == 0)
                break;
        }
    }
    if (i == 4)
        return 0;

    item = heap_alloc((void *)shadow_heap, 0x60);
    slot = &shadow_background_casters[i];
    *slot = item;
    data = heap_alloc((void *)shadow_heap, count << 7);
    (*slot)->f54 = data;
    ++shadow_background_caster_count;
    position->v[3] = 1.0f;
    shadow_background_init(*slot, header, (short)kindArg, categoryArg, position, rotation, scale);

    switch ((short)categoryArg) {
    case 0:
        ++shadow_mode_0_background_count;
        break;
    case 3:
        ++shadow_mode_3_background_count;
        break;
    }
    shadow_state.has_casters = 1;
    return 1;
}

int shadow_build_background_packets(void)
{
    extern State shadow_state;
    extern int shadow_camera;
    extern void shadow_get_spot_light(float *,float *,float *);
    extern float shadow_get_level_facing(float *,float *,float *,float *);
    int i,mode,room,stage;
    float vectors[3][4],p[4],value;
    mode=cutscene_get_id();
    shadow_get_spot_light(vectors[0],vectors[1],vectors[2]);
    if(vectors[1][3]<-0.5f && !shadow_rules_has_fixed_light()) return 0;
    for(i=0;i<4;i++){
        if(map_kg2_is_loaded(i)) shadow_add_background_caster(i,(Header *)map_kg2_get_data(i),0,(Vector *)vectors[0],(Vector *)vectors[1],(Vector *)vectors[2]);
        else if(mode==3 && i==1) shadow_add_background_caster(i,(Header *)shadow_cutscene_3_background_model,0,(Vector *)vectors[0],(Vector *)vectors[1],(Vector *)vectors[2]);
    }
    shadow_state.flags[10]=shadow_background_near_cap_default;
    if(!shadow_camera){
        camera_get_position(shadow_camera_position);
        scene_get_view_direction(shadow_camera_direction);
        shadow_camera_view_width=shadow_get_view_width();
        shadow_camera_view_height=shadow_get_view_height();
        shadow_get_view_matrix(shadow_camera_view_matrix);
        shadow_get_screen_matrix(shadow_camera_screen_matrix);
        shadow_get_view_clip_matrix(shadow_camera_view_clip_matrix);
        shadow_get_world_screen_matrix(shadow_camera_world_screen_matrix);
        shadow_get_world_clip_matrix(shadow_camera_world_clip_matrix);
        shadow_get_clip_screen_matrix(shadow_camera_clip_screen_matrix);
        shadow_camera++;
    }
    for(i=0;i<4;i++) if(shadow_state.background_casters[i]) shadow_rules_apply_background(shadow_state.background_casters[i]);
    if(!shadow_state.flags[13] || !shadow_state.flags[0]){
        shadow_state.flags[3]=0;
        shadow_state.flags[6]=0;
        return 0;
    }
    shadow_get_stage_and_room(&stage,&room);
    camera_get_position(p);
    if(shadow_state.flags[0]==1){
        if(shadow_state.flags[3]>0){
            Small *entry;
            for(i=0;i<4;i++) if(shadow_state.background_casters[i]) break;
            entry=shadow_state.background_casters[i];
            value=shadow_get_level_facing(p,entry->a,entry->b,entry->c);
            shadow_packets_init_volume_block(shadow_mode_0_background_block);
            shadow_packets_write_volume_upload(shadow_mode_0_background_block,shadow_state.ranges[1],shadow_volume_vu_program);
            shadow_build_mode_0_backgrounds(value);
        }
        if(shadow_state.flags[6]>0){
            shadow_packets_init_volume_block(shadow_mode_3_background_block);
            shadow_packets_write_volume_upload(shadow_mode_3_background_block,shadow_state.ranges[1],shadow_directional_volume_vu_program);
            shadow_build_mode_3_backgrounds();
        }
        if(shadow_near_cap_is_enabled){
            if(shadow_state.flags[3]>0 && shadow_state.flags[10]==1){
                shadow_packets_init_cap_block(shadow_background_cap_block);
                shadow_packets_write_cap_upload(shadow_background_cap_block,shadow_state.ranges[1],shadow_cap_vu_program);
                shadow_add_background_near_cap(value);
            }else{
                for(i=0;i<4;i++){
                    if(!shadow_state.background_casters[i]) break;
                    shadow_state.background_casters[i]->enabled=0;
                }
            }
        }
    }
    return 1;
}

static inline int special(short type)
{
    if((type>>8)==8) return 1;
    return 0;
}
int shadow_build_character_packets(void)
{
    extern State_187520 shadow_state;
    extern int shadow_camera;
    int i,last,found,room,stage;
    float pos[4];
    cutscene_get_id();
    last=-1;
    found=0;
    for(i=0;;i++){
        if(!shadow_state.character_casters[i]) break;
        if(special(shadow_state.character_casters[i]->type)){
            int j=shadow_find_player_caster(0);
            if(j>=0){
                switch(shadow_state.character_casters[i]->kind){
                case 0: shadow_state.f[2]--; break;
                case 1: case 2: shadow_state.f[4]--; break;
                case 3: shadow_state.f[5]--; break;
                case 4: shadow_state.f[7]--; break;
                }
                shadow_state.character_casters[i]->vectors[0]=shadow_state.character_casters[j]->vectors[0];
                shadow_state.character_casters[i]->vectors[1]=shadow_state.character_casters[j]->vectors[1];
                shadow_state.character_casters[i]->vectors[2]=shadow_state.character_casters[j]->vectors[2];
                shadow_state.character_casters[i]->kind=shadow_state.character_casters[j]->kind;
                switch(shadow_state.character_casters[i]->kind){
                case 0: shadow_state.f[2]++; break;
                case 1: case 2: shadow_state.f[4]++; break;
                case 3: shadow_state.f[5]++; break;
                case 4: shadow_state.f[7]++; break;
                }
            }
        }
    }
    shadow_state.f[11]=shadow_character_near_cap_default;
    if(!shadow_camera){
        camera_get_position(shadow_camera_position);
        scene_get_view_direction(shadow_camera_direction);
        shadow_camera_view_width=shadow_get_view_width();
        shadow_camera_view_height=shadow_get_view_height();
        shadow_get_view_matrix(shadow_camera_view_matrix);
        shadow_get_screen_matrix(shadow_camera_screen_matrix);
        shadow_get_view_clip_matrix(shadow_camera_view_clip_matrix);
        shadow_get_world_screen_matrix(shadow_camera_world_screen_matrix);
        shadow_get_world_clip_matrix(shadow_camera_world_clip_matrix);
        shadow_get_clip_screen_matrix(shadow_camera_clip_screen_matrix);
        shadow_camera++;
    }

    for(i=0;;i++){
        if(!shadow_state.character_casters[i]) break;
        shadow_rules_apply_character(shadow_state.character_casters[i]);
        if(shadow_state.character_casters[i]->type==256) found=1;
        if(special(shadow_state.character_casters[i]->type)) last=i;
    }
    if(last>=0 && !found && shadow_lone_weapon_hide_is_enabled){
        int type=((volatile Entry_187520 *)shadow_state.character_casters[last])->type;
        int id=((volatile Entry_187520 *)shadow_state.character_casters[last])->id;
        shadow_hide_parts_begin(type,id);
        id=((volatile Entry_187520 *)shadow_state.character_casters[last])->id;
        type=(shadow_state.character_casters[last])->type;
        shadow_hide_part(type,id,999);
    }
    if(!shadow_state.f[12] || !shadow_state.f[0]){
        shadow_state.f[2]=0; shadow_state.f[4]=0; shadow_state.f[5]=0; shadow_state.f[7]=0;
        return 0;
    }
    shadow_get_stage_and_room(&stage,&room);
    camera_get_position(pos);
    if(shadow_state.f[0]==1){
        shadow_drop_over_budget_casters();
        if(shadow_state.f[2]>0){
            shadow_packets_init_volume_block(shadow_mode_0_character_block);
            shadow_packets_write_volume_upload(shadow_mode_0_character_block,shadow_state.ranges[1],shadow_volume_vu_program);
            shadow_build_mode_0_characters();
        }
        if(shadow_state.f[7]>0){
            shadow_packets_init_volume_block(shadow_mode_4_character_block);
            shadow_packets_write_volume_upload(shadow_mode_4_character_block,shadow_state.ranges[1],shadow_volume_vu_program);
            shadow_build_mode_4_characters();
        }
        if(shadow_near_cap_is_enabled){
            if((shadow_state.f[2]>0 || shadow_state.f[7]>0) && shadow_state.f[11]==1){
                shadow_packets_init_cap_block(shadow_character_cap_block);
                shadow_packets_write_cap_upload(shadow_character_cap_block,shadow_state.ranges[1],shadow_cap_vu_program);
                shadow_add_character_near_cap();
            }else{
                for(i=0;i<16;i++){
                    if(!shadow_state.character_casters[i]) break;
                    shadow_state.character_casters[i]->enabled=0;
                }
            }
        }
        if(shadow_state.f[4]>0){
            shadow_packets_init_volume_block(shadow_mode_1_2_character_block);
            shadow_packets_write_volume_upload(shadow_mode_1_2_character_block,shadow_state.ranges[1],shadow_directional_volume_vu_program);
            shadow_build_mode_1_2_characters();
        }
        if(shadow_state.f[5]>0){
            shadow_packets_init_volume_block(shadow_mode_3_character_block);
            shadow_packets_write_volume_upload(shadow_mode_3_character_block,shadow_state.ranges[1],shadow_directional_volume_vu_program);
            shadow_build_mode_3_characters();
        }
    }
    shadow_state.expected_packet_bytes=shadow_state.planned_packet_bytes+shadow_state.base_packet_bytes;
    shadow_state.expected_chain_bytes=shadow_state.setup_bytes+(shadow_state.planned_chain_bytes+shadow_state.base_chain_bytes)+16;
    shadow_state.written_packet_bytes=(shadow_state.ranges[0][1]-shadow_state.ranges[0][0])*16;
    shadow_state.written_chain_bytes=(shadow_state.ranges[1][1]-shadow_state.ranges[1][0]+1)*16;
    return 1;
}

int shadow_get_written_packets(void) {
    if (shadow_chain_buffer_alt != shadow_chain_write_position) {
        return shadow_chain_buffer_alt;
    }
    return 0;
}

void shadow_update_draw_values(const void *draw, int actorMode, int lightMode)
{
    extern Scene shadow_state;
    extern float shadow_get_level_facing(const Vector *, const Vector *, const Vector *, const Vector *);
    Matrix render;
    Vector camera, reversedLight, displacement, source, axis, angles;
    Vector offset, options, position, reversedActor;
    Matrix zone;
    Vector calibration;
    int variant, area;
    float sourceHeight;
    int actorVariant, actorArea;
    int specialMode, index, side, lightDone, areaDone, directionalDone;
    float facing;

    specialMode = cutscene_get_id();
    shadow_get_stage_and_room(&variant, &area);
    camera_get_position(&camera);

    if (shadow_state.mode_0_background_count > 0) {
        lightDone = 0;
        for (index = 0; index < 4; ++index) {
            if (shadow_state.background_casters[index]) {
                if (!lightDone) {
                    ++lightDone;
                    facing = shadow_get_level_facing(&camera, &shadow_state.background_casters[index]->position,
                        &shadow_state.background_casters[index]->normal, &shadow_state.background_casters[index]->side);
                    if (facing > 0.0f) {
                        side = 1;
                    } else {
                        side = 0;
                    }
                }
                shadow_packets_set_volume_block(shadow_mode_0_background_block, draw, &render, side, lightMode);
                if (!shadow_state.background_casters[index]->mode) {
                    shadow_background_update(shadow_state.background_casters[index], &shadow_state.background_casters[index]->position);
                }
            }
        }
    }
    if (shadow_near_cap_is_enabled && shadow_state.background_near_cap_enabled) {
        /* The original tests this count twice in a row. */
        if (shadow_state.background_near_cap_enabled) {
            shadow_packets_set_cap_block(shadow_background_cap_block, draw, &render, 0);
        }
    }

    if (shadow_state.mode_3_background_count > 0) {
        directionalDone = 0;
        for (index = 0; index < 4; ++index) {
            if (shadow_state.background_casters[index] && shadow_state.background_casters[index]->mode == 3) {
                if (!directionalDone) {
                    ++directionalDone;
                    sh3_copy_quad(&reversedLight, &shadow_state.background_casters[index]->normal);
                    sh3_vu_scale4(&reversedLight, &reversedLight, -1.0f);
                    sh3_vu_scale4(&shadow_state.background_casters[index]->position, &reversedLight, 10000.0f);
                    sh3_vu_add4(&shadow_state.background_casters[index]->position,
                        &shadow_state.background_casters[index]->position,
                        &shadow_state.background_casters[index]->transform->row[3]);
                    sceVu0DropShadowMatrix(&render, &reversedLight, 0, 0.0f, 0.01f, 0.0f);
                    shadow_packets_set_volume_block(shadow_mode_3_background_block, draw, &render, 0, lightMode);
                }
                shadow_background_update_directional(shadow_state.background_casters[index], &shadow_state.background_casters[index]->position);
            }
        }
    }

    if (shadow_state.mode_0_character_count > 0) {
        shadow_packets_set_volume_block(shadow_mode_0_character_block, draw, &render, 0, actorMode);
        if (shadow_state.character_caster_count > 0) {
            for (index = 0; index < 16; ++index) {
                if (shadow_state.character_casters[index] && shadow_state.character_casters[index]->mode == 0) {
                    facing = shadow_get_level_facing(&camera, &shadow_state.character_casters[index]->position,
                        &shadow_state.character_casters[index]->normal, &shadow_state.character_casters[index]->side);
                    if (shadow_state.character_casters[index]->code == 0x201 && !(shadow_state.character_casters[index]->owner->size <= 1.0f)) {
                        float length, impulse;
                        sh3_vu_sub4(&displacement, &shadow_state.character_casters[index]->owner->position,
                            &shadow_state.character_casters[index]->position);
                        length = sh3_length_xyz(displacement.v);
                        if (length < 2000.0f) {
                            impulse = 533.3333f - 0.26666668f * length;
                            if (!(impulse <= 400.0f)) {
                                impulse = 400.0f;
                            }
                            shadow_state.character_casters[index]->position.v[1] -= impulse;
                            shadow_state.character_casters[index]->active = 0;
                        }
                    }

                    if (shadow_is_caster_between_light_camera((Actor_189050 *)shadow_state.character_casters[index]) == 1) {
                        if (shadow_caster_raise_method == 1) {
                            if (shadow_state.character_casters[index]->active) {
                                if (facing < 0.0f) {
                                    facing = 0.0f;
                                }
                                shadow_state.character_casters[index]->position.v[1] -= 400.0f * facing;
                            }
                        } else {
                            if (shadow_state.character_casters[index]->active) {
                                facing = shadow_get_level_angle_cosine((Vector *)&camera,
                                    (Vector *)&shadow_state.character_casters[index]->position,
                                    (Vector *)&shadow_state.character_casters[index]->owner->position);
                                shadow_state.character_casters[index]->position.v[1] -= 400.0f * facing;
                            }
                        }
                    }
                    shadow_character_update_mode_0(shadow_state.character_casters[index], &shadow_state.character_casters[index]->position);
                }
            }
        }
    }

    if (shadow_state.mode_4_character_count > 0) {
        shadow_packets_set_volume_block(shadow_mode_4_character_block, draw, &render, 0, actorMode);
        if (shadow_state.character_caster_count > 0) {
            for (index = 0; index < 16; ++index) {
                if (shadow_state.character_casters[index] && shadow_state.character_casters[index]->mode == 4) {
                    shadow_character_update_mode_4(shadow_state.character_casters[index], &shadow_state.character_casters[index]->position);
                }
            }
        }
    }
    if (shadow_near_cap_is_enabled && shadow_state.character_near_cap_enabled) {
        shadow_packets_set_cap_block(shadow_character_cap_block, draw, &render, 0);
    }

    if (shadow_state.mode_1_2_character_count > 0) {
        for (index = 0; index < 16; ++index) {
            if (shadow_state.character_casters[index] && (shadow_state.character_casters[index]->code == 0x100 ? 1 : 0)) {
                character_get_ground_info(&source, &axis, &sourceHeight, shadow_state.character_casters[index]->code,
                    shadow_state.character_casters[index]->variant);
                source.v[1] = 100.0f + sourceHeight;
                axis.v[1] = -1.0f;
                axis.v[0] = 0.0f;
                axis.v[2] = 0.0f;
                shadow_make_draw_plane((float (*)[4])&angles, (float (*)[4])&source, (float (*)[4])&axis);
                if (shadow_state.character_casters[index]->code == 0x100 ? 1 : 0) {
                    offset.v[1] = source.v[1] - 10000.0f;
                    offset.v[3] = 0.0f;
                    offset.v[2] = 0.0f;
                    offset.v[0] = 0.0f;
                    sh3_transfer_quad(&offset, &shadow_player_overhead_light_vector);
                } else if (((short)shadow_state.character_casters[index]->code >> 8) == 8 ? 1 : 0) {
                    sh3_transfer_quad(&shadow_player_overhead_light_vector, &offset);
                }

                sh3_copy_quad(&options, &offset);
                sceVu0DropShadowMatrix(&render, &options, 0, angles.v[0], angles.v[1], angles.v[2]);
                shadow_packets_set_volume_block(shadow_mode_1_2_character_block, draw, &render, 0, actorMode);
                shadow_character_update_directional(shadow_state.character_casters[index], &offset);
                break;
            }
        }

        for (index = 0; index < 16; ++index) {
            if (shadow_state.character_casters[index] && (((short)shadow_state.character_casters[index]->code >> 8) == 8 ? 1 : 0)) {
                shadow_character_update_directional(shadow_state.character_casters[index], &offset);
                break;
            }
        }
    }

    if (shadow_state.mode_3_character_count > 0) {
        areaDone = 0;
        for (index = 0; index < 16; ++index) {
            if (shadow_state.character_casters[index] && shadow_state.character_casters[index]->mode == 3) {
                if (!areaDone) {
                    shadow_get_stage_and_room(&actorVariant, &actorArea);
                    ++areaDone;
                    sh3_copy_quad(&reversedActor, &shadow_state.character_casters[index]->normal);
                    sh3_vu_scale4(&reversedActor, &reversedActor, -1.0f);
                    if (specialMode) {
                        sceVu0DropShadowMatrix(&render, &reversedActor, 0, 0.0f, 100.0f, 0.0f);
                    } else {
                        character_get_position(&calibration, shadow_state.character_casters[index]->code,
                            shadow_state.character_casters[index]->variant);
                        sceVu0DropShadowMatrix(&render, &reversedActor, 0, 0.0f,
                            1.0f / calibration.v[1], 0.0f);
                    }
                    character_get_joint_matrix(&zone, (short)shadow_state.character_casters[index]->code,
                        (short)shadow_state.character_casters[index]->variant, 0);
                    sh3_scale_xyzw(&reversedActor, &position, 10000.0f);
                    sh3_vec_add(&position, &zone.row[3], &position);
                    shadow_packets_set_volume_block(shadow_mode_3_character_block, draw, &render, 0, actorMode);
                }
                sh3_copy_quad(&shadow_state.character_casters[index]->position, &position);
                shadow_character_update_directional(shadow_state.character_casters[index], &shadow_state.character_casters[index]->position);
            }
        }
    }

    shadow_clear_part_lists();
    shadow_clear_background_moves();
}

void shadow_drop_over_budget_casters(void)
{
    extern State_188570 shadow_state;
    int i,x,y;
    Cost cost;
    shadow_state.base_packet_bytes=(shadow_state.packet_write_position-shadow_state.a)*16;
    shadow_state.base_chain_bytes=(shadow_state.chain_write_position-shadow_state.c)*16-shadow_state.setup_bytes;
    x=shadow_state.base_packet_bytes;
    y=shadow_state.base_chain_bytes;
    for(i=0;i<16;i++){
        if(!shadow_state.character_casters[i]) break;
        cost=*shadow_state.character_casters[i]->cost;
        if(shadow_state.character_casters[i]->special==1){
            if(x+cost.amount[0]+500>=0x257f0 || y+cost.amount[3]+440>=0x4ff0){
                shadow_state.character_casters[i]->enabled=0;
                continue;
            }
            x+=cost.amount[0];
            if(shadow_state.character_casters[i]->doubled==1) y+=cost.amount[3]*2;
            else y+=cost.amount[3];
        }else if(shadow_has_earlier_built_caster(shadow_state.character_casters[i]->type,i)){
            if(x+cost.amount[6]>=0x257f0 || y+cost.amount[7]>=0x4ff0){
                shadow_state.character_casters[i]->enabled=0;
                continue;
            }
            x+=cost.amount[6];
            if(shadow_state.character_casters[i]->doubled==1) y+=cost.amount[7]*2;
            else y+=cost.amount[7];
        }else{
            if(x+cost.amount[4]>=0x257f0 || y+cost.amount[5]>=0x4ff0){
                shadow_state.character_casters[i]->enabled=0;
                continue;
            }
            x+=cost.amount[4]; y+=cost.amount[5];
        }
    }
    shadow_state.planned_packet_bytes=x-shadow_state.base_packet_bytes;
    shadow_state.planned_chain_bytes=y-shadow_state.base_chain_bytes;
}

void shadow_build_one_character_caster(int a0) {
    extern char shadow_packet_buffer;
    extern char shadow_chain_buffer;
    Obj **slot;
    int idx;

    slot = &shadow_character_casters[a0];
    if ((*slot)->f1E == 1) {
        shadow_character_build_packets(*slot, &shadow_packet_buffer);
        shadow_character_build_call_chain(*slot, &shadow_chain_buffer);
        return;
    }
    idx = shadow_find_built_caster((*slot)->sub->f0c);
    if (idx < 0) {
        shadow_character_build_split_packets(*slot, &shadow_packet_buffer);
    } else {
        shadow_character_build_shared_setup(*slot, &shadow_packet_buffer);
        shadow_share_part_packets(*slot, shadow_character_casters[idx]);
    }
    shadow_character_build_split_call_chain(*slot, &shadow_chain_buffer);
}

void shadow_build_mode_0_characters(void) {
    extern Table shadow_state;
    int i;
    if (shadow_character_caster_count > 0) {
        for (i = 0; i < 16; i++) {
            Obj *it = shadow_state.character_casters[i];
            if (it != 0 && it->f9 == 1 && it->f41 == 0) {
                shadow_build_one_character_caster(i);
            }
        }
    }
}

void shadow_build_mode_0_backgrounds(float arg0) {
    extern Table2 shadow_state;
    extern int shadow_packet_buffer;
    extern int shadow_chain_buffer;
    int i;
    for (i = 0; i < 4; i++) {
        Item2 *it = shadow_state.background_casters[i];
        if (it != 0 && it->f1e == 0) {
            shadow_background_build_packets(it, &shadow_packet_buffer, arg0);
            shadow_background_build_call_chain(shadow_state.background_casters[i], &shadow_chain_buffer);
        }
    }
}

void shadow_build_mode_4_characters(void) {
    extern Table shadow_state;
    int i;
    if (shadow_character_caster_count > 0) {
        for (i = 0; i < 16; i++) {
            Obj *it = shadow_state.character_casters[i];
            if (it != 0 && it->f9 == 1 && it->f41 == 4) {
                shadow_build_one_character_caster(i);
            }
        }
    }
}

void shadow_build_mode_1_2_characters(void)
{
    extern Table shadow_state;
    int i;
    int offset;
    if (shadow_character_caster_count <= 0)
        return;
    i = 0;
    offset = 0;
    do {
        Table *entry = (Table *)((unsigned char *)&shadow_state + offset);
        Obj *item = entry->character_casters[0];
        if (item != 0 && item->f9 == 1) {
            int type = item->f41;
            if (type == 1 || type == 2) {
                int shouldUpdate = item->f4 == 0x100 ? 1 : 0;
                if (shouldUpdate && type == 2)
                    shadow_hide_player_parts_mode_2();
                shadow_build_one_character_caster(i);
            }
        }
        ++i;
        offset += sizeof(Obj *);
    } while (i < 16);
}

void shadow_build_mode_3_characters(void) {
    extern Table shadow_state;
    extern char shadow_packet_buffer[];
    extern char shadow_chain_buffer[];
    int i;
    int offset;
    if (shadow_character_caster_count <= 0) {
        return;
    }
    i = 0;
    offset = 0;
    do {
        Table *entry = (Table *)((unsigned char *)&shadow_state + offset);
        Obj **slot = &entry->character_casters[0];
        Obj *p = *slot;
        if (p == 0 || p->f9 != 1 || p->f41 != 3) {
            goto next;
        }
        if (shadow_mode_3_build_method == 1) {
            shadow_build_one_character_caster(i);
        }
        if (shadow_mode_3_build_method == 2) {
            if ((*slot)->f1E == 1) {
                shadow_character_build_packets(*slot, shadow_packet_buffer);
                shadow_character_build_call_chain(*slot, shadow_chain_buffer);
            } else {
                int s3 = shadow_find_earlier_caster((*slot)->sub->f0c, i);
                if (s3 < 0) {
                    shadow_character_build_split_packets(*slot, shadow_packet_buffer);
                } else {
                    shadow_character_build_shared_setup(*slot, shadow_packet_buffer);
                    shadow_share_part_packets(*slot, shadow_state.character_casters[s3]);
                }
                shadow_character_build_split_call_chain(*slot, shadow_chain_buffer);
            }
        }
        if (shadow_mode_3_build_method == 3) {
            shadow_character_build_packets_from_data(*slot, shadow_packet_buffer, (void *)((*slot)->fc0));
            shadow_character_build_plain_call_chain(*slot, shadow_chain_buffer);
        }
    next:
        ++i;
        offset += sizeof(Obj *);
    } while (i < 16);
}

void shadow_build_mode_3_backgrounds(void) {
    extern Table2 shadow_state;
    extern int shadow_packet_buffer;
    extern int shadow_chain_buffer;
    int i;
    for (i = 0; i < 4; i++) {
        Item2 *it = shadow_state.background_casters[i];
        if (it != 0 && it->f1e == 3) {
            shadow_background_build_packets_dir(it, &shadow_packet_buffer);
            shadow_background_build_call_chain(shadow_state.background_casters[i], &shadow_chain_buffer);
        }
    }
}

void shadow_add_background_near_cap(float unused1) {
    extern Table2 shadow_state;
    extern int shadow_chain_buffer;
    int i;
    for (i = 0; i < 4; i++) {
        Item2 *it = shadow_state.background_casters[i];
        if (it != 0 && it->f18 == 1 && it->f14 == 1 && shadow_is_mode_0(it->f1e) != 0) {
            shadow_background_build_call_chain(shadow_state.background_casters[i], &shadow_chain_buffer);
        }
    }
}

void shadow_add_character_near_cap(void) {
    extern Table shadow_state;
    extern char shadow_chain_buffer[];
    int i;

    if (shadow_state.character_caster_count <= 0) {
        return;
    }
    for (i = 0; i < 16; i++) {
        if (shadow_state.character_casters[i] != 0 && shadow_state.character_casters[i]->f9 == 1 && shadow_state.character_casters[i]->f18 == 1) {
            if (shadow_is_mode_0(shadow_state.character_casters[i]->f41) != 0 || shadow_is_mode_4(shadow_state.character_casters[i]->f41) != 0) {
                if (shadow_state.character_casters[i]->f1E == 1) {
                    shadow_character_build_call_chain(shadow_state.character_casters[i], shadow_chain_buffer);
                } else {
                    shadow_character_build_split_call_chain(shadow_state.character_casters[i], shadow_chain_buffer);
                }
            }
        }
    }
}

/* The first two vectors are quadword aligned. */
float shadow_get_level_facing(const Vector *first, const Vector *origin, const Vector *direction, const Vector *unused4)
{
    Vector storage;
    Vector *projected;
    sh3_vu_sub4(projected = &storage, first, origin);
    storage.v[3] = 0.0f;
    storage.v[1] = 0.0f;
    sh3_vu_normalize3(projected, projected);
    return sh3_fpu_dot3(projected->v, direction->v);
}

/* Both directions in the horizontal plane are measured from the same origin. */
float shadow_get_level_angle_cosine(const Vector *first, const Vector *origin, const Vector *second)
{
    Vector firstStorage, secondStorage;
    Vector *left, *right;

    sh3_vu_sub4(left = &firstStorage, first, origin);
    sh3_vu_sub4(right = &secondStorage, second, origin);
    secondStorage.v[3] = 0.0f;
    firstStorage.v[3] = 0.0f;
    secondStorage.v[1] = 0.0f;
    firstStorage.v[1] = 0.0f;
    sh3_vu_normalize3(left, left);
    sh3_vu_normalize3(right, right);
    return sh3_fpu_dot3(left->v, right->v);
}

static inline int isPrimary(unsigned short kind)
{
    if (kind == 0x100)
        return 1;
noMatch:
    return 0;
}
static inline int isSecondary(short kind)
{
    if ((kind >> 8) == 8)
        return 1;
noMatch:
    return 0;
}
int shadow_is_caster_between_light_camera(const Actor_189050 *actor)
{
    extern void shadow_get_spot_light(Vector_189050 *, Vector_189050 *, Vector_189050 *);
    Vector_189050 basis, camera, up, first, second, third, position, reference;
    Vector_189050 *thirdVector;
    float zero, alignment;
    int result;

    if (isPrimary(actor->kind))
        goto noMatch;
    if (isSecondary(actor->kind))
        goto noMatch;
    sh3_transfer_quad(&actor->body->position, &position);
    shadow_get_spot_light(&basis, &camera, &up);
    camera_get_position(&reference);
    position[1] = 0.0f;
    basis[1] = 0.0f;
    reference[1] = 0.0f;

    sh3_vec_direction(&basis, &position, &first);
    sh3_vu_normalize3(&first, &first);
    sh3_vec_sub(&position, &reference, &second);
    sh3_vu_normalize3(&second, &second);
    alignment = sh3_fpu_dot3(first, second);
    thirdVector = &third;
    if (!(alignment < (zero = 0.0f)))
        goto noMatch;
    sh3_vec_sub(&reference, &basis, thirdVector);
    sh3_vu_normalize3(thirdVector, thirdVector);
    if (sh3_fpu_dot3(first, *thirdVector) <= zero)
        goto noMatch;
    result = 1;
    goto done;
noMatch:
    result = 0;
done:
    return result;
}

Packet *shadow_build_special_area_frame(void)
{
    extern State_189200 shadow_state;
    extern int shadow_camera;
    Vector light,a=shadow_area_caster_light_position,b=shadow_area_caster_light_direction,c;
    int stage,room,i;
    float unused;
    Actor *p;
    for(p=character_get_first();p;p=p->next){
        if(p->flags&8){
            void **record=p->model_record?p->model_record:0;
            if(record && record[10]) shadow_add_caster(p,record[10],3,(__int128 *)&a,(__int128 *)&b,(__int128 *)&c,0);
        }
    }
    camera_get_position(shadow_camera_position);
    scene_get_view_direction(shadow_camera_direction);
    shadow_camera_view_width=scene_get_view_width();
    shadow_camera_view_height=scene_get_view_height();
    scene_get_view_matrix(shadow_camera_view_matrix);
    scene_get_screen_matrix(shadow_camera_screen_matrix);
    scene_get_view_clip_matrix(shadow_camera_view_clip_matrix);
    scene_get_world_screen_matrix(shadow_camera_world_screen_matrix);
    scene_get_world_clip_matrix(shadow_camera_world_clip_matrix);
    scene_get_clip_screen_matrix(shadow_camera_clip_screen_matrix);
    cutscene_get_id();
    shadow_get_stage_and_room(&stage,&room);
    if(!shadow_state.flags[0]) return 0;
    shadow_rules_get_area_params(unused,unused,&light,stage,room);
    if(shadow_state.flags[0]==1){
        shadow_buffer_rewind((unsigned char *)shadow_state.packet_buffer);
        shadow_buffer_rewind((unsigned char *)shadow_state.chain_buffer);
        shadow_packets_init_area_block(shadow_area_block,&light);
        shadow_state.chain_buffer[1]->w[0]=0x10000005;
        shadow_state.chain_buffer[1]->w[1]=0;
        shadow_state.chain_buffer[1]->w[2]=0x11000000;
        shadow_state.chain_buffer[1]->w[3]=0x50000005;
        shadow_state.chain_buffer[1]++;
        shadow_state.chain_buffer[1]->w[3]=0;
        shadow_state.chain_buffer[1]->w[2]=14;
        shadow_state.chain_buffer[1]->w[1]=0x10000000;
        shadow_state.chain_buffer[1]->w[0]=0x8004;
        shadow_state.chain_buffer[1]++;
        shadow_state.chain_buffer[1]->d[1]=0x4e;
        shadow_state.chain_buffer[1]->d[0]=0x10a0001c0ULL;
        shadow_state.chain_buffer[1]++;
        shadow_state.chain_buffer[1]->d[1]=0x42;
        shadow_state.chain_buffer[1]->d[0]=0x44ULL;
        shadow_state.chain_buffer[1]++;
        shadow_state.chain_buffer[1]->d[1]=0x4a;
        shadow_state.chain_buffer[1]->d[0]=0x1ULL;
        shadow_state.chain_buffer[1]++;
        shadow_state.chain_buffer[1]->d[1]=0x47;
        shadow_state.chain_buffer[1]->d[0]=0x5400fULL;
        shadow_state.chain_buffer[1]++;
        shadow_packets_write_area_upload(shadow_area_block,shadow_state.chain_buffer,shadow_area_vu_program);
        shadow_drop_over_budget_casters();
        if(shadow_state.flags[8]>0){
            for(i=0;i<16;i++){
                if(shadow_state.character_casters[i] && shadow_state.character_casters[i]->enabled==1) shadow_character_build_area_packets(shadow_state.character_casters[i],shadow_state.packet_buffer,shadow_state.character_casters[i]->cost);
            }
        }
        if(shadow_state.flags[8]>0){
            for(i=0;i<16;i++){
                if(shadow_state.character_casters[i] && shadow_state.character_casters[i]->enabled==1) shadow_character_build_plain_call_chain(shadow_state.character_casters[i],shadow_state.chain_buffer);
            }
        }
        shadow_state.chain_buffer[1]->w[0]=0x10000004;
        shadow_state.chain_buffer[1]->w[1]=0;
        shadow_state.chain_buffer[1]->w[2]=0x11000000;
        shadow_state.chain_buffer[1]->w[3]=0x50000004;
        shadow_state.chain_buffer[1]++;
        shadow_state.chain_buffer[1]->w[3]=0;
        shadow_state.chain_buffer[1]->w[2]=14;
        shadow_state.chain_buffer[1]->w[1]=0x10000000;
        shadow_state.chain_buffer[1]->w[0]=0x8003;
        shadow_state.chain_buffer[1]++;
        shadow_state.chain_buffer[1]->d[1]=0x4e;
        shadow_state.chain_buffer[1]->d[0]=0x3a0001c0ULL;
        shadow_state.chain_buffer[1]++;
        shadow_state.chain_buffer[1]->d[1]=0x4a;
        shadow_state.chain_buffer[1]->d[0]=0x0ULL;
        shadow_state.chain_buffer[1]++;
        shadow_state.chain_buffer[1]->d[1]=0x47;
        shadow_state.chain_buffer[1]->d[0]=0x50003ULL;
        shadow_state.chain_buffer[1]++;
        shadow_state.chain_buffer[1]->w[0]=0x70000000;
        shadow_state.chain_buffer[1]->w[1]=0;
        shadow_state.chain_buffer[1]->d[1]=0;
        shadow_state.chain_buffer[1]++;
        shadow_state.flags[0]=0;
    }
    shadow_update_special_area_casters(&shadow_camera,stage,room);
    return shadow_state.chain_buffer[0];
}

void shadow_update_special_area_casters(const void *context, int mode, int unused3)
{
    extern Context shadow_state;
    extern void sceVu0DropShadowMatrix(float, float, float, Matrix_1897d0 *, const Vec4 *, int);
    Vec4 angles __attribute__((aligned(16)));
    Vec4 source __attribute__((aligned(16)));
    Vec4 direction __attribute__((aligned(16)));
    Vec4 origin __attribute__((aligned(16)));
    Vec4 savedControls __attribute__((aligned(16)));
    Vec4 savedAngles __attribute__((aligned(16)));
    Matrix_1897d0 savedTransform __attribute__((aligned(16)));
    Vec4 controls __attribute__((aligned(16)));
    float height;
    float alpha, savedAlpha;
    int i, offset;

    controls = shadow_area_projection_light_position;
    if (mode != 12) {
        controls.x = 0.0f;
        controls.z = 0.0f;
    }
    cutscene_get_id();
    shadow_packets_set_area_matrices(shadow_area_block, context);
    if (shadow_character_caster_count > 0) {

    /* Group-eight items use the earlier 0x100 item's matrix and opacity. */
    i = 0;
    offset = 0;
    do {
        Item_1897d0 *volatile *slot = (Item_1897d0 *volatile *)((char *)&shadow_state + offset + 0x2c);
        Item_1897d0 *item = *slot;
        if (item) {
            unsigned short code = item->code;
            int groupEight = (((short)code >> 8) == 8) ? 1 : 0;
            if (!groupEight) {
                float level, x, z, one, zero, range;
                int selected;
                character_get_ground_info(&source, &direction, &height, code, item->flags);
                source.y = height - 10.0f;
                shadow_make_caster_plane((float (*)[4])&angles, (float (*)[4])&source, (float (*)[4])&direction);
                camera_get_position(&origin);
                sh3_vec_direction(&source, &origin, &direction);
                one = 1.0f;
                zero = 0.0f;
                z = direction.z;
                direction.y = zero;
                x = direction.x;
                range = shadow_area_fade_distance;
                z = x * x + z * z;
                level = sh3_unary_sqrt(z);
                alpha = one - level / range;
                if (alpha < zero)
                    alpha = zero;
                else if (!(alpha <= one))
                    alpha = one;
                item = *slot;
                selected = item->code == 0x100 ? 1 : 0;
                if (selected)
                    savedAlpha = alpha;
                sceVu0DropShadowMatrix(angles.x, angles.y, angles.z, &item->transform, &controls, 0);
                shadow_character_update_area(*slot, &controls, alpha);
                item = *slot;
                selected = item->code == 0x100 ? 1 : 0;
                if (selected) {
                    sh3_store_matrix4(&item->transform, &savedTransform);
                    sh3_transfer_quad(&controls, &savedControls);
                    sh3_transfer_quad(&angles, &savedAngles);
                }
            }
        }
        ++i;
        offset += 4;
    } while (i < 16);

    offset = 0;
    i = 0;
    do {
        Item_1897d0 *item = *(Item_1897d0 *volatile *)((char *)&shadow_state + i + 0x2c);
        if (item) {
            Item_1897d0 *volatile *slot = (Item_1897d0 *volatile *)((char *)&shadow_state + i + 0x2c);
            short code = item->code;
            int groupEight = (code >> 8) == 8 ? 1 : 0;
            if (groupEight) {
                sh3_copy_matrix4(&item->transform, &savedTransform);
                shadow_character_update_area(*slot, &controls, savedAlpha);
            }
        }
        ++offset;
        i += 4;
        } while (offset < 16);
    }
}

void shadow_make_draw_plane(Vector_189050 *out, Vector_189050 *axis, const Vector_189050 *direction)
{
    Vector_189050 unit;
    float xProduct, yProduct, denominator;
    sh3_vu_normalize3(&unit, direction);

    if (0.0f == (*axis)[0] && 0.0f == (*axis)[1] && 0.0f == (*axis)[2])
        (*axis)[1] = -10.0f;
    if (0.0f == unit[0] && 0.0f == unit[1] && 0.0f == unit[2])
        unit[1] = -1.0f;

    xProduct = unit[0] * (*axis)[0];
    yProduct = unit[1] * (*axis)[1];
    denominator = (xProduct + yProduct) + unit[2] * (*axis)[2];
    if (0.0f != denominator) {
        (*out)[0] = unit[0] / denominator;
        (*out)[1] = unit[1] / denominator;
        (*out)[2] = unit[2] / denominator;
    } else {
        (*out)[0] = 0.0f;
        (*out)[1] = -1.0f;
        (*out)[2] = 0.0f;
    }
}

void shadow_make_caster_plane(Vector_189050 *out, Vector_189050 *axis, const Vector_189050 *direction)
{
    Vector_189050 unit;
    float xProduct, yProduct, denominator;
    sh3_vu_normalize3(&unit, direction);

    if (0.0f == (*axis)[0] && 0.0f == (*axis)[1] && 0.0f == (*axis)[2])
        (*axis)[1] = -10.0f;
    if (0.0f == unit[0] && 0.0f == unit[1] && 0.0f == unit[2])
        unit[1] = -1.0f;

    xProduct = unit[0] * (*axis)[0];
    yProduct = unit[1] * (*axis)[1];
    denominator = (xProduct + yProduct) + unit[2] * (*axis)[2];
    if (0.0f != denominator) {
        (*out)[0] = unit[0] / denominator;
        (*out)[1] = unit[1] / denominator;
        (*out)[2] = unit[2] / denominator;
    } else {
        (*out)[0] = 0.0f;
        (*out)[1] = -1.0f;
        (*out)[2] = 0.0f;
    }
}

 void shadow_clear_part_lists(void) {
    extern Group shadow_hidden_part_lists[4];
    extern Index shadow_hidden_background_parts[4];
    extern Group shadow_moved_joint_lists[4]; int i; for (i = 0; i < 4; i++) { int j; shadow_hidden_part_lists[i].count = 0; shadow_hidden_part_lists[i].current = -1; for (j = 0; j < 22; j++) shadow_hidden_part_lists[i].entries[j] = -1; } for (i = 0; i < 4; i++) { int j; shadow_hidden_background_parts[i].current = -1; for (j = 0; j < 32; j++) shadow_hidden_background_parts[i].entries[j] = -1; } for (i = 0; i < 4; i++) { int j; shadow_moved_joint_lists[i].count = 0; shadow_moved_joint_lists[i].current = -1; for (j = 0; j < 22; j++) shadow_moved_joint_lists[i].entries[j] = -1; } }

int shadow_background_hide_begin(short id)
{
    extern Index shadow_hidden_background_parts[];
    int i;
    for(i=0;i<4;++i){
        if (shadow_hidden_background_parts[i].current==id) return 1;
        if (shadow_hidden_background_parts[i].current==-1) break;
    }
    if (i>4) return 0;
    {
        shadow_hidden_background_parts[i].current=id;
        shadow_hidden_background_parts[i].entries[0]=-1;
    }
    return 1;
}

int shadow_background_hide_part(short id, short value)
{
    extern Index shadow_hidden_background_parts[4];
    int row;
    int index;

    for (row = 0; row < 4; ++row) {
        if (id == shadow_hidden_background_parts[row].current)
            break;
    }

    for (index = 0; index < 32; ++index) {
        if (value == shadow_hidden_background_parts[row].entries[index])
            return 1;
        if (shadow_hidden_background_parts[row].entries[index] == -1)
            break;
    }

    shadow_hidden_background_parts[row].entries[index] = value;
    if (index < 31)
        shadow_hidden_background_parts[row].entries[index + 1] = -1;
    return 1;
}

int shadow_hide_parts_begin(unsigned short id,short key)
{
    extern Record2 shadow_hidden_part_lists[];
    int i;
    for (i=0;i<4;i++) {
        if (shadow_hidden_part_lists[i].id==id && shadow_hidden_part_lists[i].key==key) return 1;
        if (shadow_hidden_part_lists[i].id==0 || shadow_hidden_part_lists[i].key==-1) break;
    }
    /* The original writes the fifth slot when all four searchable slots are occupied. */
    if (i>4) return 0;
    shadow_hidden_part_lists[i].id=id;
    shadow_hidden_part_lists[i].key=key;
    shadow_hidden_part_lists[i].values[0]=-1;
    return 1;
}

int shadow_hide_part(unsigned short id,short key,short value)
{
    extern Record2 shadow_hidden_part_lists[];
    int i,k;
    for (i=0;i<4;i++) {
        if (shadow_hidden_part_lists[i].id==id && shadow_hidden_part_lists[i].key==key) break;
    }
    if (i>=4) return 0;
    for (k=0;k<22;k++) {
        if (shadow_hidden_part_lists[i].values[k]==value) return 1;
        if (shadow_hidden_part_lists[i].values[k]==-1) break;
    }
    if (k>=22) return 0;
    shadow_hidden_part_lists[i].values[k]=value;
    if (k<21) shadow_hidden_part_lists[i].values[k+1]=-1;
    return 1;
}

int shadow_background_move_begin(short id)
{
    extern Pair shadow_moved_background_parts[];
    int i;
    for(i=0;i<4;++i){
        if (shadow_moved_background_parts[i].current==id) return 1;
        if (shadow_moved_background_parts[i].current==-1) break;
    }
    if (i>4) return 0;
    {
        shadow_moved_background_parts[i].current=id;
        shadow_moved_background_parts[i].keys[0]=-1;
        shadow_moved_background_parts[i].second[0]=-1;
    }
    return 1;
}

int shadow_background_move_part(short id, short key, short value)
{
    extern Pair shadow_moved_background_parts[];
    int row;
    int slot;
    for (row = 0; row < 4; ++row) {
        if (id == shadow_moved_background_parts[row].current)
            break;
    }
    for (slot = 0; slot < 16; ++slot) {
        if (key == shadow_moved_background_parts[row].keys[slot])
            return 1;
        if (shadow_moved_background_parts[row].keys[slot] == -1)
            break;
    }
    shadow_moved_background_parts[row].keys[slot] = key;
    shadow_moved_background_parts[row].second[slot] = value;
    if (slot < 15) {
        shadow_moved_background_parts[row].keys[slot + 1] = -1;
        shadow_moved_background_parts[row].second[slot + 1] = -1;
    }
}

void shadow_clear_background_moves(void) {
    extern Pair shadow_moved_background_parts[4];
    int i, j;
    for (i = 0; i < 4; i++) {
        shadow_moved_background_parts[i].current = -1;
        for (j = 0; j < 16; j++) {
            shadow_moved_background_parts[i].keys[j] = -1;
            shadow_moved_background_parts[i].second[j] = -1;
        }
    }
}

int shadow_offset_joints_begin(unsigned short id,short key)
{
    extern Record2 shadow_moved_joint_lists[];
    int i;
    for(i=0;i<4;++i) {
        if(shadow_moved_joint_lists[i].id==id && shadow_moved_joint_lists[i].key==key) return 0;
        if(shadow_moved_joint_lists[i].id==0 || shadow_moved_joint_lists[i].key==-1) break;
    }
    if(i>1) return 0;
    {
        shadow_moved_joint_lists[i].id=id;
        shadow_moved_joint_lists[i].key=key;
        shadow_moved_joint_lists[i].values[0]=-1;
    }
    return 1;
}

int shadow_offset_joint(unsigned short id,short key,short value)
{
    extern Record2 shadow_moved_joint_lists[];
    int i,k;
    for (i=0;i<4;i++) {
        if (shadow_moved_joint_lists[i].id==id && shadow_moved_joint_lists[i].key==key) break;
    }
    if (i>=4) return 0;
    for (k=0;k<22;k++) {
        if (shadow_moved_joint_lists[i].values[k]==-1) break;
    }
    if (k>=22) return 0;
    shadow_moved_joint_lists[i].values[k]=value;
    if (k<21) shadow_moved_joint_lists[i].values[k+1]=-1;
    return 1;
}

void shadow_hide_player_parts_mode_2(void)
{
    shadow_hide_parts_begin(0x100,0);
    shadow_hide_part(0x100,0,0x6);
    shadow_hide_part(0x100,0,0x9);
    shadow_hide_part(0x100,0,0x12);
}

int shadow_find_player_caster(int a0) {
    extern G18a6d0 shadow_state;
    int count = 0;
    int i;
    for (i = 0; i < 16; i++) {
        I18a6d0 *p = shadow_state.character_casters[i];
        if (p != 0 && p->f4 == 0x100) {
            if (a0 == count) {
                break;
            }
            count++;
        }
    }
    if (count <= 2)
        goto count_ok;
    return -1;

count_ok:
    if (i < 16)
        return i;
    return -1;
}

/* Field types and callback signatures are inferred from register use. */

void shadow_buffer_init(void **object0, void *arg1)
{
    object0[0] = arg1;
    object0[1] = arg1;
}

/* Field types and callback signatures are inferred from register use. */

void shadow_buffer_rewind(unsigned char * object0)
{
    int value0;

    value0 = *(int *)(object0);
    *(int *)(object0 + 4) = value0;
}

#define true 1
#define false 0
void shadow_stats_reset_setup(s32 *a0) {
    a0[0x8c / 4] = 0;
    a0[0x90 / 4] = 0;
    a0[0x94 / 4] = 0;
    a0[0x98 / 4] = 0;
    a0[0x9c / 4] = 0;
}
#undef true
#undef false

void shadow_stats_add_setup(unsigned int x) { shadow_setup_bytes+=x; }

int shadow_find_earlier_caster(short id,int count)
{
    extern Registry shadow_state;
    int i;
    for(i=0;i<count;i++){
        Scene_18a7b0 *s=shadow_state.character_casters[i];
        if(!s) return -1;
        if(s->scene==id) return i;
    }
    return -1;
}

int shadow_find_built_caster(short id)
{
    extern Registry shadow_state;
    int i,offset;
    for(i=0,offset=0;i<16;++i,offset+=4){
        Scene_18a7b0 *s=((Registry *)((char *)&shadow_state+offset))->character_casters[0];
        if(!s) return -1;
        if(s->scene==id && s->active==1) return i;
    }
    return -1;
}

int shadow_has_earlier_built_caster(short id,int count)
{
    extern Registry shadow_state;
    int i,offset;
    i=0;
    if (i<count) {
        offset=0;
        do {
        Scene_18a7b0 *s=((Registry *)((char *)&shadow_state+offset))->character_casters[0];
        if(!s) return 0;
        if(s->scene==id && s->ready==1) return 1;
            ++i;
            offset+=4;
        } while(i<count);
    }
    return 0;
}

void shadow_share_part_packets(Obj *dst, Obj *src) {
    int i;

    for (i = 0; i < src->count; i++) {
        dst->entries[i].f70 = src->entries[i].f70;
        dst->entries[i].f64 = src->entries[i].f64;
    }
    if (shadow_share_check_is_enabled != 0 && shadow_share_check_expected_entry_word != dst->entries[0].f64) {
        debug_printf(&shadow_share_mismatch_text);
    }
}

int shadow_data_get_size(char *a0) {
    char *p = a0;
    S8 s = *(S8 *)p;
    p += 0x10;
    while (s.x[2] != 0) {
        H16 h = *(H16 *)p;
        p += 0x60;
        while (h.s[1] != 0) {
            S8 g = *(S8 *)p;
            p += g.x[3] * 0x10;
            h.s[1]--;
        }
        s.x[2]--;
    }
    return (p - a0) / 16;
}

void shadow_data_store_packet_sizes(short *out)
{
    Result a, b;
    shadow_data_get_direct_sizes((char *)out, &a.word, &b.word);
    out[0] = a.half[0];
    out[3] = b.half[0];
    shadow_data_get_first_copy_sizes((char *)out, &a.word, &b.word);
    out[4] = a.half[0];
    out[5] = b.half[0];
    shadow_data_get_reuse_sizes((S8 *)out, &a.word, &b.word);
    out[6] = a.half[0];
    out[7] = b.half[0];
}

void shadow_data_get_direct_sizes(char *a0, int *a1, int *a2) {
    int a3 = 0;
    int t0 = 0;
    S8 s;
    *a1 = 0;
    *a2 = 0;
    t0++;
    s = *(S8 *)a0;
    a0 += 0x10;
    a3 += s.x[2];
    t0 += s.x[2];
    while (s.x[2] != 0) {
        H16 h = *(H16 *)a0;
        a0 += 0x60;
        a3 += h.s[1] * 2 + 3;
        while (h.s[1] != 0) {
            S8 g = *(S8 *)a0;
            a0 += g.x[3] * 0x10;
            h.s[1]--;
        }
        s.x[2]--;
    }
    *a1 = a3 << 4;
    *a2 = t0 << 4;
}

void shadow_data_get_first_copy_sizes(char *a0, int *a1, int *a2) {
    int t2 = 0;
    int t3 = 0;
    S8 s = *(S8 *)a0;
    a0 += 0x10;
    t3++;
    while (s.x[2] != 0) {
        H16 h = *(H16 *)a0;
        t2 += 4;
        a0 += 0x60;
        while (h.s[1] != 0) {
            S8 g = *(S8 *)a0;
            t2 += 2;
            a0 += g.x[3] * 0x10;
            h.s[1]--;
        }
        t2 += 1;
        t3 += 2;
        s.x[2]--;
    }
    *a1 = t2 << 4;
    *a2 = t3 << 4;
}

void shadow_data_get_reuse_sizes(S8 *a0, int *a1, int *a2) {
    int t2 = 0;
    int t3 = 0;
    S8 s = *a0;
    t3++;
    while (s.x[2] != 0) {
        t2 += 4;
        t3 += 2;
        s.x[2]--;
    }
    *a1 = t2 << 4;
    *a2 = t3 << 4;
}

void shadow_data_store_background_sizes(char *dummy, char *a1) {
    char *a0 = a1;
    int a2 = 0;
    int a3 = 0;
    S8 s = *(S8 *)a0;
    a0 += 0x10;
    a3++;
    while (s.x[2] != 0) {
        H16 h = *(H16 *)a0;
        a2 += 3;
        a0 += 0x60;
        while (h.s[1] != 0) {
            S8 g = *(S8 *)a0;
            if (g.x[1] == 1 || g.x[1] == 2) {
                a2 += 3;
            } else if (g.x[1] == 5 || g.x[1] == 6) {
                a2 += 2;
            } else if (g.x[1] == 3 || g.x[1] == 4) {
                a2 += 4;
            }
            a0 += g.x[3] * 0x10;
            h.s[1]--;
        }
        a2 += 1;
        a3 += 1;
        s.x[2]--;
    }
    *(short *)(a1 + 6) = a2 << 4;
    *(short *)(a1 + 8) = a3 << 4;
}

#define true 1
#define false 0
void shadow_stats_reset_tag_bytes(void *channel)
{

 ((s32 *) (channel))[0x2c] = 0;
 ((s32 *) (channel))[0x2d] = 0;
 ((s32 *) (channel))[0x2e] = 0;
 ((s32 *) (channel))[0x2f] = 0;
}
#undef true
#undef false

void shadow_stats_add_character_packet_tags(unsigned int x) { shadow_character_packet_tag_bytes+=x; }

void shadow_stats_add_character_chain_tags(unsigned int x) { shadow_character_chain_tag_bytes+=x; }

void shadow_stats_add_background_packet_tags(unsigned int x, void *unused2) { shadow_background_packet_tag_bytes+=x; }

void shadow_stats_add_background_chain_tags(unsigned int x, void *unused2) { shadow_background_chain_tag_bytes+=x; }

#define true 1
#define false 0
void shadow_stats_reset_total_bytes (s32 *fb ) {

    fb[0x30] = 0;
    fb[0x31] = 0;
    fb[0x32] = 0;
    fb[0x33] = 0;

    return;
}
#undef true
#undef false

void shadow_stats_add_character_packets(unsigned int x) { shadow_character_packet_bytes+=x; }

 void shadow_stats_add_character_chain(unsigned int x) { shadow_character_chain_bytes += x; }

 void shadow_stats_add_background_packets(unsigned int x) { shadow_background_packet_bytes += x; }

 void shadow_stats_add_background_chain(unsigned int x) { shadow_background_chain_bytes += x; }

/* Signature provisional. */ int shadow_character_model_check_true(const void *unused1) { return 0x1; }

int shadow_is_mode_0(int x) { return (short)x == 0 ? 1 : 0; }

int shadow_is_mode_4(int x) { return (short)x == 4 ? 1 : 0; }

void shadow_get_stage_and_room(int *arg0,int *arg1)
{
    int uVar1;

    *arg0 = 0xffffffff;
    *arg1 = 0xffffffff;
    uVar1 = map_get_area();
    *arg0 = uVar1;
    uVar1 = map_get_room_cell();
    *arg1 = uVar1;
}

void shadow_rules_get_stage_and_room(int *arg0,int *arg1)
{
    int uVar1;
    int iVar2;

    *arg0 = shadow_rules_area_override;
    *arg1 = shadow_rules_room_override;
    if ((*arg1 == 0) || (*arg1 == -1)) {
        uVar1 = map_get_area();
        *arg0 = uVar1;
        iVar2 = map_get_room_cell();
        *arg1 = iVar2;
    }
}

void shadow_get_spot_light(q128 *a0, q128 *a1, Vec4 *a2) {
    Mtx m;
    if (shadow_rules_is_merged_mode() != 1) {
        if (flashlight_get_scaled_light(&m) == 0 && light_get_spot_world_at(&m, 0) == 0) {
            sceVu0ScaleVector(&m.r3, 0.0f, &m.r3);
            m.r3.w = -1.0f;
        }
    } else {
        if (light_get_spot_shadow_at(&m, 0) == 0 && light_get_spot_world_at(&m, 0) == 0) {
            sceVu0ScaleVector(&m.r3, 0.0f, &m.r3);
            m.r3.w = -1.0f;
        }
    }
    *a0 = *(q128 *)&m.r2;
    *a1 = *(q128 *)&m.r3;
    *(q128 *)a2 = *(q128 *)&m.r1;
    a2->x = a2->y;
    a2->y = sqrtf(1.0f - a2->x * a2->x);
}

int shadow_prepare_draw_packets(int arg0,int arg1)
{
    extern unsigned char shadow_camera[];
    int lVar1;

    lVar1 = shadow_get_written_packets();
    if (lVar1 != 0) {
        shadow_update_draw_values((void *)((int)shadow_camera),arg0,arg1);
    }
    return lVar1;
}

Packet *shadow_build_if_special_area(void)
{
    int lVar1;
    Packet *uVar2;
    int uStack_8;
    int uStack_4;

    shadow_get_stage_and_room(&uStack_8,&uStack_4);
    lVar1 = shadow_rules_is_special_area(uStack_8,uStack_4);
    if (lVar1 == 0) {
        uVar2 = 0;
    }
    else {
        uVar2 = shadow_build_special_area_frame();
    }
    return uVar2;
}
