/* unknown/room_height_overrides: 0x002a33e0 to 0x002a37d0. The grouping is a guess. */

#include "game/unknown/room_height_overrides.h"
#include "game/cutscene/cutscene_play.h"
#include "game/cutscene/cutscene_stream.h"
#include "game/lighting/map_shadow.h"
#include "game/lighting/shadow_volume.h"

extern void character_get_position(float *,int,int);
extern float map_shadow_stage_18_light_range;

void map_shadow_apply_room_override(float *obj)
{
    int stage,room;
    int scene=cutscene_get_id();
    shadow_get_stage_and_room(&stage,&room);
    if(scene){
        float t=cutscene_get_frame();
        if(t==0) t=cutscene_stream_get_frame();
        switch(scene){
        case 66:
            if((t>927 && t<1163)||(t>2192 && t<2493)) obj[1]=7000;
            else if((t>1162 && t<2193)||(t>4292 && t<4683)||(t>5232 && t<5356)) obj[1]=100;
            else if((t>4682 && t<5233)||t>5355) obj[1]=3650;
            else obj[1]=5000;
            obj[5]-=1400;
            break;
        case 11:
            map_shadow_claim_part_table(34);
            map_shadow_move_part(34, 0, 2);
            map_shadow_move_part(34, 1, 3);
            map_shadow_move_part(34, 2, 4);
            break;
        }
    }else{
        switch(stage){
        case 2:
            switch(room){
            case 18:
                map_shadow_claim_part_table(18);
                map_shadow_move_part(18, 0, 1);
                map_shadow_disable_second_pass();
                obj[1]=3000;
                break;
            case 34:{
                float pos[4];
                map_shadow_claim_part_table(34);
                map_shadow_move_part(34, 0, 2);
                map_shadow_move_part(34, 1, 3);
                map_shadow_move_part(34, 2, 4);
                character_get_position(pos,256,0);
                if(pos[0]>52900) map_shadow_disable_second_pass();
                break;
            }}
            break;
        case 18: obj[1]=map_shadow_stage_18_light_range; break;
        case 19: switch(room){ case 30: obj[5]-=100; break; } break;
        }
    }
}

/* Signature and global addresses provisional. */  void map_shadow_disable_second_pass(void) { *(short *)0x1f274a4 = 0; }
