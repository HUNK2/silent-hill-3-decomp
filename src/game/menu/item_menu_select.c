/* menu/item_menu_select: 0x002aa750 to 0x002b1420. The grouping is well supported. */

#include "sprite.h"
#include "vector.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/vu-fixed4-v1.h"
#include "game/menu/item_menu_select.h"
#include "game/combat/battle_interface.h"
#include "game/effect/screen_fade.h"
#include "game/event/event_common.h"
#include "game/event/event_main.h"
#include "game/file/file_server_requests.h"
#include "game/graphics/picture_2d.h"
#include "game/input/pad_manager.h"
#include "game/inventory/inventory.h"
#include "game/inventory/item_menu_frame_draw.h"
#include "game/item/item_attributes_and_combine.h"
#include "game/item/placed_bait.h"
#include "game/main/frame_time.h"
#include "game/main/mode_stack.h"
#include "game/main/result_statistics.h"
#include "game/map/map_screen.h"
#include "game/menu/memo_screen.h"
#include "game/menu/menu_message_resources.h"
#include "game/menu/menu_sounds.h"
#include "game/menu/message_file.h"
#include "game/menu/title_menu.h"
#include "game/save/game_data.h"

typedef struct Menu Menu;
typedef struct Mgr Mgr;
typedef struct ObjA2A ObjA2A;
typedef struct Icon Icon;

struct S { char pad[0x104]; float notice_level; char q[16]; int notice_color,notice_message; };
typedef struct { char pad[0xf8]; float transition_level,transition_speed; } S_2aa850;
/* The earlier menu helpers leave temporary registers of the caller untouched.
   Field names, item numbers and screen offsets are provisional. */
/* Inferred menu icon records. The fifth integer argument is forwarded
   as zero here and its role is unknown. */
struct Icon {
    int fields[17];
};
typedef struct {
    float transition_level;
    char reserved04[0x3c];
    int templateId, parameter1, parameter2;
    short mode;
    char reserved4e[0x56];
    Icon icon_sprites[41];
    int reservedb88[2];
    void *next_sprite;
    int combine_count;
    int codes[4];
} MenuDraw;
typedef struct {
    float value;
    unsigned char reserved[0x30];
} Record;
/* Provisional menu mode state and query interpretation. */
struct Menu {
    char reserved00[0x38];
    Record items[1];
    char reserved6c[0x18];
    int focused_row;
    int previous_row;
    int current_list;
    int reserved90;
    int selected[4];
    int reserveda4;
    int counts[4];
    int reservedb8;
    int limits[3];
    int reservedc8[3];
    int *items_d4[4][2];
    int reservedf4;
    MenuDraw draw;
};
/* The preserved normalized value uses the earlier conversion helpers' registers. */
typedef struct {
    char prefix[0x10c];
    float pulse_clock;
} State;
/* The field at +8 is the first channel. Each channel stores three vectors and a timer. */
typedef struct { float target[4], current[4], previous[4], remaining; } Channel;
typedef struct { char prefix[8]; Channel channels[5]; } State_2aaa40;
/* Per-channel vector and timing names are provisional. */

typedef struct { Vec4 target, current, previous; float remaining; } Channel_2aabe0;
typedef struct { char prefix[8]; Channel_2aabe0 channels[5]; } State_2aabe0;
/* Timed display effects and sprite cursor reset. Member names inferred. */
typedef struct {
    char header[112];
    float unused_countdown, unused_countdown_speed;
    char data[128];
    float transition_level, transition_speed, arrow_phase, notice_level, text_fade, pulse_clock;
    char flags[12];
    int notice_message;
    char state[0xc84-0x120];
    void *sprites, *next_sprite;
} Display;
typedef struct { char pad[0xf8]; float transition_level; } S_2ab160;
typedef struct {
    int count;
    int *items;
} MenuEntries;
typedef struct {
    int work_size;
    int *next_free;
    char pad08[0x7c];
    int focused_row, previous_row, current_list;
    int reserved;
    int selected;
    char pad98[0x10];
    int count;
    char padac[0x24];
    MenuEntries entries;
} MenuState;
/* Collect selectable item IDs and pad the row to its minimum width. */
typedef struct {
    int count;
    int *items;
} Slot;
typedef struct {
    char work_size[4];
    int *next_free;
    char pad08[0x8c];
    int selected_indices[5];
    int entry_counts[5];
    char padbc[0x14];
    Slot lists[5];
} State_2ab3c0;
typedef struct {
    int capacity;
    char *cursor;
} Workspace_2ab6c0;
typedef struct {
    int f94;
    int idx0;
    int idx1;
    int idx2;
} SubA;
typedef struct {
    char pad0[0xC];
    int *p0;
    int pad10;
    int *p1;
    int pad18;
    int *p2;
} SubB;
struct Mgr {
    char reserved00[0x84];
    int focused_row;
    char pad88[12];
    SubA a;
    int fA4;
    unsigned char padA8[16];
    int fB8;
    char reservedbc[0x14];
    SubB b;
    int fF0;
    int fF4;
    char reservedf8[0x2c];
    int item_messages;
    int extra_item_messages;
    char reserved12c[0xb60];
    int combine_count;
    int arr[1];
};
typedef struct { char pad[4]; int *values; } E;
 typedef struct { char pad[0xd0]; E entries[]; } S_2ab7e0;
typedef struct {
    int count;
    int *items;
} Collection;
typedef struct {
    char opaque[0x8c];
    int current_list;
    int reserved;
    int selected[15];
    Collection collections[32];
} State_2ab810;
/* Labels and packed menu colors are provisional. */
typedef struct {
    char reserved00[0x84];
    int focused_row, previous_row, current_list;
    char reserved90[0x74];
    float notice_level;
    char reserved108[0x10];
    int notice_color, notice_message;
    int examine_page;
    char reserved124[0xb68];
    int combine_count;
    int items[1];
} MenuState_2ab890;
/* The stored queue count is nonnegative. It is capped before scanning and appending. Record meanings are provisional. */
typedef struct {
    char reserved[0xc8c];
    int combine_count;
    int combine_items[3];
} Queue;
typedef struct {
    char fields[0xc8c];
    int combine_count;
    void *items[];
} List;
/* Packed 12.4 screen coordinates. Sprite field meanings and loop selection provisional. */

/* Leaf conversions preserve the input registers through the color calculations. */
/* Inferred menu texture and 12.4 fixed-point screen coordinates. */

typedef struct { char work[0xc88]; Sprite *next_sprite; } Batch;
/* Inventory cursor arrows. Inferred names and scale semantics.
   Assumes row in [0,3], valid display coordinates and initialized
   rectangle outputs. Getter context preserves a0 across the call. */
typedef struct {
    unsigned char prefix[0x84];
    int focused_row,unknown[3],indices[4],counts[5],entries;
    unsigned char rest[0x44];
    float arrow_phase;
} Inventory;
/* Byte cursor inferred from the return value of the command writer. */
typedef struct { char data[0xc88]; char *next_sprite; } Context;
/* Menu, selection glow and gauge drawing. Names and types are inferred.
 * title_password_draw_background is an unrelated verified predecessor, included only because the
 * order of two independent constant loads (0.2f before 1.0f, gauge < 50 case)
 * depends on what the compiler processed earlier. File grouping is not proven.
 * The other four context functions are helpers called here. They are static so
 * the compiler knows which registers they preserve. */
/* Inventory sprite batch. Names, resource and UV types inferred.
   Assumes required slots have been reserved for up to three sprites,
   standard display bounds and that the geometry query initializes all
   six outputs before drawing. */
struct ObjA2A {
    int texture;
    int other;
    int extra;
    short layer;
};
struct ObjB2A {
    int f00;
    int f04;
    int f08;
    char pad0c[0x23];
    signed char f2f;
    signed char f30;
    signed char f31;
    signed char f32;
    signed char f33;
    signed char f34;
    char pad35[0xb];
    short f40;
    short f42;
};
typedef struct { int count; int *items; } Entries;
typedef struct {
    char reserved00[0x84];
    int focused_row;
    char reserved88[0xc];
    int selected;
    char reserved98[0x10];
    int count;
    char reservedac[0x24];
    Entries entries;
    char reservedd8[0x28];
    float arrow_phase;
    char reserved104[0xb88];
    int combine_count;
} Menu_2ad200;

typedef struct { short id[15]; } Labels;
/* Array layout follows the two indexed word loads. Track and cursor names are provisional. */
/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Register preservation through direct calls is inferred from Ghidra. */
/* Register-based calling conventions are inferred and need review. */
typedef struct { char unknown[0x94]; int selected_indices[5], entry_counts[5]; } TrackSet;
typedef struct {
    char opaque[0x8c];
    int active;
    int reserved;
    int selected[14];
    int position;
    Collection collections[32];
} State_2af9f0;
typedef struct {
    char pad00[0x84];
    int focused_row, previous_row, current_list;
    int reserved;
    int selected;
    char pad98[0x10];
    int counts[11];
    int *entries;
} MenuState_2afaa0;
/* Request and player status meanings are provisional. */
typedef struct {
    unsigned char pad0[0x11c];
    int notice_message;
} Player;
typedef struct {
    unsigned char pad0[0x104];
    float notice_level;
    unsigned char pad108[0x10];
    int notice_color, notice_message;
} Player_2b00f0;

typedef struct {
    char work[0x148];
    ObjA2A item_picture_upload;
    char unknown[0xb30];
    Sprite *next_sprite;
} Inventory_2b0660;
typedef struct {
    char prefix[8];
    Channel_2aabe0 cursor_frames[2];
    char meta[0x14];
    int focused_row,unused[3],tab;
    char fields[0x20];
    int count;
} State_2b0a60;
typedef struct { unsigned prefix[4]; float bounds[4]; } Frame;
typedef struct {
    unsigned prefix[2];
    Frame frame;
    float x0, x1, y0, y1;
    float thickness, raw;

} Rect;
typedef union {
    struct { unsigned words[13]; } record[49];
    struct { unsigned char prefix[0xc88]; unsigned char *next_sprite; } screen;
} Context_2b0e10;
/* Inferred inventory navigation and animation state. Button and
   selection names provisional. The float query helpers preserve f12.
   Selection lookup at 002aa990 leaves the item code in a0 for 0016e790.
   Assumes valid item tables and a bounded cursor count. */
typedef struct {
    unsigned char data[0x84];
    int focused_row,previous_row,current_list;
    unsigned char middle[0x3c];
    int new_radio_volume;
    unsigned char lists[0x28];
    float transition_level;
    unsigned char other[0x24];
    int examine_page;
} Inventory_2b1420;

extern int debug_printf(const char *, ...);
extern int sprintf(char *, const char *, ...);
extern unsigned long long multiply_int64(unsigned long long, long long);
extern const unsigned short *message_convert_text(void *);
extern void message_reset_style(void);
extern void message_show(void *, int);
extern int message_get_choice(void);
extern int inventory_get_weapon_code(void);
extern int inventory_get_selected_supply(void);
extern void inventory_set_menu_value(int, int);
extern int inventory_set_radio_volume(int,unsigned char);
extern signed char inventory_get_radio_volume(int);
extern ObjA2A *picture_get_upload(int);
extern struct ObjB2A *picture_get_sprite(int);
extern void game_data_set_seen_memo_count(int);
extern float math_sin(float);
extern float math_cos(float);
extern void memory_clear(void *, int);
static void title_password_draw_background(float f12);
static void item_menu_clear_notice(void);
static float item_menu_get_transition(void);
static float item_menu_get_arrow_phase(void);
static int item_menu_float_to_int(float value);
static float item_menu_int_to_float(int value);
static float item_menu_truncate(float value);
static void item_menu_set_new_volume(int x);
static int item_menu_get_new_volume(void);
static void item_menu_get_volume_range(int *first, int *second, int *third);
static void item_menu_set_cursor_target(int index, float x, float z, float y, float w, float duration);
static float item_menu_lerp(float from, float to, float weight);
static int item_menu_lerp_int(int from, int to, float weight);
static void item_menu_update_cursor(int index, float delta);
extern void item_menu_init(int,int);
static int item_menu_get_work_used(void);
static int item_menu_get_work_free(void);
static int item_menu_is_in_transition(void);
static int item_menu_get_selected_item(void);
static int item_menu_get_selected_item(void);
static int item_menu_get_combine_count(void);
static int item_menu_is_item_picked(int item);
extern int item_menu_trim_combine_count(int);
static void item_menu_set_command(int *list,int i,int label,int enabled);
static void item_menu_get_volume_rect(int *left, int *top, int *right, int *bottom);
extern int item_menu_draw_item_icons(int item,Icon *dst,float x,int depth,float y,float scale,unsigned color,int mode);
static unsigned int item_menu_scale_color(unsigned int color, float redWeight, float greenWeight, float blueWeight, float alphaWeight);
extern int item_menu_adjust_volume(int);
static unsigned int item_menu_get_riddle_order(int index);
static unsigned int item_menu_get_riddle_digit(int index);
static int item_menu_find_riddle_card(unsigned int key);
static void item_menu_get_card_digits(unsigned int key, int *before, int *after);
extern void message_draw_styled_string(int, int, int, unsigned long long, unsigned long long, int, int, int, int);
extern void message_draw_styled_entry(int, int, int, int, unsigned long long, unsigned long long, int, int, int, int);
extern int item_menu_queue_cursor_corners(unsigned char *, int, int, int, int, int, int);
extern int item_menu_queue_cursor_border(unsigned char *, int, int, int, int, int, int, int, int, int, int, int);
extern int item_menu_queue_volume_bars(void *, int, int, int, int, int, unsigned int, int, unsigned int, int, unsigned int, int, unsigned int, int);
extern short item_menu_item_order_table[];
extern char item_menu_work_usage_format_text[];
extern const short item_menu_side_heading_labels[];
extern const short item_menu_top_row_labels[];
extern signed char item_menu_item_icon_table[];
extern char item_menu_item_count_format_text[];
extern Labels item_menu_command_labels;
extern char item_menu_command_result_format_text[];
extern char item_menu_source_file_name_text[];
extern char item_menu_select_function_name_text[];
extern unsigned int riddle_card_order;
extern unsigned int mall_f_01_keypad_code;
extern unsigned inventory_owned_items[];
extern float title_password_dim_amount;
extern int item_menu_input_was_polled;
extern Mgr *item_menu_state_alt;

static int item_menu_float_to_int(float value)
{
    return sh3_fpu_to_int(value);
}

static float item_menu_int_to_float(int value)
{
    return (float)value;
}

static float item_menu_truncate(float value)
{
    return item_menu_int_to_float(item_menu_float_to_int(value));
}

static float item_menu_get_transition(void)
{
    extern Menu *item_menu_state;
    return item_menu_state->draw.transition_level;
}

/* Read the three limits of the selected item. */
static void item_menu_get_volume_range(int *first, int *second, int *third)
{
    extern Menu *item_menu_state;
    if (first) *first = item_menu_state->limits[0];
    if (second) *second = item_menu_state->limits[1];
    if (third) *third = item_menu_state->limits[2];
}

static float item_menu_lerp(float from, float to, float weight)
{
    return from * (1.0f - weight) + to * weight;
}

static int item_menu_lerp_int(int from, int to, float weight)
{
    float x = item_menu_int_to_float(from);
    float y = item_menu_int_to_float(to);
    return item_menu_float_to_int(item_menu_lerp(x, y, weight));
}

/* Rectangle used by the interpolated frame. */
static void item_menu_get_volume_rect(int *left, int *top, int *right, int *bottom)
{
    if (left) *left = -64;
    if (top) *top = -16;
    if (right) *right = 56;
    if (bottom) *bottom = 18;
}

static unsigned int item_menu_scale_color(unsigned int color, float redWeight, float greenWeight,
                                 float blueWeight, float alphaWeight)
{
    unsigned int red = color & 0xff;
    unsigned int green = (color >> 8) & 0xff;
    unsigned int blue = (color >> 16) & 0xff;
    unsigned int alpha = (color >> 24) & 0xff;

    red = item_menu_lerp_int(0, red, redWeight) & 0xff;
    green = (item_menu_lerp_int(0, green, greenWeight) & 0xff) << 8;
    blue = (item_menu_lerp_int(0, blue, blueWeight) & 0xff) << 16;
    alpha = (item_menu_lerp_int(0, alpha, alphaWeight) & 0xff) << 24;
    return red | (green | (alpha | blue));
}

#pragma divbyzerocheck on
/* Dim an entry that is between two positions. */
static inline void fadeByPhase(float *opacity, float phase)
{
    float fade;

    if (phase < 0.0f)
        fade = 2.0f * (0.5f + phase);
    else if (phase <= 0.0f)
        return;
    else
        fade = 2.0f * (0.5f - phase);
    *opacity *= fade;
}
/* Move an icon and set its size. The only caller passes the size it already has. */
static inline void placeIcon(float *x, float *y, int *depth, float *scale,
                             float offsetX, float offsetY, int offsetDepth, const float *size)
{
    *x += offsetX;
    *y += offsetY;
    *depth += offsetDepth;
    *scale = *size;
}
int item_menu_draw_item_list(int action, int interpolate, float columnPhase, float groupPhase)
{
    extern Menu *item_menu_state;
    extern int item_menu_draw_item_icons(int, Icon *, float, int, float, float, unsigned int, int);
    MenuDraw *draw = &item_menu_state->draw;
    Icon *icons = draw->icon_sprites;
    int current = item_menu_state->focused_row;
    float opacity = 1.0f;
    float columnFade = 1.0f;
    int item, length, group, row, column, count, i;
    float base;
    unsigned int color;
    int codes[4];
    float x, y;
    int depth;
    float scale, level;
    int first, second, third;
    int left, top, right, bottom;

    draw->templateId = (int)(int)picture_get_first_image();
    draw->parameter1 = -1;
    draw->parameter2 = -1;
    draw->mode = 4;
    picture_queue_upload(&draw->templateId);

    group = item_menu_state->current_list;
    while (groupPhase <= -0.5f) {
        --group;
        groupPhase += 1.0f;
        if (group <= 0)
            group += 3;
    }
    while (!(groupPhase <= 0.5f)) {
        ++group;
        groupPhase -= 1.0f;
        if (group > 3)
            group -= 3;
    }
    fadeByPhase(&opacity, groupPhase);
    if (opacity < 0.0f)
        opacity = 0.0f;

    column = item_menu_state->selected[group];
    count = item_menu_state->counts[group];
    while (columnPhase <= -0.5f) {
        --column;
        columnPhase += 1.0f;
        if (column < 0)
            column += count;
    }
    while (!(columnPhase <= 0.5f)) {
        ++column;
        columnPhase -= 1.0f;
        if (column >= count)
            column -= count;
    }
    opacity *= columnFade;
    if (opacity < 0.0f)
        opacity = 0.0f;

    for (i = 0; i < 5; ++i) {
        int relative = (i + 1) / 2;
        int index, intensity;
        float step;

        if (i & 1)
            relative = -relative;
        index = column + relative;
        step = item_menu_int_to_float(relative);
        while (index < 0)
            index += count;
        while (index >= count)
            index -= count;
        item = item_menu_state->items_d4[group][0][index];
        item_menu_get_carousel_position(&x, &y, &depth, &scale, &level,
                     (-columnPhase + step) / item_menu_int_to_float(5), -groupPhase);
        placeIcon(&x, &y, &depth, &scale, 82.0f, -104.0f, 5, &scale);
        intensity = sh3_fpu_trunc_minus_sign(128.0f * level * opacity);
        icons += item_menu_draw_item_icons(item, icons, x, depth, y, scale, (unsigned int)intensity * 0x010101u, 0);
        if (i == 0) {
            if (action >= 0 && item == 31 && item_menu_has_item(item)) {
                int startX = (item_menu_float_to_int(x) + 1990) * 16;
                int endY = (item_menu_float_to_int(y) + 2098) * 16;
                int spacingX, spacingY;
                unsigned int corner00, corner01, corner10, corner11;
                unsigned int accent00, accent01;
                int limit, low, high;
                float pulse, weight;
                char *packet;

                item_menu_get_volume_range(&first, &second, &third);
                if (interpolate)
                    limit = item_menu_get_new_volume();
                else
                    limit = item_menu_get_volume();
                if (inventory_is_item_in_use(item)) {
                    corner00 = 0x68c0ff40;
                    corner01 = 0x6840c0ff;
                    corner10 = 0x68c04040;
                    corner11 = 0x68406080;
                } else {
                    corner00 = 0x68408040;
                    corner01 = 0x68406080;
                    corner10 = 0x68604040;
                    corner11 = 0x68405060;
                }
                pulse = 0.8f + 0.2f * item_menu_get_pulse(1.55f);
                accent00 = item_menu_scale_color(corner00, 1.0f, pulse, 1.0f, 1.0f);
                accent01 = item_menu_scale_color(corner01, 1.0f, pulse, 1.0f, 1.0f);
                if (second < limit) {
                    low = second;
                    high = limit;
                } else {
                    accent01 = corner10;
                    low = limit;
                    high = second;
                }
                packet = item_menu_state->draw.next_sprite;
                weight = item_menu_get_transition();
                if (interpolate) {
                    item_menu_get_volume_rect(&left, &top, &right, &bottom);
                    left = item_menu_lerp_int((left + 0x800) * 16, startX, weight);
                    top = item_menu_lerp_int((top + 0x800) * 16, endY - (third + 2) * 16, weight);
                    right = item_menu_lerp_int((right + 0x800) * 16, startX + third * 64, weight);
                    bottom = item_menu_lerp_int((bottom + 0x800) * 16, endY, weight);
                    startX = left;
                    spacingX = (right - startX) / third;
                    endY = bottom;
                    spacingY = (endY - top) / (third + 2);
                } else {
                    spacingX = 64;
                    spacingY = 16;
                }
                packet += item_menu_queue_volume_bars(packet, startX, endY, spacingX, spacingY,
                                       spacingX - 32, accent00, low, accent01, high, corner11,
                                       third, 0x30808080u, 15);
                item_menu_state->draw.next_sprite = packet;
            }
            item_menu_draw_item_info(item, action, 0.0f);
        }
    }

    color = 0x00808080u;
    if (!current)
        color >>= 1;
    base = -160.0f;
    base *= 1.25f;
    for (row = 0; row < 3; ++row) {
        int style, kind;

        length = 0;
        switch (row) {
        case 0:
            style = 1;
            length = item_menu_get_combine_count();
            for (kind = 0; kind < length; ++kind)
                codes[kind] = item_menu_state->draw.codes[kind];
            break;
        case 1:
            style = 2;
            switch (inventory_get_weapon_code()) {
            case 0xf:
            case 0x10:
            case 0x12:
                codes[length++] = 0x18;
                break;
            }
            kind = inventory_get_weapon();
            if (kind)
                codes[length++] = kind;
            break;
        case 2:
            style = 3;
            kind = inventory_get_selected_supply();
            switch (kind) {
            case 0:
                break;
            case 0x21:
                if (inventory_is_item_in_use(0x12))
                    codes[length++] = 0x12;
                if (inventory_is_item_in_use(0x13))
                    codes[length++] = 0x13;
                if (inventory_is_item_in_use(0x14))
                    codes[length++] = 0x14;
                break;
            default:
                codes[length++] = kind;
                break;
            }
            break;
        }

        for (i = 0; i < length; ++i) {
            int offset = i * 50 - (length - 1) * 37;
            float iconX = base + 1.25f * offset;
            float iconY = -112.0f + 80.0f * (row + 1);

            icons += item_menu_draw_item_icons(codes[i], icons, iconX, 5, iconY,
                                  0.5f, color / (current == style ? 1 : 2), 0);
        }
    }
    return 1;
}
#pragma divbyzerocheck reset

float item_menu_get_pulse(float divisor)
{
    extern State *item_menu_state;
    float normalized = item_menu_state->pulse_clock / divisor;
    return math_sin((normalized - item_menu_truncate(normalized)) * 3.1415927f);
}

static void item_menu_set_command(int *list,int i,int label,int enabled)
{
    if(list){
        if(!enabled) label+=15;
        list[i]=label;
    }
}

int item_menu_build_commands(void *list,int item)
{
    int flags,n=0,enabled=0;
    int ids[4],counts[3],size;
    if(item_menu_is_item_shown(item)){
        flags=item_get_attributes(item);
        item_get_count_text(item,ids,counts,&size,0);
        if(item_menu_has_item(item)) enabled=1;
        if(flags&0x400){
            if(item==inventory_get_weapon()) item_menu_set_command(list,n++,12,enabled);
            else item_menu_set_command(list,n++,11,enabled);
        }
        if(flags&0x80){
            int ok=((inventory_owned_items[ids[0]>>5]>>(ids[0]&31))&1)!=0;
            if(ok) ok=counts[1]>0;
            item_menu_set_command(list,n++,10,ok);
        }
        if(flags&0x1000){
            int i;
            for(i=0;i<size;i++) if(counts[i]>0) break;
            item_menu_set_command(list,n++,1,i<size);
        }
        if(flags&1){
            int ok;
            if(item!=21) ok=enabled;
            else ok=enabled & (placed_bait_find_free_slot()!=65535);
            item_menu_set_command(list,n++,2,ok);
        }
        if(flags&2){
            if(item_menu_is_item_picked(item)) item_menu_set_command(list,n++,4,enabled);
            else item_menu_set_command(list,n++,3,enabled);
        }
        if(flags&0x800){
            if((flags&0x1000) && inventory_get_selected_supply()==33){
                if(inventory_is_item_in_use(item)) item_menu_set_command(list,n++,14,1);
                else item_menu_set_command(list,n++,13,1);
            }else{
                if(item==inventory_get_selected_supply()) item_menu_set_command(list,n++,14,1);
                else item_menu_set_command(list,n++,13,1);
            }
        }
        if(flags&4) item_menu_set_command(list,n++,5,enabled);
        if(flags&8){
            item_menu_set_command(list,n++,6,enabled);
            item_menu_set_volume(inventory_get_radio_volume(item)+10);
            item_menu_set_volume_range(0,10,15);
        }
        if(flags&64) item_menu_set_command(list,n++,7,enabled);
        else if(flags&32) item_menu_set_command(list,n++,8,enabled);
        else if(flags&16) item_menu_set_command(list,n++,9,enabled);
    }
    return n;
}

static int item_menu_is_item_picked(int item)
{
    extern MenuState_2ab890 *item_menu_state;
    MenuState_2ab890 *menu = item_menu_state;
    int count = menu->combine_count;
    int found = 0;
    int i;
    if (item != 0) {
        for (i = 0; i < count; ++i) {
            if (menu->items[i] == item) {
                found = 1;
                break;
            }
        }
    }
    return found;
}

static inline float unitClamp(float value)
{
    int above = 1;
    if (value <= 1.0f)
        above = 0;
    if (above)
        value = 1.0f;
    else if (value < 0.0f)
        value = 0.0f;
    return value;
}
static inline float invertFade(float fade)
{
    return 1.0f - fade;
}
static inline float scaleBy(float scale, float value)
{
    scale *= value;
    return scale;
}
static inline int slideOffset(int base, int span, float opacity)
{
    int x = base;
    x -= item_menu_float_to_int(opacity * item_menu_int_to_float(span));
    return x;
}
void item_menu_draw_item_info(int item, int selection, float unused3)
{
    extern MenuState_2ab890 *item_menu_state;
    char text[24];
    int counts[3];
    int label, current, alternate;
    int stopped = 1;
    int special, same;
    int detail, color, overridden;
    int width;
    float fade;

    if (item_menu_state->notice_level <= 0.0f)
        stopped = 0;
    item_get_message_numbers(item, &label, &current, &alternate);
    same = item_menu_state->focused_row == item_menu_state->current_list;
    special = item_menu_has_item(item);
    fade = item_menu_get_text_fade();
    if (selection >= 0 && item_menu_is_item_shown(item)) {
        if (item_get_count_text(item, 0, counts, 0, text) > 0) {
            sprintf(text, item_menu_item_count_format_text, inventory_get_item_count(item));
            item_menu_draw_string(text, 97, -58, 0x080808, (same ? 16 : 8) >> !special, 3, 1, (same && special) ? 4 : 2, 1, 1);
        }
        switch (item) {
        case 0x1f:
        case 0x22: {
            int icon;
            unsigned int color;
            if (inventory_is_item_in_use(item)) {
                icon = 0x103;
                color = 0x020802;
            } else {
                icon = 0x104;
                color = 0x080808;
            }
            item_menu_draw_label(icon, 97, -58, color, (same ? 16 : 8) >> !special, 3, 1, (same && special) ? 4 : 2, 1, 1);
            break;
        }
        }
        if (label >= 0 && !stopped) {
            float opacity;
            int x;
            unsigned int color;
            if (item_menu_is_item_picked(item))
                color = 0x080802;
            else if (item_menu_is_item_equipped(item))
                color = 0x020802;
            else
                color = 0x080808;
            opacity = unitClamp(scaleBy(1.25f, invertFade(fade)));
            x = slideOffset(256, 0x170, opacity);
            item_menu_draw_label(label, x, 88, color, (same ? 16 : 8) >> !special, 3, 0, (same && special) ? 4 : 2, -1, 0);
        }
    }
    color = item_menu_state->notice_color;
    overridden = color != 0;
    detail = -1;
    if (overridden) {
        detail = item_menu_state->notice_message;
    } else if (item_menu_is_item_shown(item)) {
        if (alternate < 0)
            alternate = current;
        if (selection < 0) {
            detail = -1;
        } else if (selection == 0) {
            detail = current;
            color = 0x080808;
        } else {
            detail = item_get_text_page(alternate, item_menu_state->examine_page);
            color = current == alternate ? 0x080808 : 0x020808;
        }
    }
    if (detail >= 0) {
        float opacity = unitClamp(scaleBy(1.25f, invertFade(fade)) - 0.25f);
        int x;
        x = slideOffset(256, 0x16e, opacity);
        if (stopped)
            width = 16;
        else
            width = (same ? 16 : 8) >> (!special && !overridden);
        item_menu_draw_label(detail, x, 128, color, width, 0, 1, 0, -1, 0);
    }
}

static unsigned int item_menu_get_riddle_order(int index)
{
    return (riddle_card_order >> ((4 - index) * 4)) & 15;
}

static int item_menu_find_riddle_card(unsigned int key)
{
    int index = 4;
    do {
        if (item_menu_get_riddle_order(index) == key)
            break;
    } while (--index >= 0);
    return index;
}

static unsigned int item_menu_get_riddle_digit(int index)
{
    return (mall_f_01_keypad_code >> ((3 - index) * 4)) & 15;
}

static void item_menu_get_card_digits(unsigned int key, int *before, int *after)
{
    int previous = 10;
    int next = previous;
    int index = item_menu_find_riddle_card(key);
    if (index > 0)
        previous = item_menu_get_riddle_digit(index - 1);
    if (index < 4)
        next = item_menu_get_riddle_digit(index);
    if (before)
        *before = previous;
    if (after)
        *after = next;
}

static int item_menu_get_selected_item(void)
{
    extern State_2ab810 *item_menu_state;
    State_2ab810 *state = item_menu_state;
    int active = state->current_list;
    int result = 0;
    if (active != 0) {
        int selected = state->selected[active];
        int count = state->collections[active].count;
        if (count <= 0)
            return result;
        result = state->collections[active].items[selected];
    }
    return result;
}

int item_menu_get_picture_layout(int *left, int *top, int *right, int *bottom, int *before, int *after)
{
    float weight = item_menu_get_transition();
    int previous = -1, next = -1;
    int image = 0x69;
    int x0, x1, y0, y1;
    float centerX, centerY, rest, size, height, width;
    int item = item_menu_get_selected_item();

    switch (item) {
    default:
        image = 0x69;
        break;
    case 0x19:
    case 0x24:
        break;
    case 0x27:
        item_menu_get_card_digits(1, &previous, &next);
        image = 0x5f;
        break;
    case 0x28:
        item_menu_get_card_digits(2, &previous, &next);
        image = 0x60;
        break;
    case 0x29:
        item_menu_get_card_digits(3, &previous, &next);
        image = 0x61;
        break;
    case 0x2a:
        item_menu_get_card_digits(4, &previous, &next);
        image = 0x62;
        break;
    case 0x2b:
        item_menu_get_card_digits(5, &previous, &next);
        image = 0x63;
        break;
    case 0x4a:
        image = 0x66;
        break;
    case 0x4b:
        image = 0x65;
        break;
    case 0x4d:
        image = 0x67;
        break;
    case 0x50:
        image = 0x68;
        break;
    case 0x51:
        image = 0x64;
        break;
    }

    if (!(weight <= 1.0f))
        weight = 1.0f;
    if (weight < 0.0f)
        weight = 0.0f;
    centerX = 82.0f * weight;
    rest = 1.0f - weight;
    centerY = -64.0f * rest + -104.0f * weight;
    size = 224.0f * rest;
    width = 96.0f * weight + 224.0f * rest;
    height = 84.0f * weight;
    width = 0.5f * width;
    height += size;
    x0 = sh3_fixed4_from_float(centerX - width);
    x1 = sh3_fixed4_from_float(centerX + width);
    height = 0.5f * height;
    y0 = sh3_fixed4_from_float(centerY - height);
    y1 = sh3_fixed4_from_float(centerY + height);

    if (left)
        *left = x0;
    if (top)
        *top = y0;
    if (right)
        *right = x1;
    if (bottom)
        *bottom = y1;
    if (before)
        *before = previous;
    if (after)
        *after = next;
    return image;
}

void item_menu_convert_text(unsigned short *destination, int id)
{
    const unsigned short *source = message_convert_text((void *)id);
    while ((*destination++ = *source++) != 0xffff) {
    }
}

 void item_menu_show_notice(int a,int b) {
    extern struct S *item_menu_state; if (a>=0) item_menu_state->notice_message=a; item_menu_state->notice_color=b; item_menu_state->notice_level=1.0f; }

void item_menu_show_system_notice(int x,int y) {
    if (x>=0) x=menu_get_notice_message(0<x)+0x400; item_menu_show_notice(x,y); }

static void item_menu_clear_notice(void)
{
    extern unsigned char * item_menu_state;
    unsigned char * value0;
    unsigned char * value1;
    unsigned char * value2;

    value0 = item_menu_state;
    *(int *)(value0 + 0x118) = 0;
    value1 = item_menu_state;
    *(int *)(value1 + 0x11c) = 0x115;
    value2 = item_menu_state;
    *(int *)(value2 + 0x104) = 0;
}

void item_menu_start_transition(float a,float b) {
    extern S_2aa850 *item_menu_state; item_menu_state->transition_level=a; if (b>0.0f) item_menu_state->transition_speed=5.0f; }

void item_menu_set_arrow_phase(float x) {
    extern float *item_menu_state; item_menu_state[64] = x; }

static float item_menu_get_arrow_phase(void) {
    extern float *item_menu_state; return item_menu_state[64]; }

void item_menu_set_text_fade(float x) {
    extern float *item_menu_state; item_menu_state[66] = x; }

float item_menu_get_text_fade(void) {
    extern float *item_menu_state; return item_menu_state[66]; }

/* Global type and signature provisional. */ static void item_menu_set_new_volume(int x) { (*(int **)0x1f63a18)[51] = x; }

/* Global type and signature provisional. */ static int item_menu_get_new_volume(void) { return (*(int **)0x1f63a18)[51]; }

/* Global type and signature provisional. */ void item_menu_set_volume(int x) { (*(int **)0x1f63a18)[50] = x; }

/* Global type and signature provisional. */ int item_menu_get_volume(void) { return (*(int **)0x1f63a18)[50]; }

void item_menu_set_volume_range(int arg0, int arg1, int arg2)
{
    extern unsigned char * item_menu_state;
    unsigned char * value0;
    unsigned char * value1;
    unsigned char * value2;

    value0 = item_menu_state;
    *(int *)(value0 + 0xbc) = arg0;
    value1 = item_menu_state;
    *(int *)(value1 + 0xc0) = arg1;
    value2 = item_menu_state;
    *(int *)(value2 + 0xc4) = arg2;
}

static void item_menu_set_cursor_target(int index, float x, float z, float y, float w, float duration)
{
    extern State_2aaa40 *item_menu_state;
    Channel *channel = &item_menu_state->channels[index];
    int changed = channel->target[0] != x;

    if (changed) channel->target[0] = x;
    changed |= channel->target[1] != y;
    if (changed) channel->target[1] = y;
    changed |= channel->target[2] != z;
    if (changed) channel->target[2] = z;
    changed |= channel->target[3] != w;
    if (changed) channel->target[3] = w;
    if (!(duration < 0.0f)) channel->remaining = duration;
}

float item_menu_is_cursor_settled(int index)
{
    extern Menu *item_menu_state;
    return (float)(item_menu_state->items[index].value <= 0.0f);
}

static void item_menu_update_cursor(int index, float delta)
{
    extern State_2aabe0 *item_menu_state;
    Channel_2aabe0 *channel = &item_menu_state->channels[index];
    float duration = channel->remaining;
    if (duration <= 0.0f) {
        channel->previous = channel->target;
        channel->current = channel->previous;
    } else {
        float remaining = duration - delta;
        Vec4 *previous = &channel->previous;
        Vec4 *current = &channel->current;
        if (remaining < 0.0f) remaining = 0.0f;
        if (remaining <= 0.4f) {
            float weight = remaining / duration;
            previous->x = item_menu_lerp(current->x, previous->x, weight);
            previous->y = item_menu_lerp(current->y, previous->y, weight);
            previous->z = item_menu_lerp(current->z, previous->z, weight);
            previous->w = item_menu_lerp(current->w, previous->w, weight);
        }
        if (!(remaining <= 0.0f)) {
            float weight = remaining / duration;
            current->x = item_menu_lerp(channel->target.x, current->x, weight);
            current->y = item_menu_lerp(channel->target.y, current->y, weight);
            current->z = item_menu_lerp(channel->target.z, current->z, weight);
            current->w = item_menu_lerp(channel->target.w, current->w, weight);
        } else {
            channel->current = channel->target;
        }
        channel->remaining = remaining;
    }
}

static int item_menu_get_work_used(void) {
    extern char *item_menu_state; char *p=item_menu_state; return *(char **)(p+4) - p; }

static int item_menu_get_work_free(void)
{
    extern unsigned char * item_menu_state;
    int result0;
    unsigned char * value2;
    int value3;

    result0 = item_menu_get_work_used();
    value2 = item_menu_state;
    value3 = *(int *)(value2);
    return (value3 - result0);
}

/* Signature and global addresses provisional. */  void item_menu_clear_state(void) { *(int *)0x1f63a18 = 0; }

void item_menu_update_timers(void)
{
    extern Display *item_menu_state;
    float dt = frame_get_seconds();
    if (!item_menu_state) return;
    if ((item_menu_state->unused_countdown -= dt * item_menu_state->unused_countdown_speed) < 0.0f) item_menu_state->unused_countdown = 0.0f;
    if ((item_menu_state->transition_level -= dt * item_menu_state->transition_speed) < 0.0f) item_menu_state->transition_level = 0.0f;
    if ((item_menu_state->text_fade -= dt * item_menu_state->transition_speed) < 0.0f) item_menu_state->text_fade = 0.0f;
    if ((item_menu_state->arrow_phase += 0.8f * dt) > 86400.0f) item_menu_state->arrow_phase = 0.0f;
    if ((item_menu_state->notice_level -= 0.5f * dt) < 0.0f) {
        int next = item_get_text_page(item_menu_state->notice_message,1);
        if (next < 0) item_menu_state->notice_level = 0.0f;
        else {
            item_menu_state->notice_message = next;
            item_menu_state->notice_level = 1.0f;
        }
    }
    if ((item_menu_state->pulse_clock += dt) > 86400.0f) item_menu_state->pulse_clock -= 86400.0f;
    item_menu_update_cursor(0,dt * item_menu_state->transition_speed);
    item_menu_update_cursor(1,dt * item_menu_state->transition_speed);
    item_menu_state->next_sprite = item_menu_state->sprites;
}

static int item_menu_is_in_transition(void) {
    extern S_2ab160 *item_menu_state; return item_menu_state->transition_level>0.0f; }

 int item_menu_has_map(void) { return map_screen_has_current_map(); }

int item_menu_has_memos(void)
{
    int result0;

    result0 = memo_get_collected_count();
    return (0 < result0);
}

int item_menu_has_unread_memos(void) { return game_data_get_seen_memo_count() < memo_get_collected_count(); }

void item_menu_mark_memos_seen(void)
{
    int result0;

    result0 = memo_get_collected_count();
    game_data_set_seen_memo_count((result0 & 0xff));
}

/* Signature provisional. */ int item_menu_has_options(void) { return 0x1; }

void item_menu_build_top_row(void)
{
    extern MenuState *item_menu_state;
    MenuEntries *entries = &item_menu_state->entries;
    int category, selected;
    int count, option;
    int *items;
    entries->items = item_menu_state->next_free;
    entries->items[0] = item_menu_has_map() ? 0 : 3;
    entries->items[1] = item_menu_has_memos() ? 1 : 4;
    option = item_menu_has_options() ? 2 : 5;
    items = *(int *volatile *)&entries->items;
    items[2] = option;
    count = (entries->count = 3);
    item_menu_state->next_free = entries->items + count;

    category = inventory_get_menu_value(6);
    item_menu_state->focused_row = category;
    if (category == 0)
        category = 1;
    item_menu_state->current_list = category;
    item_menu_state->previous_row = category;

    selected = inventory_get_menu_value(7);
    if (!(selected >= 0 && selected < 3))
        selected = 0;
    item_menu_state->selected = selected;
    item_menu_state->count = 3;
}

unsigned item_menu_has_item(int arg0)
{
    unsigned uVar1;
    int lVar2;

    uVar1 = item_get_attributes(arg0);
    if ((uVar1 & 0x400) != 0) {
        uVar1 = (inventory_owned_items[arg0 >> 5] >> (arg0 & 31)) & 1;
    }
    else {
        lVar2 = inventory_get_item_count(arg0);
        uVar1 = (unsigned)(0 < lVar2);
    }
    return uVar1;
}

 int item_menu_is_item_shown(int x) {
     return item_menu_has_item(x); }

void item_menu_build_item_list(int index, int (*filter)(int, unsigned int))
{
    extern State_2ab3c0 *item_menu_state;
    int count;
    int id;
    Slot *slot;
    int action;
    int itemOffset, listOffset, indexOffset;
    int *selected;

    indexOffset = index * sizeof(int);
    listOffset = 0;
    itemOffset = 0;
    slot = &item_menu_state->lists[index];
    count = 0;
    slot->items = item_menu_state->next_free;
    *(int *)((char *)item_menu_state->selected_indices + indexOffset) = 0;
    for (; (id = *(short *)((char *)item_menu_item_order_table + listOffset)) != 0; listOffset += sizeof(short)) {
        unsigned flags = item_get_attributes(id);
        if ((flags & 0x4000) == 0) {
            action = filter(id, flags);
            if (action != 0) {
                if (item_menu_is_item_shown(id)) {
                    if (action == 2)
                        *(int *)((char *)item_menu_state->selected_indices + indexOffset) = count;
                    *(int *)((char *)slot->items + itemOffset) = id;
                    count++;
                    itemOffset += sizeof(int);
                } else if (action == 2) {
                    *(int *)((char *)item_menu_state->selected_indices + indexOffset) = count - 1;
                }
            }
        }
    }

    itemOffset = count * sizeof(int);
    while (count < 6) {
        *(int *)((char *)slot->items + itemOffset) = 0;
        ++count;
        itemOffset += sizeof(int);
    }
    slot->count = count;
    item_menu_state->next_free = slot->items + count;
    *(int *)((char *)item_menu_state->entry_counts + indexOffset) = count;
    selected = (int *)((char *)item_menu_state->selected_indices + indexOffset);
    if (*selected < 0)
        *selected = 0;
}

int item_menu_filter_supply(int arg0,unsigned arg1)
{
    int lVar1;
    int uVar2;

    uVar2 = (arg1 & 0xc00) == 0;
    if (((int)uVar2) && (lVar1 = inventory_get_menu_value(0), arg0 == lVar1)) {
        uVar2 = 2;
    }
    return uVar2;
}

int item_menu_filter_weapon(int arg0,unsigned arg1)
{
    int lVar1;
    int uVar2;

    uVar2 = (arg1 & 0x400) != 0;
    if (((int)uVar2) && (lVar1 = inventory_get_menu_value(1), arg0 == lVar1)) {
        uVar2 = 2;
    }
    return uVar2;
}

int item_menu_filter_equipment(int arg0,unsigned arg1)
{
    int lVar1;
    int uVar2;

    uVar2 = (arg1 & 0x800) != 0;
    if (((int)uVar2) && (lVar1 = inventory_get_menu_value(2), arg0 == lVar1)) {
        uVar2 = 2;
    }
    return uVar2;
}

void item_menu_build_supply_list(void)
{
    item_menu_build_item_list(1,(int (*)(int, unsigned int))((int)item_menu_filter_supply));
}

void item_menu_build_weapon_list(void)
{
    item_menu_build_item_list(2,(int (*)(int, unsigned int))((int)item_menu_filter_weapon));
}

void item_menu_build_equipment_list(void)
{
    item_menu_build_item_list(3,(int (*)(int, unsigned int))((int)item_menu_filter_equipment));
}

void item_menu_alloc_commands(void)
{
    extern unsigned char * item_menu_state;
    unsigned char * value0;
    int value1;
    int value2;
    unsigned char * value3;

    value0 = item_menu_state;
    value1 = *(int *)(value0 + 4);
    *(int *)(value0 + 0xf4) = value1;
    value2 = *(int *)(value0 + 0xf4);
    value3 = item_menu_state;
    *(int *)(value3 + 4) = (value2 + 20);
}

void item_menu_build_lists(void)
{
    item_menu_build_top_row();
    item_menu_build_supply_list();
    item_menu_build_weapon_list();
    item_menu_build_equipment_list();
    item_menu_alloc_commands();
    debug_printf(item_menu_work_usage_format_text, item_menu_get_work_used(), item_menu_get_work_free());
}

void item_menu_save_cursor(void) {
    SubA *a = &item_menu_state_alt->a;
    SubB *b = &item_menu_state_alt->b;

    inventory_set_menu_value(6, item_menu_state_alt->focused_row);
    inventory_set_menu_value(7, item_menu_state_alt->a.f94);
    if (b->p0[a->idx0] != 0) {
        inventory_set_menu_value(0, b->p0[a->idx0]);
    }
    if (b->p1[a->idx1] != 0) {
        inventory_set_menu_value(1, b->p1[a->idx1]);
    }
    if (b->p2[a->idx2] != 0) {
        inventory_set_menu_value(2, b->p2[a->idx2]);
    }
}

int item_menu_get_list_entry(int i,int j) {
    extern S_2ab7e0 *item_menu_state; return item_menu_state->entries[i].values[j]; }

static int item_menu_get_combine_count(void)
{
    extern int item_menu_state;
    int uVar1;

    uVar1 = 0;
    if (item_menu_state != 0) {
        uVar1 = *(int *)(item_menu_state + 0xc8c);
    }
    return uVar1;
}

int item_menu_trim_combine_count(int arg0)
{
    extern int item_menu_state;
    int iVar1;

    if (item_menu_state != 0) {
        if (arg0 < 0) {
            iVar1 = *(int *)(item_menu_state + 0xc8c) + arg0;
            *(int *)(item_menu_state + 0xc8c) = iVar1;
            if (iVar1 < 0) {
                *(int *)(item_menu_state + 0xc8c) = 0;
            }
        }
        else if (arg0 < *(int *)(item_menu_state + 0xc8c)) {
            *(int *)(item_menu_state + 0xc8c) = 0;
        }
    }
    return *(int *)(item_menu_state + 0xc8c);
}

int item_menu_add_combine_item(int key)
{
    extern Queue *item_menu_state;
    int count = item_menu_state->combine_count;
    int result = 0;
    int i;

    if (key) {
        if (count >= 3) count = 2;
        for (i = 0; i < count; ++i) {
            if (item_menu_state->combine_items[i] == key) return 0;
        }
        item_menu_state->combine_items[count] = key;
        item_menu_state->combine_count = count + 1;
        result = 1;
    }
    return result;
}

int item_menu_remove_combine_item(unsigned int item)
{
    extern List *volatile item_menu_state;
    int result = 0;
    register int count, i, offset;
    register List *list;
    register volatile int *countPointer;

    list = item_menu_state;
    count = list->combine_count;
    countPointer = &list->combine_count;

    if (item == 0)
        goto done;
    if (count <= 0)
        return result;

    i = 0;
    if (i < count) {
        offset = 0;
        do {
            if (*(void **)((char *)list + offset + 0xc90) == (void *)item)
                break;
            ++i;
            offset += sizeof(void *);
        } while (i < count);
    }

    if (i >= count)
        goto done;
    count -= 1;
    *countPointer = count;
    if (i < count) {
        item = i * sizeof(void *);
        do {
            List *current = (List *)((char *)item_menu_state + item);
            current->items[0] = current->items[1];
            item += sizeof(void *);
            ++i;
        } while (i < count);
    }
    result = 1;

done:
    return result;
}

int item_menu_get_combine_result(int arg0) {
    int buf[8];
    int n = item_menu_state_alt->combine_count;
    int found = 0;
    if (item_get_attributes(arg0) & 2) {
        int i;
        for (i = 0; i < n; i++) {
            int val = item_menu_state_alt->arr[i];
            buf[i] = val;
            if (arg0 == val) {
                found = 1;
            }
        }
        if (!found) {
            buf[i++] = arg0;
        }
        buf[i] = 0;
        arg0 = item_get_combine_result(buf);
    }
    return arg0;
}

void item_menu_update_commands(void) {
    int *p = &item_menu_state_alt->fF0;
    p[0] = item_menu_build_commands((void *)p[1], item_menu_get_selected_item());
    item_menu_state_alt->fB8 = p[0];
    if (item_menu_state_alt->fA4 >= p[0] && p[0] > 0) {
        item_menu_state_alt->fA4 = p[0] - 1;
    }
}

void item_menu_reset_command_cursor(void) {
    extern int *item_menu_state; item_menu_state[41] = 0; }

int item_menu_load_messages(void)
{
    extern int item_menu_state;
    int value0;

    value0 = item_menu_state;
    return menu_load_item_messages((value0 + 0x124));
}

void item_menu_draw_message(int arg0, int arg1, int arg2, unsigned long long arg3, unsigned long long arg4, int arg5, int arg6, int arg7, int arg8) {
    int p;
    if (arg0 >= 0x400) {
        p = item_menu_state_alt->extra_item_messages;
        arg0 -= 0x400;
    } else {
        p = item_menu_state_alt->item_messages;
    }
    message_draw_styled_entry(p, arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
}

void item_menu_draw_label(int x, int y, int z, unsigned int color, int width,
                  int height, int arg6, int arg7, int arg8, int arg9)
{
    unsigned long long first;
    unsigned long long second;
    unsigned long long base;

    if (width > 16)
        width = 16;
    if (height > 16)
        height = 16;
    base = color & 0x000f0f0fU;
    first = multiply_int64(base, (width + 1) / 2);
    first |= 0x10000000;
    first <<= 32;
    first |= multiply_int64(base, width);
    first |= 0x80000000ULL;
    second = multiply_int64(base, height);
    second |= 0x80000000ULL;
    item_menu_draw_message(x, y, z, first, second, arg6, arg7, arg8, arg9);
}

void item_menu_draw_label_blend(float first, float second, int x, int y, int z, unsigned int color, int p4, int p5, int p6, int p7)
{
    unsigned int red, green, blue;
    unsigned int r, g, b;
    unsigned int dark, full;
    unsigned long long other;
    unsigned long long pair;

    if (!(first <= 1.0f))
        first = 1.0f;
    if (first < 0.0f)
        first = 0.0f;
    if (!(second <= 1.0f))
        second = 1.0f;
    if (second < 0.0f)
        second = 0.0f;

    red = (color >> 16) & 0xff;
    green = (color >> 8) & 0xff;
    blue = color & 0xff;

    r = item_menu_lerp_int(0, red >> 1, first);
    g = item_menu_lerp_int(0, green >> 1, first);
    b = item_menu_lerp_int(0, blue >> 1, first);
    dark = (r << 16) | 0x10000000u | (g << 8) | b;
    pair = dark;
    pair <<= 32;

    r = item_menu_lerp_int(0, red, first);
    g = item_menu_lerp_int(0, green, first);
    b = item_menu_lerp_int(0, blue, first);
    full = (r << 16) | (g << 8) | b;
    pair |= (unsigned long long)full;

    r = item_menu_lerp_int(0, red, second);
    g = item_menu_lerp_int(0, green, second);
    b = item_menu_lerp_int(0, blue, second);
    other = (unsigned int)((r << 16) | (g << 8) | b);
    pair |= 0x80000000ULL;
    other |= 0x80000000ULL;

    item_menu_draw_message(x, y, z, pair, other, p4, p5, p6, p7);
}

void item_menu_draw_string(char *x, int y, int z, unsigned int color, int width, int height, int arg6, int arg7, int arg8, int arg9)
{
    unsigned long long first;
    unsigned long long second;
    unsigned long long base;

    if (width > 16)
        width = 16;
    if (height > 16)
        height = 16;
    base = color & 0x000f0f0fU;
    first = multiply_int64(base, width + 1) >> 1;
    first |= 0x10000000;
    first <<= 32;
    first |= multiply_int64(base, width);
    first |= 0x80000000ULL;
    second = multiply_int64(base, height);
    second |= 0x80000000ULL;
    message_draw_styled_string((int)x, y, z, first, second, arg6, arg7, arg8, arg9);
}

/* SH3_RODATA 0x003c6ed0 */
int item_menu_draw_panels(void)
{
    extern struct { char data[0xc88]; Sprite *next_sprite; } *item_menu_state;
    Sprite *out = item_menu_state->next_sprite;
    short x0, x1, y0, y1;
    int index, i;
    unsigned color;
    for (i = 33; 41 >= i; ++i) {
        index = i - 33;
        switch (index) {
        case 0:
            y0 = x0 = -(y1 = x1 = 256);
            color = 0;
            break;
        case 1:
            x0 = -(x1 = 254); y0 = -(y1 = 222);
            color = 0x2400;
            break;
        case 2:
            x0 = -(x1 = 240); y0 = -(y1 = 208);
            color = 0x30;
            break;
        case 3: {
            short y,x;
            x1 = (x=-176) + 48; y1 = (y=64) + 112;
            x0 = x - (x1 - x); y0 = y - (y1 - y);
            color = 0x202000;
            break;
        }
        case 4: {
            short y,x;
            x1 = (x=64) + 160; y1 = (y=-200) + 8;
            x0 = x - (x1 - x); y0 = y - (y1 - y);
            color = 0x202000;
            break;
        }
        case 5:
            x1 = (x0=-112) + 352; y1 = (y0=120) + 104;
            color = 0x2020;
            break;
        case 6:
            x1 = (x0=96) + 144; y1 = (y0=16) + 88;
            color = 0x2020;
            break;
        case 7: {
            short y,x;
            x1 = (x=-176) + 64; y1 = (y=-128) + 56;
            x0 = x - (x1 - x); y0 = y - (y1 - y);
            color = 0x200020;
            break;
        }
        default: continue;
        }
        memory_clear(out,sizeof(Sprite));
        out->corner[0][0] = x0 * 16;
        out->corner[0][1] = y0 * 16;
        out->corner[1][0] = x1 * 16;
        out->corner[1][1] = y1 * 16;
        out->flags |= 2;
        out->color[0] = color >> 16;
        out->color[1] = color >> 8;
        out->color[2] = color;
        out->flags |= 16;
        out->order = index;
        picture_queue_draw(out++);
        break;
    }
    item_menu_state->next_sprite = out;
    return 1;
}

/* SH3_RODATA 0x003c6ef0 */
int item_menu_draw_sprite(int x,int y,int ax,int ay,int depth,int rgb,int image,float sx,float sy,float light)
{
    extern Batch *item_menu_state;
    Sprite *start;
    int rot;
    int x1, x0, y0, y1;
    int u, v, u2, v2, r, g, b;
    int w, h;
    Sprite *p;

    p = item_menu_state->next_sprite;
    start = p;
    rot = 0;
    r = item_menu_float_to_int(light*item_menu_int_to_float((rgb >> 16)&255));
    g = item_menu_float_to_int(light*item_menu_int_to_float((rgb >> 8)&255));
    b = item_menu_float_to_int(light*item_menu_int_to_float(rgb&255));
    if(r > 255)
        r = 255;
    if(g > 255)
        g = 255;
    if(b > 255)
        b = 255;
    if(image){
        u = 0;
        v = 976;
    }
    switch(image){
    case 0: default:
        w = h = 2;
        break;
    case 1: case 2:
        w = 192;
        h = 32;
        u = (image-1)*208+16;
        break;
    case 3: case 4:
        w = 16;
        h = 32;
        u = (image-3)*208+16;
        break;
    case 5: case 6:
        w = 32;
        h = 32;
        u = (image-5)*208+32;
        break;
    case 7: case 8:
        w = 16;
        h = 32;
        u = (image-7)*208+192;
        break;
    case 9: case 10: case 11: case 12: case 13:
    case 14: case 15: case 16: case 17: case 18:
        w = 32;
        h = 32;
        if(image >= 11)
            rot = (image-11)/2;
        u = (image-rot*2-9)*48+432;
        break;
    }
    if(image){
        u2 = u+w;
        v2 = v+h;
        u <<= 4;
        v <<= 4;
        u2 <<= 4;
        v2 <<= 4;
    }
    w = item_menu_float_to_int(sx*item_menu_int_to_float(w << 4));
    x0 = x*16-((unsigned)((ax+1)*w) >> 1);
    x1 = w+x0;
    h = item_menu_float_to_int(sy*item_menu_int_to_float(h << 4));
    y0 = y*16-((unsigned)((ay+1)*h) >> 1);
    y1 = h+y0;
    memory_clear(p,sizeof(Sprite));
    if(image){
        p->texture = (int)picture_get_first_image();
        p->unk04 = -1;
        p->clut = -1;
        p->flags |= 1;
    }
    if(rot){
        int a = x0,c = x1,b0 = y0,d = y1;
        rot &= 3;
        while(rot-->0){
            int tx = a,ty = b0;
            a = c;
            b0 = y0;
            c = x1;
            y0 = y1;
            x1 = x0;
            y1 = d;
            x0 = tx;
            d = ty;
        }
        p->corner[0][0] = a;
        p->corner[0][1] = b0;
        p->corner[1][0] = c;
        p->corner[1][1] = y0;
        p->flags |= 2;
        p->corner[2][0] = x0;
        p->corner[2][1] = d;
        p->corner[3][0] = x1;
        p->corner[3][1] = y1;
        p->flags |= 128;
    }else{
        p->corner[0][0] = x0;
        p->corner[0][1] = y0;
        p->corner[1][0] = x1;
        p->corner[1][1] = y1;
        p->flags |= 2;
    }
    if(image){
        p->coordinate[0] = u;
        p->coordinate[1] = v;
        p->coordinate[2] = u2;
        p->coordinate[3] = v2;
        p->flags &=~ 8;
        p->flags |= 4;
    }
    p->color[0] = r;
    p->color[1] = g;
    p->color[2] = b;
    p->flags |= 16;
    p->order = depth;
    picture_queue_draw(p++);
    item_menu_state->next_sprite = p;
    return (int)p - (int)start; /* bytes of sprite data written */
}

int item_menu_draw_arrow(int x, int y, int width, int height, int flags, float scale, float phase)
{
    register int dx, dy;
    int offset, variant, flip, positionX, positionY;
    int direction = flags & 3;
    float doubled, fraction, opacity;

    switch (direction) {
    case 0:
    default:
        dx = 0;
        dy = 1;
        break;
    case 1:
        dx = -1;
        dy = 0;
        break;
    case 2:
        dx = 0;
        dy = -1;
        break;
    case 3:
        dx = 1;
        dy = 0;
        break;
    }

    doubled = 2.0f * phase;
    fraction = doubled - (float)(int)doubled;
    if (!(fraction < 0.5f)) {
        dx = -dx;
        dy = -dy;
        fraction = 1.0f - fraction;
    }
    fraction *= scale;
    opacity = (1.0f + math_cos(3.1415927f * doubled)) / 2.0f;
    offset = sh3_fpu_trunc_minus_sign(8.0f * scale);
    return item_menu_draw_sprite(x + dx * offset, y + dy * offset, dx, dy,
                 width, height, (flags & 4) / 4 + (2 * direction + 11), fraction, fraction, opacity);
}

static inline int arrow(float scale,int x,int y,int size,int dir,float alpha)
{
    return item_menu_draw_arrow(x,y,size,0x808080,dir,scale,alpha);
}
int item_menu_draw_arrows(int vertical,int tabs,int horizontal,int list,int inspect)
{
    extern Inventory *item_menu_state;
    int row=item_menu_state->focused_row;
    int index=item_menu_state->indices[row];
    int count=item_menu_state->counts[row+1];
    int step,dy,direction,i;
    float scale;
    int result=0;
    float alpha=item_menu_get_arrow_phase();
    if(alpha<0.0f) alpha=0.0f;
    if(row){
        if(vertical){

            for(i=0;i<2;i++){
                switch(i){
                case 0: dy=-1; direction=0; break;
                case 1: dy=1; direction=2; break;
                }
                result+=arrow(scale=1.0f,-124,row*80-80+dy*12,13,direction,alpha);
            }
        }
        if(horizontal && count>1){
            int i;
            for(i=0;i<2;i++){
                switch(i){
                case 0: step=-1; direction=3; break;
                case 1: step=1; direction=1; break;
                }
                result+=arrow(scale=1.5f,(step*64+82)*4/5,-104,13,direction,alpha);
            }
        }
    }
    if(tabs && !row){
        int i;
        for(i=0;i<2;i++){
            switch(i){
            case 0: step=-1; direction=3; break;
            case 1: step=1; direction=1; break;
            }
            result+=arrow(scale=1.0f,index*112-48+step*56,-192,11,direction,alpha);
        }
    }
    if(list){
        int selected=item_menu_state->counts[0];
        if(item_menu_state->entries>0) {
            result+=item_menu_draw_arrow(70,selected*28-2,13,0x808080,1,1.2f,alpha);
        }
    }
    if(inspect){
        int left,top,right,bottom;
        int y,i,x;
        item_menu_get_volume_rect(&left,&top,&right,&bottom);
        y=(top+bottom)/2;
        for(i=0;i<2;i++){
            switch(i){
            case 0: x=left-10; direction=3; break;
            case 1: x=right+8; direction=1; break;
            }
            result+=arrow(scale=1.0f,x,y,13,direction,alpha);
        }
    }
    return result;
}

int item_menu_draw_health_effect(int a, int b, float width, float height)
{
    extern Context *item_menu_state;
    char *p = item_menu_state->next_sprite;
    char *start = p;
    p += item_menu_queue_health_glow((int *)p, 0x7080, 0x7380, 0x7880, 0x7a80, a, b, width, height);
    item_menu_state->next_sprite = p;
    return p - start;
}

static void title_password_draw_background(float f12) {
    ObjA2A *a;
    struct ObjB2A *b;
    if (f12 > title_password_dim_amount) {
        title_password_dim_amount += 2.0f * frame_get_seconds();
        if (title_password_dim_amount > f12) {
            title_password_dim_amount = f12;
        }
    } else if (f12 < title_password_dim_amount) {
        title_password_dim_amount -= 2.0f * frame_get_seconds();
        if (title_password_dim_amount < f12) {
            title_password_dim_amount = f12;
        }
    }
    a = picture_get_upload(0);
    a->texture = (int)picture_get_buffer(0);
    a->other = -1;
    a->extra = -1;
    a->layer = 0;
    picture_queue_upload(a);
    b = picture_get_sprite(0);
    memory_clear(b, 0x44);
    b->f00 = (int)picture_get_buffer(0);
    b->f04 = -1;
    b->f08 = -1;
    b->f42 |= 1;
    b->f40 = 1;
    b->f2f = (signed char)(128.0f - 128.0f * title_password_dim_amount);
    b->f30 = 0;
    b->f31 = 1;
    b->f32 = 0;
    b->f33 = 1;
    b->f34 = 0;
    b->f42 |= 0x20;
    picture_queue_draw(b);
}
int item_menu_draw_headings(float progress)
{
    extern Menu_2ad200 *item_menu_state;
    Entries *entries = &item_menu_state->entries;
    int page = item_menu_state->focused_row;
    int selected = item_menu_state->selected;
    int count = item_menu_state->count;
    int i, item;
    unsigned int color;
    float emphasis, width;
    float gauge, barWidth, barHeight;
    unsigned int barColor;
    int red, green, blue;

    item_menu_get_arrow_phase(); /* Result unused. The original makes this call too. */
    if (!(progress <= 1.0f))
        progress = 1.0f;
    else if (progress < 0.0f)
        progress = 0.0f;
    emphasis = 1.0f + progress;
    width = 1.0f + 0.3f * progress;
    for (i = 0; i < 5; ++i) {
        int label = item_menu_side_heading_labels[i];
        if (label >= 0) {
            int color = 0x080808;
            int mode, scale;
            float sx, sy;
            if (i == 1 && item_menu_get_combine_count() > 0) {
                label = 0x10d;
                color = 0x080802;
            }
            mode = (page && i == page) ? 4 : 2;
            item_menu_draw_label(label, -184, i * 80 - 88, color, (page ? 4 : 2) * (i == page ? 4 : 2), 3, 0, mode, 0, 1);
            scale = 4;
            if (page)
                scale <<= 1;
            if (i == page)
                scale <<= 1;
            if (page && i == page) {
                sx = 0.5f * width;
                sy = emphasis;
            } else {
                sx = 0.5f;
                sy = 1.0f;
            }
            item_menu_draw_sprite(-184, i * 80 - 80, 0, 0, 12, (int)((long long)scale * 1032), 2, sx, sx, sy);
        }
    }

    for (i = 0; i < count; ++i) {
        float brightness;
        float sx, sy;
        int thickness, mode, green;
        item = entries->items[i];
        brightness = 0.25f;
        switch (item) {
        case 1:
            if (item_menu_has_unread_memos()) {
                color = item_menu_float_to_int(item_menu_lerp(40.0f, 128.0f, item_menu_get_pulse(1.9f)));
                green = item_menu_float_to_int(item_menu_lerp(40.0f, 128.0f, item_menu_get_pulse(1.3f)));
                color |= green << 8;
                color |= 0x800000;
                brightness = 1.0f;
            } else {
                color = 0x808080;
            }
            break;
        case 0:
        case 2:
            color = 0x808080;
            break;
        default:
            color = 0x604040;
            break;
        }
        if (!page)
            brightness *= 2.0f;
        if (i == selected)
            brightness *= 2.0f;
        if (!(brightness <= 1.0f))
            brightness = 1.0f;
        if (!page && i == selected) {
            mode = 4;
            sx = 0.5f * width;
            sy = emphasis;
        } else {
            mode = 2;
            sx = 0.5f;
            sy = 1.0f;
        }
        thickness = item_menu_float_to_int(16.0f * brightness);
        item_menu_draw_label_blend(brightness, 0.1875f, item_menu_top_row_labels[item], i * 112 - 48, -200, color, 0, mode, 0, 1);
        item_menu_draw_sprite(i * 112 - 48, -192, 0, 0, 12, (int)((long long)thickness * 2052), 2, sx, sx, sy);
    }
    gauge = battle_get_player_health_percent();
    red = green = blue = 0;
    if (!(gauge < 100.0f)) {
        barColor = 0x080808;
        red = 128;
        barHeight = 0.0f;
        barWidth = 1.2f;
    } else if (gauge <= 0.0f) {
        blue = 128;
        barColor = 0x080000;
        barWidth = 4.0f;
        barHeight = 1.0f;
    } else {
        float phase;
        if (gauge < 50.0f) {
            phase = gauge / 50.0f;
            blue = 128;
            green = sh3_fpu_trunc_minus_sign(128.0f * phase);
            barWidth = item_menu_lerp(4.0f, 2.4f, phase);
            barHeight = item_menu_lerp(1.0f, 0.2f, phase);
        } else {
            phase = (100.0f - gauge) / 50.0f;
            blue = sh3_fpu_trunc_minus_sign(128.0f * phase);
            red = 128 - blue;
            green = blue;
            barWidth = item_menu_lerp(1.2f, 2.4f, phase);
            barHeight = item_menu_lerp(0.0f, 0.2f, phase);
        }
        {
            int tone = sh3_fpu_trunc_minus_sign((8.0f * gauge) / 50.0f);
            barColor = 0x080000 | (tone << 8) | tone;
        }
    }
    barWidth *= frame_get_seconds();
    item_menu_draw_label(0x10a, -176, -200, barColor, 16, 3, 0, 4, 0, 1);
    item_menu_draw_health_effect(0x10000000 | ((red & 255) << 16) | ((green & 255) << 8) | (blue & 255),
                 18, barWidth, barHeight);
    return 1;
}

int item_menu_get_item_icon(int i) { return item_menu_item_icon_table[i]; }

void item_menu_draw_item_icon(int character, Sprite *glyph, float x, int opacity, float y,
                 unsigned int color, float scale, int unused8)
{
    int left, right, top, bottom;
    int tile, u, v;
    float halfWidth, halfHeight;

    if (character) {
        x *= 12.8f;
        halfHeight = 16.0f * (48.0f * scale);
        y *= 16.0f;
        halfWidth = 0.8f * (16.0f * (48.0f * scale));
        left = sh3_fpu_trunc_minus_sign(x - halfWidth);
        right = sh3_fpu_trunc_minus_sign(x + halfWidth);
        top = sh3_fpu_trunc_minus_sign(y - halfHeight);
        bottom = sh3_fpu_trunc_minus_sign(y + halfHeight);
        tile = item_menu_get_item_icon(character);
        u = (tile % 10) * 96;
        v = ((tile / 10) % 10) * 96;
        memory_clear(glyph, sizeof(Sprite));
        glyph->texture = (int)picture_get_first_image();
        glyph->unk04 = -1;
        glyph->clut = -1;
        glyph->flags |= 1;
        glyph->corner[0][0] = left;
        glyph->corner[0][1] = top;
        glyph->corner[1][0] = right;
        glyph->corner[1][1] = bottom;
        glyph->flags |= 2;
        glyph->coordinate[0] = u * 16;
        glyph->coordinate[1] = v * 16;
        glyph->coordinate[2] = (u + 96) * 16;
        glyph->coordinate[3] = (v + 96) * 16;
        glyph->flags &= ~8;
        glyph->flags |= 4;
        if ((color & 0xffffffu) != 0x808080u) {
            glyph->color[0] = color >> 16;
            glyph->color[1] = color >> 8;
            glyph->color[2] = color;
            glyph->flags |= 16;
        }
        glyph->order = opacity;
        picture_queue_draw(glyph);
    }
}

int item_menu_draw_item_icons(int item,Icon *dst,float x,int depth,float y,float scale,unsigned color,int mode)
{
    Icon *start=dst;
    if(item==33){
        int ids[3],count;
        item_get_count_text(item,ids,0,&count,0);
        switch(count){
        case 0: default:
            item_menu_draw_item_icon(item,(Sprite *)dst++,x,depth,y,color,scale,0);
            break;
        case 1:
            item_menu_draw_item_icons(ids[0],dst++,x,depth,y,scale,color,0);
            break;
        case 2:{
            float size,dy;
            size=0.7071f; dy=14.059201f;
            dy*=scale; size*=scale;
            item_menu_draw_item_icons(ids[0],dst++,x-dy,depth,y-dy,size,color,0);
            item_menu_draw_item_icons(ids[1],dst++,x+dy,depth,y+dy,size,color,0);
            break;
        }
        case 3:{
            float size,dy,dx,up;
            size=0.5774f; dy=22.2768f; dx=24; up=12;
            size*=scale; dx*=scale; dy*=scale;
            up*=scale;
            scale=y-up;
            item_menu_draw_item_icons(ids[0],dst++,x-dx,depth,scale,size,color,0);
            item_menu_draw_item_icons(ids[2],dst++,x+dx,depth,scale,size,color,0);
            item_menu_draw_item_icons(ids[1],dst++,x,depth,y+dy,size,color,0);
            break;
        }
        }
    }else if(item_menu_is_item_shown(item)){
        if(!item_menu_has_item(item)){
            int r=(color>>16)&255,g=(color>>8)&255,b=color&255;
            r/=2; g/=2; b/=2;
            color=b|((r<<16)|(g<<8));
        }
        item_menu_draw_item_icon(item,(Sprite *)dst++,x,depth,y,color,scale,0);
    }
    return dst-start;
}

 int item_menu_is_item_switched_on(int x) { return inventory_is_item_in_use(x); }

void item_menu_toggle_item(int arg0)
{
    int result0;

    result0 = inventory_is_item_in_use(arg0);
    inventory_set_item_in_use(arg0, ((result0 != 0) ^ 1));
}

int item_menu_is_item_equipped(int arg0)
{
    unsigned uVar1;
    int lVar2;
    int uVar3;

    uVar3 = 0;
    uVar1 = item_get_attributes(arg0);
    if (((uVar1 & 0x400) != 0) && (lVar2 = inventory_get_weapon(), arg0 == lVar2)) {
        uVar3 = 1;
    }
    if (((uVar1 & 0x800) != 0) && (lVar2 = inventory_get_selected_supply(), arg0 == lVar2)) {
        uVar3 = 1;
    }
    if (((uVar1 & 4) != 0) && (lVar2 = item_menu_is_item_switched_on(arg0), lVar2 != 0)) {
        uVar3 = 1;
    }
    return uVar3;
}

void item_menu_get_carousel_position(float *a,float *b,int *c,float *d,float *e,float x,float y)
{
    float cx,ax,ay,sx,curve,cy,h,v,t,combined;
    if(x< -0.5f) x=-0.5f;
    else if(x>0.5f) x=0.5f;
    if(y< -0.5f) y=-0.5f;
    else if(y>0.5f) y=0.5f;
    ax=1.5707964f*x/0.5f;
    ay=1.5707964f*y/0.5f;
    sx=math_sin(ax);
    cx=math_cos(ax);
    curve=math_cos(0.8f*ax);
    math_sin(ay);
    cy=math_cos(ay);
    h=180*sx;
    v=-24*(1-cx)+160*((0.2f+0.8f*cx)*y);
    t=item_menu_float_to_int(0.5f*(1+cx)*sh3_fpu_trunc_minus_sign(6.0f));
    combined = cx * cy;
    if(a) *a=h;
    if(b) *b=v;
    if(c) *c=(int)t;
    if(d) *d=curve;
    if(e) *e=combined;
}

int item_menu_draw_commands(int active,int changed)
{
    extern int *item_menu_state;
    int i,label;
    long long color;
    int item,flags;
    int selected=item_menu_state[41];
    int count=item_menu_state[46];
    Labels labels=item_menu_command_labels;
    item=item_menu_get_selected_item();
    flags=item_get_attributes(item);
    for(i=0;i<count;i++){
        int action=item_menu_get_list_entry(4,i);
        int enabled=action<16;
        if(!enabled) action-=15;
        label=labels.id[action];
        if(enabled){
            color=0x80808;
            switch(action){
            case 2: if((flags&2) && item_menu_get_combine_count()>0) color=0x80802; break;
            case 4: color=0x80802; break;
            case 14: case 12: color=0x20802; break;
            case 9: case 8: if(changed) color=0x20808; break;
            case 5:
                if(item_menu_is_item_switched_on(item)) color=0x20802;
                switch(item){
                case 34: case 31: break;
                default:
                    if(item_menu_is_item_switched_on(item)) label=263;
                    else label=262;
                    break;
                }
                break;
            }
        }else color=0x80404;
        item_menu_draw_label(label, 88, i * 28 - 16, color, active ? (i == selected ? 16 : 8) : 4, 3, 0, (active && i == selected) ? 4 : 2, -1, 0);
    }
    return 1;
}

/* Signature and global addresses provisional. */  void item_menu_clear_input_polled(void) { *(int *)0x1f63a20 = 0; }

/* Signature and global addresses provisional. */  int item_menu_was_input_polled(void) { return *(int *)0x1f63a20; }

int item_menu_button_repeated(int code)
{
    int primary, alternate;
    int result, channel, bank;

    item_menu_input_was_polled = 1;
    switch (code) {
    default:
        bank = 0;
        goto ordinary;
    case 0x17:
    case 0x14:
    case 0x16:
    case 0x15:
        break;
    }
    switch (code) {
    default:
        channel = 0;
        goto lookup;
    case 0x17:
        primary = 13;
        alternate = 25;
        break;
    case 0x14:
        primary = 12;
        alternate = 24;
        break;
    case 0x16:
        primary = 15;
        alternate = 27;
        break;
    case 0x15:
        primary = 14;
        alternate = 26;
        break;
    }
    channel = 0;
lookup:
    result = pad_is_button_repeated(channel, primary) != 0;
    if (!result)
        result = pad_is_button_repeated(0, alternate) != 0;
    return result;
ordinary:
    return pad_is_action_repeated(bank, 0, code);
}

int item_menu_button_pressed(int code)
{
    unsigned int primary, alternate, bit;
    int channel, result;

    item_menu_input_was_polled = 1;
    switch (code) {
    default:
        bit = 1;
        goto ordinary;
    case 0x17:
    case 0x14:
    case 0x16:
    case 0x15:
        break;
    }
    switch (code) {
    default:
        channel = 0;
        goto lookup;
    case 0x17:
        primary = 0x2000;
        alternate = 0x2000000;
        break;
    case 0x14:
        primary = 0x1000;
        alternate = 0x1000000;
        break;
    case 0x16:
        primary = 0x8000;
        alternate = 0x8000000;
        break;
    case 0x15:
        primary = 0x4000;
        alternate = 0x4000000;
        break;
    }
    channel = 0;
lookup:
    result = pad_is_button_on(channel, 1, primary) != 0;
    if (!result)
        result = pad_is_button_on(0, 1, alternate) != 0;
    return result;
ordinary:
    return pad_is_action_on_in_mode(0, 0, bit, bit << code);
}

int item_menu_button_held(int code)
{
    unsigned int primary, alternate, bit;
    int channel, result;

    item_menu_input_was_polled = 1;
    switch (code) {
    default:
        bit = 1;
        goto ordinary;
    case 0x17:
    case 0x14:
    case 0x16:
    case 0x15:
        break;
    }
    switch (code) {
    default:
        channel = 0;
        goto lookup;
    case 0x17:
        primary = 0x2000;
        alternate = 0x2000000;
        break;
    case 0x14:
        primary = 0x1000;
        alternate = 0x1000000;
        break;
    case 0x16:
        primary = 0x8000;
        alternate = 0x8000000;
        break;
    case 0x15:
        primary = 0x4000;
        alternate = 0x4000000;
        break;
    }
    channel = 0;
lookup:
    result = pad_is_button_on(channel, 0, primary) != 0;
    if (!result)
        result = pad_is_button_on(0, 0, alternate) != 0;
    return result;
ordinary:
    return pad_is_action_on_in_mode(0, 0, 0, bit << code);
}

int item_menu_is_cancel_pressed(void)
{
    int result0;

    result0 = item_menu_button_pressed(1);
    return (result0 != 0);
}

int item_menu_cancel_combine_pick(void)
{
    int lVar1;
    int bVar2;

    bVar2 = 0;
    lVar1 = item_menu_is_cancel_pressed();
    if (lVar1 != 0) {
        lVar1 = item_menu_get_combine_count();
        bVar2 = 0 < lVar1;
        if (bVar2) {
            item_menu_trim_combine_count(-1);
        }
    }
    return bVar2;
}

 int item_menu_is_exit_pressed(void) { return item_menu_button_pressed(0xc); }

int item_menu_step_index(int *position, int lower, int upper, int advance,
                 int retreat, int wrapUpper, int wrapLower)
{
    int change = 0;
    if (upper - lower > 0) {
        int value = *position;
        if (value <= lower) {
            if (wrapLower)
                --change;
        } else if (retreat) {
            --change;
        }
        if (value >= upper) {
            if (wrapUpper)
                ++change;
        } else if (advance) {
            ++change;
        }
        value += change;
        if (value < lower)
            value = upper;
        if (value > upper)
            value = lower;
        *position = value;
    }
    return change;
}

int item_menu_step_index_by_buttons(int *position, int count, int arg2, int arg3)
{
    return item_menu_step_index(position, 0, count - 1,
                 item_menu_button_held(arg2), item_menu_button_held(arg3),
                 item_menu_button_held(arg2), item_menu_button_held(arg3));
}

int item_menu_cycle_index_by_buttons(int *position, int count, int arg2, int arg3)
{
    return item_menu_step_index_by_buttons(position, count, arg2, arg3);
}

int item_menu_move_cursor(int arg0,int arg1,int arg2)
{
    extern TrackSet *item_menu_state;
    int result;
    int cursor;
    int count;

    cursor = item_menu_state->selected_indices[arg0];
    count = item_menu_state->entry_counts[arg0];
    if (arg0 == 4) {
        result = item_menu_cycle_index_by_buttons(&cursor, count, arg1, arg2);
    }
    else {
        result = item_menu_step_index_by_buttons(&cursor,count,arg1,arg2);
    }
    if (result != 0) {
        item_menu_state->selected_indices[arg0] = cursor;
    }
    return result;
}

int item_menu_move_item_cursor(int enabled)
{
    extern Menu *item_menu_state;
    int mode = item_menu_state->focused_row;
    int result = 0;
    if (mode != 4) {
        if (mode == 0)
            goto invoke;
        switch (mode) {
        case 1:
        case 2:
        case 3:
            if (!enabled)
                break;
        invoke:
            result = item_menu_move_cursor(mode, 0x15, 0x16);
            break;
        }
    }
    return result;
}

int item_menu_adjust_volume(int enabled)
{
    int position;
    int change;
    int lower, upper;
    int advance, retreat;

    item_menu_get_selected_item();
    position = 0;
    change = 0;
    position = item_menu_get_new_volume();
    if (enabled != 0) {
        item_menu_get_volume_range(&lower, 0, &upper);
        advance = item_menu_button_repeated(0x15);
        retreat = item_menu_button_repeated(0x16);
        change = item_menu_step_index(&position, lower, upper, advance, retreat, 0, 0);
    }
    if (change != 0) {
        item_menu_set_new_volume(position);
        if (change > 0)
            menu_play_sound(4);
        else
            menu_play_sound(5);
    }
    return position;
}

int item_menu_handle_list_input(int enabled, int cancelMode)
{
    extern MenuState_2afaa0 *item_menu_state;
    int result = 0;
    int movement = item_menu_move_item_cursor(cancelMode);
    int category;

    switch (movement) {
    case 1:
        result = 3;
        break;
    case -1:
        result = 4;
        break;
    case 0:
        break;
    }
    category = item_menu_state->focused_row;
    if (enabled) {
        if (movement == 0) {
            movement = item_menu_cycle_index_by_buttons(&category, 4, 0x17, 0x14);
            if (movement != 0) {
                item_menu_state->focused_row = category;
                item_menu_state->previous_row = item_menu_state->current_list;
                if (category != 0)
                    item_menu_state->current_list = category;
                if (movement > 0)
                    result = 1;
                else
                    result = 2;
            }
        }
        if (movement == 0) {
            if (item_menu_state->counts[category] <= 0)
                goto done;
            if (item_menu_button_pressed(0)) {
                switch (category) {
                case 0:
                    switch (item_menu_state->entries[item_menu_state->selected]) {
                    case 0: result = 5; break;
                    case 1: result = 6; break;
                    case 2: result = 7; break;
                    case 3: result = 9; break;
                    default: result = 8; break;
                    }
                    break;
                case 1:
                case 2:
                case 3:
                    result = 10;
                    break;
                case 4:
                    break;
                }
            }
        }
    }
done:
    return result;
}

int item_menu_get_use_state(int area)
{
    int state = inventory_can_use_item_here(area);
    if (state) {
        state = 0;
        goto done;
    }
    state = 1;
    if (area == 0x73)
        goto needs74;
    if (area == 0x72)
        goto needs74;
    if (area == 0x3b)
        goto needs74;
    if (area == 0x3a)
        goto needs74;
    if (area == 0x39)
        goto needs74;
    if (area == 0x30)
        goto needs71;
    switch (area) {
    case 0x2c:
        goto needs71;
    default:
        goto done;
    }
needs71:
    if (!item_menu_get_use_state(0x71))
        state = 2;
    goto done;
needs74:
    if (!item_menu_get_use_state(0x74))
        state = 2;
done:
    return state;
}

int item_menu_try_use_item(int request)
{
    extern Player *item_menu_state;
    int result = 0;
    int status = -1;
    switch (request) {
    case 0x15:
        if (item_menu_has_item(request)) {
            result = 1;
        }
        break;
    case 0x70:
        status = 0x112;
        break;
    default:
        switch (item_menu_get_use_state(request)) {
        default:
            break;
        case 0:
            if (!(result = item_is_use_effective(request))) {
                switch (request) {
                default:
                    status = 0x113;
                    break;
                case 0x35:
                    status = 0;
                    break;
                case 0x71:
                    status = 2;
                    break;
                }
            }
            break;
        case 1:
            status = 0x111;
            break;
        case 2:
            status = item_get_use_failure_message(request);
            break;
        }
        break;
    }
    if (status >= 0) {
        item_menu_state->notice_message = status;
    }
    return result;
}

 int item_menu_use_healing_item(int x) { return inventory_use_healing_item(x); }

/* SH3_RODATA 0x003c6f40 */
int item_menu_handle_command_input(int a, int b)
{
    extern int *item_menu_state;
    int result = 1;
    int id = item_menu_get_selected_item();
    int move;
    if (item_menu_is_cancel_pressed()) result = 0;
    else {
        if (a || b) move = 0;
        else move = item_menu_move_cursor(4, 23, 20);
        if (move) {
            if (move > 0) result = 2;
            else result = 3;
        } else if (item_menu_state[46] > 0 && item_menu_button_pressed(0)) {
            switch (item_menu_get_list_entry(4, item_menu_state[41])) {
            case 1: item_menu_use_healing_item(id); result = 4; break;
            case 2: {
                int item = item_menu_get_combine_result(id);
                if (item_menu_try_use_item(item)) {
                    if (item >= 112) inventory_owned_items[item >> 5] |= 1u << (item & 31);
                    event_request_item_use(item);
                    result = 5;
                } else result = 18;
                break;
            }
            case 3: if (item_menu_add_combine_item(id)) result = 6; break;
            case 4: if (item_menu_remove_combine_item(id)) result = 7; break;
            case 5: item_menu_toggle_item(id); result = 8; break;
            case 6: result = 9; break;
            case 7: result = 10; break;
            case 8: result = 11; break;
            case 9: result = 12; break;
            case 10: inventory_reload_weapon(id); result = 13; break;
            case 11: inventory_equip_weapon(id); result = 14; break;
            case 12: inventory_equip_weapon(0); result = 15; break;
            case 13: inventory_set_selected_supply(id); result = 16; break;
            case 14:
                if ((item_get_attributes(id) & 4096) && inventory_get_selected_supply() == 33)
                    inventory_set_item_in_use(id, 0);
                else inventory_set_selected_supply(0);
                result = 17;
                break;
            case 18: case 20: case 21: case 22: case 23:
            case 26: case 27: case 28: case 29: result = 18; break;
            case 16: case 17: case 24: case 25: result = 19; break;
            case 0: case 15: case 19: default: break;
            }
        }
    }
    return result;
}

void item_menu_reset(void) { item_menu_clear_state(); }

void item_menu_dismiss_notice(void)
{
    extern Player_2b00f0 *item_menu_state;
    if (item_menu_state->notice_level <= 0.0f)
        goto trigger;
    if (item_menu_button_pressed(0x17))
        goto trigger;
    if (item_menu_button_pressed(0x14))
        goto trigger;
    if (item_menu_button_pressed(0x15))
        goto trigger;
    if (item_menu_button_pressed(0x16))
        goto trigger;
    if (item_menu_button_pressed(0))
        goto trigger;
    if (!item_menu_button_pressed(1))
        return;
trigger:
    item_menu_clear_notice();
}

int item_menu_get_left_digit_uv(int digit, int *left, int *top, int *right, int *bottom)
{
    int valid = digit >= 0 && digit < 10;
    if (valid) {
        int x = 264 + (digit % 5) * 48;
        int endX = x + 40;
        int y = (digit / 5) * 160;
        int endY = y + 160;
        if (left)
            *left = x * 16;
        if (top)
            *top = y * 16;
        if (right)
            *right = endX * 16;
        if (bottom)
            *bottom = endY * 16;
    }
    return valid;
}

/* Offsets below are measured in 16-byte blocks before conversion. */
int item_menu_get_right_digit_uv(int index, int *first, int *firstSize, int *second, int *secondSize)
{
    int valid = index >= 0 && index < 10;
        if (valid) {
        int firstBlock, secondBlock;
        firstBlock = index * 48;
        secondBlock = firstBlock + 40;
        if (first != 0)
            *first = firstBlock * 16;
        if (firstSize != 0)
            *firstSize = 0x1400;
        if (second != 0)
            *second = secondBlock * 16;
        if (secondSize != 0)
            *secondSize = 0x1e00;
    }
    return valid;
}

static inline void setup(Sprite *p)
{
    memory_clear(p,sizeof(Sprite));
    p->texture=(int)picture_get_buffer(4);
    p->unk04=-1;
    p->clut=-1;
    p->flags|=1;
}
static inline void uv(Sprite *p,int u,int v,int w,int h)
{
    p->coordinate[0]=u;
    p->coordinate[1]=v;
    p->coordinate[2]=w;
    p->coordinate[3]=h;
    p->flags&=~8;
    p->flags|=4;
}
int item_menu_draw_item_picture(int draw)
{
    extern Inventory_2b0660 *item_menu_state;
    Sprite *p=item_menu_state->next_sprite;
    int x0,y0,x1,y1,a,b;
    int u,v,w,h;
    int left,right,center,top,bottom;
    int result=item_menu_get_picture_layout(&x0,&y0,&x1,&y1,&a,&b);
    if(draw){
        item_menu_state->item_picture_upload.texture=(int)picture_get_buffer(4);
        item_menu_state->item_picture_upload.other=-1;
        item_menu_state->item_picture_upload.extra=-1;
        item_menu_state->item_picture_upload.layer=15;
        picture_queue_upload(&item_menu_state->item_picture_upload);
        setup(p);
        p->corner[0][0]=x0;
        p->corner[0][1]=y0;
        p->corner[1][0]=x1;
        p->corner[1][1]=y1;
        p->flags|=2;
        if(a>=0 && b>=0) uv(p,0,0,4096,4096);
        p->order=16;
        picture_queue_draw(p++);
        if(a>=0 && b>=0){
            center=(x0+x1)/2;
            left=(21*x0+11*x1)/32;
            right=(11*x0+21*x1)/32;
            top=(28*y0+4*y1)/32;
            bottom=(8*y0+24*y1)/32;
            if(item_menu_get_left_digit_uv(a,&u,&v,&w,&h)){
                setup(p);
                p->corner[0][0]=left;
                p->corner[0][1]=top;
                p->corner[1][0]=center;
                p->corner[1][1]=bottom;
                p->flags|=2;
                p->coordinate[0]=u;
                p->coordinate[1]=v;
                p->coordinate[2]=w;
                p->coordinate[3]=h;
                p->flags&=~8;
                p->flags|=4;
                p->order=17;
                picture_queue_draw(p++);
            }
            if(item_menu_get_right_digit_uv(b,&u,&v,&w,&h)){
                setup(p);
                p->corner[0][0]=center;
                p->corner[0][1]=top;
                p->corner[1][0]=right;
                p->corner[1][1]=bottom;
                p->flags|=2;
                p->coordinate[0]=u;
                p->coordinate[1]=v;
                p->coordinate[2]=w;
                p->coordinate[3]=h;
                p->flags&=~8;
                p->flags|=4;
                p->order=17;
                picture_queue_draw(p++);
            }
        }
        item_menu_state->next_sprite=p;
    }
    return result;
}

void item_menu_move_cursor_to_selection(int channel,int mode)
{
    extern State_2b0a60 *item_menu_state;
    int x,y,right,bottom;
    switch(channel){
    case 0:
        switch(mode){
        case 0: {
            int row=item_menu_state->focused_row;
            if(!row){
                x=-48;
                right=176;
                y=-200;
                bottom=-184;
                x-=58;
                right+=58;
                y-=10;
                bottom+=10;
            }else{
                x=-184;
                right=-184;
                x-=50;
                right+=50;
                y=row*80-88;
                bottom=y+16;
                y-=2;
                bottom+=2;
            }
            break;
        }
        case 1: {
            int count=item_menu_state->count;
            x=76;
            y=-20;
            right=240;
            bottom=count*28-10;
            break;
        }
        case 2:
            y=x=-(bottom=right=280);
            break;
        case 3:
            item_menu_get_volume_rect(&x,&y,&right,&bottom);
            x-=6; y-=4; right+=4; bottom+=4;
            break;
        }
        break;
    case 1:
        switch(mode){
        case 0: case 1: {
            const volatile State_2b0a60 *state=item_menu_state;
            int row=state->focused_row;
            if(!row){
                int tab=state->tab;
                x=tab*112-48;
                y=-200;
                bottom=-184;
                right=x+50;
                x-=50; y-=2; bottom+=2;
            }else{
                do{
                    int radius;
                    x=82;
                    y=-104;
                    if(mode==1) radius=80;
                    else radius=56;
                    right=82+radius;
                    bottom=-104+radius;
                    x-=radius;
                    y-=radius;
                    x=x*4/5;
                    right=right*4/5;
                    switch(mode){
                    case 1:
                        item_menu_set_cursor_target(channel,item_menu_int_to_float(x),item_menu_int_to_float(y),item_menu_int_to_float(right),item_menu_int_to_float(bottom),0.0f);
                        item_menu_update_cursor(channel,0.0f);
                        break;
                    }
                }while(mode-->0);
            }
            }
            break;
        case 2:
            y=x=-(bottom=right=280);
            break;
        }
        break;
    }
    item_menu_set_cursor_target(channel,item_menu_int_to_float(x),item_menu_int_to_float(y),item_menu_int_to_float(right),item_menu_int_to_float(bottom),1.0f);
}

int item_menu_draw_cursor_frame(int index, int color, int mode)
{
    extern Context_2b0e10 *item_menu_state;
    Context_2b0e10 *context = item_menu_state;
    register Rect *rect = (Rect *)&context->record[index];
    register const float *bounds;
    register unsigned char *packet;
    register int y0;
    register int x1;
    register int y1;
    register int left, top, x0, bottom, right;
    float thickness, raw;

    raw = rect->x0;
    bounds = (const float *)&rect->frame;
    bounds = (const float *)((unsigned)bounds + 16);
    x0 = sh3_fixed4_from_float(raw);
    y0 = sh3_fixed4_from_float(rect->y0);
    x1 = sh3_fixed4_from_float(rect->x1);
    y1 = sh3_fixed4_from_float(rect->y1);
    thickness = rect->thickness;
    if (thickness <= 0 && (x0 == x1 || y0 == y1))
        goto finish;
    raw = bounds[0];
    packet = context->screen.next_sprite;
    left = sh3_fixed4_from_float(raw);
    top = sh3_fixed4_from_float(bounds[2]);
    right = sh3_fixed4_from_float(bounds[1]);
    bottom = sh3_fixed4_from_float(bounds[3]);
    packet += item_menu_queue_cursor_border(packet, left + 32768, top + 32768,
        right + 32768, bottom + 32768, x0 + 32768, y0 + 32768,
        x1 + 32768, y1 + 32768, color, 0, mode);
    if (thickness <= 0 && left + 32768 == x0 + 32768 &&
        top + 32768 == y0 + 32768 && right + 32768 == x1 + 32768 &&
        bottom + 32768 == y1 + 32768) {
        packet += item_menu_queue_cursor_corners(packet, left + 32704, top + 32704,
            right + 32832, bottom + 32832, color, mode);
    }
    item_menu_state->screen.next_sprite = packet;

finish:
    return (int)item_menu_is_cursor_settled(index);
}

int item_menu_run_item_picture(void)
{
    int result;

    mode_stack_push();
    switch (mode_stack_get()) {
    case 0:
        picture_load_to_buffer(item_menu_draw_item_picture(0), 4);
        mode_stack_advance();
        result = 0;
        break;
    case 1: {
        int pressed = file_server_is_request_done(0, 1);
        if (pressed) {
            item_menu_start_transition(1.0f, 9.0f);
            mode_stack_advance();
            result = 1;
            goto select;
        } else {
            result = 0;
        }
        break;
    }
    case 2:
        result = 1;
select:
        item_menu_draw_item_picture(result);
        break;
    }
    /* Return is unspecified for states outside 0 through 2. */
    mode_stack_pop();
    return result;
}

/* SH3_RODATA 0x003c6fc0 */
int item_menu_run_examine_screen(void)
{
    int id;
    int message;
    int done = 0;
    item_menu_clear_input_polled();
    mode_stack_push();
    switch (item_menu_get_selected_item()) {
    case 62: default: id = 93; message = 151; break;
    case 72: id = 74; message = 11; break;
    case 76: id = 94; message = 185; break;
    }
    switch (mode_stack_get()) {
    case 0:
        picture_load_to_buffer(id, 0);
        message_reset_style();
        mode_stack_advance();
        break;
    case 1:
        if (file_server_is_request_done(0, 1) && screen_fade_get_state(0)) {
            mode_stack_advance();
            screen_fade_start(5, 0.8f);
        }
        break;
    case 2:
        event_draw_picture(0, 0, 1.0f);
        if (item_menu_button_pressed(0)) {
            message_show((void *)((int)message_get_item_file()), (unsigned short)message);
            mode_stack_advance();
        } else if (item_menu_button_pressed(1)) {
            screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
            mode_stack_set(4);
        }
        break;
    case 3:
        event_draw_picture(0, 0, 0.6f);
        if (message_get_choice() != -1 || item_menu_button_pressed(1)) {
            message_reset_style();
            screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
            mode_stack_advance();
        }
        break;
    case 4:
        picture_load_to_buffer(2, 0);
        mode_stack_advance();
    case 5:
        message_reset_style();
        if (file_server_is_request_done(0, 1) && screen_fade_get_state(0)) mode_stack_advance();
        break;
    case 6:
        done = 1;
        break;
    }
    mode_stack_pop();
    return done;
}

/* SH3_RODATA 0x003c6ff0 */
/* SH3_RODATA 0x003c7040 */
/* SH3_RODATA 0x003c7070 */
static inline void transitionSound(void)
{
    screen_fade_start(3,file_server_is_request_done(0,1)?0.8f:1.2f);
}
int item_menu_select(int arg0,int arg1)
{
    extern Inventory_2b1420 *item_menu_state;
    extern int item_menu_trim_combine_count(int);
    extern int item_menu_adjust_volume(int);
    extern void debug_printf(char *,...);
    int result=0;
    int secondary,mode,ready,special,inspect,complete,phase;
    mode_stack_push();
    phase=mode_stack_get();
    if(phase) item_menu_update_timers();
    if(phase!=23) message_reset_style();
    switch(phase){
    case 0:
        menu_play_sound(1);
        item_menu_init(arg0,arg1);
        item_menu_trim_combine_count(0);
        item_menu_build_lists();
        mode_stack_set(1);
        transitionSound();
    case 1:
        if(item_menu_load_messages()){
            picture_load_to_buffer(2, 0);
            mode_stack_set(2);
        }
        break;
    case 2:
        if(file_server_is_request_done(0,1) && screen_fade_get_state(0)){
            mode_stack_set(3);
            item_menu_move_cursor_to_selection(0,0);
            item_menu_move_cursor_to_selection(1,0);
            screen_fade_start(5,0.8f);
        }
        break;
    case 3: case 4: case 5: case 6: case 7: case 8:
    case 15: case 16: case 17: case 18: case 19: case 20: case 24: case 25: {
        int skip;
        int first;
        float progress,dx,dy;
        item_menu_draw_panels();
        progress=0;
        skip=0;
        secondary=0;
        mode=0;
        ready=!item_menu_is_in_transition();
        dy=dx=progress;
        special=0;
        inspect=0;
        first=item_menu_state->focused_row==0;
        switch(phase){
        case 2: default: skip=1; break;
        case 3: break;
        case 15: secondary=1; break;
        case 20: mode=1; secondary=1; break;
        case 24: special=1; mode=1; secondary=1; break;
        case 25: inspect=1; secondary=1; break;
        case 4:
            mode=-1; ready=0;
            dx=-item_menu_get_transition();
            if(!item_menu_state->focused_row) progress=item_menu_get_transition();
            break;
        case 5:
            mode=-1; ready=0;
            dx=item_menu_get_transition();
            if(!item_menu_state->focused_row) progress=item_menu_get_transition();
            break;
        case 6: mode=-1; ready=0; dy=-item_menu_get_transition(); progress=item_menu_get_transition(); break;
        case 7: mode=-1; ready=0; dy=item_menu_get_transition(); progress=item_menu_get_transition(); break;
        case 8: ready=0; progress=item_menu_get_transition(); break;
        case 16: secondary=1; mode=-1; ready=0; dx=-item_menu_get_transition(); break;
        case 17: secondary=1; mode=-1; ready=0; dx=item_menu_get_transition(); break;
        case 18: secondary=1; mode=-1; ready=0; break;
        case 19: secondary=1; mode=-1; ready=0; break;
        }
        complete=item_menu_draw_headings(progress)!=0;
        if(!skip){
            item_menu_update_commands();
            complete&=item_menu_draw_item_list(mode,inspect,dx,dy)!=0;
            if(mode!=-1 && !special) item_menu_draw_commands(secondary, mode==1);
        }
        if(inspect) item_menu_draw_arrows(0, 0, 0, 0, 1);
        else if(!special && ready) item_menu_draw_arrows(!secondary, !secondary, 1, secondary, 0);
        item_menu_dismiss_notice();
        if(special) ready=item_menu_run_item_picture();
        if(inspect) item_menu_adjust_volume(1);
        complete&=item_menu_draw_cursor_frame(0,0x40ff6000,21);
        complete&=item_menu_draw_cursor_frame(1,0x40ff6000,21);
        if(ready && item_menu_is_exit_pressed()){
            menu_play_sound(10);
            mode_stack_set(21);
            transitionSound();
            break;
        }
        if(!ready){
            if(!item_menu_is_in_transition()){
                switch(phase){
                case 4: case 5: case 6: case 7: case 8: mode_stack_set(3); break;
                case 16: case 17: case 18: case 19: mode_stack_set(15); break;
                }
                item_menu_set_arrow_phase(-0.1f);
            }
            break;
        }
        if(!secondary && item_menu_cancel_combine_pick()){
            menu_play_sound(11);
            break;
        }
        if(ready && !secondary && item_menu_is_cancel_pressed()){
            menu_play_sound(11);
            mode_stack_set(21);
            transitionSound();
            break;
        }
        if(complete){
            int sound=0,move=0;
            int event;
            if((event=item_menu_handle_list_input(!secondary,!skip && !inspect))!=0) item_menu_update_commands();
            switch(event){
            case 1: case 2: case 3: case 4:
                switch(event){
                case 1: sound=8; break;
                case 2: sound=9; break;
                case 3: sound=4; break;
                case 4: sound=5; break;
                }
                switch(phase){
                case 3:
                    item_menu_start_transition(1.0f,9.0f);
                    item_menu_move_cursor_to_selection(0,0);
                    item_menu_move_cursor_to_selection(1,!first);
                    switch(event){
                    case 1: case 2: move=item_menu_state->current_list!=item_menu_state->previous_row; break;
                    case 3: case 4: move=item_menu_state->current_list==item_menu_state->focused_row; break;
                    }
                    if(move){
                        item_menu_set_text_fade(1.0f);
                        switch(event){
                        case 1: phase=6; break;
                        case 2: phase=7; break;
                        case 3: phase=4; break;
                        case 4: phase=5; break;
                        }
                    }else{
                        switch(event){
                        case 3: sound=8; break;
                        case 4: sound=9; break;
                        }
                        phase=8;
                    }
                    break;
                case 25: sound=0; break;
                case 15: case 20: case 24:
                    item_menu_start_transition(1.0f,9.0f);
                    switch(event){
                    case 3: case 4:
                        item_menu_move_cursor_to_selection(0,1);
                        item_menu_move_cursor_to_selection(1,phase==15);
                        break;
                    }
                    item_menu_set_text_fade(1.0f);
                    switch(event){
                    case 3: phase=16; break;
                    case 4: phase=17; break;
                    case 1: phase=18; break;
                    case 2: phase=19; break;
                    }
                    break;
                }
                if(sound) menu_play_sound(sound);
                mode_stack_set(phase);
                break;
            case 0:
                if(secondary){
                    int command;
                    if((command=item_menu_handle_command_input(special,inspect))!=1) item_menu_update_commands();
                    switch(command){
                    default:
                        debug_printf(item_menu_command_result_format_text,item_menu_source_file_name_text,0x1546,item_menu_select_function_name_text,command);
                        menu_play_sound(11);
                        break;
                    case 1: break;
                    case 2: menu_play_sound(6); item_menu_move_cursor_to_selection(0,1); break;
                    case 3: menu_play_sound(7); item_menu_move_cursor_to_selection(0,1); break;
                    case 0:
                        menu_play_sound(11);
                        switch(phase){
                        case 24: case 20: case 25:
                            item_menu_move_cursor_to_selection(0,1);
                            item_menu_move_cursor_to_selection(1,0);
                            mode_stack_set(15);
                            break;
                        default:
                            item_menu_move_cursor_to_selection(0,0);
                            item_menu_move_cursor_to_selection(1,0);
                            mode_stack_set(3);
                            break;
                        }
                        break;
                    case 5:
                        menu_play_sound(10);
                        item_menu_move_cursor_to_selection(1,1);
                        transitionSound();
                        mode_stack_set(21);
                        break;
                    case 4: menu_play_sound(10); item_menu_move_cursor_to_selection(0,1); break;
                    case 18: item_menu_show_notice(-1,0x80206); menu_play_sound(3); break;
                    case 19: menu_play_sound(3); break;
                    case 13:
                        menu_play_sound(10);
                        item_menu_move_cursor_to_selection(0,1);
                        item_menu_move_cursor_to_selection(1,1);
                        break;
                    case 6: case 7: case 8: case 14: case 15: case 16: case 17:
                        menu_play_sound(10);
                        item_menu_move_cursor_to_selection(1,1);
                        break;
                    case 9:
                        menu_play_sound(10);
                        if(phase!=25){
                            item_menu_start_transition(1.0f,9.0f);
                            item_menu_set_new_volume(item_menu_get_volume());
                            mode_stack_set(25);
                            item_menu_move_cursor_to_selection(1,1);
                            item_menu_move_cursor_to_selection(0,3);
                        }else{
                            inventory_set_radio_volume(item_menu_get_selected_item(),item_menu_get_new_volume()-10);
                            item_menu_move_cursor_to_selection(0,1);
                            mode_stack_set(15);
                        }
                        break;
                    case 12:
                        menu_play_sound(10);
                        if(phase!=20){
                            mode_stack_set(20);
                            item_menu_move_cursor_to_selection(1,1);
                            item_menu_state->examine_page=0;
                        }else{
                            int item;
                            item_get_message_numbers(item_menu_get_selected_item(),0,0,&item);
                            if(item_get_text_page(item,++item_menu_state->examine_page)<0){
                                item_menu_state->examine_page=0;
                                mode_stack_set(15);
                            }
                        }
                        break;
                    case 10:
                        menu_play_sound(10);
                        item_menu_move_cursor_to_selection(1,1);
                        transitionSound();
                        mode_stack_set(23);
                        break;
                    case 11:
                        menu_play_sound(10);
                        if(phase!=24){
                            item_menu_move_cursor_to_selection(0,2);
                            item_menu_move_cursor_to_selection(1,2);
                            mode_stack_set(24);
                            item_menu_state->examine_page=0;
                        }else{
                            int item;
                            item_get_message_numbers(item_menu_get_selected_item(),0,0,&item);
                            if(item_get_text_page(item,++item_menu_state->examine_page)<0){
                                item_menu_state->examine_page=0;
                                item_menu_move_cursor_to_selection(0,1);
                                item_menu_move_cursor_to_selection(1,0);
                                mode_stack_set(15);
                            }
                        }
                        break;
                    }
                }
                break;
            case 5: menu_play_sound(10); mode_stack_set(9); transitionSound(); break;
            case 6: menu_play_sound(10); mode_stack_set(11); transitionSound(); break;
            case 7: menu_play_sound(10); mode_stack_set(13); transitionSound(); break;
            case 8: menu_play_sound(3); break;
            case 9: item_menu_show_system_notice(1, 0x80206); menu_play_sound(3); break;
            case 10:
                if(phase==3){
                    menu_play_sound(10);
                    item_menu_move_cursor_to_selection(0,1);
                    item_menu_move_cursor_to_selection(1,1);
                    item_menu_reset_command_cursor();
                    mode_stack_set(15);
                }else menu_play_sound(3);
                break;
            }
        }
        break;
    }
    case 23:
        if(item_menu_run_examine_screen()){
            screen_fade_start(5,0.8f);
            mode_stack_set(15);
        }
        break;
    case 9: {
        int complete;
        item_menu_draw_panels();
        complete=item_menu_draw_headings(1.0f)!=0;
        complete&=item_menu_draw_item_list(0,0,0.0f,0.0f)!=0;
        if(complete){
            item_menu_save_cursor();
            item_menu_clear_state();
            menu_play_sound(2);
            message_reset_style();
            mode_stack_set(10);
        }
        break;
    }
    case 10: result=2; break;
    case 11: {
        int complete;
        item_menu_draw_panels();
        complete=item_menu_draw_headings(1.0f)!=0;
        complete&=item_menu_draw_item_list(0,0,0.0f,0.0f)!=0;
        if(complete){
            item_menu_mark_memos_seen();
            item_menu_save_cursor();
            item_menu_clear_state();
            menu_play_sound(2);
            message_reset_style();
            mode_stack_set(12);
        }
        break;
    }
    case 12: result=3; break;
    case 13: {
        int complete;
        item_menu_draw_panels();
        complete=item_menu_draw_headings(1.0f)!=0;
        complete&=item_menu_draw_item_list(0,0,0.0f,0.0f)!=0;
        if(complete){
            item_menu_save_cursor();
            item_menu_clear_state();
            menu_play_sound(2);
            message_reset_style();
            mode_stack_set(14);
        }
        break;
    }
    case 14: result=4; break;
    case 21:
        item_menu_save_cursor();
        item_menu_clear_state();
        menu_play_sound(2);
        message_reset_style();
        mode_stack_set(22);
        break;
    case 22: result=1; break;
    }
    mode_stack_pop();
    if(item_menu_was_input_polled()) game_data_add_play_time();
    return result;
}
