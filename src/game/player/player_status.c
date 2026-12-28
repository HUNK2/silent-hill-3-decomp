/* player/player_status: 0x00196570 to 0x00198070. The grouping is likely. */

#include "game/player/player_status.h"
#include "game/combat/difficulty_scale.h"
#include "game/inventory/inventory.h"
#include "game/item/bait_object.h"
#include "game/item/placed_bait.h"
#include "game/player/player_access.h"
#include "game/player/player_action_requests.h"
#include "game/save/game_data.h"

typedef struct Input Input;
typedef struct Actor Actor;

typedef struct {
    unsigned char pad0[0x28];
    signed char attack_held;
    signed char attack_pressed;
    signed char forward_attack;
    unsigned char pad2b[0x4];
    signed char aim_held;
} Info;
/* Field names are inferred from how the predicate uses them. */
/* Field and flag meanings are not yet known. */
struct Input {
    char reserved00[0xf];
    signed char supply_press;
    char reserved10[0x8];
    float left_stick_y;
    unsigned char unknown1[8];
    unsigned char dpad_is_idle;
    char reserved25[0x3];
    signed char attack_held;
    char reserved29[0x2];
    signed char attack_started;
    unsigned char reserved[3];
    signed char aim_held;
    char reserved30[0xc];
    float move_strength;
};
/* Field and flag meanings are not yet known. */
typedef struct {
    unsigned char unknown[8];
    int state;
} Object;
/* Field and flag meanings are provisional. */
struct Actor {
    char unknown[260];
    float speed;
};
struct Sub197A {
    char pad0[0x1c0];
    int status_flags;
};
struct Obj197 {
    char pad0[0x184];
    unsigned char f184;
    char pad185[0x13];
    struct Sub197A *attacker;
};
/* Inferred finite state domains. Unhandled enum combinations leave the result indeterminate in the original. */
typedef struct { int words[68]; float move_angle; int data[23]; unsigned short hit_attack; } Entity;
typedef struct {
    float values[83];
} Table;

extern float math_random_float(void);
extern int character_get_slot_animation_frame(void *, int);
extern int battle_attack_get_start_frame(unsigned short);
extern int battle_attack_get_weapon_class(int);
extern Table player_attack_tiredness_table;
extern float player_frame_seconds;
extern Info *player_current_input_alt;
extern float player_wall_approach_dot;
extern float player_walk_speed_scale;
extern float player_armed_speed_scale;
extern float player_run_speed_scale;
extern float player_turn_speed_scale;
extern float player_quick_turn_speed_scale;
extern float player_attack_speed_scale;
extern unsigned char player_room_class;
extern unsigned char player_lower_action_step;
extern unsigned char player_action_substep;
extern unsigned char player_action_substep;
extern int player_upper_action;
extern int player_upper_action;
extern int player_lower_action;
extern int player_center_wall_hit;
extern Object *player_probed_ground_surface;
extern unsigned short player_mirror_axis;
extern short player_beam_weapon_reached_ready_level;
extern unsigned char player_was_hit_while_guarding;
extern int player_is_slowed_by_armor;
extern float player_seconds_since_room_load;
extern float player_seconds_since_attack_hit;
extern float player_kill_streak_weapon_bonus;
extern float player_kill_streak_count;
extern unsigned short player_kill_streak_enemy_kind;
extern int player_battle_target;
extern int player_downed_enemy;
extern float player_running_seconds;
extern float player_tiredness_alt;
extern float player_max_tiredness;
extern float player_max_tiredness;
extern float player_auto_ready_delay_seconds;
extern struct Gauge { float weapon_beam_extension, weapon_beam_extension_limit; } player_weapon_beam_extension;
extern float player_weapon_beam_extension_limit;
extern float player_last_damage_amount;
extern float player_no_tiredness_seconds;
extern float player_no_tiredness_seconds;
extern unsigned short player_weapon_loaded_rounds_alt;
extern unsigned short player_attack_id;
extern unsigned short player_event_action;
extern unsigned char player_was_in_combat_action_when_hit;
extern signed char player_is_aiming_at_target;
extern unsigned char player_is_running;
extern unsigned char player_ledge_state;
extern unsigned char player_weapon_was_empty_at_attack;
extern unsigned char player_weapon_type;
extern unsigned char player_weapon_type;
extern unsigned char player_supply_slot;
extern signed char player_attack_contact_state;
extern unsigned char player_queued_attack_kind;
extern unsigned char player_attack_tiredness_was_added;
extern unsigned char player_death_state;
extern unsigned char player_is_reacting_to_damage;
extern unsigned char player_damage_reaction;
extern unsigned char player_special_weapon_mode;
extern struct Obj197 *player_character_alt;
extern Actor *player_character;
extern Input *player_current_input;

void player_update_kill_streak(void)
{
    extern int player_kill_streak_count_alt;
    extern int player_kill_streak_weapon_bonus_alt;
    player_seconds_since_attack_hit = player_seconds_since_attack_hit + player_frame_seconds;
    if ((player_seconds_since_attack_hit >= 60.0f) || (player_is_reacting_to_damage == '\x01')) {
        player_kill_streak_count_alt = 0;
        player_kill_streak_weapon_bonus_alt = 0x41200000;
    }
}

void player_update_combat_action(void)
{
    extern signed char player_combat_action_is_active;
    int value0;

    value0 = player_upper_action;
    switch (value0) {
    case 7:
    case 8:
    case 9:
    case 18:
    case 19:
    case 20:
    case 23:
    case 0x25:
    case 0x26:
    case 0x2a:
    case 0x2b:
    case 0x2c:
    case 0x24:
    case 0x23:
        player_combat_action_is_active = 1;
        break;
    case 0x2d:
        break;
    default:
        player_combat_action_is_active = 0;
        player_battle_target = 0;
        player_is_aiming_at_target = 0;
        break;
    }
}

void player_update_invulnerability(void)
{
    extern float player_invulnerability_seconds;
    extern signed char player_is_damage_immune;
    if (!(player_invulnerability_seconds <= 0.0f) && (player_invulnerability_seconds = player_invulnerability_seconds - player_frame_seconds, player_invulnerability_seconds <= 0.0f)) {
        player_is_damage_immune = 0;
        *(unsigned short *)(((int)player_character) + 0x18a) = 0;
    }
}

void player_update_auto_ready_delay(void) {
    if (player_auto_ready_delay_seconds > 0.0f) {
        float value = player_auto_ready_delay_seconds - player_frame_seconds;
        player_auto_ready_delay_seconds = (value > 0.0f) ? value : 0.0f;
    }
}

void player_end_invulnerability(void)
{
    extern int player_invulnerability_seconds;
    extern signed char player_is_damage_immune;
    player_invulnerability_seconds = 0;
    player_is_damage_immune = 0;
    *(unsigned short *)(((int)player_character) + 0x18a) = 0;
}

/* SH3_RODATA 0x003befe0 */
/* SH3_RODATA 0x003bf040 */
void player_add_movement_tiredness(void)
{
    extern float player_tiredness;
    float rate;
    float limit;
    int mode;
    if (0.0f != player_no_tiredness_seconds)
        return;

    mode = player_lower_action;
    switch (mode) {
    case 14: case 15: case 16: case 17:
        rate = 100.0f;
        break;
    case 10: case 11: case 12: case 13: case 21: case 22:
        rate = 20.0f;
        break;
    case 5: case 6: case 18: case 19: case 20: case 23: case 24: case 25:
        rate = 10.0f;
        break;
    case 7: case 8: case 9:
    default:
        return;
    }

    switch (mode) {
    case 10: case 11: case 12: case 21: case 22:
        rate *= player_walk_speed_scale * player_walk_speed_scale;
        break;
    case 18: case 19: case 20: case 23:
        rate *= player_armed_speed_scale * player_armed_speed_scale;
        break;
    case 13: case 14: case 15: case 16: case 17:
        rate *= player_run_speed_scale * player_run_speed_scale;
        break;
    case 5: case 6:
        rate *= player_turn_speed_scale * player_turn_speed_scale;
        break;
    case 24: case 25:
        rate *= player_quick_turn_speed_scale * player_quick_turn_speed_scale;
        break;
    default:
        break;
    }

    player_tiredness += rate * player_frame_seconds;
    if (player_tiredness < 0.0f)
        limit = 0.0f;
    else if (!(player_tiredness <= player_max_tiredness))
        limit = player_max_tiredness;
    else
        limit = player_tiredness;
    player_tiredness = limit;
}

void player_update_time_since_load(void) { player_seconds_since_room_load+=player_frame_seconds; }

void player_recover_tiredness(void)
{
    extern volatile float player_tiredness;
    float rate, value, limit;
    switch (player_lower_action) {
    case 4:
        rate = 200.0f;
        break;
    case 0:
    case 1:
    case 0x29:
        rate = 150.0f;
        break;
    case 8:
    case 0x2c:
    case 2:
    case 3:
        rate = 50.0f;
        break;
    default:
        rate = 0.0f;
        break;
    }
    value = player_tiredness - rate * player_frame_seconds;
    player_tiredness = value;
    if (value < 0.0f) {
        limit = 0.0f;
    } else if (value > player_max_tiredness) {
        limit = player_max_tiredness;
    } else {
        limit = value;
    }
    player_tiredness = limit;
}

void player_update_no_tiredness_timer(void) { float v=player_no_tiredness_seconds-player_frame_seconds; v=0.0f>v ? 0.0f : v; player_no_tiredness_seconds=v; }

void player_update_running_time(void)
{
    int state = player_lower_action;
    if (state >= 13 && state < 18) {
        player_is_running = 1;
        player_running_seconds += player_frame_seconds;
    } else {
        if (state != 0x23)
            player_is_running = 0;
        player_running_seconds = 0.0f;
    }
}

void player_set_invulnerable(void) {
    extern int player_invulnerability_seconds;
    extern char player_is_damage_immune; player_invulnerability_seconds=0; player_is_damage_immune=1; }

/* Raises or lowers a gauge according to the current mode.
   The event flag records an upward crossing of 0.3. */
void player_update_weapon_charge(void)
{
    float previous;

    player_beam_weapon_reached_ready_level = 0;
    previous = player_weapon_beam_extension.weapon_beam_extension;
    if (player_weapon_type != 9)
        return;

    switch (player_upper_action) {
    case 7:
        if (player_upper_has_action_flags(2))
            break;
        switch (player_upper_has_action_flags(1)) {
        case 0:
            break;
        default:
            return;
        }
        /* fall through */
    case 8:
    case 37:
    case 42:
    case 44:
    case 43:
    case 38:
        player_weapon_beam_extension.weapon_beam_extension = player_weapon_beam_extension.weapon_beam_extension + 1.4f * player_frame_seconds;
        player_weapon_beam_extension.weapon_beam_extension = (player_weapon_beam_extension.weapon_beam_extension > player_weapon_beam_extension.weapon_beam_extension_limit) ? player_weapon_beam_extension.weapon_beam_extension_limit : player_weapon_beam_extension.weapon_beam_extension;
        if (previous < 0.3f && !(player_weapon_beam_extension.weapon_beam_extension < 0.3f))
            player_beam_weapon_reached_ready_level = 1;
        break;
    default:
        player_weapon_beam_extension.weapon_beam_extension = previous + -5.0f * player_frame_seconds;
        player_weapon_beam_extension.weapon_beam_extension = (0.0f > player_weapon_beam_extension.weapon_beam_extension) ? 0.0f : player_weapon_beam_extension.weapon_beam_extension;
        return;
    }
}

int player_is_damage_pending(void)
{
    return (player_is_reacting_to_damage || player_damage_reaction) ? 1 : 0;
}

int player_is_death_pending(void)
{
    int result;
    if (player_death_state == 1) result = 1;
    else result = 0;
    return result;
}

 int player_is_ledge_dropping(void) { return player_ledge_state == 2 ? 1 : 0; }

 int player_is_ledge_fall_fatal(void) { return player_ledge_state == 5 ? 1 : 0; }

int player_is_attack_requested(void) {
    if (player_current_input_alt->aim_held != 0 || difficulty_can_attack_without_ready()) {
        if (player_current_input_alt->forward_attack != 0 || player_current_input_alt->attack_held != 0 || player_current_input_alt->attack_pressed != 0) {
            if (inventory_get_reserve_ammo() || player_weapon_loaded_rounds_alt != 0) {
                return 1;
            }
            if (player_weapon_type == 8) {
                return 1;
            }
            if (player_weapon_type == 0 && player_mirror_axis == 0 && player_special_weapon_mode != 0) {
                return 1;
            }
        }
        if (player_queued_attack_kind != 0) {
            return 1;
        }
    }
    if (player_upper_action == 0x25) {
        switch (player_action_substep) {
        case 2:
        case 0xa:
            return 1;
        }
    }
    return 0;
}

static inline int isAvailable(void)
{
    return !player_current_input->aim_held && player_current_input->attack_started && player_downed_enemy;
}
int player_can_attack_downed_enemy(void)
{
    return isAvailable() ? 1 : 0;
}

int player_is_guard_hit(void) { return player_was_hit_while_guarding ? 1 : 0; }

int player_can_hit_wall_running(void)
{
    return (difficulty_has_wall_crash() != 0 && player_center_wall_hit == 1 && player_wall_approach_dot <= -0.85f
            && player_running_seconds >= 3.0f && player_probed_ground_surface->state != 0x40) ? 1 : 0;
}

 int player_is_ledge_recovering(void) { return player_ledge_state == 4 ? 1 : 0; }

 int player_is_ledge_balancing(void) { return player_ledge_state == 3 ? 1 : 0; }

/* Input field names and tested thresholds are provisional. */
int player_should_run_slowly(void)
{
    if ((unsigned char)option_get_control_type() == 0) {
        int slow = !player_is_below_half_tiredness() && player_character->speed < 2.8f * player_run_speed_scale;
        int near = slow != 0 || ((player_current_input->dpad_is_idle == 1 && __s_abs(player_current_input->left_stick_y) < 0.6f)) != 0;
        int active = near != 0 || player_is_slowed_by_armor == 1;

        return active != 0 ? 1 : 0;
    } else {
        int slow = !player_is_below_half_tiredness() && player_character->speed < 2.8f * player_run_speed_scale;
        int near = slow != 0 || ((player_current_input->dpad_is_idle == 1 && __s_abs(player_current_input->move_strength) < 0.6f)) != 0;
        int active = near != 0 || player_is_slowed_by_armor == 1;

        return active != 0 ? 1 : 0;
    }
}

int player_is_at_fast_run_speed(void)
{
    extern float player_tiredness;
    int moving = player_room_class == 0 && player_is_slowed_by_armor == 0
                 && player_character->speed >= 3.5f * player_run_speed_scale;
    int below = moving && player_tiredness < player_max_tiredness;

    return below ? 1 : 0;
}

int player_is_idle_long(void)
{
    extern float player_idle_seconds;
    int uVar1;
    int lVar2;

    player_idle_seconds = player_idle_seconds + player_frame_seconds;
    if (!((player_idle_seconds < 10.0f) || (lVar2 = player_is_view_button_held(), lVar2 != 0))) {
        uVar1 = 1;
    }
    else {
        uVar1 = 0;
    }
    return uVar1;
}

void player_reset_idle_time(void)
{
    extern int player_idle_seconds;
    int value0;
    unsigned char value1;

    value0 = player_lower_action;
    if (value0 == 0) {
        value1 = player_lower_action_step;
        if (value1 == 0) {
            player_idle_seconds = 0;
        }
    }
}

int player_is_below_half_tiredness(void)
{
    extern float player_tiredness;
    return player_tiredness <= player_max_tiredness * 0.5f;
}

int player_is_tired(void)
{
    extern float player_tiredness;
    if (player_lower_action == 4) {
        return (player_tiredness > 0.3f * player_max_tiredness) ? 1 : 0;
    }
    return (player_tiredness > 0.7f * player_max_tiredness) ? 1 : 0;
}

int player_can_place_bait(void)
{
    extern unsigned char player_combat_action_is_active;
    return (player_event_action == 12
            || (player_combat_action_is_active == 0 && player_supply_slot == 8 && inventory_get_item_count(0x15) != 0
                && placed_bait_find_free_slot() != 0xffff && player_current_input->supply_press != 0)) ? 1 : 0;
}

static inline int activeReady(void)
{
    if (player_upper_action == 0x25) {
        switch (player_weapon_was_empty_at_attack) {
        case 0:
            return 1;
        }
    }
    return 0;
}
static inline int initialReady(void)
{
    if (player_upper_action == 0x25) {
        switch (player_action_substep) {
        case 0x0b:
            return 1;
        }
    }
    return 0;
}
int player_can_sweep_attack(void)
{
    switch (player_weapon_type) {
    case 3:
    case 16:
    case 17:
    case 18:
    case 10:
        return activeReady();
    case 0:
        return initialReady();
    default:
        return 0;
    }
}

int player_is_holding_fire(void)
{
    extern unsigned short player_weapon_loaded_rounds;
    int state = player_weapon_type;
    if (state == 10)
        goto check;
    if (state == 18)
        goto check;
    if (state == 17)
        goto check;
    if (state == 16)
        goto check;
    switch (state) {
    case 3:
    check:
        if (player_current_input->attack_held) {
            if (player_weapon_loaded_rounds == 0)
                goto disabled;
            return 1;
        }
        break;
    default:
        return 0;
    }
disabled:
    return 0;
}

void player_set_held(int x) {
    extern char player_is_held_by_attacker;
    extern int player_struggle_gauge; player_is_held_by_attacker=x; if (!x) player_struggle_gauge=0; }

int player_is_attack_stopped_by_hit(void)
{
    switch (player_character_alt->f184) {
    case 1:
        if (difficulty_has_hit_recoil() == 0 && player_weapon_type != 8)
            break;

        switch (player_weapon_type) {
        case 8:
            if ((player_character_alt->attacker->status_flags & 8) == 0) {
                int count = player_attack_contact_state;
                if (count != -1 && count == 0)
                    player_attack_contact_state = 1;
            }
            break;
        case 5:
        case 13:
        case 14:
        case 7:
            if ((player_character_alt->attacker->status_flags & 8) == 0) {
                int count = player_attack_contact_state;
                if (count != -1) {
                    if (count == 0) {
                        player_attack_contact_state = 1;
                        return 0;
                    }
                    if (count >= 3)
                        return 1;
                    player_attack_contact_state = count + 1;
                    break;
                }
            }
            player_attack_contact_state = -1;
            break;
        }
        break;
    case 2:
    case 3:
        if (difficulty_has_wall_recoil() != 0) {
            switch (player_weapon_type) {
            case 8:
            case 9:
                return 0;
            }
            return 1;
        }
        break;
    }
    return 0;
}

int player_pick_damage_reaction(void)
{
    extern unsigned char player_is_held_by_attacker;
    extern float player_struggle_gauge;
    int result;
    switch(player_death_state){
    case 0:
        switch(player_damage_reaction){
        case 5: case 12: case 7: result=6; break;
        case 6:
            if(player_struggle_gauge || player_is_held_by_attacker) result=7;
            else result=8;
            break;
        case 9: result=10; break;
        case 10: result=11; break;
        case 0:
            switch(((Entity *)player_character)->hit_attack){
            case 0xd9: result=16; break;
            case 0xda: result=17; break;
            case 0xc9: result=1; break;
            case 0x64: result=15; break;
            case 0x78: case 0xcf: case 0xd0: result=10; break;
            case 0x79: case 0xcd: case 0xce: case 0xd7: case 0xd8: result=9; break;
            case 0xcb: case 0xcc: case 0xd1: case 0xd2: case 0x56: case 0x96: result=5; break;
            case 0x5a: case 0x5b: case 0x5c: case 0x5d: case 0x5e: case 0x5f:
            case 0x60: case 0x61: case 0x62: case 0x63:
            case 0x65: case 0x66: case 0x67: case 0x68: case 0x69: case 0x6a:
            case 0x6b: case 0x6c: case 0x6d: case 0x6e: result=5; break;
            case 0x82: case 0x83: case 0x88: case 0x89:
                switch(player_was_in_combat_action_when_hit){
                case 0: result=4; break;
                case 1: result=3; break;
                }
                break;
            default:
                switch(player_was_in_combat_action_when_hit){
                case 0:
                    if(((Entity *)player_character)->move_angle < -2.3561945f || !(((Entity *)player_character)->move_angle < 2.3561945f)){
                        if(player_last_damage_amount<20.0f) result=1;
                        else if(player_last_damage_amount<40.0f) result=2;
                        else result=5;
                    } else {
                        if(player_last_damage_amount<15.0f) result=1;
                        else if(player_last_damage_amount<30.0f) result=2;
                        else result=5;
                    }
                    if(player_is_running==1 && math_random_float()<=0.25f) result=5;
                    break;
                case 1:
                    if(player_last_damage_amount<25.0f) result=1;
                    else result=2;
                    break;
                }
                break;
            }
            break;
        }
        break;
    case 1:
        switch(player_damage_reaction){
        case 6: result=14; break;
        case 10:
        default: result=13; break;
        }
        break;
    }
    return result;
}

float player_get_kill_streak_bonus(void) {
    extern float player_kill_streak_weapon_bonus_alt;
    extern float player_kill_streak_count_alt; return player_kill_streak_weapon_bonus_alt+player_kill_streak_count_alt; }

/* Raise the two timers for the current kind, up to their limits. */
void player_add_kill_streak(unsigned short kind, int sound)
{
    battle_attack_get_weapon_class(sound);
    if (kind == player_kill_streak_enemy_kind) {
        player_kill_streak_weapon_bonus += 10.0f;
        player_kill_streak_weapon_bonus = (40.0f > player_kill_streak_weapon_bonus) ? player_kill_streak_weapon_bonus : 40.0f;
    } else {
        player_kill_streak_enemy_kind = kind;
        player_kill_streak_weapon_bonus = 10.0f;
    }
    player_kill_streak_count += 1.0f;
    player_kill_streak_count = (20.0f > player_kill_streak_count) ? player_kill_streak_count : 20.0f;
}

void player_init_rank_bonus(void)
{
    unsigned uVar1;

    uVar1 = game_data_get_last_rank();
    if ((uVar1 & 0xff) == 100) {
        player_weapon_beam_extension_limit = 1.5f;
    }
    else {
        player_weapon_beam_extension_limit = 1.0f;
    }
}

void player_add_attack_tiredness(void)
{
    Table tbl;
    int a, b, mode, index;
    float v, cap, result;
    if (!(player_no_tiredness_seconds <= 0.0f)) {
        return;
    }
    mode = player_upper_action;
    switch (mode) {
    case 0x25:
    case 0x2d:
        tbl = player_attack_tiredness_table;
        a = (short)character_get_slot_animation_frame(((void *)player_character_alt), 1);
        b = (short)battle_attack_get_start_frame(player_attack_id);
        if (a < b) {
            return;
        }
        if (player_attack_tiredness_was_added != 0) {
            return;
        }
        index = player_attack_id;
        if (index >= 0x4d) {
            v = tbl.values[(unsigned short)index];
        } else {
            v = player_attack_speed_scale * tbl.values[(unsigned short)index];
        }
        v = player_tiredness_alt + v;
        cap = player_max_tiredness;
        result = v > cap ? cap : v;
        player_tiredness_alt = result;
        player_attack_tiredness_was_added = 1;
        break;
    }
}

float player_add_special_weapon_tiredness(unsigned char type)
{
    extern volatile float player_tiredness;
    float max;
    float increment = 0.0f;
    float value;
    if (player_no_tiredness_seconds > 0.0f)
        return player_max_tiredness;
    switch (type) {
    case 0x32:
        increment = 10.0f;
        break;
    case 0x33:
        increment = 20.0f;
        break;
    case 0x34:
        increment = 10.0f;
        break;
    case 0x35:
        increment = 5.0f;
        break;
    }
    value = player_tiredness + increment;
    max = player_max_tiredness;
    max = value > max ? max : value;
    player_tiredness = max;
    return *(const volatile float *)&player_max_tiredness - player_tiredness;
}

 int player_is_not_exhausted(void) {
    extern float player_tiredness; return !(player_tiredness >= player_max_tiredness); }

void player_update_status(void)
{
    extern short player_weapon_loaded_rounds;
    player_update_combat_action();
    player_update_invulnerability();
    player_update_auto_ready_delay();
    player_update_time_since_load();
    player_add_movement_tiredness();
    player_recover_tiredness();
    player_update_no_tiredness_timer();
    player_update_running_time();
    player_reset_idle_time();
    player_weapon_loaded_rounds = inventory_get_weapon_ammo();
    player_add_attack_tiredness();
    player_update_armor_slowdown();
    player_update_weapon_charge();
    player_update_kill_streak();
}
