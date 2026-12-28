/* sound/area_sound: 0x0024cad0 to 0x0024d920. The grouping is well supported. */

#include "vector.h"
#include "ps2-helpers/ee-distance-v1.h"
#include "ps2-helpers/ee-length-v1.h"
#include "ps2-helpers/vu-geometry-v1.h"
#include "game/sound/area_sound.h"
#include "game/character/character_spawn.h"
#include "game/map/room_lookup.h"
#include "game/save/game_data.h"
#include "game/sound/sd_sound_control.h"

/* Channel fields, trigger semantics and argument order are inferred. */
typedef struct {
    float min_x,max_z,max_x,min_z,max_y,min_y;
    int unknown[3];
    int sound_id,chance_percent,play_flags,fade_rate,gain_mode;
    float volume;
    int room_change_option,music_state;
} Trigger;
typedef struct {
    int state,current,next,unknown,mode,delay,other,option;
    float gain;
} Channel;

typedef struct {
    float min_x, max_z, max_x, min_z;
    float max_y;
    float min_y;
    unsigned char reserved18[0xc];
    int sound_id;
    unsigned char reserved28[0x10];
    float volume;
} Region;
typedef struct {
    int id;
    int distance_mode;
    int handle;
    float volume;
    float radius;
    int reserved14[3];
    Vector center;
} Entry;
typedef struct {
    unsigned char pad0[0x20];
    int channel;
    int sound_id;
    int chance_percent;
    int play_flags;
    int fade_rate;
} Obj;
/* Inferred spatial audio records. The first row supplies fallback
 * settings. The level data determines the number of output rows. */
typedef struct {
    float min_x,max_z,max_x,min_z,max_y,min_y,other;
    short type,flags;
    union { unsigned long long bits[8]; int field[16]; } data;
} Record;
typedef struct { unsigned char a[8],b[8]; } Levels;
typedef struct {
    Record *regions;
    int data[3];
    float x,y,z,w,listener_radius;
    int listener_music_state,rate_set_count;
    Levels levels[16];
} Query;
typedef struct {
    unsigned char reserved[0x20];
    Vector position;
} Motion;
typedef struct Entry_24d6e0{int id,distance_mode,handle;float volume,radius;char pad[0xc];float center[4];}Entry_24d6e0;

extern void debug_printf(const char *, ...);
extern int rand(void);
extern int sound_se_play_at(int, Vector *, float, float, int, int);
extern void sound_se_update_at(int,float,float,float*,int,int,int);
extern void player_get_position(Vector *);
extern Motion *battle_get_enemy_target(int);
extern void area_sound_play_stream(Trigger *p,int channel);
extern void area_sound_play_spu_se(const Region *region);
extern void area_sound_stop_stream(Obj *arg0);
extern const char area_sound_spu_se_overflow_text[];
extern unsigned int event_flags_32;
extern int area_sound_current_state;
extern int area_sound_effect_1_id;
extern int area_sound_effect_2_id;
extern int area_sound_effect_3_id;
extern int sound_stream_0_alt;
extern int sound_stream_0_id;
extern int sound_stream_0_id;
extern int sound_stream_0_next_id;
extern float sound_stream_0_position[4];
extern float sound_stream_0_radius;
extern int sound_stream_1_alt;
extern int sound_stream_1_id;
extern int sound_stream_1_id;
extern int sound_stream_1_next_id;
extern float sound_stream_1_position[4];
extern float sound_stream_1_radius;
extern int sound_seq_state;

void area_sound_play_stream(Trigger *p,int channel)
{
    extern Channel sound_stream_0;
    extern Channel sound_stream_1;
    if(channel==0 && sound_stream_0.current!=p->sound_id &&
       (p->music_state==area_sound_current_state || p->music_state==-1)) {
        if(p->chance_percent) {
            if(p->play_flags&4) goto second;
            p->play_flags |= 4;
            if(rand()%100 >= p->chance_percent) goto second;
        }
        if(p->gain_mode>=2) {
            sound_stream_0_position[0]=p->max_x-p->min_x;
            sound_stream_0_position[2]=p->min_z-p->max_z;
            sound_stream_0_radius=sh3_length_xz((const float *)sound_stream_0_position)/2.0f;
            sound_stream_0_position[0]=(p->min_x+p->max_x)/2.0f;
            sound_stream_0_position[1]=p->min_y;
            sound_stream_0_position[2]=(p->max_z+p->min_z)/2.0f;
            sound_stream_0_position[3]=1.0f;
        }
        if(!sound_stream_0.state)
            sound_stream_play_on_channel(p->sound_id, 0, p->gain_mode, p->room_change_option, p->volume);
        else {
            sound_stream_0.state=4;
            sound_stream_0.next=p->sound_id;
            sound_stream_0.mode=p->gain_mode;
            sound_stream_0.delay=p->fade_rate;
            sound_stream_0.option=p->room_change_option;
            sound_stream_0.gain=p->volume;
        }
    }
second:
    if(channel==1 && sound_stream_1.current!=p->sound_id &&
       (p->music_state==area_sound_current_state || p->music_state==-1)) {
        if(p->chance_percent) {
            if(p->play_flags&4) return;
            p->play_flags |= 4;
            if(rand()%100 >= p->chance_percent) return;
        }
        if(p->gain_mode>=2) {
            sound_stream_1_position[0]=p->max_x-p->min_x;
            sound_stream_1_position[2]=p->min_z-p->max_z;
            sound_stream_1_radius=sh3_length_xz((const float *)sound_stream_1_position)/2.0f;
            sound_stream_1_position[0]=(p->min_x+p->max_x)/2.0f;
            sound_stream_1_position[1]=p->min_y;
            sound_stream_1_position[2]=(p->max_z+p->min_z)/2.0f;
            sound_stream_1_position[3]=1.0f;
        }
        if(!sound_stream_1.state)
            sound_stream_play_on_channel(p->sound_id, 1, p->gain_mode, p->room_change_option, p->volume);
        else {
            sound_stream_1.state=4;
            sound_stream_1.next=p->sound_id;
            sound_stream_1.mode=p->gain_mode;
            sound_stream_1.delay=p->fade_rate;
            sound_stream_1.option=p->room_change_option;
            sound_stream_1.gain=p->volume;
        }
    }
}

void area_sound_play_spu_se(const Region *region)
{
    extern Entry area_sound_effects[4];
    int index;
    float extent;
    Vector position;

    for (index = 0; index < 4; index++) {
        if (region->sound_id == area_sound_effects[index].id)
            return;
        if (area_sound_effects[index].id == -1)
            break;
    }
    if (index >= 4) {
        debug_printf(area_sound_spu_se_overflow_text);
        return;
    }

    position.v[0] = region->max_x - region->min_x;
    position.v[2] = region->min_z - region->max_z;
    extent = sh3_length_xz(position.v);
    position.v[0] = (region->min_x + region->max_x) / 2.0f;
    position.v[1] = region->min_y;
    position.v[2] = (region->max_z + region->min_z) / 2.0f;
    position.v[3] = 1.0f;

    area_sound_effects[index].id = region->sound_id;
    area_sound_effects[index].distance_mode = 2;
    area_sound_effects[index].volume = region->volume;
    area_sound_effects[index].radius = extent / 2.0f;
    sh3_geo_point(&area_sound_effects[index].center, &position);
    area_sound_effects[index].handle = sound_se_play_at(area_sound_effects[index].id, &area_sound_effects[index].center,
                                            area_sound_effects[index].volume, area_sound_effects[index].radius,
                                            area_sound_effects[index].distance_mode, 0);
}

void area_sound_stop_stream(Obj *arg0) {
    int target = arg0->sound_id;
    int mode = arg0->channel;
    if (target != 0) {
        if (sound_stream_0_id == target && sound_stream_1_id == target) {
            mode = 2;
        } else if (sound_stream_0_id == target) {
            mode = 0;
        } else if (sound_stream_1_id == target) {
            mode = 1;
        } else {
            return;
        }
    }
    if (mode == 0 || mode == 2) {
        if (sound_stream_0_alt != 0 && sound_stream_0_alt != 4) {
            sound_stream_fade_out_channel(0, arg0->fade_rate, 1);
        }
    }
    if (mode == 1 || mode == 2) {
        if (sound_stream_1_alt != 0 && sound_stream_1_alt != 4) {
            sound_stream_fade_out_channel(1, arg0->fade_rate, 1);
        }
    }
}

void area_sound_stop_seq(int arg0)
{
    if ((sound_seq_state != 0) && (sound_seq_state != 4)) {
        sound_seq_fade_out((void *)(*(int *)(arg0 + 0x30)), 1);
    }
}

void area_sound_raise_state(int value, int flags) { if (flags & 1) area_sound_current_state = value; else if (area_sound_current_state < value) area_sound_current_state = value; }

void area_sound_update_regions(Query *q)
{
    int i;
    Record *r;
    q->rate_set_count=0;
    r=q->regions;
    for(r++;!(r->flags&0x8000);r++){
        float left=q->x-q->listener_radius,right=q->x+q->listener_radius;
        float nearZ=q->z-q->listener_radius,farZ=q->z+q->listener_radius;
        if(r->min_x>right || r->max_x<left || r->min_z>farZ || r->max_z<nearZ ||
           r->max_y<q->y || r->min_y>q->y)continue;
        if(r->type){
            switch(r->type){
            case 1:
                area_sound_raise_state(r->data.field[1],r->data.field[3]);
                break;
            case 2:
                if(r->data.field[0]==-1)break;
                if(r->data.field[0]==-2)area_sound_play_spu_se((const Region *)r);
                else if(r->data.field[0]==3){
                    int id=r->data.field[1];
                    if(sound_stream_0_id==id || sound_stream_0_next_id==id || sound_stream_1_id==id || sound_stream_1_next_id==id)break;
                    area_sound_play_stream((Trigger *)r,area_sound_choose_stream_channel(id));
                }else area_sound_play_stream((Trigger *)r,r->data.field[0]);
                break;
            case 3:
                if(r->data.field[0]==-1)area_sound_stop_seq((int)r);
                else area_sound_stop_stream((Obj *)r);
                break;
            }
        }else{
            for(i=0;i<8;i++){
                if(!((r->data.bits[i]>>(q->listener_music_state*5))&1)){
                    q->levels[q->rate_set_count].a[i]=0;
                    q->levels[q->rate_set_count].b[i]=0;
                }else{
                    q->levels[q->rate_set_count].a[i]=((r->data.bits[i]>>(q->listener_music_state*5+1))&3)+1;
                    q->levels[q->rate_set_count].b[i]=((r->data.bits[i]>>(q->listener_music_state*5+3))&3)+1;
                }
            }
            q->rate_set_count++;
        }
    }
    if(!q->rate_set_count){
        r=q->regions;
        for(i=0;i<8;i++){
            if(!((r->data.bits[i]>>(q->listener_music_state*5))&1)){
                q->levels[q->rate_set_count].a[i]=0;
                q->levels[q->rate_set_count].b[i]=0;
            }else{
                q->levels[q->rate_set_count].a[i]=((r->data.bits[i]>>(q->listener_music_state*5+1))&3)+1;
                q->levels[q->rate_set_count].b[i]=((r->data.bits[i]>>(q->listener_music_state*5+3))&3)+1;
            }
        }
        if(game_data_get_section()==23)q->rate_set_count=1;
    }
}

int area_sound_choose_stream_channel(int value)
{
    extern int sound_stream_0;
    extern int sound_stream_1;
    int result;
    if (value < 20000) {
        if (sound_stream_0 == 0)
            return 0;
        if (sound_stream_1 == 0)
            return 1;
        if (sound_stream_0_id < 20000)
            return 1;
        result = 0;
    } else {
        if (sound_stream_1 == 0)
            return 1;
        if ((result = sound_stream_0) == 0)
            return 0;
        result = 1;
    }
    return result;
}

int area_sound_get_state(void)
{
    float distance = 9.9e9f;
    Motion *motion = battle_get_enemy_target(0);

    if (motion) {
        Vector point;
        player_get_position(&point);
        distance = sh3_distance3(point.v, motion->position.v);
    }
    {
        int state = map_get_room();
        switch ((unsigned char)game_data_get_section()) {
        case 2:
            if (state == 14) {
                int result;
                if (character_has_living_enemy())
                    result = 11;
                else
                    result = area_sound_current_state;
                return result;
            }
            break;
        }
    }

    {
        int result;
        if (distance <= 5000.0f)
            result = 11;
        else
            result = area_sound_current_state;
        return result;
    }
}

void area_sound_update_spu_se(void){
    extern Entry_24d6e0 area_sound_effects[4];int i;for(i=0;i<4;i++){if(area_sound_effects[i].id!=-1)sound_se_update_at(area_sound_effects[i].id,area_sound_effects[i].volume,area_sound_effects[i].radius,area_sound_effects[i].center,area_sound_effects[i].distance_mode,0,area_sound_effects[i].handle);}}

void area_sound_clear_spu_se(void)
{
    extern int area_sound_effects;
    area_sound_effects = -1;
    area_sound_effect_1_id = -1;
    area_sound_effect_2_id = -1;
    area_sound_effect_3_id = -1;
}

/* SH3_RODATA 0x003c5440 */
int area_sound_get_stage_seq(void)
{
    unsigned uVar1;
    int iVar2;

    uVar1 = game_data_get_section();
    switch(uVar1 & 0xff) {
    case 0:
        iVar2 = -1;
        break;
    case 1:
        iVar2 = 0xc3bb;
        break;
    case 2:
        iVar2 = 0xc3b9;
        break;
    case 3:
        iVar2 = 0xc3b5;
        break;
    case 4:
        iVar2 = 0xc3b6;
        break;
    case 5:
        iVar2 = 0xc3b6;
        break;
    case 6:
        iVar2 = 0xc3b8;
        break;
    case 7:
        iVar2 = 0xc3b8;
        break;
    case 8:
        iVar2 = -1;
        break;
    case 9:
        iVar2 = 0xc3be;
        break;
    case 10:
        iVar2 = 0xc3ba;
        break;
    case 0xb:
        iVar2 = 0xc3b8;
        break;
    case 0xc:
        iVar2 = -1;
        break;
    case 0xd:
        iVar2 = 0xc3bf;
        break;
    case 0xe:
        iVar2 = 0xc3bd;
        break;
    case 0xf:
        iVar2 = 0xc3be;
        break;
    case 0x10:
        iVar2 = 0xc3bd;
        break;
    case 0x11:
        iVar2 = 0xc3ba;
        break;
    case 0x12:
        iVar2 = 0xc3b9;
        break;
    case 0x13:
        iVar2 = -1;
        break;
    case 0x14:
        iVar2 = -1;
        break;
    case 0x15:
        iVar2 = -1;
        break;
    case 0x16:
        iVar2 = -1;
        break;
    case 0x17:
        iVar2 = 0xc352;
        break;
    case 0x18:
        iVar2 = -1;
        break;
    case 0x19:
        iVar2 = 0xc3bc;
        break;
    case 0x1a:
        iVar2 = 0xc3bc;
        break;
    case 0x1b:
        iVar2 = 0xc3bc;
        break;
    case 0x1c:
        iVar2 = 0xc3bc;
        break;
    case 0x1d:
        iVar2 = 0xc3b6;
        break;
    case 0x1e:
        iVar2 = 0xc3b6;
        break;
    case 0x1f:
        iVar2 = 0xc3b6;
        break;
    case 0x20:
        iVar2 = 0xc3b6;
        break;
    case 0x21:
        iVar2 = 0xc3b6;
        break;
    case 0x22:
        iVar2 = 0xc3b6;
        break;
    case 0x23:
        iVar2 = 0xc3b4;
        break;
    case 0x24:
        iVar2 = 0xc3b5;
        break;
    case 0x25:
        iVar2 = 0xc3b5;
        break;
    case 0x26:
        iVar2 = 0xc3b5;
        break;
    case 0x27:
        iVar2 = -1;
        break;
    default:
        iVar2 = -1;
    }
    return iVar2;
}

void area_sound_start_room_stream(void) {
    int s0 = map_get_room();
    switch (game_data_get_section() & 0xff) {
    case 0x1:
        if (s0 == 0x3 && area_sound_get_state() == 0) {
            if (sound_stream_0_id != 0x6 && sound_stream_0_id != 0x2714 && sound_stream_1_id != 0x6 && sound_stream_1_id != 0x2714) {
                sound_stream_play(0x2714, 3, 1, 1.0f);
            }
        }
        break;
    case 0x8:
        if (s0 == 0x3e) {
            if (sound_stream_0_id != 0x11 && sound_stream_0_id != 0x4e31 && sound_stream_1_id != 0x11 && sound_stream_1_id != 0x4e31) {
                sound_stream_play(0x4e31, 3, 1, 1.0f);
            }
        }
        break;
    case 0x1e:
        if (s0 == 0xc4 && ((event_flags_32 >> 28) & 1)) {
            if (sound_stream_0_id != 0xa && sound_stream_0_id != 0x2734 && sound_stream_1_id != 0xa && sound_stream_1_id != 0x2734) {
                sound_stream_play(0x2734, 3, 1, 1.0f);
            }
        }
        break;
    }
}
