/* input/player_vibration: 0x0018f2f0 to 0x0018f2f0. The grouping is likely. */

#include "character.h"
#include "game/input/player_vibration.h"
#include "game/input/pad_manager.h"
#include "game/player/player_status.h"

/* Inferred event and animation fields. Table entries and indices are assumed valid. 001ddaf0 mode 1 ignores a2. */
typedef struct { unsigned short id; signed char immediate,frame; } Trigger;
typedef struct { Trigger slot[4]; } Queue;
typedef struct { void *cues[50]; } List;

typedef struct { Character *character; unsigned char fields[0x3c0]; unsigned char sent[4]; } Player;

extern int option_get_vibration(void);
extern float math_random_float(void);
extern int character_get_slot_animation_frame(Character *,int);
extern unsigned short *character_get_slot_animation_entry(Character *,int);
extern char player_vibration_health_10_set[];
extern char player_vibration_health_25_set[];
extern char player_vibration_health_50_set[];
extern char player_vibration_beam_ready_set[];
extern List player_vibration_set_table;
extern Queue player_vibration_empty_triggers;
extern unsigned event_flags_864;
extern Player player_character;
extern int player_upper_action;
extern short player_beam_weapon_reached_ready_level;
extern unsigned char player_weapon_animation_group;
extern unsigned short player_attack_id;
extern unsigned short player_event_action;
extern unsigned char player_has_back_to_ledge;
extern unsigned char player_weapon_type;
extern unsigned char player_death_state;
extern unsigned char player_damage_reaction;
extern unsigned char player_attack_hit_scenery;
extern unsigned char player_attack_has_hit;

/* SH3_RODATA 0x003becf0 */
/* SH3_RODATA 0x003bed10 */
/* SH3_RODATA 0x003bed40 */
void player_vibration_update(Character *actor)
{
    float level=player_character.character->health_percent;
    List list=player_vibration_set_table;
    if(option_get_vibration()){
        unsigned short *info=character_get_slot_animation_entry(player_character.character,1);
        Queue q=player_vibration_empty_triggers;
        short frame=character_get_slot_animation_frame(player_character.character,1);
        int i;
        switch(player_upper_action){
        case 0x26: q.slot[0].id=39; q.slot[0].frame=0; break;
        case 0x1a: q.slot[0].id=38; q.slot[0].frame=0; break;
        case 0x20: case 0x21: case 0x22: q.slot[0].id=42; q.slot[0].frame=4; break;
        case 0x27: q.slot[0].id=40; q.slot[0].frame=8; break;
        case 0x1c:
            if(!(actor->position.v[1]<actor->ground_height-100.0f)){
                q.slot[0].id=41; q.slot[0].frame=6;
            }
            break;
        case 0x24:
            q.slot[0].id=11; q.slot[0].frame=0;
            q.slot[1].id=12;
            q.slot[2].id=13; q.slot[3].id=14;
            q.slot[1].frame=0;
            if(player_damage_reaction==13){
                switch(player_has_back_to_ledge){
                case 0:
                    switch(player_weapon_animation_group){
                    case 0: case 2: q.slot[2].frame=14; q.slot[3].frame=19; break;
                    case 1: q.slot[2].frame=7; q.slot[3].frame=15; break;
                    }
                    break;
                case 1:
                    switch(player_weapon_animation_group){
                    case 0: q.slot[2].frame=17; q.slot[3].frame=22; break;
                    case 1: case 2: q.slot[2].frame=12; q.slot[3].frame=17; break;
                    }
                    break;
                }
            }
            break;
        case 0x23:
            switch(player_damage_reaction){
            case 1: case 3: q.slot[0].id=player_character.character->damage.type==2?10:8; q.slot[0].frame=0; break;
            case 2: case 4: q.slot[0].id=player_character.character->damage.type==2?10:9; q.slot[0].frame=0; break;
            case 5: case 12:
                q.slot[0].id=5; q.slot[0].frame=4;
                q.slot[1].id=player_character.character->damage.type==2?10:9; q.slot[1].frame=0;
                break;
            case 7: q.slot[0].id=10; q.slot[0].frame=0; break;
            case 15: q.slot[0].id=38; q.slot[0].frame=0; break;
            case 9: q.slot[0].id=10; q.slot[0].frame=0; break;
            case 10:
                if(math_random_float()<0.05f){
                    q.slot[1].id=6;
                    q.slot[1].frame=frame;
                    player_character.sent[1]=0;
                }
                q.slot[0].id=7;
                q.slot[0].immediate=1;
                break;
            }
            break;
        case 0x25:
            switch(player_weapon_type){
            case 1: case 15:
                switch(player_attack_id){
                case 1: case 0x46: q.slot[0].id=28; q.slot[0].frame=5; break;
                case 2: case 0x47: q.slot[0].id=28; q.slot[0].frame=0; break;
                case 3: case 0x48: q.slot[0].id=29; q.slot[0].frame=17; break;
                }
                break;
            case 3: case 16: case 17: case 18:
                switch(player_attack_id){
                case 6: case 0x49: case 0x4b: case 0x4c: q.slot[0].id=30; q.slot[0].frame=0; break;
                case 7: case 0x4a: q.slot[0].id=31; q.slot[0].frame=15; break;
                }
                break;
            case 2:
                switch(player_attack_id){
                case 4: q.slot[0].id=32; q.slot[0].frame=0; break;
                case 5: q.slot[0].id=33; q.slot[0].frame=13; break;
                }
                break;
            case 8:
                q.slot[0].id=27;
                q.slot[2].id=26;
                switch(player_attack_id){
                case 0x25: q.slot[1].id=35; q.slot[1].frame=15; break;
                case 0x26: q.slot[1].id=34; q.slot[1].frame=15; break;
                }
                q.slot[0].frame=13;
                q.slot[2].frame=player_attack_hit_scenery?0:127;
                break;
            case 4:
                q.slot[0].id=27;
                q.slot[1].id=25;
                q.slot[2].id=26;
                switch(*info){
                case 0x11c: case 0x118: q.slot[0].frame=6; break;
                case 0x11d: case 0x119: q.slot[0].frame=1; break;
                case 0x11f: q.slot[0].frame=4; break;
                }
                q.slot[1].frame=player_attack_has_hit?0:127;
                q.slot[2].frame=player_attack_hit_scenery?0:127;
                break;
            case 5: case 13: case 14:
                q.slot[0].id=21;
                q.slot[1].id=19;
                q.slot[2].id=20;
                q.slot[3].id=20;
                switch(*info){
                case 0x127: case 0x12b: q.slot[0].frame=15; break;
                case 0x128: case 0x12c: q.slot[0].frame=7; break;
                case 0x12e: q.slot[0].frame=15; break;
                case 0x12f: q.slot[0].frame=10; break;
                }
                q.slot[1].frame=q.slot[2].frame=player_attack_has_hit?0:127;
                q.slot[3].frame=player_attack_hit_scenery?0:127;
                break;
            case 6:
                q.slot[0].id=17;
                q.slot[1].id=15;
                q.slot[2].id=16;
                switch(*info){
                case 0x13c: case 0x138: q.slot[0].frame=14; break;
                case 0x13d: case 0x139: q.slot[0].frame=7; break;
                case 0x13f: q.slot[0].frame=7; break;
                case 0x143: q.slot[0].frame=10; break;
                }
                q.slot[1].frame=player_attack_has_hit?0:127;
                q.slot[2].frame=player_attack_hit_scenery?0:127;
                break;
            case 7:
                q.slot[0].id=24;
                q.slot[1].id=22;
                q.slot[2].id=23;
                q.slot[3].id=23;
                switch(*info){
                case 0x149: case 0x148: q.slot[0].frame=13; break;
                case 0x14a: q.slot[0].frame=22; break;
                }
                q.slot[1].frame=q.slot[2].frame=player_attack_has_hit?0:127;
                q.slot[3].frame=player_attack_hit_scenery?0:127;
                break;
            case 10: q.slot[0].id=18; q.slot[0].immediate=1; break;
            }
            break;
        case 0x2d:
            switch(player_attack_id){
            case 0x4d: case 0x4e: case 0x4f: q.slot[0].id=8; q.slot[0].frame=6; break;
            case 0x50: case 0x51: case 0x52: q.slot[0].id=9; q.slot[0].frame=5; break;
            }
            break;
        case 0x28:
            switch(player_event_action){
            case 15: q.slot[0].id=29; q.slot[0].frame=2; break;
            case 7: q.slot[0].id=43; q.slot[0].frame=4; break;
            }
            break;
        }
        for(i=0;i<4;i++){
            if(q.slot[i].immediate){
                int id=((volatile Trigger *)&q.slot[i])->id;
                pad_vibration_play(0,1.0f,list.cues[id]);
            }
            else if(q.slot[i].frame>=0){
                if(frame>=q.slot[i].frame){
                    if(!player_character.sent[i]) pad_vibration_play(0,1.0f,list.cues[q.slot[i].id]);
                    player_character.sent[i]=1;
                } else player_character.sent[i]=0;
            }
        }
        if(player_beam_weapon_reached_ready_level) pad_vibration_play(0,1.0f,player_vibration_beam_ready_set);
        if(!((event_flags_864>>29)&1) && !player_death_state){
            if(level<=10.0f) pad_vibration_play(0,1.0f,player_vibration_health_10_set);
            else if(level<=25.0f) pad_vibration_play(0,1.0f,player_vibration_health_25_set);
            else if(level<=50.0f) pad_vibration_play(0,1.0f,player_vibration_health_50_set);
        }
    }
    player_add_attack_tiredness();
}
