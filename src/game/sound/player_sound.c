/* sound/player_sound: 0x0018c950 to 0x0018f2a0. The grouping is well supported. */

#include "character.h"
#include "basic.h"
#include "game/sound/player_sound.h"
#include "game/combat/battle_interface.h"
#include "game/enemy/enemy_manager.h"
#include "game/inventory/inventory.h"
#include "game/main/frame_time.h"
#include "game/player/player_access.h"
#include "game/player/player_action_requests.h"
#include "game/player/player_action_select.h"
#include "game/save/game_data.h"
#include "game/sound/radio_noise.h"
#include "game/sound/sd_sound_control.h"

typedef struct {
    float m[3][4];
    float pos[4];
} Mat;
/* Event IDs and handle names inferred. Calls returning unused results may have wider prototypes. */

/* Inferred footstep events and surface codes. Repeated writes to
   event 1 for animations 522 and 523 occur in the original as well.
   Frame indices and contact records are provisional. */
typedef struct { float gain; signed char frame,side; short info; } Event;
typedef struct { Event e[4]; } Events;
typedef struct { float *character; char fields[952]; unsigned char triggered[4]; } Player;
/* Inferred animation event sounds. Only the accessed portions of actor,
   surface and player state are modeled. Event names, mode and animation
   identifiers, frame type and sound API are provisional. Mode 1 of the
   animation query ignores the third argument register. Assumes valid
   pointers per action and arithmetic shift of signed random values. */

typedef struct { u16 id; } Anim;
typedef struct { char work[8]; int material; } Surface;
typedef struct {
    Character *character;
    char init[0x90];
    int upper_action;
    char state[0xe4];
    int room_number;
    char fields[0x30];
    Surface *contact;
    char contacts[0xcc];
    int left;
    char leftData[0x2c];
    Surface *joint_27_ground_surface;
    char leftInfo[0xc];
    int right;
    char rightData[0x2c];
    Surface *joint_21_ground_surface;
    char misc[0xc4];
    unsigned char played[4];
} Player_18dbc0;
typedef struct { u16 sound[4]; } Sounds;
typedef struct { float volume; signed char frame; signed char extra; short flags; } Cue;
typedef struct { Cue cue[4]; } Timeline;
/* Timing table assumes 0 <= selector < 3. Action 4 requires
   a valid nonzero divisor on the target FPU. */
typedef struct { signed char frames[2][3][2]; } Timing;

extern void player_get_joint_matrix(Mat *, int);
extern int sound_se_play_at(int, const float *, int, int, float, float);
extern int sound_se_update_at(int, float, float *, int, int, int, float);
extern int math_random_int(void);
extern int character_get_slot_animation_frame(void *, int);
extern void *character_get_slot_animation_entry(void *, int);
extern void effect_request_footprint_check(float *, float *, int, int);
extern unsigned short player_sound_last_footstep_id;
extern Events player_sound_default_footstep_events;
extern Timeline player_sound_default_action_cues;
extern Timing player_sound_action_45_cue_frames;
extern Sounds player_sound_default_action_ids;
extern float player_damage_221_sound_was_played;
extern float player_weapon_10_sound_volume;
extern float player_frame_seconds;
extern signed char *player_current_input;
extern int player_upper_action;
extern int player_lower_action;
extern unsigned char player_approach_mode;
extern int player_room_number;
extern int player_joint_27_ground_hit;
extern float player_joint_27_ground_height;
extern int *player_joint_27_ground_surface;
extern int player_joint_21_ground_hit;
extern float player_joint_21_ground_height;
extern int *player_joint_21_ground_surface;
extern short player_weapon_10_sound_handle;
extern short player_beam_weapon_reached_ready_level;
extern unsigned char player_weapon_animation_group;
extern float player_tiredness;
extern float player_max_tiredness;
extern unsigned char player_has_back_to_ledge;
extern unsigned char player_weapon_type;
extern unsigned char player_attack_kind;
extern unsigned char player_melee_chain_step;
extern unsigned char player_damage_reaction;
extern unsigned char player_attack_hit_scenery;
extern unsigned char player_beam_weapon_is_readying;

void player_footprint_request(int a0) {
    Mat m1;
    Mat m2;
    if (a0 != 0) {
        player_get_joint_matrix(&m1, 0x23);
        player_get_joint_matrix(&m2, 0x1b);
    } else {
        player_get_joint_matrix(&m1, 0x21);
        player_get_joint_matrix(&m2, 0x15);
    }
    m2.pos[1] = m1.pos[1];
    effect_request_footprint_check(m1.pos, m2.pos, a0, 0x100);
}

int player_sound_play(const Character *object, int id, int mode, float scale)
{
    switch (id) {
    case 0x2b09:
    case 0x2b0a:
    case 0x2b0b:
    case 0x2b0c:
    case 0x2b0d:
    case 0x2b0e:
    case 0x2b31:
    case 0x2b30:
    case 0x2b32:
    case 0x2b33:
    case 0x3459:
    case 0x3458:
    case 0x345a:
    case 0x345b:
    case 0x313a:
    case 0x2b50:
    case 0x2b51:
    case 0x2b16:
    case 0x2b38:
    case 0x2b41:
    case 0x2b3a:
    case 0x2b2b:
    case 0x2b2a:
    case 0x2b39:
    case 0x2b3c:
    case 0x2b13:
    case 0x2b25:
    case 0x2b10:
    case 0x2b11:
    case 0x2b26:
    case 0x2b27:
    case 0x2b2e:
    case 0x2b12:
    case 0x2b0f:
        return sound_se_play_at(id, object->position.v, 0, 0, scale, 10000.0f);
    default:
        return enemy_play_heard_sound(id, object->position.v, mode, scale);
    }
}

/* SH3_RODATA 0x003beaa0 */
/* SH3_RODATA 0x003beae0 */
void player_sound_update_footsteps(void)
{
    extern unsigned short player_event_action;
    extern Player player_character;
    Events events=player_sound_default_footstep_events;
    float speed;
    unsigned short left,right;
    int volume,surface=0x1000;
    unsigned short *anim=character_get_slot_animation_entry(player_character.character,2);
    short frame=character_get_slot_animation_frame(player_character.character,2);
    int i;
    unsigned short effect;
    player_get_speed(&speed);
    volume=256*(speed/500);
    switch(player_lower_action){
    case 10: case 11: case 12: case 13: case 14: case 15: case 16:
    case 17: case 18: case 19: case 20: case 21: case 22: case 23:
        events.e[0].frame=5; events.e[1].frame=17; events.e[0].side=1; events.e[1].side=2;
        switch(player_lower_action){
        case 10: case 11: case 12: case 21: events.e[0].gain=0.6f; events.e[1].gain=0.6f; break;
        case 13: case 14: case 15: case 16: case 17: case 22: events.e[0].gain=0.8f; events.e[1].gain=0.8f; break;
        case 18: case 19: case 20: case 23: events.e[0].gain=0.2f; events.e[1].gain=0.2f; break;
        }
        break;
    case 40:
        if(player_approach_mode!=255){
            events.e[0].frame=5; events.e[1].frame=17; events.e[0].side=1; events.e[1].side=2; events.e[0].gain=0.6f; events.e[1].gain=0.6f;
        }else{
            switch(player_event_action){
            case 7: events.e[0].frame=14; events.e[1].frame=19; events.e[0].gain=0.4f; events.e[1].gain=0.2f; break;
            case 10: case 9:
                switch(*anim){
                case 0x213: events.e[0].frame=2; events.e[1].frame=4; break;
                case 0x216: events.e[0].frame=24; events.e[1].frame=27; break;
                case 0x215: events.e[0].frame=5; events.e[1].frame=13; break;
                }
                events.e[0].gain=0.3f; events.e[1].gain=0.3f;
                break;
            }
            events.e[0].side=2; events.e[1].side=1;
        }
        break;
    case 5: case 6: events.e[0].frame=3; events.e[1].frame=7; events.e[0].side=2; events.e[1].side=1; events.e[0].gain=0.5f; events.e[1].gain=0.5f; break;
    case 42: events.e[0].frame=3; events.e[0].side=2; events.e[0].gain=0.3f; break;
    case 43: events.e[0].frame=3; events.e[0].side=2; events.e[0].gain=0.3f; break;
    case 2: events.e[0].frame=5; events.e[0].side=1; events.e[0].gain=0.3f; break;
    case 3: events.e[0].frame=8; events.e[0].side=1; events.e[0].gain=0.3f; break;
    case 39: events.e[0].frame=3; events.e[1].frame=17; events.e[0].side=2; events.e[1].side=2; events.e[0].gain=0.3f; break;
    case 1: events.e[0].frame=8; events.e[0].side=2; events.e[0].gain=0.3f; break;
    case 7:
        if(player_beam_weapon_is_readying){
            events.e[0].frame=2; events.e[1].frame=3; events.e[2].frame=31; events.e[3].frame=34;
            events.e[0].side=1; events.e[1].side=2; events.e[2].side=1; events.e[3].side=2;
            events.e[0].gain=events.e[1].gain=events.e[2].gain=events.e[3].gain=0.3f;
        }else{
            events.e[0].frame=8; events.e[0].gain=0.3f;
            switch(player_weapon_type){
            case 0: case 4: case 11: case 12: events.e[0].side=2; break;
            default: events.e[0].side=1; break;
            }
        }
        break;
    case 9:
        events.e[0].frame=8; events.e[0].gain=0.3f;
        switch(player_weapon_type){
        case 0: case 4: case 11: case 12: events.e[0].side=2; break;
        default: events.e[0].side=1; break;
        }
        break;
    case 28:
        switch(player_room_number){ case 105: case 29: return; }
        events.e[0].frame=7; events.e[1].frame=8; events.e[0].side=2; events.e[1].side=1; events.e[0].gain=0.8f; events.e[1].gain=0.6f; break;
    case 32: events.e[0].frame=2; events.e[1].frame=7; events.e[0].side=2; events.e[1].side=1; events.e[0].gain=1; events.e[1].gain=0.5f; break;
    case 33: events.e[0].frame=1; events.e[1].frame=2; events.e[2].frame=17; events.e[0].side=2; events.e[1].side=2; events.e[2].side=1; events.e[0].gain=1; events.e[1].gain=0.5f; events.e[2].gain=0.3f; break;
    case 34: events.e[0].frame=2; events.e[1].frame=5; events.e[2].frame=17; events.e[0].side=1; events.e[1].side=1; events.e[2].side=2; events.e[0].gain=1; events.e[1].gain=0.5f; events.e[2].gain=0.3f; break;
    case 27:
        if(!player_has_back_to_ledge){ events.e[0].frame=2; events.e[1].frame=9; events.e[0].gain=0.5f; events.e[1].gain=0.3f; }
        else{ events.e[0].frame=8; events.e[1].frame=12; events.e[0].gain=0.5f; events.e[1].gain=0.3f; }
        events.e[0].side=2; events.e[1].side=1;
        break;
    case 35:
        switch(*anim){
        case 500: case 501: case 502: case 503: case 508: events.e[0].frame=3; events.e[1].frame=13; break;
        case 504: events.e[0].frame=3; events.e[1].frame=8; events.e[2].frame=18; break;
        case 505: events.e[0].frame=3; events.e[1].frame=16; break;
        case 506: events.e[0].frame=3; events.e[1].frame=16; break;
        case 507: events.e[0].frame=3; events.e[1].frame=16; break;
        case 509: events.e[0].frame=2; events.e[1].frame=16; break;
        case 516:
            events.e[0].gain=0.5f; events.e[1].gain=0.5f; events.e[2].gain=0.5f;
            switch(player_weapon_animation_group){
            case 0: events.e[0].frame=10; events.e[1].frame=18; break;
            case 1: events.e[0].frame=6; events.e[1].frame=15; events.e[2].frame=19; break;
            case 2: events.e[0].frame=7; events.e[1].frame=14; events.e[2].frame=18; break;
            }
            break;
        case 517:
            events.e[0].gain=0.5f; events.e[1].gain=0.5f; events.e[2].gain=0.5f;
            switch(player_weapon_animation_group){
            case 0: events.e[0].frame=10; events.e[1].frame=14; break;
            case 1: events.e[0].frame=10; events.e[1].frame=14; events.e[2].frame=18; break;
            case 2: events.e[0].frame=9; events.e[1].frame=12; break;
            }
            break;
        case 518: case 519: events.e[0].frame=2; break;
        case 522: events.e[0].frame=16; events.e[1].frame=16; events.e[1].frame=16; break;
        case 523: events.e[0].frame=16; events.e[1].frame=16; events.e[1].frame=16; break;
        }
        break;
    case 37:
        switch(*anim){
        case 0x13f: events.e[0].frame=8; events.e[1].frame=28; events.e[0].gain=0.4f; events.e[1].gain=0.2f; break;
        case 0x142: events.e[0].frame=13; events.e[0].gain=0.2f; break;
        case 0x12f: events.e[0].frame=12; events.e[1].frame=27; events.e[0].gain=0.4f; events.e[1].gain=0.2f; break;
        case 0x133: events.e[0].frame=14; events.e[0].gain=0.2f; break;
        case 0x14a: events.e[0].frame=14; events.e[1].frame=28; events.e[0].gain=0.4f; events.e[1].gain=0.2f; break;
        case 0x14d: events.e[0].frame=1; events.e[1].gain=0.2f; break;
        }
        break;
    case 0: break;
    }
    switch(player_lower_action){
    case 35:
        switch(*anim){
        case 500: case 508: case 503: case 509: events.e[0].side=2; events.e[1].side=2; break;
        case 501: case 502: events.e[0].side=1; events.e[1].side=1; break;
        case 504: events.e[0].side=2; events.e[1].side=1; events.e[2].side=2; break;
        case 505: case 506: events.e[0].side=1; events.e[1].side=2; break;
        case 507: events.e[0].side=2; events.e[1].side=1; break;
        case 516:
            switch(player_weapon_animation_group){
            case 0: events.e[0].side=2; events.e[1].side=2; break;
            case 1: events.e[0].side=1; events.e[1].side=1; events.e[2].side=2; break;
            case 2: events.e[0].side=1; events.e[1].side=1; events.e[2].side=2; break;
            }
            break;
        case 517:
            switch(player_weapon_animation_group){
            case 0: events.e[0].side=1; events.e[1].side=2; break;
            case 1: events.e[0].side=2; events.e[1].side=1; events.e[2].side=2; break;
            case 2: events.e[1].side=2; events.e[0].side=1; break;
            }
            break;
        case 518: events.e[0].side=1; break;
        case 519: events.e[0].side=2; break;
        case 522: case 523: events.e[0].side=2; events.e[1].side=1; events.e[2].side=2; break;
        }
        break;
    case 37:
        switch(*anim){
        case 0x13f: case 0x142: case 0x12f: case 0x133: case 0x14a: case 0x14d:
            events.e[0].side=2; events.e[1].side=2; break;
        }
        break;
    }
    for(i=0;i<2;i++){
        if(i){
            if(player_joint_21_ground_hit==1){
                if(player_character.character[9]<player_joint_21_ground_height-150){
                    if(!player_joint_27_ground_hit) surface=0x1000;
                    else surface=player_joint_27_ground_surface[2];
                }else surface=player_joint_21_ground_surface[2];
            }
        }else{
            if(player_joint_27_ground_hit==1){
                if(player_character.character[9]<player_joint_27_ground_height-150){
                    if(!player_joint_21_ground_hit) surface=0x1000;
                    else surface=player_joint_21_ground_surface[2];
                }else surface=player_joint_27_ground_surface[2];
            }
        }
        switch(surface){
        case 0x1000: effect=0x2af9; break;
        case 1: effect=0x2af9; break;
        case 2: effect=0x2afc; break;
        case 4:
            switch(player_room_number){
            case 0xdd: effect=0x3bc6; break;
            default: effect=0x2afa; break;
            }
            break;
        case 8: effect=0x2aff; break;
        case 16: effect=0x2afc; break;
        case 32: effect=0x2af8; break;
        case 64: effect=0x2afb; break;
        case 128: effect=0x2afd; break;
        case 256: effect=0x2b01; break;
        case 512:
            switch(player_room_number){
            case 0xd7: effect=0x3b63; break;
            default: effect=0x2b18; break;
            }
            break;
        case 1024: effect=0x2b00; break;
        case 2048: effect=0x2afe; break;
        case 0x20000: effect=player_sound_last_footstep_id; break;
        default: effect=0x2af9; break;
        }
        if(i) right=effect;
        else left=effect;
    }
    if(surface!=0x20000) player_sound_last_footstep_id=effect;
    for(i=0;i<4;i++){
        Event *event=&events.e[i];
        if(event->frame>=0 && frame>=0){
            if(frame>=event->frame){
                if(!player_character.triggered[i]){
                    switch(event->side){
                    case 1:
                        player_sound_play((Character *)player_character.character,left,volume,event->gain);
                        player_footprint_request(1);
                        break;
                    case 2:
                        player_sound_play((Character *)player_character.character,right,volume,event->gain);
                        player_footprint_request(0);
                        break;
                    }
                }
                player_character.triggered[i]=1;
            }else player_character.triggered[i]=0;
        }
    }
}

/* SH3_RODATA 0x003beb90 */
/* SH3_RODATA 0x003bebc0 */
/* SH3_RODATA 0x003bebf0 */
/* SH3_RODATA 0x003bec30 */
/* SH3_RODATA 0x003bec60 */
/* SH3_RODATA 0x003beca0 */
void player_sound_update_actions(void)
{
    extern Player_18dbc0 player_character;
    extern u16 player_weapon_loaded_rounds;
    extern u16 player_event_action;
    Anim *anim=character_get_slot_animation_entry(player_character.character,1);
    Sounds ids=player_sound_default_action_ids;
    Timeline plan=player_sound_default_action_cues;
    int alt;
    short frame=character_get_slot_animation_frame(player_character.character,1);
    int i;
    if((unsigned char)game_data_get_costume()==3 && player_is_in_building_b_00()) alt=1;
    else alt=0;
    switch(player_character.upper_action){
    case 41: ids.sound[0]=0x2b45; break;
    case 38:
        if(player_character.character->damage.type==2){
            switch(player_weapon_type){
            case 5: case 13: case 14: ids.sound[0]=0x2b20; break;
            case 9: ids.sound[0]=0x2b2f; break;
            case 6: ids.sound[0]=0x2b22; break;
            case 7: ids.sound[0]=0x2b1f; break;
            case 1: case 2: case 3: case 4: case 8: case 10:
            case 15: case 16: case 17: case 18: ids.sound[0]=0x2b1e; break;
            case 0: default: ids.sound[0]=0x2b2d; break;
            }
        }else{
            switch(player_weapon_type){
            case 9: ids.sound[0]=0x2b2f; break;
            default: ids.sound[0]=0x2b2d; break;
            }
        }
        break;
    case 30: ids.sound[0]=0x2b30; break;
    case 7:
        switch(player_weapon_type){
        case 10: ids.sound[0]=0x2b3c; break;
        case 1: case 15: ids.sound[0]=0x2b38; break;
        case 2: ids.sound[0]=0x2b39; break;
        case 3: case 16: case 17: case 18: ids.sound[0]=0x2b3a; break;
        }
        break;
    case 37:
        switch(player_weapon_type){
        case 0:
            switch(anim->id){
            case 0xd1: case 0xd2: ids.sound[0]=0x2b51; break;
            case 0xd3: ids.sound[0]=0x2b50; break;
            }
            break;
        case 3: ids.sound[0]=0x2b43; break;
        case 2: ids.sound[0]=0x2b2b; break;
        case 8:
            if(player_weapon_loaded_rounds && anim->id==0x151){
                ids.sound[0]=0x2b1d;
                ids.sound[1]=((math_random_int()>>10)&1)?0x2b0a:0x2b0b;
            }
            if(anim->id==0x152) ids.sound[1]=((math_random_int()>>10)&1)?0x2b0a:0x2b0b;
            break;
        case 5: case 13: case 14:
            switch(anim->id){
            case 0x12f: ids.sound[0]=0x2b25; ids.sound[1]=0x2b0a; break;
            case 0x12e: ids.sound[0]=0x2b13; ids.sound[1]=0x2b0b; break;
            default: ids.sound[0]=0x2b13; ids.sound[1]=player_melee_chain_step==2?0x2b0b:0x2b0a; break;
            }
            ids.sound[2]=0x2b20;
            break;
        case 7:
            ids.sound[0]=0x2b10;
            if(alt) ids.sound[1]=0x3459;
            else ids.sound[1]=((math_random_int()>>10)&1)?0x2b0a:0x2b0b;
            ids.sound[2]=0x2b1f;
            break;
        case 6:
            switch(anim->id){
            case 0x13f: ids.sound[0]=0x2b26; break;
            case 0x143: ids.sound[0]=0x2b27; break;
            default: ids.sound[0]=0x2b11; break;
            }
            ids.sound[1]=((math_random_int()>>10)&1)?0x2b0a:0x2b0b;
            ids.sound[2]=0x2b22;
            break;
        case 9:
            ids.sound[0]=ids.sound[2]=ids.sound[3]=0x2b2e;
            ids.sound[1]=0x2b2f;
            break;
        case 4:
            ids.sound[0]=0x2b12;
            switch(anim->id){
            case 0x11f: ids.sound[1]=0x2b0b; break;
            default: ids.sound[1]=player_melee_chain_step==2?0x2b0b:0x2b0a; break;
            }
            ids.sound[2]=0x2b1e;
            break;
        }
        break;
    case 26: ids.sound[0]=0x2b02; ids.sound[1]=0x2b31; break;
    case 28: ids.sound[0]=0x2b02; break;
    case 25: case 24: {
        int material;
        if(player_character.upper_action==25){
            if(player_character.right==1) material=player_character.joint_21_ground_surface->material;
            else material=player_character.joint_27_ground_surface->material;
        }else{
            if(player_character.left==1) material=player_character.joint_27_ground_surface->material;
            else material=player_character.joint_21_ground_surface->material;
        }
        switch(material){
        case 4096: ids.sound[0]=0x2b02; break;
        case 1: ids.sound[0]=0x2b02; break;
        case 2: ids.sound[0]=0x2b08; break;
        case 4: ids.sound[0]=0x2b06; break;
        case 8: ids.sound[0]=0x2b05; break;
        case 16: ids.sound[0]=0x2b08; break;
        case 32: ids.sound[0]=0x2b03; break;
        case 64: ids.sound[0]=0x2b05; break;
        case 128: ids.sound[0]=0x2b02; break;
        case 256: ids.sound[0]=0x2b07; break;
        case 512: ids.sound[0]=0x2b03; break;
        case 1024: ids.sound[0]=0x2b04; break;
        case 2048: ids.sound[0]=0x2b03; break;
        default: ids.sound[0]=0x2b02; break;
        }
        break;
    }
    case 45: ids.sound[0]=0x2b19; break;
    case 32: case 33: case 34:
        switch(player_character.contact->material){
        case 1: ids.sound[0]=0x2b1a; break;
        case 32: case 512: case 2048: ids.sound[0]=0x2b1c; break;
        case 128: ids.sound[0]=0x2b1b; break;
        case 2: case 4: case 8: case 16: case 64: case 256: case 1024: case 4096:
        default: ids.sound[0]=0x2b1a; break;
        }
        break;
    case 4: ids.sound[0]=0x2b09; break;
    case 36: ids.sound[0]=alt?0x345b:0x2b0e; break;
    case 35:
        switch(anim->id){
        case 0x200: case 0x201: case 0x204: case 0x205: case 0x208: case 0x209:
        case 0x20a: case 0x20b: return;
        }
        if(player_character.character->damage.type){
            switch(player_damage_reaction){
            case 5: case 12: ids.sound[0]=0x2b35; ids.sound[2]=0x2b3e; break;
            case 1: case 3: ids.sound[0]=0x2b3d; break;
            case 2: case 4: ids.sound[0]=0x2b34; break;
            }
            switch(player_character.character->damage.type){
            case 2: ids.sound[1]=0x2b33; break;
            case 7: ids.sound[1]=0x2b32; break;
            default:
                switch(player_character.character->damage.attack){
                case 0xda:
                    if(player_character.room_number==37) ids.sound[0]=0x3010;
                    if(player_character.room_number==234) ids.sound[0]=0x2b46;
                    break;
                default:
                    if((math_random_int()>>10)&1) ids.sound[1]=alt?0x3458:0x2b0c;
                    else ids.sound[1]=alt?0x345a:0x2b0d;
                    break;
                }
                break;
            }
        }
        break;
    case 40:
        switch(player_event_action){
        case 7: ids.sound[0]=0x313a; break;
        case 10: case 9: ids.sound[0]=ids.sound[1]=ids.sound[2]=ids.sound[3]=0x2af8; break;
        case 15:
            switch(anim->id){
            case 0xf9: ids.sound[0]=0x2b15; break;
            case 0x10d: ids.sound[0]=0x2b29; break;
            case 0x113: ids.sound[0]=0x2b40; break;
            case 0x156: ids.sound[0]=0x2b15; break;
            }
            break;
        }
        break;
    default: return;
    }
    switch(player_character.upper_action){
    case 41:
        if(anim->id==0xcc){ plan.cue[0].frame=8; plan.cue[0].volume=1.0f; }
        break;
    case 4:
        plan.cue[0].frame=2;
        plan.cue[0].volume=player_tiredness/player_max_tiredness;
        break;
    case 30: case 36:
        plan.cue[0].frame=1; plan.cue[0].volume=1.0f;
        break;
    case 38:
        plan.cue[0].frame=0; plan.cue[0].volume=0.8f;
        break;
    case 7:
        plan.cue[0].volume=0.5f;
        switch(player_weapon_type){
        case 10: plan.cue[0].frame=8; break;
        case 1: case 15: plan.cue[0].frame=8; break;
        case 2: plan.cue[0].frame=8; break;
        case 3: case 16: case 17: case 18: plan.cue[0].frame=8; break;
        }
        break;
    case 37:
        switch(player_weapon_type){
        case 0:
            switch(anim->id){
            case 0xd1: plan.cue[0].frame=5; break;
            case 0xd2: plan.cue[0].frame=1; break;
            case 0xd3: plan.cue[0].frame=1; break;
            }
            plan.cue[0].volume=1.0f;
            break;
        case 3:
            if(anim->id==0x112){ plan.cue[0].frame=21; plan.cue[0].volume=0.5f; }
            break;
        case 2:
            switch(anim->id){
            case 0x109: case 0x10a: case 0x10b:
                plan.cue[0].frame=22; plan.cue[0].volume=0.5f;
                break;
            }
            break;
        case 8:
            if(player_weapon_loaded_rounds && anim->id==0x151){
                plan.cue[0].frame=15;
                plan.cue[1].frame=15;
                plan.cue[0].volume=1.0f;
                plan.cue[1].volume=1.0f;
            }
            if(anim->id==0x152){ plan.cue[1].frame=15; plan.cue[1].volume=1.0f; }
            break;
        case 4:
            switch(anim->id){
            case 0x11c: case 0x118: plan.cue[0].frame=plan.cue[1].frame=7; break;
            case 0x11d: case 0x119: plan.cue[0].frame=plan.cue[1].frame=2; break;
            case 0x11f: plan.cue[0].frame=plan.cue[1].frame=7; break;
            }
            plan.cue[2].frame=player_attack_hit_scenery?0:127;
            plan.cue[0].volume=0.4f; plan.cue[1].volume=1.0f; plan.cue[2].volume=0.4f;
            break;
        case 5: case 13: case 14:
            switch(anim->id){
            case 0x127: case 0x12b: plan.cue[0].frame=plan.cue[1].frame=10; break;
            case 0x128: case 0x12c: plan.cue[0].frame=plan.cue[1].frame=7; break;
            case 0x12e: plan.cue[0].frame=plan.cue[1].frame=17; break;
            case 0x12f: plan.cue[0].frame=plan.cue[1].frame=12; break;
            }
            plan.cue[2].frame=player_attack_hit_scenery?0:127;
            plan.cue[0].volume=0.6f; plan.cue[1].volume=1.0f; plan.cue[2].volume=0.9f;
            break;
        case 6:
            switch(anim->id){
            case 0x13c: case 0x138: plan.cue[0].frame=plan.cue[1].frame=9; break;
            case 0x13d: case 0x139: plan.cue[0].frame=plan.cue[1].frame=7; break;
            case 0x13f: plan.cue[0].frame=plan.cue[1].frame=9; break;
            case 0x143: plan.cue[0].frame=plan.cue[1].frame=12; break;
            }
            plan.cue[2].frame=player_attack_hit_scenery?0:127;
            plan.cue[0].volume=0.5f; plan.cue[1].volume=1.0f; plan.cue[2].volume=0.7f;
            break;
        case 9:
            switch(anim->id){
            case 0x15b: case 0x15f: plan.cue[0].frame=10; break;
            case 0x15c: case 0x160: plan.cue[0].frame=7; break;
            case 0x163: plan.cue[0].frame=17; plan.cue[2].frame=33; plan.cue[3].frame=51; break;
            case 0x162: plan.cue[0].frame=11; break;
            }
            plan.cue[1].frame=player_attack_hit_scenery?0:127;
            break;
        case 7:
            switch(anim->id){
            case 0x149: case 0x148: plan.cue[0].frame=plan.cue[1].frame=13; break;
            case 0x14a: plan.cue[0].frame=plan.cue[1].frame=24; break;
            }
            plan.cue[2].frame=player_attack_hit_scenery?0:127;
            plan.cue[0].volume=0.8f; plan.cue[1].volume=1.0f; plan.cue[2].volume=0.9f;
            break;
        }
        break;
    case 25: case 24:
        plan.cue[0].frame=0; plan.cue[0].volume=0.5f;
        break;
    case 26:
        plan.cue[1].frame=1; plan.cue[1].volume=0.8f;
        /* Fall through for the common initial cue. */
    case 28:
        plan.cue[0].frame=0; plan.cue[0].volume=0.5f;
        break;
    case 45: {
        Timing t=player_sound_action_45_cue_frames;
        switch(player_attack_kind){
        case 8: plan.cue[0].frame=t.frames[0][player_weapon_animation_group][0]; plan.cue[0].volume=0.7f; break;
        case 7: plan.cue[0].frame=t.frames[1][player_weapon_animation_group][0]; plan.cue[0].volume=0.7f; break;
        }
        break;
    }
    case 32: case 33: case 34:
        plan.cue[0].frame=5; plan.cue[0].volume=0.6f;
        break;
    case 35:
        switch(anim->id){
        case 0x1fe: case 0x1ff: case 0x20c: case 0x20d:
            if(ids.sound[0]) plan.cue[0].frame=0;
            if(ids.sound[1]) plan.cue[1].frame=0;
            if(ids.sound[2]) plan.cue[2].frame=5;
            break;
        default:
            if(ids.sound[0]) plan.cue[0].frame=0;
            if(ids.sound[1]) plan.cue[1].frame=0;
            break;
        }
        plan.cue[0].volume=0.7f; plan.cue[1].volume=1.0f; plan.cue[2].volume=0.7f;
        break;
    case 40:
        switch(player_event_action){
        case 7:
            plan.cue[0].volume=1.0f; plan.cue[0].frame=3;
            break;
        case 10: case 9:
            plan.cue[0].volume=plan.cue[1].volume=plan.cue[2].volume=plan.cue[3].volume=0.4f;
            switch(anim->id){
            case 0x214: plan.cue[0].frame=3; plan.cue[1].frame=13; break;
            case 0x213:
                if(frame<19){ plan.cue[0].frame=8; plan.cue[1].frame=12; plan.cue[2].frame=16; plan.cue[3].frame=13; }
                else{ plan.cue[0].frame=21; plan.cue[1].frame=24; plan.cue[2].frame=28; }
                break;
            case 0x216: plan.cue[0].frame=4; plan.cue[1].frame=9; plan.cue[2].frame=14; plan.cue[3].frame=19; break;
            case 0x218: case 0x217: plan.cue[1].frame=7; plan.cue[2].frame=18; break;
            }
            break;
        case 15: plan.cue[0].frame=3; plan.cue[0].volume=0.5f; break;
        }
        break;
    }
    for(i=0;i<4;i++){
        if(plan.cue[i].frame>=0){
            if(frame>=plan.cue[i].frame){
                if(!player_character.played[i]){
                    player_sound_play(player_character.character,ids.sound[i],0,plan.cue[i].volume);
                }
                player_character.played[i]=1;
            }else player_character.played[i]=0;
        }
    }
}

void player_sound_update_weapon(void)
{
    extern Character *player_character;
    extern unsigned short player_weapon_loaded_rounds;
    unsigned short id=0;
    switch(player_upper_action){
    case 8:
        if(player_current_input[0x2f] && player_current_input[0x29] && !inventory_get_reserve_ammo() && !player_weapon_loaded_rounds){
            switch(player_weapon_type){
            case 1: case 15: id=0x2b16; break;
            case 2: id=0x2b2a; break;
            case 3: case 16: id=0x2b41; break;
            }
            if(id) player_sound_play(player_character,id,0,0.5f);
        }
        break;
    }
    if(player_weapon_type==10 && battle_is_player_attacking()){
        if(!player_weapon_10_sound_handle){
            player_weapon_10_sound_volume=0.8f;
            player_weapon_10_sound_handle=player_sound_play(player_character,0x2b3b,0,player_weapon_10_sound_volume);
        } else {
            player_weapon_10_sound_volume=0.8f>player_weapon_10_sound_volume+frame_get_seconds()?player_weapon_10_sound_volume+frame_get_seconds():0.8f;
            sound_se_update_at(0x2b3b, player_weapon_10_sound_volume, player_character->position.v, 0, 0, player_weapon_10_sound_handle, 10000.0f);
        }
    } else if(player_weapon_10_sound_handle){
        player_weapon_10_sound_volume=0.0f>player_weapon_10_sound_volume-frame_get_seconds()?0.0f:player_weapon_10_sound_volume-frame_get_seconds();
        sound_se_update_at(0x2b3b, player_weapon_10_sound_volume, player_character->position.v, 0, 0, player_weapon_10_sound_handle, 10000.0f);
        if(player_weapon_10_sound_volume<=0.0f){
            sound_se_stop(0x2b3b,player_weapon_10_sound_handle);
            player_weapon_10_sound_handle=0;
        }
    }
    if(player_beam_weapon_reached_ready_level) player_sound_play(player_character,0x2b0f,0,1.0f);
    if(player_character->damage.attack==0xdd){
        if(player_damage_221_sound_was_played==0.0f){
            player_sound_play(player_character,0x2b46,0,1.0f);
            player_damage_221_sound_was_played+=player_frame_seconds;
        }
    } else player_damage_221_sound_was_played=0.0f;
}

void player_sound_update(void)
{
    int result0;

    result0 = player_lower_has_action_flags(2);
    if (result0 == 0) {
        player_sound_update_footsteps();
    }
    player_sound_update_actions();
    player_sound_update_weapon();
    radio_noise_update();
}
