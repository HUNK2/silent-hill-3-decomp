/* map/map_screen: 0x002d04b0 to 0x002d2060. The grouping is well supported. */

#include "sprite.h"
#include "vector.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-integer-v1.h"
#include "ps2-helpers/vu-fixed4-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/map/map_screen.h"
#include "game/effect/screen_fade.h"
#include "game/file/file_server_requests.h"
#include "game/graphics/marker_sprites.h"
#include "game/graphics/picture_2d.h"
#include "game/input/pad_config.h"
#include "game/input/pad_manager.h"
#include "game/input/screen_cursor.h"
#include "game/main/frame_time.h"
#include "game/main/mode_stack.h"
#include "game/map/room_lookup.h"
#include "game/memory/memory_segments.h"
#include "game/save/game_data.h"
#include "game/sound/sd_sound_control.h"

typedef struct Map Map;

/* Two screen markers per layout, in fixed point with four fractional bits. */
typedef struct {
    short x, y;
    unsigned char enabled;
    char pad[3];
} Marker_2d1650;
/* Both labels view fields of the same 32-byte record layout. */
struct Map {
    Marker_2d1650 marker[2];
    char reserved10[0xa];
    short kind;
    short baseId;
    char tail[2];
};
typedef struct { char *buffer; short picture_id; unsigned char age; char pad; } Buffer;
/* Inferred sentinel table of area and room keys. Assumes a terminating zero entry. */
typedef struct { unsigned char map, area; unsigned short room; } Entry;
/* Menu mode, choice codes and axis meanings are inferred. */
typedef unsigned char Byte;

typedef struct {
    short f0;
    unsigned char pad2[0x2];
    short f4;
    unsigned char pad6[0x6];
} Entry_2d1180;
typedef struct { short unused,id,pad,x,y; unsigned char tile,flags; } Marker;
typedef struct { short u,v,width,height; } Texture;
/* Row identifier selects a packed flag in a separate table. */
typedef struct { short event_flags; short other[15]; } Row;
typedef struct {
    int buffer;
    short picture_id;
    short reserved;
} Selection;

typedef struct {
    short id;
    short x;
    short z;
    short reserved;
} RoomOffset;
typedef struct {
    float x;
    float z;
    float reserved[6];
} RoomScale;

extern void picture_draw(Sprite *);
extern Sprite *picture_get_upload(int);
extern Sprite *picture_get_sprite(int);
extern void map_room_get_center(Vector *position, int room);
extern void player_get_position(void *);
extern void player_get_rotation(float *);
extern void memory_clear(Sprite *,int);
extern void deferred_callback_add(void *, void *, int);
extern char map_screen_draw_marks_alt[];
extern Byte map_screen_page_up_targets[];
extern const RoomScale map_screen_page_scales[];
extern Row map_screen_page_event_flags[];
extern Texture map_screen_mark_rect_table[];
extern Marker map_screen_mark_table_alt[];
extern Entry_2d1180 map_screen_mark_table[];
extern Entry map_screen_room_page_table[];
extern const RoomOffset map_screen_room_offset_table[];
extern float map_screen_br_floor_heights[];
extern float map_screen_hp_floor_heights[];
extern unsigned event_flags_0[];
extern unsigned int event_flags_0[];
extern unsigned int event_flags_384;
extern unsigned event_flags_544;
extern unsigned int event_flags_672;
extern int map_screen_mark_texture_alt;
extern short map_screen_first_slot_picture_id;
extern int map_screen_second_slot_buffer;
extern short map_screen_second_slot_picture_id;
extern int map_screen_third_slot_buffer;
extern short map_screen_third_slot_picture_id;
extern short map_screen_visible_mark_list[];
extern short map_screen_visible_mark_list[];
extern float map_screen_scroll_y;
extern float map_screen_scroll_y;
extern float map_screen_scroll_x;
extern float map_screen_scroll_x;
extern float map_screen_zoom_amount_alt;
extern unsigned char map_screen_shown_page_alt;
extern unsigned char D_01f69418;
extern char *map_screen_mark_texture;
extern char *map_screen_map_texture;
extern int map_screen_mark_picture_buffer;

void map_screen_init(void)
{
    extern int map_screen_picture_slots;
    extern short map_screen_loaded_mark_picture_id;
    int uVar1;

    map_screen_picture_slots = 0;
    map_screen_first_slot_picture_id = 0;
    map_screen_second_slot_buffer = 0;
    map_screen_second_slot_picture_id = 0;
    uVar1 = (int)picture_get_buffer(0);
    map_screen_third_slot_buffer = (int)uVar1 + -0x40;
    map_screen_third_slot_picture_id = 0;
    uVar1 = (int)memory_segment_get_address(2);
    map_screen_mark_picture_buffer = (int)uVar1;
    map_screen_loaded_mark_picture_id = 0;
}

int map_screen_run(void) {
    int ret = 0;
    int cont = 1;
    mode_stack_push();
    while (cont && !ret) {
        switch (mode_stack_get()) {
        case 0:
            map_screen_start();
            break;
        case 1:
            map_screen_load_pictures();
            break;
        case 2:
            if (!map_screen_wait_load()) {
                cont = 0;
            }
            break;
        case 3:
            map_screen_update();
            cont = 0;
            break;
        case 4:
            if (map_screen_close()) {
                ret = 1;
            } else {
                cont = 0;
            }
            break;
        }
    }
    mode_stack_pop();
    return ret;
}

void map_screen_start(void)
{
    extern signed char map_screen_requested_page;
    extern signed char map_screen_zoom_state;
    extern int map_screen_zoom_amount;
    int iVar1;
    unsigned uVar2;
    int lVar3;

    iVar1 = map_screen_get_current_map();
    map_screen_requested_page = (unsigned char)iVar1;
    uVar2 = option_get_map_zoom();
    if ((uVar2 & 0xff) == 1) {
        map_screen_zoom_state = 0;
        map_screen_zoom_amount = 0;
    }
    else {
        map_screen_zoom_state = 2;
        map_screen_zoom_amount = 0x3f800000;
    }
    sound_menu_open_hook_empty(1);
    lVar3 = (int)map_screen_third_slot_picture_id;
    iVar1 = picture_get_loaded_id(0);
    if (lVar3 != iVar1) {
        map_screen_third_slot_picture_id = 0;
    }
    mode_stack_set(1);
}

void map_screen_load_pictures(void)
{
    extern unsigned char map_screen_requested_page;
    extern Map map_screen_page_table[];
    extern Buffer map_screen_picture_slots[3];
    extern volatile short map_screen_loaded_mark_picture_id;
    float center[4];
    int id;
    int slot;
    int i;

    D_01f69418 = 0;
    if (!screen_fade_get_state(1))
        map_screen_start_fade(map_screen_requested_page);
    id = map_screen_page_table[map_screen_requested_page].kind;
    for (slot = 0; slot < 3; ++slot) {
        if (id == map_screen_picture_slots[slot].picture_id)
            break;
    }
    if (slot == 3) {
        slot = map_screen_get_free_slot(id);
        map_screen_picture_slots[slot].picture_id = id;
        picture_load_to_address(id, map_screen_picture_slots[slot].buffer);
    }
    for (i = 0; i < 3; ++i) {
        if (map_screen_picture_slots[i].picture_id) {
            if (slot == i)
                map_screen_picture_slots[i].age = 0;
            else
                ++map_screen_picture_slots[i].age;
        }
    }
    if (map_screen_loaded_mark_picture_id != map_screen_page_table[map_screen_requested_page].baseId) {
        map_screen_loaded_mark_picture_id = map_screen_page_table[map_screen_requested_page].baseId;
        picture_load_to_address(map_screen_loaded_mark_picture_id, ((char *)map_screen_mark_picture_buffer));
    }
    map_screen_map_texture = map_screen_picture_slots[slot].buffer + 64;
    map_screen_mark_texture = ((char *)map_screen_mark_picture_buffer) + 64;
    map_screen_get_player_point((Vector *)center, map_screen_requested_page);
    map_screen_scroll_x = sh3_fpu_min(256.0f, sh3_fpu_max(-256.0f, 2.0f * center[0]));
    map_screen_scroll_y = sh3_fpu_min(256.0f, sh3_fpu_max(-256.0f, 2.0f * center[2]));
    sound_se_play(0x2b17, 1.0f, 0.0f);
    mode_stack_set(2);
}

/* Signature provisional. */ int map_screen_get_free_slot(int unused1) { return 0x2; }

int map_screen_wait_load(void)
{
    extern signed char map_screen_shown_page;
    extern unsigned char map_screen_requested_page;
    int iVar1;

    iVar1 = file_server_is_request_done(0,1);
    if (!((iVar1 == 0) || (iVar1 = screen_fade_get_state(2), iVar1 == 0))) {
        screen_fade_start(5, 0.3f);
        map_screen_shown_page = map_screen_requested_page;
        mode_stack_set(3);
        iVar1 = 1;
    }
    else {
        iVar1 = 0;
    }
    return iVar1;
}

int map_screen_update(void)
{
    extern unsigned char map_screen_zoom_state;
    extern float map_screen_zoom_amount;
    int uVar1;
    float fVar2;

    map_screen_update_hook_empty();
    if (map_screen_zoom_state == '\x01') {
        fVar2 = (float)frame_get_seconds();
        map_screen_zoom_amount = map_screen_zoom_amount + fVar2;
        if (map_screen_zoom_amount > 1.0f) {
            map_screen_zoom_amount = 1.0f;
            map_screen_zoom_state = '\x02';
        }
    }
    else if (map_screen_zoom_state == '\x03') {
        fVar2 = (float)frame_get_seconds();
        map_screen_zoom_amount = map_screen_zoom_amount - fVar2;
        if (map_screen_zoom_amount < 0.0f) {
            map_screen_zoom_amount = 0.0f;
            map_screen_zoom_state = '\0';
        }
    }
    uVar1 = map_screen_handle_input();
    map_screen_draw_map();
    map_screen_queue_marks();
    map_screen_draw_player();
    map_screen_draw_page_marks();
    return uVar1;
}

int map_screen_close(void)
{
    if (screen_fade_get_state(2)) {
        screen_fade_start(5, 0.3f);
        sound_menu_open_hook_empty(0);
        return 1;
    }
    return 0;
}

/* Signature and global addresses provisional. */  void map_screen_set_from_menu(char x) { *(char *)0x1f69420 = x; }

/* Signature and global addresses provisional. */  unsigned char map_screen_get_from_menu(void) { return *(unsigned char *)0x1f69420; }

int map_screen_get_current_map(void)
{
    int area=game_data_get_section()&255;
    int room=map_get_room();
    int i,value,map;
    float pos[4];
    for(i=0;;i++){
        if(!map_screen_room_page_table[i].map && !map_screen_room_page_table[i].area && !map_screen_room_page_table[i].room) break;
        if(area==map_screen_room_page_table[i].area || room==map_screen_room_page_table[i].room) break;
    }
    map=map_screen_room_page_table[i].map;
    player_get_position(pos);
    switch(room){
    case 9: if(pos[1]<-1209.0f) map=2; break;
    case 14: if(pos[1]>-2800.0f) map=1; break;
    case 0x22: if(pos[1]<-5000.0f) map=6; break;
    case 0x76:
        value=map_screen_get_br_floor();
        if(value<3) map=14;
        else if(value<5) map=15;
        else map=16;
        break;
    case 0x89:
        if(map_screen_get_bu_floor_by_height()==5) map=19;
        else map=18;
        break;
    case 0x93:
        value=map_screen_get_bu_floor_by_flags();
        if(value<3) map=17;
        else if(value<5) map=18;
        else map=19;
        break;
    case 0xb8:
        if(map_screen_get_hp_floor()==1) map=22;
        else map=23;
        break;
    case 0xb9:
        if(map_screen_get_hp_floor_by_flags()==1) map=22;
        else map=23;
        break;
    case 0xce:
        value=map_screen_get_hu_floor_by_flags();
        if(value==0) map=0;
        else if(value==1) map=24;
        else map=25;
        break;
    case 0xfe:
        if(map_screen_is_cu_upper_floor()) map=26;
        else map=27;
        break;
    }
    return map;
}

/* Signature provisional. */ void map_screen_update_hook_empty(void) {  }

static inline float clamp(float x)
{
    return sh3_fpu_min(256.0f,sh3_fpu_max(-256.0f,x));
}
int map_screen_handle_input(void)
{
    extern Byte map_screen_zoom_state;
    extern Byte map_screen_requested_page;
    extern Byte map_screen_shown_page;
    unsigned int choice, mode;
    float move[4];
    if (pad_is_action_on_in_mode(0,0,1,65536) || pad_is_action_on_in_mode(0,0,1,2)) {
        mode_stack_set(4);
        map_screen_start_fade(0);
        return 1;
    }
    if (!map_screen_zoom_state && pad_config_is_action_pressed(20) && (choice = map_screen_page_up_targets[map_screen_shown_page * 32])) {
        map_screen_requested_page = choice;
        mode_stack_set(1);
        map_screen_start_fade(map_screen_requested_page);
        return 1;
    }
    if (!map_screen_zoom_state && pad_config_is_action_pressed(23) && (choice = (map_screen_page_up_targets + 8)[map_screen_shown_page * 32])) {
        map_screen_requested_page = choice;
        mode_stack_set(1);
        map_screen_start_fade(map_screen_requested_page);
        return 1;
    }
    if (pad_is_action_on_in_mode(0,0,1,1)) {
        mode = map_screen_zoom_state;
        if (!mode || mode == 3)
            map_screen_zoom_state = 1;
        else
            map_screen_zoom_state = 3;
    } else if (map_screen_zoom_state) {
        screen_cursor_read_movement(move);
        map_screen_scroll_x += 2.4f * move[0];
        map_screen_scroll_x = clamp(map_screen_scroll_x);
        map_screen_scroll_y += 2.4f * move[1];
        map_screen_scroll_y = clamp(map_screen_scroll_y);
    }
    return 0;
}

void map_screen_draw_map(void)
{
    extern float map_screen_zoom_amount;
    Sprite *draw=picture_get_upload(0);
    float x0,y0,x1,y1,zoom,extent;
    draw->texture=((int)map_screen_map_texture);
    draw->unk04=-1;
    draw->clut=-1;
    draw->corner[0][0]=0;
    picture_queue_upload(draw);

    zoom=map_screen_zoom_amount;
    x0=sh3_fpu_max(0.0f,(256.0f+map_screen_scroll_x)*zoom);
    y0=sh3_fpu_max(0.0f,(256.0f+map_screen_scroll_y)*zoom);
    extent=512.0f;
    extent*=2.0f-zoom;
    x1=x0+extent;
    x1=sh3_fpu_min(1023.0f,x1);
    y1=y0+extent;
    y1=sh3_fpu_min(1023.0f,y1);

    draw=picture_get_sprite(0);
    memory_clear(draw,0x44);
    draw->texture=((int)map_screen_map_texture);
    draw->unk04=-1;
    draw->clut=-1;
    draw->flags|=1;
    draw->order=1;
    draw->coordinate[0]=sh3_fixed4_from_float(x0);
    draw->coordinate[1]=sh3_fixed4_from_float(y0);
    draw->coordinate[2]=sh3_fixed4_from_float(x1);
    draw->coordinate[3]=sh3_fixed4_from_float(y1);
    draw->flags&=~8;
    draw->flags|=4;
    picture_queue_draw(draw);
}

static inline int isSet(int bit) {
    return (event_flags_0[bit >> 5] >> (bit & 0x1f)) & 1;
}
void map_screen_queue_marks(void) {
    int i, n;
    Sprite *m;
    if (pad_is_action_on_in_mode(0, 0, 0, 0x40000000)) {
        return;
    }
    {
        short room;
        for (i = n = 0; (room = map_screen_mark_table[i].f0) != 0; i++) {
            if (map_screen_shown_page_alt == room && isSet(map_screen_mark_table[i].f4)) {
                map_screen_visible_mark_list[n++] = i;
            }
        }
    }
    map_screen_visible_mark_list[n] = -1;
    m = picture_get_upload(1);
    m->texture = map_screen_mark_texture_alt;
    m->unk04 = -1;
    m->clut = -1;
    m->corner[0][0] = 2;
    picture_queue_upload(m);
    deferred_callback_add(map_screen_draw_marks_alt, 0, 1);
}

void map_screen_draw_marks(void)
{
    extern float map_screen_zoom_amount;
    Sprite draw;
    int offset;
    short *attributes;
    int marker;
    float zoom=map_screen_zoom_amount;
    float stretch=zoom/(2.0f-zoom);
    memory_clear(&draw,0x44);
    attributes=&draw.flags;
    draw.unk04=-1;
    draw.clut=-1;
    draw.texture=((int)map_screen_mark_texture);
    *attributes|=1;
    draw.color[3]=128;
    draw.blend_fix=128;
    (*(unsigned char *)&draw.blend)=0;
    (*(unsigned char *)&draw.blend[1])=1;
    (*(unsigned char *)&draw.blend[3])=1;
    (*(unsigned char *)&draw.blend[2])=0;
    *attributes|=0x20;
    for (offset=0; (marker=*(short *)((char *)map_screen_visible_mark_list+offset))!=-1; offset+=2) {
        Marker *entry=&map_screen_mark_table_alt[marker];
        int id=entry->id;
        if (id) {
            Texture *texture=&map_screen_mark_rect_table[id];
            float x=sh3_fixed4_to_float(entry->x);
            float y,right,bottom;
            x=x+stretch*(x-map_screen_scroll_x);
            right=x+(1.0f+stretch)*(float)texture->width/2.0f;
            y=sh3_fixed4_to_float(entry->y);
            y=y+stretch*(y-map_screen_scroll_y);
            bottom=y+(1.0f+stretch)*(float)texture->height/2.0f;
            draw.corner[0][0]=sh3_fixed4_from_float(x);
            draw.corner[0][1]=sh3_fixed4_from_float(y);
            draw.corner[1][0]=sh3_fixed4_from_float(right);
            draw.corner[1][1]=sh3_fixed4_from_float(bottom);
            *attributes|=2;
            draw.coordinate[0]=16*texture->u;
            draw.coordinate[1]=16*texture->v;
            draw.coordinate[2]=16*(texture->u+texture->width)-1;
            draw.coordinate[3]=16*(texture->v+texture->height)-1;
            *attributes&=~8;
            *attributes|=4;
            draw.order=entry->tile+3;
            picture_draw(&draw);
        }
    }
}

void map_screen_draw_player(void) {
    float p0[4];
    float p1[4];
    float s;
    if (!map_screen_get_player_point((Vector *)p0, map_screen_shown_page_alt)) {
        return;
    }
    if (pad_is_action_on_in_mode(0, 0, 0, 0x10000000)) {
        return;
    }
    s = map_screen_zoom_amount_alt / (2.0f - map_screen_zoom_amount_alt);
    p0[0] += s * (p0[0] - map_screen_scroll_x);
    p0[2] += s * (p0[2] - map_screen_scroll_y);
    player_get_rotation(p1);
    if (map_get_room() == 0xca || map_get_room() == 0x105) {
        p1[1] += 3.1415927f;
    }
    marker_set_scale(marker_add(2, 8, 0x80, 256.0f + p0[0], 256.0f + p0[2], p1[1]), 0.8f, 0.8f);
}

void map_screen_draw_page_marks(void)
{
    extern Map map_screen_page_table[];
    extern float map_screen_zoom_amount;
    extern unsigned char map_screen_shown_page;
    float zoom = map_screen_zoom_amount;
    int opacity = sh3_int_max(sh3_fpu_to_int(128.0f * (1.0f - 4.0f * zoom)), 0);
    float stretch = zoom / (2.0f - zoom);
    float x, y;

    if (map_screen_page_table[map_screen_shown_page].marker[0].enabled) {
        x = sh3_fixed4_to_float(map_screen_page_table[map_screen_shown_page].marker[0].x);
        x += stretch * (x - map_screen_scroll_x);
        y = sh3_fixed4_to_float(map_screen_page_table[map_screen_shown_page].marker[0].y);
        y += stretch * (y - map_screen_scroll_y);
        marker_add(5, 10, opacity, 256.0f + x, 256.0f + y, 0.0f);
    }
    if (map_screen_page_table[map_screen_shown_page].marker[1].enabled) {
        x = sh3_fixed4_to_float(map_screen_page_table[map_screen_shown_page].marker[1].x);
        x += stretch * (x - map_screen_scroll_x);
        y = sh3_fixed4_to_float(map_screen_page_table[map_screen_shown_page].marker[1].y);
        y += stretch * (y - map_screen_scroll_y);
        marker_add(6, 10, opacity, 256.0f + x, 256.0f + y, 0.0f);
    }
}

int map_screen_has_current_map(void)
{
    return ((event_flags_0[map_screen_page_event_flags[map_screen_get_current_map()].event_flags >> 5] >>
             (map_screen_page_event_flags[map_screen_get_current_map()].event_flags & 31)) & 1) != 0;
}

void map_screen_forget_pictures(void) { map_screen_first_slot_picture_id=0; map_screen_second_slot_picture_id=0; }

void map_screen_start_fade(int index)
{
    extern const Map map_screen_page_table[];
    extern Selection map_screen_picture_slots[];
    extern short map_screen_loaded_mark_picture_id;
    if (index != 0) {
        int i;
        for (i = 0; i < 3; ++i) {
            if (map_screen_picture_slots[i].picture_id == map_screen_page_table[index].kind)
                break;
        }
        if (i == 3 || map_screen_loaded_mark_picture_id != map_screen_page_table[index].baseId) {
            screen_fade_start(3, 0.85f);
            return;
        }
    }
    screen_fade_start(3, 0.5f);
}

int map_screen_get_player_point(Vector *out, int mode)
{
    Vector origin;
    int index;
    int x;
    int z;
    int variant;
    float scaleX;
    float scaleZ;

    sh3_vu_origin(out);
    if (mode != map_screen_get_current_map()) {
        return 0;
    }

    for (index = 0; map_screen_room_offset_table[index].id; ++index) {
        if (map_screen_room_offset_table[index].id == map_get_room()) {
            break;
        }
    }
    if (!map_screen_room_offset_table[index].id) {
        return 0;
    }

    player_get_position(out);
    map_room_get_center(&origin, map_get_room());
    out->v[0] -= origin.v[0];
    out->v[2] -= origin.v[2];
    out->v[2] *= -1.0f;
    scaleX = map_screen_page_scales[mode].x;
    scaleZ = map_screen_page_scales[mode].z;
    x = map_screen_room_offset_table[index].x;
    z = map_screen_room_offset_table[index].z;

    switch (map_get_room()) {
    case 0x2b:
        scaleZ = 0.009814f;
        break;
    case 0x76:
        if ((map_screen_get_br_floor() & 1)) {
            x = -0x6b4;
        } else {
            x = 0x978;
        }
        break;
    case 0x89:
        if (map_screen_get_bu_floor_by_height() == 5) {
            x = -0x24c;
        } else {
            x = 0xdd0;
        }
        break;
    case 0x93:
        if ((map_screen_get_bu_floor_by_flags() & 1)) {
            x = -0x6fc;
        } else {
            x = 0x928;
        }
        break;
    case 0xb8:
        variant = map_screen_get_hp_floor();
        scaleX = 0.013396f;
        switch (variant) {
        default:
            return 0;
        case 1:
            x = 0x4b8;
            z = -0x31c;
            break;
        case 2:
            x = 0x6e8;
            z = 0x5ac;
            break;
        case 3:
            x = 0x6e8;
            z = -0x94c;
            break;
        case 4:
            x = -0xacc;
            z = -0x13c;
            break;
        }
        break;
    case 0xb9:
        switch (map_screen_get_hp_floor_by_flags()) {
        case 1:
        default:
            x = 0x810;
            z = -0x2e8;
            break;
        case 2:
            x = 0xa38;
            z = 0x5e4;
            break;
        case 3:
            x = 0xa38;
            z = -0x908;
            break;
        }
        break;
    case 0xca:
    case 0x105:
        scaleX = -map_screen_page_scales[mode].x;
        scaleZ = -map_screen_page_scales[mode].z;
        break;
    case 0xce:
        switch (map_screen_get_hu_floor_by_flags()) {
        case 1:
        default:
            x = 0x7c8;
            z = -0x2dc;
            break;
        case 2:
            x = 0x9f4;
            z = 0x5e8;
            break;
        case 3:
            x = 0x9f4;
            z = -0x904;
            break;
        }
        break;
    case 0xfe:
        if (map_screen_is_cu_upper_floor()) {
            x = 0xa28;
            z = -0x3c8;
        } else {
            x = 0x7b4;
            z = -0x92c;
        }
        break;
    case 0x103:
        scaleX = 0.0109f;
        break;
    case 0x106:
        scaleZ = 0.011f;
        break;
    }

    out->v[0] *= scaleX;
    out->v[2] *= scaleZ;
    out->v[0] += sh3_fixed4_to_float(x);
    out->v[2] += sh3_fixed4_to_float(z);
    return 1;
}

int map_screen_get_br_floor(void)
{
    int i;
    float position[4];
    player_get_position(position);
    for (i = 0; i < 5; ++i) {
        if (!(position[1] <= 2.0f + map_screen_br_floor_heights[i])) return i + 1;
        if (!(position[1] <= map_screen_br_floor_heights[i] - 2.0f) && position[0] < -20000.0f)
            return i + 1;
    }
    return 6;
}

int map_screen_get_bu_floor_by_height(void) { float v[4]; player_get_position(v); if (v[1] < -1200.0f) return 5; return 4; }

int map_screen_get_bu_floor_by_flags(void)
{
    unsigned int flags = event_flags_384;
    if ((flags >> 6) & 1) return 1;
    if ((flags >> 7) & 1) return 2;
    return ((flags >> 8) & 1) ? 4 : 5;
}

int map_screen_get_hp_floor(void)
{
    int i;
    float position[4];
    player_get_position(position);
    for (i = 0; i < 3; ++i) {
        if (!(position[1] <= 2.0f + map_screen_hp_floor_heights[i])) return i + 1;
        if (!(position[1] <= map_screen_hp_floor_heights[i] - 2.0f) && !(position[2] <= -100000.0f))
            return i + 1;
    }
    return 4;
}

int map_screen_get_hp_floor_by_flags(void) {
    unsigned x = event_flags_544;
    if ((x >> 8) & 1) return 1;
    if ((x >> 9) & 1) return 2;
    return 3;
}

int map_screen_get_hu_floor_by_flags(void)
{
    unsigned int flags = event_flags_672;
    if ((flags >> 28) & 1) return 0;
    if ((flags >> 29) & 1) return 1;
    return ((flags >> 30) & 1) ? 2 : 3;
}

int map_screen_is_cu_upper_floor(void) {
    float position[4];
    player_get_position(position);
    return (-2750.0f > position[1]);
}
