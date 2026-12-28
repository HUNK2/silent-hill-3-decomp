/* main/global_flags: 0x0019b450 to 0x0019b580. The grouping is well supported. */


#include "game/main/global_flags.h"

/* Signature and global addresses provisional. */ void global_flags_reset(void) { *(int *)0x1d88118 = 0; }

void global_flags_clear_frame(void)
{
    global_flag_clear(5);
    global_flag_clear(6);
    global_flag_clear(2);
    global_flag_clear(3);
    global_flag_clear(4);
}

/* Signature provisional. */ void game_main_loop_end_hook_empty(void) {  }

void global_flag_set(int a0) {
    extern unsigned int global_flag_bits[];
    if (a0 == 2) {
        if (global_flag_is_set(3) == 0) {
            global_flag_set(4);
        }
    }
    if (a0 == 3) {
        global_flag_clear(4);
    }
    global_flag_bits[a0 >> 5] |= (1U << (a0 & 0x1f));
}

 void global_flag_clear(int n) {
    extern unsigned int global_flag_bits[]; global_flag_bits[n>>5] &= ~(1u << (n&31)); }

unsigned global_flag_is_set(unsigned arg0)
{
    extern unsigned char global_flag_bits[];
    return *(unsigned *)(((int)arg0 >> 5) * 4 + (int)global_flag_bits) >> (arg0 & 0x1f) & 1;
}
