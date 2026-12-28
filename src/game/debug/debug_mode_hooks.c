/* debug/debug_mode_hooks: 0x0012d0d0 to 0x0012dcb0. The grouping is well supported. */

#include "effect_request.h"
#include "vector.h"
#include "game/debug/debug_mode_hooks.h"
#include "game/collision/collision_body.h"
#include "game/debug/map_loader_debug_print.h"
#include "game/effect/effect_requests.h"
#include "game/effect/effect_system.h"
#include "game/effect/water_drops.h"
#include "game/effect/water_surface.h"
#include "game/enemy/enemy_manager.h"
#include "game/file/file_server_requests.h"
#include "game/input/pad_config.h"
#include "game/input/pad_manager.h"
#include "game/main/frame_time.h"
#include "game/player/player_main.h"
#include "game/save/game_data.h"
#include "game/texture/texture_resource.h"

typedef int q128 __attribute__((mode(TI)));

typedef struct VecQ {
    q128 q;
} VecQ;
/* Debug effect selection. Indices are assumed to stay within the
 * paired nine-entry tables. Repeated cursor accesses are observable. */
typedef struct { void (*item[9])(int); } Actions;
typedef struct { const char *item[9]; } Names;
typedef struct {
    int w[4];
} __attribute__((aligned(16))) Qw;

/* Inferred timed effect placement and degree-to-radian conversion. */

typedef struct {
    Qw q[4];
} Mat;

extern int sprintf(char *,const char *,...);
extern void sceVu0AddVector(float *,float *,float *);
extern void sceVu0SubVector(Vec4 *, Vec4 *, VecQ *);
extern void sceVu0CopyVector(void *, void *);
extern int float_to_double(float);
extern float fmodf(float,float);
extern void *character_find(int, int);
extern void pad_get_mode(int, void *);
extern void player_get_position(void *);
extern float math_vector_heading(Vec4 *);
extern int effect_create(void *);
extern void character_get_position(Vec4 *, int, int);
extern void effect_request_blood_pool_group(void *, int);
extern int D_0034ed28;
extern int debug_main_flow_control_mode;
extern char debug_main_flow_control_mode_text[];
extern char debug_file_request_count_text[];
extern VecQ debug_player_heading_reference_point;
extern char debug_player_position_text[];
extern char debug_player_rotation_y_text[];
extern char debug_player_rotation_delta_text[];
extern char debug_player_rotation_second_delta_text[];
extern Actions debug_effect_menu_functions;
extern Names debug_effect_menu_names;
extern char debug_effect_menu_cursor_mark_text[];
extern char debug_effect_menu_blank_mark_text[];
extern char debug_effect_menu_name_format_text[];
extern int debug_effect_flame_1_variant;
extern float debug_effect_flame_1_scale;
extern int debug_effect_flame_chain_puff_variant;
extern float debug_effect_flame_chain_puff_duration_seconds;
extern float debug_effect_flame_chain_interval_seconds;
extern unsigned debug_effect_flame_chain_puff_count;
extern float debug_effect_flame_chain_position_step[];
extern float debug_effect_flame_chain_direction[];
extern float debug_effect_flame_2_pheno_puff_interval_seconds;
extern float debug_effect_flame_2_pheno_puff_duration_seconds;
extern float debug_effect_flame_2_pheno_puff_hold_seconds;
extern Qw debug_effect_flame_thrower_direction;
extern int debug_effect_bloodsplash_direction;
extern int (*debug_run_mode_hook_table[])(int);
extern int debug_effect_flame_chain_is_running;
extern int debug_effect_flame_chain_step;
extern volatile int debug_effect_menu_cursor;
extern int debug_effect_flame_0_next_variant;
extern EffectRequest debug_effect_flame_0_request;
extern EffectRequest debug_effect_flame_1_request;
extern float debug_effect_flame_chain_elapsed_seconds;
extern float debug_effect_flame_chain_next_puff_seconds;
extern float debug_effect_flame_chain_yaw_degrees;
extern unsigned debug_effect_flame_chain_spawned_count;
extern EffectRequest debug_effect_flame_chain_request;
extern int debug_effect_flame_2_pheno_uses_variant_1;
extern Mat debug_effect_flame_thrower_request;
extern float debug_effect_flame_chain_position[];

void debug_hook_frame_update(void)
{
    pad_config_debug_cycle_mode();
    debug_env_menu_update();
}

void debug_hook_after_game_frame_empty(void) {}

void debug_hook_end_frame(void) { debug_menu_update(); }

void debug_env_menu_update(void)
{
    extern int sprintf(void *, const char *, ...);
    int lVar1;
    unsigned char auStack_110 [268];
    int iStack_4;

    pad_get_mode(1,&iStack_4);
    if (iStack_4 == 0xb) {
        lVar1 = pad_is_button_on(1,1,1);
        if (lVar1 != 0) {
            D_0034ed28 = D_0034ed28 ^ 1;
        }
        lVar1 = pad_is_button_on(1,1,0x400);
        if (lVar1 != 0) {
            debug_main_flow_control_mode = debug_main_flow_control_mode ^ 1;
        }
        sprintf(auStack_110,debug_main_flow_control_mode_text,debug_main_flow_control_mode);
    }
}

void debug_print_file_requests(void) { char buf[48]; int r=file_server_get_pending_count(); if(r) sprintf(buf,debug_file_request_count_text,r); }

 void debug_menu_update(void){
    int x; pad_get_mode(1,&x); debug_print_file_requests(); if(x==6){debug_effect_menu_update(); debug_print_player_position();}}

void debug_print_player_position(void) {
    extern void sprintf(char *, char *, ...);
    VecQ v2;
    Vec4 v1;
    Vec4 v0;
    char buf[0x100];
    float a0, a1, a2;
    int z, y, x;
    v2 = debug_player_heading_reference_point;
    player_get_position(&v1);
    sceVu0SubVector(&v0, &v1, &v2);
    a2 = a0 = math_vector_heading(&v0);
    a1 = a0 - 1.1363999843597412f;
    a2 *= -1.0f;
    a2 -= 1.1363999843597412f;
    if (a1 < 0.0f) {
        a1 += 6.2831855f;
    }
    if (a2 < 0.0f) {
        a2 += 6.2831855f;
    }
    x = float_to_double(v1.x);
    y = float_to_double(v1.y);
    z = float_to_double(v1.z);
    sprintf(buf, debug_player_position_text, x, y, z);
    sprintf(buf, debug_player_rotation_y_text, float_to_double(a0));
    sprintf(buf, debug_player_rotation_delta_text, float_to_double(a1));
    sprintf(buf, debug_player_rotation_second_delta_text, float_to_double(a2));
}

void debug_effect_menu_update(void)
{
    Actions actions __attribute__((aligned(16)))=debug_effect_menu_functions;
    Names names __attribute__((aligned(16)))=debug_effect_menu_names;
    char line[48];
    int i;
    for(i=0;i<sizeof(names.item)/sizeof(names.item[0]);i++) {
        if(debug_effect_menu_cursor==i) sprintf(line,debug_effect_menu_cursor_mark_text);
        else sprintf(line,debug_effect_menu_blank_mark_text);
        sprintf(line+1,debug_effect_menu_name_format_text,names.item[i]);
    }
    if(pad_is_button_repeated(1,12)) {
        debug_effect_menu_cursor+=9;
        --debug_effect_menu_cursor;
        debug_effect_menu_cursor%=9;
    }
    if(pad_is_button_repeated(1,13)) {
        debug_effect_menu_cursor+=9;
        ++debug_effect_menu_cursor;
        debug_effect_menu_cursor%=9;
    }
    if(pad_is_button_on(1,1,0x100)) actions.item[debug_effect_menu_cursor](0);
    if(pad_is_button_on(1,1,0x200)) actions.item[debug_effect_menu_cursor](1);
    if(debug_effect_flame_chain_is_running) debug_effect_update_flame_1_chain(0);
}

void debug_effect_set_flame_0(int enable) {
    EffectRequest p;
    Qw pos;

    if (enable != 0) {
        p = debug_effect_flame_0_request;
        player_get_position(&pos);
        p.effect_class = 0xD;
        p.object_id = 0;
        p.id_output = 0;
        sceVu0CopyVector(&(*(Qw *)&p.position), &pos);
        (*(int *)&p.intensity) = 0;
        p.variant = debug_effect_flame_0_next_variant;
        debug_effect_flame_0_next_variant++;
        debug_effect_flame_0_next_variant = debug_effect_flame_0_next_variant % 8;
        effect_create(&p);
    } else {
        effect_class_delete_all(0xD);
    }
}

void debug_effect_set_flame_1(int enable) {
    EffectRequest p;
    Qw pos;

    if (enable != 0) {
        p = debug_effect_flame_1_request;
        player_get_position(&pos);
        p.effect_class = 0xE;
        p.object_id = 0;
        p.id_output = 0;
        sceVu0CopyVector(&(*(Qw *)&p.position), &pos);
        (*(int *)&p.intensity) = 0;
        p.scale = debug_effect_flame_1_scale;
        p.variant = debug_effect_flame_1_variant;
        debug_effect_flame_1_variant = debug_effect_flame_1_variant % 8;
        effect_create(&p);
    } else {
        effect_class_delete_all(0xE);
    }
}

void debug_effect_set_flame_1_chain(int x) { if(x) { debug_effect_flame_chain_step=0; debug_effect_flame_chain_is_running=1; } else { debug_effect_flame_chain_is_running=0; effect_class_delete_all(15); } }

static inline float wrap(float a)
{
    if(a>0){
        a=fmodf(a,6.2831855f);
        if(a>3.1415927f) a-=6.2831855f;
    }else{
        a=fmodf(a,-6.2831855f);
        if(a< -3.1415927f) a+=6.2831855f;
    }
    return a;
}
void debug_effect_update_flame_1_chain(int unused1)
{
    switch(debug_effect_flame_chain_step){
    case 0:
        debug_effect_flame_chain_elapsed_seconds=0;
        debug_effect_flame_chain_next_puff_seconds=0;
        debug_effect_flame_chain_spawned_count=0;
        player_get_position(debug_effect_flame_chain_position);
        debug_effect_flame_chain_step++;
        break;
    case 1:
        if(debug_effect_flame_chain_elapsed_seconds>=debug_effect_flame_chain_next_puff_seconds){
            EffectRequest p=debug_effect_flame_chain_request;
            debug_effect_flame_chain_spawned_count++;
            debug_effect_flame_chain_next_puff_seconds+=debug_effect_flame_chain_interval_seconds;
            sceVu0AddVector(debug_effect_flame_chain_position,debug_effect_flame_chain_position,debug_effect_flame_chain_position_step);
            p.effect_class=15;
            p.object_id=0;
            p.id_output=0;
            sceVu0CopyVector(p.position.v,debug_effect_flame_chain_position);
            sceVu0CopyVector(p.direction.v,debug_effect_flame_chain_direction);
            p.intensity=0;
            p.scale=debug_effect_flame_chain_puff_duration_seconds;
            p.variant=debug_effect_flame_chain_puff_variant;
            (*(float *)&p.index)=wrap(0.017453292f*debug_effect_flame_chain_yaw_degrees);
            effect_create(&p);
        }
        if(debug_effect_flame_chain_spawned_count>=debug_effect_flame_chain_puff_count)debug_effect_flame_chain_step++;
        debug_effect_flame_chain_elapsed_seconds+=frame_get_seconds();
        break;
    }
}

void debug_effect_set_flame_2_pheno(int arg0) {
    if (arg0 != 0) {
        effect_request_enemy_214_spray(debug_effect_flame_2_pheno_uses_variant_1, debug_effect_flame_2_pheno_puff_interval_seconds, debug_effect_flame_2_pheno_puff_duration_seconds, debug_effect_flame_2_pheno_puff_hold_seconds);
    } else {
        effect_class_delete_all(0x12);
        effect_class_delete_all(0x0F);
    }
}

void debug_effect_set_flame_thrower(int arg0) {
    if (arg0 != 0) {
        Mat m = debug_effect_flame_thrower_request;
        Qw v = debug_effect_flame_thrower_direction;
        m.q[0].w[1] = 0x13;
        m.q[0].w[2] = 0;
        m.q[0].w[3] = 0;
        sceVu0CopyVector(&m.q[2], &v);
        effect_create(&m);
    } else {
        effect_class_delete_all(0x13);
        effect_class_delete_all(0x10);
    }
}

void debug_effect_set_blood(int arg0)
{
    unsigned char auStack_10 [16];

    if (arg0 != 0) {
        player_get_position(auStack_10);
        effect_request_blood_pool_group(auStack_10, 0);
    }
    else {
        effect_class_delete_all(8);
        effect_class_delete_all(9);
    }
}

void debug_effect_set_bloodsplash(int a0) {
    Vec4 v;
    if (a0 != 0) {
        player_get_position(&v);
        character_get_position(&v, 0x100, 0xffff);
        v.y = -700.0f;
        effect_request_blood_hit(&v, &debug_effect_bloodsplash_direction, character_find(0x100, -1), 0);
    } else {
        effect_class_delete_all(3);
    }
}

void debug_effect_set_water_0(int arg0)
{
    if (arg0 != 0) {
        water_mist_create();
        water_drops_create();
    }
}

void debug_effect_set_candle(int a) {
    if (a) {
        Vec4 v;
        player_get_position(&v);
        v.z += 250.0f;
        v.y = -100.0f;
    } else {
        effect_class_delete_all(0x34);
    }
}

void debug_hook_world_update_empty(void) {}

void debug_hook_poll_pad_mode(void)
{
    unsigned char auStack_4 [4];

    pad_get_mode(1,auStack_4);
}

 void main_init_game_systems(void){ frame_time_update(2); game_data_init(); player_reset_work(); collision_init(); texture_resource_reset(); debug_text_init(0, 0); }

 void main_reset_enemy_work(void) { enemy_clear_slots(); }

int debug_run_mode_hook(int x) { return debug_run_mode_hook_table[x](x); }
