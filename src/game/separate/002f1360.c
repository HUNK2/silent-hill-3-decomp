/* SH3_CONTEXT 0x002ef850 */
/* Provisional menu state and callback types. */
extern struct {
    signed char active, state, editing, timer, key;
    signed char options[3], x, y, values[23], level, selection, mode, brightness;
    signed char work[19];
    unsigned flags;
} options_menu;
extern void options_draw_label(int, int, int, int);
extern int options_get_row_style(int);
extern void sound_se_play(int, float, float);
extern void deferred_callback_add(void (*)(void *), void *, int);
extern void message_format_to_slot(int, char *, int);
extern unsigned char option_get_brightness(void);
extern void screen_set_brightness(int);
extern void options_draw_brightness_pattern(void *), options_draw_arrows(void *);
extern char options_brightness_format[];
extern void global_flag_set(int);
extern struct {
    short x, y;
    signed char right, left;
} options_setting_arrows;

void options_update_brightness(void)
{
    if (options_menu.active == 4) {
        if (!options_menu.editing) {
            options_draw_label(65, 4, 5, 1);
            if (options_menu.key == 1) {
                sound_se_play(10002, 1.0f, 0.0f);
                options_menu.timer = 1;
            }
        } else {
            if (options_menu.key == 2) {
                options_menu.timer = 0;
                if (options_menu.brightness == option_get_brightness()) options_menu.flags &= ~16;
                else options_menu.flags |= 16;
            }
            if (options_menu.key == 5 && options_menu.brightness < 7) {
                sound_se_play(10004, 1.0f, 0.62831855f);
                ++options_menu.brightness;
                screen_set_brightness(options_menu.brightness);
            }
            if (options_menu.key == 6 && 0 < options_menu.brightness) {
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


extern void options_draw_label(int,int,int,int), sound_se_play(int,float,float);
extern int options_get_row_style(int);
extern unsigned char option_get_subtitles(void);
extern void options_apply_values(int);
void options_update_apply_prompt(void)
{
    int yes, no;
    if(options_menu.editing==3) {
        if(options_menu.flags==0) {
            options_menu.timer=4;
        } else {
            options_draw_label(108,0,5,1);
            yes = options_menu.options[1] != 0 ? 5 : 1;
            options_draw_label(19,0,6,yes);
            no = options_menu.options[1] != 0 ? 1 : 5;
            options_draw_label(20,0,7,no);
            if(options_menu.key==1){
                sound_se_play(10002,1.0f,0.0f);
                options_apply_values(options_menu.options[1]);
                options_menu.timer=4;
            }
            if(options_menu.key==2){
                { int soundId = 10003; float gain = 1.0f; float pan; sound_se_play(soundId, gain, (pan = 0.0f)); }
                options_menu.timer=0;
            }
            if(options_menu.key==5 || options_menu.key==6){
                sound_se_play(10000,1.0f,0.0f);
                options_menu.options[1]=(options_menu.options[1]+1)&1;
            }
        }
    }
}
