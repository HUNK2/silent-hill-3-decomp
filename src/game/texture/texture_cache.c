/* texture/texture_cache: 0x00138670 to 0x00138c70. The grouping is likely. */

#include "game/texture/texture_cache.h"
#include "game/file/file_server_requests.h"
#include "game/memory/memory_segments.h"
#include "game/texture/texture_resource.h"

typedef struct { __int128 a, b, c; } Item;
typedef struct { int resource; int flags; int pad2; int pad3; Item register_packets[16]; } Table;
typedef struct {
    char reserved[0x314];
    unsigned address;
} Payload;
typedef struct {
    char reserved[0x20];
    Payload payload;
} Slot;
/* Visit the first five table entries with their payload offset. */
typedef struct { unsigned char header[0x20], data[0x300]; } Record;
/* Inferred 5-slot cache. Caller supplies at most five requests. */
typedef struct { int v[5]; } Slots;
typedef struct { char data[0x310]; int file_index; void *file_buffer; int state[2]; } Item_1389e0;
typedef struct { int count; void **files; int data[6]; Item_1389e0 slots[5]; } Cache;

extern void texture_cache_clear_entries(Table *t);
extern void texture_cache_open_slot(Cache *unused1,Item_1389e0 *item);
extern void texture_cache_close_slot(Cache *unused1,Item_1389e0 *item);
extern void *texture_resource_open(int);
extern int texture_cache_files;
extern int texture_cache_loaded_table;
extern int texture_cache_file_count;
extern int D_00350710;
extern __int128 texture_cache_entry_dma_tag;
extern __int128 texture_cache_entry_gif_tag;
extern __int128 texture_cache_entry_register_template;
extern Slots texture_cache_slot_used_template;
extern Slots texture_cache_request_found_template;
extern Slots texture_cache_request_slot_template;

void texture_cache_clear_entries(Table *t) {
    unsigned int i;
    t->flags = 0;
    t->resource = 0;
    for (i = 0; i < 16; i++) {
        t->register_packets[i].a = texture_cache_entry_dma_tag;
        t->register_packets[i].b = texture_cache_entry_gif_tag;
        t->register_packets[i].c = texture_cache_entry_register_template;
    }
}

void texture_cache_open_slot(Cache *unused1,Item_1389e0 *item)
{
    int uVar1;
    int *puVar2;

    puVar2 = (int *)item;
    if (puVar2[0xc4] != 0) {
        texture_cache_clear_entries((Table *)((int)puVar2));
        uVar1 = (int)texture_resource_open(puVar2[0xc5]);
        *puVar2 = uVar1;
        *(int **)(puVar2[0xc4] * 4 + texture_cache_loaded_table) = puVar2;
    }
}

void texture_cache_close_slot(Cache *unused1,Item_1389e0 *item)
{
    int *arg1 = (int *)item;

    if (*arg1 != 0) {
        texture_resource_close(*arg1);
        *arg1 = 0;
    }
    *(int *)(arg1[0xc4] * 4 + texture_cache_loaded_table) = 0;
    arg1[0xc4] = 0;
}

void texture_cache_init_buffers(void *unused1)
{
    extern char texture_cache[];
    unsigned cursor = (unsigned)memory_segment_get_address(7);
    unsigned i;
    Payload *payload;
    unsigned offset, remainder, address;
    memory_segment_get_size(7);
    for (i = 0, offset = 0; i < 5; ++i, offset += 0x320) {
        payload = &((Slot *)(texture_cache + offset))->payload;
        remainder = cursor & 63u;

        if (remainder)
            address = cursor - remainder + 64u;
        else
            address = cursor;
        payload->address = address;
        cursor += 0x44800;
    }
}

void texture_cache_init(int arg0, int arg1, int arg2)
{
    extern int texture_cache;
    texture_cache_loaded_table = arg1;
    texture_cache_file_count = arg2;
    texture_cache = 1;
    texture_cache_files = arg0;
    D_00350710 = 0;
    texture_cache_init_buffers(&texture_cache);
    texture_cache_close_all();
}

void texture_cache_close_all(void)
{
    extern Record texture_cache[5];
    Record *base;
    unsigned i = 0;
    unsigned offset = 0;
    base = texture_cache;
    do {
        Record *p = (Record *)((unsigned char *)texture_cache + offset);
        texture_cache_close_slot((Cache *)base, (Item_1389e0 *)p->data);
        ++i;
        offset += sizeof(*p);
    } while (i < 5);
}

/* Signature and global addresses provisional. */ int texture_cache_get_loaded_table(void) { return *(int *)0x350708; }

/* Signature and global addresses provisional. */ int texture_cache_get_file_count(void) { return *(int *)0x35070c; }

void texture_cache_load_set(int *requests,unsigned count)
{
    extern Cache texture_cache;
    Cache *cache=&texture_cache;
    Item_1389e0 *item;
    Slots used=texture_cache_slot_used_template,found=texture_cache_request_found_template,indices=texture_cache_request_slot_template;
    unsigned i,j;
    for(i=0;i<count;i++){
        for(j=0;j<5;j++){
            Item_1389e0 *loaded=&cache->slots[j];
            if(!used.v[j] && loaded->file_index==requests[i]){
                used.v[j]=1;
                found.v[i]=1;
                indices.v[i]=j;
                break;
            }
        }
    }
    for(i=0;i<5;i++)
        texture_cache_close_slot(cache,&texture_cache.slots[i]);
    for(i=0;i<count;i++){
        if(found.v[i]){
            item=&texture_cache.slots[indices.v[i]];
        }else{
            for(j=0;j<5;j++){
                if(!used.v[j]){
                    used.v[j]=1;
                    break;
                }
            }
            item=&texture_cache.slots[j];
            file_server_wait_request(file_server_read_file(cache->files[requests[i]],0,item->file_buffer),0);
        }
        item->file_index=requests[i];
        texture_cache_open_slot(cache,item);
    }
}

 void texture_cache_open_extra(Item_1389e0 *item) {
    extern Cache texture_cache;
    texture_cache_open_slot(&texture_cache, item); }

 void texture_cache_close_extra(Item_1389e0 *item) {
    extern Cache texture_cache;
    texture_cache_close_slot(&texture_cache, item); }
