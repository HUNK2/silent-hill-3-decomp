/* debug/fs_charge_debug_command: 0x00279680 to 0x00279690. The grouping is likely. */

#include "game/debug/fs_charge_debug_command.h"
#include "game/file/fs_charge.h"
#include "game/memory/cache_unit_table.h"
#include "game/unknown/string_utils.h"

typedef struct State {
    int is_requested;
    unsigned int command;
    int f08;
    int cache_unit_table;
    int f10;
    int f14;
    int f18;
    int f1c;
    int f20;
    int f24;
    char pad0[0xf4];
    int f11c;
    int f120;
    int f124;
    int f128;
    int f12c;
    int f130;
    char file_path[0x40];
    int f174;
    int f178;
    int init_result;
    int work_size;
    int f184;
    int f188;
    int f18c;
    int f190;
    int f194;
    int f198;
    int (*f19c)(int, int, int, int, int);
    int f1a0;
    int f1a4;
    int f1a8;
    int f1ac;
    int f1b0;
    int f1b4;
    int f1b8;
    int f1bc;
} State;

extern void *fsChargeInitCtrl(int, int, int (*)(int, int, int, int, int), int, void *, int, void *, int, void *, int, int);
extern char fs_charge_debug_dummy_callback_alt[];
extern void *cache_unit_table_init(int, int, void *, void *);
extern char fs_charge_debug_test_map_path[];
extern State fs_charge_debug_state;

int fs_charge_debug_dummy_callback(void) { return 0x1; }

/* SH3_RODATA 0x003c5eb0 */
int fs_charge_debug_run_command(void) {
    State *s = &fs_charge_debug_state;
    if (s->is_requested) {
        switch (s->command) {
        case 1:
            s->f20 = cache_unit_table_get_size(s->f24);
            break;
        case 2:
            s->cache_unit_table = (int)cache_unit_table_init(s->f10, s->f14, (void *)s->f18, (void *)s->f1c);
            string_copy_get_length(s->file_path, fs_charge_debug_test_map_path);
            s->f174 = 0x30c00b4;
            s->f124 = -1;
            break;
        case 3:
            s->f11c = cache_unit_load_file((void *)s->cache_unit_table, (void *)s->f120, s->f124, &s->f128, &s->f12c, &s->f130, s->file_path, s->f174, s->f178);
            break;
        case 4:
            s->work_size = fs_charge_get_work_size(s->f184, s->f188, s->f18c, s->f190);
            break;
        case 5:
            s->f194 = 0x8000;
            s->f198 = 0x40;
            s->f19c = (int (*)(int, int, int, int, int))fs_charge_debug_dummy_callback_alt;
            s->f1a0 = 0x1204444;
            s->f1a4 = 0x6000000;
            s->f1a8 = 0x800000;
            s->f1ac = 0x6800000;
            s->f1b0 = 0x1f8000;
            s->f1b4 = 0x69f8000;
            s->f1b8 = 0x8000;
            s->f1bc = 0xc;
            break;
        case 6:
            s->init_result = (int)fsChargeInitCtrl(s->f194, s->f198, s->f19c, s->f1a0, (void *)s->f1a4, s->f1a8, (void *)s->f1ac, s->f1b0, (void *)s->f1b4, s->f1b8, s->f1bc);
            break;
        case 0:
            break;
        }
        s->command = 0;
    }
    return 0;
}
