/* menu/player_gauges: 0x00336c90 to 0x00337460. The grouping is likely. */

#include "effect_request.h"
#include "vector.h"
#include "game/menu/player_gauges.h"
#include "game/camera/view_matrix.h"
#include "game/main/frame_time.h"

/* Inferred gauges. The local vertex array looks like a four-corner
   workspace, of which only the two opposite corners are referenced. */
typedef struct {
    char data[0x18c];
    float delay,timer,shown,state,health,maximum;
} Actor;
typedef union { int v[4]; __int128 q; } Color;
typedef struct { Color c[8]; } Palette;
#define FILL(i) gauge_draw_filled_rect(&palette.c[i],a,b,1,3)
#define LINE() gauge_draw_line(&palette.c[4],a,b,1,3)
/* Request fields inferred from the 64-byte layout passed to 001c20c0. */

typedef int q128 __attribute__((mode(TI)));
typedef struct Tag {
    q128 q;
} Tag;
typedef struct {
    char pad0[0x10];
    char f10[0x2C];
    int f3C;
} Obj;

extern void sceVif1PkOpenGifTag(int, q128);
extern void sceVif1PkCloseGifTag(int);
extern void sceVif1PkAddGsAD(int, int, int);
extern void *effect_packet_get_current(int);
extern int effect_create(EffectRequest *);
extern void gauge_draw_filled_rect(Color *,int *,int *,int,int);
extern void gauge_draw_line(Color *,int *,int *,int,int);
extern Color gauge_player_background_color;
extern Palette gauge_player_colors;
extern Tag gauge_gif_tag;
extern Actor *player_character;
extern float player_struggle_gauge;
extern float player_tiredness;
extern float player_max_tiredness;
extern float player_no_tiredness_seconds;
extern unsigned char player_death_state;
extern int gauge_player_is_shown;
extern int gauge_tiredness_flash_phase;
extern int gauge_death_flash_is_falling;
extern EffectRequest gauge_effect_request;
extern int gauge_player_is_shown;

void gauge_approach_value(float *value, float target, float step)
{
    if (*value != target) {
        if (!(*value <= target)) {
            *value -= step;
            if (*value < target)
                *value = target;
        } else {
            *value += step;
            if (!(*value <= target))
                *value = target;
        }
    }
}

#define actor player_character
#define a corner[0]
#define b corner[1]
void gauge_draw_player(void *unused1)
{
    int corner[4][4];
    Palette palette=gauge_player_colors;
    a[0]=0x7200;
    a[1]=0x7380;
    b[0]=(0x720+(int)(1.5f*actor->maximum))*16;
    b[1]=0x7410;
    a[2]=b[2]=(int)camera_get_depth_max();
    if(actor->health<=0){
        if(gauge_death_flash_is_falling){
            if((gauge_player_background_color.v[0]-=8)<=0){
                gauge_player_background_color.v[0]=0;
                if(!player_death_state) gauge_death_flash_is_falling=0;
            }
        }else{
            if((gauge_player_background_color.v[0]+=8)>=96) gauge_death_flash_is_falling=1;
        }
    }else gauge_player_background_color.v[0]=0;
    gauge_draw_filled_rect(&gauge_player_background_color,a,b,1,3);
    if(actor->timer<1.0f) actor->timer+=frame_get_seconds();
    else{
        actor->delay=0;
        actor->timer=0;
    }
    if(0.0f==actor->delay){
        if(actor->health>actor->shown) actor->shown=actor->health;
        gauge_approach_value(&actor->shown,actor->health,1.5f);
    }
    b[0]=(0x720+(int)(1.5f*actor->shown))*16;
    FILL(1);
    b[0]=(0x720+(int)(1.5f*actor->health))*16;
    FILL(3);
    a[1]=0x73d0;
    FILL(7);
    a[0]=b[0]=0x71e0;
    a[1]=0x7360;
    b[1]=0x7420;
    LINE();
    a[0]=b[0]=(0x721+(int)(1.5f*actor->maximum))*16;
    LINE();
    a[0]=0x71e0;
    b[0]+=16;
    a[1]=0x7420;
    LINE();
    a[1]=b[1]=0x7360;
    LINE();
    if(player_no_tiredness_seconds>0) gauge_tiredness_flash_phase=!gauge_tiredness_flash_phase;
    else gauge_tiredness_flash_phase=0;
    {
        float remaining=*&player_max_tiredness-*(volatile float *)&player_tiredness;
        a[1]=0x7440;
        b[1]=0x7490;
        a[0]=0x7240;
        b[0]=(0x724+(int)(0.05f*remaining))*16;
        FILL(gauge_tiredness_flash_phase?4:2);
    }
    if(player_no_tiredness_seconds>0){
        int x=0x724+(int)(0.05f*player_max_tiredness);
        a[0]=x*16;
        b[0]=(x+(int)(0.5f*player_no_tiredness_seconds))*16;
        FILL(5);
    }
    a[0]=b[0]=0x7220;
    a[1]=0x7420;
    b[1]=0x74b0;
    LINE();
    a[0]=b[0]=(0x77f+(int)(0.05f*player_max_tiredness))*16;
    LINE();
    a[0]=0x7220;
    a[1]=b[1]=0x74a0;
    LINE();
    a[1]=b[1]=0x7420;
    LINE();
    if(player_struggle_gauge){
        int width=(int)(150.0f*player_struggle_gauge)+1;
        width=width>448?448:width;
        a[1]=0x74e0;
        b[1]=0x7500;
        a[0]=0x7240;
        b[0]=(width+0x724)*16;
        FILL(6);
    }
}
#undef actor
#undef a
#undef b

void gauge_show_player(void)
{
    EffectRequest req = gauge_effect_request;
    gauge_player_is_shown = 1;
    req.effect_class = 61;
    req.object_id = 0;
    req.id_output = 0;
    req.index = 0;
    effect_create(&req);
}

void gauge_hide_player(void) {
     gauge_player_is_shown = (int)(0); }

int gauge_effect_start(void) {
    Tag tag = gauge_gif_tag;
    int h = (int)effect_packet_get_current(3);
    sceVif1PkOpenGifTag(h, tag.q);
    sceVif1PkAddGsAD(h, 0x42, 0x44);
    sceVif1PkAddGsAD(h, 0x47, 0x30002);
    sceVif1PkCloseGifTag(h);
    return 1;
}

int gauge_effect_step(int *a0, Obj *a1) {
    if (gauge_player_is_shown == 0) {
        a1->f3C = 3;
    }
    switch (a1->f3C) {
        case 0:
        case 1:
            gauge_draw_player(a1->f10);
            break;
        case 3:
            *a0 = 0;
            break;
    }
    return 1;
}
