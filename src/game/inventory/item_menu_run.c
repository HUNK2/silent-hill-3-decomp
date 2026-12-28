/* inventory/item_menu_run: 0x00161be0 to 0x00161be0. The grouping is likely. */

#include "game/inventory/item_menu_run.h"
#include "game/main/mode_stack.h"
#include "game/memory/memory_segments.h"
#include "game/menu/item_menu_select.h"

extern int item_menu_work_buffer_size;
extern int item_menu_work_buffer_address;

int item_menu_run(void) {
    int ret;
    mode_stack_push();
    ret = 0;
    switch (mode_stack_get()) {
    case 0:
        item_menu_work_buffer_address = (int)memory_segment_get_address(9);
        item_menu_work_buffer_size = memory_segment_get_size(9);
        mode_stack_advance();
        /* fallthrough */
    case 1:
        switch (item_menu_select(item_menu_work_buffer_address, item_menu_work_buffer_size)) {
        case 0:
            break;
        case 1:
            ret = 1;
            break;
        case 2:
            ret = 2;
            break;
        case 3:
            ret = 3;
            break;
        case 4:
            ret = 4;
            break;
        }
        break;
    }
    mode_stack_pop();
    return ret;
}
