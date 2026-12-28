/* input/pad_config: 0x001618a0 to 0x00161b70. The grouping is well supported. */

#include "game/input/pad_config.h"
#include "game/input/pad_manager.h"

typedef struct { int f00; int f04; int f08; int f0c; } Dst;
struct S { int x; int a,b,c; };

extern void debug_printf(const char *, unsigned int, char *);
extern void pad_set_action_rules(int, void *, int);
extern void pad_get_mode(int, unsigned int *);
static int pad_config_get_stick_button(int action);
extern struct S pad_config_action_buttons[];
extern int pad_config_combined_action_buttons;
extern char *pad_config_vslot_name_table[];
extern char pad_config_vslot_debug_format[];
extern int pad_config_layout_table[][19];

/* Query the current action and its mapped alternative. Valid action indices are 0 through 31. */
static int pad_config_get_stick_button(int action)
{
    if (action == 0x14) return 0x18;
    if (action == 0x17) return 0x19;
    if (action == 0x15) return 0x1a;
    if (action == 0x16) return 0x1b;
    return 0;
}

int pad_config_is_action_pressed(int action)
{
    int mapped = pad_config_get_stick_button(action);
    if (pad_is_action_on_in_mode(0, 0, 1, 1u << action) != 0 ||
        (mapped != 0 && pad_is_button_on(0, 1, 1u << mapped) != 0))
        return 1;
    return 0;
}

int pad_config_is_action_repeated(int action)
{
    int mapped = pad_config_get_stick_button(action);
    if (pad_is_action_repeated(0, 0, action) != 0 ||
        (mapped != 0 && pad_is_button_repeated(0, mapped) != 0))
        return 1;
    return 0;
}

void pad_config_apply(void)
{
    extern unsigned char pad_config_action_rules[];
    pad_set_action_rules(0, pad_config_action_rules, 0x20);
    pad_set_action_rules(1, pad_config_action_rules, 0x20);
}

void pad_config_debug_cycle_mode(void) {
    unsigned int val;
    if (pad_is_button_on(1, 1, 2) != 0) {
        pad_get_mode(1, &val);
        val++;
        val %= 0x13;
        pad_set_mode(1, val);
        debug_printf(pad_config_vslot_debug_format, val, pad_config_vslot_name_table[val]);
    }
}

void pad_config_set_layout(int a0) {
    extern Dst pad_config_action_rules[19];
    int i;
    for (i = 0; i < 19; i++) {
        pad_config_action_rules[i].f04 = pad_config_layout_table[a0][i];
    }
    pad_config_combined_action_buttons = pad_config_action_rules[0].f04 | pad_config_action_rules[1].f04;
    pad_config_apply();
}

int pad_config_get_action_buttons(int i) { return pad_config_action_buttons[i].x; }
