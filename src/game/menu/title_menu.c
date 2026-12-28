/* menu/title_menu: 0x002a62c0 to 0x002a8b80. The grouping is well supported. */

#include "sprite.h"
#include "ps2-helpers/ee-integer-v1.h"
#include "game/menu/title_menu.h"
#include "game/effect/screen_fade.h"
#include "game/event/event_main.h"
#include "game/file/file_server_requests.h"
#include "game/graphics/picture_2d.h"
#include "game/input/pad_config.h"
#include "game/input/pad_manager.h"
#include "game/input/screen_cursor.h"
#include "game/inventory/inventory.h"
#include "game/main/frame_time.h"
#include "game/main/game_timer.h"
#include "game/main/global_flags.h"
#include "game/main/mode_stack.h"
#include "game/map/room_lookup.h"
#include "game/menu/message_file.h"
#include "game/menu/message_text.h"
#include "game/menu/options_screen.h"
#include "game/movie/movie_player.h"
#include "game/player/player_main.h"
#include "game/save/game_data.h"
#include "game/save/save_data.h"

struct Entry2A7 {
    short f00;
    short f02;
};
struct Data2A7 {
    char pad0[0x10];
    float f10;
    unsigned char f14;
};

extern void *message_convert_text(char *);
extern void message_set_font_size(int,int);
extern void message_clear_font_size(void);
extern void message_enable_shadow(void);
extern void message_disable_shadow(void);
extern int sound_se_play(int, float, float);
extern void sound_stream_play(int,int,int,float);
extern void sound_stream_fade_out(int, int);
extern int sound_stream_get_id(int);
extern int sound_stream_is_not_fading(int);
extern int message_get_width(int);
extern Sprite *picture_get_upload(int);
extern Sprite *picture_get_sprite(int);
extern void player_set_position_and_yaw(struct Data2A7 *, float);
extern void game_data_set_action_level(unsigned char);
extern void game_data_set_riddle_level(int);
extern int game_data_get_clear_count(void);
extern void game_data_set_section(unsigned char);
extern int game_data_has_costume(short);
extern int game_data_is_extra_new_game(void);
extern int memory_clear(int, int);
extern void title_menu_draw_text(int,int,int,int);
extern int title_password_input(void);
extern void movie_player_select(int, void *, int);
extern int save_data_can_continue(void);
extern signed char title_screen_order_table[];
extern struct Entry2A7 title_costume_item_table[];
extern struct Data2A7 title_new_game_start;
extern struct Data2A7 title_extra_new_game_start;
extern unsigned char title_password_scrambled_table[0x1a][0x10];
extern const unsigned char title_secret_button_sequence[10];
extern unsigned event_flags_768;
extern unsigned int event_flags_768;
extern unsigned int event_flags_3232;
extern float title_menu_elapsed_seconds;
extern signed char title_password_entry_text[];
extern signed char title_button_history[10];
extern signed char title_button_history[10];
extern char title_password_entry_length;
extern unsigned char title_password_entry_length_alt;
extern int title_password_dim_amount_alt;
extern float title_password_dim_amount;
extern short title_password_result_message;
extern signed char title_menu_extreme_level;
extern signed char title_menu_cursor;
extern signed char title_menu_cursor;

void title_init(void)
{
    extern unsigned char title_is_first_visit;
    extern unsigned char title_menu_item_uses_alternate_color[9];
    int i;
    title_is_first_visit = 1;
    for (i = 0; i < 9; ++i)
        title_menu_item_uses_alternate_color[i] = 0;
}

/* SH3_RODATA 0x003c6810 */
/* SH3_RODATA 0x003c6840 */
int title_update(void)
{
    extern unsigned char title_is_first_visit;
    int action = 0;
    int repeat = 1;
    mode_stack_push();
    do {
        switch (mode_stack_get()) {
        case 0:
            global_flag_set(1);
            title_clear_button_history();
            title_go_to_next_screen(0);
            break;
        case 1:
            if (message_load_file(5)) {
                title_go_to_next_screen(!title_is_first_visit);
            } else {
                repeat = 0;
            }
            break;
        case 2:
            if (title_step_2_check_always_true()) {
                title_go_to_next_screen(0);
            } else {
                repeat = 0;
            }
            break;
        case 3:
            title_show_picture(0x6d, 0x42);
            repeat = 0;
            break;
        case 4:
            title_show_picture(0x6d, 0x43);
            repeat = 0;
            break;
        case 5:
            title_show_picture(0x6c, -1);
            repeat = 0;
            break;
        case 6:
            title_show_picture(0x73, -1);
            repeat = 0;
            break;
        case 7:
            title_is_first_visit = 0;
            sound_stream_fade_out(2, 2);
            if (sound_stream_is_not_fading(2)) {
                action = 7;
            }
            repeat = 0;
            break;
        case 8:
            action = title_menu_update();
            repeat = 0;
            break;
        case 9:
            action = title_password_update();
            repeat = 0;
            break;
        }
    } while (repeat);

    switch (action) {
    default:
    case 0:
        action = 1;
        break;
    case 1:
        action = 0xe;
        screen_fade_start(3, 1.0f);
        message_request_style_reset();
        global_flag_clear(1);
        break;
    case 2:
        action = 2;
        global_flag_clear(1);
        screen_fade_start(3, 1.0f);
        message_request_style_reset();
        event_set_start_transition(5);
        break;
    case 3:
        mode_stack_set(9);
        message_reset_style();
        action = 1;
        break;
    case 4:
        mode_stack_set(8);
        action = 1;
        break;
    case 5:
        action = 0x12;
        screen_fade_start(3, 1.0f);
        message_request_style_reset();
        global_flag_clear(1);
        break;
    case 6:
        screen_fade_start(3, 1.0f);
        message_request_style_reset();
        mode_stack_set(7);
        action = 1;
        break;
    case 7:
        action = 0xc;
        movie_player_set_from_title(1);
        movie_player_select(1, 0, 0);
        break;
    case 8:
        action = 0x13;
        save_data_set_request_type(2);
        screen_fade_start(3, 1.0f);
        message_request_style_reset();
        break;
    }
    mode_stack_pop();
    return action;
}

void title_go_to_next_screen(int alternate)
{
    int state = mode_stack_get();
    int entry;
    int fallback;
    int i = 0;

    while ((entry = title_screen_order_table[i]) != 10) {
        if (entry == state)
            break;
        i++;
    }
    i++;
    if (title_screen_order_table[i] == -1)
        i++;
    fallback = title_screen_order_table[i];

    if (alternate) {
        i++;
        while ((entry = title_screen_order_table[i]) != 10) {
            if (entry == -1)
                break;
            i++;
        }
        if (entry != 10) {
            i++;
            mode_stack_set(title_screen_order_table[i]);
            return;
        }
    }
    mode_stack_set(fallback);
}

/* Signature provisional. */ int title_step_2_check_always_true(void) { return 1; }

int title_show_picture(int picture, int message)
{
    int done = 0, running = 1, choice = 0;
    mode_stack_push();
    do {
        switch (mode_stack_get()) {
        case 0:
            picture_load_to_buffer(picture, 0);
            message_reset_style();
            game_timer_control(2);
            if (file_server_is_request_done(0, 1)) mode_stack_set(7);
            else {
                screen_fade_start(3, 1.0f);
                mode_stack_set(6);
            }
            break;
        case 6:
            if (file_server_is_request_done(0, 1) && screen_fade_get_state(2)) {
                mode_stack_set(7);
                screen_fade_start(5, 1.0f);
            } else running = 0;
            break;
        case 7:
            if (message != -1) message_show(message_get_common_file(), message);
            title_draw_background();
            if (pad_is_action_on_in_mode(0, 0, 1, 4)) {
                screen_fade_start(2, 0.0f);
                done = 1;
                choice = 1;
            } else if (game_timer_has_passed(5.0f) || pad_is_action_on_in_mode(0, 0, 1, 1) || pad_is_action_on_in_mode(0, 0, 1, 2)) {
                done = 1;
                choice = 0;
            }
            running = 0;
            break;
        }
    } while (running);
    mode_stack_pop();
    if (done) title_go_to_next_screen(choice);
    return done;
}

/* SH3_RODATA 0x003c6870 */
int title_menu_update(void)
{
    extern signed char title_is_first_visit;
    int result=0,running=1;
    int i,choice;
    message_reset_style();
    title_menu_timer(2);
    mode_stack_push();
    do {
        switch(mode_stack_get()){
        case 0:
            title_is_first_visit=0;
            game_timer_control(2);
            game_data_clear_extra_flag(10);
            picture_load_to_buffer(110,0);
            screen_fade_start(3,1.0f);
            title_menu_set_cursor(1);
            message_reset_style();
            title_menu_timer(1);
            game_data_set_action_level(2);
            game_data_set_riddle_level(1);
            title_menu_extreme_level=0;
            for(i=3;i<13;i++) if(game_data_is_action_level_cleared((unsigned char)i)) ++title_menu_extreme_level;
            mode_stack_set(6);
            break;
        case 6:
            if(file_server_is_request_done(0,1) && screen_fade_get_state(2)){
                if(sound_stream_get_id(0)!=10002) sound_stream_play(10002,0,1,1.0f);
                screen_fade_start(5,1.0f);
                mode_stack_set(8);
            } else running=0;
            break;
        case 8:
            title_draw_background();
            choice=title_menu_select_item(1);
            title_record_button();
            switch(choice){
            case 4:
                game_data_set_extra_new_game(1);
                if(title_is_secret_sequence_entered()) game_data_set_extra_flag(10);
            case 2: case 3:
                title_menu_set_cursor(3);
                mode_stack_set(9);
                break;
            case 1:
                save_data_restore_game(0, 1);
                if(global_flag_is_set(13)) event_flags_768|=64;
                global_flag_clear(13);
                sound_stream_fade_out(2,2);
                result=2;
                break;
            case 5: result=5; break;
            case 6: options_set_return_target(0); result=1; break;
            case 7: result=3; break;
            }
            running=0;
            break;
        case 9:
            title_draw_background();
            title_menu_select_item(0);
            title_menu_select_riddle_level(0);
            switch(title_menu_select_action_level(1)){
            case 1: title_menu_set_cursor(4); mode_stack_set(10); break;
            case 2: title_menu_set_cursor(2); mode_stack_set(8); break;
            }
            running=0;
            break;
        case 10:
            title_draw_background();
            title_menu_select_item(0);
            title_menu_select_action_level(0);
            choice=title_menu_select_riddle_level(1);
            if(choice==1){
                mode_stack_set(11);
                break;
            }
            if(choice==2){
                title_menu_set_cursor(3);
                mode_stack_set(9);
            }
            running=0;
            break;
        case 11:
            mode_stack_set(12);
            running=0;
            break;
        case 12:
            result=title_start_new_game();
            running=0;
            break;
        }
    } while(running);
    switch(mode_stack_get()){
    case 8: case 9: case 10:
        if(game_timer_has_passed(20.0f)) result=6;
        break;
    }
    mode_stack_pop();
    return result;
}

/* SH3_RODATA 0x003c6890 */
int title_menu_select_item(int active)
{
    extern unsigned char title_menu_item_uses_alternate_color[];
    int result=0;
    int items[10],n=0,i,color,label,next;
    items[n++]=3;
    if(game_data_get_clear_count()) items[n++]=4;
    if(save_data_can_continue()) items[n++]=1;
    items[n++]=5;
    items[n++]=6;
    if(game_data_get_clear_count()) items[n++]=7;
    if(active){
        if(title_menu_check_input(1)) result=title_menu_cursor;
        else if(title_menu_check_input(3)){
            for(i=0;i<n;i++) if(title_menu_cursor==items[i]) break;
            next=i-1;
            if(next<0) title_menu_cursor=items[n-1];
            else title_menu_cursor=items[next];
        } else if(title_menu_check_input(4)){
            for(i=0;i<n;i++) if(title_menu_cursor==items[i]) break;
            next=i+1;
            if(next>=n) title_menu_cursor=items[0];
            else title_menu_cursor=items[next];
        }
    }
    message_set_font_size(30,30);
    message_set_shadow_color(16,16,16);
    message_enable_shadow();
    message_set_centered();
    for(i=0;i<n;i++){
        switch(items[i]){
        case 2: label=51; break;
        case 3: label=63; break;
        case 4: label=64; break;
        case 1: label=58; break;
        case 5: label=59; break;
        case 6: label=60; break;
        case 7: label=62; break;
        default: label=24; break;
        }
        if(active){
            if(title_menu_cursor==items[i]) color=3;
            else if(title_menu_item_uses_alternate_color[items[i]]) color=4;
            else color=2;
        } else {
            if((game_data_is_extra_new_game() && items[i]==4) || (!game_data_is_extra_new_game() && (items[i]==3 || items[i]==2))) color=5;
            else color=0;
        }
        title_menu_draw_text(label,256,368+32*i-16*n,color);
    }
    message_clear_centered();
    message_disable_shadow();
    message_clear_font_size();
    return result;
}

static inline void play_feedback(float gain, float angle)
{
    sound_se_play(10000, gain, angle);
}
int title_menu_select_action_level(int interactive)
{
    int active=interactive;
    int result=0,rows,count,i,y,row,style,label;
    char text[4];
    if(game_data_is_action_level_cleared(3)) rows=4; else rows=3;
    count=0;
    for(i=3;i<13;i++) if(game_data_is_action_level_cleared(i)) count++;
    if(active){
        int id=title_menu_cursor+1+(title_menu_cursor==3)*(title_menu_extreme_level-1);
        if(title_menu_check_input(1)){
            game_data_set_action_level(id);
            result=1;
        }else if(title_menu_check_input(2)){
            game_data_set_action_level(id);
            result=2;
        }else if(title_menu_check_input(3)){
            title_menu_cursor--;
            if(title_menu_cursor<0) title_menu_cursor=rows-1;
        }else if(title_menu_check_input(4)){
            title_menu_cursor++;
            if(title_menu_cursor>=rows) title_menu_cursor=0;
        }else if(title_menu_check_input(6)){
            title_menu_extreme_level++;
            if(title_menu_extreme_level>count) title_menu_extreme_level=count;
            else sound_se_play(10000,1.0f,0.0f);
        }else if(title_menu_check_input(7)){
            float angle, gain;
            title_menu_extreme_level--;
            if (title_menu_extreme_level <= 0) title_menu_extreme_level = 1;
            else play_feedback(gain = 1.0f, angle = 0.0f);
        }
    }
    message_set_shadow_color(16,16,16);
    message_enable_shadow();
    message_set_font_size(30,30);
    if(mode_stack_get()!=8){
        title_menu_draw_text(52,32,272,active?7:6);
        if (0 < rows) {
            row = 0;
            y = 0;
            do {
            if(active){
                if(row==title_menu_cursor) style=3;
                else style=2;
            }else{
                int sel=sh3_int_min(4,game_data_get_action_level());
                if(sel-1==row) style=5;
                else style=0;
            }
            switch(row+1){
            case 1: label=54; break;
            case 2: label=55; break;
            case 3: label=56; break;
            case 4:
                if(title_menu_extreme_level==10) text[0]='X';
                else text[0]=title_menu_extreme_level+'0';
                text[1]=0;
                message_set_slot_text(0, (void *)((int)message_convert_text(text)));
                label=57;
                break;
            default: label=24; break;
            }
                title_menu_draw_text(label,32,320+y,style);
                ++row;
                y += 32;
            } while (row < rows);
        }
    }
    message_clear_font_size();
    message_disable_shadow();
    return result;
}

int title_menu_select_riddle_level(int active)
{
    int result=0,i,label,y;
    if(active){
        if(title_menu_check_input(5)){
            game_data_set_riddle_level((unsigned char)title_menu_cursor);
            result=1;
        } else if(title_menu_check_input(2)){
            game_data_set_riddle_level((unsigned char)title_menu_cursor);
            result=2;
        } else if(title_menu_check_input(3)){
            --title_menu_cursor;
            if(title_menu_cursor<0) title_menu_cursor=2;
        } else if(title_menu_check_input(4)){
            ++title_menu_cursor;
            if(title_menu_cursor>=3) title_menu_cursor=0;
        }
    }
    message_set_shadow_color(16,16,16);
    message_enable_shadow();
    message_set_font_size(30,30);
    title_menu_draw_text(53,480-message_get_width(53),272,active?7:6);
    for(i=0,y=0;i<3;i++,y+=32){
        int color;
        if(active){
            if(i==title_menu_cursor) color=3;
            else color=2;
        } else color=6;
        switch(i){
        case 0: label=54; break;
        case 1: label=55; break;
        case 2: label=56; break;
        default: label=24;
        }
        title_menu_draw_text(label,480-message_get_width(label),320+y,color);
    }
    message_clear_font_size();
    message_disable_shadow();
    return result;
}

int title_start_new_game(void) {
    struct Data2A7 *s0;
    if (game_data_is_extra_new_game() != 0) {
        s0 = &title_extra_new_game_start;
        event_flags_768 |= 0x40;
        if (game_data_is_extra_new_game() != 0) {
            int i;
            for (i = 0; title_costume_item_table[i].f00 != 0x1d; i++) {
                if (game_data_has_costume(title_costume_item_table[i].f00) != 0) {
                    inventory_add_item(title_costume_item_table[i].f02);
                }
                if (title_costume_item_table[i].f00 == game_data_get_costume()) {
                    inventory_set_costume(title_costume_item_table[i].f02);
                }
            }
            event_flags_3232 &= ~0x20000000u;
        } else {
            game_data_set_costume(1);
        }
    } else {
        s0 = &title_new_game_start;
    }
    global_flag_clear(0xd);
    player_set_position_and_yaw(s0, s0->f10);
    game_data_set_section(s0->f14);
    map_update_room_from_player();
    sound_stream_fade_out(2, 2);
    game_data_start_new_game();
    player_init_new_game();
    return 2;
}

void title_draw_background(void)
{
    extern void memory_clear(Sprite *, int);
    Sprite *background;
    Sprite *shade;

    background = picture_get_upload(0);
    background->texture = (int)picture_get_buffer(0);
    background->unk04 = -1;
    background->clut = -1;
    background->corner[0][0] = 0;
    picture_queue_upload(background);
    shade = picture_get_sprite(0);
    memory_clear(shade, 0x44);
    shade->texture = (int)picture_get_buffer(0);
    shade->unk04 = -1;
    shade->clut = -1;
    shade->flags |= 1;
    shade->order = 1;
    picture_queue_draw(shade);
}

float title_menu_timer(int mode)
{
    if (mode==1) title_menu_elapsed_seconds=0.0f;
    if (mode==2) title_menu_elapsed_seconds += frame_get_seconds();
    return title_menu_elapsed_seconds;
}

void title_menu_set_cursor(int a0) {
    switch (a0) {
    case 0:
        title_menu_cursor = 0;
        break;
    case 1:
        if (save_data_can_continue() != 0) {
            title_menu_cursor = 1;
        } else if (game_data_get_clear_count() != 0) {
            title_menu_cursor = 4;
        } else {
            title_menu_cursor = 3;
        }
        game_data_set_extra_new_game(0);
        game_data_clear_extra_flag(10);
        break;
    case 2:
        if (game_data_is_extra_new_game() != 0) {
            title_menu_cursor = 4;
        } else {
            title_menu_cursor = 3;
        }
        game_data_set_extra_new_game(0);
        break;
    case 3: {
        int v = sh3_int_min(4, game_data_get_action_level());
        title_menu_cursor = v - 1;
        break;
    }
    case 4:
        title_menu_cursor = game_data_get_riddle_level();
        break;
    }
}

/* SH3_RODATA 0x003c68b0 */
static inline void sendSound(int id, float volume, float pan)
{
    extern int sound_se_play(int, float, float);
    sound_se_play(id, volume, pan);
}
static inline void playSound(int id)
{
    sendSound(id, 1.0f, 0.0f);
}
int title_menu_check_input(int action)
{
    extern int sound_se_play(int, float, float);
    switch (action) {
    case 1:
        if (pad_is_action_on_in_mode(0, 0, 1, 1)) {
            playSound(0x2712);
            game_timer_control(2);
            return 1;
        }
        break;
    case 2:
        if (pad_is_action_on_in_mode(0, 0, 1, 2)) {
            sound_se_play(0x2713, 1.0f, 0.0f);
            game_timer_control(2);
            return 1;
        }
        break;
    case 3:
        if (pad_config_is_action_repeated(20)) {
            playSound(0x2710);
            game_timer_control(2);
            return 1;
        }
        break;
    case 4:
        if (pad_config_is_action_repeated(23)) {
            sound_se_play(0x2710, 1.0f, 0.0f);
            game_timer_control(2);
            return 1;
        }
        break;
    case 5:
        if (pad_is_action_on_in_mode(0, 0, 1, 1)) {
            if (game_data_is_extra_available(10))
                sound_se_play(0x271b, 1.0f, 0.0f);
            else
                sound_se_play(0x2717, 1.0f, 0.0f);
            game_timer_control(2);
            return 1;
        }
        break;
    case 6:
        if (pad_config_is_action_repeated(5)) {
            return 1;
        }
        break;
    case 7:
        if (pad_config_is_action_repeated(6)) {
            return 1;
        }
        break;
    }
    return 0;
}

/* SH3_RODATA 0x003c68d0 */
/* Sets the viewport from its four edges. */
static inline void set_viewport(float right, float bottom, float top, float left)
{
    screen_cursor_set_limits(left, top, right, bottom);
}
int title_password_update(void) {
    int ret = 0;
    float left, top, right, bottom;

    mode_stack_push();
    switch (mode_stack_get()) {
    case 0:
        screen_cursor_init();
        set_viewport(right = 512.0f, bottom = 459.0f, top = 124.0f, left = 0.0f);
        title_password_dim_amount_alt = 0;
        title_password_result_message = -1;
        title_password_entry_length = 0;
        screen_fade_start(3, 1.0f);
        mode_stack_set(1);
        break;
    case 1:
        picture_load_to_buffer(0x6a, 0);
        mode_stack_set(2);
        break;
    case 2:
        if (file_server_is_request_done(0, 1)) {
            if (screen_fade_get_state(2)) {
                mode_stack_set(3);
                screen_fade_start(5, 1.0f);
            }
        }
        break;
    case 3:
        title_password_draw_background(0.0f);
        screen_cursor_update();
        if (title_password_input()) {
            short id = title_password_result_message;
            if (id != -1) {
                message_show(message_get_common_file(), (unsigned short)id);
                mode_stack_set(4);
                title_password_result_message = -1;
            } else {
                screen_fade_start(3, 1.0f);
                mode_stack_set(5);
            }
        }
        break;
    case 4:
        title_password_draw_background(0.5f);
        if (message_get_choice() != -1) {
            mode_stack_set(3);
        }
        break;
    case 5:
        if (global_flag_is_set(0xe)) {
            global_flag_clear(0xe);
            ret = 8;
        } else {
            ret = 4;
        }
        break;
    }
    mode_stack_pop();
    return ret;
}

void title_password_draw_background(float f12) {
    extern void memory_clear(Sprite *, int);
    Sprite *a;
    Sprite *b;
    if (f12 > title_password_dim_amount) {
        title_password_dim_amount += 2.0f * frame_get_seconds();
        if (title_password_dim_amount > f12) {
            title_password_dim_amount = f12;
        }
    } else if (f12 < title_password_dim_amount) {
        title_password_dim_amount -= 2.0f * frame_get_seconds();
        if (title_password_dim_amount < f12) {
            title_password_dim_amount = f12;
        }
    }
    a = picture_get_upload(0);
    a->texture = (int)picture_get_buffer(0);
    a->unk04 = -1;
    a->clut = -1;
    a->corner[0][0] = 0;
    picture_queue_upload(a);
    b = picture_get_sprite(0);
    memory_clear(b, 0x44);
    b->texture = (int)picture_get_buffer(0);
    b->unk04 = -1;
    b->clut = -1;
    b->flags |= 1;
    b->order = 1;
    (*(signed char *)&b->color[3]) = (signed char)(128.0f - 128.0f * title_password_dim_amount);
    b->blend[0] = 0;
    b->blend[1] = 1;
    b->blend[2] = 0;
    b->blend[3] = 1;
    (*(signed char *)&b->blend_fix) = 0;
    b->flags |= 0x20;
    picture_queue_draw(b);
}

int title_password_find(void)
{
    char buf[16];
    int i, j;
    for (i = 0; i < 0x1a; i++) {
        int len = title_password_entry_length_alt;
        j = 0;
        if (0 < len) {
            if (8 < len) {
                int chunk_end = len - 8;
                do {
                    buf[j] = title_password_entry_text[j];
                    buf[j + 1] = title_password_entry_text[j + 1];
                    buf[j + 2] = title_password_entry_text[j + 2];
                    buf[j + 3] = title_password_entry_text[j + 3];
                    buf[j + 4] = title_password_entry_text[j + 4];
                    buf[j + 5] = title_password_entry_text[j + 5];
                    buf[j + 6] = title_password_entry_text[j + 6];
                    buf[j + 7] = title_password_entry_text[j + 7];
                    j += 8;
                } while (j < chunk_end);
            }
            goto remaining;
tail:
            buf[j] = title_password_entry_text[j];
            ++j;
remaining:
            if (j < len)
                goto tail;
        }
        for (j = len; j < 16; j++)
            buf[j] = 0;
        title_password_scramble((unsigned char *)buf, i);
        for (j = 0; j < 16; j++) {
            if ((unsigned char)buf[j] != title_password_scrambled_table[i][j])
                break;
        }
        if (j == 16)
            return i;
    }
    return -1;
}

/* Byte mixing. Parameter meaning and local array grouping provisional. */

/* The sum is a helper and the odd-round term unsigned because that fixes the
 * operand order of one ADDU. The original spelling is unknown. */
static inline int addTerms(int total, int term)
{
    return total + term;
}
void title_password_scramble(unsigned char *p, int n)
{
    unsigned a,b,c,d;
    int i;
    for (i = 1; i < 16; i++)
        if (!p[i]) p[i] = n * 2 + i * 3 + 128;

    {
    unsigned char x6=p[6], x0=p[0], xd=p[13];
    unsigned char x8, x4, xb, x9, xc, x2, xe;
    unsigned extra;
    ((unsigned char *)&b)[0] = x0 + 2 * x6 - xd;
    x8=p[8]; x4=p[4];
    ((unsigned char *)&c)[3] = x8 + 2 * x4 - x6;
    xb=p[11];
    extra = xb * (n & 1);
    ((unsigned char *)&c)[0] = addTerms(3 * p[7], extra);
    x9=p[9];
    ((unsigned char *)&a)[3] = x9 * n - x0 * x6;
    ((unsigned char *)&b)[1] = (xd | xb) - 31;
    xc=p[12];
    ((unsigned char *)&a)[2] = xc + (6 * x4 - x9);
    ((unsigned char *)&b)[3] = p[15] + 129 - n;
    ((unsigned char *)&a)[1] = x9 + ((xb >> 4) + ((xb & 15) << 4));
    ((unsigned char *)&d)[0] = x0 + 2 * n + 14;
    ((unsigned char *)&c)[2] = 6 * p[3] + 2 * n - (x0 | 36);
    x2=p[2];
    ((unsigned char *)&d)[3] = xc + 4 * x2 + 41;
    ((unsigned char *)&b)[2] = 7 * p[1] - 2 * x8 - n;
    ((unsigned char *)&d)[2] = x2 + ((xc & 221) - (xc | 51));
    ((unsigned char *)&c)[1] = x8 + (p[10] + x9) - xd;
    xe=p[14];
    ((unsigned char *)&d)[1] = xe + (x9 & x2);
    ((unsigned char *)&a)[0] = xe & (p[5] | xb);
    }
    p[0] = ((unsigned char *)&b)[0];
    p[1] = ((unsigned char *)&b)[1];
    p[2] = ((unsigned char *)&a)[2];
    p[3] = ((unsigned char *)&a)[3];
    p[4] = ((unsigned char *)&d)[0];
    p[6] = ((unsigned char *)&d)[1];
    p[8] = ((unsigned char *)&d)[2];
    p[10] = ((unsigned char *)&d)[3];
    p[5] = ((unsigned char *)&c)[0];
    p[7] = ((unsigned char *)&c)[1];
    p[9] = ((unsigned char *)&c)[2];
    p[11] = ((unsigned char *)&c)[3];
    p[12] = ((unsigned char *)&a)[0];
    p[13] = ((unsigned char *)&a)[1];
    p[14] = ((unsigned char *)&b)[2];
    p[15] = ((unsigned char *)&b)[3];
}

void title_clear_button_history(void)
{
    int i;
    for (i = 0; i < 10; ++i)
        title_button_history[i] = -1;
}

void title_record_button(void) {
    int i;
    int command;
    for (i = 0; i < 32; i++) {
        if (pad_is_action_on_in_mode(0, 0, 1, 1U << i) != 0)
            break;
    }
    if (i == 32) {
        return;
    }
    command = -1;
    if (pad_config_is_action_pressed(0x14)) {
        command = 0x14;
    }
    if (pad_config_is_action_pressed(0x15)) {
        command = 0x15;
    }
    if (pad_config_is_action_pressed(0x16)) {
        command = 0x16;
    }
    if (pad_config_is_action_pressed(0x17)) {
        command = 0x17;
    }
    if (pad_is_action_on_in_mode(0, 0, 1, 1)) {
        command = 0;
    }
    if (pad_is_action_on_in_mode(0, 0, 1, 2)) {
        command = 1;
    }
    for (i = 1; i < 10; i++) {
        title_button_history[i - 1] = title_button_history[i];
    }
    title_button_history[9] = (signed char)command;
}

int title_is_secret_sequence_entered(void)
{
    int i;
    for (i = 0; i < 10; ++i) {
        if (title_secret_button_sequence[i] != title_button_history[i])
            return 0;
    }
    return 1;
}
