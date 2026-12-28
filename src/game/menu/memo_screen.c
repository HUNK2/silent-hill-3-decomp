/* menu/memo_screen: 0x002eb1d0 to 0x002ec7b0. The grouping is well supported. */

#include "sprite.h"
#include "game/menu/memo_screen.h"
#include "game/effect/screen_fade.h"
#include "game/file/file_server_requests.h"
#include "game/input/pad_config.h"
#include "game/input/pad_manager.h"
#include "game/main/frame_time.h"
#include "game/main/mode_stack.h"
#include "game/menu/message_file.h"
#include "game/menu/message_text.h"
#include "game/save/game_data.h"
#include "game/sound/sd_sound_control.h"

typedef struct Entry Entry;
typedef struct TableEntry TableEntry;

struct Entry {
    short collected_flag;
    short list_message;
    short text_message;
    short picture_file;
    short overlay_picture_file;
    short f;
};
struct TableEntry {
    short id;
    short id_2;
    char pad4[8];
};
/* Inferred menu of unlocked entries. The selected index is assumed valid
   and at least one unlock flag must be set when the menu opens. */
typedef struct { short collected_flag,message; int fields[2]; } Item;
#define MESSAGE(n) memo_entry_table[visible[n]].message
typedef struct {
    short f0;
    char pad[10];
} E2ebbf0;
typedef struct {
    int a;
    int b;
    int c;
    short d;
} Info;

/* Inferred textured tiles. A selected strip can have two neighboring
   half-width overlays. Positions and UVs use four fractional bits. */
typedef struct {
    int texture,clut,tex1;
    short x0,y0,x1,y1,x2,y2,x3,y3;
    int u0,v0,u1,v1;
    unsigned char color[3],alpha,mode[5],other[11];
    short layer,flags;
} Tile;
typedef struct {
    int header[8];
    Tile tiles[40];
    int order[5],selected[4],overlays[5],work[8],phase;
} Menu;
#define PREPARE(t) do { \
    memory_clear(t,sizeof(Tile)); \
    (t)->texture=(int)picture_get_buffer(4); \
    (t)->clut=-1; (t)->tex1=-1; \
    (t)->flags|=1; \
    (t)->alpha=128; (t)->mode[0]=0; (t)->mode[1]=1; \
    (t)->mode[2]=0; (t)->mode[3]=1; (t)->mode[4]=0; \
    (t)->flags|=32; \
} while(0)
#define POSITION(t,l,r,top,bottom,z) do { \
    (t)->flags&=~8; (t)->flags|=4; \
    (t)->x0=(l)*16; (t)->y0=(top)*16; (t)->x1=(r)*16; (t)->y1=(top)*16; \
    (t)->flags|=2; \
    (t)->x2=(l)*16; (t)->y2=(bottom)*16; (t)->x3=(r)*16; (t)->y3=(bottom)*16; \
    (t)->flags|=128; (t)->layer=(z); \
    picture_draw(t); \
} while(0)
/* Provisional draw request and the portion of the message bank it reads. */
typedef struct {
    char reserved[0x280];
    volatile unsigned int bookshelf_slots, bookshelf_order, bookshelf_door_code;
} DrawBank;
typedef struct {
    char reserved[0xac0];
    int values[5];
    int entries[5];
    int extras[4];
    char gap[0x18];
    int count;
    int unknown;
    int enabled;
    char tail[0x10];
} Draw;
/* Sprite sheet drawing. Sprite and texture fields inferred from their register layouts. */

typedef struct { int header[2], offset; } Image;
typedef struct {
    int header[2];
    unsigned short width, height;
    int extra[3];
    unsigned char channel, format, packed, reserved, tw, th;
} Texture;
typedef union { float st; int uv; } Coord;
typedef struct {
    Image *image;
    int base, clut;
    short x0, y0, x1, y1, x2, y2, x3, y3;
    Coord u0, v0, u1, v1;
    unsigned char r, g, b, a;
    unsigned char blend[5], test[8], mask, padding[2];
    short order, flags;
} SpriteView;
typedef struct { Image *image; int base, clut; short order; } Upload;
typedef struct { int id, x, y; } Placement;
typedef struct { int data[169]; unsigned keypad_code; } State;

extern int message_get_line_widths(int *, void *);
extern int picture_load_to_buffer(int, int);
extern void picture_queue_draw(void *);
extern void picture_queue_upload(void *);
extern void picture_draw(void *);
extern void picture_upload(void *);
extern void *picture_get_buffer(int);
extern Sprite *picture_get_upload(int);
extern Sprite *picture_get_sprite(int);
extern void game_data_set_memo_index(unsigned char);
extern int memory_clear(void *, int);
extern void deferred_callback_add(const void *, void *, int);
extern int memo_screen_draw_overlay_alt;
extern char D_002EC040[];
extern void memo_screen_draw_riddle_card(Menu *menu,int index);
extern short memo_entry_picture_files_alt[];
extern Placement memo_screen_code_digit_positions[];
extern unsigned int event_flags_0_alt[];
extern float memo_screen_picture_brightness;
extern float memo_screen_picture_brightness;
extern short memo_screen_picture_entry;
extern short memo_screen_picture_entry;
extern short memo_screen_loaded_picture_file;
extern short memo_screen_loaded_picture_file;
extern signed char memo_screen_show_second_text_alt;
extern short memo_screen_list_window_offset;
extern short memo_screen_list_window_offset;
extern short memo_screen_list_cursor;
extern short memo_screen_list_cursor;
extern short memo_screen_selected_entry;
extern short memo_screen_selected_entry;
extern Entry memo_entry_table_alt[];
extern TableEntry memo_entry_picture_files[];

/* SH3_RODATA 0x003c7ae0 */
int memo_screen_run(void)
{
    extern short memo_entry_table[][6];
    extern signed char memo_screen_next_step;
    int done, advance;
    advance = 1;
    done = 0;
    mode_stack_push();
    do {
        switch (mode_stack_get()) {
        case 0:
            memo_screen_loaded_picture_file = 0;
            sound_menu_open_hook_empty(1);
            mode_stack_set(1);
            break;
        case 1:
            if (memo_screen_load_messages()) mode_stack_set(2);
            else advance = 0;
            break;
        case 2:
            memo_screen_open_list();
            mode_stack_set(4);
            advance = 0;
            break;
        case 3:
            memo_screen_open_selected_memo();
            mode_stack_set(4);
            advance = 0;
            break;
        case 4:
            memo_screen_prepare_picture();
            mode_stack_set(5);
            break;
        case 5:
            if (memo_screen_is_fade_done()) mode_stack_set(6);
            else advance = 0;
            break;
        case 6:
            if (memo_screen_fade_in()) mode_stack_set(memo_screen_next_step);
            else advance = 0;
            break;
        case 7:
            if (memo_screen_update_list()) mode_stack_set(memo_screen_next_step);
            else advance = 0;
            break;
        case 8:
            if (memo_entry_table[memo_screen_selected_entry][3] != 92 && memo_screen_selected_entry != 75) {
                mode_stack_set(9);
                memo_screen_picture_brightness = 1.0f;
            } else {
                mode_stack_set(10);
                memo_screen_picture_brightness = 0.0f;
            }
            break;
        case 9:
            if (memo_screen_fade_to_text()) mode_stack_set(memo_screen_next_step);
            else advance = 0;
            break;
        case 10:
            memo_screen_show_text();
            mode_stack_set(11);
            break;
        case 11:
            if (memo_screen_update_text()) mode_stack_set(memo_screen_next_step);
            else advance = 0;
            break;
        case 12:
            memo_screen_close();
            advance = 0;
            done = 1;
            break;
        }
    } while (advance);
    mode_stack_pop();
    return done;
}

int memo_get_collected_count(void)
{
    extern unsigned char memo_entry_table[];
    extern unsigned char event_flags_0[];
    int iVar1;
    int iVar2;
    int iVar3;

    iVar1 = 0;
    iVar2 = 0;
    iVar3 = 0;
    do {
        if ((*(unsigned *)(((int)*(short *)(memo_entry_table + iVar3) >> 5) * 4 + (int)event_flags_0) >>
                  ((int)*(short *)(memo_entry_table + iVar3) & 0x1fU) & 1) != 0) {
            iVar1 = iVar1 + 1;
        }
        iVar2 = iVar2 + 1;
        iVar3 = iVar3 + 0xc;
    } while (iVar2 < 0x4c);
    return iVar1;
}

 int memo_screen_load_messages(void) { return message_load_file(0x3); }

void memo_screen_open_list(void) {
    extern unsigned char memo_screen_next_step;
    int i;
    memo_screen_selected_entry = game_data_get_memo_index();
    memo_screen_list_cursor = memo_screen_selected_entry;
    for (i = 0; i <= memo_screen_selected_entry; i++) {
        short bit = memo_entry_table_alt[i].collected_flag;
        if (!((event_flags_0_alt[bit >> 5] >> (bit & 0x1f)) & 1)) {
            memo_screen_list_cursor--;
        }
    }
    if (memo_screen_list_cursor < 0) {
        memo_screen_list_cursor = 0;
    }
    memo_screen_list_window_offset = 0;
    if (memo_entry_table_alt[0].picture_file != memo_screen_loaded_picture_file && !screen_fade_get_state(1)) {
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
    }
    memo_screen_picture_entry = 0;
    memo_screen_next_step = 7;
}

void memo_screen_open_selected_memo(void) {
    extern char memo_screen_next_step;
    if (memo_screen_loaded_picture_file != memo_entry_picture_files[memo_screen_selected_entry].id) {
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
    }
    memo_screen_picture_entry = memo_screen_selected_entry;
    memo_screen_next_step = 8;
}

void memo_screen_prepare_picture(void)
{
    memo_screen_load_pictures(memo_screen_picture_entry);
    memo_screen_loaded_picture_file = memo_entry_picture_files_alt[memo_screen_picture_entry * 6];
    message_reset_style();
}

int memo_screen_is_fade_done(void)
{
    int result0;

    result0 = screen_fade_get_state(1);
    return ((result0 != 0) ^ 1);
}

int memo_screen_fade_in(void)
{
    int iVar1;

    iVar1 = file_server_is_request_done(0,1);
    if (iVar1 != 0) {
        iVar1 = screen_fade_get_state(4);
        if (iVar1 == 0) {
            screen_fade_start(5, 0.8f);
        }
        iVar1 = 1;
    }
    else {
        iVar1 = 0;
    }
    return iVar1;
}

#define cursor memo_screen_list_cursor
#define scroll memo_screen_list_window_offset
int memo_screen_update_list(void)
{
    extern Item memo_entry_table[];
    extern unsigned event_flags_0[];
    extern unsigned char memo_screen_show_second_text;
    extern unsigned char memo_screen_next_step;
    int count=0,i,y,changed=0;
    short visible[76];
    for(i=0;i<76;i++){
        int bit=memo_entry_table[i].collected_flag;
        if((event_flags_0[bit>>5]>>(bit&31))&1) visible[count++]=i;
    }
    if(pad_is_action_on_in_mode(0,0,1,1)){
        memo_screen_show_second_text=0;
        memo_screen_next_step=3;
        changed=1;
    }else if(pad_is_action_on_in_mode(0,0,1,2)){
        memo_screen_next_step=12;
        changed=1;
    }else if(pad_config_is_action_repeated(20)){
        cursor--;
        if(cursor<0) cursor=count-1;
        scroll++;
        if(scroll>3) scroll=3;
        sound_se_play(10000, 1.0f, 0.0f);
    }else if(pad_config_is_action_repeated(23)){
        cursor++;
        if(cursor>=count) cursor=0;
        scroll--;
        if(scroll< -3) scroll=-3;
        sound_se_play(10000, 1.0f, 0.0f);
    }
    memo_screen_selected_entry=visible[cursor];
    game_data_set_memo_index(memo_screen_selected_entry);
    memo_screen_draw_picture(0.75f);
    message_reset_style();
    if(count<12){
        for(i=0;i<count;i++){
            y=256-count*16+i*32;
            message_draw(message_get_item_file(),MESSAGE(i),256,y);
            if(i==cursor) memo_screen_draw_cursor(MESSAGE(i),y);
        }
    }else{
        for(i=0;i<13;i++){
            int row=i+(cursor+scroll-6);
            int alpha;
            if(row<0) row+=count;
            if(row>=count) row-=count;
            y=48+i*32;
            switch(i){
            default: alpha=128; break;
            case 2: case 10: alpha=64; break;
            case 1: case 11: alpha=32; break;
            case 0: case 12: alpha=16; break;
            }
            message_set_alpha(alpha);
            message_draw(message_get_item_file(),MESSAGE(row),256,y);
            if(row==cursor) memo_screen_draw_cursor(MESSAGE(row),y);
        }
    }
    return changed;
}
#undef cursor
#undef scroll

int memo_screen_fade_to_text(void) {
    extern E2ebbf0 memo_entry_text_messages[];
    extern unsigned char memo_screen_next_step;
    int s0;
    memo_screen_picture_brightness += frame_get_seconds() / 1.5f;
    if (memo_screen_picture_brightness > 1.0f) {
        memo_screen_picture_brightness = 1.0f;
    }
    memo_screen_draw_picture(0.5f + 0.5f * memo_screen_picture_brightness);
    deferred_callback_add(&memo_screen_draw_overlay_alt, 0, 1);
    s0 = pad_is_action_on_in_mode(0, 0, 1, 1);
    if (s0 | pad_is_action_on_in_mode(0, 0, 1, 2)) {
        if (memo_entry_text_messages[memo_screen_selected_entry].f0 != -1) {
            memo_screen_next_step = 10;
        } else {
            memo_screen_next_step = 2;
        }
        return 1;
    }
    return 0;
}

void memo_screen_show_text(void)
{
    extern unsigned char memo_entry_text_messages[];
    extern signed char memo_screen_show_second_text;
    short uVar2;

    uVar2 = *(short *)(memo_entry_text_messages + memo_screen_selected_entry * 0xc);
    if ((memo_screen_selected_entry == 0x4b) && (memo_screen_show_second_text != '\0')) {
        uVar2 = 0x7a;
    }
    message_show(message_get_item_file(), (unsigned short)uVar2);
}

int memo_screen_update_text(void) {
    extern unsigned char memo_screen_next_step;
    memo_screen_picture_brightness -= frame_get_seconds() / 1.5f;
    if (memo_screen_picture_brightness < 0.0f) {
        memo_screen_picture_brightness = 0.0f;
    }
    memo_screen_draw_picture(0.5f + 0.5f * memo_screen_picture_brightness);
    deferred_callback_add(D_002EC040, 0, 1);
    if (message_get_choice() != -1) {
        memo_screen_next_step = 2;
        if (memo_screen_selected_entry == 0x4B && memo_screen_show_second_text_alt == 0) {
            memo_screen_next_step = 9;
            memo_screen_show_second_text_alt++;
        }
        message_reset_style();
        return 1;
    }
    return 0;
}

void memo_screen_close(void)
{
    int iVar1;
    float fVar2;

    sound_menu_open_hook_empty(0);
    iVar1 = file_server_is_request_done(0,1);
    if (iVar1 != 0) {
        fVar2 = 0.8f;
    }
    else {
        fVar2 = 1.2f;
    }
    screen_fade_start(3, fVar2);
}

int memo_screen_load_pictures(int arg0) {
    int ret;
    int e;
    ret = picture_load_to_buffer(memo_entry_table_alt[arg0].picture_file, 0);
    e = memo_entry_table_alt[arg0].overlay_picture_file;
    if (e != 0) {
        ret |= picture_load_to_buffer((short)e, 4);
    }
    return ret;
}

void memo_screen_draw_picture(float arg0)
{
    unsigned char level;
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
    level = (unsigned char)(int)(arg0 * 128.0f);
    shade->color[0] = level;
    shade->color[1] = level;
    shade->color[2] = level;
    shade->flags |= 0x10;
    picture_queue_draw(shade);
}

void memo_screen_draw_overlay(void) {
    Info info;

    if (memo_entry_picture_files[memo_screen_selected_entry].id_2 == 0) {
        return;
    }
    info.a = (int)picture_get_buffer(4);
    info.b = -1;
    info.c = -1;
    info.d = 2;
    picture_upload(&info);
    switch (memo_entry_picture_files[memo_screen_selected_entry].id_2) {
    case 0x43:
        memo_screen_draw_riddle_cards();
        break;
    case 0x21:
        memo_screen_draw_code_digits();
        break;
    }
}

void memo_screen_draw_cursor(int a0, int a1) {
    int buf[8];
    int half;
    Sprite *s;
    message_get_line_widths(buf, (void *)(message_get_entry(message_get_item_file(), (unsigned short)a0)));
    half = (buf[0] >> 1) + 4;
    s = picture_get_sprite(2);
    memory_clear(s, 0x44);
    s->order = 4;
    s->corner[0][0] = (-half) << 4;
    s->corner[0][1] = (a1 - 0x100) << 4;
    s->corner[1][0] = half << 4;
    s->corner[1][1] = (a1 - 0xe0) << 4;
    s->flags |= 2;
    (*(signed char *)&s->color) = 0x20;
    (*(signed char *)&s->color[1]) = 0x60;
    (*(signed char *)&s->color[2]) = 0x20;
    s->flags |= 0x10;
    (*(signed char *)&s->color[3]) = 0x40;
    s->blend[0] = 0;
    s->blend[1] = 1;
    s->blend[2] = 0;
    s->blend[3] = 1;
    s->blend_fix = 0x80;
    s->flags |= 0x20;
    picture_queue_draw(s);
}

static inline void set_symbol_rect(Tile *tile, int left, int top, int right, int bottom)
{
    tile->x0 = left * 16;
    tile->y0 = top;
    tile->x1 = right * 16;
    tile->y1 = top;
    tile->flags |= 2;
    tile->x2 = left * 16;
    tile->y2 = bottom;
    tile->x3 = right * 16;
    tile->y3 = bottom;
    tile->flags |= 128;
}
void memo_screen_draw_riddle_card(Menu *menu,int index)
{
    int j;
    Tile *tile;
    int slot,id,left,right,start,i;
    slot=0;
    if(!index || !menu->selected[index-1]) return;
    id=menu->selected[index-1];
    start=(index-1)*3;
    left=(index-1)*42-108;
    right=left+48;
    tile=&menu->tiles[start+1];
    PREPARE(tile);
    tile->u0=(id-1)*48*16;
    tile->v0=0;
    tile->u1=id*48*16;
    tile->v1=304*16;
    POSITION(tile,left,right,-148,156,3);
    if(menu->phase<2){
        for(i=0;i<5;i++){
            if(id==menu->order[i]){
                slot=i;
                break;
            }
        }
        for(j=0;j<2;j++){
            int code,x0,u,v,x1;
            unsigned int top;
            if(!j && slot==0) continue;
            if(j && slot==4) continue;
            code=menu->overlays[slot+j];
            u=(code%5)*48+240+((1-j)*48)/2;
            v=(code/5)*144;
            x0=left+(j*48)/2;
            x1=x0+24;
            tile=&menu->tiles[j+(start+2)];
            PREPARE(tile);
            tile->u0=u*16;
            tile->v0=v*16;
            tile->u1=(u+24)*16;
            tile->v1=(v+144)*16;
            tile->flags &= ~8;
            tile->flags |= 4;
            set_symbol_rect(tile, x0, top = 12u * 16u, x1, 156 * 16);
            tile->layer = 4;
            picture_draw(tile);
        }
    }
}

void memo_screen_draw_riddle_cards(void)
{
    extern DrawBank event_flags_0;
    Draw draw;
    DrawBank *bank;
    int i;

    memory_clear(&draw, sizeof(draw));
    bank = &event_flags_0;
    draw.enabled = game_data_get_riddle_level();
    for (i = 0; i < 4; i++)
        draw.extras[3 - i] = (bank->bookshelf_door_code >> (i * 4)) & 0xf;
    for (i = 0; i < 5; i++) {
        draw.values[4 - i] = (bank->bookshelf_order >> (i * 4)) & 0xf;
        draw.entries[4 - i] = (bank->bookshelf_slots >> (i * 4)) & 0xf;
    }
    for (i = 0; i < 5; i++) {
        if (draw.entries[i] != 0 && (draw.enabled || draw.entries[i] == 1 || draw.entries[i] == 3))
            draw.count++;
    }
    for (i = 0; i < 5; i++)
        memo_screen_draw_riddle_card((Menu *)&draw, i + 1);
}

void memo_screen_draw_code_digits(void)
{
    extern State event_flags_0;
    Upload upload;
    SpriteView s;
    State *state = &event_flags_0;
    int i;
    Placement *p;
    upload.image = picture_get_buffer(4);
    upload.base = -1;
    upload.clut = -1;
    upload.order = 2;
    picture_upload(&upload);
    p = memo_screen_code_digit_positions;
    for (i = 0; i < 4; ++i, ++p) {
        /* Original R5900 variable shift uses the low five bits. Not portable to C hosts. */
        int digit = (state->keypad_code >> ((11 - i) * 4)) & 15;
        int u = (digit % 5) * 48, v = (digit / 5) * 112;
        int x, y, right, bottom;
        x = p->x - 256;
        right = x + 48;
        y = p->y - 256;
        bottom = y + 112;
        memory_clear(&s, sizeof(s));
        s.image = picture_get_buffer(4);
        s.base = -1;
        s.clut = -1;
        s.flags |= 1;
        s.a = 128;
        s.blend[0] = 0;
        s.blend[1] = 1;
        s.blend[3] = 1;
        s.blend[2] = 0;
        s.blend[4] = 0;
        s.flags |= 32;
        s.u0.uv = u * 16;
        s.v0.uv = v * 16;
        s.u1.uv = (u + 48) * 16;
        s.v1.uv = (v + 112) * 16;
        s.flags &= ~8;
        s.flags |= 4;
        s.x0 = x * 16;
        s.y0 = y * 16;
        s.y1 = y * 16;
        s.x1 = right * 16;
        s.flags |= 2;
        s.x2 = x * 16;
        s.x3 = right * 16;
        s.y2 = bottom * 16;
        s.y3 = bottom * 16;
        s.flags |= 128;
        s.order = 3;
        picture_draw(&s);
    }
}
