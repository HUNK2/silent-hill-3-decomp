/* main/deferred_callbacks: 0x001de4d0 to 0x001de5f0. The grouping is a guess. */

#include "game/main/deferred_callbacks.h"
#include "game/main/callback_queue.h"

typedef struct { char b[0x420]; } B1de5f0;

extern void callback_queue_clear(void *);
extern int callback_queue_add(void *, int (*)(void *), void *, int);
extern void callback_queue_run(void *);
extern int deferred_callback_frame_queue_index;
extern unsigned char deferred_callback_numbered_queues[];

void deferred_callback_init(void)
{
    extern unsigned char deferred_callback_frame_queues[];
    unsigned uVar1;
    int iVar2;

    iVar2 = 0;
    uVar1 = 0;
    do {
        callback_queue_init((void *)((int)deferred_callback_numbered_queues + iVar2), 0);
        uVar1 = uVar1 + 1;
        iVar2 = iVar2 + 0x420;
    } while (uVar1 < 2);
    uVar1 = 0;
    iVar2 = 0;
    do {
        callback_queue_init((void *)((int)deferred_callback_frame_queues + iVar2), 0);
        uVar1 = uVar1 + 1;
        iVar2 = iVar2 + 0x420;
    } while (uVar1 < 2);
    deferred_callback_frame_queue_index = 0;
}

void deferred_callback_run_numbered(int arg0)
{
    callback_queue_run((deferred_callback_numbered_queues + (arg0*1056)));
    callback_queue_clear((deferred_callback_numbered_queues + (arg0*1056)));
}

void deferred_callback_add(int (*callback)(void *), void *argument, int atFront)
{
    extern unsigned char deferred_callback_frame_queues[];
    int value0;

    value0 = deferred_callback_frame_queue_index;
    callback_queue_add((deferred_callback_frame_queues + ((unsigned)value0 * 0x420)), callback, argument, atFront);
}

void deferred_callback_run_frame(void) {
    extern B1de5f0 deferred_callback_frame_queues[2];
    callback_queue_run(&deferred_callback_frame_queues[deferred_callback_frame_queue_index]);
    callback_queue_clear(&deferred_callback_frame_queues[deferred_callback_frame_queue_index]);
    deferred_callback_frame_queue_index++;
    deferred_callback_frame_queue_index &= 1;
}
