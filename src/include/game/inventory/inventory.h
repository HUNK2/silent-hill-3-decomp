#ifndef SH3_GAME_INVENTORY_INVENTORY_H
#define SH3_GAME_INVENTORY_INVENTORY_H

/* Functions of game/inventory/inventory.c. */
void inventory_reset(void);
void inventory_add_item(int id);
void inventory_remove_item(int id);
int inventory_consume_item(int index);
int inventory_get_item_count(int index);
int inventory_get_weapon_ammo(void);
int inventory_get_reserve_ammo(void);
int inventory_spend_round(int id);
unsigned short inventory_reload_weapon(int id);
int inventory_get_weapon(void);
int inventory_weapon_code_to_item(int i);
void inventory_equip_weapon(int a0);
void inventory_set_weapon_code(int s1);
void inventory_set_selected_supply(int target);
void inventory_set_supply_slot(int arg0);
int inventory_get_weapon_kind(void);
void inventory_switch_flashlight(int a0);
int inventory_has_light(void);
unsigned int inventory_get_flashlight_state(void);
void inventory_set_flashlight_suppress(unsigned int x);
void inventory_update_flashlight(void);
void inventory_load_state(char *arg0);
int inventory_get_last_gun(void);
int inventory_get_menu_value(int arg0);
int inventory_set_item_in_use(int id, int value);
int inventory_is_item_in_use(int id);
void inventory_set_costume(int arg0);
int inventory_get_costume(void);
int inventory_use_healing_item(int a0);
int inventory_can_use_item_here(int arg0);
void inventory_use_selected_supply(void);
void inventory_quick_reload(int type);
void inventory_flag_supply_levels(int phase);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   inventory_get_weapon_code,
   inventory_get_selected_supply,
   inventory_get_supply_slot,
   inventory_save_state,
   inventory_set_menu_value,
   inventory_set_radio_volume,
   inventory_get_radio_volume. */

#endif
