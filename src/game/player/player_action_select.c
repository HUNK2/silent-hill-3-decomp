/* player/player_action_select: 0x0018b9c0 to 0x0018bb40. The grouping is a guess. */

#include "game/player/player_action_select.h"
#include "game/map/room_lookup.h"

typedef struct {
    unsigned char pad0[0x28];
    signed char attack_held;
    signed char attack_pressed;
    signed char forward_attack;
} Obj;

extern unsigned char player_weapon_select_attack_kind(int, int, int, int);
extern void character_get_slot_animation_entry(int, int);
extern Obj *player_current_input;
extern int player_room_number;
extern unsigned char player_weapon_animation_group;
extern unsigned char *player_downed_enemy;
extern unsigned short player_weapon_loaded_rounds;
extern unsigned short player_attack_id;
extern unsigned char player_is_aiming_at_target;
extern unsigned char player_weapon_type;
extern unsigned char player_attack_kind;
extern unsigned char player_attack_kind_alt[];

void player_select_attack_kind(char *arg0, int arg1) {
    int type;
    int one = 1;
    Obj *o;
    character_get_slot_animation_entry((int)arg0, 1);
    o = player_current_input;
    type = 0;
    if (o->attack_pressed != 0) type = 1;
    if (o->attack_held != 0) type = 2;
    if (o->forward_attack != 0) type = 3;
    if (arg1 == one) {
        if (type != 0)
            type = one;
    }
    if (type != 0) {
        player_attack_kind_alt[arg1] = player_weapon_select_attack_kind(player_weapon_type, player_is_aiming_at_target, type, player_weapon_loaded_rounds);
    }
}

/* SH3_RODATA 0x003bea70 */
void player_select_downed_attack(void *unused1)
{
    unsigned char *p=player_downed_enemy;
    switch (*(unsigned short *)(p+12)) {
    case 0x201:
        if (*(int *)(p+0xc4)==7) player_attack_kind=7;
        else player_attack_kind=8;
        break;
    case 0x200:
    case 0x203:
    case 0x205:
    case 0x206:
    case 0x20a:
    case 0x20b:
        player_attack_kind=8;
        break;
    case 0x202:
    case 0x204:
    case 0x207:
    case 0x208:
    case 0x209:
    default:
        player_attack_kind=7;
        break;
    }
    switch(player_attack_kind){
    case 7:
        player_attack_id=player_weapon_animation_group+0x4d;
        break;
    case 8:
        player_attack_id=player_weapon_animation_group+0x50;
        break;
    }
}

int player_is_in_building_b_00(void) { return map_room_get_section(player_room_number)!=15 ? 0 : 1; }
