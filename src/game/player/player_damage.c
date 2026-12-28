/* player/player_damage: 0x0018b380 to 0x0018b4c0. The grouping is likely. */

#include "game/player/player_damage.h"
#include "game/combat/difficulty_scale.h"
#include "game/event/event_main.h"
#include "game/item/bait_object.h"
#include "game/main/result_statistics.h"
#include "game/player/player_access.h"
#include "game/player/player_action_requests.h"
#include "game/player/player_body_update.h"

typedef struct {
    char pad0[0x178];
    float damage_amount;
    float hit_force;
} Obj;
/* Inferred damage and health update. Attack kinds and event flags
   provisional. Expects a nonzero maximum health. */
typedef struct {
    int data[92];
    unsigned short hit_attack,hit_type;
    int extra;
    float damage_amount,hit_force;
    int hit;
    unsigned char state,info[3];
    unsigned short hit_state,hit_count;
    float recent_damage,parameters[3],health,max_health,health_percent;
} Actor;

extern void flags_clear_bits(int *,int);
extern int player_get_weapon(void);
extern void battle_collect_player_hits(Actor *);
extern float * volatile player_character_alt;
extern Obj *player_character;
extern unsigned char player_action_substep;
extern int player_upper_action_flags;
extern int player_lower_action_flags;
extern unsigned char player_was_hit_while_guarding;
extern int player_struggle_gauge;
extern float player_saved_health;
extern float player_saved_max_health;
extern float player_last_damage_amount;
extern float player_knockback_strength;
extern unsigned char player_combat_action_is_active;
extern unsigned char player_was_in_combat_action_when_hit;
extern unsigned char player_worn_item_flags;
extern unsigned char player_death_state;
extern unsigned char player_is_reacting_to_damage;
extern unsigned char player_is_damage_immune;
extern unsigned char player_attack_hit_scenery;
extern unsigned char player_attack_has_hit;
extern unsigned char player_discards_all_damage;

void player_damage_boost_if_unready(void)
{
    if(!player_was_in_combat_action_when_hit){
        player_character_alt[0x178/4]*=1.5f;
        player_character_alt[0x17c/4]*=1.3f;
    }
}

void player_damage_reduce_guarded(void) {
    if (player_worn_item_flags & 4) {
        player_character->damage_amount *= 0.0f;
        player_character->hit_force *= 0.0f;
    } else {
        switch (player_get_weapon()) {
        case 0:
            player_character->damage_amount *= 0.1f;
            player_character->hit_force *= 0.7f;
            break;
        default:
            player_character->damage_amount *= 0.05f;
            player_character->hit_force *= 0.4f;
            break;
        }
    }
}

void player_apply_damage(Actor *p)
{
    int source;
    battle_collect_player_hits(p);
    if(player_discards_all_damage){
        p->hit_state=0;
        p->damage_amount=0;
        p->hit_force=0;
    }
    switch(p->state){
    case 2: case 3: player_attack_hit_scenery=1; break;
    default: player_attack_hit_scenery=0; break;
    }
    if(p->state && !player_attack_has_hit && player_action_substep==2) player_attack_has_hit=1;
    if(!p->state && player_attack_has_hit) player_attack_has_hit=0;
    source=p->hit_state;
    if(source && !player_is_damage_immune && !player_death_state && !player_is_reacting_to_damage){
        int notify;
        player_was_in_combat_action_when_hit=player_combat_action_is_active;
        if(player_is_guarding_hit(source)){
            player_damage_reduce_guarded();
            player_was_hit_while_guarding=1;
        }else{
            player_damage_boost_if_unready();
            player_damage_reduce_by_armor();
            switch(p->hit_attack){
            case 0xdb: case 0xdc:
                if(!difficulty_can_die_to_hazard()) break;
            case 94: case 95: case 96: case 97: case 99:
                if(difficulty_has_instant_death()){
                    p->health=0;
                    player_death_state=1;
                }else if(p->health<=0) player_death_state=1;
                break;
            case 100: case 0xdf: break;
            default: if(p->health<=0) player_death_state=1; break;
            }
            player_was_hit_while_guarding=0;
            player_is_reacting_to_damage=1;
            flags_set_bits(&player_lower_action_flags,1);
            flags_set_bits(&player_upper_action_flags,1);
        }
        p->health-=p->damage_amount;
        p->recent_damage+=p->damage_amount;
        result_add_damage(p->damage_amount);
        player_knockback_strength=p->hit_force;
        player_last_damage_amount=p->damage_amount;
        p->damage_amount=0;
        switch(p->hit_attack){
        case 0xdf:
            player_is_reacting_to_damage=0;
            flags_clear_bits(&player_lower_action_flags,1);
            flags_clear_bits(&player_upper_action_flags,1);
            break;
        case 0xde: case 0xdd:
            if(p->health>0){
                player_is_reacting_to_damage=0;
                flags_clear_bits(&player_lower_action_flags,1);
                flags_clear_bits(&player_upper_action_flags,1);
            }else player_death_state=1;
            break;
        }
        notify=1;
        switch(p->hit_attack){
        case 0xdf: case 0xde: if(!player_death_state) notify=0; break;
        }
        if(notify){
            player_clear_event_action();
            event_request_cancel();
        }
    }else if(source && p->damage_amount>0){
        player_damage_boost_if_unready();
        player_damage_reduce_by_armor();
        p->health-=p->damage_amount;
        if(p->hit_type==8 && p->health<=0 && !player_death_state){
            flags_set_bits(&player_lower_action_flags,1);
            flags_set_bits(&player_upper_action_flags,1);
            player_struggle_gauge=0;
            player_death_state=1;
        }
        p->recent_damage+=p->damage_amount;
        result_add_damage(p->damage_amount);
        player_last_damage_amount=p->damage_amount;
        p->damage_amount=0;
    }
    p->health=p->health<0?0:p->health>p->max_health?p->max_health:p->health;
    p->health_percent=100*p->health/p->max_health;
    player_saved_health=p->health;
    player_saved_max_health=p->max_health;
}
