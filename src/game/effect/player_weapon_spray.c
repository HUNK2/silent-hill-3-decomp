/* effect/player_weapon_spray: 0x00332f90 to 0x00332fb0. The grouping is likely. */

#include "vector.h"
#include "game/effect/player_weapon_spray.h"
#include "game/combat/battle_interface.h"
#include "game/effect/effect_objects.h"
#include "game/effect/effect_system.h"
#include "game/lighting/shadow_volume.h"
#include "game/main/global_flags.h"
#include "game/map/room_lookup.h"
#include "game/save/game_data.h"

/* Inferred effect lifecycle and mirror transformation. The first and
   second phase thresholds control the transition to full intensity. */
typedef struct {
    int active,data[3],phase;
    float time,work[5],blend,intensity;
    int state[27],handle;
} Effect;
typedef struct { int work[15],mirror; } Params;
typedef union {
    __int128 raw[4];
    struct { int type,id,flags; int *handle; float pos[4],dir[4]; int data[2],level,other; } v;
} Request;
typedef struct { float data[7],value; char unknown[0x99dc]; int active; } Control;
typedef union { __int128 raw; float *v[4]; } Vectors;

#define DT (1.0f/30.0f)
#define RATIO ((ctrl->value-player_weapon_spray_ready_strength)/player_weapon_spray_attack_strength_gain)

extern void sceVu0ApplyMatrix(float *,float *,float *);
extern void sceVu0AddVector(float *,float *,float *);
extern void sceVu0ScaleVector(float *,float *,float);
extern void sceVu0TransMatrix(float *,float *,float *);
extern void sceVu0CopyVector(float *,float *);
extern void sceVu0UnitMatrix(float *);
extern void sceVu0RotMatrix(float *,float *,float *);
extern void player_get_upper_body_angles(float *);
extern Control *effect_objects_get_state(void *, int);
extern void player_get_rotation(float *);
extern int player_get_weapon(void);
extern void player_weapon_get_point(float *,float *,int);
extern int effect_create(Request *);
extern void light_add_point_world(float *,float *,float *,int);
extern int player_weapon_spray_init(Effect *effect, Params *unused2);
extern float player_weapon_spray_start_seconds;
extern float player_weapon_spray_ready_strength;
extern float player_weapon_spray_boost_seconds;
extern float player_weapon_spray_attack_strength_gain;
extern float player_weapon_spray_idle_velocity[4];
extern Vector player_weapon_spray_nozzle_offset;
extern Vectors player_weapon_spray_light_range_gains;
extern Vectors player_weapon_spray_light_base_ranges;
extern Vectors player_weapon_spray_light_colors;
extern Request player_weapon_spray_request_template;

int player_weapon_spray_init(Effect *effect, Params *unused2) { int *p = (int *)effect; p[5]=0; p[6]=0; p[11]=0; p[12]=0; return 1; }

/* SH3_RODATA 0x003c8920 */
int player_weapon_spray_step(Effect *effect,Params *params)
{
    int keep=1;
    int on=0,full=0;
    int level;
    float strength;
    float origin[4],rot[4],angle[4],dir[4],mat[16],scaled[4],pos[4];
    Vector local=player_weapon_spray_nozzle_offset;
    unsigned value=game_data_get_last_rank();
    if(value==100){strength=100;level=3;}
    else if(value>=85){strength=70;level=2;}
    else if(value>=70){strength=65;level=1;}
    else{strength=60;level=0;}
    if(global_flag_is_set(5)){
        switch(effect->phase){
        case 0: case 1: case 8: case 9: break;
        default: effect->phase=8;
        }
        keep=0;
    }
    if(player_get_weapon()!=10){
        if(effect->handle) effect_class_delete_all(16);
        return 0;
    }
    if(battle_is_player_weapon_raised()){
        on=1;
        if(battle_is_player_attacking()) full=1;
    }
    player_get_rotation(angle);
    player_get_upper_body_angles(rot);
    player_weapon_get_point(origin,dir,1);
    if(params->mirror){
        switch(map_get_room()){
        case 3: dir[0]*=-1.0f; break;
        case 205: dir[2]*=-1.0f; break;
        }
    }
    dir[3]=0;
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrix(mat,mat,rot);
    sceVu0RotMatrix(mat,mat,angle);
    sceVu0TransMatrix(mat,mat,origin);
    sceVu0ApplyMatrix(pos,mat,local.v);
    if(params->mirror){
        switch(map_get_room()){
        case 3:
            pos[0]+=61000.0f;
            pos[0]*=-1.0f;
            pos[0]-=61000.0f;
            break;
        case 205:
            pos[2]-=61400.0f;
            pos[2]*=-1.0f;
            pos[2]+=61400.0f;
            break;
        }
    }
    switch(effect->phase){
    case 0:
        player_weapon_spray_init(effect,params);
        effect->phase=1;
        break;
    case 1:
        if(!global_flag_is_set(5)) effect->phase=2;
        break;
    case 2:
        if(on){
            Request req=player_weapon_spray_request_template;
            if(params->mirror) req.v.id=17;
            else req.v.id=16;
            req.v.flags=0;
            sceVu0CopyVector(req.v.dir,player_weapon_spray_idle_velocity);
            sceVu0ApplyMatrix(pos,mat,local.v);
            req.v.handle=&effect->handle;
            sceVu0CopyVector(req.v.pos,pos);
            req.v.level=level;
            effect_create(&req);
            effect->blend=0;
            effect->intensity=0;
            effect->phase=3;
        }
        break;
    case 3: {
        int handle=effect->handle;
        int done=0;
        if(handle){
            Control *ctrl=effect_objects_get_state((void *)((int)effect_system_get()), handle);
            Request *req=effect_objects_get_request((void *)((int)effect_system_get()), handle);
            ctrl->value+=player_weapon_spray_ready_strength/(player_weapon_spray_start_seconds/DT);
            if(ctrl->value>=player_weapon_spray_ready_strength){
                ctrl->value=player_weapon_spray_ready_strength;
                done=1;
            }
            effect->intensity=0;
            sceVu0CopyVector(req->v.dir,player_weapon_spray_idle_velocity);
            sceVu0CopyVector(req->v.pos,pos);
            ctrl->active=0;
        }else effect->phase=0;
        if(!on) effect->phase=7;
        else if(full && done) effect->phase=4;
        break;
    }
    case 4: {
        int handle=effect->handle;
        int done=0;
        if(handle){
            Control *ctrl=effect_objects_get_state((void *)((int)effect_system_get()), handle);
            Request *req=effect_objects_get_request((void *)((int)effect_system_get()), handle);
            ctrl->value+=player_weapon_spray_attack_strength_gain/(player_weapon_spray_boost_seconds/DT);
            if(ctrl->value>=player_weapon_spray_ready_strength+player_weapon_spray_attack_strength_gain){
                ctrl->value=player_weapon_spray_ready_strength+player_weapon_spray_attack_strength_gain;
                done=1;
            }
            effect->blend=RATIO;
            if(effect->blend>1) effect->blend=1;
            effect->intensity=effect->blend;
            sceVu0ScaleVector(scaled,dir,strength*RATIO);
            sceVu0CopyVector(req->v.dir,scaled);
            sceVu0CopyVector(req->v.pos,pos);
            ctrl->active=1;
        }else effect->phase=0;
        if(!on) effect->phase=7;
        else if(!full) effect->phase=5;
        else if(full && done) effect->phase=6;
        break;
    }
    case 6: {
        int handle=effect->handle;
        if(handle){
            Control *ctrl=effect_objects_get_state((void *)((int)effect_system_get()), handle);
            Request *req=effect_objects_get_request((void *)((int)effect_system_get()), handle);
            sceVu0ScaleVector(scaled,dir,strength);
            sceVu0CopyVector(req->v.dir,scaled);
            sceVu0CopyVector(req->v.pos,pos);
            ctrl->active=1;
        }else effect->phase=0;
        if(!on) effect->phase=7;
        else if(!full) effect->phase=5;
        break;
    }
    case 5: {
        int handle=effect->handle;
        int done=0;
        if(handle){
            Control *ctrl=effect_objects_get_state((void *)((int)effect_system_get()), handle);
            Request *req=effect_objects_get_request((void *)((int)effect_system_get()), handle);
            ctrl->value-=player_weapon_spray_attack_strength_gain/(player_weapon_spray_boost_seconds/DT);
            if(ctrl->value<player_weapon_spray_ready_strength){
                ctrl->value=player_weapon_spray_ready_strength;
                done=1;
            }
            effect->blend=RATIO;
            if(effect->blend<0) effect->blend=0;
            effect->intensity=effect->blend;
            sceVu0ScaleVector(scaled,dir,strength*RATIO);
            sceVu0CopyVector(req->v.dir,scaled);
            sceVu0CopyVector(req->v.pos,pos);
            ctrl->active=1;
        }else effect->phase=0;
        if(!on) effect->phase=7;
        else if(full) effect->phase=4;
        else if(done) effect->phase=3;
        break;
    }
    case 7: {
        int handle=effect->handle;
        int done=0;
        int low=0;
        if(handle){
            Control *ctrl=effect_objects_get_state((void *)((int)effect_system_get()), handle);
            Request *req=effect_objects_get_request((void *)((int)effect_system_get()), handle);
            ctrl->value-=1.0f/(player_weapon_spray_start_seconds/DT+player_weapon_spray_boost_seconds/DT);
            if(ctrl->value<0){
                ctrl->value=0;
                done=1;
            }
            effect->blend=ctrl->value;
            effect->intensity=RATIO;
            if(effect->intensity<0){
                effect->intensity=0;
                low=1;
            }
            sceVu0CopyVector(req->v.dir,player_weapon_spray_idle_velocity);
            sceVu0CopyVector(req->v.pos,pos);
            ctrl->active=1;
        }else effect->phase=0;
        if(done) effect->phase=8;
        else if(!full && on && low) effect->phase=3;
        else if(full) effect->phase=4;
        break;
    }
    case 8:
        effect_class_delete_all(16);
        effect->phase=0;
        break;
    case 9:
    default:
        effect->active=0;
        keep=0;
    }
    if(keep){
        int draw=0;
        switch(effect->phase){
        case 0: case 1: case 2: case 8: case 9: break;
        default: draw=1;
        }
        if(draw){
            Vectors scale=player_weapon_spray_light_range_gains,base=player_weapon_spray_light_base_ranges,output=player_weapon_spray_light_colors;
            float color[4];
            sceVu0ScaleVector(color,scale.v[level],effect->intensity);
            sceVu0AddVector(color,base.v[level],color);
            light_add_point_world(output.v[level],color,origin,512);
            if(full) shadow_set_weapon_spray_flag();
        }
    }
    effect->time+=DT;
    return keep;
}
