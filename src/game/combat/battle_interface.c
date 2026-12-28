/* combat/battle_interface: 0x001e1d50 to 0x001e25d0. The grouping is likely. */

#include "basic.h"
#include "vector.h"
#include "ps2-helpers/ee-distance-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "game/combat/battle_interface.h"
#include "game/combat/battle_attack_queue.h"
#include "game/map/room_lookup.h"
#include "game/player/player_main.h"
#include "game/player/player_status.h"

typedef struct Object Object;

#ifndef NULL
#define NULL ((void *)0)
#endif

struct Object {
    char pool_index[0x4];
    unsigned int flags;
    char update_step[4];
    unsigned short kind;
    char before_position[18];
    float position[3];
    __int128 rotation;
    char reserved40[0x7c];
    Object *next;
    char reservedc0[0xa0];
    Vector hit_direction;
    short hit_attack;
    char gap[6];
    float damage_amount;
    char reserved[12];
    short hit_state;
    char spare[6];
    int flags_190;
    char reserved194[0x8];
    float health;
    float max_health;
    float health_percent;
    char reserved1a8[0x18];
    unsigned int status_flags;
};
typedef struct {
    char prefix[0x20];
    float position[3];
    char between[0xd0 - 0x2c];
    float origin[3];
} Object_1e1ec0;

typedef struct { Quad prefix[2], position; } Record;
/* Silent Hill 3 (SLUS_206.22) — 100% RAW BYTE-FOR-BYTE MATCH
 * Function: battle_is_character_dead @ 0x001e2110 (20 bytes)
 * Compiler: mwcps2-3.0.3-020716 (-O4,p)
 * Matched by: Agent + Serpentine-27B v2.1 Hybrid
 * SHA256(.text): 85d9c6ad8bf718c77e3a63fc8b97bad73d7b3c3fa067f68549b66af78c696092
 */

typedef unsigned long ulong;

typedef int bool;

extern Object *character_get_first(void);
extern unsigned char *character_find(int, int);
extern int player_get_weapon(void);
extern void memory_clear(void *, int);
extern int radio_noise_is_enemy_audible(Object *);
extern unsigned char battle_attack_start_frame[];
extern unsigned char battle_attack_hit_type[];
extern int player_upper_action;
extern int player_lower_action;
extern int player_battle_target;
extern int player_downed_enemy;
extern float player_struggle_gauge;
extern float player_tiredness;
extern float player_no_tiredness_seconds;
extern unsigned char player_is_aiming_at_target;
extern unsigned char player_is_damage_immune;
extern int battle_target_free_count;
extern unsigned char battle_target_list[];

 int battle_attack_get_start_frame(unsigned short i) { return battle_attack_start_frame[i*24]; }

Object *battle_get_radio_enemy(void)
{
    extern Object *player_character;
    extern Object *character_find(int, int);
    Object *nearest = 0;
    Object *object;
    float best = 20000.0f;

    object = character_find(0x103d, -1);
    if (object) {
        if (object->flags & 8)
            nearest = object;
    } else {
        for (object = character_get_first(); object; object = object->next) {
            if ((object->kind >> 8) == 2 && (object->status_flags & 0x2000) &&
                !(object->health <= 0.0f) && radio_noise_is_enemy_audible(object)) {
                float distance = sh3_distance3(player_character->position, object->position);
                if (!(best <= distance)) {
                    best = distance;
                    nearest = object;
                }
            }
        }
    }
    return nearest;
}

float battle_get_enemy_move_distance(const Object_1e1ec0 *object)
{
    float distance = sh3_distance3(object->position, object->origin);
    if (!(distance <= 250.0f))
        distance = 0.0f;
    return distance;
}

void battle_get_player_position(Quad *destination)
{
    extern Record *player_character;
    sh3_copy_quad(destination, &player_character->position);
}

void battle_get_player_rotation(Quad *destination)
{
    extern Object *player_character;
    sh3_copy_quad(destination, &player_character->rotation);
}

 int battle_get_player_weapon(void) { return player_get_weapon(); }

int battle_is_player_aiming_at(char *x) {
    if (player_battle_target == (int)x && player_is_aiming_at_target != 0) {
        return 1;
    }
    return 0;
}

int battle_is_player_attacking(void) { return player_upper_action == 37; }

int battle_is_player_weapon_raised(void) { switch (player_upper_action) { case 37: case 7: case 8: return 1; default: return 0; } }

int battle_is_player_attacking_downed(char *x) {
    if (player_downed_enemy == (int)x && player_lower_action == 45) {
        return 1;
    }
    return 0;
}

int player_is_invulnerable(void) { return player_is_damage_immune ? 1 : 0; }

int player_is_held(void) {
    if (player_struggle_gauge || battle_is_player_grabbed()) return 1;
    return 0;
}

int battle_is_player_downed(void) {
    extern unsigned int *player_character; return (player_character[112] & 8) != 0; }

int battle_is_player_being_knocked_down(void) {
    extern unsigned int *player_character; return (player_character[112] & 16) != 0; }

 int battle_has_player_just_attacked(void) { return player_has_just_started_attack(); }

#define true 1
#define false 0
int battle_is_character_dead(u32 *a0) {
    return (a0[0x1c0 / 4] & 2) ? 1 : 0;
}
#undef true
#undef false

#define true 1
#define false 0
s32 battle_is_character_lit(u8 *a0) {
    return (*(u32 *)(a0 + 4) & 0x8000) ? 1 : 0;
}
#undef true
#undef false

/* Field types and callback signatures are inferred from register use. */

void battle_set_front_search_range(unsigned char * object0, float scale0, float scale1)
{
    *(float *)(object0 + 0x1b0) = (500.0f * scale0);
    *(float *)(object0 + 0x1b4) = (500.0f * scale1);
}

/* Field types and callback signatures are inferred from register use. */

void battle_set_around_search_range(unsigned char * object0, float scale0, float scale1)
{
    *(float *)(object0 + 0x1b8) = (500.0f * scale0);
    *(float *)(object0 + 0x1bc) = (500.0f * scale1);
}

void battle_clear_target_list(void)
{
    memory_clear(battle_target_list, 0x190);
    battle_target_free_count = 20;
}

 int battle_attack_get_hit_type(unsigned short i) { return battle_attack_hit_type[i*24]; }

 void battle_set_player_held(void) { player_set_held(0x1); }

void battle_release_player(void)
{
    player_set_held(0);
}

/* Signature and global addresses provisional. */  unsigned char battle_is_player_grabbed(void) { return *(unsigned char *)0x1d87fb9; }

int battle_get_room_range_type(void)
{
    int result0;

    result0 = map_get_room();
    switch (result0) {
    case 0x2d:
    case 0x97:
    case 0xbd:
    case 0xeb:
        return 1;
    case 0x10a:
        return 2;
    default:
        return 0;
    }
}

void battle_reset_frame_lists(void)
{
    battle_begin_attack_frame();
    battle_reset_targets();
}

 void battle_begin_attack_frame(void) { battle_swap_attack_queue(); }

 void battle_reset_targets(void) { battle_clear_target_list(); }

 void battle_update_attacks(void) { battle_run_attack_queue(); }

void battle_set_character_active(int arg0,int arg1,int arg2)
{
    unsigned char *iVar1;

    iVar1 = character_find((int)(short)arg0,(int)(short)arg1);
    if (arg2 != 0) {
        *(unsigned *)(iVar1 + 0x1c0) = *(unsigned *)(iVar1 + 0x1c0) | 0x2000;
    }
    else {
        *(unsigned *)(iVar1 + 0x1c0) = *(unsigned *)(iVar1 + 0x1c0) & 0xffffdfff;
    }
}

int battle_is_character_active(short a,short b) { unsigned char *p=character_find(a,b); return (*(int *)(p+0x1c0)&0x2000) ? 1 : 0; }

void battle_set_character_suspended(int arg0,int arg1,int arg2)
{
    unsigned char *iVar1;

    iVar1 = character_find((int)(short)arg0,(int)(short)arg1);
    if (arg2 != 0) {
        *(unsigned *)(iVar1 + 0x1c0) = *(unsigned *)(iVar1 + 0x1c0) | 0x10000;
    }
    else {
        *(unsigned *)(iVar1 + 0x1c0) = *(unsigned *)(iVar1 + 0x1c0) & 0xfffeffff;
    }
}

int battle_is_character_suspended(short a,short b) { unsigned char *p=character_find(a,b); return (*(int *)(p+0x1c0)&0x10000) ? 1 : 0; }

float battle_get_player_health_percent(void) {
    extern float *player_character; return player_character[105]; }

float battle_get_character_health(int arg0,int arg1)
{
    unsigned char *uVar1;

    uVar1 = character_find((int)(short)arg0,(int)(short)arg1);
    return *(float *)(uVar1 + 0x19c);
}

void battle_damage_player(short key, const Vector *position, float scale)
{
    extern Object *volatile player_character;
    if (player_lower_action != 0x23) {
        Object *p;
        player_character->hit_state = 4;
        p = player_character;
        p->damage_amount = scale * p->max_health;
        player_character->flags_190 = 0;
        player_character->hit_attack = key;
        sh3_copy_quad(&player_character->hit_direction, position);
    }
}

void battle_add_player_health(float scale, int mode)
{
    extern Object *volatile player_character;
    Object *initial = player_character;
    unsigned int clamp;
    float limit, current;
    Object *state;
    unsigned int stateAddress;
    volatile float *value;
    initial->health += 0.01f * initial->max_health * scale;
    stateAddress = (unsigned int)player_character;
    state = (Object *)stateAddress;
    value = (volatile float *)(stateAddress + 0x19c);
    current = state->health;
    limit = state->max_health;
    clamp = current > limit;
    *value = clamp ? limit : current;
    state = player_character;
    state->health_percent = 100.0f * state->health / state->max_health;
    switch (mode) {
    case 0x13:
        break;
    case 0x14:
        player_no_tiredness_seconds = 180.0f;
    case 0x12:
        player_tiredness = 0.0f;
        break;
    }
}

/* SH3_RODATA 0x003bfb80 */
int battle_attack_get_weapon_class(unsigned short a0) {
    switch (a0) {
    case 1: case 2: case 70: case 71:
        return 1;
    case 4:
        return 2;
    case 6: case 73: case 75: case 76:
        return 3;
    case 8: case 9: case 10: case 11: case 12: case 13: case 14:
        return 4;
    case 15: case 16: case 17: case 18: case 19: case 20: case 21: case 22:
        return 5;
    case 23: case 24: case 25: case 26: case 29: case 30:
        return 6;
    case 31: case 32: case 33: case 34: case 35: case 36:
        return 7;
    case 37: case 38:
        return 8;
    case 40: case 41: case 42: case 43: case 44: case 45: case 46: case 47:
        return 9;
    case 48:
        return 10;
    case 50: case 51: case 52:
        return 11;
    case 54: case 55: case 56: case 57: case 58: case 59: case 60: case 61:
        return 13;
    case 62: case 63: case 64: case 65: case 66: case 67: case 68: case 69:
        return 14;
    default:
        return 0;
    }
}
