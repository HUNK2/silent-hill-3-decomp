/* cutscene/cutscene_loader: 0x002a42a0 to 0x002a43a0. The grouping is likely. */

#include "game/cutscene/cutscene_loader.h"
#include "game/cutscene/cutscene_cluster_animation.h"
#include "game/cutscene/cutscene_stream.h"
#include "game/cutscene/demo_file.h"
#include "game/memory/elmalloc.h"

/* Multi-stage transfer of 16-byte records. Callback roles and header fields inferred. */
typedef struct { int id, type, count, flags; } Record;
typedef void (*Begin)(int, Record *);
typedef int (*Poll)(void);
typedef struct { Begin begin; Poll poll; } Handler;

extern void *memcpy(void *,void *,int);
extern int elmalloc_free(void *);
extern Handler cutscene_loader_block_handlers[];
extern int cutscene_loader_file;
extern int cutscene_loader_step;
extern int cutscene_loader_block_count;
extern Record *volatile cutscene_loader_blocks;
extern int cutscene_loader_block_index;
extern Begin cutscene_loader_block_begin;
extern Poll cutscene_loader_block_poll;
extern Record *cutscene_loader_header;

void cutscene_loader_init(void)
{
    cutscene_loader_file = -1;
    cutscene_cluster_init();
    cutscene_stream_init();
}

void cutscene_loader_release(void)
{
    cutscene_stream_release();
    cutscene_cluster_release();
    cutscene_loader_close();
}

void cutscene_loader_open(int arg0)
{
    int result0;
    Record *result2;

    result0 = cutscene_file_open(arg0, 0x800);
    cutscene_loader_file = result0;
    result2 = elmalloc_alloc_aligned(6, 0x800);
    cutscene_loader_header = result2;
    cutscene_loader_step = 0;
}

void cutscene_loader_close(void)
{
    if ((int)cutscene_loader_file != -1) {
        cutscene_file_close((int)cutscene_loader_file);
        cutscene_loader_file = -1;
    }
}

void cutscene_loader_read_header(void)
{
    void *value0;
    int value1;

    value0 = cutscene_loader_header;
    value1 = cutscene_loader_file;
    demo_file_read(value0, 0x800, value1);
}

int cutscene_loader_update(void)
{
    Record *block;
    unsigned off;
    int size, type;
    switch (cutscene_loader_step) {
    case 0:
        if (!demo_file_is_read_done(cutscene_loader_file)) break;
        cutscene_loader_block_count = cutscene_loader_header->count;
        size = 0;
        size += cutscene_loader_header->count * 16;
        size = ((size + 2047) / 2048) * 2048;
        if (size > 2048) {
            block = elmalloc_alloc_aligned(6, size);
            memcpy(block, cutscene_loader_header, 2048);
            elmalloc_free(cutscene_loader_header);
            cutscene_loader_header = block;
            demo_file_read(block + 128, size - 2048, cutscene_loader_file);
        }
        ++cutscene_loader_step;
    case 1:
        if (!demo_file_is_read_done(cutscene_loader_file)) break;
        size = cutscene_loader_block_count * 16;
        cutscene_loader_blocks = elmalloc_alloc(size);
        block = cutscene_loader_header + 1;
        memcpy(cutscene_loader_blocks, block, size);
        cutscene_loader_block_index = 0;
        ++cutscene_loader_step;
    case 2:
        if (cutscene_loader_block_count == cutscene_loader_block_index) return 1;
        off = cutscene_loader_block_index * 16;
        off += (unsigned)cutscene_loader_blocks;
        block = (Record *)off;
        type = block->type - 1;
        cutscene_loader_block_begin = cutscene_loader_block_handlers[type].begin;
        cutscene_loader_block_poll = cutscene_loader_block_handlers[type].poll;
        cutscene_loader_block_begin(cutscene_loader_file, block);
        ++cutscene_loader_step;
    case 3:
        if (cutscene_loader_block_poll()) {
            ++cutscene_loader_block_index;
            cutscene_loader_step = 2;
        }
        break;
    }
    return 0;
}
