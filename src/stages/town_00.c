/* Stage file town_00. */

#include "stages/town_00.h"
#include "game/combat/battle_interface.h"
#include "game/event/event_common.h"
#include "game/lighting/background_light.h"
#include "game/player/player_access.h"
#include "game/save/game_data.h"

extern int character_delete(int, unsigned short);
extern void *character_find(short, short);
extern float player_move_to_point(void *);
extern unsigned event_flags_544;
extern float town_00_not_needed_retreat_position[4];
extern float town_00_wrong_way_retreat_position[4];
extern int town_00_placed_enemy_ids[];
extern int town_00_turn_back_step;
extern int town_00_room_is_started;

int town_00_turn_back_not_needed(void)
{
    int result=0;
    switch(town_00_turn_back_step){
    case 0:
        if(player_request_event_action(2)) ++town_00_turn_back_step;
        break;
    case 1:
        if(!event_show_message(0x1a)) break;
        player_get_position_xz(town_00_not_needed_retreat_position,town_00_not_needed_retreat_position+2);
        town_00_not_needed_retreat_position[1]=0.0f;
        town_00_not_needed_retreat_position[0]+=1000.0f;
        if(town_00_not_needed_retreat_position[2]>83500.0f) town_00_not_needed_retreat_position[2]=83500.0f;
        ++town_00_turn_back_step;
    case 2:
        player_move_to_point(town_00_not_needed_retreat_position);
        if(player_try_finish_move_to_point()){
            player_clear_event_action();
            result=1;
            town_00_turn_back_step=0;
        }
        break;
    }
    return result;
}

int town_00_turn_back_wrong_way(void)
{
    int result=0;
    switch(town_00_turn_back_step){
    case 0:
        if(player_request_event_action(2)) ++town_00_turn_back_step;
        break;
    case 1:
        if(!event_show_message(0x19)) break;
        player_get_position_xz(town_00_wrong_way_retreat_position,town_00_wrong_way_retreat_position+2);
        town_00_wrong_way_retreat_position[1]=0.0f;
        town_00_wrong_way_retreat_position[0]-=1000.0f;
        ++town_00_turn_back_step;
    case 2:
        player_move_to_point(town_00_wrong_way_retreat_position);
        if(player_try_finish_move_to_point()){
            player_clear_event_action();
            result=1;
            town_00_turn_back_step=0;
        }
        break;
    }
    return result;
}

void town_00_remove_extra_one(void)
{
    int count = 0;
    int *entry;
    for (entry = town_00_placed_enemy_ids; *entry; ++entry) {
        void *actor = character_find(0x200, *entry);
        if (actor) {
            int level;
            if (!battle_is_character_dead(actor)) ++count;
            if (*entry == 0x101 || *entry == 0x102) continue;
            level = game_data_get_action_level();
            switch (level) {
            case 1:
                break;
            case 2:
                if (!((event_flags_544 >> 3) & 1)) character_delete(0x200, *entry);
                break;
            default:
                if (level >= 3 && (!((event_flags_544 >> 3) & 1) || count > 3))
                    character_delete(0x200, *entry);
                break;
            }
        }
    }
}

void town_00_enter_room(void)
{
    town_00_turn_back_step = 0;
    town_00_room_is_started = 0;
}

 void town_00_start_room(void) {
    town_00_room_is_started=0x1; town_00_remove_extra_one(); }

void town_00_update_room(void)
{
    if(!town_00_room_is_started) town_00_start_room();
    if((event_flags_544>>3)&1) environment_set_town_alternate();
    else environment_set_town();
}
