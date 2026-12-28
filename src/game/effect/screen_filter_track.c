/* effect/screen_filter_track: 0x00326420 to 0x003269d0. The grouping is likely. */

#include "basic.h"
#include "game/effect/screen_filter_track.h"
#include "game/cutscene/cutscene_screen_effects.h"
#include "game/effect/screen_filter.h"
#include "game/math/lerp_and_quaternion.h"

/* Inferred keyframe interpolation. Assumes finite time in signed int
   range, an ordered table with a following frame beyond the query time,
   and in-range id and parameter conversions. Byte groups may be channels. */
typedef struct {
    int active,frame;
    float id,scale;
    unsigned char strength,x,y,extra;
    float z;
    unsigned char r,g,b,reserved;
} Key;
/* Inferred packed GS packet with a fullscreen sprite and a two-edge
   ten-segment strip. Assumes EE qword layout, finite parameters,
   nonnegative coordinates within range, and packet room for 52 qwords. */

typedef union {
    unsigned word[4];
    u64 data[2];
    __int128 quad;
} Qword;
typedef struct { Qword *next; } Buffer;

extern Buffer *effect_packet_get_current(int);
extern float math_sin(float);
extern float math_cos(float);
extern void screen_filter_set_afterimage_alpha(int);
extern void screen_filter_set_blur_count(int);
extern void screen_filter_set_blur_spacing(int);
extern void screen_filter_set_blur_strength(int);
extern volatile int screen_filter_track_key_index;

void screen_filter_track_end(void)
{
    screen_filter_set_mode(0);
    cutscene_effect_run_late();
}

void screen_filter_track_apply(float time, Key *keys)
{
    int frame=0.999f+time;
    Key *b,*a;
    float f;
    while(frame>=(a=&keys[screen_filter_track_key_index])[1].frame) screen_filter_track_key_index++;
    b=a+1;
    if(!a->active) return;
    f=(b->frame-time)/(b->frame-a->frame);
    if(f<0.0f) f=0.0f;
    if(f>1.0f) f=1.0f;
    screen_filter_track_set_blur((int)a->id,(int)(16.0f*math_lerp(f,a->scale,b->scale)),
        (int)math_lerp(f,a->strength,b->strength));
    screen_filter_track_draw_vignette(math_lerp(f,a->x,b->x),math_lerp(f,a->y,b->y),
        math_lerp(f,a->z,b->z),math_lerp(f,a->r,b->r),
        math_lerp(f,a->g,b->g),math_lerp(f,a->b,b->b));
}

void screen_filter_track_set_blur(int arg0,int arg1,int arg2)
{
    if (0x7f < arg2) {
        arg2 = 0x7f;
    }
    screen_filter_set_mode(7);
    screen_filter_set_point_sampling(0);
    screen_filter_set_afterimage_alpha(arg2);
    screen_filter_set_alpha_test(0);
    screen_filter_set_dest_alpha_test(0);
    screen_filter_set_blur_count(arg0);
    screen_filter_set_blur_spacing(arg1);
    screen_filter_set_blur_strength(0x40);
    screen_filter_set_blur_test_mode(0);
    cutscene_effect_run_late();
}

void screen_filter_track_draw_vignette(float fill,float edge,float scale,unsigned red,unsigned green,unsigned blue)
{
    Buffer *buf=effect_packet_get_current(2);
    Qword *q=buf->next,*tag;
    int i,j;
    unsigned r,g,b;
    if(fill<0.0f) fill=0.0f;
    if(edge<0.0f) edge=0.0f;
    if(fill>126.0f) fill=126.0f;
    if(edge>126.0f) edge=126.0f;
    if(fill==0.0f && edge==0.0f) return;
    r=red&255;
    g=green&255;
    b=blue&255;
    q->data[0]=0x2000000000000001ULL;
    q->data[1]=0xeeeeee;
    q++;
    q->data[0]=0x44;
    q->data[1]=0x42;
    q++;
    q->data[0]=0x30002;
    q->data[1]=0x47;
    q++;
    tag=q;
    q->data[0]=0x3027400000008000ULL;
    q->data[1]=0x441;
    q++;
    q->word[0]=r;
    q->word[1]=g;
    q->word[2]=b;
    q->word[3]=fill;
    q++;
    q->word[0]=0x6bc0;
    q->word[1]=0x6fc0;
    q->word[2]=0xfffa;
    q->word[3]=0x8800;
    q++;
    q->word[0]=0x9440;
    q->word[1]=0x9040;
    q->word[2]=0xfffa;
    q->word[3]=0x800;
    q++;
    tag->data[0]|=(q-tag-1)/3;
    tag=q;
    q->data[0]=0x2026400000008000ULL;
    q->data[1]=0x41;
    q++;
    for(i=0;i<11;i++){
        float angle=i==10?0.0f:0.62831855f*i;
        float dx=405.0f*math_cos(angle);
        float dy=325.0f*math_sin(angle);
        for(j=0;j<2;j++){
            int a;
            float factor;
            switch(j){
            case 0: default:
                factor=scale;
                a=0;
                break;
            case 1:
                factor=1.0f;
                a=(int)edge;
                break;
            }
            if(a<0) a=0;
            q->word[0]=r;
            q->word[1]=g;
            q->word[2]=b;
            q->word[3]=a;
            q++;
            q->word[0]=16.0f*(2048.0f+dx*factor);
            q->word[1]=16.0f*(2048.0f+dy*factor);
            q->word[2]=0xfffa;
            q->word[3]=0x800;
            q++;
        }
    }
    tag->data[0]|=(q-tag-1)/2;
    buf->next=q;
}
