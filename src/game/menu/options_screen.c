/* menu/options_screen: 0x002ee510 to 0x002f2860. The grouping is well supported. */

#include "sprite.h"
#include "ps2-helpers/ee-integer-v1.h"
#include "game/menu/options_screen.h"
#include "game/effect/screen_fade.h"
#include "game/effect/screen_fade_draw.h"
#include "game/file/file_server_requests.h"
#include "game/graphics/gs_display.h"
#include "game/graphics/picture_2d.h"
#include "game/input/pad_config.h"
#include "game/main/frame_time.h"
#include "game/main/global_flags.h"
#include "game/main/mode_stack.h"
#include "game/menu/message_file.h"
#include "game/menu/message_text.h"
#include "game/save/game_data.h"
#include "game/sound/sd_sound_control.h"

typedef struct Spr Spr;

/* State byte meanings and callback signatures provisional. */
typedef struct {
    signed char selected_row, next_row, mode, next_mode, input;
} State;
/* Inferred controller assignment display. The original assumes at most
   four actions per button. */

typedef struct { int count; signed char key[4]; } Binding;
typedef struct { short x,y; } Position;
typedef struct { short id,flags; signed char left,right; } Label;
/* Cycle a four-value menu setting and mark its changed bit. */
typedef struct {
    signed char selected_row, next_row, mode, next_mode, input;
    signed char data[33], value, tail[17];
    unsigned flags;
} Menu;
/* Cycle a four-value menu setting and mark its changed bit. */
typedef struct {
    signed char selected_row, next_row, mode, next_mode, input;
    signed char data[39], value, tail[11];
    unsigned flags;
} Menu_2f06a0;
/* Menu row 13, with a change bit for comparison against the saved option. */
typedef struct {
    signed char selected_row, next_row, mode, next_mode, input;
    signed char options[51];
    unsigned flags;
} Menu_2f0880;
/* Inferred menu layout. Generic rows must be positive so y is defined. */
typedef struct { unsigned char row,type,lang,adjust; } Adjustment;
typedef struct { signed char header[10],visible[24],lang; } Menu_2f17c0;
#define COLOR(i) message_set_color(options_style_colors[i][0],options_style_colors[i][1],options_style_colors[i][2],options_style_colors[i][3])
/* Draw the filled and empty portions of the indicator. */
typedef struct {
    signed char column;
    signed char style;
} Indicator;
/* Draw a background rectangle and seven narrow grid lines. */
struct Spr {
    unsigned char pad00[12];
    short f0c;
    short y0;
    short f10;
    short y1;
    unsigned char pad14[24];
    unsigned char f2c;
    unsigned char f2d;
    unsigned char f2e;
    unsigned char f2f;
    unsigned char f30;
    unsigned char f31;
    unsigned char f32;
    unsigned char f33;
    unsigned char f34;
    char pad2[11];
    short type;
    short flags;
};
typedef struct Color {
    unsigned char r, g, b, a;
} Color;
/* Screen grid drawing inferred from fixed-point rectangle coordinates. */
typedef struct {
    int header[3];
    short x0, y0, x1, y1;
    int params[6];
    unsigned char r, g, b, a;
    unsigned char blend[5], reserved[11];
    short type, flags;
} Draw_2f2380;
#define COLOR_2f2380(k) do { \
    d.r = options_position_grid_colors[palette + (k)][0]; \
    d.g = options_position_grid_colors[palette + (k)][1]; \
    d.b = options_position_grid_colors[palette + (k)][2]; \
    d.flags |= 16; \
} while (0)
#define BOX(left, top, right, bottom) do { \
    d.x0 = (unsigned)(left) << 4; d.y0 = (unsigned)(top) << 4; \
    d.x1 = (unsigned)(right) << 4; d.y1 = (unsigned)(bottom) << 4; \
    d.flags |= 2; \
    picture_draw(&d); \
} while (0)
/* Pulsing arrow outlines. Coordinates are PS2 fixed point. */
typedef struct { short width, y; unsigned char right,left; } Arrows;
typedef struct {
    int head[3];
    short x0,y0,x1,y1;
    int attributes[6];
    unsigned char r,g,b,a;
    int data[4];
    short kind,flags;
} Shape;

extern void *message_convert_text(char *);
extern void message_set_color(int,int,int,int);
extern void message_set_font_size(int,int);
extern void message_clear_font_size(void);
extern void message_enable_shadow(void);
extern void message_disable_shadow(void);
extern void message_format_to_slot(int, void *, int);
extern int message_get_width(int);
extern void picture_draw(void *);
extern Sprite *picture_get_upload(int);
extern Sprite *picture_get_sprite(int);
extern int game_data_get_clear_count(void);
extern void option_set_button_config(unsigned char);
extern unsigned char option_get_button_config(void);
extern void option_set_brightness(unsigned char);
extern unsigned char option_get_brightness(void);
extern signed char option_get_screen_x(void);
extern signed char option_get_screen_y(void);
extern void option_set_language(unsigned char);
extern void option_set_subtitles(unsigned char);
extern void option_set_vibration(unsigned char);
extern unsigned char option_get_vibration(void);
extern void option_set_sound_mode(unsigned char);
extern unsigned char option_get_sound_mode(void);
extern void option_set_bgm_volume(unsigned char);
extern unsigned char option_get_bgm_volume(void);
extern void option_set_se_volume(unsigned char);
extern unsigned char option_get_se_volume(void);
extern void option_set_blood_color(unsigned char);
extern void option_set_blood_volume(unsigned char);
extern void option_set_walk_run_control(unsigned char);
extern void option_set_control_type(unsigned char);
extern void option_set_map_zoom(unsigned char);
extern void option_set_noise_effect(unsigned char);
extern unsigned char option_get_noise_effect(void);
extern void option_set_beginner_mode(unsigned char);
extern unsigned char game_data_is_beginner_mode(void);
extern int option_get_display_mode(void);
extern float math_sin(float);
extern void memory_clear(void *, int);
extern void deferred_callback_add(void *, void *, int);
extern void options_update_screen_position(void);
extern void options_update_apply_prompt(void);
extern void options_move_cursor_up(void);
extern void options_draw_volume_bar(const Indicator *indicator);
extern void options_draw_brightness_pattern(void *unused1);
extern void options_draw_arrows(Arrows *arrows);
extern unsigned options_button_masks[];
extern short options_action_name_messages[];
extern Position options_button_label_positions[];
extern char options_brightness_format[];
extern char options_bullet_adjust_format[];
extern Adjustment options_label_position_adjustments[];
extern struct { signed char key, button, held, reserved; } options_input_table[];
extern signed char options_position_grid_colors[][4];
extern float options_arrow_pulse_seconds;
extern unsigned char options_se_volume_bar[2];
extern unsigned char options_bgm_volume_bar[2];
extern struct { short x, y; signed char right, left; } options_setting_arrows;
extern Label options_page_arrows;
extern signed char options_menu_grid_color_set;
extern signed char options_menu_rows_enabled[];
extern signed char options_menu_row_settings[];
extern signed char options_menu_control_type_setting;
extern unsigned options_menu_changed_rows[];

void options_update_exit(void)
{
    extern struct { signed char selected_row, next_row, editing, next_mode, input; signed char options[3], screen_x, screen_y, values[23], level, selection, mode, brightness; signed char workBefore[5], control_type_setting, workAfter[13]; unsigned flags; } options_menu;
    int tab, selected;
    if(options_menu.selected_row<12) tab=11;
    else tab=21;
    if(options_menu.selected_row==tab && options_menu.editing==0){
        options_draw_label(89,tab,5,1);
        if(options_menu.input==1){
            sound_se_play(10002, 1.0f, 0.0f);
            options_menu.next_mode=3;
        }
    }
    selected=options_get_row_style(tab);
    options_draw_label(88,tab,2,selected);
}

void options_update_blood_color(void)
{
    extern Menu_2f06a0 options_menu;
    int label, selected;
    if (options_menu.selected_row == 12) {
        options_draw_label(91, 12, 5, 1);
        if (options_menu.input == 1 || options_menu.input == 5) {
            sound_se_play(10004, 1.0f, 0.0f);
            ++options_menu.value;
            if (options_menu.value > 3) options_menu.value = 0;
        }
        if (options_menu.input == 6) {
            sound_se_play(10004, 1.0f, 0.0f);
            --options_menu.value;
            if (options_menu.value < 0) options_menu.value = 3;
        }
        if (options_menu.value == option_get_blood_color()) options_menu.flags &= ~4096u;
        else options_menu.flags |= 4096;
    }
    switch (options_menu.value) {
    default: label = 92; break;
    case 1: label = 93; break;
    case 2: label = 94; break;
    case 3: label = 95; break;
    }
    selected = options_get_row_style(12);
    options_draw_label(label, 12, 4, selected);
    options_draw_label(90, 12, 3, selected);
}

void options_update_blood_volume(void)
{
    extern Menu_2f0880 options_menu;
    int label, selected;
    if (options_menu.selected_row == 13) {
        options_draw_label(110, 13, 5, 1);
        if (options_menu.input == 1 || options_menu.input == 5) {
            sound_se_play(10004, 1.0f, 0.0f);
            ++options_menu.options[40];
            if (options_menu.options[40] > 2) options_menu.options[40] = 0;
        }
        if (options_menu.input == 6) {
            sound_se_play(10004, 1.0f, 0.0f);
            --options_menu.options[40];
            if (options_menu.options[40] < 0) options_menu.options[40] = 2;
        }
        if (options_menu.options[40] == option_get_blood_volume()) options_menu.flags &= ~8192u;
        else options_menu.flags |= 8192;
    }
    switch (options_menu.options[40]) {
    default: label = 30; break;
    case 0: label = 111; break;
    case 2: label = 112; break;
    }
    selected = options_get_row_style(13);
    options_draw_label(label, 13, 4, selected);
    options_draw_label(109, 13, 3, selected);
}

/* SH3_RODATA 0x003c7b60 */
/* SH3_RODATA 0x003c7b90 */
void options_draw_label(int label,int row,int type,int style)
{
    extern Menu_2f17c0 options_menu;
    extern unsigned char options_style_colors[][4];
    int x,y,i;
    if(!style) return;
    switch(type){
    case 0: case 1: case 2: case 5: case 8: default:
        message_set_centered();
        x=256;
        break;
    case 3: case 6:
        if(style==3) style=1;
        x=244-message_get_width(label);
        break;
    case 4: case 7:
        x=268;
        break;
    }
    for(i=0;options_label_position_adjustments[i].row;i++){
        if(row==options_label_position_adjustments[i].row && type==options_label_position_adjustments[i].type &&
           options_menu.lang==options_label_position_adjustments[i].lang) x+=options_label_position_adjustments[i].adjust;
    }
    switch(type){
    case 1: y=56; break;
    case 5: y=388; break;
    case 6: case 7: y=420; break;
    case 8: y=244; break;
    case 0: case 2: case 3: case 4: default:
        if(row>0 && row<12) y=row*25+71;
        if(row>11){
            y=96;
            for(i=12;i<row;i++) if(options_menu.visible[i]) y+=25;
        }
        break;
    }
    switch(style){
    case 5: case 4:
        COLOR(6);
        message_draw((void *)((int)message_get_common_file()), label, x+2, y+2);
        COLOR(style);
        message_draw((void *)((int)message_get_common_file()), label, x-2, y-2);
        break;
    default:
        COLOR(style);
        message_draw((void *)((int)message_get_common_file()), label, x, y);
        break;
    }
    message_clear_centered();
}

/* SH3_RODATA 0x003c7b20 */
int options_screen_run(void)
{
    int done, advance;
    advance = 1;
    done = 0;
    mode_stack_push();
    do {
        switch (mode_stack_get()) {
        case 0:
            screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
            sound_menu_open_hook_empty(1);
            message_request_style_reset();
            mode_stack_set(1);
            break;
        case 1:
            message_load_file(6);
            picture_load_to_buffer(114, 4);
            mode_stack_set(2);
            break;
        case 2:
            if (file_server_is_request_done(0, 1) && screen_fade_get_state(2)) {
                screen_fade_start(5, 0.8f);
                options_load_values();
                mode_stack_set(3);
            } else advance = 0;
            break;
        case 3:
            if (options_update()) {
                screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
                message_request_style_reset();
                mode_stack_set(4);
            } else advance = 0;
            break;
        case 4:
            if (screen_fade_get_state(2)) mode_stack_set(5);
            else advance = 0;
            break;
        case 5:
            if (message_load_file_for_language(6, option_get_language())) {
                if (!global_flag_is_set(14)) screen_fade_start(5, 0.8f);
                sound_menu_open_hook_empty(0);
                done = 1;
            }
            advance = 0;
            break;
        }
    } while (advance);
    mode_stack_pop();
    return done;
}

/* Signature and global addresses provisional. */  void options_set_return_target(char x) { *(char *)0x1f69f85 = x; }

/* Signature and global addresses provisional. */  signed char options_get_return_target(void) { return *(signed char *)0x1f69f85; }

int options_update(void)
{
    extern State options_menu;
    extern unsigned char options_shadow_color[3];
    message_reset_style();
    options_read_input();
    options_menu.next_mode = options_menu.mode;
    options_menu.next_row = options_menu.selected_row;
    message_set_shadow_color(options_shadow_color[0], options_shadow_color[1], options_shadow_color[2]);
    message_enable_shadow();
    if (options_menu.mode == 0) {
        if (options_menu.input == 2) options_menu.next_mode = 3;
        if (options_menu.input == 3) options_move_cursor_up();
        if (options_menu.input == 4) options_move_cursor_down();
        if (options_menu.input == 7) options_switch_page();
    }
    options_draw_header();
    options_update_button_config();
    options_update_language();
    options_update_subtitles();
    options_update_brightness();
    options_update_screen_position();
    options_update_vibration();
    options_update_sound_mode();
    options_update_bgm_volume();
    options_update_se_volume();
    options_update_control_type();
    options_update_exit();
    options_update_blood_color();
    options_update_blood_volume();
    options_update_walk_run_control();
    options_update_map_zoom();
    options_update_noise_effect();
    options_update_display_mode();
    options_update_bullet_adjust();
    options_update_life_display();
    options_update_beginner_mode();
    options_update_apply_prompt();
    message_disable_shadow();
    if (options_menu.mode == 4) return 1;
    options_menu.mode = options_menu.next_mode;
    if (options_menu.mode != 3) options_menu.selected_row = options_menu.next_row;
    else if (options_menu.selected_row < 12) options_menu.selected_row = 11;
    else options_menu.selected_row = 21;
    return 0;
}

void options_load_values(void)
{
    /* Provisional menu state and callback types. */ extern struct { signed char selected_row, next_row, mode, next_mode, input, return_target, is_apply_selected, grid_color_set, screen_x, screen_y; signed char rows_enabled[22], row_settings[22]; unsigned flags; } options_menu;
    int i;
    options_menu.rows_enabled[1] = 1;
    options_menu.row_settings[1] = option_get_button_config();
    options_menu.rows_enabled[2] = 1;
    options_menu.row_settings[2] = option_get_language();
    options_menu.rows_enabled[3] = 1;
    options_menu.row_settings[3] = option_get_subtitles();
    options_menu.rows_enabled[4] = 1;
    options_menu.row_settings[4] = option_get_brightness();
    options_menu.rows_enabled[5] = 1;
    options_menu.screen_x = option_get_screen_x();
    options_menu.screen_y = option_get_screen_y();
    options_menu.rows_enabled[6] = 1;
    options_menu.row_settings[6] = option_get_vibration();
    options_menu.rows_enabled[7] = 1;
    options_menu.row_settings[7] = option_get_sound_mode();
    options_menu.rows_enabled[8] = 1;
    options_menu.row_settings[8] = option_get_bgm_volume();
    options_menu.rows_enabled[9] = 1;
    options_menu.row_settings[9] = option_get_se_volume();
    options_menu.rows_enabled[10] = 1;
    options_menu.row_settings[10] = option_get_control_type();
    options_menu.rows_enabled[11] = 1;
    options_menu.rows_enabled[12] = 1;
    options_menu.row_settings[12] = option_get_blood_color();
    options_menu.rows_enabled[13] = 1;
    options_menu.row_settings[13] = option_get_blood_volume();
    options_menu.rows_enabled[14] = 1;
    options_menu.row_settings[14] = option_get_walk_run_control();
    options_menu.rows_enabled[15] = 1;
    options_menu.row_settings[15] = option_get_map_zoom();
    options_menu.rows_enabled[16] = 1;
    options_menu.row_settings[16] = option_get_noise_effect();
    options_menu.rows_enabled[17] = 1;
    options_menu.row_settings[17] = option_get_display_mode();
    if (game_data_get_clear_count()) options_menu.rows_enabled[18] = 1;
    else options_menu.rows_enabled[18] = 0;
    options_menu.row_settings[18] = option_get_bullet_adjust();
    if (game_data_is_extra_available(12)) options_menu.rows_enabled[19] = 1;
    else options_menu.rows_enabled[19] = 0;
    options_menu.row_settings[19] = option_get_life_display();
    if (game_data_is_extra_available(11) && game_data_get_action_level() < 3) options_menu.rows_enabled[20] = 1;
    else options_menu.rows_enabled[20] = 0;
    options_menu.row_settings[20] = game_data_is_beginner_mode();
    options_menu.rows_enabled[21] = 1;
    for (i = 1; i < 11; ++i)
        if (options_menu.rows_enabled[i]) break;
    options_menu.selected_row = i;
    options_menu.mode = 0;
    options_menu.is_apply_selected = 1;
    options_menu.flags = 0;
    options_menu.grid_color_set = 0;
}

void options_draw_header(void)
{
    extern struct { signed char selected_row, next_row, editing, next_mode, input; signed char options[3], screen_x, screen_y, values[23], level, selection, mode, brightness; signed char work[19]; unsigned flags; } options_menu;
    if(options_menu.editing!=1){
        Sprite *control=picture_get_upload(0);
        Sprite *widget;
        int label;
        control->texture=(int)picture_get_buffer(4);
        control->unk04=-1;
        control->clut=-1;
        control->corner[0][0]=0;
        picture_queue_upload(control);
        widget=picture_get_sprite(0);
        memory_clear(widget,sizeof(*widget));
        widget->texture=(int)picture_get_buffer(4);
        widget->unk04=-1;
        widget->clut=-1;
        widget->flags|=1;
        widget->order=1;
        picture_queue_draw(widget);
        message_set_font_size(30,30);
        label=options_menu.selected_row<12?31:32;
        options_draw_label(label,0,1,4);
        message_clear_font_size();
    }
}

void options_update_button_config(void)
{
    /* Provisional menu state and callback types. */ extern struct { signed char selected_row, next_row, editing, next_mode, input; signed char options[3], screen_x, screen_y, values[23], level, selection, mode, brightness; signed char work[19]; unsigned flags; } options_menu;
    if (options_menu.selected_row == 1) {
        if (options_menu.editing != 1) {
            options_draw_label(34, 1, 5, 1);
            if (options_menu.input == 1) {
                sound_se_play(10002, 1.0f, 0.0f);
                options_menu.next_mode = 1;
                screen_fade_start(3, 0.6f);
            }
        } else {
            int run = 1;
            mode_stack_push();
            do {
                switch (mode_stack_get()) {
                case 0:
                    picture_load_to_buffer(118, 0);
                    mode_stack_set(1);
                    break;
                case 1:
                    if (file_server_is_request_done(0, 1) && screen_fade_get_state(2)) {
                        screen_fade_start(5, 0.6f);
                        mode_stack_set(2);
                    } else run = 0;
                    break;
                case 2:
                    options_draw_button_config(options_menu.level);
                    options_input_button_config();
                    run = 0;
                    break;
                case 3:
                    if (screen_fade_get_state(2)) {
                        options_menu.next_mode = 0;
                        mode_stack_set(0);
                        if (options_menu.level == option_get_button_config()) options_menu.flags &= ~2;
                        else options_menu.flags |= 2;
                        screen_fade_start(5, 0.6f);
                    }
                    run = 0;
                    break;
                }
            } while (run);
            mode_stack_pop();
        }
    }
    if (options_menu.editing != 1)
        options_draw_label(33, 1, 2, options_get_row_style(1));
}

void options_draw_button_config(int page)
{
    extern int message_get_width(short);
    Sprite *t;
    Sprite *s;
    Binding list[17];
    char text[4];
    int i,j;
    t=picture_get_upload(0);
    t->texture=(int)picture_get_buffer(0);
    t->unk04=-1;
    t->clut=-1;
    t->corner[0][0]=0;
    picture_queue_upload(t);
    s=picture_get_sprite(0);
    memory_clear(s,sizeof(Sprite));
    s->texture=(int)picture_get_buffer(0);
    s->unk04=-1;
    s->clut=-1;
    s->flags|=1;
    s->order=1;
    picture_queue_draw(s);
    for(i=0;i<17;i++) list[i].count=0;
    for(i=0;i<19;i++){
        unsigned mask=pad_config_get_action_buttons(i);
        for(j=0;j<17;j++){
            if((mask&options_button_masks[j]) && i!=18){
                list[j].key[list[j].count]=i;
                list[j].count++;
            }
        }
    }
    if(options_menu_control_type_setting==1){
        list[5].count=1;
        list[5].key[0]=7;
        list[7].count=1;
        list[7].key[0]=8;
        list[9].count=0;
        list[12].count=0;
    }
    message_set_font_size(15,20);
    for(i=1;i<17;i++){
        if(list[i].count){
            for(j=0;j<list[i].count;j++){
                short label=options_action_name_messages[list[i].key[j]];
                short x=options_button_label_positions[i].x,y;
                if(x<256) x-=(short)message_get_width(label);
                y=options_button_label_positions[i].y+18*j;
                if(i==10 || i==13) y-=(short)list[i].count*18;
                else if(i!=15 && i!=16) y-=(short)list[i].count*9;
                message_set_color(128,128,128,128);
                message_draw((void *)((int)message_get_common_file()), label, x, y);
            }
        }else{
            short x=options_button_label_positions[i].x,y;
            if(x<256) x-=(short)message_get_width(52);
            y=options_button_label_positions[i].y;
            message_set_color(64,32,32,128);
            message_draw((void *)((int)message_get_common_file()), 52, x, y);
        }
    }
    message_clear_font_size();
    message_set_centered();
    text[0]=page+'A';
    text[1]=0;
    message_set_slot_text(0, (void *)(message_convert_text(text)));
    message_set_color(128,128,128,128);
    message_draw((void *)((int)message_get_common_file()), 35, 256, 64);
    message_clear_centered();
    options_page_arrows.id=35;
    options_page_arrows.flags=-0xb00;
    options_page_arrows.left=page!=1;
    options_page_arrows.right=page!=0;
    deferred_callback_add(options_draw_arrows,&options_page_arrows,1);
}

void options_input_button_config(void)
{
    extern struct { signed char selected_row, next_row, editing, next_mode, input; signed char options[3], screen_x, screen_y, values[23], level, selection, mode, brightness; signed char work[19]; unsigned flags; } options_menu;
    if(options_menu.input==1 || options_menu.input==2){
        screen_fade_start(3,0.6f);
        mode_stack_set(3);
    }
    if(options_menu.input==5 && options_menu.level<=0){
        ++options_menu.level;
        pad_config_set_layout(options_menu.level);
    }
    if(options_menu.input==6 && options_menu.level>0){
        --options_menu.level;
        pad_config_set_layout(options_menu.level);
    }
}

/* SH3_RODATA 0x003c7b40 */
void options_update_language(void)
{
    extern struct { signed char selected_row, next_row, mode, next_mode, input; signed char values[29], selection; signed char work[21]; unsigned flags; } options_menu;
    int label, active;
    switch (options_menu.selection) {
    case 0: default: label = 55; break;
    case 1: label = 56; break;
    case 2: label = 57; break;
    case 3: label = 58; break;
    case 4: label = 59; break;
    case 5: label = 60; break;
    case 6: label = 61; break;
    }
    if (options_menu.selected_row == 2) {
        options_draw_label(54, 2, 5, 1);
        if (!options_menu.mode) {
            int old = options_menu.selection;
            if (options_menu.input == 1 || options_menu.input == 5) {
                ++options_menu.selection;
                if (options_menu.selection > 6) options_menu.selection = 0;
            }
            if (options_menu.input == 6) {
                --options_menu.selection;
                if (options_menu.selection < 0) options_menu.selection = 6;
            }
            if (options_menu.selection == option_get_language()) options_menu.flags &= ~4;
            else options_menu.flags |= 4;
            if (old != options_menu.selection) {
                sound_se_play(10004, 1.0f, 0.0f);
                options_menu.next_mode = 2;
            }
        } else {
            message_load_file_for_language(6, options_menu.selection);
            file_server_wait_request(0, 1);
            options_menu.next_mode = 0;
            mode_stack_push();
            mode_stack_set(0);
            mode_stack_pop();
        }
    }
    active = options_get_row_style(2);
    options_draw_label(label, 2, 4, active);
    options_draw_label(53, 2, 3, active);
}

void options_update_subtitles(void)
{
    extern struct { signed char selected_row, next_row, editing, next_mode, input; signed char options[3], screen_x, screen_y, values[23], level, selection, mode, brightness; signed char work[19]; unsigned flags; } options_menu;
    int option, selected;
    if(options_menu.selected_row==3){
        options_draw_label(63,3,5,1);
        if(options_menu.input==1 || options_menu.input==5 || options_menu.input==6){
            sound_se_play(10004, 1.0f, 0.0f);
            options_menu.mode=(options_menu.mode+1)&1;
        }
        if(options_menu.mode==option_get_subtitles()) options_menu.flags&=~8u;
        else options_menu.flags|=8;
    }
    option=26;
    if(options_menu.mode==1) option=25;
    selected=options_get_row_style(3);
    options_draw_label(option,3,4,selected);
    options_draw_label(62,3,3,selected);
}

void options_update_brightness(void)
{
    /* Provisional menu state and callback types. */ extern struct { signed char selected_row, next_row, editing, next_mode, input; signed char options[3], screen_x, screen_y, values[23], level, selection, mode, brightness; signed char work[19]; unsigned flags; } options_menu;
    extern void options_draw_brightness_pattern(void *unused1);
    extern void options_draw_arrows(void *);
    if (options_menu.selected_row == 4) {
        if (!options_menu.editing) {
            options_draw_label(65, 4, 5, 1);
            if (options_menu.input == 1) {
                sound_se_play(10002, 1.0f, 0.0f);
                options_menu.next_mode = 1;
            }
        } else {
            if (options_menu.input == 2) {
                options_menu.next_mode = 0;
                if (options_menu.brightness == option_get_brightness()) options_menu.flags &= ~16;
                else options_menu.flags |= 16;
            }
            if (options_menu.input == 5 && options_menu.brightness < 7) {
                sound_se_play(10004, 1.0f, 0.62831855f);
                ++options_menu.brightness;
                screen_set_brightness(options_menu.brightness);
            }
            if (options_menu.input == 6 && 0 < options_menu.brightness) {
                sound_se_play(10004, 1.0f, -0.62831855f);
                --options_menu.brightness;
                screen_set_brightness(options_menu.brightness);
            }
            deferred_callback_add(options_draw_brightness_pattern, 0, 1);
            options_setting_arrows.x = 67;
            options_setting_arrows.y = -1136;
            options_setting_arrows.right = options_menu.brightness != 7;
            options_setting_arrows.left = options_menu.brightness != 0;
            deferred_callback_add(options_draw_arrows, &options_setting_arrows, 1);
            options_draw_label(66, 4, 5, 1);
            message_format_to_slot(0, options_brightness_format, options_menu.brightness);
            options_draw_label(67, 4, 2, 1);
            global_flag_set(3);
        }
    }
    options_draw_label(64, 4, 2, options_get_row_style(4));
}

void options_update_vibration(void)
{
    extern Menu options_menu;
    int label, selected;
    if (options_menu.selected_row == 6) {
        options_draw_label(73, 6, 5, 1);
        if (options_menu.input == 1 || options_menu.input == 5) {
            sound_se_play(10004, 1.0f, 0.0f);
            ++options_menu.value;
            if (options_menu.value > 3) options_menu.value = 0;
        }
        if (options_menu.input == 6) {
            sound_se_play(10004, 1.0f, 0.0f);
            --options_menu.value;
            if (options_menu.value < 0) options_menu.value = 3;
        }
        if (options_menu.value == option_get_vibration()) options_menu.flags &= ~64u;
        else options_menu.flags |= 64;
    }
    switch (options_menu.value) {
    default: label = 26; break;
    case 1: label = 74; break;
    case 2: label = 30; break;
    case 3: label = 75; break;
    }
    selected = options_get_row_style(6);
    options_draw_label(label, 6, 4, selected);
    options_draw_label(72, 6, 3, selected);
}

void options_update_sound_mode(void)
{
    extern struct { signed char selected_row, next_row, editing, next_mode, input; signed char options[3], screen_x, screen_y, values[23], level, selection, mode, brightness; signed char workBefore[2], value, workAfter[16]; unsigned flags; } options_menu;
    int option, selected;
    if(options_menu.selected_row==7){
        options_draw_label(77,7,5,1);
        if(options_menu.input==1 || options_menu.input==5 || options_menu.input==6){
            sound_se_play(10004, 1.0f, 0.0f);
            if(options_menu.value==0) {
                options_menu.value=2;
                sound_set_mono(1);
            } else {
                options_menu.value=0;
                sound_set_mono(0);
            }
        }
        if(options_menu.value==option_get_sound_mode()) options_menu.flags&=~128u;
        else options_menu.flags|=128;
    }
    if (options_menu.value == 0) {
        option = 78;
    } else {
        option = 79;
    }
    selected = options_get_row_style(7);
    options_draw_label(option,7,4,selected);
    options_draw_label(76,7,3,selected);
}

void options_update_bgm_volume(void)
{
    extern struct { signed char selected_row, next_row, editing, next_mode, input; signed char options[3], screen_x, screen_y, values[23], level, selection, mode, brightness; signed char workBefore[3], value, workAfter[15]; unsigned flags; } options_menu;
    int selected;
    if(options_menu.selected_row==8){
        options_draw_label(81,8,5,1);
        if(options_menu.input==5 && options_menu.value<15){
            sound_se_play(10006, 1.0f, 0.0f);
            ++options_menu.value;
            sound_set_bgm_volume((float)options_menu.value/15.0f);
        }
        if(options_menu.input==6 && options_menu.value>0){
            sound_se_play(10006, 1.0f, 0.0f);
            --options_menu.value;
            sound_set_bgm_volume((float)options_menu.value/15.0f);
        }
        if(options_menu.value==option_get_bgm_volume()) options_menu.flags&=~256u;
        else options_menu.flags|=256;
    }
    selected=options_get_row_style(8);
    options_draw_label(80,8,3,selected);
    options_bgm_volume_bar[1]=(unsigned char)selected;
    options_bgm_volume_bar[0]=8;
    deferred_callback_add(options_draw_volume_bar,options_bgm_volume_bar,1);
}

void options_update_se_volume(void)
{
    extern struct { signed char selected_row, next_row, editing, next_mode, input; signed char options[3], screen_x, screen_y, values[23], level, selection, mode, brightness; signed char workBefore[4], value, workAfter[14]; unsigned flags; } options_menu;
    int selected;
    if(options_menu.selected_row==9){
        options_draw_label(83,9,5,1);
        if(options_menu.input==5 && options_menu.value<15){
            sound_se_play(10006, 1.0f, 0.0f);
            ++options_menu.value;
            sound_set_se_volume((float)options_menu.value/15.0f);
        }
        if(options_menu.input==6 && options_menu.value>0){
            sound_se_play(10006, 1.0f, 0.0f);
            --options_menu.value;
            sound_set_se_volume((float)options_menu.value/15.0f);
        }
        if(options_menu.value==option_get_se_volume()) options_menu.flags&=~512u;
        else options_menu.flags|=512;
    }
    selected=options_get_row_style(9);
    options_draw_label(82,9,3,selected);
    options_se_volume_bar[1]=(unsigned char)selected;
    options_se_volume_bar[0]=9;
    deferred_callback_add(options_draw_volume_bar,options_se_volume_bar,1);
}

void options_update_control_type(void)
{
    extern struct { signed char selected_row, next_row, editing, next_mode, input; signed char options[3], screen_x, screen_y, values[23], level, selection, mode, brightness; signed char workBefore[5], control_type_setting, workAfter[13]; unsigned flags; } options_menu;
    int option, selected;
    if(options_menu.selected_row==10){
        options_draw_label(85,10,5,1);
        if(options_menu.input==1 || options_menu.input==5 || options_menu.input==6){
            sound_se_play(10004, 1.0f, 0.0f);
            options_menu.control_type_setting=(options_menu.control_type_setting+1)&1;
        }
        if(options_menu.control_type_setting==option_get_control_type()) options_menu.flags&=~1024u;
        else options_menu.flags|=1024;
    }
    if (options_menu.control_type_setting == 0) {
        option = 86;
    } else {
        option = 87;
    }
    selected=options_get_row_style(10);
    options_draw_label(option,10,4,selected);
    options_draw_label(84,10,3,selected);
}

void options_update_walk_run_control(void)
{
    extern struct { signed char selected_row, next_row, editing, next_mode, input; signed char options[3], screen_x, screen_y, values[23], level, selection, mode, brightness; signed char workBefore[9], value, workAfter[9]; unsigned flags; } options_menu;
    int option, selected;
    if(options_menu.selected_row==14){
        options_draw_label(97,14,5,1);
        if(options_menu.input==1 || options_menu.input==5 || options_menu.input==6){
            sound_se_play(10004, 1.0f, 0.0f);
            options_menu.value=(options_menu.value+1)&1;
        }
        if(options_menu.value==option_get_walk_run_control()) options_menu.flags&=~16384u;
        else options_menu.flags|=16384;
    }
    if (options_menu.value == 0) {
        option = 30;
    } else {
        option = 98;
    }
    selected=options_get_row_style(14);
    options_draw_label(option,14,4,selected);
    options_draw_label(96,14,3,selected);
}

void options_update_map_zoom(void)
{
    extern struct { signed char selected_row, next_row, editing, next_mode, input; signed char options[3], screen_x, screen_y, values[23], level, selection, mode, brightness; signed char workBefore[10], value, workAfter[8]; unsigned flags; } options_menu;
    int option, selected;
    if(options_menu.selected_row==15){
        options_draw_label(100,15,5,1);
        if(options_menu.input==1 || options_menu.input==5 || options_menu.input==6){
            sound_se_play(10004, 1.0f, 0.0f);
            options_menu.value=(options_menu.value+1)&1;
        }
        if(options_menu.value==option_get_map_zoom()) options_menu.flags&=~32768u;
        else options_menu.flags|=32768;
    }
    if (options_menu.value == 0) {
        option = 101;
    } else {
        option = 102;
    }
    selected=options_get_row_style(15);
    options_draw_label(option,15,4,selected);
    options_draw_label(99,15,3,selected);
}

void options_update_noise_effect(void)
{
    extern struct { signed char selected_row, next_row, editing, next_mode, input; signed char options[3], screen_x, screen_y, values[23], level, selection, mode, brightness; signed char workBefore[11], value, workAfter[7]; unsigned flags; } options_menu;
    int option, selected;
    if(options_menu.selected_row==16){
        options_draw_label(104,16,5,1);
        if(options_menu.input==1 || options_menu.input==5 || options_menu.input==6){
            sound_se_play(10004, 1.0f, 0.0f);
            options_menu.value=(options_menu.value+1)&1;
        }
        if(options_menu.value==option_get_noise_effect()) options_menu.flags&=~65536u;
        else options_menu.flags|=65536;
    }
    option=26;
    if(options_menu.value==1) option=25;
    selected=options_get_row_style(16);
    options_draw_label(option,16,4,selected);
    options_draw_label(103,16,3,selected);
}

void options_update_display_mode(void)
{
    extern struct { signed char selected_row, next_row, editing, next_mode, input; signed char options[3], screen_x, screen_y, values[23], level, selection, mode, brightness; signed char workBefore[12], value, workAfter[6]; unsigned flags; } options_menu;
    extern unsigned char option_get_display_mode(void);
    int option, selected;
    if(options_menu.selected_row==17){
        options_draw_label(118,17,5,1);
        if(options_menu.input==1 || options_menu.input==5 || options_menu.input==6){
            sound_se_play(10004, 1.0f, 0.0f);
            options_menu.value=(options_menu.value+1)&1;
            if(options_menu.value!=0) screen_output_set_point_filter();
            else screen_output_clear_point_filter();
        }
        if(options_menu.value==option_get_display_mode()) options_menu.flags&=~131072u;
        else options_menu.flags|=131072;
    }
    if (options_menu.value == 0) {
        option = 30;
    } else {
        option = 119;
    }
    selected = options_get_row_style(17);
    options_draw_label(option,17,4,selected);
    options_draw_label(117,17,3,selected);
}

void options_update_bullet_adjust(void)
{
    extern struct { signed char selected_row, next_row, editing, next_mode, input; signed char options[3], screen_x, screen_y, values[23], level, selection, mode, brightness; signed char workBefore[13], value, workAfter[5]; unsigned flags; } options_menu;
    extern unsigned char game_data_get_clear_count(void);
    int selected, value;
    if(options_menu.selected_row==18){
        options_draw_label(106,18,5,1);
        if(options_menu.input==5 && (value=options_menu.value)<5 && value<game_data_get_clear_count()+1){
            sound_se_play(10004, 1.0f, 0.0f);
            ++options_menu.value;
        }
        if(options_menu.input==6 && options_menu.value>1){
            sound_se_play(10004, 1.0f, 0.0f);
            --options_menu.value;
        }
        if(options_menu.value==option_get_bullet_adjust()) options_menu.flags&=~0x40000u;
        else options_menu.flags|=0x40000;
    }
    selected=options_get_row_style(18);
    message_format_to_slot(0, options_bullet_adjust_format, options_menu.value);
    options_draw_label(107,18,4,selected);
    options_draw_label(105,18,3,selected);
}

void options_update_life_display(void)
{
    extern struct { signed char selected_row, next_row, editing, next_mode, input; signed char options[3], screen_x, screen_y, values[23], level, selection, mode, brightness; signed char workBefore[14], value, workAfter[4]; unsigned flags; } options_menu;
    int option, selected;
    if(options_menu.selected_row==19){
        options_draw_label(114,19,5,1);
        if(options_menu.input==1 || options_menu.input==5 || options_menu.input==6){
            sound_se_play(10004, 1.0f, 0.0f);
            options_menu.value=(options_menu.value+1)&1;
        }
        if(options_menu.value==option_get_life_display()) options_menu.flags&=~524288u;
        else options_menu.flags|=524288;
    }
    option=26;
    if(options_menu.value==1) option=25;
    selected=options_get_row_style(19);
    options_draw_label(option,19,4,selected);
    options_draw_label(113,19,3,selected);
}

void options_update_beginner_mode(void)
{
    extern struct { signed char selected_row, next_row, editing, next_mode, input; signed char options[3], screen_x, screen_y, values[23], level, selection, mode, brightness; signed char workBefore[15], value, workAfter[3]; unsigned flags; } options_menu;
    int option, selected;
    if(options_menu.selected_row==20){
        options_draw_label(116,20,5,1);
        if(options_menu.input==1 || options_menu.input==5 || options_menu.input==6){
            sound_se_play(10004, 1.0f, 0.0f);
            options_menu.value=(options_menu.value+1)&1;
        }
        if(options_menu.value==game_data_is_beginner_mode()) options_menu.flags&=~1048576u;
        else options_menu.flags|=1048576;
    }
    option=26;
    if(options_menu.value==1) option=25;
    selected=options_get_row_style(20);
    options_draw_label(option,20,4,selected);
    options_draw_label(115,20,3,selected);
}

void options_apply_values(int apply)
{
    /* Provisional menu state and callback types. */ extern struct { signed char selected_row, next_row, mode, next_mode, input, return_target, is_apply_selected, grid_color_set, screen_x, screen_y; signed char rows_enabled[22], row_settings[22]; unsigned flags; } options_menu;
    if (apply) {
        if (((options_menu.flags >> 1) & 1) ||
            ((options_menu.flags >> 2) & 1) ||
            ((options_menu.flags >> 3) & 1) ||
            ((options_menu.flags >> 4) & 1) ||
            ((options_menu.flags >> 5) & 1) ||
            ((options_menu.flags >> 6) & 1) ||
            ((options_menu.flags >> 7) & 1) ||
            ((options_menu.flags >> 8) & 1) ||
            ((options_menu.flags >> 9) & 1) ||
            ((options_menu.flags >> 10) & 1) ||
            ((options_menu.flags >> 12) & 1) ||
            ((options_menu.flags >> 13) & 1) ||
            ((options_menu.flags >> 14) & 1) ||
            ((options_menu.flags >> 15) & 1) ||
            ((options_menu.flags >> 16) & 1) ||
            ((options_menu.flags >> 17) & 1))
            global_flag_set(14);
        option_set_button_config(options_menu.row_settings[1]);
        option_set_language(options_menu.row_settings[2]);
        option_set_subtitles(options_menu.row_settings[3]);
        option_set_brightness(options_menu.row_settings[4]);
        option_set_screen_position(options_menu.screen_x, options_menu.screen_y);
        option_set_vibration(options_menu.row_settings[6]);
        option_set_sound_mode(options_menu.row_settings[7]);
        option_set_bgm_volume(options_menu.row_settings[8]);
        option_set_se_volume(options_menu.row_settings[9]);
        option_set_control_type(options_menu.row_settings[10]);
        option_set_blood_color(options_menu.row_settings[12]);
        option_set_blood_volume(options_menu.row_settings[13]);
        option_set_walk_run_control(options_menu.row_settings[14]);
        option_set_map_zoom(options_menu.row_settings[15]);
        option_set_noise_effect(options_menu.row_settings[16]);
        option_set_display_mode(options_menu.row_settings[17]);
        option_set_bullet_adjust(options_menu.row_settings[18]);
        option_set_life_display(options_menu.row_settings[19]);
        option_set_beginner_mode(options_menu.row_settings[20]);
    } else {
        pad_config_set_layout(option_get_button_config());
        screen_set_brightness(option_get_brightness());
        gs_display_set_screen_position(option_get_screen_x(), option_get_screen_y());
        sound_set_mono(option_get_sound_mode() == 2);
        sound_set_bgm_volume((int)option_get_bgm_volume() / 15.0f);
        sound_set_se_volume((int)option_get_se_volume() / 15.0f);
        if (option_get_display_mode()) screen_output_set_point_filter();
        else screen_output_clear_point_filter();
    }
}

void options_read_input(void) {
    extern struct { signed char selected_row, next_row, mode, next_mode, input; signed char options[3], screen_x, screen_y, enabled[46]; unsigned flags[2]; } options_menu;
    int i;
    for (i = 0; options_input_table[i].key; i++) {
        if (options_input_table[i].held) {
            if (pad_config_is_action_repeated(options_input_table[i].button)) break;
        } else {
            if (pad_config_is_action_pressed(options_input_table[i].button)) break;
        }
    }
    options_menu.input = options_input_table[i].key;
}

void options_move_cursor_down(void)
{
    extern struct { signed char selected_row, next_row, mode, next_mode, input; signed char options[3], screen_x, screen_y, enabled[46]; unsigned flags[2]; } options_menu;
    int row=options_menu.selected_row;
    do {
        ++row;
        if (row < 13) {
            if (row > 11) row = 1;
        } else if (row > 21) row = 12;
    } while (!options_menu.enabled[row]);
    options_menu.next_row = row;
    if (options_menu.selected_row != options_menu.next_row)
        sound_se_play(10000, 1.0f, 0.0f);
}

void options_switch_page(void)
{
    extern struct { signed char selected_row, next_row, mode, next_mode, input; signed char options[3], screen_x, screen_y, enabled[46]; unsigned flags[2]; } options_menu;
    int row = options_menu.selected_row - 11;
    if (options_menu.selected_row < 12) {
        row = options_menu.selected_row + 11;
        if (row > 21) row = 21;
    }
    for (;;) {
        if (options_menu.enabled[row]) break;
        ++row;
        if (row < 13) {
            if (row > 11) row = 1;
        } else if (row > 21) row = 12;
    }
    options_menu.next_row = row;
    if (options_menu.selected_row != options_menu.next_row)
        sound_se_play(10000, 1.0f, 0.0f);
}

int options_get_row_style(int row) {
    extern struct { signed char selected_row, next_row, mode, next_mode, input; signed char options[3], screen_x, screen_y, enabled[46]; unsigned flags[2]; } options_menu;
    if (options_menu.mode == 1 || (row < 12 && options_menu.selected_row > 11) || (row > 11 && options_menu.selected_row < 12))
        return 0;
    if (options_menu.selected_row == row)
        return 5;
    if (options_menu_rows_enabled[row] == 0) {
        if (row > 11) return 0;
        return 2;
    }
    if ((options_menu_changed_rows[row >> 5] >> (row & 31)) & 1)
        return 3;
    return 1;
}

void options_draw_volume_bar(const Indicator *indicator)
{
    int style;
    int x0, left, x1, right, n, i;

    style = indicator->style;
    if (style == 0)
        return;

    n = options_menu_row_settings[indicator->column];
    left = indicator->column * 25 - 0xb1;
    right = left + 0x10;
    x0 = 8;
    x1 = 14;

    if ((signed char)style == 5) {
        for (i = 0; i <= n; i++)
            options_draw_bar_segment(i * 10 + 10, left + 2, i * 10 + 16, right + 2, 6);
    }
    for (i = n + 1; i <= 15; i++) {
        int offset = i * 10;
        options_draw_bar_segment(offset + 8, left, offset + 14, right, 2);
    }

    if (indicator->style == 5) {
        x0 -= 2;
        left -= 2;
        x1 -= 2;
        right -= 2;
    }
    for (i = 0; i <= n; i++)
        options_draw_bar_segment(x0 + i * 10, left, x1 + i * 10, right, indicator->style);
}

void options_draw_bar_segment(int a0, int a1, int a2, int a3, int t0) {
    extern Color options_shadow_color;
    extern Color options_style_colors[];
    Spr s;
    int layer;
    int c, channel;
    const unsigned char *green, *blue;
    memory_clear(&s, 0x44);
    /* Sprite fields and layer semantics inferred. */
    layer = 6;
    switch (t0) { case 6:
        layer = 3; break;
    }
    s.f2f = options_shadow_color.a;
    s.f30 = 0;
    s.f31 = 1;
    s.f32 = 0;
    s.f33 = 1;
    s.f34 = 0x80;
    s.flags |= 0x20;
    c = sh3_int_min(options_shadow_color.r << 1, 255);
    s.f2c = (unsigned char)c;
    c = sh3_int_min(options_shadow_color.g << 1, 255);
    s.f2d = (unsigned char)c;
    c = sh3_int_min(options_shadow_color.b << 1, 255);
    s.f2e = (unsigned char)c;
    s.flags |= 0x10;
    s.f0c = (short)((a0 - 1) << 4);
    s.y0 = (short)((a1 - 1) << 4);
    s.f10 = (short)((a2 + 1) << 4);
    s.y1 = (short)((a3 + 1) << 4);
    s.flags |= 2;
    s.type = (short)(layer - 1);
    picture_draw(&s);

    s.f2f = options_style_colors[t0].a;
    s.f30 = 0;
    s.f31 = 1;
    s.f32 = 0;
    s.f33 = 1;
    s.f34 = 0x80;
    s.flags |= 0x20;
    c = sh3_int_min(options_style_colors[t0].r << 1, 255);
    green = &options_style_colors[0].g;
    s.f2c = (unsigned char)c;
    channel = green[t0 * sizeof(Color)] << 1;
    c = sh3_int_min(channel, 255);
    blue = &options_style_colors[0].b;
    s.f2d = (unsigned char)c;
    channel = blue[t0 * sizeof(Color)] << 1;
    c = sh3_int_min(channel, 255);
    s.f2e = (unsigned char)c;
    s.flags |= 0x10;
    s.f0c = (short)(a0 << 4);
    s.y0 = (short)(a1 << 4);
    s.f10 = (short)(a2 << 4);
    s.y1 = (short)(a3 << 4);
    s.flags |= 2;
    s.type = (short)layer;
    picture_draw(&s);
}

void options_draw_brightness_pattern(void *unused1)
{
    Spr draw;
    memory_clear(&draw, sizeof(draw));
    draw.f2c = 0;
    draw.f2d = 0;
    draw.f2e = 0;
    draw.flags |= 0x10;
    draw.type = 0;
    picture_draw(&draw);

    draw.type = 1;
    draw.f2c = 12;
    draw.f2d = 12;
    draw.f2e = 12;
    draw.flags |= 0x10;
    {
        int line = -3;
        int x = -144;
        do {
            draw.f0c = (x - 2) * 16;
            draw.y0 = -0x200;
            draw.f10 = (x + 2) * 16;
            draw.y1 = 0x600;
            draw.flags |= 2;
            picture_draw(&draw);
            ++line;
            x += 48;
        } while (line <= 3);
    }
}

void options_draw_position_grid(void)
{
    Draw_2f2380 d;
    int i, palette = 4 * options_menu_grid_color_set;
    memory_clear(&d, sizeof(d));
    COLOR_2f2380(0);
    d.type = 0;
    picture_draw(&d);
    memory_clear(&d, sizeof(d));
    d.flags |= 512;
    COLOR_2f2380(1);
    d.type = 1;
    for (i = -11; i <= 11; ++i) BOX(i * 24, -256, i * 24, 256);
    for (i = -8; i <= 8; ++i) BOX(-256, i * 32, 256, i * 32);
    memory_clear(&d, sizeof(d));
    COLOR_2f2380(2);
    d.a = options_position_grid_colors[palette + 2][3];
    d.blend[0] = 0;
    d.blend[1] = 1;
    d.blend[3] = 1;
    d.blend[2] = 0;
    d.blend[4] = 128;
    d.flags |= 32;
    d.type = 3;
    BOX(-108, -32, 108, 32);
    memory_clear(&d, sizeof(d));
    COLOR_2f2380(3);
    d.type = 4;
    BOX(-108, -33, 108, -31);
    BOX(107, -32, 109, 32);
    BOX(108, 31, -108, 33);
    BOX(-109, 32, -107, -32);
    BOX(-1, -256, 1, -32);
    BOX(-1, 32, 1, 256);
    BOX(-256, -1, -108, 1);
    BOX(108, -1, 256, 1);
}

void options_draw_arrows(Arrows *arrows)
{
    Shape shape;
    int points[3][2];
    int i,j,c;
    float phase = options_arrow_pulse_seconds + frame_get_seconds();
    options_arrow_pulse_seconds = phase;
    if (phase > 2.0f) options_arrow_pulse_seconds = phase - 2.0f;
    c = (int)(48.0f * math_sin(3.1415927f * (2.0f * (options_arrow_pulse_seconds / 2.0f))));
    memory_clear(&shape,sizeof(shape));
    shape.g = c+144;
    shape.r = 64;
    shape.b = 64;
    shape.flags |= 0x10;
    shape.kind = 2;
    shape.flags |= 0x200;
    points[0][0] = points[1][0] = (message_get_width(arrows->width)/2 + 16)<<4;
    points[2][0] = points[0][0]+384;
    points[0][1] = arrows->y-192;
    points[1][1] = arrows->y+192;
    points[2][1] = arrows->y;
    if (arrows->right) {
        for (i=0;i<3;i++) {
            for (j=-16;j<=16;j+=16) {
                shape.x0 = j+points[i][0];
                shape.y0 = points[i][1];
                shape.x1 = j+points[(i+1)%3][0];
                shape.y1 = points[(i+1)%3][1];
                shape.flags |= 2;
                picture_draw(&shape);
            }
        }
    }
    if (arrows->left) {
        for (i=0;i<3;i++) {
            for (j=-16;j<=16;j+=16) {
                shape.x0 = j-points[i][0];
                shape.y0 = points[i][1];
                shape.x1 = j-points[(i+1)%3][0];
                shape.y1 = points[(i+1)%3][1];
                shape.flags |= 2;
                picture_draw(&shape);
            }
        }
    }
}
