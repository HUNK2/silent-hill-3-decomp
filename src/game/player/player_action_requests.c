/* player/player_action_requests: 0x0014f3c0 to 0x00150c00. The grouping is likely. */

#include "basic.h"
#include "game/player/player_action_requests.h"
#include "game/combat/battle_attack_queue.h"
#include "game/combat/difficulty_scale.h"
#include "game/combat/player_weapon.h"
#include "game/player/player_action_select.h"
#include "game/player/player_body_update.h"
#include "game/player/player_status.h"

typedef struct S14f S14f;

struct S14f {
    char pad[5];
    signed char run_button;
    char reserved06[0x27];
    signed char run_on;
};
/* Inferred input gate and state transition masks. */
typedef struct { int data[112]; unsigned status_flags; } Actor;
struct Sub1505 {
    char pad0[0x2c];
    signed char run_pressed;
    char pad2d[0x2];
    signed char aim_held;
};
 struct S { long long x,y; };
/* Silent Hill 3 (SLUS_206.22) — 100% RAW BYTE-FOR-BYTE MATCH
 * Function: flags_set_bits_64 @ 0x001509f0 (16 bytes)
 * Compiler: mwcps2-3.0.3-020716 (-O4,p)
 * Matched by: Serpentine-27B v2.1 (Solo Best-of-6)
 * SHA256(.text): 504cec96aadcadb7814827db2d3997c4a93b39a8753a5390f59a6feb1c25003b
 */

typedef unsigned long ulong;

typedef int bool;

#ifndef NULL
#define NULL ((void *)0)
#endif

extern int player_lower_can_start_late_action(unsigned long long mask);
extern unsigned char player_upper_action_mask_table[];
extern unsigned char player_lower_action_mask_table[];
extern int player_character;
extern float player_frame_seconds;
extern float player_run_button_held_seconds;
extern int player_run_button_held_seconds_alt;
extern signed char player_lower_action_step;
extern signed char player_upper_action_step;
extern int player_upper_action;
extern int player_upper_action;
extern int player_lower_action;
extern int player_lower_action;
extern int player_previous_upper_action;
extern int player_previous_lower_action;
extern int player_is_slowed_by_armor;
extern Actor *player_battle_target;
extern int player_downed_enemy;
extern float player_auto_ready_delay_seconds;
extern unsigned short player_attack_id;
extern short player_attack_id_alt;
extern unsigned short player_event_action;
extern unsigned char player_wall_is_close_ahead;
extern unsigned char player_weapon_type;
extern unsigned char player_weapon_type;
extern unsigned char player_attack_kind;
extern unsigned char player_melee_chain_step;
extern struct Sub1505 *player_current_input_alt;
extern S14f *player_current_input;

int player_try_event_action(void)
{
    unsigned int state = player_event_action;
    if (state != 0) {
        if ((unsigned short)state != 12) {
            if (player_lower_action != 40) {
                player_lower_set_action(40);
                player_lower_load_action_masks(40);
                player_upper_set_action(40);
                player_upper_load_action_masks(40);
            }
            return 1;
        }
    } else {
        return 0;
    }
    return 0;
}

int player_try_ledge_fall(void) {
    if (player_is_ledge_dropping() != 0) {
        if (player_lower_can_start_action(0x10000000) != 0 || player_lower_can_start_late_action(0x10000000) != 0) {
            player_lower_set_action(0x1c);
            player_lower_load_action_masks(0x1c);
            player_upper_set_action(0x1c);
            player_upper_load_action_masks(0x1c);
        }
        if (player_lower_action == 0x1c) {
            return 1;
        }
    }
    if (player_is_ledge_fall_fatal() != 0) {
        if (player_lower_can_start_action(0x40000000) != 0 || player_lower_can_start_late_action(0x40000000) != 0) {
            player_lower_set_action(0x1e);
            player_lower_load_action_masks(0x1e);
            player_upper_set_action(0x1e);
            player_upper_load_action_masks(0x1e);
        }
        if (player_lower_action == 0x1e) {
            return 1;
        }
    }
    return 0;
}

int player_try_death(void)
{
    if (player_is_death_pending()) {
        if (player_lower_can_start_action(0x1000000000ULL) || player_lower_can_start_late_action(0x1000000000ULL)) {
            player_lower_set_action(0x24);
            player_lower_load_action_masks(0x24);
            player_upper_set_action(0x24);
            player_upper_load_action_masks(0x24);
        }
        if (player_lower_action == 0x24)
            return 1;
    }
    return 0;
}

int player_try_ledge_recover(void) {
    if (player_is_ledge_recovering()) {
        if (player_lower_can_start_action(0x08000000) || player_lower_can_start_late_action(0x08000000)) {
            player_lower_set_action(0x1b);
            player_lower_load_action_masks(0x1b);
            player_upper_set_action(0x1b);
            player_upper_load_action_masks(0x1b);
        }
        if (player_lower_action == 0x1b) {
            return 1;
        }
    }
    return 0;
}

int player_try_ledge_balance(void) {
    if (player_is_ledge_balancing()) {
        if (player_lower_can_start_action(0x04000000) || player_lower_can_start_late_action(0x04000000)) {
            player_lower_set_action(0x1a);
            player_lower_load_action_masks(0x1a);
            player_upper_set_action(0x1a);
            player_upper_load_action_masks(0x1a);
        }
        if (player_lower_action == 0x1a) {
            return 1;
        }
    }
    return 0;
}

int player_try_guard_hit(void)
{
    if (player_is_guard_hit()) {
        if (player_lower_can_start_action(0x4000000000ULL) || player_lower_can_start_late_action(0x4000000000ULL)) {
            player_lower_set_action(0x26);
            player_lower_load_action_masks(0x26);
            player_upper_set_action(0x26);
            player_upper_load_action_masks(0x26);
        }
        if (player_lower_action == 0x26)
            return 1;
    }
    return 0;
}

int player_try_place_bait(void)
{
    if (player_can_place_bait()) {
        if (player_lower_can_start_action(0x8000000000ULL) || player_lower_can_start_late_action(0x8000000000ULL)) {
            player_lower_set_action(0x27);
            player_lower_load_action_masks(0x27);
            player_upper_set_action(0x27);
            player_upper_load_action_masks(0x27);
        }
        if (player_lower_action == 0x27)
            return 1;
    }
    return 0;
}

int player_try_damage(void)
{
    if (player_is_damage_pending()) {
        if (player_lower_can_start_action(0x800000000ULL) || player_lower_can_start_late_action(0x800000000ULL)) {
            player_lower_set_action(0x23);
            player_lower_load_action_masks(0x23);
            player_upper_set_action(0x23);
            player_upper_load_action_masks(0x23);
        }
        if (player_lower_action == 0x23)
            return 1;
    }
    return 0;
}

int player_try_wall_hit(void) {
    extern int player_lower_can_start_late_action(unsigned long);
    unsigned long flag;
    int state;
    if (player_can_hit_wall_running()) {
        switch (player_lower_action) {
        case 0xd:
        case 0xe:
        case 0xf:
            flag = 0x100000000UL;
            state = 0x20;
            break;
        case 0x10:
            flag = 0x200000000UL;
            state = 0x21;
            break;
        case 0x11:
            flag = 0x400000000UL;
            state = 0x22;
            break;
        }
        if (player_lower_can_start_action(flag) || player_lower_can_start_late_action(flag)) {
            player_lower_set_action(state);
            player_lower_load_action_masks(state);
            player_upper_set_action(state);
            player_upper_load_action_masks(state);
        }
        if (player_lower_action == state) {
            return 1;
        }
    }
    return 0;
}

int player_try_move_forward(void) {
    if (player_current_input->run_on && !player_wall_is_close_ahead) {
        if (player_is_at_fast_run_speed()) {
            if (player_lower_can_start_action(0x8000) || player_lower_can_start_late_action(0x8000)) {
                player_lower_set_action(0x0f);
                player_lower_load_action_masks(0x0f);
            }
            if (player_lower_action == 0x0f) return 1;
        }
        if (player_should_run_slowly()) {
            if (player_lower_can_start_action(0x2000) || player_lower_can_start_late_action(0x2000)) {
                player_lower_set_action(0x0d);
                player_lower_load_action_masks(0x0d);
            }
            if (player_lower_action == 0x0d) return 1;
        }
        if (player_lower_can_start_action(0x4000) || player_lower_can_start_late_action(0x4000)) {
            player_lower_set_action(0x0e);
            player_lower_load_action_masks(0x0e);
        }
        if (player_lower_action == 0x0e) return 1;
    } else {
        if (player_lower_can_start_action(0x0400) || player_lower_can_start_late_action(0x0400)) {
            player_lower_set_action(0x0a);
            player_lower_load_action_masks(0x0a);
        }
        if (player_lower_action == 0x0a) return 1;
    }
    return 0;
}

int player_try_armed_forward(void)
{
    int lVar1;

    lVar1 = battle_attack_allows_movement(player_attack_id);
    if ((lVar1 != 0) || (player_upper_action != 0x25)) {
        lVar1 = player_lower_can_start_action(0x40000);
        if ((lVar1 != 0) || (lVar1 = player_lower_can_start_late_action(0x40000), lVar1 != 0)) {
            player_lower_set_action(0x12);
            player_lower_load_action_masks(0x12);
        }
        if (player_lower_action == 0x12) {
            return 1;
        }
    }
    return 0;
}

int player_try_move_backward(void) {
    if (player_current_input->run_on && !player_wall_is_close_ahead) {
        if (player_lower_can_start_action(0x00400000) || player_lower_can_start_late_action(0x00400000)) {
            player_lower_set_action(0x16);
            player_lower_load_action_masks(0x16);
        }
        if (player_lower_action == 0x16) {
            return 1;
        }
    } else {
        if (player_lower_can_start_action(0x00200000) || player_lower_can_start_late_action(0x00200000)) {
            player_lower_set_action(0x15);
            player_lower_load_action_masks(0x15);
        }
        if (player_lower_action == 0x15) {
            return 1;
        }
    }
    return 0;
}

int player_try_armed_backward(void)
{
    int lVar1;

    lVar1 = battle_attack_allows_movement(player_attack_id);
    if ((lVar1 != 0) || (player_upper_action != 0x25)) {
        lVar1 = player_lower_can_start_action(0x800000);
        if ((lVar1 != 0) || (lVar1 = player_lower_can_start_late_action(0x800000), lVar1 != 0)) {
            player_lower_set_action(0x17);
            player_lower_load_action_masks(0x17);
        }
        if (player_lower_action == 0x17) {
            return 1;
        }
    }
    return 0;
}

int player_try_move_left(void) {
    if (player_current_input->run_on && !player_wall_is_close_ahead && !player_is_slowed_by_armor) {
        if (player_lower_can_start_action(0x00020000) || player_lower_can_start_late_action(0x00020000)) {
            player_lower_set_action(0x11);
            player_lower_load_action_masks(0x11);
        }
        if (player_lower_action == 0x11) {
            return 1;
        }
    } else {
        if (player_lower_can_start_action(0x1000) || player_lower_can_start_late_action(0x1000)) {
            player_lower_set_action(0x0c);
            player_lower_load_action_masks(0x0c);
        }
        if (player_lower_action == 0x0c) {
            return 1;
        }
    }
    return 0;
}

int player_try_armed_left(void)
{
    int lVar1;

    lVar1 = battle_attack_allows_movement(player_attack_id);
    if ((lVar1 != 0) || (player_upper_action != 0x25)) {
        lVar1 = player_lower_can_start_action(0x100000);
        if ((lVar1 != 0) || (lVar1 = player_lower_can_start_late_action(0x100000), lVar1 != 0)) {
            player_lower_set_action(0x14);
            player_lower_load_action_masks(0x14);
        }
        if (player_lower_action == 0x14) {
            return 1;
        }
    }
    return 0;
}

int player_try_move_right(void) {
    if (player_current_input->run_on && !player_wall_is_close_ahead && !player_is_slowed_by_armor) {
        if (player_lower_can_start_action(0x00010000) || player_lower_can_start_late_action(0x00010000)) {
            player_lower_set_action(0x10);
            player_lower_load_action_masks(0x10);
        }
        if (player_lower_action == 0x10) {
            return 1;
        }
    } else {
        if (player_lower_can_start_action(0x0800) || player_lower_can_start_late_action(0x0800)) {
            player_lower_set_action(0x0b);
            player_lower_load_action_masks(0x0b);
        }
        if (player_lower_action == 0x0b) {
            return 1;
        }
    }
    return 0;
}

int player_try_armed_right(void)
{
    int lVar1;

    lVar1 = battle_attack_allows_movement(player_attack_id);
    if ((lVar1 != 0) || (player_upper_action != 0x25)) {
        lVar1 = player_lower_can_start_action(0x80000);
        if ((lVar1 != 0) || (lVar1 = player_lower_can_start_late_action(0x80000), lVar1 != 0)) {
            player_lower_set_action(0x13);
            player_lower_load_action_masks(0x13);
        }
        if (player_lower_action == 0x13) {
            return 1;
        }
    }
    return 0;
}

int player_try_look_at_focus(void) {
    if (player_current_input->run_button == 1 && (player_lower_action == 2 || player_run_button_held_seconds > 0.5f)) {
        if (player_lower_can_start_action(4) || player_lower_can_start_late_action(4)) {
            player_lower_set_action(2);
            player_lower_load_action_masks(2);
            player_run_button_held_seconds = 0.0f;
        }
        if (player_lower_action == 2) return 1;
    } else if (player_current_input->run_button == 1) {
        player_run_button_held_seconds += player_frame_seconds;
    } else {
        player_run_button_held_seconds = 0.0f;
    }
    return 0;
}

int player_try_look_end(void)
{
    int uVar1;
    int lVar2;

    lVar2 = player_lower_can_start_action(8);
    if (!((lVar2 == 0) && (lVar2 = player_lower_can_start_late_action(8), lVar2 == 0))) {
        player_lower_set_action(3);
        player_lower_load_action_masks(3);
        uVar1 = 1;
    }
    else {
        uVar1 = 0;
    }
    return uVar1;
}

int player_try_tired_idle(void) {
    if (player_is_tired() != 0) {
        if (player_lower_can_start_action(0x10) != 0 || player_lower_can_start_late_action(0x10) != 0) {
            player_lower_set_action(4);
            player_lower_load_action_masks(4);
        }
        if (player_lower_action == 4) {
            return 1;
        }
    }
    return 0;
}

int player_try_long_idle(void) {
    if (player_is_idle_long()) {
        if (player_lower_can_start_action(2ULL) || player_lower_can_start_late_action(2ULL)) {
            player_lower_set_action(1);
            player_lower_load_action_masks(1);
        } else if (player_lower_can_start_action(0x20000000000ULL) || player_lower_can_start_late_action(0x20000000000ULL)) {
            player_lower_set_action(0x29);
            player_lower_load_action_masks(0x29);
        }
        if (player_lower_action == 1) return 1;
        if (player_lower_action == 0x29) return 1;
    }
    return 0;
}

int player_try_idle(void)
{
    if (player_lower_can_start_action(1) || player_lower_can_start_late_action(1)) {
        player_lower_set_action(0);
        player_lower_load_action_masks(0);
    }
    if (player_lower_action == 0)
        return 1;
    return 0;
}

int player_try_ready_weapon(void)
{
    int active=0;
    if(((signed char *)player_current_input)[47])active=1;
    else if(difficulty_can_attack_without_ready() && player_auto_ready_delay_seconds==0 &&
        (((signed char *)player_current_input)[42] || ((signed char *)player_current_input)[40] || ((signed char *)player_current_input)[41]) && !player_downed_enemy){
        player_select_battle_target();
        if(player_battle_target && !(player_battle_target->status_flags&8) && !(player_battle_target->status_flags&16))active=1;
    }
    if(active){
        if(!player_weapon_type){
            switch(player_lower_action){
            case 18: case 23: case 19: case 20:{
                long long mask=1LL<<player_lower_action;
                if(player_upper_action!=player_lower_action){
                    if(player_upper_can_start_action(mask)||player_upper_can_start_late_action(mask)){
                        player_upper_set_action(player_lower_action);
                        player_upper_load_action_masks(player_lower_action);
                    }
                }
                return 0;
            }
            }
        }
        if(player_upper_can_start_action(128)||player_upper_can_start_late_action(128)){
            player_upper_set_action(7);
            player_upper_load_action_masks(7);
        }else if(player_upper_can_start_action(256)||player_upper_can_start_late_action(256)){
            player_upper_set_action(8);
            player_upper_load_action_masks(8);
        }
        if(player_upper_action==7)return 1;
        else if(player_upper_action==8)return 1;
    }
    return 0;
}

int player_try_put_down_weapon(void)
{
    int uVar1;
    int lVar2;

    lVar2 = player_upper_can_start_action(0x200);
    if (!((lVar2 == 0) && (lVar2 = player_upper_can_start_late_action(0x200), lVar2 == 0))) {
        player_upper_set_action(9);
        player_upper_load_action_masks(9);
        uVar1 = 1;
    }
    else {
        uVar1 = 0;
    }
    return uVar1;
}

int player_try_guard(void) {
    struct Sub1505 *v1 = player_current_input_alt;
    if ((v1->run_pressed != 0 && v1->aim_held != 0) || player_upper_action == 0x2a) {
        if (player_upper_can_start_action(0x40000000000UL) != 0 || player_upper_can_start_late_action(0x40000000000UL) != 0) {
            player_upper_set_action(0x2a);
            player_upper_load_action_masks(0x2a);
            player_lower_set_action(0x2a);
            player_lower_load_action_masks(0x2a);
            player_run_button_held_seconds_alt = 0;
        } else if (player_upper_can_start_action(0x100000000000UL) != 0 || player_upper_can_start_late_action(0x100000000000UL) != 0) {
            player_upper_set_action(0x2c);
            player_upper_load_action_masks(0x2c);
            player_lower_set_action(0x2c);
            player_lower_load_action_masks(0x2c);
        }
        if (player_upper_action == 0x2a) {
            return 1;
        }
        if (player_upper_action == 0x2c) {
            return 1;
        }
    }
    return 0;
}

int player_try_guard_end(int unused1)
{
    if (player_upper_can_start_action(0x800ULL << 32) || player_upper_can_start_late_action(0x800ULL << 32)) {
        player_upper_set_action(43);
        player_upper_load_action_masks(43);
        player_lower_set_action(43);
        player_lower_load_action_masks(43);
        return 1;
    }
    return 0;
}

int player_try_attack(int unused1)
{
    int s0 = 0;

    if (!player_is_attack_requested())
        goto inactive;
    switch (player_upper_action) {
    case 7:
        if (((signed char *)player_current_input_alt)[0x2f] != 0) {
            if (player_weapon_type == 7 || player_weapon_type == 2 || player_weapon_type == 0xa ||
                player_weapon_type == 0x12 || player_weapon_type == 0x11 || player_weapon_type == 0x10 ||
                player_weapon_type == 3 || player_weapon_type == 0xf)
                goto low;
            switch (player_weapon_type) {
            case 1:
            low:
                if (player_upper_has_action_flags(0x10))
                    s0 = 1;
                goto after;
            default:
                if (player_upper_can_start_action(0x20ULL << 32) || player_upper_can_start_late_action(0x20ULL << 32))
                    s0 = 1;
                goto after;
            }
        } else {
            if (player_upper_has_action_flags(0x10))
                s0 = 1;
        }
        break;
    default:
        if (player_upper_can_start_action(0x20ULL << 32) || player_upper_can_start_late_action(0x20ULL << 32))
            s0 = 1;
        break;
    }
after:
    if (s0 != 0) {
        player_melee_chain_step = 0;
        player_select_attack_kind((void *)player_character, 0);
        player_attack_id_alt = player_weapon_get_attack_id(player_weapon_type, player_attack_kind, 0) & 0xff;
        player_upper_set_action(0x25);
        player_upper_load_action_masks(0x25);
    }
    if (player_upper_action != 0x25)
        goto inactive;
    return 1;
inactive:
    return 0;
}

int player_try_downed_attack(void)
{
    if (player_can_attack_downed_enemy()) {
        if (player_upper_can_start_action(0x200000000000ULL) || player_upper_can_start_late_action(0x200000000000ULL)) {
            player_upper_set_action(0x2d);
            player_upper_load_action_masks(0x2d);
            player_lower_set_action(0x2d);
            player_lower_load_action_masks(0x2d);
        }
        if (player_lower_action == 0x2d)
            return 1;
    }
    return 0;
}

long long player_get_upper_late_actions(int unused1) {
    extern struct S player_upper_late_action_mask_table[]; return player_upper_late_action_mask_table[player_previous_upper_action].x; }

long long player_get_lower_late_actions(int unused1) {
    extern struct S player_lower_late_action_mask_table[]; return player_lower_late_action_mask_table[player_previous_lower_action].x; }

#define true 1
#define false 0
void
flags_set_bits_64(u64 *dst, const u64 bitm)
{
    *dst |= bitm;
}
#undef true
#undef false

#define true 1
#define false 0
void
flags_set_bits(volatile void *ioaddr, int mask)
{

	*((u32 *)ioaddr) |= (u32)(mask);

	return;
}
#undef true
#undef false

#define true 1
#define false 0
void flags_clear_bits(u32 *reg, u32 mask) { *reg &= ~mask; }
#undef true
#undef false

int player_upper_can_start_action(unsigned long long x) {
    extern unsigned long long player_upper_action_mask; return (player_upper_action_mask & x) ? 1 : 0; }

int player_lower_can_start_action(unsigned long long x) {
    extern unsigned long long player_lower_action_mask; return (player_lower_action_mask & x) ? 1 : 0; }

int player_upper_can_start_late_action(unsigned long long mask)
{
    extern unsigned long long player_upper_late_action_mask;
    if (player_upper_late_action_mask & mask) {
        if (player_upper_has_action_flags(24)) return 1;
    }
    return 0;
}

int player_lower_can_start_late_action(unsigned long long mask)
{
    extern unsigned long long player_lower_late_action_mask;
    if (player_lower_late_action_mask & mask) {
        if (player_lower_has_action_flags(24)) return 1;
    }
    return 0;
}

int player_upper_has_action_flags(unsigned x) {
    extern unsigned player_upper_action_flags; return (player_upper_action_flags & x) ? 1 : 0; }

int player_lower_has_action_flags(unsigned x) {
    extern unsigned player_lower_action_flags; return (player_lower_action_flags & x) ? 1 : 0; }

void player_lower_set_action(int arg0)
{
    int value0;

    player_lower_action_step = 0;
    value0 = player_lower_action;
    player_previous_lower_action = value0;
    player_lower_action = arg0;
}

void player_upper_set_action(int arg0)
{
    int value0;

    player_upper_action_step = 0;
    value0 = player_upper_action;
    player_previous_upper_action = value0;
    player_upper_action = arg0;
}

void player_lower_load_action_masks(int arg0)
{
    extern unsigned char player_lower_late_action_mask_table[];
    extern long long player_lower_action_mask;
    extern long long player_lower_late_action_mask;
    extern unsigned char player_lower_action_flags[];
    long long value0;
    long long value1;

    value0 = *(long long *)((player_lower_action_mask_table + ((unsigned)arg0 << 4)));
    player_lower_action_mask = value0;
    value1 = *(long long *)((player_lower_late_action_mask_table + ((unsigned)arg0 << 4)));
    player_lower_late_action_mask = value1;
    flags_set_bits(player_lower_action_flags, 1);
}

void player_upper_load_action_masks(int arg0)
{
    extern unsigned char player_upper_late_action_mask_table[];
    extern long long player_upper_action_mask;
    extern long long player_upper_late_action_mask;
    extern unsigned char player_upper_action_flags[];
    long long value0;
    long long value1;

    value0 = *(long long *)((player_upper_action_mask_table + ((unsigned)arg0 << 4)));
    player_upper_action_mask = value0;
    value1 = *(long long *)((player_upper_late_action_mask_table + ((unsigned)arg0 << 4)));
    player_upper_late_action_mask = value1;
    flags_set_bits(player_upper_action_flags, 1);
}
