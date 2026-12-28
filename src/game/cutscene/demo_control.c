/* cutscene/demo_control: 0x0019e5a0 to 0x0019e670. The grouping is well supported. */

#include "game/cutscene/demo_control.h"
#include "game/cutscene/cutscene_loader.h"
#include "game/cutscene/demo_file.h"
#include "game/memory/elmalloc.h"

extern int debug_printf(int, ...);
extern int strcpy(void *, int);
extern unsigned char cutscene_data_release_text[];
extern int D_01d8c7e0;
extern int cutscene_data_is_started;
extern unsigned char cutscene_data_file_path[];

int cutscene_data_start(char *arg0, int arg1, int arg2, float unused4)
{
    elmalloc_init((void *)((int)arg0), arg1, 0x20);
    cutscene_loader_init();
    if (0x1000 < (unsigned)arg2) {
        strcpy(cutscene_data_file_path,arg2);
    }
    cutscene_loader_open(arg2);
    cutscene_loader_read_header();
    D_01d8c7e0 = 0;
    cutscene_data_is_started = 1;
    return 1;
}

int cutscene_data_is_ready(void)
{
    int result0;

    result0 = cutscene_loader_update();
    return (result0 != 0);
}

void cutscene_data_release(void)
{
    debug_printf((int)cutscene_data_release_text);
    cutscene_data_is_started = 0;
    cutscene_loader_release();
}

void cutscene_data_init(void)
{
    cutscene_file_clear_unread_word();
    if (cutscene_data_is_started != 0) {
        cutscene_data_release();
        cutscene_file_clear_slots();
    }
}
