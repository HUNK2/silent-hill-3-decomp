/* cutscene/demo_stream: 0x0019e150 to 0x0019e4c0. The grouping is well supported. */

#include "game/cutscene/demo_stream.h"
#include "game/cutscene/demo_file.h"

extern void memcpy(char *, char *, int);
extern char *cutscene_ring_buffer_memory_alt;
extern int cutscene_ring_buffer_chunk_count;
extern int cutscene_ring_buffer_given_size;
extern int cutscene_ring_buffer_capacity_alt;
extern int cutscene_ring_buffer_origin_position;
extern int cutscene_ring_buffer_origin_position;
extern int cutscene_ring_buffer_read_position_alt;
extern int cutscene_ring_buffer_ready_position_alt;
extern int cutscene_ring_buffer_file_handle;
extern int cutscene_ring_buffer_restart_position;
extern int cutscene_ring_buffer_requested_position;

#pragma divbyzerocheck on
int cutscene_ring_buffer_init(void *buffer, int a1) {
    int a0 = (int)buffer;
    extern int cutscene_ring_buffer_memory;
    extern int cutscene_ring_buffer_capacity;
    int v1 = a0 & 0x3f;
    cutscene_ring_buffer_given_size = a1;
    if (v1 != 0) {
        int d = 0x40 - v1;
        a0 += d;
        a1 -= d;
    }
    cutscene_ring_buffer_chunk_count = a1 / 0x19000;
    cutscene_ring_buffer_memory = a0;
    cutscene_ring_buffer_file_handle = -1;
    cutscene_ring_buffer_capacity = cutscene_ring_buffer_chunk_count * 0x19000;
    return 1;
}
#pragma divbyzerocheck reset

int cutscene_ring_buffer_set_file(int arg0)
{
    extern int cutscene_ring_buffer_ready_position;
    extern int cutscene_ring_buffer_read_position;
    cutscene_ring_buffer_file_handle = arg0;
    cutscene_ring_buffer_origin_position = 0;
    cutscene_ring_buffer_ready_position = 0;
    cutscene_ring_buffer_read_position = 0;
    return 1;
}

 int cutscene_ring_buffer_seek_file(int arg0) { int v = arg0 / 2048; if (arg0 % 2048 != 0) { arg0 = v * 2048; } cutscene_file_seek(cutscene_ring_buffer_file_handle, arg0, 0); return arg0; }

void cutscene_ring_buffer_set_position(char *position)
{
    extern int cutscene_ring_buffer_capacity;
    extern int cutscene_ring_buffer_read_position;
    extern int cutscene_ring_buffer_ready_position;
    if ((int)position == cutscene_ring_buffer_read_position)
        return;
    if ((int)position > cutscene_ring_buffer_read_position) {
        if ((int)position <= cutscene_ring_buffer_requested_position + 0x19000) {
            if ((int)position <= cutscene_ring_buffer_ready_position) {
                cutscene_ring_buffer_read_position = (int)position;
                return;
            }
            return;
        }
    }
    if ((int)position < cutscene_ring_buffer_read_position) {
        if ((int)position > cutscene_ring_buffer_restart_position) {
            if (cutscene_ring_buffer_requested_position - (int)position < cutscene_ring_buffer_capacity) {
                cutscene_ring_buffer_read_position = (int)position;
                return;
            }
        }
    }
    cutscene_ring_buffer_restart((int)position);
}

int cutscene_ring_buffer_read(char *dst, int len) {
    int off;
    int first;

    if (cutscene_ring_buffer_read_position_alt + len > cutscene_ring_buffer_ready_position_alt) {
        return 0;
    }
    off = cutscene_ring_buffer_read_position_alt - cutscene_ring_buffer_origin_position;
    if (off < 0) {
        off += cutscene_ring_buffer_capacity_alt;
    }
    if (off + len < cutscene_ring_buffer_capacity_alt) {
        memcpy(dst, cutscene_ring_buffer_memory_alt + off, len);
    } else {
        first = cutscene_ring_buffer_capacity_alt - off;
        memcpy(dst, cutscene_ring_buffer_memory_alt + off, first);
        memcpy(dst + first, cutscene_ring_buffer_memory_alt, len - first);
    }
    cutscene_ring_buffer_read_position_alt += len;
    return len;
}

int cutscene_ring_buffer_restart(int offset)
{
    extern void *cutscene_ring_buffer_memory;
    extern int cutscene_ring_buffer_read_position;
    extern int cutscene_ring_buffer_ready_position;
    int aligned;
    int bytesRead;

    aligned = cutscene_ring_buffer_seek_file(offset);
    bytesRead = demo_file_read(cutscene_ring_buffer_memory,0x19000,cutscene_ring_buffer_file_handle);
    cutscene_ring_buffer_read_position = offset;
    cutscene_ring_buffer_origin_position = aligned;
    cutscene_ring_buffer_ready_position = aligned;
    cutscene_ring_buffer_restart_position = aligned;
    cutscene_ring_buffer_requested_position = aligned + 0x19000;
    return bytesRead;
}

void cutscene_ring_buffer_fill(void)
{
    extern unsigned char *cutscene_ring_buffer_memory;
    extern volatile int cutscene_ring_buffer_capacity;
    extern volatile int cutscene_ring_buffer_read_position;
    extern volatile int cutscene_ring_buffer_ready_position;
    int capacity;
    int consumed;
    int current;
    int previous;
    int origin;
    int offset;

    if (demo_file_is_read_done(cutscene_ring_buffer_file_handle) == 0)
        return;
    previous = cutscene_ring_buffer_requested_position;
    consumed = cutscene_ring_buffer_read_position;
    capacity = cutscene_ring_buffer_capacity;
    cutscene_ring_buffer_ready_position = previous;
    current = cutscene_ring_buffer_ready_position;
    consumed = current - consumed;
    if (consumed >= capacity - 0x32000)
        return;
    origin = cutscene_ring_buffer_origin_position;
    cutscene_ring_buffer_requested_position = previous + 0x19000;
    if (cutscene_ring_buffer_requested_position - origin > capacity)
        cutscene_ring_buffer_origin_position = origin + capacity;
    offset = cutscene_ring_buffer_ready_position - cutscene_ring_buffer_origin_position;
    demo_file_read(cutscene_ring_buffer_memory + offset, 0x19000, cutscene_ring_buffer_file_handle);
}
