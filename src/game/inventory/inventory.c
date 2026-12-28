/* inventory/inventory: 0x0016d600 to 0x0016ece0. The grouping is well supported. */

#include "ps2-helpers/ee-fpr-v1.h"
#include "ps2-helpers/ee-integer-v1.h"
#include "game/inventory/inventory.h"
#include "game/combat/battle_interface.h"
#include "game/event/event_main.h"
#include "game/item/placed_bait.h"
#include "game/lighting/flashlight.h"
#include "game/main/frame_time.h"
#include "game/main/result_statistics.h"
#include "game/map/room_lookup.h"
#include "game/player/player_access.h"
#include "game/save/game_data.h"
#include "game/texture/noise_texture_layers.h"

/* State layout inferred from the reset and flag setters. */
typedef struct {
    unsigned char data[0x23c], mode:2, rest:6, extra, first, second, gap[4];
    int value;
    short field248, unused[2], field24e, field250, field252;
    unsigned char tail[0x20];
} State;
typedef struct {
    short id;
    short val;
} Entry;
typedef struct {
    unsigned char b0 : 2;
} Bits16e;
typedef struct {
    unsigned char state : 2;
} Flags;
/* Provisional option flags. */
typedef struct {
    unsigned char b0:1, b1:1, b2:1, b3:1, b4:1, b5:1, b6:1, b7:1;
} Flags_16e400;
typedef struct {
    unsigned char b0 : 1;
    unsigned char b1 : 1;
    unsigned char b2 : 1;
    unsigned char b3 : 1;
    unsigned char b4 : 1;
    unsigned char b5 : 1;
    unsigned char b6 : 1;
    unsigned char b7 : 1;
} Flags_16e650;

extern void memcpy(int, void *, int);
extern int sound_se_play_at(int, void *, int, int, float, float);
extern unsigned char inventory_get_weapon_code(void);
extern short inventory_get_selected_supply(void);
extern unsigned char inventory_get_supply_slot(void);
extern void player_get_position(float *);
extern void player_set_supply_slot(int);
extern int game_data_is_beginner_mode(void);
extern void memory_clear(void *, unsigned);
extern signed char inventory_magazine_sizes_shifted_base[];
extern short inventory_weapon_code_item_table[];
extern short inventory_item_weapon_code_table[];
extern short inventory_slot_ammo_item_table[];
extern unsigned char inventory_supply_slot_item_table[];
extern Entry inventory_supply_item_slot_table[];
extern short inventory_weapon_code_kind_table[];
extern int inventory_flashlight_is_suppressed;
extern int inventory_item_use_event;
extern Entry *inventory_supply_table_entry;
extern unsigned int inventory_owned_items_32;
extern unsigned short inventory_item_counts[];
extern Flags inventory_in_use_flags_alt;
extern signed char inventory_weapon_code;
extern signed char inventory_supply_slot;
extern float inventory_flashlight_level;
extern float inventory_flashlight_level;
extern short inventory_menu_supply_item;
extern short inventory_menu_weapon_item;
extern short inventory_menu_equipment_item;
extern short inventory_requested_weapon_code;
extern short inventory_last_weapon_code;
extern short inventory_selected_supply_item;
extern short inventory_selected_supply_item;
extern int inventory_flashlight_is_suppressed;

void inventory_reset(void)
{
    extern State inventory_state;
    memory_clear(&inventory_state, sizeof(State));
    inventory_state.value = 0;
    inventory_state.first = 0;
    inventory_state.second = 0;
    inventory_state.field248 = 0;
    inventory_state.field24e = 0;
    inventory_state.field252 = 0;
    inventory_state.field250 = 0;
    inventory_flashlight_is_suppressed = 0;
    inventory_state.mode = 0;
    inventory_add_item(31);
    inventory_add_item(33);
    inventory_add_item(32);
    placed_bait_reset();
}

/* SH3_RODATA 0x003be640 */
void inventory_add_item(int id)
{
    extern unsigned inventory_owned_items[];
    int amount;
    unsigned short *quantity;
    int total;

    unsigned mask = 1U << (id & 31);
    inventory_owned_items[id >> 5] |= mask;
    result_record_item(id, mask);
    switch (id) {
    case 9:
    case 14:
        amount = 4;
        break;
    case 10:
        amount = 0;
        break;
    case 15:
        amount = 10;
        break;
    case 11:
    case 16:
        amount = 6;
        break;
    case 12:
        amount = 0;
        break;
    case 13:
    case 17:
        amount = 32;
        break;
    case 21:
        amount = 4;
        break;
    case 18:
    case 19:
    case 20:
        amount = 1;
        break;
    default:
        return;
    }
    switch (id) {
    case 14:
    case 15:
    case 16:
    case 17: {
        int multiplier = (unsigned char)option_get_bullet_adjust();
        if (game_data_is_beginner_mode())
            multiplier = sh3_int_max(2, multiplier);
        amount *= multiplier;
        break;
    }
    }
    quantity = &inventory_item_counts[id - 9];
    total = *quantity + amount;
    total = sh3_int_min(999, total);
    *quantity = total;
}

/* SH3_RODATA 0x003be680 */
/* The resource ID indexes the existing flag bitset before dispatch. */
void inventory_remove_item(int id)
{
    extern unsigned inventory_owned_items[];
    extern int inventory_get_selected_supply(void);
    int index;
    inventory_owned_items[id >> 5] &= ~(1u << (id & 31));
    if (id == inventory_get_weapon()) inventory_equip_weapon(0);
    if (id == inventory_get_selected_supply()) inventory_set_selected_supply(0);
    switch (id) {
    case 18: case 19: case 20:
        inventory_set_item_in_use(id, 0);
        break;
    default:
        return;
    case 9: case 10: case 11: case 12: case 13:
    case 14: case 15: case 16: case 17: case 21:
        break;
    }
    index = id - 9;
    inventory_item_counts[index] = 0;
}

/* The covered indices use a counter. The other indices use flag bits. */
int inventory_consume_item(int index)
{
    extern volatile unsigned short inventory_item_counts_by_item[];
    extern unsigned int inventory_owned_items[];
    unsigned int bit;
    if (index >= 9 && index < 22) {
        --inventory_item_counts_by_item[index];
        if (inventory_item_counts_by_item[index] != 0)
            return 1;
    }

    if (index < 9 || index > 21) {
        int bitIndex = index & 31;
        index >>= 5;
        bit = ~(1u << bitIndex);
        inventory_owned_items[index] &= bit;
    }
    return 0;
}

int inventory_get_item_count(int index)
{
    extern unsigned int inventory_owned_items[];
    extern const unsigned short inventory_item_counts_by_item[];
    if (!((inventory_owned_items[index >> 5] >> (index & 31)) & 1))
        return 0;
    if (index >= 9 && index < 22)
        return inventory_item_counts_by_item[index];
    return 1;
}

 int inventory_get_weapon_ammo(void) { return inventory_get_item_count(inventory_get_weapon()); }

int inventory_get_reserve_ammo(void)
{
    int result0;

    result0 = inventory_get_weapon();
    switch (result0) {
    case 9:
        return inventory_get_item_count(14);
    case 10:
        return inventory_get_item_count(15);
    case 11:
        return inventory_get_item_count(16);
    case 12:
        return inventory_get_item_count(17);
    default:
        return 0;
    }
}

int inventory_spend_round(int id)
{
    extern unsigned int inventory_owned_items[];
    extern unsigned short inventory_item_counts_by_item[];
    int special = 13;
    if (id == 0)
        id = inventory_get_weapon();
    if (((inventory_owned_items[id >> 5] >> (id & 31)) & 1u) != 0) {
        if (id >= 9 && id <= special)
            goto found;
    }
    return 0;
found:
    if (id == special)
        return inventory_item_counts_by_item[id];
    inventory_consume_item(id);
    return inventory_item_counts_by_item[id];
}

unsigned short inventory_reload_weapon(int id)
{
    extern unsigned inventory_owned_items[];
    extern unsigned short inventory_item_counts_by_item[];
    int source, dest;

    if (id == 0)
        id = inventory_get_weapon();
    if (((inventory_owned_items[id >> 5] >> (id & 31)) & 1) == 0 || id < 9 || 17 < id)
        return 0;
    if (id < 14) {
        dest = id;
        source = id + 5;
    } else {
        dest = id - 5;
        source = id;
    }
    inventory_item_counts_by_item[source] += inventory_item_counts_by_item[dest];
    inventory_item_counts_by_item[dest] = sh3_int_min(inventory_item_counts_by_item[source], inventory_magazine_sizes_shifted_base[dest]);
    inventory_item_counts_by_item[source] -= inventory_item_counts_by_item[dest];
    return inventory_item_counts_by_item[id];
}

 int inventory_get_weapon(void) {
    extern int inventory_get_weapon_code(void); return inventory_weapon_code_to_item(inventory_get_weapon_code()); }

int inventory_weapon_code_to_item(int i) { return inventory_weapon_code_item_table[i]; }

/* Signature and global addresses provisional. */ unsigned char inventory_get_weapon_code(void) { return *(unsigned char *)0x1d31c2e; }

void inventory_equip_weapon(int a0) {
    int v;

    v = inventory_item_weapon_code_table[a0];
    if (inventory_is_item_in_use(0x18) != 0) {
        switch (a0) {
            case 0xA:
                v = 0xF;
                break;
            case 0xC:
                v = 0x10;
                break;
            case 0xD:
                v = 0x12;
                break;
        }
    }
    inventory_set_weapon_code(v);
}

void inventory_set_weapon_code(int s1) {
    extern int inventory_get_supply_slot(void);
    short s0 = 4;
    inventory_requested_weapon_code = s1;
    switch (inventory_requested_weapon_code) {
    case 1:
    case 15:
        s0--;
    case 2:
        s0--;
    case 3:
    case 16:
        s0--;
    case 8:
        if (inventory_get_supply_slot() != 0 && inventory_get_supply_slot() < 5) {
            inventory_set_selected_supply(inventory_slot_ammo_item_table[s0]);
        }
    case 17:
    case 18:
        inventory_last_weapon_code = inventory_requested_weapon_code;
        break;
    }
    inventory_weapon_code = s1;
}

short inventory_get_selected_supply(void)
{
    extern int inventory_get_supply_slot(void);
    int result0;
    short value2;

    result0 = inventory_get_supply_slot();
    value2 = *(short *)((inventory_supply_slot_item_table + ((unsigned)result0 * 2)));
    return value2;
}

/* Signature and global addresses provisional. */ unsigned char inventory_get_supply_slot(void) { return *(unsigned char *)0x1d31c2f; }

void inventory_set_selected_supply(int target) {
    for (inventory_supply_table_entry = inventory_supply_item_slot_table; inventory_supply_table_entry->id != 0; inventory_supply_table_entry++) {
        if (inventory_supply_table_entry->id == target) {
            break;
        }
    }
    inventory_set_supply_slot(inventory_supply_table_entry->val);
    inventory_selected_supply_item = inventory_supply_table_entry->id;
}

void inventory_set_supply_slot(int arg0)
{
    inventory_supply_slot = arg0;
    player_set_supply_slot(arg0);
}

int inventory_get_weapon_kind(void) {
    extern int inventory_get_weapon_code(void);
    int v;

    v = inventory_weapon_code_kind_table[inventory_get_weapon_code()];
    if (inventory_is_item_in_use(0x18) != 0) {
        switch (v) {
            case 0x801:
                v = 0x80F;
                break;
            case 0x803:
                v = 0x810;
                break;
            case 0x811:
                v = 0x812;
                break;
        }
    }
    return v;
}

void inventory_switch_flashlight(int a0) {
    extern Bits16e inventory_in_use_flags;
    if ((inventory_owned_items_32 >> 2) & 1) {
        if (a0 == 0) {
            if (inventory_in_use_flags.b0 == 0 || inventory_in_use_flags.b0 == 3) {
                inventory_in_use_flags.b0 = 2;
            } else {
                inventory_in_use_flags.b0 = 3;
            }
        } else {
            if (inventory_in_use_flags.b0 == 0 || inventory_in_use_flags.b0 == 3) {
                inventory_in_use_flags.b0 = 1;
                inventory_flashlight_level = 1.0f;
            } else {
                inventory_flashlight_level = 0.0f;
                inventory_in_use_flags.b0 = 0;
            }
        }
    }
}

int inventory_has_light(void)
{
    if (map_room_is_dark(0) == 0 || inventory_flashlight_level > 0.7f)
        return 1;
    return 0;
}

unsigned int inventory_get_flashlight_state(void) {
    extern unsigned char inventory_in_use_flags; return inventory_in_use_flags & 3; }

 void inventory_set_flashlight_suppress(unsigned int x) {
     inventory_flashlight_is_suppressed=(int)(x); }

void inventory_update_flashlight(void) {
    if (inventory_in_use_flags_alt.state == 2) {
        inventory_flashlight_level += frame_get_seconds();
        if (inventory_flashlight_level >= 1.0f) {
            inventory_flashlight_level = 1.0f;
            inventory_in_use_flags_alt.state = 1;
        }
    } else if (inventory_in_use_flags_alt.state == 3) {
        inventory_flashlight_level -= frame_get_seconds();
        if (inventory_flashlight_level <= 0.0f) {
            inventory_flashlight_level = 0.0f;
            inventory_in_use_flags_alt.state = 0;
        }
    }
    if (inventory_flashlight_level != 0.0f && inventory_flashlight_is_suppressed != 0) {
        flashlight_set_level(0.00001f);
    } else {
        flashlight_set_level(inventory_flashlight_level);
    }
}

void inventory_save_state(char *arg0)
{
    extern unsigned char inventory_state[];
    memcpy((int)arg0, inventory_state, 0x274);
}

void inventory_load_state(char *arg0)
{
    extern unsigned char inventory_state[];
    extern void memcpy(void *, int, int);
    memcpy(inventory_state, (int)arg0, 0x274);
    placed_bait_set_restore_flag(1);
}

int inventory_get_last_gun(void)
{
    short value0;

    value0 = inventory_last_weapon_code;
    return inventory_weapon_code_to_item(value0);
}

/* SH3_RODATA 0x003be6c0 */
void inventory_set_menu_value(int arg0,unsigned short arg1)
{
    extern signed char inventory_menu_focused_row;
    extern signed char inventory_menu_top_row_index;
    switch(arg0) {
    case 0:
        inventory_menu_supply_item = arg1;
        break;
    case 1:
        inventory_menu_weapon_item = arg1;
        break;
    case 2:
        inventory_menu_equipment_item = arg1;
        break;
    case 3:
        inventory_requested_weapon_code = arg1;
        break;
    case 4:
        inventory_last_weapon_code = arg1;
        break;
    case 5:
        inventory_selected_supply_item = arg1;
        break;
    case 6:
        inventory_menu_focused_row = (signed char)arg1;
        break;
    case 7:
        inventory_menu_top_row_index = (signed char)arg1;
    }
}

/* SH3_RODATA 0x003be6e0 */
int inventory_get_menu_value(int arg0)
{
    extern unsigned char inventory_menu_focused_row;
    extern unsigned char inventory_menu_top_row_index;
    unsigned uVar1;

    uVar1 = 0;
    switch(arg0) {
    case 0:
        uVar1 = (unsigned)inventory_menu_supply_item;
        break;
    case 1:
        uVar1 = (unsigned)inventory_menu_weapon_item;
        break;
    case 2:
        uVar1 = (unsigned)inventory_menu_equipment_item;
        break;
    case 3:
        uVar1 = (unsigned)inventory_requested_weapon_code;
        break;
    case 4:
        uVar1 = (unsigned)inventory_last_weapon_code;
        break;
    case 5:
        uVar1 = (unsigned)inventory_selected_supply_item;
        break;
    case 6:
        uVar1 = (unsigned)inventory_menu_focused_row;
        break;
    case 7:
        uVar1 = (unsigned)inventory_menu_top_row_index;
    }
    return uVar1;
}

int inventory_set_item_in_use(int id, int value)
{
    extern Flags_16e400 inventory_in_use_flags;
    extern Flags_16e400 inventory_extra_in_use_flags;
    switch (id) {
    case 34:
        switch (inventory_get_flashlight_state()) {
        case 1: case 2:
            if (!value) inventory_switch_flashlight(1);
            return 1;
        default:
            if (value) inventory_switch_flashlight(1);
            return 1;
        }
    case 24:
        inventory_in_use_flags.b2 = value;
        inventory_equip_weapon(inventory_get_weapon());
        return 1;
    case 31: inventory_in_use_flags.b3 = value; return 1;
    case 22: inventory_in_use_flags.b4 = value; return 1;
    case 26: inventory_extra_in_use_flags.b0 = value; return 1;
    case 18: inventory_in_use_flags.b5 = value; return 1;
    case 19: inventory_in_use_flags.b6 = value; return 1;
    case 20: inventory_in_use_flags.b7 = value; return 1;
    default:
        if (id >= 82 && id < 108) {
            if (value) inventory_set_costume(id);
            else inventory_set_costume(0);
            return 1;
        }
        return 0;
    }
}

int inventory_is_item_in_use(int id)
{
    extern Flags_16e650 inventory_in_use_flags;
    extern Flags_16e650 inventory_extra_in_use_flags;
    switch (id) {
    case 34: {
        switch (inventory_get_flashlight_state()) {
        case 1:
        case 2:
            return 1;
        }
        return 0;
    }
    case 24:
        return inventory_in_use_flags.b2;
    case 31:
        return inventory_in_use_flags.b3;
    case 22:
        return inventory_in_use_flags.b4;
    case 26:
        return inventory_extra_in_use_flags.b0;
    case 18:
        return inventory_in_use_flags.b5;
    case 19:
        return inventory_in_use_flags.b6;
    case 20:
        return inventory_in_use_flags.b7;
    default:
        return id == inventory_get_costume();
    }
}

 int inventory_set_radio_volume(int a,int b) {
    extern char inventory_radio_volume; if (a!=31) return 0; inventory_radio_volume=b; return 1; }

 int inventory_get_radio_volume(int a) {
    extern signed char inventory_radio_volume; if (a!=31) return 0; return inventory_radio_volume; }

void inventory_set_costume(int arg0)
{
    extern signed char inventory_costume_number;
    extern int event_flags_3232;
    int lVar1;

    if (!((arg0 < 0x52) || (0x6b < arg0))) {
        inventory_costume_number = (signed char)arg0 + -0x51;
        if ((arg0 == 0x52) && (lVar1 = noise_layer_has_active(), lVar1 == 0)) {
            event_flags_3232 = event_flags_3232 | 0x20000000;
        }
        else {
            event_flags_3232 = event_flags_3232 & 0xdfffffff;
        }
    }
    else {
        inventory_costume_number = '\0';
        event_flags_3232 = event_flags_3232 & 0xdfffffff;
    }
}

 int inventory_get_costume(void) {
    extern unsigned char inventory_costume_number; unsigned char x=inventory_costume_number; if (x) return x+81; return 0; }

int inventory_use_healing_item(int a0) {
    float f20;
    float total;
    float zero;
    f20 = battle_get_player_health_percent();

    switch (a0) {
    case 0x12:
        f20 = 25.01f;
        break;
    case 0x13:
        f20 = 50.01f;
        break;
    case 0x14:
        f20 = 100.01f;
        break;
    case 0x21: {
        float nil = sh3_fpr_bits(0u);
        float regular = sh3_fpr_bits(0x42480a3du);
        zero = 0.0f;
        regular += f20;
        if (regular != nil) {
            if (inventory_is_item_in_use(0x13) != 0 && inventory_use_healing_item(0x13) != 0) {
                return 1;
            }
        }
        total = 25.01f;
        total += f20;
        if (total != zero && inventory_is_item_in_use(0x12) != 0 && inventory_use_healing_item(0x12) != 0) {
            return 1;
        }
        if (inventory_is_item_in_use(0x12) != 0 && inventory_use_healing_item(0x12) != 0) {
            return 1;
        }
        if (inventory_is_item_in_use(0x13) != 0 && inventory_use_healing_item(0x13) != 0) {
            return 1;
        }
        if (inventory_is_item_in_use(0x14) != 0 && inventory_use_healing_item(0x14) != 0) {
            return 1;
        }
        return 0;
    }
    default:
        return 0;
    }

    if (inventory_get_item_count(a0) > 0) {
        battle_add_player_health(f20, a0);
        inventory_consume_item(a0);
        return 1;
    }
    return 0;
}

int inventory_can_use_item_here(int arg0)
{
    inventory_item_use_event = event_find_triggered(0,arg0,1);
    return inventory_item_use_event == -1 ^ 1;
}

/* SH3_RODATA 0x003be700 */
void inventory_use_selected_supply(void)
{
    extern int inventory_get_supply_slot(void);
    extern int inventory_get_selected_supply(void);
    float pos[4];
    short mode=(short)inventory_get_supply_slot();
    switch(mode){
    case 0x1:
    case 0x2:
    case 0x3:
    case 0x4:
        inventory_quick_reload(mode);
        break;
    case 0x5:
    case 0x6:
    case 0x7:
    case 0x9:
        if (inventory_use_healing_item(inventory_get_selected_supply())) {
            player_get_position(pos);
            sound_se_play_at(0x2b21, pos, 1, -0x200, 1.0f, 32000.0f);
        }
        break;
    case 0x0:
    case 0x8:
    default:
        break;
    }
}

static inline int counts_differ(short second, short first)
{
    return first != second;
}
void inventory_quick_reload(int type)
{
    extern int inventory_get_weapon_code(void);
    extern int inventory_get_selected_supply(void);
    short current;
    short before, after;
    switch ((short)inventory_get_weapon_code()) {
    case 1:
    case 15:
        if ((short)type != 1)
            return;
        break;
    case 2:
        if ((short)type != 2)
            return;
        break;
    case 3:
    case 16:
        if ((short)type != 3)
            return;
        break;
    case 8:
        if ((short)type != 4)
            return;
        break;
    default:
        return;
    }
    current = (short)inventory_get_reserve_ammo();
    if (current != 0) {
        if (counts_differ(after = (short)inventory_reload_weapon(inventory_get_selected_supply()), before = (short)current))
            player_request_event_action(15);
    }
}

/* SH3_RODATA 0x003be730 */
void inventory_flag_supply_levels(int phase)
{
    extern unsigned event_flags_3232;
    int a,b;
    a=inventory_get_item_count(10)+inventory_get_item_count(15)+inventory_get_item_count(11)*3 +
      inventory_get_item_count(16)*3 +
      inventory_get_item_count(12)/2 +
      inventory_get_item_count(17)/2 +
      inventory_get_item_count(9)*2 +
      inventory_get_item_count(14)*2;
    b=inventory_get_item_count(18)+inventory_get_item_count(19)*2+inventory_get_item_count(20)*3;
    if(game_data_is_beginner_mode()){
        a-=100;
        b-=30;
    }else if(game_data_get_action_level()==1){
        a-=30;
        b-=20;
    }
    switch(phase){
    case 0: break;
    case 1:
        if(a>50)event_flags_3232|=0x1000;
        if(b>10)event_flags_3232|=0x2000;
        break;
    case 2:
        if(a>80)event_flags_3232|=0x4000;
        if(b>15)event_flags_3232|=0x8000;
        break;
    case 3:
        if(a>80)event_flags_3232|=0x10000;
        if(b>20)event_flags_3232|=0x20000;
        break;
    case 4:
        if(a>100)event_flags_3232|=0x40000;
        if(b>20)event_flags_3232|=0x80000;
        break;
    case 5:
        if(a<=50)event_flags_3232|=0x100000;
        if(b<=15)event_flags_3232|=0x200000;
        if(a>130)event_flags_3232|=0x400000;
        if(b>30)event_flags_3232|=0x800000;
        break;
    case 6:
        if(a<=60)event_flags_3232|=0x1000000;
        if(b<=15)event_flags_3232|=0x2000000;
        if(a>150)event_flags_3232|=0x4000000;
        if(b>30)event_flags_3232|=0x8000000;
        break;
    }
}
