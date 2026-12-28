/* SH3_CONTEXT 0x002ef720 */
/* Verified nearby menu context affects scheduling. Original grouping uncertain. */
extern struct {
    signed char active, state, editing, timer, key;
    signed char options[3], x, y, values[23], level, selection, mode, brightness;
    signed char work[19];
    unsigned flags;
} options_menu;
extern void options_draw_label(int,int,int,int), sound_se_play(int,float,float);
extern int options_get_row_style(int);
extern unsigned char option_get_subtitles(void);
void options_update_subtitles(void)
{
    int option, selected;
    if(options_menu.active==3){
        options_draw_label(63,3,5,1);
        if(options_menu.key==1 || options_menu.key==5 || options_menu.key==6){
            sound_se_play(10004,1.0f,0.0f);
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

/* Provisional menu state and callback types. */

extern void options_draw_label(int, int, int, int);
extern int options_get_row_style(int);
extern void sound_se_play(int, float, float);
extern void deferred_callback_add(void (*)(void *), void *, int);
extern void message_format_to_slot(int, char *, int);
extern signed char option_get_screen_x(void), option_get_screen_y(void);
extern void gs_display_set_screen_position(int, int);
extern void options_draw_position_grid(void *);
extern char options_screen_position_format_text[];

void options_update_screen_position(void)
{
    if (options_menu.active == 5) {
        if (!options_menu.editing) {
            options_draw_label(70, 5, 5, 1);
            if (options_menu.key == 1) {
                sound_se_play(10002, 1.0f, 0.0f);
                options_menu.timer = 1;
            }
        } else {
            if (options_menu.key == 1)
                options_menu.options[2] = (options_menu.options[2] + 1) & 1;
            if (options_menu.key == 2) {
                signed char x, y;
                options_menu.timer = 0;
                x = option_get_screen_x();
                y = option_get_screen_y();
                if (x == options_menu.x && y == options_menu.y)
                    options_menu.flags &= ~32;
                else options_menu.flags |= 32;
            }
            if (options_menu.key == 3 && options_menu.y > -16) {
                sound_se_play(10004, 1.0f, 0.0f);
                --options_menu.y;
            }
            if (options_menu.key == 4 && options_menu.y < 16) {
                sound_se_play(10004, 1.0f, 0.0f);
                ++options_menu.y;
            }
            if (options_menu.key == 5 && options_menu.x < 16) {
                sound_se_play(10004, 1.0f, 0.0f);
                ++options_menu.x;
            }
            if (options_menu.key == 6 && options_menu.x > -16) {
                sound_se_play(10004, 1.0f, 0.0f);
                --options_menu.x;
            }
            gs_display_set_screen_position(options_menu.x, options_menu.y);
            deferred_callback_add(options_draw_position_grid, 0, 1);
            message_format_to_slot(0, options_screen_position_format_text, options_menu.x);
            message_format_to_slot(1, options_screen_position_format_text, options_menu.y);
            options_draw_label(71, 5, 8, 1);
        }
    }
    options_draw_label(69, 5, 2, options_get_row_style(5));
}
