/* combat/difficulty_scale: 0x00195dc0 to 0x001964c0. The grouping is likely. */

#include "game/combat/difficulty_scale.h"
#include "game/combat/battle_interface.h"

typedef struct Table Table;

typedef struct {
    float v[14];
} Arr;
typedef struct {
    unsigned char pad0[0x19C];
    float health;
    float max_health;
    float health_percent;
} Player;
struct Table {
    float tbl[14];
};

extern int game_data_get_action_level(void);
extern unsigned game_data_get_extreme_level(void);
extern int game_data_is_beginner_mode(void);
extern Arr difficulty_player_health_table;
extern Arr difficulty_player_max_tiredness_table;
extern const Table difficulty_front_target_range_table;
extern Table difficulty_around_target_range_table;
extern unsigned char * player_character;
extern Player *player_character_alt;
extern float player_saved_health;
extern float player_saved_max_health;
extern float player_max_tiredness;
extern unsigned char player_special_weapon_mode;

int difficulty_is_easy(void) { int x=game_data_get_action_level(); int r=1; if ((unsigned char)x!=1) r=0; return r; }

int difficulty_is_above_easy(void) { switch((unsigned char)game_data_get_action_level()) { case 1: return 0; default: return 1; } }

int difficulty_is_hard_or_above(void)
{
    int result0;

    result0 = game_data_get_action_level();
    switch ((result0 & 0xff)) {
    case 1:
    case 2:
        return 0;
    default:
        return 1;
    }
}

void difficulty_init_player_health(void) {
    extern unsigned char game_data_get_action_level(void);
    Arr a = difficulty_player_health_table;
    Arr b = difficulty_player_max_tiredness_table;
    float val;
    player_character_alt->health_percent = 100.0f;
    val = a.v[game_data_get_action_level()];
    player_saved_max_health = val;
    player_saved_health = val;
    player_character_alt->max_health = val;
    player_character_alt->health = val;
    player_max_tiredness = b.v[game_data_get_action_level()];
}

void difficulty_set_damage_rates(void) { if (game_data_is_beginner_mode()) difficulty_set_beginner_damage_rates(); else difficulty_set_standard_damage_rates(); }

float difficulty_get_struggle_gauge(unsigned short id)
{
    extern unsigned char game_data_get_action_level(void);
    float scale;
    switch (game_data_get_action_level()) {
    case 1: scale = 0.5f; break;
    case 2: scale = 1.0f; break;
    case 3: scale = 1.2f; break;
    default: scale = 2.0f + 0.2f * game_data_get_extreme_level(); break;
    }
    switch (id) {
    case 121: scale *= 0.7f; break;
    case 86: break;
    case 150: scale *= 1.5f; break;
    case 205: case 206: case 215: case 216: scale *= 1.2f; break;
    case 203: case 204: case 209: case 210: scale *= 0.7f; break;
    case 101: case 102: case 103: case 104: case 105:
    case 106: case 107: case 108: case 109: case 110:
    case 98: scale *= 10.0f; break;
    default: scale *= 0.5f; break;
    }
    return scale;
}

int difficulty_can_reload_on_ready(void) {
     return difficulty_is_easy(); }

int difficulty_can_attack_without_ready(void) {
     return difficulty_is_easy(); }

int difficulty_has_wall_crash(void) {
     return difficulty_is_hard_or_above(); }

float difficulty_get_front_target_range(int flags) {
    extern unsigned char game_data_get_action_level(void);
    Table table __attribute__((aligned(16))) = difficulty_front_target_range_table;
    float val;
    val = table.tbl[game_data_get_action_level()];
    if (flags & 1) {
        val *= 0.9f;
    }
    if (flags & 4) {
        val *= 0.7f;
    }
    if (flags & 8) {
        val *= 0.3f;
    }
    if (flags & 0x10) {
        val *= 0.9f;
    }
    if (flags & 0x20) {
        val *= 2.0f;
    }
    if (player_special_weapon_mode) {
        val *= 2.0f;
    }
    switch (battle_get_room_range_type()) {
    case 1:
        val *= 1.5f;
        break;
    case 2:
        val = 20.0f;
    }
    return val;
}

/* Field types and callback signatures are inferred from register use. */

float difficulty_get_around_target_offset(int unused1)
{
    return 0.0f;
}

float difficulty_get_around_target_range(int unused1) {
    extern unsigned char game_data_get_action_level(void);
    Table t;
    float f;

    t = difficulty_around_target_range_table;
    f = t.tbl[game_data_get_action_level()];
    if (player_special_weapon_mode != 0) {
        f *= 2.0f;
    }
    switch (battle_get_room_range_type()) {
    case 1:
        f *= 2.0f;
        break;
    case 2:
        f = 20.0f;
        break;
    }
    return f;
}

int difficulty_has_wall_recoil(void) {
     return difficulty_is_hard_or_above(); }

int difficulty_has_hit_recoil(void) {
     return difficulty_is_above_easy(); }

int difficulty_can_die_to_hazard(void) {
     return difficulty_is_above_easy(); }

int difficulty_has_instant_death(void) {
     return difficulty_is_hard_or_above(); }

int difficulty_can_fall(void) {
     return difficulty_is_above_easy(); }

int difficulty_can_be_hit_on_ledge(void) {
     return difficulty_is_hard_or_above(); }

void difficulty_set_beginner_damage_rates(void)
{
    unsigned char * value0;
    unsigned char * value1;

    value0 = player_character;
    *(int *)(value0 + 0x1a8) = 0x40a00000;
    value1 = player_character;
    *(int *)(value1 + 0x1ac) = 0x3e4ccccd;
}

void difficulty_set_standard_damage_rates(void)
{
    unsigned char *p = player_character;
    *(float *)(p + 0x1a8) = 1.0f;
    p = player_character;
    *(float *)(p + 0x1ac) = 1.0f;
    if ((unsigned char)game_data_get_action_level() >= 4) {
        float delta = 0.2f * (float)game_data_get_extreme_level();
        *(float *)(player_character + 0x1ac) = 1.0f + delta;
    }
}
