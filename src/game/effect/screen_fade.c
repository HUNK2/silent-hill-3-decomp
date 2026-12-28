/* effect/screen_fade: 0x001c2260 to 0x001c25c0. The grouping is well supported. */

#include "ps2-helpers/ee-fpu-v1.h"
#include "game/effect/screen_fade.h"
#include "game/effect/screen_fade_draw.h"
#include "game/main/frame_time.h"
#include "game/main/global_flags.h"

/* Inferred transition data and channel meanings. */
typedef struct {
    signed char clear, color, instant, start;
    signed char red, green, blue, alpha, mode, type, options[2];
} Fade;

extern Fade screen_fade_kind_table[];
extern signed char screen_fade_is_covering;
extern signed char screen_fade_is_covered;
extern signed char screen_fade_is_clearing;
extern signed char screen_fade_is_clear;
extern signed char screen_fade_uses_black;
extern signed char screen_fade_uses_white;
extern signed char screen_fade_uses_red;
extern float screen_fade_duration_seconds;
extern float screen_fade_amount;

void screen_fade_init(void)
{
    extern int screen_fade_dim_amount;
    extern signed char screen_fade_dim_was_requested;
    screen_fade_start(1, 0.0f);
    screen_fade_dim_amount = 0;
    screen_fade_dim_was_requested = 0;
}

/* Start transition `id`, unless it or its settled state is already active. */
void screen_fade_start(int id, float time)
{
    extern signed char screen_fade_current_kind;
    extern signed char screen_fade_state_flags[];
    if (screen_fade_current_kind == id)
        return;

    if (screen_fade_kind_table[id].clear == 1) {
        if (screen_fade_current_kind == 1)
            return;
    } else if ((screen_fade_kind_table[id].color == 1 && screen_fade_current_kind == 2) ||
               (screen_fade_kind_table[id].color == 2 && screen_fade_current_kind == 6) ||
               (screen_fade_kind_table[id].color == 3 && screen_fade_current_kind == 10)) {
        return;
    }

    /* With no duration, go straight to the settled state. */
    if (time <= 0.0f && screen_fade_kind_table[id].instant == 1) {
        if (screen_fade_kind_table[id].clear == 1)
            id = 1;
        else if (screen_fade_kind_table[id].color == 1)
            id = 2;
        else if (screen_fade_kind_table[id].color == 2)
            id = 6;
        else if (screen_fade_kind_table[id].color == 3)
            id = 10;
    }

    if (screen_fade_kind_table[id].start)
        screen_fade_amount = 1.0f;
    else
        screen_fade_amount = 0.0f;
    screen_fade_current_kind = id;
    screen_fade_duration_seconds = time;
    screen_fade_clear_state();

    screen_fade_state_flags[0] = screen_fade_kind_table[id].red;
    screen_fade_state_flags[1] = screen_fade_kind_table[id].green;
    screen_fade_state_flags[2] = screen_fade_kind_table[id].blue;
    screen_fade_state_flags[3] = screen_fade_kind_table[id].alpha;
    screen_fade_state_flags[4] = screen_fade_kind_table[id].mode;
    screen_fade_state_flags[8] = screen_fade_kind_table[id].type;
    if (screen_fade_kind_table[id].color == 1)
        screen_fade_state_flags[5] = 1;
    if (screen_fade_kind_table[id].color == 2)
        screen_fade_state_flags[6] = 1;
    if (screen_fade_kind_table[id].color == 3)
        screen_fade_state_flags[7] = 1;
}

void screen_fade_clear_state(void)
{
    extern unsigned char screen_fade_state_flags[9];
    int i;
    for (i = 0; i < 9; ++i)
        screen_fade_state_flags[i] = 0;
}

int screen_fade_get_state(int i) {
    extern signed char screen_fade_state_flags[]; return screen_fade_state_flags[i]; }

/* Signature and global addresses provisional. */  float screen_fade_get_amount(void) { return *(float *)0x1ea61d0; }

void screen_fade_request_dim(void) {
    extern unsigned char screen_fade_dim_was_requested; screen_fade_dim_was_requested = 1; }

void screen_fade_update(void)
{
    extern volatile signed char screen_fade_current_kind;
    extern signed char screen_fade_dim_was_requested;
    extern signed char screen_fade_state_flags;
    extern float screen_fade_dim_amount;
    int mode = screen_fade_current_kind;
    float amount, overlay;

    switch (mode) {
    case 1:
        mode = 5;
        break;
    case 5:
    case 9:
    case 13:
        amount = frame_get_seconds() / screen_fade_duration_seconds;
        screen_fade_amount -= amount;
        if (screen_fade_amount < 0.0f) {
            screen_fade_amount = 0.0f;
            screen_fade_is_clearing = 0;
            screen_fade_is_clear = 1;
            screen_fade_state_flags = 1;
            screen_fade_current_kind = 1;
            screen_fade_uses_black = 0;
            screen_fade_uses_white = 0;
            screen_fade_uses_red = 0;
        }
        break;
    case 2:
        mode = 4;
        break;
    case 6:
        mode = 8;
        break;
    case 10:
        mode = 12;
        break;
    case 14:
        mode = 3;
        screen_fade_amount = 0.0001f;
        break;
    default:
        amount = frame_get_seconds() / screen_fade_duration_seconds;
        screen_fade_amount += amount;
        if (!(screen_fade_amount <= 1.0f)) {
            screen_fade_amount = 1.0f;
            screen_fade_is_covering = 0;
            screen_fade_is_covered = 1;
            screen_fade_state_flags = 1;
            switch (screen_fade_current_kind) {
            case 3:
            case 4:
                screen_fade_current_kind = 2;
                break;
            case 7:
            case 8:
                screen_fade_current_kind = 6;
                break;
            default:
                screen_fade_current_kind = 10;
                break;
            }
        }
    }
    amount = screen_fade_amount;
    if (!global_flag_is_set(2)) {
        if (screen_fade_dim_was_requested) {
            overlay = frame_get_seconds() / 0.5f;
            screen_fade_dim_amount += overlay;
            if (!(screen_fade_dim_amount <= 1.0f))
                screen_fade_dim_amount = 1.0f;
            if (mode == 4 || mode == 5) {
                mode = 4;
                amount = sh3_fpu_max(screen_fade_amount, 0.5f * screen_fade_dim_amount);
            }
        } else {
            overlay = frame_get_seconds() / 0.5f;
            screen_fade_dim_amount -= overlay;
            if (screen_fade_dim_amount < 0.0f)
                screen_fade_dim_amount = 0.0f;
            if (mode == 4 || mode == 5)
                amount = sh3_fpu_max(screen_fade_amount, 0.5f * screen_fade_dim_amount);
        }
    }
    screen_fade_dim_was_requested = 0;
    screen_fade_set_draw(mode, amount);
}
