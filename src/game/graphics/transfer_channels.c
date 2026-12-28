/* graphics/transfer_channels: 0x00130220 to 0x001304b0. The grouping is likely. */

#include "game/graphics/transfer_channels.h"
#include "game/graphics/dma_server.h"
#include "game/main/semaphore_thread_wrappers.h"

typedef struct Entry Entry;
typedef struct State State;

struct Entry {
    int f0;
    int mode;
    int stamp;
    int padding;
};
struct State {
    int is_initialized;
    int channel_count;
    int next_stamp;
};

static int transfer_channel_set_resource(int i,int x);
static int transfer_channel_get_resource(int i,int *x);
extern void dma_server_begin_command(int, int (*)(int));
extern void dma_server_add_argument(int, __int128);
extern void dma_server_end_command(int, int *);
extern State transfer_channel_state;

static int transfer_channel_set_resource(int i,int x) {
    extern Entry transfer_channel_table[]; Entry *p=&transfer_channel_table[i]; p->mode=x; return 1; }

static int transfer_channel_get_resource(int i,int *x) {
    extern Entry transfer_channel_table[]; Entry *p=&transfer_channel_table[i]; *x=p->mode; return 1; }

int transfer_channel_lock_command(int arg0)
{
    extern unsigned char transfer_channel_table[];
    int value0;

    value0 = *(int *)((transfer_channel_table + ((unsigned)arg0 * 16)));
    semaphore_lock(value0);
    return 1;
}

int transfer_channel_unlock_command(int arg0)
{
    extern unsigned char transfer_channel_table[];
    int value0;

    value0 = *(int *)((transfer_channel_table + ((unsigned)arg0 * 16)));
    semaphore_unlock(value0);
    return 1;
}

int transfer_channel_send_if_new(int index, int mode, int argument)
{
    extern Entry transfer_channel_table[];
    Entry *entry = &transfer_channel_table[index];
    State *state = &transfer_channel_state;
    int unusedMode;
    int result = 0;
    if (mode != transfer_channel_get_resource(index, &unusedMode)) {
        transfer_channel_set_resource(index, mode);
        result = dma_server_queue_packet(2, (void *)argument);
    }
    entry->stamp = state->next_stamp;
    ++state->next_stamp;
    if (result == 0)
        result = dma_server_queue_marker(2);
    return result;
}

int transfer_channel_init(void) {
    extern Entry transfer_channel_table[];
    State *s0 = &transfer_channel_state;
    if (s0->is_initialized == 0) {
        unsigned int i;
        for (i = 0; i < 5; i++) {
            Entry *e = &transfer_channel_table[i];
            int v = semaphore_create();
            if (v != -1) {
                e->f0 = v;
                e->mode = -1;
                e->stamp = 0;
            }
        }
        s0->channel_count = 5;
        s0->next_stamp = 0;
        s0->is_initialized = 1;
    }
    return 1;
}

int transfer_channel_queue_lock(unsigned arg)
{
    int result;
    dma_server_begin_command(2, transfer_channel_lock_command);
    dma_server_add_argument(2, arg);
    dma_server_end_command(2, &result);
    return result;
}

int transfer_channel_queue_unlock(unsigned arg)
{
    int result;
    dma_server_begin_command(1, transfer_channel_unlock_command);
    dma_server_add_argument(1, arg);
    dma_server_end_command(1, &result);
    return result;
}

 int transfer_channel_upload(int index, void *mode, void *argument) { return transfer_channel_send_if_new(index, (int)mode, (int)argument); }
