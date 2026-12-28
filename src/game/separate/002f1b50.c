/* SH3_CONTEXT 0x002f05e0 */
extern struct {
    signed char active, state, editing, timer, key;
    signed char options[3], x, y, values[23], level, selection, mode, brightness;
    signed char workBefore[5], value, workAfter[13];
    unsigned flags;
} options_menu;
extern void options_draw_label(int,int,int,int), sound_se_play(int,float,float);
extern int options_get_row_style(int);

void options_update_exit(void)
{
    int tab, selected;
    if(options_menu.active<12) tab=11;
    else tab=21;
    if(options_menu.active==tab && options_menu.editing==0){
        options_draw_label(89,tab,5,1);
        if(options_menu.key==1){
            sound_se_play(10002,1.0f,0.0f);
            options_menu.timer=3;
        }
    }
    selected=options_get_row_style(tab);
    options_draw_label(88,tab,2,selected);
}

extern void sound_se_play(int,float,float);
void options_move_cursor_up(void)
{
    int row=options_menu.active;
    do {
        --row;
        if (row < 11) {
            if (row < 1) row = 11;
        } else if (row < 12) row = 21;
    } while (!options_menu.values[row]);
    options_menu.state = row;
    if (options_menu.active != options_menu.state)
        sound_se_play(10000, 1.0f, 0.0f);
}
