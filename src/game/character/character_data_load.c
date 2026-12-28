/* character/character_data_load: 0x00161cd0 to 0x00163990. The grouping is well supported. */

#include "basic.h"
#include "ps2-helpers/ee-integer-v1.h"
#include "game/character/character_data_load.h"
#include "game/character/character_model_register.h"
#include "game/file/file_server_requests.h"
#include "game/file/fsserve.h"
#include "game/inventory/inventory.h"
#include "game/main/global_flags.h"
#include "game/main/mode_stack.h"
#include "game/map/room_lookup.h"
#include "game/memory/memory_segments.h"

typedef struct Record Record;
typedef struct Entry Entry;
typedef struct Resource Resource;

/* Inferred resident and pending actor resource lists. The caller supplies
 * space for an insertion even when the first twelve rows are occupied. */
struct Record {
    short id;
    short first;
    short third;
    short asset;
};
struct Entry {
    short f0;
    signed char prio;
    signed char f3;
    unsigned char pad4[28];
};
/* Inferred asynchronous resource loading. Selected IDs must have a
 * corresponding row in character_data_costume_file_table. */
typedef struct { short id,key; } Mapping;
/* Apparent cache for actor resources. Names, handle types and the extra
   request slot after the twelve searched entries remain provisional. */
typedef struct { short kind; signed char age, flags, variant; char state[27]; } Slot;
typedef struct { short kind, index; signed char variant, flags; short status; int id1, h1, id2,h2,id3,h3; } Request;
typedef struct { short kind,id; int x,z; short y,angle,attr,work,variant,mode; } Placement;
typedef struct { int fields[4]; Placement *entries; } Scene;
struct Resource {
    short kind;
    short first;
    short second;
    short third;
};
typedef struct { short kind,asset; int flags; } Resource_1628c0;
typedef struct { short kind; signed char stale,flags,variant; char data[27]; } Active;
typedef struct { short kind,index; signed char variant,rest[7]; void *ptr; int work[4]; } Pending;
/* Earlier verified functions from the same region inform scheduling.
   Exact source grouping remains inferred. */
/* Inferred three-part resource requests and resident allocation slots.
 * Retry flag is passed on recursive compaction but unused here. */
typedef struct { short kind,part[3]; } Resource_162b90;
typedef struct { short asset,count; void *base; } Allocation;
typedef struct { short kind; signed char stale,loaded,variant,other[3]; Allocation slots[3]; } Active_162b90;
typedef struct { void *ptr; int count; } Request_162b90;
typedef struct { short kind,index; signed char variant,other[3]; Request_162b90 req[3]; } Pending_162b90;
typedef struct {
    short f0;
    short f2;
    unsigned char pad4[0x4];
    int f8;
    unsigned char padc[0x4];
    int f10;
    unsigned char pad14[0x4];
    int f18;
    unsigned char pad1c[0x4];
} Entry_162df0;
typedef struct {
    short f0;
    short f2;
    short f4;
    short f6;
} MapEntry;
typedef struct { char bytes[8192]; } Block;
/* These are byte-range reservations. The header fields remain provisional. */
typedef struct { short used, blocks; void *base; } Reservation;
typedef struct {
    short state;
    char unused02[2];
    unsigned char pending;
    char unused05[3];
    Reservation reservations[3];
} Pool;
/* Inferred compaction of the block pool. */
typedef struct { short used,blocks; Block *base; } Allocation_163260;
typedef struct { short kind; signed char stale,loaded; int data; Allocation_163260 slots[3]; } Active_163260;
typedef struct { Block *ptr; int count; } Request_163260;
typedef struct { short kind; short info[3]; Request_163260 requests[3]; } Pending_163260;
/* Silent Hill 3 (SLUS_206.22) — 100% RAW BYTE-FOR-BYTE MATCH
 * Function: character_data_bytes_to_blocks @ 0x001636e0 (28 bytes)
 * Compiler: mwcps2-3.0.3-020716 (-O4,p)
 * Matched by: Agent + Serpentine-27B v2.1 Hybrid
 * SHA256(.text): a5a33225671f2e6e115b113df44f9648f11ff2ad26b0d2ef28d04518cffb5106
 */

typedef unsigned long ulong;

typedef int bool;
#ifndef NULL
#define NULL ((void *)0)
#endif
typedef struct Entry163700 {
    short f00;
    char pad02;
    char f03;
    char pad04[8];
    int f0c;
    int pad10;
    int f14;
    int pad18;
    int f1c;
} Entry163700;
typedef struct Buf163700 {
    char pad00[4];
    unsigned short f04;
    short f06;
    char pad08[0x38];
} Buf163700;
/* A negative kind accepts any matching ID. */
typedef struct {
    short id;
    short reserved;
    signed char kind;
    unsigned char fields[7];
    int value;
    unsigned char spare[16];
} Slot_163920;
typedef struct {
    short id;
    short val;
} Entry_163990;

extern void memmove(void *,void *,int);
extern void *character_get_player(void);
extern int character_attach_model(void *);
extern void character_list_all(Buf163700 *);
extern void *character_find(short, int);
extern void character_data_request_placed(Request *list);
extern void character_data_request_mirror(Pending *out);
extern void character_data_reserve_requests(Pending_162b90 *p,int retry);
extern int character_data_read_next_file(Entry_162df0 *entries);
static Block *character_data_alloc_blocks(int count);
extern void character_data_free_slot(Pool *pool);
static void character_data_free_blocks(Block *block, int count);
extern void character_data_compact_memory(Pending_163260 *p);
extern int character_data_get_block_count(int a0);
extern Scene *event_get_stage_table(void);
extern Placement *event_get_death_scene_placement(void);
extern int character_placement_is_needed(Placement *);
extern void game_data_set_costume(unsigned char);
extern unsigned char game_data_get_costume(void);
extern void memory_clear(void *,int);
extern int character_model_register(void *, void *, int, void *, int);
extern char *character_data_file_path_table[];
extern int character_data_file_path_table_alt[];
extern MapEntry character_model_file_table_alt[];
extern short character_data_weapon_animation_files[][15];
extern Mapping character_data_costume_item_table[];
extern Entry_163990 character_data_block_count_table[];
extern int character_data_costume_row_index;
extern short character_data_player_model_file_alt;
extern volatile short character_data_player_animation_file;
extern volatile short character_data_player_shadow_file;
extern volatile short character_data_jerky_model_file;
extern short character_data_jerky_model_file_alt;
extern short character_data_block_count;
extern int character_data_jerky_model_buffer_alt;
extern int character_data_player_shadow_buffer_alt;
extern int character_data_player_animation_buffer_alt;
extern int character_data_player_model_buffer_alt;
extern unsigned event_flags_0;
extern unsigned int event_flags_704;
extern Record character_data_costume_file_table[];
extern Block *character_data_block_memory;
extern unsigned character_data_jerky_model_buffer;
extern unsigned character_data_player_shadow_buffer;
extern unsigned character_data_player_animation_buffer;
extern unsigned character_data_player_model_buffer;

int character_data_load_update(void) {
    extern char character_data_load_requests[];
    int ret;
    int loop;

    mode_stack_push();
    ret = 0;
    loop = 1;
    while (loop) {
        switch (mode_stack_get()) {
        case 0:
            if (character_data_load_player() != 0) {
                mode_stack_set(1);
            } else {
                loop = 0;
            }
            break;
        case 1:
            character_data_prepare_requests();
            mode_stack_set(2);
            break;
        case 2:
            if (character_data_read_next_file((Entry_162df0 *)character_data_load_requests) != 0) {
                mode_stack_set(4);
            } else {
                mode_stack_set(3);
            }
            break;
        case 3:
            if (file_server_is_request_done(0, 1) != 0) {
                mode_stack_set(2);
            } else {
                loop = 0;
            }
            break;
        case 4:
            character_data_register_models();
            ret = 1;
            loop = 0;
            break;
        }
    }
    mode_stack_pop();
    return ret;
}

void character_data_init_memory(void)
{
    extern char character_data_player_model_file[];
    extern char character_data_slots[];
    extern char character_data_block_used_table[];
    extern int character_data_get_block_count(short);
    int best, middle, lastSize, i, j, id;
    character_data_player_model_buffer = character_data_bytes_to_blocks((unsigned)memory_segment_get_address(1)) * 8192;
    best = 0;
    for (i = 0; (id = character_data_costume_file_table[i].first); ++i)
        if (best < character_data_get_block_count(id)) best = character_data_get_block_count(character_data_costume_file_table[i].first);
    character_data_player_animation_buffer = character_data_player_model_buffer + ((best * 8192) & ~15);
    middle = 0;
    for (i = 0; i < 2; ++i)
        for (j = 0; (id = character_data_weapon_animation_files[i][j]); ++j)
            if (middle < character_data_get_block_count(id)) middle = character_data_get_block_count(character_data_weapon_animation_files[i][j]);
    character_data_player_shadow_buffer = character_data_player_animation_buffer + ((middle * 8192) & ~15);
    lastSize = 0;
    for (i = 0; (id = character_data_costume_file_table[i].third); ++i)
        if (lastSize < character_data_get_block_count(id)) lastSize = character_data_get_block_count(character_data_costume_file_table[i].third);
    character_data_jerky_model_buffer = character_data_player_shadow_buffer + ((lastSize * 8192) & ~15);
    character_data_block_memory = (Block *)(character_data_jerky_model_buffer + ((character_data_get_block_count(153) * 8192) & ~15));
    character_data_block_count = ((unsigned)memory_segment_get_address(1) + memory_segment_get_size(1) - ((unsigned int)character_data_block_memory)) / 8192;
    memory_clear(character_data_player_model_file, 8);
    memory_clear(character_data_slots, 512);
    memory_clear(character_data_block_used_table, character_data_block_count);
}

void character_data_discard_unloaded(void) {
    extern Entry character_data_slots[16];
    int i;
    for (i = 0; i < 16; i++) {
        if (character_data_slots[i].f0 != 0 && character_data_slots[i].f3 == 0) {
            character_data_free_slot((Pool *)&character_data_slots[i]);
        }
    }
    character_data_register_models();
}

void character_data_prepare_requests(void) {
    extern char character_data_load_requests;
    memory_clear(&character_data_load_requests, 0x180);
    character_data_request_placed((Request *)&character_data_load_requests);
    if (map_is_mirror_room(0) != 0) {
        if (((event_flags_704 >> 11) & 1) || !((event_flags_704 >> 12) & 1)) {
            character_data_request_mirror((Pending *)&character_data_load_requests);
        }
    }
    character_data_reserve_requests((Pending_162b90 *)&character_data_load_requests, 0);
}

/* SH3_RODATA 0x003be490 */
int character_data_load_player(void)
{
    extern volatile short character_data_player_model_file;
    int done=0,running=1,id;
    Record *row;
    short next;
    mode_stack_push();
    do{
        switch(mode_stack_get()){
        case 0:
            if(inventory_get_costume()){
                for(character_data_costume_row_index=0;character_data_costume_item_table[character_data_costume_row_index].id;character_data_costume_row_index++){
                    if(character_data_costume_item_table[character_data_costume_row_index].key==inventory_get_costume())break;
                }
                id=character_data_costume_item_table[character_data_costume_row_index].id;
            }else{
                if((event_flags_0>>21)&1)id=2;
                else id=1;
            }
            game_data_set_costume(id);
            for(character_data_costume_row_index=0;;character_data_costume_row_index++){
                row=&character_data_costume_file_table[character_data_costume_row_index];
                if(row->id==game_data_get_costume())break;
            }
            next=row->first;
            if(character_data_player_model_file!=next){
                character_data_player_model_file=next;
                file_server_read_file(character_data_file_path_table[character_data_player_model_file], 0, ((void *)character_data_player_model_buffer));
            }
            mode_stack_advance();
            break;
        case 2:
            next=character_data_weapon_animation_files[global_flag_is_set(11)][inventory_get_weapon()];
            if(character_data_player_animation_file!=next){
                character_data_player_animation_file=next;
                file_server_read_file(character_data_file_path_table[character_data_player_animation_file], 0, ((void *)character_data_player_animation_buffer));
            }
            mode_stack_advance();
            break;
        case 4:
            next=character_data_costume_file_table[character_data_costume_row_index].third;
            if(character_data_player_shadow_file!=next){
                character_data_player_shadow_file=next;
                file_server_read_file(character_data_file_path_table[character_data_player_shadow_file], 0, ((void *)character_data_player_shadow_buffer));
            }
            mode_stack_advance();
            break;
        case 6:
            if(character_data_jerky_model_file!=153){
                character_data_jerky_model_file=153;
                file_server_read_file(character_data_file_path_table[character_data_jerky_model_file], 0, ((void *)character_data_jerky_model_buffer));
            }
            mode_stack_advance();
            break;
        case 1: case 3: case 5: case 7:
            if(file_server_is_request_done(0,1))mode_stack_advance();
            else running=0;
            break;
        case 8:
            done=1;
            running=0;
            break;
        }
    }while(running);
    mode_stack_pop();
    return done;
}

void character_data_request_placed(Request *list)
{
    extern Resource character_model_file_table[];
    extern Slot character_data_slots[];
    int i;
    Placement *p;
    int j,k,n;
    for(i=0;i<16;i++){
        int age=character_data_slots[i].age+1;
        character_data_slots[i].age=sh3_int_min(127, age);
    }
    for(i=0;i<16;i++)
        if(character_data_slots[i].kind==inventory_get_weapon_kind())character_data_slots[i].age=0;
    if(global_flag_is_set(11))p=event_get_death_scene_placement();
    else p=event_get_stage_table()->entries;
    for(i=0;p && p->kind;i++,p++){
        if(!character_placement_is_needed(p))continue;
        for(j=0;j<16;j++){
            if(p->kind==character_data_slots[j].kind){
                if(p->variant==character_data_slots[j].variant)break;
                if(p->kind!=1){
                    character_model_unregister(character_data_slots[j].kind);
                    character_data_free_slot((Pool *)&character_data_slots[j]);
                }
            }
        }
        if(j!=16){
            character_data_slots[j].age=0;
            continue;
        }
        for(j=0;j<12;j++){
            if(p->kind==list[j].kind && p->variant==list[j].variant)break;
            if(!list[j].kind)break;
        }
        if(list[j].kind)continue;
        for(k=0,n=0;character_model_file_table[k].kind;k++){
            if(p->kind==character_model_file_table[k].kind){
                if(n==p->variant)break;
                n++;
            }
        }
        list[j].kind=p->kind;
        list[j].variant=p->variant;
        list[j].index=k;
        list[j].h1=character_data_get_block_count(character_model_file_table[k].first);
        if(character_model_file_table[k].second)list[j].h2=character_data_get_block_count(character_model_file_table[k].second);
        if(character_model_file_table[k].third)list[j].h3=character_data_get_block_count(character_model_file_table[k].third);
    }
    if(inventory_get_weapon()){
        for(i=0;i<16;i++)if(character_data_slots[i].kind==inventory_get_weapon_kind())break;
        if(i!=16)character_data_slots[i].age=0;
        else {
            for(k=0;character_model_file_table[k].kind;k++)if(character_model_file_table[k].kind==inventory_get_weapon_kind())break;
            for(i=0;i<12;i++)if(!list[i].kind)break;
            list[i].kind=inventory_get_weapon_kind();
            list[i].index=k;
            list[i].h1=character_data_get_block_count(character_model_file_table[k].first);
            if(character_model_file_table[k].third)list[i].h3=character_data_get_block_count(character_model_file_table[k].third);
        }
    }
}

void character_data_request_mirror(Pending *out)
{
    extern Resource_1628c0 character_model_file_table[];
    extern Active character_data_slots[];
    int variant,i,j,k,kind;
    int asset;
    for(i=0;character_data_costume_file_table[i].id;i++)
        if(character_data_costume_file_table[i].id==game_data_get_costume())break;
    asset=character_data_costume_file_table[i].asset;
    variant=0;
    for(i=0;character_model_file_table[i].kind;i++)
        if(character_model_file_table[i].kind==0x180){
            if(asset==character_model_file_table[i].asset)break;
            variant++;
        }
    j=i;
    for(i=0;i<16;i++){
        if(character_data_slots[i].kind==0x180){
            if(variant==character_data_slots[i].variant)break;
            character_model_unregister(0x180);
            character_data_free_slot((Pool *)&character_data_slots[i]);
        }
    }
    if(i<16)character_data_slots[i].stale=0;
    else{
        for(k=0;k<12;k++)if(!out[k].kind)break;
        out[k].kind=0x180;
        out[k].variant=variant;
        out[k].index=j;
        out[k].ptr=(void *)character_data_get_block_count(character_model_file_table[j].asset);
    }
    if(inventory_get_weapon_kind()!=0x800){
        kind=inventory_get_weapon_kind()+128;
        for(i=0;i<16;i++)
            if(kind==character_data_slots[i].kind)break;
        if(i<16)character_data_slots[i].stale=0;
        else{
            for(j=0;character_model_file_table[j].kind;j++)
                if(kind==character_model_file_table[j].kind)break;
            for(k=0;k<12;k++)if(!out[k].kind)break;
            out[k].kind=kind;
            out[k].index=j;
            out[k].ptr=(void *)character_data_get_block_count(character_model_file_table[j].asset);
        }
    }
}

void character_data_reserve_requests(Pending_162b90 *p,int retry)
{
    extern Resource_162b90 character_model_file_table[];
    extern Active_162b90 character_data_slots[];
    int index,count,i,j,asset;
    void *block;
    for(i=0;i<12;i++){
        if(!p[i].kind)continue;
        index=p[i].index;
        for(j=0;j<3;j++){
            switch(j){
            default:
                count=p[i].req[0].count;
                asset=character_model_file_table[index].part[0];
                break;
            case 1:
                count=p[i].req[1].count;
                asset=character_model_file_table[index].part[1];
                break;
            case 2:
                count=p[i].req[2].count;
                asset=character_model_file_table[index].part[2];
                break;
            }
            if(!asset)continue;
            for(;;){
                block=(void *)character_data_alloc_blocks(count);
                if(block)break;
                if(!character_data_evict_oldest()){
                    character_data_compact_memory((Pending_163260 *)p);
                    character_data_reserve_requests(p,1);
                    return;
                }
            }
            switch(j){
            case 0: p[i].req[0].ptr=block; break;
            case 1: p[i].req[1].ptr=block; break;
            case 2: p[i].req[2].ptr=block; break;
            }
        }
        for(;;){
            for(j=0;j<16;j++)if(!character_data_slots[j].kind)break;
            if(j!=16)break;
            character_data_evict_oldest();
        }
        character_data_slots[j].kind=p[i].kind;
        character_data_slots[j].variant=p[i].variant;
        character_data_slots[j].stale=0;
        character_data_slots[j].loaded=0;
        character_data_slots[j].slots[0].asset=character_model_file_table[index].part[0];
        character_data_slots[j].slots[0].count=p[i].req[0].count;
        character_data_slots[j].slots[0].base=p[i].req[0].ptr;
        character_data_slots[j].slots[1].asset=character_model_file_table[index].part[1];
        character_data_slots[j].slots[1].count=p[i].req[1].count;
        character_data_slots[j].slots[1].base=p[i].req[1].ptr;
        character_data_slots[j].slots[2].asset=character_model_file_table[index].part[2];
        character_data_slots[j].slots[2].count=p[i].req[2].count;
        character_data_slots[j].slots[2].base=p[i].req[2].ptr;
    }
}

int character_data_read_next_file(Entry_162df0 *entries) {
    int i;
    for (i = 0; i < 12; i++) {
        if (entries[i].f0 == 0) {
            continue;
        }
        if (entries[i].f8 != 0) {
            file_server_read_file((void *)(character_data_file_path_table_alt[character_model_file_table_alt[entries[i].f2].f2]), 0, (void *)entries[i].f8);
            entries[i].f8 = 0;
            return 0;
        }
        if (entries[i].f10 != 0) {
            file_server_read_file((void *)(character_data_file_path_table_alt[character_model_file_table_alt[entries[i].f2].f4]), 0, (void *)entries[i].f10);
            entries[i].f10 = 0;
            return 0;
        }
        if (entries[i].f18 != 0) {
            file_server_read_file((void *)(character_data_file_path_table_alt[character_model_file_table_alt[entries[i].f2].f6]), 0, (void *)entries[i].f18);
            entries[i].f18 = 0;
            return 0;
        }
    }
    return 1;
}

static Block *character_data_alloc_blocks(int count)
{
    extern unsigned char character_data_block_used_table[];
    unsigned char *base;
    int index = 0;
    int n, limit = character_data_block_count;

    base = character_data_block_used_table;
    goto check;
scan:
    n = 0;
    if (n < count) {
        do {
            if (index + n >= limit || *(const unsigned char *)(n + (unsigned)(base + index)))
                break;
        } while (++n < count);
    }
    if (n == count) {
        for (n = 0; n < count; ++n)
            character_data_block_used_table[index + n] = 1;
        return (Block *)((unsigned)character_data_block_memory + ((index * 8192) & ~15));
    }
    index += n;
    ++index;
check:
    if (index < limit)
        goto scan;
    return 0;
}

int character_data_evict_oldest(void) {
    extern Entry character_data_slots[16];
    int bestIdx;
    int bestPrio;
    int i;
    Entry *e;

    bestIdx = -1;
    bestPrio = 0;
    for (i = 0; i < 16; i++) {
        if (character_data_slots[i].f0 != 0 && character_data_slots[i].prio > bestPrio) {
            bestPrio = character_data_slots[i].prio;
            bestIdx = i;
        }
    }
    if (bestIdx == -1) {
        return 0;
    }
    e = &character_data_slots[bestIdx];
    if (e->f0 != 1) {
        character_model_unregister(e->f0);
    }
    character_data_free_slot((Pool *)e);
    return 1;
}

void character_data_free_slot(Pool *pool)
{
    pool->state = 0;
    pool->pending = 0;
    if (pool->reservations[0].used) {
        character_data_free_blocks(pool->reservations[0].base, pool->reservations[0].blocks);
        pool->reservations[0].used = 0;
    }
    if (pool->reservations[1].used) {
        character_data_free_blocks(pool->reservations[1].base, pool->reservations[1].blocks);
        pool->reservations[1].used = 0;
    }
    if (pool->reservations[2].used) {
        character_data_free_blocks(pool->reservations[2].base, pool->reservations[2].blocks);
        pool->reservations[2].used = 0;
    }
}

static void character_data_free_blocks(Block *block, int count)
{
    extern unsigned char character_data_block_used_table[];
    int index, i;
    if (!block) return;
    index = ((char *)block - (char *)character_data_block_memory) / 8192;
    for (i = 0; i < count; ++i) character_data_block_used_table[index+i] = 0;
}

void character_data_compact_memory(Pending_163260 *p)
{
    extern Active_163260 character_data_slots[];
    unsigned addr[48];
    int index[48];
    int i,count;
    unsigned temp;
    int j;
    for(i=0;i<12;i++){
        if(p[i].kind){
            character_data_free_blocks(p[i].requests[0].ptr,p[i].requests[0].count);
            character_data_free_blocks(p[i].requests[1].ptr,p[i].requests[1].count);
            character_data_free_blocks(p[i].requests[2].ptr,p[i].requests[2].count);
        }
    }
    for(i=0;i<16;i++)
        if(character_data_slots[i].kind && !character_data_slots[i].loaded)character_data_free_slot((Pool *)&character_data_slots[i]);
    count=0;
    for(i=0;i<16;i++){
        if(character_data_slots[i].kind){
            if(character_data_slots[i].slots[0].base){
                addr[count]=(unsigned)character_data_slots[i].slots[0].base;
                index[count++]=i*3+0;
            }
            if(character_data_slots[i].slots[1].base){
                addr[count]=(unsigned)character_data_slots[i].slots[1].base;
                index[count++]=i*3+1;
            }
            if(character_data_slots[i].slots[2].base){
                addr[count]=(unsigned)character_data_slots[i].slots[2].base;
                index[count++]=i*3+2;
            }
        }
    }
    for(i=0;i<count-1;i++){
        for(j=i+1;j<count;j++){
            if(addr[j]<addr[i]){
                temp=addr[i];
                addr[i]=addr[j];
                addr[j]=temp;
                temp=index[i];
                index[i]=index[j];
                index[j]=temp;
            }
        }
    }
    for(i=0;i<count;i++){
        Block *next,*old;
        int size;
        switch(index[i]%3){
        default:
            old=character_data_slots[index[i]/3].slots[0].base;
            size=character_data_slots[index[i]/3].slots[0].blocks;
            break;
        case 1:
            old=character_data_slots[index[i]/3].slots[1].base;
            size=character_data_slots[index[i]/3].slots[1].blocks;
            break;
        case 2:
            old=character_data_slots[index[i]/3].slots[2].base;
            size=character_data_slots[index[i]/3].slots[2].blocks;
            break;
        }
        character_data_free_blocks(old,size);
        next=character_data_alloc_blocks(size);
        memmove(next,old,size<<13);
        switch(index[i]%3){
        default: character_data_slots[index[i]/3].slots[0].base=next; break;
        case 1: character_data_slots[index[i]/3].slots[1].base=next; break;
        case 2: character_data_slots[index[i]/3].slots[2].base=next; break;
        }
    }
    for(i=0;i<16;i++){
        if(character_data_slots[i].kind){
            if(character_data_slots[i].kind!=1){
                character_model_unregister(character_data_slots[i].kind);
                character_model_register(character_data_slots[i].slots[0].base, character_data_slots[i].slots[1].base, 0, character_data_slots[i].slots[2].base, character_data_slots[i].kind);
            }
            character_data_slots[i].loaded=1;
        }
    }
}

#define true 1
#define false 0
s32 character_data_bytes_to_blocks(s32 a0) {
    return (a0 + 0x1fff) / 0x2000;
}
#undef true
#undef false

void character_data_register_models(void) {
    extern Entry163700 character_data_slots[16];
    Buf163700 buf[32];
    int i;
    int j;

    if (character_data_player_model_file_alt) {
        character_model_unregister(0x100);
        character_model_register((void *)character_data_player_model_buffer_alt, (void *)character_data_player_animation_buffer_alt, 0, (void *)character_data_player_shadow_buffer_alt, 0x100);
    }
    if (character_data_jerky_model_file_alt) {
        character_model_unregister(0x900);
        character_model_register((void *)character_data_jerky_model_buffer_alt, 0, 0, 0, 0x900);
    }
    for (i = 0; i < 16; i++) {
        if (character_data_slots[i].f00) {
            if (character_data_slots[i].f00 != 1) {
                character_model_unregister(character_data_slots[i].f00);
                character_model_register((void *)character_data_slots[i].f0c, (void *)character_data_slots[i].f14, 0, (void *)character_data_slots[i].f1c, character_data_slots[i].f00);
            }
            character_data_slots[i].f03 = 1;
        }
    }
    character_model_link_all();
    character_attach_model((void *)(character_get_player()));
    character_list_all(buf);
    for (i = 0; i < 32; i++) {
        if (buf[i].f04) {
            if (buf[i].f04 != 0x900) {
                for (j = 0; j < 16; j++) {
                    if (buf[i].f04 == character_data_slots[j].f00) {
                        break;
                    }
                }
                if (j == 16) {
                    continue;
                }
            }
            character_attach_model((void *)(character_find(buf[i].f04, buf[i].f06)));
        }
    }
}

int character_data_get_animation_file(int id, int skip)
{
    extern const Resource character_model_file_table[];
    int i = 0, offset = 0;
    const Resource *entry;
    int key;
    while (entry = (const Resource *)((const unsigned char *)character_model_file_table + offset),
           (key = entry->kind) != 0) {
        if (id == (short)key) {
            if (skip == 0)
                break;
            --skip;
        }
        offset += sizeof(Resource);
        ++i;
    }
    return character_model_file_table[i].second;
}

void *character_data_find_loaded(int id, int kind)
{
    extern Slot_163920 character_data_slots[16];
    int i, offset;
    for (i = 0, offset = 0; i < 16; ++i, offset += sizeof(Slot_163920)) {
        const Slot_163920 *slot = (const Slot_163920 *)((const unsigned char *)character_data_slots + offset);
        if (id == slot->id && (kind < 0 || kind == slot->kind))
            return (void *)(character_data_slots[i].value);
    }
    return 0;
}

int character_data_get_block_count(int a0) {
    int i;
    int id;

    for (i = 0; (id = character_data_block_count_table[i].id) != 0; i++) {
        if (a0 == (short)id) {
            return character_data_block_count_table[i].val;
        }
    }
    return character_data_bytes_to_blocks(fsserve_get_file_size((void *)character_data_file_path_table_alt[a0]));
}
