/* movie/movie_control: 0x002b65b0 to 0x002b7400. The grouping is likely. */

#include "game/movie/movie_control.h"
#include "game/graphics/dma_interrupt_sync.h"
#include "game/graphics/draw_packet_list.h"
#include "game/graphics/vblank_sync.h"
#include "game/input/pad_manager.h"
#include "game/main/callback_queue.h"
#include "game/main/frame_time.h"
#include "game/main/semaphore_thread_wrappers.h"
#include "game/menu/message_text.h"
#include "game/movie/movie_audio_decoder.h"
#include "game/movie/movie_display.h"
#include "game/movie/movie_frame_queue.h"
#include "game/movie/movie_lock.h"
#include "game/movie/movie_read_buffer.h"
#include "game/movie/movie_stream_callbacks.h"
#include "game/movie/movie_stream_file.h"
#include "game/movie/movie_subtitles.h"
#include "game/movie/movie_video_decoder.h"

typedef struct Obj {
    int mpeg_work;
    int read_buffer;
    int video_input;
    char pad0[0x3034];
    int picture_tags;
    char pad1[0x3003c];
    int frame_images;
} Obj;
/* State, command and buffer types inferred from the observed transitions. */
typedef struct { int mpeg_work; void *read_buffer; } Context;
/* Inferred buffer and stream layout. The timer difference is narrowed to 16 bits before comparison, making the 409600 threshold unreachable. */
typedef struct { unsigned char data[0x50000]; int fields[2],limit; } Buffer;
/* Worker setup inferred from buffer lengths, stack allocation and callback pointers. */
typedef struct {
    void *mpeg_work, *read_buffer, *video_input;
    char init[0x34];
    char time_stamps[0x3000];
    void *picture_tags;
    char param[0x3c], audio_buffer[0x30000];
    char *frame_images;
    int decode_thread, main_thread;
    char reserved[0x34];
    char main_stack[0x800], decode_stack[0x4000];
} Context_2b6f90;
typedef struct { unsigned int id; char *base; int params[14]; } Frame;
typedef void Handler();
typedef int (*Callback)(void *, void *, void *);

extern int RemoveIntcHandler(int, int);
extern void FlushCache(int);
extern void DisableIntc(int);
extern void EnableIntc(int);
extern void memset(void *, int, int);
extern void sceGsPutIMR(unsigned long long);
extern unsigned long long sceGsGetIMR(void);
extern int sceMpegDemuxPssRing(void *,void *,int,Buffer *,int);
extern void sceMpegInit(void);
extern int callback_queue_add(int, void (*)(void), int, int);
extern int thread_create_and_start(Handler *, void *, void *, int, int, unsigned);
extern int interrupt_add_handler(int, int, void (*)(void), int, int);
extern int movie_audio_alloc_iop(void *, int);
extern int movie_audio_create(void *, void *, int, int);
extern void movie_audio_start(int *);
extern int movie_audio_is_preloaded(void *);
extern void movie_display_on_vblank(void);
extern void movie_display_on_gs_interrupt(void);
extern int movie_feed_stream(void *stream,Buffer *buffer);
extern int movie_stream_on_video(void *, void *, void *);
extern int movie_stream_on_audio(void *, void *, void *);
extern int movie_read_buffer_get_space(Buffer *,void **);
extern int movie_read_buffer_commit(Buffer *,int);
extern int movie_read_buffer_get_data(Buffer *,void **);
extern int movie_read_buffer_consume(Buffer *,int);
extern int movie_video_create(void *, void *, int, void *, void *, int, void *, int);
extern int movie_video_add_stream_callback(void *, int, int, Callback, void *);
extern void movie_video_abort(void *);
extern int movie_video_flush(void *);
extern Handler movie_video_decode_thread;
extern void movie_queue_init(void *, void *, int, Frame *, int, int, int);
extern int movie_queue_is_full(void *);
extern int movie_audio_is_enabled;
extern int movie_audio_is_enabled;
extern int movie_finish_flush_limit_frames;
extern int movie_gs_intc_enable_result;
extern char movie_frame_queue_alt;
extern char movie_video_decoder_alt;
extern int movie_video_gs_interrupt_handler;
extern int movie_video_vblank_callback;
extern char movie_input_dma_tags[];
extern Frame movie_queue_frames[];
extern unsigned char movie_mpeg_decoder[];
extern int movie_mpeg_decoded_frame_count;
extern int movie_subtitle_message_base;
extern int movie_subtitle_index;
extern int movie_subtitle_message_file;
extern int movie_subtitle_timings;
extern int movie_state;
extern int movie_state;
extern int movie_pending_request;
extern int movie_requested_file;
extern int movie_unread_file_size;
extern int movie_undecoded_file_size;
extern int movie_is_paused;
extern int movie_playback_has_started;
extern int movie_playback_has_started;
extern unsigned short movie_last_decode_timer_count;
extern int D_01f6a720;
extern int movie_start_frame;
extern int movie_was_skipped;
extern int movie_displayed_frame_count;
extern int movie_flush_stall_frames;
extern int movie_scroll_text_is_enabled;
extern int movie_scroll_text_drawn_frame;
extern char *movie_work_memory_alt;

void movie_control_init(void)
{
    extern unsigned char movie_audio_decoder[];
    movie_state = 0;
    movie_pending_request = 0;
    movie_audio_alloc_iop(movie_audio_decoder, 0x18000);
}

void movie_set_work_memory(Obj *a0, int a1, int a2, int a3, int t0, int t1) {
    extern Obj * volatile movie_work_memory;
    movie_work_memory = a0;
    memset(movie_work_memory, 0, 0x37b00);
    movie_work_memory->mpeg_work = a1;
    movie_work_memory->read_buffer = a2;
    movie_work_memory->video_input = a3;
    movie_work_memory->picture_tags = t0;
    movie_work_memory->frame_images = t1;
    FlushCache(0);
}

void movie_play_begin(void)
{
    movie_was_skipped = 0;
    movie_audio_is_enabled = 1;
    movie_display_init();
    frame_time_update(1);
    message_reset_style();
    if (movie_scroll_text_is_enabled != 0) {
        movie_scroll_text_init(0);
    }
}

 void movie_clear_screen(void) { movie_display_clear_buffers(); }

/* SH3_RODATA 0x003c71c0 */
int movie_request(int request, int arg, int extra)
{
    if (movie_pending_request != 0) return 0;
    switch (request) {
    case 1:
        if (movie_state != 0) return 0;
        movie_requested_file = arg;
        movie_start_frame = extra;
        break;
    case 2:
        if (movie_state != 3) return 0;
        break;
    case 3:
        if (movie_state != 0) return 0;
        movie_requested_file = arg;
        movie_start_frame = extra;
        break;
    case 4:
        if (movie_state != 4) return 0;
        movie_is_paused = 1;
        break;
    case 5:
        if (movie_state != 5) return 0;
        movie_is_paused = 0;
        break;
    case 6:
        if (movie_state != 4 && movie_state != 5) return 0;
        break;
    }
    movie_pending_request = request;
    return 1;
}

/* SH3_RODATA 0x003c71e0 */
int movie_update_state(void)
{
    extern Context *movie_work_memory;
    extern unsigned char movie_video_decoder[];
    switch(movie_state){
    case 0:
        if(movie_pending_request==1){
            movie_open(movie_requested_file);
            movie_pending_request=0;
            movie_state=1;
            D_01f6a720=0;
            movie_last_decode_timer_count=0;
        } else if(movie_pending_request==3){
            movie_open(movie_requested_file);
            movie_pending_request=0;
            movie_state=2;
            D_01f6a720=0;
            movie_last_decode_timer_count=0;
        } else break;
        movie_unread_file_size=movie_file_get_size();
        movie_undecoded_file_size=movie_file_get_size();
        movie_is_paused=0;
        movie_playback_has_started=0;
        movie_last_decode_timer_count=0;
        movie_displayed_frame_count=0;
        movie_flush_stall_frames=0;
        break;
    case 1: case 2:
        if(movie_feed_stream(movie_video_decoder,(Buffer *)movie_work_memory->read_buffer)<=0) movie_state=6;
        break;
    case 3:
        if(movie_pending_request==2){
            movie_state=4;
            movie_start_playback();
        }
        if(movie_feed_stream(movie_video_decoder,(Buffer *)movie_work_memory->read_buffer)<=0) movie_state=6;
        break;
    case 4:
        if(movie_pending_request==6) movie_state=6;
        else if(movie_pending_request==4){
            movie_state=5;
            movie_is_paused=1;
            movie_display_stop();
        }
        if(movie_feed_stream(movie_video_decoder,(Buffer *)movie_work_memory->read_buffer)<=0) movie_state=6;
        break;
    case 5:
        if(movie_pending_request==5){
            movie_is_paused=0;
            movie_state=4;
            movie_display_start(1);
        } else if(movie_pending_request==6) movie_state=6;
        if(movie_feed_stream(movie_video_decoder,(Buffer *)movie_work_memory->read_buffer)<=0) movie_state=6;
        break;
    case 6:
        movie_finish_playback((int)movie_video_decoder);
        movie_close();
        movie_state=0;
        break;
    }
    movie_pending_request=0;
    return movie_state;
}

int movie_feed_stream(void *stream,Buffer *buffer)
{
    extern unsigned char movie_video_decoder[];
    extern unsigned char movie_frame_queue[];
    void *input,*output;
    int n,tr;
    if(movie_is_paused || (movie_undecoded_file_size>4 && !movie_video_get_state(stream))){
        n=movie_read_buffer_get_space(buffer,&input);
        if(movie_unread_file_size>0 && n>=65536){
            tr=movie_file_read(input,65536);
            if(tr<0) movie_video_abort(movie_video_decoder);
            else movie_unread_file_size-=movie_read_buffer_commit(buffer,tr);
        }
        movie_yield_thread();
        n=movie_read_buffer_get_data(buffer,&output);
        if(n>0){
            tr=sceMpegDemuxPssRing(movie_mpeg_decoder,output,n,buffer,buffer->limit);
            if(movie_playback_has_started && !tr){
                if((unsigned short)(*(volatile unsigned short *)0x10000000-movie_last_decode_timer_count)>409600){
                    movie_video_abort(movie_video_decoder);
                    return -1;
                }
            } else movie_last_decode_timer_count=*(volatile unsigned short *)0x10000000;
            movie_undecoded_file_size-=movie_read_buffer_consume(buffer,tr);
        }
        movie_stream_update_audio();
        if(!movie_playback_has_started && movie_queue_is_full(movie_frame_queue) && movie_is_audio_ready()){
            if(movie_state==2 && movie_mpeg_decoded_frame_count>=movie_start_frame) movie_start_playback();
            else if(movie_state==1 && movie_mpeg_decoded_frame_count>=movie_start_frame) movie_state=3;
        }
    }
    if((movie_undecoded_file_size<5 && movie_video_get_state(stream)==0) || movie_video_get_state(stream)==1 || movie_video_get_state(stream)==3) return -1;
    return 1;
}

void movie_finish_playback(int arg0)
{
    extern unsigned char movie_audio_decoder[];
    int saved = arg0;
    int iVar2;
    int iVar1;

    iVar2 = 0;
    if (movie_audio_is_enabled != 0) {
        movie_audio_reset(movie_audio_decoder);
    }
    iVar1 = movie_video_flush((void *)saved);
    while (iVar1 == 0) {
        movie_yield_thread();
        movie_flush_stall_frames = movie_flush_stall_frames + 1;
        if (iVar2 < movie_flush_stall_frames) {
            iVar2 = movie_flush_stall_frames;
        }
        if (movie_flush_stall_frames > movie_finish_flush_limit_frames) break;
        vblank_wait(0,0);
        iVar1 = movie_video_flush((void *)saved);
    }
    draw_packet_reset();
    message_reset_style();
    movie_display_stop();
}

void movie_start_playback(void) {
    extern int movie_audio_decoder;
    movie_video_vblank_callback = callback_queue_add((int)vblank_get_callback_queue(0), movie_display_on_vblank, 0, 0);
    *(volatile unsigned long long *)0x12001000 |= 2;
    sceGsPutIMR(sceGsGetIMR() & ~0x200ULL);
    movie_video_gs_interrupt_handler = interrupt_add_handler(0, 0, movie_display_on_gs_interrupt, 0, 0);
    movie_gs_intc_enable_result = intc_enable(0);
    movie_display_start(1);
    if (movie_audio_is_enabled != 0) {
        movie_audio_start(&movie_audio_decoder);
    }
    movie_playback_has_started = 1;
    movie_state = 4;
}

 int movie_yield_thread(void) { return thread_rotate_ready_queue(0x20); }

int movie_is_audio_ready(void) {
    extern char movie_audio_decoder[]; if (movie_audio_is_enabled) return movie_audio_is_preloaded(movie_audio_decoder); return 1; }

/* SH3_RODATA 0x0039dbb0 */
/* SH3_RODATA 0x0039dbc0 */
static const char mainName[] = "MOVIE defMain";
static const char videoName[] = "MOVIE video dec";
int movie_open(int arg)
{
    extern Context_2b6f90 *movie_work_memory;
    extern char movie_video_decoder[];
    extern char movie_audio_decoder[];
    extern char movie_frame_queue[];
    extern Handler movie_def_main_thread;
    int i;
    movie_read_buffer_init(movie_work_memory->read_buffer);
    sceMpegInit();
    movie_video_create(movie_video_decoder, movie_work_memory->mpeg_work, 0x10a800, movie_work_memory->video_input, movie_input_dma_tags, 256, movie_work_memory->time_stamps, 512);
    movie_audio_create(movie_audio_decoder, movie_work_memory->audio_buffer, 0x30000, 0x18000);
    movie_video_add_stream_callback(movie_video_decoder, 0, 0, movie_stream_on_video, movie_work_memory->read_buffer);
    if (movie_audio_is_enabled) movie_video_add_stream_callback(movie_video_decoder, 2, 0, movie_stream_on_audio, movie_work_memory->read_buffer);
    for (i = 0; i < 5; ++i) movie_queue_frames[i].base = movie_work_memory->frame_images + 0x64400 * i;
    movie_queue_init(movie_frame_queue, (void *)(((unsigned)movie_work_memory->picture_tags & 0x0fffffff) | 0x20000000), 0, movie_queue_frames, 0, 0, 5);
    movie_work_memory->main_thread = thread_create_and_start(movie_def_main_thread, 0, movie_work_memory->main_stack, 0x800, 32, (unsigned)mainName);
    movie_work_memory->decode_thread = thread_create_and_start(movie_video_decode_thread, movie_video_decoder, movie_work_memory->decode_stack, 0x4000, 32, (unsigned)videoName);
    movie_yield_thread();
    while (!movie_file_open((void *)arg)) {}
    return 0;
}

void movie_close(void) {
    extern char movie_audio_decoder;
    int r;

    movie_read_buffer_delete((void *)(*(int *)(movie_work_memory_alt + 4)));
    movie_queue_delete(&movie_frame_queue_alt);
    movie_lock();
    thread_terminate_and_delete(*(int *)(movie_work_memory_alt + 0x33084));
    movie_unlock();
    thread_terminate_and_delete(*(int *)(movie_work_memory_alt + 0x33088));
    DisableIntc(0);
    r = RemoveIntcHandler(0, movie_video_gs_interrupt_handler);
    if (movie_gs_intc_enable_result == 0) {
        if (r != 0) {
            EnableIntc(0);
        }
    }
    callback_queue_mark_removal((void *)((int)vblank_get_callback_queue(0)), movie_video_vblank_callback);
    movie_video_delete(&movie_video_decoder_alt);
    movie_audio_delete(&movie_audio_decoder);
    movie_file_close();
}

void movie_def_main_thread(void)
{
    do {
        movie_yield_thread();
    } while( 1 );
}

/* Signature and global addresses provisional. */  int movie_get_request(void) { return *(int *)0x1f6a704; }

/* Signature and global addresses provisional. */  int movie_get_skipped(void) { return *(int *)0x1f6a728; }

/* Signature and global addresses provisional. */  int movie_get_wide_bars(void) { return *(int *)0x1f6a734; }

/* Signature and global addresses provisional. */  void movie_set_wide_bars(int x) { *(int *)0x1f6a734 = x; }

void movie_set_scroll_text(int x) { movie_scroll_text_is_enabled=x; movie_scroll_text_drawn_frame=0; }

void movie_check_skip(void)
{
    int lVar1;

    if ((movie_state == 4) && (lVar1 = pad_is_action_on(0,1,4), lVar1 != 0)) {
        movie_was_skipped = 1;
        movie_request(6,0,0);
    }
}

void movie_set_subtitles(int arg0, int arg1, int arg2)
{
    movie_subtitle_message_base = arg2;
    movie_subtitle_message_file = arg0;
    movie_subtitle_timings = arg1;
    movie_subtitle_index = 0;
}

/* Signature provisional. */ void movie_report_error(char *unused1) {  }
