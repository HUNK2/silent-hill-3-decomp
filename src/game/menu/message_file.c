/* menu/message_file: 0x0016f060 to 0x0016f3d0. The grouping is well supported. */

#include "game/menu/message_file.h"
#include "game/file/file_server_requests.h"
#include "game/main/mode_stack.h"
#include "game/menu/message_text.h"
#include "game/save/game_data.h"

extern int sprintf(char *, const char *, ...);
extern unsigned short *message_convert_text(char *);
extern int message_get_line_widths(int *, void *);
extern const char *message_file_group_names[];
extern const char *message_language_codes[];
extern const char message_file_path_format[];
extern unsigned char message_section_file_groups[];
extern int message_file_read_request;
extern char message_file_path[];
extern int message_common_buffer_language;
extern int message_common_buffer_group;
extern int message_item_buffer_language;
extern int message_item_buffer_group;

void message_reset_file_state(void)
{
    extern signed char message_style_reset_state;
    message_item_buffer_group = 0;
    message_common_buffer_group = 0;
    message_item_buffer_language = 1;
    message_common_buffer_language = 1;
    message_style_reset_state = 0;
}

int message_load_file_for_language(int a0, int a1) {
    extern char message_common_file_buffer[];
    extern char message_item_file_buffer[];
    int ret = 0;
    char *dst;
    mode_stack_push();
    switch (mode_stack_get()) {
    case 0:
        if (a0 == 2 || a0 == 3 || a0 == 4) {
            if (a0 == message_item_buffer_group && a1 == message_item_buffer_language) {
                ret = 1;
                break;
            }
            message_item_buffer_group = a0;
            message_item_buffer_language = a1;
            dst = message_item_file_buffer;
        } else {
            if (a0 == message_common_buffer_group && a1 == message_common_buffer_language) {
                ret = 1;
                break;
            }
            message_common_buffer_group = a0;
            message_common_buffer_language = a1;
            dst = message_common_file_buffer;
        }
        if (a1 == 6) {
            message_set_font_bank(0);
        } else {
            message_set_font_bank(1);
        }
        sprintf(message_file_path, message_file_path_format, message_file_group_names[a0], message_language_codes[a1]);
        message_file_read_request = file_server_read_file(message_file_path, 0, dst);
        mode_stack_advance();
    case 1:
        if (file_server_is_request_done(message_file_read_request, 0) != 0) {
            ret = 1;
        }
        break;
    }
    mode_stack_pop();
    return ret;
}

int message_load_file(int arg0)
{
    int result0;

    result0 = option_get_language();
    return message_load_file_for_language(arg0, (result0 & 0xff));
}

int message_load_area_file(void)
{
    int result0;
    short value2;

    result0 = game_data_get_section();
    value2 = *(short *)((message_section_file_groups + ((unsigned)(result0 & 0xff) * 2)));
    return message_load_file(value2);
}

void * message_get_item_file(void)
{
    extern unsigned char message_item_file_buffer[];
    return message_item_file_buffer;
}

void * message_get_common_file(void)
{
    extern unsigned char message_common_file_buffer[];
    return message_common_file_buffer;
}

void message_format_to_slot(int index, const char *format, int value) {
    char text[16]; sprintf(text,format,value); message_set_slot_text(index,message_convert_text(text)); }

int message_get_width(int id)
{
    int values[8];
    int i, best;
    void *entry;

    values[0] = 0;
    values[1] = 0;
    values[2] = 0;
    values[3] = 0;
    values[4] = 0;
    values[5] = 0;
    values[6] = 0;
    values[7] = 0;
    entry = message_get_entry(message_get_common_file(), (unsigned short)id);
    message_get_line_widths(values, entry);

    for (i = 1, best = 0; i < 8; ++i) {
        if (values[i] > values[best])
            best = i;
    }
    return values[best];
}

void message_request_style_reset(void) {
    extern unsigned char message_style_reset_state; message_style_reset_state = 1; }

void message_update_style_reset(void) {
    extern signed char message_style_reset_state;
    if (message_style_reset_state == 2) {
        message_reset_style();
        message_style_reset_state = 0;
    } else if (message_style_reset_state == 1) {
        message_style_reset_state++;
    }
}
