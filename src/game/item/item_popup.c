/* item/item_popup: 0x00316eb0 to 0x003174d0. The grouping is likely. */

#include "ps2-helpers/ee-floatword-v1.h"
#include "ps2-helpers/vu-projection-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/item/item_popup.h"
#include "game/file/file_server_requests.h"
#include "game/graphics/picture_2d.h"
#include "game/main/frame_time.h"
#include "game/stage/scene_environment.h"

typedef struct Entry Entry;

struct Entry {
    short picture_file;
    unsigned char id;
    unsigned char show_mode;
};
/* Draw a rotated, scaled sprite through one GS packet. Names and field types
 * are inferred from use. */
typedef union { float f[4]; int i[4]; __int128 packed; } Vector;
typedef struct { Vector row[4]; } Matrix;
typedef struct { unsigned long long *cursor; } Packet;
typedef struct {
    char pad[8];
    int u, v, width, height;
    float x, y, angle, scale_x, scale_y;
    unsigned char alpha_enabled, alpha_a, alpha_b, opacity;
} Sprite;
/* Inferred sprite state, resource handle and fade durations. */
typedef struct {
    char data[36];
    float sx,sy;
    unsigned char rgb[3],alpha;
    int id,handle,step,request;
    float time,in,out;
} Sprite_3174d0;

extern void texture_cache_open_extra(void *);
extern void texture_cache_close_extra(void *);
extern Packet *effect_packet_open(int, int, int);
extern float math_wrap_angle(float);
extern void math_matrix_rotate_z(Matrix *, const Matrix *, float);
extern int memory_clear(void *, int);
extern void math_matrix_multiply(Matrix *, const Matrix *, const Matrix *);
extern void item_popup_draw_sprite(const Sprite *sprite);
extern char item_popup_texture_slot[];
extern int item_popup_texture_table_index;
extern int item_popup_texture_source;
extern int item_popup_item_id;
extern int item_popup_picture_file;
extern int item_popup_request;
extern float item_popup_fade_in_seconds;
extern float item_popup_fade_out_seconds;
extern const Entry item_popup_picture_table[];

void item_popup_set_for_item(int id, int alternate)
{
    const Entry *entry;
    int marker;
    if (id <= 0)
        return;

    entry = item_popup_picture_table;
    while ((marker = entry->picture_file) != 0) {
        if (entry->id == id)
            break;
        ++entry;
    }
    if (!marker)
        return;

    switch (entry->show_mode) {
    case 1:
        if (alternate == 0) {
            item_popup_show(id, 0.2f);
            return;
        }
        item_popup_hide(0.2f);
        return;
    default:
        break;
    }
}

int item_popup_get_picture(int id)
{
    const Entry *record;
    int value;
    if (id <= 0)
        return 0;
    for (record = item_popup_picture_table; (value = record->picture_file) != 0; ++record) {
        if (record->id == id)
            return (short)value;
    }
    return 0;
}

static inline unsigned long long pack_color(float ratio, unsigned long long color)
{
    return (unsigned long long)sh3_float_word(ratio) << 32 | color;
}
void item_popup_draw_sprite(const Sprite *sprite)
{
    Matrix projection, local, axes, view;
    Vector points[4], projected[4];
    int u1, v1, u0, v0;
    float fw, fh, left, top, right, bottom, angle;
    float q;
    int i;
    Packet *packet;
    unsigned long long *cursor;
    const unsigned long long depth = 0xff0000000000ull;

    u0 = sprite->u;
    v0 = sprite->v;
    u1 = u0 + sprite->width;
    v1 = v0 + sprite->height;
    fw = (float)sprite->width;
    fh = (float)sprite->height;
    left = -1.0f * fw / 2.0f;
    top = -1.0f * fh / 2.0f;
    right = left + fw;
    bottom = top + fh;
    angle = math_wrap_angle(sprite->angle);

    sh3_vu_identity4(&axes);
    axes.row[0].f[0] = sprite->scale_x;
    axes.row[1].f[1] = sprite->scale_y;
    math_matrix_rotate_z(&local, &axes, angle);
    sh3_vu_identity4(&view);
    view.row[0].f[0] = scene_get_screen_scale_x();
    view.row[1].f[1] = scene_get_screen_scale_y();
    math_matrix_multiply(&projection, &view, &local);
    projection.row[3].f[0] = 1792.0f + sprite->x;
    projection.row[3].f[1] = 1792.0f + sprite->y;
    projection.row[3].f[2] = 0.0f;
    q = 1.0f;
    points[2].f[0] = left;
    points[0].f[0] = left;
    points[3].f[0] = right;
    points[1].f[0] = right;
    points[0].f[1] = points[1].f[1] = top;
    points[3].f[2] = 0.0f;
    points[2].f[2] = 0.0f;
    points[1].f[2] = 0.0f;
    points[0].f[2] = 0.0f;
    points[3].f[1] = bottom;
    points[2].f[1] = bottom;
    points[3].f[3] = q;
    points[2].f[3] = q;
    points[1].f[3] = q;
    points[0].f[3] = q;
    for (i = 0; i < 4; ++i)
        sh3_project_vertex(&points[i], &projection, &projected[i]);

    packet = effect_packet_open(2, 9, 0);
    cursor = packet->cursor;
    if (sprite->alpha_enabled)
        cursor[0] = 0x100000000000800cull;
    else
        cursor[0] = 0x100000000000800bull;
    cursor[1] = 0xe;
    cursor[2] = 0x3000d;
    cursor[3] = 0x47;
    cursor += 4;
    if (sprite->alpha_enabled) {
        cursor[0] = (unsigned long long)sprite->alpha_a | (unsigned long long)sprite->alpha_b << 32;
        cursor[1] = 0x42;
        cursor += 2;
    }

    cursor[0] = 0x114ull | (unsigned long long)sprite->alpha_enabled << 6;
    cursor[1] = 0;
    if (sprite->alpha_enabled)
        cursor[2] = pack_color(q, (unsigned long long)sprite->opacity << 24 | 0x808080ull);
    else
        cursor[2] = pack_color(q, 0x80808080ull);
    cursor[3] = 1;
    cursor[4] = (unsigned long long)(u0 << 4) | (unsigned long long)(v0 << 4) << 16;
    cursor[5] = 3;
    cursor[6] = (unsigned long long)projected[0].i[0] | (unsigned long long)projected[0].i[1] << 16 | depth;
    cursor[7] = 5;
    cursor[8] = (unsigned long long)(u1 << 4) | (unsigned long long)(v0 << 4) << 16;
    cursor[9] = 3;
    cursor[10] = (unsigned long long)projected[1].i[0] | (unsigned long long)projected[1].i[1] << 16 | depth;
    cursor[11] = 5;
    cursor[12] = (unsigned long long)(u0 << 4) | (unsigned long long)(v1 << 4) << 16;
    cursor[13] = 3;
    cursor[14] = (unsigned long long)projected[2].i[0] | (unsigned long long)projected[2].i[1] << 16 | depth;
    cursor[15] = 5;
    cursor[16] = (unsigned long long)(u1 << 4) | (unsigned long long)(v1 << 4) << 16;
    cursor[17] = 3;
    cursor[18] = (unsigned long long)projected[3].i[0] | (unsigned long long)projected[3].i[1] << 16 | depth;
    cursor[19] = 5;
    cursor += 20;
    packet->cursor = cursor;
}

/* Ghidra draft. Types, field offsets and prototypes are provisional. */

void item_popup_setup_sprite(int arg0)
{
    *(int *)(arg0 + 0x18) = 0x43800000;
    *(int *)(arg0 + 0x1c) = 0x43980000;
    *(int *)(arg0 + 0x20) = 0;
    *(int *)(arg0 + 0x24) = 0x3fa66666;
    *(int *)(arg0 + 0x28) = 0x3fa66666;
    *(unsigned char *)(arg0 + 0x2c) = 1;
    *(unsigned char *)(arg0 + 0x2d) = 0x44;
    *(unsigned char *)(arg0 + 0x2e) = 0;
    *(unsigned char *)(arg0 + 0x2f) = 0x80;
    *(int *)(arg0 + 8) = 0x10;
    *(int *)(arg0 + 0xc) = 0x10;
    *(int *)(arg0 + 0x10) = 0x60;
    *(int *)(arg0 + 0x14) = 0x60;
}

 int item_popup_reset(void) {
    extern char item_popup_state; return memory_clear(&item_popup_state, 0x4c); }

int item_popup_load(int id) {
    item_popup_picture_file = item_popup_get_picture(id);
    if (item_popup_picture_file == 0) {
        return 0;
    }
    picture_load_to_buffer(item_popup_picture_file, 4);
    item_popup_texture_table_index = 9;
    item_popup_texture_source = (int)picture_get_buffer(4);
    return 1;
}

void item_popup_show(int arg0, float scale0)
{
    item_popup_item_id = arg0;
    item_popup_fade_in_seconds = scale0;
    item_popup_request = 1;
}

void item_popup_hide(float x) { item_popup_fade_out_seconds=x; item_popup_request=2; }

/* SH3_RODATA 0x003c83f0 */
#define s item_popup_state
static inline float ratio(float value,float total){ return value/total; }
static inline void set_scale(Sprite_3174d0 *p,float x,float y){ p->sx=x; p->sy=y; }
static inline void set_alpha(Sprite_3174d0 *p,float alpha)
{
    if(alpha>128) alpha=128;
    p->alpha=alpha;
}
static inline void fade_in(Sprite_3174d0 *p)
{
    set_scale(p,0.7f+ratio(0.6f*p->time,p->in),0.7f+ratio(0.6f*p->time,p->in));
    set_alpha(p,512.0f*p->time/(3.0f*p->in));
}
static inline void fade_out(Sprite_3174d0 *p)
{
    set_scale(p,0.7f+ratio(0.6f*(p->out-p->time),p->out),
              0.7f+ratio(0.6f*(p->out-p->time),p->out));
    set_alpha(p,512.0f*(p->out-p->time)/(3.0f*p->out));
}
void item_popup_update(int mode)
{
    extern Sprite_3174d0 item_popup_state;
    if(mode!=5) s.request=3;
    switch(s.step){
    case 0:
        if(s.request==3) s.request=0;
        if(s.request!=1) break;
        if(item_popup_load(s.id)) s.step=1;
        else s.request=0;
    case 1:
        if(s.request==3){ s.request=0; s.step=0; break; }
        if(!file_server_is_request_done(0,1)) break;
        if(s.request==1) s.step=2;
        else { s.request=0; s.step=0; break; }
    case 2:
        if(s.request==3 || s.handle!=picture_get_loaded_id(4)){
            s.request=0;
            s.step=0;
            goto close;
        }
        texture_cache_open_extra(item_popup_texture_slot);
        s.time=0;
        if(s.in<=0) s.step=4;
        else s.step=3;
        break;
    case 3:
        if(s.request==3 || s.handle!=picture_get_loaded_id(4)){ s.request=0; goto close; }
        s.time+=frame_get_seconds();
        if(s.time>=s.in) s.time=s.in;
        if(s.time>=s.in) s.step=4;
        else {
            item_popup_setup_sprite((int)&s);
            if(s.time<s.in) fade_in(&s);
            item_popup_draw_sprite((const Sprite *)&s);
            if(s.request==2){
                if(s.out<=0) s.step=6;
                else {
                    s.time=1.0f-s.time/s.in;
                    s.time*=s.out;
                    s.step=5;
                }
            }
            break;
        }
    case 4:
        if(s.request==3 || s.handle!=picture_get_loaded_id(4)){ s.request=0; goto close; }
        item_popup_setup_sprite((int)&s);
        item_popup_draw_sprite((const Sprite *)&s);
        if(s.request==2){
            s.time=0;
            if(s.out<=0) s.step=6;
            else s.step=5;
        }
        break;
    case 5:
        if(s.request==3){ s.request=0; goto close; }
        if(s.request==1 || s.handle!=picture_get_loaded_id(4)) goto close;
        s.time+=frame_get_seconds();
        item_popup_setup_sprite((int)&s);

        if(s.time>=s.out) s.step=6;
        else {
            fade_out(&s);
            item_popup_draw_sprite((const Sprite *)&s);
            break;
        }
    case 6:
    close:
        texture_cache_close_extra(item_popup_texture_slot);
        s.step=0;
        break;
    }
}
#undef s
