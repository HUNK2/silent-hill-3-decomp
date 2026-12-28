/* main/result_statistics: 0x001916e0 to 0x00192520. The grouping is well supported. */

#include "ps2-helpers/ee-distance-v1.h"
#include "game/main/result_statistics.h"
#include "game/main/frame_time.h"
#include "game/player/player_status.h"
#include "game/save/game_data.h"

typedef struct State State;

struct State {
    char reserved00[0x6];
    unsigned char state;
    char reserved07[0x2];
    unsigned char flags;
    char pad1[6];
    unsigned short f10;
    char reserved12[0xa];
    float timer;
    float current[4];
    char pad30[160];
    float previous[4];
};
struct Obj19 {
    char pad0[0x12];
    unsigned short f12;
    unsigned short f14;
    unsigned short f16;
};
typedef struct { unsigned short fields[11]; } Record_191d00;
#define CURRENT (*(Record_191d00 **)0x01D87920)
/* Record layout and field meaning are provisional. */
typedef struct { float fields[15]; } Record_191e70;
#define CURRENT_191e70 (*(Record_191e70 **)0x01D87920)
/* Record layout and field meaning are provisional. */
typedef struct { float fields[16]; } Record_191ee0;
#define CURRENT_191ee0 (*(Record_191ee0 **)0x01D87920)
typedef struct {
    int values[12];
    float extra;
} Table;

extern State *character_get_player(void);
extern void result_add_kill_score(unsigned short id, int context);
extern void game_data_set_last_rank(int);
extern Table result_enemy_kill_score_table;
extern struct Obj19 *result_play_record_alt;

/* Signature and global addresses provisional. */ void result_set_play_data(State *state) { *(State **)0x1d87920 = state; }

void game_data_add_play_time(void)
{
    extern State *result_play_record;
    float dt=frame_get_seconds();
    float *timer;
    result_play_record->timer += dt;
    timer=&result_play_record->timer;
    if (!(*timer <= 3599999.0f)) *timer=3599999.0f;
}

/* The meaning of the mode groups and tracked coordinates is provisional. */
void result_add_move_distance(int mode)
{
    extern State *result_play_record;
    State *state = character_get_player();
    float distance = sh3_distance3(state->current, state->previous);
    if (!(distance < 200.0f))
        return;

    if (mode == 0x22)
        goto vertical;
    if (mode == 0x21)
        goto vertical;
    if (mode == 0x20)
        goto vertical;
    if (mode == 0x11)
        goto vertical;
    if (mode == 0x10)
        goto vertical;
    if (mode == 0xf)
        goto vertical;
    if (mode == 0xe)
        goto vertical;
    switch (mode) {
    case 0xd:
vertical:
        result_play_record->current[1] += distance;
        break;
    default:
        result_play_record->current[0] += distance;
        break;
    }
}

void game_data_count_enemy_kill(unsigned short a0, unsigned short a1) {
    extern void result_add_kill_score(unsigned short, unsigned short);
    switch (a1) {
    case 0x1:
    case 0x2:
    case 0x4:
    case 0x6:
    case 0x46:
    case 0x47:
    case 0x49:
    case 0x4b:
    case 0x4c:
        result_play_record_alt->f12++;
        if (a0 == 0x214) {
            game_data_set_god_killed_by_melee(0);
        }
        break;
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x35:
        result_play_record_alt->f16++;
        if (a0 == 0x214) {
            game_data_set_god_killed_by_melee(0);
        }
        break;
    default:
        result_play_record_alt->f14++;
        if (a0 == 0x214) {
            game_data_set_god_killed_by_melee(1);
        }
        break;
    }
    result_add_kill_score(a0, a1);
}

void result_record_item(int a0, int unused2) {
    extern State *result_play_record;
    unsigned char flag;
    switch (a0) {
    case 5: flag = 1; break;
    case 6: flag = 2; break;
    case 7: flag = 4; break;
    case 8: flag = 8; break;
    case 13: flag = 0x10; break;
    }
    switch (a0) {
    case 5:
    case 6:
    case 7:
    case 8:
    case 13:
        result_play_record->flags |= flag;
        break;
    default:
        result_play_record->f10++;
        break;
    }
    result_add_item_score(a0);
}

void result_add_damage(float x) {
    extern float *result_play_record; result_play_record[10]+=x; }

int result_rate_saves(void)
{
    extern int result_play_record;
    unsigned short uVar1;
    unsigned uVar2;

    uVar1 = *(unsigned short *)(result_play_record + 0xc) + *(unsigned short *)(result_play_record + 0xe);
    if (uVar1 < 3) {
        uVar2 = 5;
    }
    else if (uVar1 < 6) {
        uVar2 = 4;
    }
    else if (uVar1 < 0xb) {
        uVar2 = 3;
    }
    else if (uVar1 < 0x15) {
        uVar2 = 2;
    }
    else {
        uVar2 = (unsigned)(uVar1 < 0x1f);
    }
    return uVar2;
}

int result_rate_clear_number(void)
{
    int result0;

    result0 = game_data_get_clear_number();
    switch ((result0 & 0xff)) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 3;
    default:
        return 5;
    }
}

int result_rate_action_level(void)
{
    extern State *result_play_record;
    int state = result_play_record->state;
    if (state >= 3)
        return 5;
    if (state == 2)
        goto state_two;
    switch (state) {
    case 1:
        return 1;
    default:
        goto state_other;
    state_two:
        return 3;
    }
state_other:
    return 0;
}

int result_rate_riddle_level(void)
{
    extern unsigned char * result_play_record;
    unsigned char * value0;
    unsigned char value1;

    value0 = result_play_record;
    value1 = *(value0 + 7);
    switch (value1) {
    case 0:
        return 1;
    case 1:
        return 3;
    case 2:
    case 3:
        return 5;
    default:
        return 0;
    }
}

int result_rate_items(void)
{
    extern unsigned short *result_play_record;
    int value=result_play_record[8]/5;
    if(value>20) value=20;
    return value;
}

int result_rate_extra_weapons(void)
{
    extern State *result_play_record;
    unsigned int flags = result_play_record->flags;
    int total = 0;
    if (flags & 1) ++total;
    if (flags & 2) ++total;
    if (flags & 4) ++total;
    if (flags & 8) ++total;
    if (flags & 16) ++total;
    return total;
}

int result_rate_shooting_kills(void)
{
    int value = CURRENT->fields[9];
    if (value > 75)
        return 15;
    return value / 5;
}

int result_rate_fighting_kills(void)
{
    extern unsigned short *result_play_record;
    int value=result_play_record[10];
    if (value > 75) return 15;
    return value / 5;
}

int result_rate_play_time(void)
{
    extern unsigned char *result_play_record;
    int uVar1;
    float fVar2;

    fVar2 = *(float *)(result_play_record + 0x1c) / 60.0f;
    if (fVar2 < 180.0f) {
        uVar1 = 10;
    }
    else if (fVar2 < 240.0f) {
        uVar1 = 5;
    }
    else if (fVar2 < 360.0f) {
        uVar1 = 3;
    }
    else if (fVar2 < 480.0f) {
        uVar1 = 2;
    }
    else {
        uVar1 = 1;
        if (!(fVar2 < 960.0f)) {
            uVar1 = 0;
        }
    }
    return uVar1;
}

int result_rate_time_smb(void)
{
    float value = CURRENT_191e70->fields[11];
    int result;
    if (value != 0.0f) {
        if (value < 120.0f)
            result = 2;
        else if (value < 240.0f)
            result = 1;
        else
            result = 0;
    } else {
        result = 0;
    }
    return result;
}

int result_rate_time_apb(void)
{
    float value = CURRENT_191ee0->fields[12];
    int result;
    if (value != 0.0f) {
        if (value < 120.0f)
            result = 2;
        else if (value < 240.0f)
            result = 1;
        else
            result = 0;
    } else {
        result = 0;
    }
    return result;
}

int result_rate_time_hpb(void)
{
    float value = CURRENT_191ee0->fields[13];
    int result;
    if (value != 0.0f) {
        if (value < 180.0f)
            result = 2;
        else if (value < 360.0f)
            result = 1;
        else
            result = 0;
    } else {
        result = 0;
    }
    return result;
}

int result_rate_time_bhr(void)
{
    float value = CURRENT_191ee0->fields[14];
    int result;
    if (value != 0.0f) {
        if (value < 180.0f)
            result = 2;
        else if (value < 360.0f)
            result = 1;
        else
            result = 0;
    } else {
        result = 0;
    }
    return result;
}

int result_rate_time_shb(void)
{
    float value = CURRENT_191ee0->fields[15];
    int result;
    if (value != 0.0f) {
        if (value < 480.0f)
            result = 2;
        else if (value < 960.0f)
            result = 1;
        else
            result = 0;
    } else {
        result = 0;
    }
    return result;
}

int result_rate_damage(void)
{
    extern unsigned char *result_play_record;
    int uVar1;
    float fVar2;

    fVar2 = *(float *)(result_play_record + 0x28);
    if (fVar2 < 500.0f) {
        uVar1 = 5;
    }
    else if (fVar2 < 1000.0f) {
        uVar1 = 4;
    }
    else if (fVar2 < 1500.0f) {
        uVar1 = 3;
    }
    else if (fVar2 < 2000.0f) {
        uVar1 = 2;
    }
    else {
        uVar1 = 1;
        if (!(fVar2 < 2500.0f)) {
            uVar1 = 0;
        }
    }
    return uVar1;
}

int result_rate_extra_weapon_penalty(void) {
    extern unsigned char *result_play_record; return result_play_record[10] != 0 ? -1 : 0; }

int result_rate_beginner_penalty(void) { return game_data_is_beginner_mode_used() ? -15 : 0; }

int result_get_rank_score(void) {
    if (0 > result_rate_saves()
        + result_rate_clear_number()
        + result_rate_action_level()
        + result_rate_riddle_level()
        + result_rate_items()
        + result_rate_extra_weapons()
        + result_rate_shooting_kills()
        + result_rate_fighting_kills()
        + result_rate_play_time()
        + result_rate_time_smb()
        + result_rate_time_apb()
        + result_rate_time_hpb()
        + result_rate_time_bhr()
        + result_rate_time_shb()
        + result_rate_damage()
        + result_rate_extra_weapon_penalty()
        + result_rate_beginner_penalty())
        return 0;
    else return result_rate_saves()
        + result_rate_clear_number()
        + result_rate_action_level()
        + result_rate_riddle_level()
        + result_rate_items()
        + result_rate_extra_weapons()
        + result_rate_shooting_kills()
        + result_rate_fighting_kills()
        + result_rate_play_time()
        + result_rate_time_smb()
        + result_rate_time_apb()
        + result_rate_time_hpb()
        + result_rate_time_bhr()
        + result_rate_time_shb()
        + result_rate_damage()
        + result_rate_extra_weapon_penalty()
        + result_rate_beginner_penalty();
}

void result_add_score(unsigned int x) {
    extern unsigned int *result_play_record; result_play_record[6]+=x; }

/* SH3_RODATA 0x003beea0 */
void result_add_item_score(unsigned kind)
{
    int amount;
    switch (kind) {
    case 18: case 19: case 20:
        amount = 1000;
        break;
    case 14: case 15: case 16: case 17: case 21:
        amount = 1000;
        break;
    case 1: case 2: case 3: case 4:
    case 9: case 10: case 11: case 12:
        amount = 10000;
        break;
    case 5: case 6: case 7: case 8: case 13:
        amount = 100000;
        break;
    default:
        amount = 5000;
        break;
    }
    result_add_score(amount);
}

void result_add_hit_score(unsigned short a0, unsigned char a1) {
    int v;

    switch (a1) {
        case 0x01:
        case 0x0F:
        case 0x02:
        case 0x03:
        case 0x10:
        case 0x11:
        case 0x12:
            v = 0x64;
            break;
        case 0x08:
            if (a0 == 0x25) {
                v = 0x32;
            } else {
                v = 0x1F4;
            }
            break;
        case 0x09:
        case 0x0A:
        case 0x0B:
            v = 0x32;
            break;
        default:
            v = 0x1F4;
            break;
    }
    result_add_score(v);
}

/* Looks up a per-id value (ids start at 0x200); some ids always use zero. */
void result_add_kill_score(unsigned short id, int context)
{
    Table table = result_enemy_kill_score_table;
    int value;
    float scale;

    player_add_kill_streak(id, context);
    switch (id) {
    case 0x210:
    case 0x211:
    case 0x213:
    case 0x214:
    case 0x215:
        value = 0;
        break;
    default:
        value = table.values[id - 0x200];
        break;
    }
    scale = (float)value * player_get_kill_streak_bonus();
    result_add_score((int)(0.1f * scale));
}

void result_save_rank(void)
{
    int result0;

    result0 = result_get_rank_score();
    game_data_set_last_rank((result0 & 0xff));
}
