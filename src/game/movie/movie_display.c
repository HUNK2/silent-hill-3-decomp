/* movie/movie_display: 0x002b5560 to 0x002b6450. The grouping is likely. */

#include "basic.h"
#include "ps2-helpers/ee-barrier-v1.h"
#include "game/movie/movie_display.h"
#include "game/graphics/draw_packet_list.h"
#include "game/graphics/vblank_sync.h"
#include "game/main/global_flags.h"
#include "game/menu/message_text.h"
#include "game/movie/movie_control.h"
#include "game/movie/movie_picture_packets.h"

typedef struct {
    unsigned short ix : 9;
} DrawPosition;
typedef struct {
    float x, y;
} Pair;
typedef struct {
    char pad0[0x18];
    Pair display_register_0;
    char pad20[0x10];
} __attribute__((aligned(16))) RenderInfo;
typedef struct {
    char pad0[0x378c0];
    char context[0x10];
    DrawPosition first;
    char pad378d2[6];
    Pair xyFirst;
    char pad378e0[0x18];
    DrawPosition second;
    char pad378fa[6];
    Pair xySecond;
    char pad37908[0x18];
    DrawPosition third;
    char pad37922[0xee];
    DrawPosition fourth;
} RenderState;
/* Inferred field interrupt handler for movie display. The queue entry
   state must pair with the current field (2 for odd, 1 for even) on
   active display paths. Otherwise the original common wait may receive
   an indeterminate transfer handle. Field widths, mode, queue layout and
   helper return types are provisional. CSR is the PS2 GS register. */
typedef struct {
    unsigned char work[0x378c0];
    struct { unsigned char prefix[16]; unsigned short base:9; unsigned char rest[22]; } display[2];
    unsigned char extra[16];
    unsigned char buffers[2][240];
} Frame;
typedef struct { int state; void *packet; } Entry;
struct Entry_2b5e00 {
    unsigned short a;
    unsigned short b;
};
/* Frame packet bounds and arguments inferred from PS2 register writes. */

typedef union { __int128 q; unsigned w[4]; } Packet;
#define AD(reg,value) sceGifPkAddGsAD(&out,reg,value)
#define XY(x,y) AD(5,(u64)(x) | ((u64)(y)<<16) | (1ULL<<32))
/* Packet cursor and 128-bit tag width inferred from the packet operations. */
typedef struct { unsigned word[4]; } Packet_2b6320;
typedef union { __int128 value; unsigned long long halves[2]; } Tag;

extern int gs_wait_vblank_get_field(int);
extern void FlushCache(int, int);
extern void sceGsSetDefDBuff(void *, int, int, int, int, int, int);
extern void sceGsSwapDBuff(void *,int);
extern int sceGsSyncPath(int, int);
extern void sceGsSetHalfOffset(void *,int,int,short);
extern void sceGifPkInit(Packet_2b6320 *, void *);
extern unsigned sceGifPkReset(void *);
extern unsigned *sceGifPkTerminate(void *);
extern void sceGifPkEnd(void *, int, int, int);
extern void sceGifPkOpenGifTag(void *, __int128);
extern void sceGifPkCloseGifTag(void *);
extern void sceGifPkAddGsAD(void *, int, u64);
extern void dma_server_wait(int,int,int);
extern int dma_server_queue_packet(int,void *);
extern void gs_display_get_display_env(RenderInfo *);
extern Entry *movie_queue_get_read_slot(void *);
extern void movie_queue_release_frame(void *);
extern void movie_scroll_text_draw(float);
extern Packet movie_picture_packet_gif_tag;
extern Tag movie_frame_packet_gif_tag;
extern Tag movie_offset_packet_gif_tag;
extern Tag movie_clear_packet_gif_tag;
extern int movie_display_vblank_count;
extern volatile int movie_display_gs_field_bit;
extern volatile int movie_display_gs_path_status;
extern char movie_display_packet[];
extern int movie_display_packet_alt;
extern int movie_picture_program_row;
extern int movie_display_missed_frame_count;
extern unsigned movie_video_picture_chain_table[][2];
extern int movie_mpeg_decoded_frame_count;
extern unsigned int movie_subtitle_message_base;
extern int movie_subtitle_index;
extern int movie_subtitle_message_file;
extern struct Entry_2b5e00 *movie_subtitle_timings;
extern int movie_state;
extern int movie_start_frame;
extern int movie_displayed_frame_count;
extern volatile int movie_flush_stall_frames;
extern int movie_scroll_text_is_enabled;
extern int movie_scroll_text_drawn_frame;
extern int movie_work_memory_alt;
extern int movie_display_release_is_pending;

void movie_display_init(void)
{
    extern RenderState *volatile movie_work_memory;
    RenderInfo info;
    RenderState *state;
    const Pair *src;
    Pair *dst;

    sceGsSetDefDBuff(movie_work_memory->context, 0, 512, 512, 0, 0, 1);
    gs_display_get_display_env(&info);
    state = movie_work_memory;
    src = &info.display_register_0;
    dst = (Pair *)((char *)state + 0x378d8);
    *dst = *src;
    state = movie_work_memory;
    dst = (Pair *)((char *)state + 0x37900);
    *dst = *src;
    movie_work_memory->second.ix += 128;
    state = movie_work_memory;
    state->third.ix = state->second.ix;
    state = movie_work_memory;
    state->fourth.ix = state->first.ix;
    FlushCache(0, -512);
}

void movie_display_clear_buffers(void) {
    int *pkt;
    sceGsSwapDBuff((void *)(movie_work_memory_alt + 0x378C0), 0);
    if (global_flag_is_set(0x10) != 0) {
        movie_build_frame_packet(&movie_display_packet_alt, 0x100);
    } else {
        movie_build_frame_packet(&movie_display_packet_alt, 0xF8);
    }
    pkt = &movie_display_packet_alt;
    dma_server_queue_packet(2, pkt);
    dma_server_wait(2, 0, 1);
    movie_build_clear_packet(pkt);
    dma_server_queue_packet(2, pkt);
    dma_server_wait(2, 0, 1);
    vblank_wait_start(0);
    sceGsSwapDBuff((void *)((int)((unsigned char *)movie_work_memory_alt + 0x378C0)), 1);
    if (global_flag_is_set(0x10) != 0) {
        movie_build_frame_packet(pkt, 0x140);
    } else {
        movie_build_frame_packet(pkt, 0x138);
    }
    dma_server_queue_packet(2, pkt);
    dma_server_wait(2, 0, 1);
    movie_build_clear_packet(&movie_display_packet_alt);
    dma_server_queue_packet(2, pkt);
    dma_server_wait(2, 0, 1);
    vblank_wait_start(0);
    sceGsSyncPath(0, 0);
}

void movie_display_clear_gs_finish(void) { *(volatile unsigned long long *)0x12001000 |= 2; }

int movie_display_on_vblank(void)
{
    extern Frame *movie_work_memory;
    extern volatile int movie_display_is_active;
    extern int movie_displayed_frame_count_alt;
    extern char movie_frame_queue[];
    int handle;
    unsigned short even,odd;
    Entry *entry;
    if(global_flag_is_set(16)){
        even=movie_work_memory->display[0].base;
        odd=movie_work_memory->display[1].base;
    }else{
        even=(short)(movie_work_memory->display[0].base)-8;
        odd=(short)(movie_work_memory->display[1].base)-8;
    }
    movie_display_gs_field_bit=(*(volatile unsigned long long *)0x12001000>>13)&1;
    if(movie_display_is_active && movie_state==4){
        movie_display_vblank_count++;
        movie_display_gs_path_status=sceGsSyncPath(1,0);
        if(!movie_display_gs_path_status){
            void *buffer,*command;
            entry=movie_queue_get_read_slot(movie_frame_queue);
            if(!entry){
                movie_display_missed_frame_count++;
                return 0;
            }
            if(movie_displayed_frame_count_alt%6==0 && global_flag_is_set(16)){
                movie_displayed_frame_count_alt++;
                movie_queue_release_frame(movie_frame_queue);
                entry=movie_queue_get_read_slot(movie_frame_queue);
                if(!entry){
                    movie_display_missed_frame_count++;
                    return 0;
                }
            }
            if(movie_display_gs_field_bit&1) buffer=(void *)(((unsigned)movie_work_memory->buffers[1]&0xfffffff)|0x20000000);
            else buffer=(void *)(((unsigned)movie_work_memory->buffers[0]&0xfffffff)|0x20000000);
            sceGsSetHalfOffset(buffer,2048,2048,movie_display_gs_field_bit^1);
            if(movie_display_gs_field_bit && entry->state==2){
                sceGsSwapDBuff(movie_work_memory->display,0);
                movie_build_frame_packet(movie_display_packet,256);
                command=movie_display_packet;
                dma_server_queue_packet(2,command);
                movie_picture_patch_chain(movie_video_picture_chain_table,movie_picture_program_row,0,0x7000,0x7000);
                handle=dma_server_queue_packet(1,entry->packet);
                entry->state=1;
                dma_server_wait(1,handle,0);
                movie_build_frame_packet(command,odd);
                handle=dma_server_queue_packet(2,command);
                dma_server_wait(2,handle,0);
                movie_build_picture_packet(command,256);
                handle=dma_server_queue_packet(2,command);
            }else if(!movie_display_gs_field_bit && entry->state==1){
                sceGsSwapDBuff(movie_work_memory->display,1);
                movie_build_frame_packet(movie_display_packet,320);
                command=movie_display_packet;
                dma_server_queue_packet(2,command);
                movie_picture_patch_chain(movie_video_picture_chain_table,movie_picture_program_row,1,0x7000,0x7000);
                handle=dma_server_queue_packet(1,entry->packet);
                entry->state=0;
                movie_display_release_is_pending=1;
                dma_server_wait(1,handle,0);
                movie_build_frame_packet(command,even);
                handle=dma_server_queue_packet(2,command);
                dma_server_wait(2,handle,0);
                movie_build_picture_packet(command,320);
                handle=dma_server_queue_packet(2,command);
            }
            dma_server_wait(2,handle,0);
            if(movie_display_gs_field_bit&1){
                movie_build_offset_packet(movie_display_packet);
                handle=dma_server_queue_packet(2,movie_display_packet);
                dma_server_wait(2,handle,0);
            }
            draw_packet_reset();
            if(movie_update_subtitles()){
                dma_server_queue_packet(1,message_build_upload_packet(0x3000,0x3600));
                dma_server_queue_packet(1,message_build_movie_packet());
                dma_server_queue_packet(1,message_get_restore_packet());
            }
        }
    }else if(movie_mpeg_decoded_frame_count<movie_start_frame){
        movie_display_vblank_count++;
        movie_display_gs_path_status=sceGsSyncPath(1,0);
        if(!movie_display_gs_path_status){
            entry=movie_queue_get_read_slot(movie_frame_queue);
            if(!entry){
                movie_display_missed_frame_count++;
                return 0;
            }
            if(movie_display_gs_field_bit && entry->state==2) entry->state=1;
            else if(!movie_display_gs_field_bit && entry->state==1){
                entry->state=0;
                movie_display_release_is_pending=1;
            }
        }
        if(movie_display_release_is_pending){
            movie_queue_release_frame(movie_frame_queue);
            movie_display_release_is_pending=0;
        }
    }
    return 0;
}

int movie_update_subtitles(void)
{
    int index;
    struct Entry_2b5e00 *events;
    if (movie_scroll_text_is_enabled != 0) {
        if (movie_scroll_text_drawn_frame != movie_displayed_frame_count) {
            if (global_flag_is_set(0x10) != 0)
                movie_scroll_text_draw(0.676f);
            else
                movie_scroll_text_draw(0.5633333325f);
        } else {
            movie_scroll_text_draw(0.0f);
        }
        movie_scroll_text_drawn_frame = movie_displayed_frame_count;
        return 1;
    } else if ((events = movie_subtitle_timings) != 0) {
        const struct Entry_2b5e00 *event;
        int time;

        unsigned int address = movie_subtitle_index * sizeof(*events);
        address += (unsigned int)events;
        event = (const struct Entry_2b5e00 *)address;
        time = movie_displayed_frame_count;
        if (event->b < time) {
            message_reset_style();
            movie_subtitle_index++;
        }
        index = movie_subtitle_index;
        event = &movie_subtitle_timings[index];
        time = movie_displayed_frame_count;
        if (event->a < time) {
            message_show((void *)movie_subtitle_message_file, (unsigned short)(movie_subtitle_message_base + index));
            return 1;
        }
    }
    return 0;
}

int movie_display_on_gs_interrupt(void)
{
    extern void movie_queue_release_frame(volatile int *);
    extern volatile unsigned movie_displayed_frame_count_alt;
    extern volatile int movie_frame_queue[];
    movie_display_clear_gs_finish();
    if (movie_display_release_is_pending) {
        movie_queue_release_frame(movie_frame_queue);
        movie_display_release_is_pending = 0;
        movie_flush_stall_frames = 0;
        ++movie_displayed_frame_count_alt;
    }
    sh3_barrier_enable();
    return 0;
}

void movie_display_start(int arg0)
{
    extern int movie_display_is_active;
    int lVar1;

    do {
        lVar1 = gs_wait_vblank_get_field(0);
    } while (arg0 == lVar1);
    movie_display_missed_frame_count = 0;
    movie_display_is_active = 1;
    movie_display_vblank_count = 0;
}

void movie_display_stop(void)
{
    extern int movie_display_is_active;
    sceGsSyncPath(0, 0);
    movie_display_is_active = 0;
    movie_display_missed_frame_count = 0;
}

void movie_build_picture_packet(void *buffer, unsigned short tex)
{
    extern void sceGifPkInit(Packet *,void *);
    Packet tag=movie_picture_packet_gif_tag;
    Packet out;
    int y,h,border;
    sceGifPkInit(&out,(void *)(((unsigned)buffer & 0xfffffff) | 0x20000000));
    sceGifPkReset(&out);
    y = global_flag_is_set(16) ? 0x7200 : 0x7400;
    h = global_flag_is_set(16) ? 0x1c00 : 0x1800;
    sceGifPkEnd(&out,0,0,0);
    sceGifPkOpenGifTag(&out,tag.q);
    AD(0x3f,0);
    if (global_flag_is_set(16)) AD(0x14,0x60);
    else AD(0x14,0x40);
    AD(6,(tex<<5) | 0xa24020000ULL);
    AD(0,0x116);
    AD(3,0);
    AD(5,0x7000 | ((u64)y<<16));
    AD(3,0x0c002000);
    AD(5,0x9000 | ((u64)(y+h)<<16));
    if (global_flag_is_set(16)) {
        if (movie_get_wide_bars()) border=52;
        else border=32;
    } else {
        if (movie_get_wide_bars()) border=84;
        else border=64;
    }
    AD(0,0x106);
    AD(1,0x80000000ULL);
    XY(0x7000,0x7000);
    XY(0x9000,(0x700+border)<<4);
    AD(0,0x106);
    AD(1,0x80000000ULL);
    XY(0x7000,(0x900-border)<<4);
    XY(0x9000,0x9000);
    sceGifPkCloseGifTag(&out);
    sceGifPkTerminate(&out);
}

unsigned *movie_build_frame_packet(void *buffer, unsigned short value)
{
    Tag tag = movie_frame_packet_gif_tag;
    Packet_2b6320 packet;
    sceGifPkInit(&packet, (void *)(((unsigned)buffer & 0x0fffffff) | 0x20000000));
    sceGifPkReset(&packet);
    sceGifPkEnd(&packet, 0, 0, 0);
    sceGifPkOpenGifTag(&packet, tag.value);
    sceGifPkAddGsAD(&packet, 0x4c, (u64)value | 0x80000);
    sceGifPkCloseGifTag(&packet);
    return sceGifPkTerminate(&packet);
}

unsigned *movie_build_offset_packet(void *buffer)
{
    Tag tag = movie_offset_packet_gif_tag;
    Packet_2b6320 packet;
    sceGifPkInit(&packet, (void *)(((unsigned)buffer & 0x0fffffff) | 0x20000000));
    sceGifPkReset(&packet);
    sceGifPkEnd(&packet, 0, 0, 0);
    sceGifPkOpenGifTag(&packet, tag.value);
    sceGifPkAddGsAD(&packet, 0x18, 0x700000007000ULL);
    sceGifPkCloseGifTag(&packet);
    return sceGifPkTerminate(&packet);
}

unsigned *movie_build_clear_packet(void *buffer)
{
    Tag tag = movie_clear_packet_gif_tag;
    Packet_2b6320 packet;
    int top, height;
    sceGifPkInit(&packet, (void *)(((unsigned)buffer & 0x0fffffff) | 0x20000000));
    sceGifPkReset(&packet);
    top = global_flag_is_set(16) ? 0x7200 : 0x7400;
    height = global_flag_is_set(16) ? 0x1c00 : 0x1800;
    sceGifPkEnd(&packet, 0, 0, 0);
    sceGifPkOpenGifTag(&packet, tag.value);
    sceGifPkAddGsAD(&packet, 0x47, 0x30003);
    sceGifPkAddGsAD(&packet, 0, 0x106);
    sceGifPkAddGsAD(&packet, 1, 0x80000000ULL);
    sceGifPkAddGsAD(&packet, 5, ((long long)top << 16) | 0xffff00007000ULL);
    sceGifPkAddGsAD(&packet, 5, ((long long)(top + height) << 16) | 0xffff00009000ULL);
    sceGifPkAddGsAD(&packet, 0x47, 0x50003);
    sceGifPkCloseGifTag(&packet);
    return sceGifPkTerminate(&packet);
}
