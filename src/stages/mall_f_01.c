/* Stage file mall_f_01. */

#include "sprite.h"
#include "vector.h"
#include "ps2-helpers/ee-matrix-v1.h"
#include "stages/mall_f_01.h"
#include "game/cutscene/cutscene_play.h"
#include "game/effect/mall_f_01_screen_track.h"
#include "game/effect/screen_fade.h"
#include "game/event/event_common.h"
#include "game/event/event_main.h"
#include "game/file/file_server_requests.h"
#include "game/graphics/picture_2d.h"
#include "game/input/cursor_hit_areas.h"
#include "game/input/pad_manager.h"
#include "game/input/screen_cursor.h"
#include "game/inventory/inventory.h"
#include "game/item/item_popup.h"
#include "game/main/frame_time.h"
#include "game/main/global_flags.h"
#include "game/main/mode_stack.h"
#include "game/main/result_statistics.h"
#include "game/map/room_lookup.h"
#include "game/memory/memory_segments.h"
#include "game/menu/message_file.h"
#include "game/menu/message_text.h"
#include "game/player/player_access.h"
#include "game/sound/sd_sound_control.h"
#include "game/stage/scene_environment.h"

typedef struct Slot Slot;
typedef struct Keypad Keypad;

#define CHECK(n) ((event_flags_0[(n) >> 5] >> ((n) & 31)) & 1)
#define SET(n) (event_flags_0[(n) >> 5] |= 1u << ((n) & 31))
#define CLEAR(n) (event_flags_0[(n) >> 5] &= ~(1u << ((n) & 31)))

typedef struct { float time; int cue; } Cue;
/* math_random_int returns a masked nonnegative 31-bit integer. */
typedef struct { float time; void *data; } Cue_f6d820;
typedef struct {
    unsigned char before[12];
    short xy[4];
    unsigned char middle[24];
    unsigned char red,green,blue;
    unsigned char after[17];
    short depth,flags;
} Packet;

/* Stage sprite fields inferred from write sizes and fixed-point coordinates.
   Assumes valid indices, finite animation values and in-range dimensions. */

/* Provisional board matching the adjacent puzzle set-up. Book is one-based. */
typedef struct {
    char header[32];
    Sprite images[40];
    int order[5], slots[5], code[4], icons[5];
    int step,count,active,mode,selected,message,index;
    float phase;
} Board;
/* Provisional puzzle selection, cursor and message layout. */
struct Keypad {
    unsigned char work[2208];
    int step;
    float timer;
    int digit;
    unsigned int code;
    unsigned int entered;
    char reserved8b4[0x20c];
    int order[5];
    int slots[5];
    int code_ae8[4];
    int icons[5];
    int step_b0c;
    int count;
    int active;
    int mode;
    int selected;
    int message;
    int index;
    float phase;
};
typedef struct { unsigned flags[160], bookshelf_slots, bookshelf_order, bookshelf_door_code; } Puzzle;
typedef struct { void *texture; int first,last; short layer,reserved; } Texture;
typedef struct { Texture tex[2]; Sprite images[32]; int step,mode,index; unsigned code; } Board_f6f300;
/* Each of the ten keypad buttons occupies seven words.
   The first word is its digit. The remaining fields are placement data. */
struct Slot {
    int digit;
    int picture_x;
    int picture_y;
    int area_x;
    int area_y;
    int area_width;
    int area_height;
};

typedef struct {
    int item, flag, background_part, map_part, locator, message;
} Display;

extern int message_draw_page(void *, int);
extern int event_play_cutscene(void *,void *);
extern void event_get_locator_matrices(const Matrix **, int *, int);
extern void picture_draw(void *);
extern void picture_upload(Sprite *);
extern unsigned char game_data_get_riddle_level(void);
extern int game_data_is_extra_available(int);
extern unsigned math_random_int(void);
extern float math_random_float(void);
extern void memory_clear(void *,int);
extern void collision_add_dynamic_walls(const void *);
extern int scene_set_ambient_color(const Vector *);
extern void background_part_set_matrix(int, const Matrix *);
extern void light_add_point_character(const Vector *, const Vector *, const Vector *, int);
extern void deferred_callback_add(void *, void *, int);
extern int placed_bait_spawn(Vector *);
extern int cursor_areas_add(unsigned short, float, float, float, float);
extern unsigned event_flags_0[];
extern unsigned event_flags_32;
extern unsigned event_flags_96;
extern unsigned event_flags_128;
extern unsigned event_flags_1408;
extern unsigned event_flags_1536;
extern unsigned event_flags_2592;
extern unsigned mall_f_01_bookshelf_slot_digits;
extern struct { char work[0x200]; unsigned flags[64]; } inventory_state;
extern unsigned inventory_owned_items_32;
extern void mall_f_01_bookshelf_draw_shelf_book(Board *e,int book);
extern void mall_f_01_bookshelf_draw_held_book(Board *e,int book);
extern char mall_f_01_bookshelf_draw_alt;
extern unsigned short mall_f_01_bookshelf_get_cursor_area(void);
extern int mall_f_01_bookshelf_update_input(Keypad *board);
extern void mall_f_01_bookshelf_init(Keypad *event, int id);
extern void mall_f_01_keypad_draw_button(Board_f6f300 *e,int key);
extern unsigned short mall_f_01_keypad_get_cursor_area(void);
extern int mall_f_01_keypad_update_input(Keypad *p);
extern const char mall_f_01_anthology_1_4_dynamic_walls[];
extern const char mall_f_01_anthology_2_3_5_dynamic_walls[];
extern Cue mall_f_01_tongs_vibration_cues[];
extern char mall_f_01_tongs_cutscene_record[];
extern char mall_f_01_tongs_cutscene_fades[];
extern Cue_f6d820 mall_f_01_claudia_scene_random_vibrations[];
extern char mall_f_01_claudia_cutscene_record[];
extern char mall_f_01_claudia_cutscene_fades[];
extern char mall_f_01_cutscene_13_record[];
extern char mall_f_01_cutscene_13_fades[];
extern int mall_f_01_bookshelf_books_shifted_base[][6];
extern Display mall_f_01_bookshelf_anthology_table[5];
extern int mall_f_01_beam_saber_step;
extern int mall_f_01_elevator_step;
extern float mall_f_01_elevator_elapsed_seconds;
extern int mall_f_01_tong_key_fade_message_was_shown;
extern int mall_f_01_tong_key_fade_step;
extern int mall_f_01_tong_key_step;
extern float mall_f_01_claudia_scene_next_vibration_frame;
extern int mall_f_01_claudia_scene_is_started;
extern Cue *mall_f_01_tongs_vibration_cue;
extern int mall_f_01_tongs_scene_step;

static inline void bookSlot(unsigned short slot, float x, float y, float width, float height)
{
    cursor_areas_add(slot, x, y, width, height);
}
static inline void placeRight(int i)
{
    bookSlot(i + 6, 376 + i * 24, 280.0f, 24.0f, 120.0f);
}
void mall_f_01_bookshelf_init(Keypad *event, int id)
{
    int i;
    Puzzle *p;
    memory_clear(event, sizeof(*event));
    p = (Puzzle *)event_flags_0;
    event->mode = game_data_get_riddle_level();
    switch (event->mode) {
    case 0:
        SET(1434);
        break;
    case 1:
        if (CHECK(1435)) {
            CLEAR(1435);
            SET(1436);
        }
        break;
    case 2: case 3:
        if (CHECK(1437)) {
            CLEAR(1437);
            SET(1438);
        }
        break;
    }
    for (i = 0; i < 4; ++i) event->code_ae8[3 - i] = (p->bookshelf_door_code >> (i * 4)) & 15;
    for (i = 0; i < 5; ++i) {
        event->order[4 - i] = (p->bookshelf_order >> (i * 4)) & 15;
        event->slots[4 - i] = (p->bookshelf_slots >> (i * 4)) & 15;
    }
    for (i = 0; i < 5; ++i) {
        if (event->slots[i] && (event->mode || event->slots[i] == 1 || event->slots[i] == 3))
            event->count++;
    }
    if (id || event->count) {
        event->active = 3;
        if ((!event->mode && event->count == 2) || (event->mode >= 0 && event->count == 5))
            event->message = 55;
        else event->message = 54;
    } else event->active = 0;
    if (event->active) {
        for (i = 0; i < 5; ++i) {
            int bit = mall_f_01_bookshelf_anthology_table[i].item;
            if ((inventory_state.flags[bit >> 5] >> (bit & 31)) & 1) {
                event->icons[i] = i + 1;
                if (id && id == mall_f_01_bookshelf_anthology_table[i].item) event->selected = i + 1;
            } else event->icons[i] = 0;
        }
        screen_cursor_init();
        screen_cursor_set_icon(8);
        cursor_areas_clear();
        for (i = 0; i < 5; ++i) {
            if (!event->mode && (event->slots[i] == 2 || event->slots[i] == 4 || event->slots[i] == 5)) continue;
            cursor_areas_add(i + 1, 151 + i * 42, 120.0f, 42.0f, 280.0f);
        }
        for (i = 0; i < 5; ++i) {
            if (!event->mode && (i == 1 || i == 3 || i == 4)) continue;
            placeRight(i);
        }
    }
}

int mall_f_01_play_cutscene_06_tongs(void)
{
    int sRet;
    switch(mall_f_01_tongs_scene_step) {
    case 0:
        screen_fade_start(3,0.3f);
        global_flag_set(7);
        ++mall_f_01_tongs_scene_step;
    case 1:
        if (!screen_fade_get_state(2)) return 0;
        event_flags_32 |= 0x200;
        mall_f_01_tongs_vibration_cue=mall_f_01_tongs_vibration_cues;
        ++mall_f_01_tongs_scene_step;
        break;
    }
    sRet=event_play_cutscene(mall_f_01_tongs_cutscene_record,mall_f_01_tongs_cutscene_fades);
    if(!sRet) {
        float frame=cutscene_get_frame();
        for (; !(mall_f_01_tongs_vibration_cue->time <= 0.0f); ++mall_f_01_tongs_vibration_cue) {
            if (!(mall_f_01_tongs_vibration_cue->time <= frame)) break;
            pad_vibration_play(0, 1.0f, (void *)mall_f_01_tongs_vibration_cue->cue);
        }
        return 0;
    }
    event_flags_32 &= ~0x200u;
    screen_fade_start(5,0.5f);
    pad_vibration_stop(0);
    if ((event_flags_2592 >> 1) & 1) event_flags_2592 |= 4;
    return 1;
}

int mall_f_01_play_cutscene_07_claudia(void)
{
    int result = event_play_cutscene(mall_f_01_claudia_cutscene_record, mall_f_01_claudia_cutscene_fades);
    if (!mall_f_01_claudia_scene_is_started) {
        mall_f_01_reset_screen_track();
        mall_f_01_claudia_scene_is_started = 1;
        mall_f_01_claudia_scene_next_vibration_frame = (int)math_random_int() % 30 + 1940;
    } else if (cutscene_get_frame() > 0.0f) {
        float now = cutscene_get_frame();
        if (now >= 1940.0f && now <= 2600.0f && mall_f_01_claudia_scene_next_vibration_frame <= now) {
            Cue_f6d820 *cue = mall_f_01_claudia_scene_random_vibrations;
            int index = (int)math_random_int() % 4;
            while (index) {
                --index;
                ++cue;
            }
            pad_vibration_play(0, 1.0f, (void *)cue->data);
            mall_f_01_claudia_scene_next_vibration_frame = 15.0f + now + 30.0f * math_random_float();
        }
        mall_f_01_update_screen_track();
    }
    if (result) {
        if (cutscene_was_skipped())
            sound_stream_play(0x272c, 3, 1, 1.0f);
        screen_fade_start(5, 0.5f);
        mall_f_01_end_screen_track();
        pad_vibration_stop(0);
    }
    return result;
}

int mall_f_01_play_cutscene_13(void)
{
    int result=event_play_cutscene(mall_f_01_cutscene_13_record,mall_f_01_cutscene_13_fades);
    if(result) screen_fade_start(5,0.5f);
    return result;
}

int mall_f_01_take_beam_saber(void)
{
    if (!((event_flags_96 >> 24) & 1)) {
        mall_f_01_beam_saber_step = 0;
        event_reset_message();
        event_flags_96 |= 1u << 24;
        item_popup_load(5);
        player_request_event_action(2);
    }
    switch (mall_f_01_beam_saber_step) {
    case 0:
        if (!event_show_message(0x32))
            return 0;
        if (event_is_cancel_requested())
            goto finish;
        event_reset_message();
        sound_se_play(0x2b21, 1.0f, 0.0f);
        inventory_add_item(5);
        event_flags_96 |= 1u << 25;
        item_popup_show(5, 0.2f);
        ++mall_f_01_beam_saber_step;
        break;
    }
    if (!event_show_message(0x48))
        return 0;
    item_popup_hide(0.2f);
finish:
    event_flags_96 &= ~(1u << 24);
    player_request_event_action(0);
    return 1;
}

int mall_f_01_view_key_under_table(void)
{
    extern int game_data_get_riddle_level(void);
    int text, item;
    mode_stack_push();
    if (!mode_stack_get()) player_request_event_action(2);
    mode_stack_pop();
    if ((event_flags_96 >> 27) & 1) {
        text = 0x3d;
        item = 0x30;
    } else {
        text = 0x3e;
        if (((inventory_owned_items_32 >> 5) & 1) && !(unsigned char)game_data_get_riddle_level())
            item = 0x2f;
        else
            item = 0x2e;
        if (!((event_flags_2592 >> 1) & 1))
            event_flags_2592 |= 2;
    }
    if (!event_show_picture_with_message(text, item)) return 0;
    player_request_event_action(0);
    return 1;
}

int mall_f_01_view_bookshelf_hint(void)
{
    int item,scene;
    mode_stack_push();
    if (!mode_stack_get()) player_request_event_action(2);
    mode_stack_pop();
    if (game_data_get_riddle_level()==1) {
        item=0x42;
        scene=0x33;
        if (!((event_flags_1408>>27)&1) && !((event_flags_1408>>28)&1)) event_flags_1408 |= 0x8000000;
    } else {
        item=0x41;
        scene=0x34;
        if (!((event_flags_1408>>29)&1) && !((event_flags_1408>>30)&1)) event_flags_1408 |= 0x20000000;
    }
    if(!event_show_picture_with_message(item,scene)) return 0;
    player_request_event_action(0);
    return 1;
}

void mall_f_01_bookshelf_draw_frame(void)
{
    Packet p;
    short *flags,*x0,*y0,*x1,*y1;
    short left,top,right;
    memory_clear(&p,sizeof(p));
    flags=&p.flags;
    *flags|=0x200;
    p.blue=255;
    p.red=0;
    p.green=0;
    *flags|=0x10;
    p.depth=6;
    left=0x700;
    *(x0=&p.xy[0])=left;
    top=0x100;
    *(y0=&p.xy[1])=top;
    right=0xf80;
    *(x1=&p.xy[2])=right;
    *(y1=&p.xy[3])=top;
    *flags|=2;
    picture_draw(&p);

    *x0=0xf80;
    *y0=0x100;
    *x1=0xf80;
    *y1=0x980;
    *flags|=2;
    picture_draw(&p);

    *x0=0xf80;
    *y0=0x980;
    *x1=0x700;
    *y1=0x980;
    *flags|=2;
    picture_draw(&p);

    *x0=0x700;
    *y0=0x980;
    *x1=0x700;
    *y1=0x100;
    *flags|=2;
    picture_draw(&p);
}

void mall_f_01_bookshelf_draw_background(Sprite *a)
{
    Sprite *b=(Sprite *)((char *)a+0x20);
    a->texture=(int)picture_get_buffer(1);
    a->unk04=-1;
    a->clut=-1;
    a->corner[0][0]=0;
    picture_upload(a);
    memory_clear(b,sizeof(*b));
    b->texture=(int)picture_get_buffer(1);
    b->unk04=-1;
    b->clut=-1;
    b->flags|=1;
    b->order=1;
    picture_draw(b);
}

void mall_f_01_bookshelf_upload_sprites(char *p)
{
    Sprite *e=(Sprite *)(p+16);
    e->texture=(int)picture_get_buffer(0);
    e->unk04=-1;
    e->clut=-1;
    e->corner[0][0]=2;
    picture_upload(e);
}

static inline void set_rect(Sprite *d, int l, int t, int r, int b)
{
    d->corner[0][0]=l*16;
    d->corner[0][1]=t*16;
    d->corner[1][0]=r*16;
    d->corner[1][1]=t*16;
    d->flags|=2;
    d->corner[2][0]=l*16;
    d->corner[2][1]=b*16;
    d->corner[3][0]=r*16;
    d->corner[3][1]=b*16;
    d->flags|=128;
}
static inline void set_symbol_rect(Sprite *d, int l, int t, int r, int b)
{
    d->corner[0][0]=l*16;
    d->corner[0][1]=t;
    d->corner[1][0]=r*16;
    d->corner[1][1]=t;
    d->flags|=2;
    d->corner[2][0]=l*16;
    d->corner[2][1]=b*16;
    d->corner[3][0]=r*16;
    d->corner[3][1]=b*16;
    d->flags|=128;
}
void mall_f_01_bookshelf_draw_shelf_book(Board *e,int book)
{
    Sprite *d;
    int j;
    int order=0;
    int id,left,right,base,i;
    if(!book || !(id=e->slots[book-1])) return;
    base=(book-1)*3;
    left=(book-1)*42-108;
    right=left+48;
    d=&e->images[base+1];
    memory_clear(d,sizeof(*d));
    (*(void **)&d->texture)=picture_get_buffer(0);
    d->unk04=-1;
    d->clut=-1;
    d->flags|=1;
    d->color[3]=128;
    ((unsigned char *)&d->blend)[0]=0;
    ((unsigned char *)&d->blend)[1]=1;
    ((unsigned char *)&d->blend)[2]=0;
    ((unsigned char *)&d->blend)[3]=1;
    ((unsigned char *)&d->blend)[4]=0;
    d->flags|=32;
    d->coordinate[0]=(id-1)*768;
    d->coordinate[1]=0;
    d->coordinate[2]=id*768;
    d->coordinate[3]=4864;
    d->flags&=~8;
    d->flags|=4;
    set_rect(d,left,-148,right,156);
    d->order=3;
    picture_draw(d);
    if(e->mode>1) return;
    for(i=0;i<5;i++){
        if(id==e->order[i]){
            order=i;
            break;
        }
    }
    for(j=0;j<2;j++){
        int digit,x,u,v,x2;
        unsigned int top;

        if(!j && !order) continue;
        if(j && order==4) continue;
        digit=e->code[order+j-1];
        u=(digit%5)*48+240+(1-j)*48/2;
        v=(digit/5)*144;
        x=left+j*48/2;
        x2=x+24;
        d=&e->images[j+(base+2)];
        memory_clear(d,sizeof(*d));
        (*(void **)&d->texture)=picture_get_buffer(0);
        d->unk04=-1;
        d->clut=-1;
        d->flags|=1;
        d->color[3]=128;
        ((unsigned char *)&d->blend)[0]=0;
        ((unsigned char *)&d->blend)[1]=1;
        ((unsigned char *)&d->blend)[2]=0;
        ((unsigned char *)&d->blend)[3]=1;
        ((unsigned char *)&d->blend)[4]=0;
        d->flags|=32;
        d->coordinate[0]=u*16;
        d->coordinate[1]=v*16;
        d->coordinate[2]=(u+24)*16;
        d->coordinate[3]=(v+144)*16;
        d->flags&=~8;
        d->flags|=4;

        set_symbol_rect(d,x,top = 12u * 16u,x2,156);
        d->order=4;
        picture_draw(d);
    }
}

void mall_f_01_bookshelf_draw_held_book(Board *e,int book)
{
    int left,top,right,bottom,alpha;
    Sprite *d;
    if(!book || !e->icons[book-1]) return;
    if(e->selected==book){
        float t=e->phase;
        float glow;
        if(t<0.5f) glow=64.0f*(0.5f-t)/0.5f;
        else glow=64.0f*(t-0.5f)/0.5f;
        alpha=64.0f+glow;
    } else alpha=128;
    left=120+(book-1)*24;
    top=48;
    if(e->selected==book) top-=24;
    right=left+24;
    bottom=top+96;
    d=&e->images[book+32];
    memory_clear(d,sizeof(*d));
    (*(void **)&d->texture)=picture_get_buffer(0);
    d->unk04=-1;
    d->clut=-1;
    d->flags|=1;
    d->color[3]=alpha;
    ((unsigned char *)&d->blend)[0]=0;
    ((unsigned char *)&d->blend)[1]=1;
    ((unsigned char *)&d->blend)[2]=0;
    ((unsigned char *)&d->blend)[3]=1;
    ((unsigned char *)&d->blend)[4]=0;
    d->flags|=32;
    d->coordinate[0]=(book-1)*768;
    d->coordinate[1]=0;
    d->coordinate[2]=book*768;
    d->coordinate[3]=4864;
    d->flags&=~8;
    d->flags|=4;
    d->corner[0][0]=left*16;
    d->corner[0][1]=top*16;
    d->corner[1][0]=right*16;
    d->corner[1][1]=top*16;
    d->flags|=2;
    d->corner[2][0]=left*16;
    d->corner[2][1]=bottom*16;
    d->corner[3][0]=right*16;
    d->corner[3][1]=bottom*16;
    d->flags|=128;
    d->order=5;
    picture_draw(d);
}

void mall_f_01_bookshelf_draw(char *p)
{
    int i, offset;
    mall_f_01_bookshelf_draw_background((Sprite *)p);
    mall_f_01_bookshelf_upload_sprites(p);
    for(i=0;i<5;++i) mall_f_01_bookshelf_draw_shelf_book((Board *)p,i+1);
    for(i=0;i<5;++i) mall_f_01_bookshelf_draw_held_book((Board *)p,i+1);
    for(i=0,offset=0;i<5;++i,offset+=4) {
        if (*(int *)(p+offset+0xaf8)) { mall_f_01_bookshelf_draw_frame(); break; }
    }
}

 void mall_f_01_bookshelf_queue_draw(void *board) { deferred_callback_add(&mall_f_01_bookshelf_draw_alt, board, 1); }

 unsigned short mall_f_01_bookshelf_get_cursor_area(void) { float a,b; cursor_get_position(&a,&b); return cursor_areas_find_at(a,b); }

int mall_f_01_bookshelf_update_input(Keypad *board)
{
    extern int mall_f_01_bookshelf_get_cursor_area(void);
    int pos, msg;
    void *text;
    if (!board->active) {
        if (!event_show_message(board->mode == 0 ? 56 : 53)) return 0;
        return 1;
    }
    game_data_add_play_time();
    if (board->selected) {
        board->phase += frame_get_seconds();
        if (board->phase > 1.0f) board->phase = 0.0f;
    } else board->phase = 0.0f;
    pos = mall_f_01_bookshelf_get_cursor_area();
    if (pad_is_action_on_in_mode(0, 0, 1, 2)) {
        if (board->selected) board->selected = 0;
        else {
            message_reset_style();
            return 1;
        }
    }
    if (board->selected) board->message = mall_f_01_bookshelf_books_shifted_base[board->selected][0];
    else if (pos > 0 && pos < 6 && board->slots[pos - 1])
        board->message = mall_f_01_bookshelf_books_shifted_base[board->slots[pos - 1]][0];
    else if (pos > 5 && board->icons[pos - 6])
        board->message = mall_f_01_bookshelf_books_shifted_base[pos - 5][0];
    else board->message = 0;
    message_reset_style();
    msg = board->message;
    if (msg) {
        text = message_get_entry(message_get_common_file(), msg);
        message_draw_page(&text, 0);
    }
    if (!pad_is_action_on_in_mode(0, 0, 1, 1) || !pos) return 0;
    {
        if (pos < 6) {
            int old = board->slots[pos - 1];
            board->slots[pos - 1] = board->selected;
            if (board->selected) {
                sound_se_play(0x2f45, 1.0f, 0.0f);
                board->icons[board->selected - 1] = 0;
                board->selected = 0;
            }
            if (old) board->icons[old - 1] = old;
        } else if (board->icons[pos - 6]) {
            if (board->selected == pos - 5) board->selected = 0;
            else board->selected = pos - 5;
        }
    }
    return 0;
}

/* SH3_RODATA 0x01f72b00 */
int mall_f_01_run_bookshelf(int id)
{
    int i;
    Keypad *event = memory_segment_get_address(9);
    if (!CHECK(132)) {
        SET(132);
        mall_f_01_bookshelf_init(event, id);
        player_request_event_action(2);
    }
    switch (event->step_b0c) {
    case 0:
        event_reset_background_dim();
        event_start_screen_mode();
        picture_load_to_buffer(68, 1);
        picture_load_to_buffer(67, 0);
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        event->step_b0c = 1;
    case 1:
        if (!file_server_is_request_done(0, 1)) break;
        if (!screen_fade_get_state(2)) break;
        screen_fade_start(5, 0.8f);
        event->step_b0c = 2;
        break;
    case 2:
        mall_f_01_bookshelf_queue_draw(event);
        if (screen_fade_get_state(4)) {
            if (!event->active) event->step_b0c = 4;
            else event->step_b0c = 3;
        }
        break;
    case 3:
        mall_f_01_bookshelf_queue_draw(event);
        if (event_show_message(event->message)) {
            event_reset_message();
            event->message = 0;
            event->step_b0c = 4;
        }
        break;
    case 4:
        if (event->active) screen_cursor_update();
        if (mall_f_01_bookshelf_update_input(event)) event->step_b0c = 5;
        mall_f_01_bookshelf_queue_draw(event);
        break;
    case 5:
        mall_f_01_bookshelf_queue_draw(event);
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        if (screen_fade_get_state(2)) event->step_b0c = 6;
        break;
    default:
        for (i = 0; i < 5; i++) {
            mall_f_01_bookshelf_slot_digits <<= 4;
            mall_f_01_bookshelf_slot_digits += event->slots[i];
            if (event->active) {
                if (event->icons[i]) {
                    int bit = mall_f_01_bookshelf_anthology_table[i].item;
                    inventory_state.flags[bit >> 5] |= 1u << (bit & 31);
                } else {
                    int bit = mall_f_01_bookshelf_anthology_table[i].item;
                    inventory_state.flags[bit >> 5] &= ~(1u << (bit & 31));
                }
            }
        }
        event_end_screen_mode();
        screen_fade_start(5, 0.8f);
        CLEAR(132);
        player_request_event_action(0);
        return 1;
    }
    return 0;
}

 void mall_f_01_examine_bookshelf(void) {
     mall_f_01_run_bookshelf(0); }

 void mall_f_01_shelve_anthology_1(void) {
     mall_f_01_run_bookshelf(0x27); }

 void mall_f_01_shelve_anthology_2(void) {
     mall_f_01_run_bookshelf(0x28); }

 void mall_f_01_shelve_anthology_3(void) {
     mall_f_01_run_bookshelf(0x29); }

 void mall_f_01_shelve_anthology_4(void) {
     mall_f_01_run_bookshelf(0x2a); }

 void mall_f_01_shelve_anthology_5(void) {
     mall_f_01_run_bookshelf(0x2b); }

void mall_f_01_keypad_draw_background(Sprite *a)
{
    Sprite *b=(Sprite *)((char *)a+0x20);
    a->texture=(int)picture_get_buffer(1);
    a->unk04=-1;
    a->clut=-1;
    a->corner[0][0]=0;
    picture_queue_upload(a);
    memory_clear(b,sizeof(*b));
    b->texture=(int)picture_get_buffer(1);
    b->unk04=-1;
    b->clut=-1;
    b->flags|=1;
    b->order=1;
    picture_queue_draw(b);
}

void mall_f_01_keypad_upload_sprites(char *p)
{
    Sprite *e=(Sprite *)(p+16);
    e->texture=(int)picture_get_buffer(0);
    e->unk04=-1;
    e->clut=-1;
    e->corner[0][0]=2;
    picture_queue_upload(e);
}

/* Number pad. The original accepts 10, but the ten records only have
   IDs 0..9. No match leaves p past them, so this relies on caller range. */
void mall_f_01_keypad_draw_button(Board_f6f300 *e,int key)
{
    extern Slot mall_f_01_keypad_buttons[];
    int i;
    Slot *p;
    if(key<0 || key>10) return;
    for(i=0,p=mall_f_01_keypad_buttons;i<10;i++,p++){
        if(p->digit==key) break;
    }
    {
        int digit=(p->digit+9)%10;
        int u=(digit%5)*32;
        int v=(digit/5)*48;
        int left=p->picture_x-256;
        int top=p->picture_y-256;
        int right=left+32;
        int bottom=top+48;
        Sprite *d=&e->images[key+1];
        memory_clear(d,sizeof(*d));
        (*(void **)&d->texture)=picture_get_buffer(0);
        d->unk04=-1;
        d->clut=-1;
        d->flags|=1;
        d->color[3]=128;
        ((unsigned char *)&d->blend)[0]=0;
        ((unsigned char *)&d->blend)[1]=1;
        ((unsigned char *)&d->blend)[2]=0;
        ((unsigned char *)&d->blend)[3]=1;
        ((unsigned char *)&d->blend)[4]=0;
        d->flags|=32;
        d->coordinate[0]=u*16;
        d->coordinate[1]=v*16;
        d->coordinate[2]=(u+32)*16;
        d->coordinate[3]=(v+48)*16;
        d->flags&=~8;
        d->flags|=4;
        d->corner[0][0]=left*16;
        d->corner[0][1]=top*16;
        d->corner[1][0]=right*16;
        d->corner[1][1]=top*16;
        d->flags|=2;
        d->corner[2][0]=left*16;
        d->corner[2][1]=bottom*16;
        d->corner[3][0]=right*16;
        d->corner[3][1]=bottom*16;
        d->flags|=128;
        d->order=3;
        picture_queue_draw(d);
    }
}

void mall_f_01_keypad_draw(int arg0)
{
    int iVar1;

    mall_f_01_keypad_draw_background((Sprite *)arg0);
    mall_f_01_keypad_upload_sprites((char *)arg0);
    iVar1 = 0;
    do {
        if ((iVar1 != *(int *)((int)arg0 + 0x8a8)) || (*(float *)((int)arg0 + 0x8a4) <= 0.0f)) {
            mall_f_01_keypad_draw_button((Board_f6f300 *)arg0,iVar1);
        }
        iVar1 = iVar1 + 1;
    } while (iVar1 < 10);
}

 unsigned short mall_f_01_keypad_get_cursor_area(void) { float a,b; cursor_get_position(&a,&b); return cursor_areas_find_at(a,b); }

int mall_f_01_keypad_update_input(Keypad *p)
{
    extern Slot mall_f_01_keypad_buttons[10];
    extern int mall_f_01_keypad_get_cursor_area(void);
    int hit;
    game_data_add_play_time();
    screen_cursor_update();
    if (p->timer > 0.0f) {
        p->timer -= frame_get_seconds();
        return 0;
    }
    if (p->entered == p->code)
        return 2;
    hit = mall_f_01_keypad_get_cursor_area();
    if (pad_is_action_on_in_mode(0, 0, 1, 2))
        return 1;
    if (pad_is_action_on_in_mode(0, 0, 1, 1)) {
        if (hit) {
            p->digit = mall_f_01_keypad_buttons[hit - 1].digit;
            p->entered &= ~0xf000u;
            p->entered <<= 4;
            p->entered += p->digit;
            p->timer = 0.2f;
            sound_se_play(0x2f44, 1.0f, 0.0f);
        }
    }
    return 0;
}

static inline void sendSound(int id, float volume, float pan)
{
    sound_se_play(id, volume, pan);
}
static inline void playSound(int id)
{
    sendSound(id, 1.0f, 0.0f);
}
void mall_f_01_keypad_init(int *p)
{
    extern Slot mall_f_01_keypad_buttons[];
    unsigned *state = event_flags_0;
    int i;
    Slot *e;
    screen_cursor_init();
    cursor_areas_clear();
    for (i = 0, e = mall_f_01_keypad_buttons; i < 10; ++i, ++e)
        cursor_areas_add((unsigned short)(i + 1), e->area_x, e->area_y, e->area_width, e->area_height);
    memory_clear(p, 0x8b4);
    if ((event_flags_0[4] >> 7) & 1)
        p[0x8a0 / 4] = 1;
    else {
        playSound(0x4a3c);
        p[0x8a0 / 4] = 0;
    }
    p[0x8ac / 4] = state[0x288 / 4];
    p[0x8b0 / 4] = 0xffff;
}

/* SH3_RODATA 0x01f72b20 */
int mall_f_01_run_keypad(void)
{
    Keypad *p = memory_segment_get_address(9);
    if (!CHECK(136)) {
        SET(136);
        mall_f_01_keypad_init((int *)p);
        player_request_event_action(2);
    }
    switch (p->step) {
    case 0:
        if (!event_show_message(0)) break;
        p->step = 1;
    case 1:
        event_reset_background_dim();
        picture_load_to_buffer(64, 1);
        picture_load_to_buffer(63, 0);
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        p->step = 2;
    case 2:
        if (file_server_is_request_done(0, 1) && screen_fade_get_state(2)) {
            screen_fade_start(5, 0.8f);
            event_start_screen_mode();
            p->step = 3;
        }
        break;
    case 3:
        mall_f_01_keypad_draw((int)p);
        if (screen_fade_get_state(4)) p->step = 4;
        break;
    case 4: {
        int status = mall_f_01_keypad_update_input(p);
        if (status == 2) {
            sound_se_play(0x4a3b, 1.0f, 0.0f);
            p->step = 7;
        } else if (status == 1) p->step = 5;
        mall_f_01_keypad_draw((int)p);
        break;
    }
    case 5:
        mall_f_01_keypad_draw((int)p);
        if (CHECK(134)) event_dim_background(1);
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        if (screen_fade_get_state(2)) p->step = 6;
        break;
    case 7:
        mall_f_01_keypad_draw((int)p);
        event_dim_background(1);
        if (event_show_message(1)) {
            p->step = 5;
            SET(134);
        }
        break;
    case 6: default:
        event_end_screen_mode();
        screen_fade_start(5, 0.8f);
        if (!CHECK(135)) SET(135);
        if (!CHECK(2607)) SET(2607);
        CLEAR(136);
        player_request_event_action(0);
        return 1;
    }
    return 0;
}

int mall_f_01_use_elevator(void)
{
    int result=0;
    if ((event_flags_128 >> 0xd & 1) == 0) {
        mall_f_01_elevator_elapsed_seconds = 0.0f;
        mall_f_01_elevator_step = 0;
        event_reset_message();
        event_flags_128 = event_flags_128 | 0x2000;
        screen_fade_start(3,1.5f);
        event_start_screen_mode();
        sound_se_play(0x4a59,1.0f,0.0f);
    }
    mall_f_01_elevator_elapsed_seconds += frame_get_seconds();
    switch(mall_f_01_elevator_step) {
    case 0:
        if (mall_f_01_elevator_elapsed_seconds < 0.5f) return 0;
        sound_se_play(0x4a58,1.0f,0.0f);
        ++mall_f_01_elevator_step;
        /* Fall through. */
    case 1:
        if (mall_f_01_elevator_elapsed_seconds < 1.5f) return 0;
        event_end_screen_mode();
        ++mall_f_01_elevator_step;
        break;
    default:
        result=1;
        event_flags_128 = event_flags_128 & 0xffffdfff;
        break;
    }
    return result;
}

/* SH3_RODATA 0x01f72ab0 */
static const Vector location = {{60555.2f, 0.0f, 59507.0f, 0.0f}};
int mall_f_01_place_bait(void)
{
    Vector position = location;
    placed_bait_spawn(&position);
    event_flags_96 |= 0x4000000;
    return 1;
}

int mall_f_01_view_bakery_flyer(void)
{
    int text, item;
    mode_stack_push();
    if (!mode_stack_get()) player_request_event_action(2);
    mode_stack_pop();
    if (((event_flags_128 >> 10) & 1) && ((event_flags_128 >> 11) & 1)) {
        text = 0xd6;
        item = 0x3a;
    } else {
        text = 0xd7;
        item = 0x39;
    }
    if (!event_show_picture_with_message(text, item)) return 0;
    player_request_event_action(0);
    return 1;
}

int mall_f_01_use_tong_key(void)
{
    if (!((event_flags_128 >> 22) & 1)) {
        event_flags_128 |= 1u << 22;
        mall_f_01_tong_key_step = 0;
        screen_fade_start(3, 0.5f);
        event_start_screen_mode();
        player_request_event_action(2);
    }
    switch (mall_f_01_tong_key_step) {
    case 0:
        if (!screen_fade_get_state(2))
            return 0;
        sound_se_play(0x4a41, 1.0f, 0.0f);
        event_end_screen_mode();
        event_flags_96 |= 1u << 30;
        screen_fade_start(5, 0.5f);
        ++mall_f_01_tong_key_step;
        break;
    }
    if (!event_show_message(0x4c))
        return 0;
    event_flags_128 &= ~(1u << 22);
    player_request_event_action(0);
    return 1;
}

int mall_f_01_use_tong_key_during_fade(void)
{
    if (!((event_flags_128 >> 22) & 1)) {
        mall_f_01_tong_key_fade_step = 0;
        mall_f_01_tong_key_fade_message_was_shown = 0;
        event_flags_128 |= 1u << 22;
        screen_fade_start(3, 0.5f);
        event_start_screen_mode();
        player_request_event_action(2);
        sound_se_play(0x4a41, 1.0f, 0.0f);
    }
    if (!mall_f_01_tong_key_fade_message_was_shown && event_show_message(0x4c))
        ++mall_f_01_tong_key_fade_message_was_shown;
    switch (mall_f_01_tong_key_fade_step) {
    case 0:
        if (!screen_fade_get_state(2))
            return 0;
        ++mall_f_01_tong_key_fade_step;
        /* Fall through. */
    case 1:
        event_end_screen_mode();
        event_flags_96 |= 1u << 30;
        screen_fade_start(5, 0.5f);
        ++mall_f_01_tong_key_fade_step;
        break;
    }
    if (!mall_f_01_tong_key_fade_step || !mall_f_01_tong_key_fade_message_was_shown)
        return 0;
    event_flags_128 &= ~(1u << 22);
    player_request_event_action(0);
    return 1;
}

void mall_f_01_enter_room(void)
{
    if(!((event_flags_128>>18)&1)){
        mall_f_01_init_stage();
        event_flags_128 |= 0x40000;
    }
    switch(map_get_room()){
    case 0xc:
        mall_f_01_tongs_scene_step=(int)(0);
        event_flags_1536 |= 8;
        break;
    case 0x11:
        mall_f_01_claudia_scene_is_started=(int)(0);
        break;
    case 0x10:
        break;
    case 0xf:
        event_flags_2592 |= 0x2000;
        event_flags_1536 |= 0x10;
        break;
    case 0x12:
        event_flags_1536 |= 0x40;
        break;
    }
}

/* SH3_RODATA 0x01f72ac0 */
/* SH3_RODATA 0x01f72ad0 */
/* SH3_RODATA 0x01f72ae0 */
/* SH3_RODATA 0x01f72b40 */
static const Vector lightColor = {{0.5f, 0.48f, 0.45f, 0.0f}};

static const Vector lightRange = {{2500.0f, 5000.0f, 0.0f, 0.0f}};

static const Vector lightPosition = {{20000.0f, -2000.0f, -60000.0f, 0.0f}};

static inline unsigned int flag(int word, int bit)
{
    return (event_flags_0[word] >> bit) & 1u;
}

void mall_f_01_update_room(void)
{
    volatile int order[5];
    Vector brightness, first, second, third;
    const Matrix *nearModels[4];
    int nearCounts[4];
    const Matrix *farModels[4];
    int farCounts[4];
    Matrix hidden;
    volatile int cueCounts[2];
    unsigned int item;
    int i, offset, mode;
    volatile int *normal;

    switch (map_get_room()) {
    case 15:
        if (!flag(4, 9))
            event_set_map_part_flag(1);
        if (flag(4, 10)) {
            event_set_map_part_flag(6);
            if (!flag(4, 11))
                event_set_map_part_flag(5);
        } else {
            event_set_map_part_flag(7);
        }
        break;
    case 13:
        if (!flag(3, 26))
            mall_f_01_place_bait();
        break;
    case 12:
        if (!flag(1, 9) && !flag(1, 8))
            event_set_map_part_flag(1);
        if (!flag(1, 9))
            event_set_map_part_flag(2);
        break;
    case 11:
        if (flag(3, 23) && !flag(3, 25))
            event_flags_0[47] |= 0x80000000u;
        else
            event_flags_0[47] &= 0x7fffffffu;
        if (!flag(3, 23))
            event_set_map_part_flag(2);
        else if (!flag(3, 25))
            event_set_map_part_flag(1);
        break;
    case 14:
        if (!flag(3, 30))
            event_set_map_part_flag(1);
        else
            event_set_map_part_flag(2);
        if (flag(0, 11) && !global_flag_is_set(5) && !global_flag_is_set(2)) {
            first = lightColor;
            second = lightRange;
            third = lightPosition;
            scene_get_ambient_color(&brightness);
            brightness.v[2] = 0.25f;
            brightness.v[1] = 0.25f;
            brightness.v[0] = 0.25f;
            scene_set_ambient_color(&brightness);
            light_add_point_character(&first, &second, &third, 0x200);
        }
        break;
    case 16:
        mode = game_data_get_riddle_level();
        if (mode == 2)
            event_set_map_part_flag(6);
        else if (mode == 1)
            event_set_map_part_flag(7);
        if (mode != 0 && !flag(4, 6))
            event_flags_0[48] |= 0x80u;
        else
            event_flags_0[48] &= ~0x80u;
        if (flag(3, 31) && flag(4, 0) && flag(4, 1) && flag(4, 2) && flag(4, 3))
            event_flags_0[48] &= ~0x100u;
        else
            event_flags_0[48] |= 0x100u;

        cueCounts[0] = 0;
        normal = &cueCounts[1];
        order[4] = mall_f_01_bookshelf_slot_digits & 0xf;
        order[3] = (mall_f_01_bookshelf_slot_digits >> 4) & 0xf;
        order[2] = (mall_f_01_bookshelf_slot_digits >> 8) & 0xf;
        order[1] = (mall_f_01_bookshelf_slot_digits >> 12) & 0xf;
        order[0] = (mall_f_01_bookshelf_slot_digits >> 16) & 0xf;
        *normal = 0;
        i = 0;
        offset = 0;
        do {
            int j, index;
            item = (unsigned int)mall_f_01_bookshelf_anthology_table + offset;
            if (!flag(((const Display *)item)->flag >> 5, ((const Display *)item)->flag & 31)) {
                event_set_map_part_flag(((const Display *)item)->map_part);
                if (i == 0 || i == 3)
                    ++cueCounts[0];
                else
                    ++*normal;
            }
            for (j = 0, index = 0; j < 5; ++j, index += sizeof(int))
                if (i + 1 == *(const volatile int *)((const char *)order + index))
                    break;
            if (j < 5) {
                item = ((const Display *)item)->background_part;
                event_get_locator_matrices(nearModels, nearCounts, mall_f_01_bookshelf_anthology_table[j].locator);
                background_part_set_matrix(item, nearModels[0]);
            } else {
                int model = ((const Display *)item)->locator;
                item = ((const Display *)item)->background_part;
                event_get_locator_matrices(farModels, farCounts, model);
                sh3_copy_matrix4(&hidden, farModels[0]);
                hidden.row[3].v[1] = 10000.0f;
                background_part_set_matrix(item, &hidden);
            }
            ++i;
            offset += sizeof(Display);
        } while (i < 5);
        if (cueCounts[0] != 0)
            collision_add_dynamic_walls(mall_f_01_anthology_1_4_dynamic_walls);
        if (*normal != 0)
            collision_add_dynamic_walls(mall_f_01_anthology_2_3_5_dynamic_walls);
        break;
    }
}

#pragma divbyzerocheck on
void mall_f_01_init_stage(void)
{
    extern int math_random_int(void);
    int digits[10], slots[5], order[5];
    Puzzle *p;
    int i, j, mode, pos;
    event_flags_0[160] = 0;
    event_flags_0[161] = 0;
    event_flags_0[162] = 0;
    p = (Puzzle *)event_flags_0;
    mode = game_data_get_riddle_level();
    if (mode == 2) p->bookshelf_door_code = 0x8352;
    else {
        for (i = 0; i < 10; i++) digits[i] = i;
        for (i = 0; i < 4; i++) {
            pos = math_random_int() % (10 - i);
            p->bookshelf_door_code <<= 4;
            p->bookshelf_door_code += digits[pos];
            for (j = pos; j < 9 - i; j++) digits[j] = digits[j+1];
        }
    }
    for (i = 0; i < 5; i++) {
        slots[i] = 0;
        order[i] = 0;
    }
    for (i = 0; i < 5; i++) {
        if (mode <= 0) pos = i;
        else {
            pos = math_random_int() % 5;
            while (order[pos]) { pos++; pos %= 5; }
        }
        order[pos] = i + 1;
        if (!mode && mall_f_01_bookshelf_anthology_table[i].item != 39 && mall_f_01_bookshelf_anthology_table[i].item != 41) {
            SET(mall_f_01_bookshelf_anthology_table[i].flag);
            slots[pos] = i + 1;
        } else slots[pos] = 0;
    }
    for (i = 0; i < 5; i++) {
        p->bookshelf_order <<= 4;
        p->bookshelf_order += order[i];
        p->bookshelf_slots <<= 4;
        p->bookshelf_slots += slots[i];
    }
    if (game_data_is_extra_available(1) && !CHECK(119)) SET(119);
    if (game_data_is_extra_available(2) && !CHECK(138)) SET(138);
}
#pragma divbyzerocheck reset
