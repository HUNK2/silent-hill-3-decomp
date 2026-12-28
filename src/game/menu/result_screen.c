/* menu/result_screen: 0x003139c0 to 0x00316980. The grouping is well supported. */

#include "sprite.h"
#include "basic.h"
#include "ps2-helpers/ee-iabs-v1.h"
#include "game/menu/result_screen.h"
#include "game/effect/screen_fade.h"
#include "game/file/file_server_requests.h"
#include "game/graphics/draw_packet_list.h"
#include "game/graphics/picture_2d.h"
#include "game/main/frame_time.h"
#include "game/main/mode_stack.h"
#include "game/main/result_statistics.h"
#include "game/menu/message_file.h"
#include "game/menu/message_text.h"
#include "game/save/game_data.h"
#include "game/save/save_data.h"
#include "game/save/save_menu.h"
#include "game/sound/sd_sound_control.h"
#include "game/sound/stage_sound_control.h"

typedef struct Menu Menu;

/* Triangle coordinates use 12.4 fixed point. The final word is unused here. */
typedef struct { int x, y, z, w; } Point;
typedef struct { int r, g, b, a; } Color;
/* --div-check from the guarded grid height divisions. Colors and UI layout inferred. */

typedef union { __int128 quad; int v[4]; } QuadView;
/* Inferred menu slots, selectable row order and score limits. */
typedef unsigned char Byte;
typedef struct { Byte enabled; signed char value,maximum; Byte row; } Slot;
struct Menu {
    int next_mode;
    int rank_score;
    short step;
    short top_row;
    int state;
    unsigned char row_count;
    unsigned char pad;
    unsigned char scroll_offset;
    unsigned char shown;
    signed char scroll_direction;
    signed char shows_total;
    unsigned char current_row;
    unsigned char unlock_message_index;
    Slot rows[18];
};
/* A signed adjustment is selected from one of nine two-byte entries. The lookup index is in 0..8. */
typedef struct { signed char values[9][2]; } Table;
typedef struct {
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
} Color_314500;

extern void gs_packet_open(unsigned long long, unsigned long long, unsigned int, unsigned char);
extern int pad_is_action_on(int, int, int);
extern const void *message_convert_text(const char *);
extern void message_set_color(int, int, int, int);
extern void message_format_to_slot(void *, const void *, int);
extern int message_get_width(short);
extern Sprite *picture_get_upload(int);
extern Sprite *picture_get_sprite(int);
extern unsigned char game_data_get_extreme_level(void);
extern int game_data_get_ending(void);
extern unsigned char game_data_get_clear_count(void);
extern void memory_clear(void *, int);
extern void gs_draw_triangle(const Color *, const Point *, const Point *, const Point *, int);
extern void gs_debug_draw_line(int *, int *, int *, int);
extern void gs_draw_rectangle(int *, int *, int *, int);
extern void deferred_callback_add(void *, void *, int);
extern char result_draw_next_arrow_alt[];
extern char result_draw_scroll_bar_alt[];
static int result_get_time_message(int primary, int first, int second);
extern const Color_314500 result_text_color_table[];
extern Color result_next_arrow_color;
extern QuadView result_scroll_bar_line_color;
extern const Table result_row_fade_steps;
extern const char result_top_extreme_level_text[];
extern char result_two_digit_zero_format[];
extern unsigned char result_width_3_number_format[];
extern char result_width_2_number_format[];
extern char result_width_5_number_format[];
extern char result_width_6_number_format[];
extern short result_unlock_message_ids[];
extern short result_unlock_state;
extern float result_next_arrow_blink_seconds;
extern unsigned char result_list_row_count;
extern unsigned char result_list_scroll_offset;
extern signed char result_list_scroll_direction;
extern signed char result_list_current_row;
extern signed char result_unlock_message_index;
extern unsigned char result_list_row_places[][4];
extern unsigned long long *draw_packet_write_cursor;

static int result_get_time_message(int primary, int first, int second)
{
    if (primary) return 43;
    return first ? 44 : 45;
}

void result_draw_next_arrow(void)
{
    Point a, b, c;
    Color color = result_next_arrow_color;
    gs_packet_open(0x1000000000000000ULL, 0xee, -0xff06, 0);
    (draw_packet_write_cursor += 1)[-1] = 0x20806;
    (draw_packet_write_cursor += 1)[-1] = 0x47;
    (draw_packet_write_cursor += 1)[-1] = 0x80000000a4ULL;
    (draw_packet_write_cursor += 1)[-1] = 0x42;
    gs_packet_close();
    c.z = 0xfffe;
    b.z = 0xfffe;
    a.z = 0xfffe;
    a.x = 0x7f00;
    a.y = 0x8900;
    b.x = 0x8000;
    c.x = 0x8100;
    b.y = 0x8a20;
    c.y = 0x8900;
    gs_draw_triangle(&color, &a, &b, &c, 7);
}

#pragma divbyzerocheck on
void result_draw_scroll_bar(void)
{
    QuadView border;
    int color[4], p[4], q[4];
    border = result_scroll_bar_line_color;
    p[2] = q[2] = 0xfffd;
    gs_packet_open(0x1000000000000000ULL, 0xee, 0xffff00fb, 0);
    (draw_packet_write_cursor += 1)[-1] = 0x20806;
    (draw_packet_write_cursor += 1)[-1] = 0x47;
    (draw_packet_write_cursor += 1)[-1] = 0x81;
    (draw_packet_write_cursor += 1)[-1] = 0x42;
    gs_packet_close();
    color[0] = 128;
    color[1] = 128;
    color[2] = 128;
    color[3] = 128;
    p[0] = 0x7210;
    q[0] = 0x7290;
    p[1] = (0x797 + result_list_row_places[result_list_current_row][0] * 149 / result_list_row_count) * 16;
    q[1] = (0x797 + (result_list_row_places[result_list_current_row][0] + 1) * 149 / result_list_row_count) * 16;
    gs_draw_rectangle(color, p, q, 6);
    p[0] = 0x8d70;
    q[0] = 0x8df0;
    gs_draw_rectangle(color, p, q, 6);
    color[0] = 16;
    color[1] = 16;
    color[2] = 16;
    color[3] = 112;
    p[0] = 0x6fc0;
    q[0] = 0x9040;
    p[1] = 0x8640;
    q[1] = 0x8dc0;
    gs_draw_rectangle(color, p, q, 6);
    p[1] = 0x7960;
    q[1] = 0x82c0;
    p[0] = q[0] = 0x7200;
    gs_debug_draw_line(border.v, p, q, 7);
    p[0] = q[0] = 0x72a0;
    gs_debug_draw_line(border.v, p, q, 7);
    p[0] = q[0] = 0x8d60;
    gs_debug_draw_line(border.v, p, q, 7);
    p[0] = q[0] = 0x8e00;
    gs_debug_draw_line(border.v, p, q, 7);
    p[1] = q[1] = 0x7960;
    p[0] = 0x7200;
    q[0] = 0x72a0;
    gs_debug_draw_line(border.v, p, q, 7);
    p[0] = 0x8d60;
    q[0] = 0x8e00;
    gs_debug_draw_line(border.v, p, q, 7);
    p[1] = q[1] = 0x82c0;
    gs_debug_draw_line(border.v, p, q, 7);
    p[0] = 0x7200;
    q[0] = 0x72a0;
    gs_debug_draw_line(border.v, p, q, 7);
    p[0] = 0x7fa0;
    q[0] = 0x8e00;
    p[1] = 0x75c0;
    q[1] = 0x75c0;
    gs_debug_draw_line(border.v, p, q, 7);
    p[1] = 0x7960;
    q[1] = 0x7960;
    gs_debug_draw_line(border.v, p, q, 7);
}
#pragma divbyzerocheck reset

void result_setup_list(void)
{
    extern Menu result_screen_state;
    int row=0,found=0;
    result_screen_state.unlock_message_index=0;
    result_screen_state.state=0;
    result_screen_state.shown=1;
    result_screen_state.step=-1;
    if(result_get_next_mode()==19) game_data_record_clear();
    result_screen_state.row_count=9;
    if(game_data_get_clear_count()>=2){
        result_screen_state.rows[0].row=row;
        result_screen_state.rows[0].enabled=1;
        row++;
        result_screen_state.row_count++;
    }
    result_screen_state.rows[1].row=row++;
    result_screen_state.rows[1].enabled=1;
    result_screen_state.rows[2].row=row++;
    result_screen_state.rows[3].row=row++;
    result_screen_state.rows[2].enabled=1;
    result_screen_state.rows[3].enabled=1;
    result_screen_state.rows[9].enabled=1;
    result_screen_state.rows[10].enabled=1;
    result_screen_state.rows[11].enabled=1;
    result_screen_state.rows[13].enabled=1;
    result_screen_state.rows[14].enabled=1;
    result_screen_state.rows[15].enabled=1;
    if(game_data_get_time(0)>0) {
        result_screen_state.rows[4].enabled=1;
        result_screen_state.rows[4].maximum=2;
        result_screen_state.rows[4].value=result_rate_time_smb();
        result_screen_state.rows[4].row=row++;
        result_screen_state.row_count++;
    }
    if(game_data_get_time(1)>0) {
        result_screen_state.rows[5].enabled=1;
        result_screen_state.rows[5].maximum=2;
        result_screen_state.rows[5].value=result_rate_time_apb();
        result_screen_state.rows[5].row=row++;
        result_screen_state.row_count++;
    }
    if(game_data_get_time(2)>0) {
        result_screen_state.rows[6].enabled=1;
        result_screen_state.rows[6].maximum=2;
        result_screen_state.rows[6].value=result_rate_time_hpb();
        result_screen_state.rows[6].row=row++;
        result_screen_state.row_count++;
    }
    if(game_data_get_time(3)>0) {
        result_screen_state.rows[7].enabled=1;
        result_screen_state.rows[7].maximum=2;
        result_screen_state.rows[7].value=result_rate_time_bhr();
        result_screen_state.rows[7].row=row++;
        result_screen_state.row_count++;
    }
    if(game_data_get_time(4)>0) {
        result_screen_state.rows[8].enabled=1;
        result_screen_state.rows[8].maximum=2;
        result_screen_state.rows[8].value=result_rate_time_shb();
        result_screen_state.rows[8].row=row++;
        result_screen_state.row_count++;
    }
    result_screen_state.rows[9].row=row++;
    result_screen_state.rows[10].row=row++;
    result_screen_state.rows[11].row=row++;
    if(game_data_get_extra_weapon_count()) {
        result_screen_state.rows[12].enabled=1;
        result_screen_state.rows[12].maximum=5;
        result_screen_state.rows[12].value=result_rate_extra_weapons();
        result_screen_state.rows[12].row=row++;
        result_screen_state.row_count++;
    }
    result_screen_state.rows[13].row=row++;
    result_screen_state.rows[14].row=row++;
    result_screen_state.rows[15].row=row++;
    result_screen_state.rows[1].maximum=5;
    result_screen_state.rows[1].value=result_rate_action_level();
    result_screen_state.rows[2].maximum=5;
    result_screen_state.rows[2].value=result_rate_riddle_level();
    result_screen_state.rows[3].maximum=10;
    result_screen_state.rows[3].value=result_rate_play_time();
    result_screen_state.rows[9].maximum=5;
    result_screen_state.rows[9].value=result_rate_clear_number();
    result_screen_state.rows[10].maximum=5;
    result_screen_state.rows[10].value=result_rate_saves();
    result_screen_state.rows[11].maximum=20;
    result_screen_state.rows[11].value=result_rate_items();
    result_screen_state.rows[13].maximum=15;
    result_screen_state.rows[13].value=result_rate_shooting_kills();
    result_screen_state.rows[14].maximum=15;
    result_screen_state.rows[14].value=result_rate_fighting_kills();
    result_screen_state.rows[15].maximum=5;
    result_screen_state.rows[15].value=result_rate_damage();
    if(game_data_is_extra_weapon_used()){
        result_screen_state.rows[16].enabled=1;
        result_screen_state.rows[16].maximum=sh3_iabs(-1);
        result_screen_state.rows[16].value=sh3_iabs((signed char)result_rate_extra_weapon_penalty());
        result_screen_state.rows[16].row=row++;
        result_screen_state.row_count++;
    }
    if(game_data_is_beginner_mode_used()){
        result_screen_state.rows[17].enabled=1;
        result_screen_state.rows[17].maximum=sh3_iabs(-15);
        result_screen_state.rows[17].value=sh3_iabs((signed char)result_rate_beginner_penalty());
        result_screen_state.rows[17].row=row++;
        result_screen_state.row_count++;
    }
    result_screen_state.top_row=0;
    while(found<3){
        int prev=(result_screen_state.top_row+17)%18;
        if(result_screen_state.rows[prev].enabled) found++;
        result_screen_state.top_row=prev;
    }
    result_screen_state.rank_score=result_get_rank_score();
}

int result_get_row_fade(int index, int unused2)
{
    Table t = result_row_fade_steps;
    signed char column;
    if (!result_list_scroll_offset || result_list_scroll_direction == 0) return 0;
    column = result_list_scroll_direction == 1 ? 1 : 0;
    return (signed char)result_list_scroll_offset * t.values[index][column];
}

void result_draw_text(int a0, int a1, int a2, int a3, signed char t0) {
    int a;
    int r, g, b, alpha;

    if (a3 == 10) {
        a = t0 + result_text_color_table[a3].a;
        a = a < 0x80 ? a : 0x80;

        alpha = (unsigned char)a;
        r = (unsigned char)(t0 + result_text_color_table[a3].r);
        g = (unsigned char)(t0 + result_text_color_table[a3].g);
        b = (unsigned char)(t0 + result_text_color_table[a3].b);
        message_set_color(r, g, b, alpha);
        message_draw((void *)((int)message_get_common_file()), (unsigned short)a0, a1 + 3, a2 + 3);
    } else {
        a = t0 + result_text_color_table[a3].a;
        a = a < 0x80 ? a : 0x80;

        alpha = (unsigned char)a;
        r = (unsigned char)(t0 + result_text_color_table[a3].r);
        g = (unsigned char)(t0 + result_text_color_table[a3].g);
        b = (unsigned char)(t0 + result_text_color_table[a3].b);
        message_set_color(r, g, b, alpha);
        message_draw((void *)((int)message_get_common_file()), (unsigned short)a0, a1, a2);
    }
}

void result_draw_ending(int arg0, int arg1, signed char arg2)
{
    int result2;
    int result4;

    result_draw_text(0x21, 0x2e, arg0, arg1, arg2);
    result2 = game_data_get_ending();
    switch (result2) {
    case 1:
        result4 = message_get_width(28);
        result_draw_text(28, (0x1d1 - result4), arg0, arg1, arg2);
        break;
    case 2:
        result4 = message_get_width(0x22);
        result_draw_text(0x22, (0x1d1 - result4), arg0, arg1, arg2);
        break;
    case 3:
        result4 = message_get_width(0x23);
        result_draw_text(0x23, (0x1d1 - result4), arg0, arg1, arg2);
        break;
    }
}

void result_draw_action_level(int arg0, int arg1, signed char arg2)
{
    extern const char result_plain_number_format[];
    int result2;
    int result4;

    result_draw_text(0x19, 0x2e, arg0, arg1, arg2);
    result2 = game_data_get_action_level();
    switch (result2) {
    case 0:
    case 1:
        result4 = message_get_width(0x1b);
        result_draw_text(0x1b, (0x1d1 - result4), arg0, arg1, arg2);
        break;
    case 2:
        result4 = message_get_width(0x1c);
        result_draw_text(0x1c, (0x1d1 - result4), arg0, arg1, arg2);
        break;
    case 3:
        result4 = message_get_width(0x1d);
        result_draw_text(0x1d, (0x1d1 - result4), arg0, arg1, arg2);
        break;
    default:
        result2 = game_data_get_extreme_level();
        if (result2 == 10)
            message_set_slot_text(0, message_convert_text(result_top_extreme_level_text));
        else
            message_format_to_slot(0, result_plain_number_format, result2);
        result4 = message_get_width(0x1e);
        result_draw_text(0x1e, 0x1d1 - result4, arg0, arg1, arg2);
        break;
    }
}

void result_draw_riddle_level(int arg0, int arg1, signed char arg2)
{
    int result2;
    int result4;

    result_draw_text(26, 0x2e, arg0, arg1, arg2);
    result2 = game_data_get_riddle_level();
    switch ((result2 & 0xff)) {
    case 0:
        result4 = message_get_width(27);
        result_draw_text(27, (0x1d1 - result4), arg0, arg1, arg2);
        break;
    case 1:
        result4 = message_get_width(28);
        result_draw_text(28, (0x1d1 - result4), arg0, arg1, arg2);
        break;
    case 2:
    case 3:
        result4 = message_get_width(29);
        result_draw_text(29, (0x1d1 - result4), arg0, arg1, arg2);
        break;
    }
}

void result_draw_play_time(int a, int b, signed char c)
{
    int hours, minutes, seconds;
    result_draw_text(37, 46, a, b, c);
    hours = (int)game_data_get_play_time() / 3600;
    minutes = (int)game_data_get_play_time() / 60 % 60;
    seconds = (int)game_data_get_play_time() % 60;
    if (hours >= 1000) {
        hours = 999;
        seconds = minutes = 59;
    }
    switch (result_get_time_message(hours, minutes, seconds)) {
    case 43:
        message_format_to_slot((void *)2, result_two_digit_zero_format, seconds);
        message_format_to_slot((void *)1, result_two_digit_zero_format, minutes);
        message_format_to_slot(0, result_width_3_number_format, hours);
        result_draw_text(43, 465 - message_get_width(43), a, b, c);
        break;
    case 44:
        message_format_to_slot((void *)2, result_two_digit_zero_format, seconds);
        message_format_to_slot((void *)1, result_width_2_number_format, minutes);
        result_draw_text(44, 465 - message_get_width(44), a, b, c);
        break;
    case 45:
        message_format_to_slot((void *)2, result_width_2_number_format, seconds);
        result_draw_text(45, 465 - message_get_width(45), a, b, c);
        break;
    }
}

void result_draw_boss_time(int *a0, int *a1, int *a2, int a3, int t0, signed char t1) {
    int r;

    if (*a0 > 0) {
        *a0 = 0;
        *a1 = 0x3B;
        *a2 = 0x3B;
    }
    r = result_get_time_message(*a0, *a1, *a2);
    if (r == 0x2d)
        goto setupSingle;
    switch (r) {
    case 0x2c:
        message_format_to_slot((void *)2, result_two_digit_zero_format, *a2);
        message_format_to_slot((void *)1, result_width_2_number_format, *a1);
        result_draw_text(0x2c, 0x1d1 - message_get_width(0x2c), a3, t0, t1);
        goto done;
    default:
        goto done;
    }

setupSingle:
    message_format_to_slot((void *)2, result_width_2_number_format, *a2);
    result_draw_text(0x2d, 0x1d1 - message_get_width(0x2d), a3, t0, t1);
done:
    return;
}

void result_draw_time_smb(int a,int b,signed char c)
{
    int hours=(int)game_data_get_time(0)/3600;
    int minutes=(int)game_data_get_time(0)/60%60;
    int seconds=(int)game_data_get_time(0)%60;
    result_draw_boss_time(&hours,&minutes,&seconds,a,b,c);
    result_draw_text(0x26,0x2e,a,b,c);
}

void result_draw_time_apb(int a,int b,signed char c)
{
    int hours=(int)game_data_get_time(1)/3600;
    int minutes=(int)game_data_get_time(1)/60%60;
    int seconds=(int)game_data_get_time(1)%60;
    result_draw_boss_time(&hours,&minutes,&seconds,a,b,c);
    result_draw_text(0x27,0x2e,a,b,c);
}

void result_draw_time_hpb(int a,int b,signed char c)
{
    int hours=(int)game_data_get_time(2)/3600;
    int minutes=(int)game_data_get_time(2)/60%60;
    int seconds=(int)game_data_get_time(2)%60;
    result_draw_boss_time(&hours,&minutes,&seconds,a,b,c);
    result_draw_text(0x28,0x2e,a,b,c);
}

void result_draw_time_bhr(int a,int b,signed char c)
{
    int hours=(int)game_data_get_time(3)/3600;
    int minutes=(int)game_data_get_time(3)/60%60;
    int seconds=(int)game_data_get_time(3)%60;
    result_draw_boss_time(&hours,&minutes,&seconds,a,b,c);
    result_draw_text(0x29,0x2e,a,b,c);
}

void result_draw_time_shb(int a,int b,signed char c)
{
    int hours=(int)game_data_get_time(4)/3600;
    int minutes=(int)game_data_get_time(4)/60%60;
    int seconds=(int)game_data_get_time(4)%60;
    result_draw_boss_time(&hours,&minutes,&seconds,a,b,c);
    result_draw_text(0x2a,0x2e,a,b,c);
}

void result_draw_clear_number(int arg0,int arg1,signed char arg2)
{
    unsigned char uVar1;
    int iVar2;

    result_draw_text(0x24,0x2e,arg0,arg1,arg2);
    uVar1 = game_data_get_clear_number();
    message_format_to_slot(0, result_width_3_number_format, uVar1);
    iVar2 = message_get_width(0x39);
    result_draw_text(0x39,0x1d1 - iVar2,arg0,arg1,arg2);
}

void result_draw_save_count(int a, int b, signed char c)
{
    int first, second;
    result_draw_text(46, 46, a, b, c);
    first = game_data_get_save_count();
    second = game_data_get_continue_count();
    message_format_to_slot(0, result_width_5_number_format, first + second);
    result_draw_text(57, 465 - message_get_width(57), a, b, c);
}

void result_draw_item_count(int arg0,int arg1,signed char arg2)
{
    unsigned short uVar1;
    int iVar2;

    result_draw_text(0x2f,0x2e,arg0,arg1,arg2);
    uVar1 = game_data_get_item_count();
    message_format_to_slot(0, result_width_3_number_format, uVar1);
    iVar2 = message_get_width(0x39);
    result_draw_text(0x39,0x1d1 - iVar2,arg0,arg1,arg2);
}

void result_draw_extra_weapon_count(int arg0,int arg1,signed char arg2)
{
    extern unsigned char result_plain_number_format[];
    unsigned short uVar1;
    int iVar2;

    result_draw_text(0x30,0x2e,arg0,arg1,arg2);
    uVar1 = game_data_get_extra_weapon_count();
    message_format_to_slot(0, result_plain_number_format, uVar1);
    iVar2 = message_get_width(0x39);
    result_draw_text(0x39,0x1d1 - iVar2,arg0,arg1,arg2);
}

void result_draw_shooting_kills(int arg0,int arg1,signed char arg2)
{
    unsigned short uVar1;
    int iVar2;

    result_draw_text(0x31,0x2e,arg0,arg1,arg2);
    uVar1 = game_data_get_kill_count(1);
    message_format_to_slot(0, result_width_3_number_format, uVar1);
    iVar2 = message_get_width(0x39);
    result_draw_text(0x39,0x1d1 - iVar2,arg0,arg1,arg2);
}

void result_draw_fighting_kills(int arg0,int arg1,signed char arg2)
{
    unsigned short uVar1;
    int iVar2;

    result_draw_text(0x32,0x2e,arg0,arg1,arg2);
    uVar1 = game_data_get_kill_count(2);
    message_format_to_slot(0, result_width_3_number_format, uVar1);
    iVar2 = message_get_width(0x39);
    result_draw_text(0x39,0x1d1 - iVar2,arg0,arg1,arg2);
}

void result_draw_damage(int a0, int a1, signed char a2) {
    float t;
    result_draw_text(0x33, 0x2e, a0, a1, a2);
    t = game_data_get_total_damage();
    if (t >= 1000000.0f) {
        t = 999999.0f;
    }
    message_format_to_slot(0, result_width_6_number_format, (int)t);
    result_draw_text(0x39, 0x1d1 - message_get_width(0x39), a0, a1, a2);
}

void result_draw_weapon_penalty(int arg0,int arg1,signed char arg2)
{
    int iVar1;

    result_draw_text(0x36,0x2e,arg0,arg1,arg2);
    iVar1 = message_get_width(0x37);
    result_draw_text(0x37,0x1d1 - iVar1,arg0,arg1,arg2);
}

void result_draw_beginner_penalty(int arg0,int arg1,signed char arg2)
{
    int iVar1;

    result_draw_text(0x36,0x2e,arg0,arg1,arg2);
    iVar1 = message_get_width(0x38);
    result_draw_text(0x38,0x1d1 - iVar1,arg0,arg1,arg2);
}

/* SH3_RODATA 0x003c83c0 */
void result_update_list(int active)
{
    extern Menu result_screen_state;
    extern unsigned char result_mark_blink_level, result_mark_blink_is_falling;
    extern float result_previous_stick_x, result_previous_stick_y;
    extern void (*result_row_drawer_table[])(int, int, signed char);
    extern char result_penalty_minus_text[], result_total_score_format[];
    extern void message_set_font_size(int, int), message_enable_shadow(void), message_disable_shadow(void), message_clear_font_size(void);
    extern float pad_get_stick_axis(int, int);
    extern int pad_is_action_on_in_mode(int, int, int, int);
    extern int game_data_get_score(void);
    extern int result_get_row_fade(int index, int unused2);
    float x,y;
    int i,index,color,count,spacing;
    message_set_font_size(36,36);
    message_enable_shadow();
    result_draw_text(32,256-message_get_width(32)/2,50,0,0);
    message_disable_shadow();
    message_clear_font_size();
    x=pad_get_stick_axis(0,18);
    y=pad_get_stick_axis(0,19);
    if(x<0) x=0.5f;
    if(y<0) y=0.5f;
    x-=0.5f;
    y-=0.5f;
    if(__s_abs(x)<0.2f) x=0;
    if(__s_abs(y)<0.2f) y=0;
    if(screen_fade_get_state(4) && active){
        if((pad_is_action_on_in_mode(0,0,0,0x100000) || y< -0.2f) && result_screen_state.shown){
            result_screen_state.shown=0;
            result_screen_state.scroll_offset=28;
            result_screen_state.scroll_direction=-1;
            while(!result_screen_state.rows[result_screen_state.top_row=(result_screen_state.top_row+17)%18].enabled) {}
            sound_se_play(10000, 1.0f, 0.0f);
        }
        if((pad_is_action_on_in_mode(0,0,0,0x800000) || y>0.2f) && result_screen_state.shown){
            result_screen_state.shown=0;
            result_screen_state.scroll_offset=28;
            result_screen_state.scroll_direction=1;
            while(!result_screen_state.rows[result_screen_state.top_row=(result_screen_state.top_row+1)%18].enabled) {}
            sound_se_play(10000, 1.0f, 0.0f);
        }
    }
    if(!result_screen_state.shown){
        result_screen_state.scroll_offset-=4;
        if(result_screen_state.scroll_offset<=0){
            result_screen_state.scroll_offset=0;
            result_screen_state.shown=1;
            result_screen_state.scroll_direction=0;
        }
    }
    message_set_font_size(16,28);
    index=result_screen_state.top_row;
    for(i=0;i<9;i++){
        switch(i){
        case 2: color=6;break;
        case 7: color=7;break;
        case 0:case 1:case 8: color=5;break;
        case 3: color=9;break;
        default: color=8;break;
        }
        if(color==9 && result_screen_state.shown)
            result_row_drawer_table[index](68+28*i+result_screen_state.scroll_direction*result_screen_state.scroll_offset,10,0);
        result_row_drawer_table[index](68+28*i+result_screen_state.scroll_direction*result_screen_state.scroll_offset,color,(signed char)result_get_row_fade(i,color));
        do index=(index+1)%18; while(!result_screen_state.rows[index].enabled);
    }
    message_clear_font_size();
    if(result_mark_blink_is_falling){
        if((result_mark_blink_level-=2)<=0){
            result_mark_blink_level=0;
            result_mark_blink_is_falling=0;
        }
    } else {
        if((result_mark_blink_level+=2)>=32){
            result_mark_blink_level=32;
            result_mark_blink_is_falling=1;
        }
    }
    {
    int selected,fill,style,primary,secondary,y1,slotOffset,y2,value;
    selected=result_screen_state.top_row;
    count=0;
    do {
        selected=(selected+1)%18;
        if(result_screen_state.rows[selected].enabled==1) count++;
    } while(count<3);
    result_screen_state.current_row=selected;
    if(selected==16||selected==17){
        style=4;
        message_set_slot_text(0,message_convert_text(result_penalty_minus_text));
        result_draw_text(57,475-(selected==16?2:11)*message_get_width(59),107,4,0);
    } else {
        signed char value = *(signed char *)((unsigned int)&result_screen_state.rows[0].value + selected * sizeof(Slot));
        signed char limit = *(signed char *)((unsigned int)&result_screen_state.rows[0].maximum + selected * sizeof(Slot));
        if (value == limit)
            fill = 3;
        else
            fill = 2;
        style = fill;
    }
    slotOffset = selected * sizeof(Slot);
    primary = *(signed char *)((unsigned int)&result_screen_state.rows[0].maximum + slotOffset);
    secondary=0;
    if(primary>10){
        secondary=primary-10;
        primary=10;
        y1=96;
        y2=122;
    } else {
        y1=110;
        y2=0;
    }
    message_set_font_size(20,25);
    spacing=message_get_width(59);
    for(i=1;i<=primary;i++){
        signed char fade;
        int shade;
        int glyph;
        value = *(signed char *)((unsigned int)&result_screen_state + slotOffset + 0x19);
        if (i <= value)
            fade = 0;
        else
            fade = -48;
        shade = style==3?result_mark_blink_level:fade;
        glyph = i <= value ? 59 : 58;
        result_draw_text(glyph,475-i*spacing,y1,style,shade);
    }
    for (i = 1; i <= secondary; ++i) {
        int glyph;
        signed char fade = i + 10 <= *(signed char *)((unsigned int)&result_screen_state + slotOffset + 0x19) ? 0 : -48;
        int shade = style==3?result_mark_blink_level:fade;
        if (i + 10 <= *(signed char *)((unsigned int)&result_screen_state + slotOffset + 0x19))
            glyph = 59;
        else
            glyph = 58;
        result_draw_text(glyph,475-i*spacing,y2,style,shade);
    }
    message_clear_font_size();
    }
    if(screen_fade_get_state(4) && active && game_data_get_extreme_level()){
        if(pad_is_action_on(0,1,0x400000)||pad_is_action_on(0,1,0x200000)||
            (result_previous_stick_x>=0 && x<0)||(result_previous_stick_x<=0 && x>0)) result_screen_state.shows_total=!result_screen_state.shows_total;
    }
    message_set_font_size(30,30);
    message_enable_shadow();
    result_draw_text(result_screen_state.shows_total ? 53 : 52,48,312,1,0);
    message_disable_shadow();
    message_clear_font_size();
    if(result_screen_state.shows_total){
        int score=game_data_get_score();
        signed char fade;
        color=8;
        if(score>=10000000){
            score=9999999;
            fade=(signed char)result_mark_blink_level;
            color=3;
        } else fade=0;
        message_format_to_slot(0, result_total_score_format, score);
        result_draw_text(57,464-message_get_width(57),312,color,fade);
    } else {
        int color,uy,ty,tens,units,column,spacing;
        signed char fade;
        if(result_screen_state.rank_score==100) color=3;
        else color=2;
        tens=result_screen_state.rank_score/10;
        units=result_screen_state.rank_score%10;
        if(tens) uy=330;
        else uy=321;
        if(units) ty=308;
        else ty=311;
        fade=color==3?(signed char)result_mark_blink_level:0;
        message_set_font_size(24,30);
        spacing=message_get_width(59);
        for(column=0;column<tens;column++) result_draw_text(59,444-column*spacing,ty,color,fade);
        message_set_font_size(14,16);
        spacing=message_get_width(59);
        for(i=0;i<units;i++) result_draw_text(59,453-i*spacing,uy,color,0);
        message_clear_font_size();
    }
    result_previous_stick_x=x;
    result_previous_stick_y=y;
}

static inline void draw_line(int x, int renderer, int index)
{
    message_draw((void *)renderer, (unsigned short)result_unlock_message_ids[index], x, 0x16e);
}
void result_update_unlocks(int a0) {
    int s0;
    int v;
    int xpos;
    short next;

    if (screen_fade_get_state(4) == 0) return;
    if (a0 == 0) return;

    switch (result_unlock_state) {
    case -1:
    case 0:
        if (result_next_arrow_blink_seconds < 1.0f) {
            deferred_callback_add(result_draw_next_arrow_alt, 0, 1);
        }
        result_next_arrow_blink_seconds += frame_get_seconds();
        if (!(result_next_arrow_blink_seconds < 1.5f)) {
            result_next_arrow_blink_seconds = 0.0f;
        }
        break;
    default:
        message_set_color_preset(4);
        s0 = (int)message_get_common_file();
        v = message_get_width(result_unlock_message_ids[result_unlock_message_index]);
        draw_line(xpos = 0x100 - v / 2, s0, result_unlock_message_index);
    }

    if (pad_is_action_on(0, 1, 1) != 0 || pad_is_action_on(0, 1, 2) != 0) {
        result_unlock_message_index++;
        if (result_unlock_message_index == 4 || result_unlock_message_ids[result_unlock_message_index] == -1) {
            next = game_data_take_next_unlock(result_unlock_message_ids);
            result_unlock_state = next;
            if (next != -1) {
                result_unlock_message_index = 0;
                sound_se_play(0x2712, 1.0f, 0.0f);
            }
        }
    }
}

int result_screen_update(int a0) {
    extern Menu result_screen_state;
    extern void deferred_callback_add(void *, void *, int);
    int ret = 0;
    Sprite *s;
    int prev;
    mode_stack_push();
    s = picture_get_upload(0);
    s->texture = (int)picture_get_buffer(0);
    s->unk04 = -1;
    s->clut = -1;
    s->corner[0][0] = 0;
    picture_queue_upload(s);

    s = picture_get_sprite(0);
    memory_clear(s, 0x44);
    s->texture = (int)picture_get_buffer(0);
    s->unk04 = -1;
    s->clut = -1;
    s->flags |= 1;
    (*(signed char *)&s->color) = 0x30;
    (*(signed char *)&s->color[1]) = 0x30;
    (*(signed char *)&s->color[2]) = 0x30;
    s->flags |= 0x10;
    s->color[3] = 0x80;
    s->blend[0] = 0;
    s->blend[1] = 1;
    s->blend[2] = 0;
    s->blend[3] = 1;
    s->blend_fix = 0x80;
    s->flags |= 0x20;
    s->order = 5;
    picture_queue_draw(s);

    if (a0 != 0) {
        switch (mode_stack_get()) {
        case 0:
            prev = result_screen_state.next_mode;
            memory_clear(&result_screen_state, 0x60);
            result_screen_state.next_mode = prev;
            result_setup_list();
            mode_stack_set(1);
        case 1:
            message_reset_style();
            result_update_list(1);
            if (result_get_next_mode() == 0x13) {
                result_update_unlocks(1);
            } else {
                result_screen_state.step = 0;
            }
            if (result_screen_state.step == 0 && screen_fade_get_state(4) != 0) {
                if (pad_is_action_on(0, 1, 2) != 0 || pad_is_action_on(0, 1, 1) != 0) {
                    ret = 1;
                }
            }
            deferred_callback_add(result_draw_scroll_bar_alt, 0, 1);
            break;
        }
    }
    mode_stack_pop();
    return ret;
}

int result_screen_run(void)
{
    extern int result_screen_state;
    int done = 0;
    mode_stack_push();
    switch (mode_stack_get()) {
    case 0:
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        message_reset_style();
        mode_stack_set(1);
        /* fall through */
    case 1:
        message_load_file(7);
        picture_load_to_buffer(12, 0);
        mode_stack_set(2);
        /* fall through */
    case 2:
        if (file_server_is_request_done(0, 1) && screen_fade_get_state(2)) {
            stage_sound_reset();
            sound_stream_play(10017, 3, 1, 1.0f);
            screen_fade_start(5, 0.8f);
            mode_stack_set(3);
        }
        break;
    case 3:
        if (result_screen_update(1)) {
            screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
            message_request_style_reset();
            sound_stream_fade_out(2, 2);
            mode_stack_set(4);
        }
        break;
    case 4:
        if (screen_fade_get_state(2)) {
            screen_fade_start(5, 0.8f);
            if (result_screen_state == 19) {
                save_info_update_location(30);
                save_data_set_request_type(5);
            }
            done = 1;
        }
        break;
    }
    mode_stack_pop();
    return done;
}

/* Address and signature provisional. */ void result_set_next_mode(int x) { *(int *)0x1f6a8d0 = x; }

/* Address and signature provisional. */ int result_get_next_mode(void) { return *(int *)0x1f6a8d0; }
