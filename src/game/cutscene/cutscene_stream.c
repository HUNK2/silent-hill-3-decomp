/* cutscene/cutscene_stream: 0x002a37e0 to 0x002a4290. The grouping is likely. */

#include "game/cutscene/cutscene_stream.h"
#include "game/cutscene/cutscene_cluster_animation.h"
#include "game/cutscene/demo_camera.h"
#include "game/cutscene/demo_character.h"
#include "game/cutscene/demo_event_track.h"
#include "game/cutscene/demo_file.h"
#include "game/cutscene/demo_light.h"
#include "game/cutscene/demo_map_object.h"
#include "game/cutscene/demo_stream.h"
#include "game/cutscene/demo_track_type8.h"
#include "game/memory/elmalloc.h"

typedef struct Entry2 Entry2;

/* Provisional streaming header and entry formats, buffer roles and
   size conversions. Header count assumed nonnegative and bounded. */
typedef struct { int type,id,bytes,x,y; } Entry;
typedef struct { int id,offset; } Index;
typedef struct { void *data; int status; } Buffer;
typedef struct {
    int file_handle;
    int *header;
    int reserved;
    int *track_count;
    Entry *tracks;
    int start_offset,frames_offset;
    Index *track_index;
    int flags;
    Buffer buffer[4];
    int info[2],load_step;
} Stream;
/* Entry-index and offset lookups are needed as verified register context. */
struct Entry2 {
    int f0;
    int offset;
};
struct Slot2A {
    int f00;
    void *f04;
};
typedef struct {
    char prefix[0x20];
    struct Slot2A entry;
} SlotView;
typedef struct {
    int ready, id;
    char fields[12];
} Entry_2a4210;

extern void debug_printf(char *,...);
extern void memcpy(void *,void *,int);
extern float floorf(float);
extern void cutscene_ring_buffer_init(void *,long long);
extern int elmalloc_free(void *);
extern long long elmalloc_get_largest_free(int);
static int cutscene_stream_get_buffer_index(int frame);
static int cutscene_stream_get_frame_data(int arg0);
extern char cutscene_stream_buffer_size_text[];
extern char cutscene_stream_alt[];
extern int cutscene_stream_header;
extern int *cutscene_stream_track_count;
extern Entry_2a4210 *cutscene_stream_tracks;
extern int cutscene_stream_start_offset;
extern int cutscene_stream_frames_offset;
extern char *cutscene_stream_frames_offset_alt;
extern int cutscene_stream_buffer_1_frame_number;
extern int cutscene_stream_buffer_2_frame_number;
extern int cutscene_stream_buffer_3_frame_number;
extern int cutscene_stream_frame_size;
extern int cutscene_stream_frame_size;
extern float cutscene_stream_current_frame;
extern float cutscene_stream_frame_fraction;
extern int cutscene_stream_load_step;
extern int cutscene_stream_is_reading;
extern int cutscene_stream_is_reading;
extern int cutscene_stream_frame_is_at_cut;
extern int cutscene_stream_is_in_use;
extern int cutscene_stream_tracks_are_collected;
extern Entry2 *cutscene_stream_track_index;

static int cutscene_stream_get_buffer_index(int frame)
{
    return frame & 3;
}

static int cutscene_stream_get_frame_data(int arg0)
{
    extern unsigned char cutscene_stream_frame_buffer_pointers[];
    int result0;
    int value2;

    result0 = cutscene_stream_get_buffer_index(arg0);
    value2 = *(int *)((cutscene_stream_frame_buffer_pointers + ((unsigned)result0 * 8)));
    return value2;
}

void cutscene_stream_get_frame_pair(int i, int *start, int *end)
{
    int frame = (int)floorf(cutscene_stream_current_frame);
    int base = cutscene_stream_track_index[i].offset;
    int lo = cutscene_stream_get_frame_data(frame);
    int hi = cutscene_stream_get_frame_data(frame + 1);
    lo += base;
    hi += base;
    *start = lo;
    *end = hi;
}

int cutscene_stream_get_four_keys(int group, int *previous, int *current, int *next, int *following)
{
    extern char cutscene_stream_buffered_frame_numbers[];
    extern char cutscene_stream_frame_buffer_pointers[];
    int base, frame, start, end;
    int index, previousFrame, followingFrame, storedFrame, offset;

    frame = (int)floorf(cutscene_stream_current_frame);
    base = cutscene_stream_track_index[group].offset;
    start = cutscene_stream_get_frame_data(frame);
    end = cutscene_stream_get_frame_data(frame + 1);

    *current = start + base;
    *next = end + base;
    if (frame < 0)
        return 0;
    index = cutscene_stream_get_buffer_index(previousFrame = frame - 1);
    storedFrame = *(int *)(cutscene_stream_buffered_frame_numbers + index * sizeof(Entry2));
    if (storedFrame != previousFrame)
        return 0;
    offset = *(int *)(cutscene_stream_frame_buffer_pointers + index * sizeof(Entry2));
    *previous = offset + base;
    index = cutscene_stream_get_buffer_index(followingFrame = frame + 2);
    storedFrame = *(int *)(cutscene_stream_buffered_frame_numbers + index * sizeof(Entry2));
    if (storedFrame != followingFrame)
        return 0;
    offset = *(int *)(cutscene_stream_frame_buffer_pointers + index * sizeof(Entry2));
    *following = offset + base;
    return 1;
}

void cutscene_stream_init(void)
{
    extern int cutscene_stream;
    extern int cutscene_stream_buffered_frame_numbers;
    cutscene_stream_load_step = 0;
    cutscene_stream_tracks_are_collected = 0;
    cutscene_stream = 0xffffffff;
    cutscene_stream_is_reading = 1;
    cutscene_stream_is_in_use = 1;
    cutscene_stream_buffered_frame_numbers = 0xffffffff;
    cutscene_stream_buffer_1_frame_number = 0xffffffff;
    cutscene_stream_buffer_2_frame_number = 0xffffffff;
    cutscene_stream_buffer_3_frame_number = 0xffffffff;
}

void cutscene_stream_release(void)
{
    if (cutscene_stream_is_in_use != 0) {
        cutscene_stream_is_in_use = 0;
        cutscene_stream_release_tracks();
    }
}

void cutscene_stream_begin_load(int arg0,int *arg1)
{
    extern int cutscene_stream;
    void *uVar1;

    cutscene_stream = (int)arg0;
    uVar1 = elmalloc_alloc_aligned(6,0x800);
    cutscene_stream_start_offset = *arg1;
    cutscene_file_seek(arg0,*arg1,0);
    demo_file_read(uVar1,0x800,arg0);
    cutscene_stream_header = (int)uVar1;
}

int cutscene_stream_poll_load(void)
{
    extern Stream cutscene_stream;
    switch(cutscene_stream.load_step){
    case 0:{
        int *head;
        int size;
        if(!demo_file_is_read_done(cutscene_stream.file_handle)) break;
        size=*cutscene_stream.header*20+4;
        size=(size+2047)/2048*2048;
        if(size>2048){
            head=elmalloc_alloc_aligned(6,size);
            memcpy(head,cutscene_stream.header,2048);
            elmalloc_free(cutscene_stream.header);
            demo_file_read(head+512,size-2048,cutscene_stream.file_handle);
            cutscene_stream.header=head;
        }
        cutscene_stream.load_step++;
    }
    case 1:
        if(!demo_file_is_read_done(cutscene_stream.file_handle)) break;
        cutscene_stream.track_count=cutscene_stream.header;
        cutscene_stream.tracks=(Entry *)(cutscene_stream.header+1);
        cutscene_stream.load_step++;
    case 2:{
        Entry *item;
        int total=0,n,i;
        n=*cutscene_stream.track_count;
        item=cutscene_stream.tracks;
        cutscene_stream.track_index=elmalloc_alloc(n*8);
        for(i=0;i<n;i++){
            cutscene_stream.track_index[i].id=item->id;
            cutscene_stream.track_index[i].offset=total;
            total+=item->bytes;
            item++;
        }
        cutscene_stream.buffer[3].status=total;
        for(i=0;i<4;i++) cutscene_stream.buffer[i].data=elmalloc_alloc(total);
        {
            int len=elmalloc_get_largest_free(11);
            void *data=elmalloc_alloc_aligned(11,len);
            debug_printf(cutscene_stream_buffer_size_text,len);
            cutscene_ring_buffer_init(data,len);
        }
        cutscene_ring_buffer_set_file(cutscene_stream.file_handle);
        cutscene_stream.frames_offset=cutscene_stream.start_offset+4+n*20;
        cutscene_ring_buffer_restart(cutscene_stream.frames_offset);
        cutscene_stream_collect_tracks();
        cutscene_stream.load_step++;
    }
    case 3: return 1;
    }
    return 0;
}

int cutscene_stream_update(float f12) {
    int s0;
    SlotView *view;
    int *mark;
    int s3;
    int v;
    cutscene_stream_get_frame_count();
    if (cutscene_stream_is_reading != 0) {
        cutscene_ring_buffer_fill();
    }
    v = (int)floorf(f12);
    s3 = v - 1;
    s0 = v + 3;
    if (s3 < 0) {
        s3 = 0;
    }
    if (s3 < s0) {
      do {
        int idx = cutscene_stream_get_buffer_index(s3);
        view = (SlotView *)(cutscene_stream_alt + idx * sizeof(struct Slot2A));
        mark = &view->entry.f00;
        if (s3 != *mark) {
            cutscene_ring_buffer_set_position(cutscene_stream_frames_offset_alt + cutscene_stream_frame_size * s3);
            if (cutscene_ring_buffer_read(view->entry.f04, cutscene_stream_frame_size) == 0) {
                return 0;
            }
            *mark = s3;
        }
        ++s3;
      } while (s3 < s0);
    }
    cutscene_stream_set_time(f12);
    return 1;
}

void cutscene_stream_set_time(float value)
{
    cutscene_stream_current_frame = value;
    cutscene_stream_frame_fraction = value - floorf(value);
    cutscene_camera_check_cut();
    cutscene_stream_frame_is_at_cut = cutscene_camera_is_cut();
}

/* Global type and signature provisional. */ int cutscene_stream_get_frame_count(void) { return (*(int **)0x1f5fb30)[3]; }

/* Signature and global addresses provisional. */  void *cutscene_stream_get_entries(void) { return *(void **)0x1f5fb30; }

int cutscene_stream_stop_reading(void) { cutscene_stream_is_reading = 0; return 1; }

void cutscene_stream_collect_tracks(void)
{
    cutscene_stream_tracks_are_collected = 1;
    cutscene_light_collect();
    cutscene_camera_find_track();
    cutscene_map_part_collect();
    cutscene_character_collect();
    cutscene_event_collect();
    cutscene_map_flags_collect();
}

void cutscene_stream_release_tracks(void)
{
    if (cutscene_stream_tracks_are_collected != 0) {
        cutscene_stream_tracks_are_collected = 0;
        cutscene_event_reset();
        cutscene_character_release_hook_empty();
    }
}

int cutscene_stream_seek(float position)
{
    extern int cutscene_stream_buffered_frame_numbers;
    float rounded;

    cutscene_cluster_reset_current();
    cutscene_stream_is_reading = 1;
    cutscene_stream_current_frame = position;
    rounded = floorf(position);
    cutscene_stream_buffered_frame_numbers = -1;
    cutscene_stream_buffer_1_frame_number = -1;
    cutscene_ring_buffer_restart(cutscene_stream_frames_offset + cutscene_stream_frame_size * (int)rounded);
    return 1;
}

/* Signature and global addresses provisional. */  float cutscene_stream_get_frame(void) { return *(float *)0x1f5fb64; }

/* Signature and global addresses provisional. */  float cutscene_stream_get_fraction(void) { return *(float *)0x1f5fb68; }

/* Global type and signature provisional. */ int cutscene_stream_get_track_count(void) { return (*(int **)0x1f5fb2c)[0]; }

/* Returns the index of the requested occurrence. The first argument is unused. */
int cutscene_stream_find_track(void *unused, int id, int occurrence)
{
    int count;
    Entry_2a4210 *base = cutscene_stream_tracks;
    int index = 0, offset = 0;
    count = *cutscene_stream_track_count;
    goto check;
scan:
    {
        Entry_2a4210 *entry = (Entry_2a4210 *)((char *)base + offset);
        if (entry->ready && id == entry->id) {
            if (!occurrence)
                return index;
            --occurrence;
        }
    }
    offset += sizeof(Entry_2a4210);
    ++index;
check:
    if (index < count)
        goto scan;
    return -1;
}

/* Signature and global addresses provisional. */  int cutscene_stream_is_at_cut(void) { return *(int *)0x1f5fb74; }

 int cutscene_stream_is_near_cut(void) { return cutscene_camera_is_near_cut(); }
