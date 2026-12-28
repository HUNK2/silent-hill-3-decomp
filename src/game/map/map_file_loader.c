/* map/map_file_loader: 0x0027b460 to 0x0027f030. The grouping is well supported. */

#include "game/map/map_file_loader.h"
#include "game/debug/fs_charge_debug_command.h"
#include "game/debug/map_loader_debug_print.h"
#include "game/file/fs_charge.h"
#include "game/file/fsserve.h"
#include "game/main/thread_control_import.h"
#include "game/map/map_cell_position.h"
#include "game/map/map_file_path.h"

typedef struct Entry Entry;
typedef struct Pool Pool;
typedef struct File File;
typedef struct Link Link;
typedef struct Index Index;

/* The per-slot table layout follows 0027d210. */
/* The 28-byte stride and table offset follow the original address calculation. Field names are provisional. */
struct Entry {
    int resource_index;
    int unknown;
    int address;
    int size;
    int previous_address;
    int extra;
    int is_pending;
};
/* Each list entry has a 356-byte file index after its two links. */
/* --O0 matches the stack spills, preserved conditionals and unscheduled calls.
   Stage file groups inferred from filename extensions. */
struct File {
    int type;
    int group;
    int size;
    signed char name[32];
};
struct Link {
    Link *next;
    Link *previous;
    int room_id;
    File files[8];
};
/* Packed file selectors and the job array are inferred from adjacent uses. */
struct Pool {
    int state[9];
    Link cache_entries[64];
    Entry resources[39];
    char reserved5f68[0x8];
    int tracked_requests[16];
};
struct Entry_27b570 { int first, second; };
typedef struct { int a; char pad[24]; } Entry_27b640;
 typedef struct { char pad[0x5b3c]; Entry_27b640 entries[]; } S;
struct Index {
    int room_id;
    File files[8];
};
/* Opaque group handle. Only identity comparisons are visible here. */
typedef struct { int unknown, number; void *group; unsigned size; char name[28]; } File_27c6f0;
/* --O0 inferred from stack spills and unscheduled calls. Grid weights and group semantics provisional. */
typedef struct { int x, z; float distance; } Cell;
/* The loader callback forwards its fifth argument as the destination cursor. Other field meanings are provisional. */
typedef int (*Callback)(int, int, int, int, void *);
/* --O0 from the argument spills and unscheduled calls. Provisional load/unload notifications.
   map_file_hook_empty is an empty hook in this build. */
typedef int (*Notify)(void *, int, void *, int);
typedef struct {
    Notify load, unload;
    void *context;
    void *key[4];
    char *label[4];
    int active;
    void *last;
    int size;
} Watch;
typedef struct { void *data; int fields[13]; } Entry_27ef40;

extern int debug_printf(char *, ...);
extern void DIntr(void);
extern void EIntr(void);
extern int strcmp(const char *, const char *);
extern void player_get_position(float *);
extern void *fsChargeInitCtrl(int, int, Callback, int, void *, int, void *, int, void *, int, int);
extern int fs_charge_clear_requests(void *);
extern int fs_charge_get_request(int *, int, int *, int, int, int, int, int);
extern int fs_charge_get_request_status(int *, int, int, int, int, int, int *);
extern int map_file_cache_unlink(Link *node);
extern int map_file_cache_move_to_front(Link *p);
extern int map_file_read(const char *name, int offset, void *buffer, int length);
extern int map_file_make_name(File *file, int stage, int room, const signed char *suffix);
extern int map_file_build_list(Index *index, int id);
extern int map_file_get_list(Index *out,int id);
extern unsigned map_file_list_get_group_size(const File_27c6f0 *files, void *group);
extern unsigned map_file_list_set_group_addresses(const File_27c6f0 *files, void *group, unsigned char *base);
extern unsigned map_file_list_set_group_pending(const File_27c6f0 *files, void *group, int value);
extern int map_resource_get_state(int index, int *current, int *previous);
extern int map_resource_update_callback(Watch *w, int cancel);
extern int debug_text_printf(int, int, int, int, int, int, int, int);
extern int map_id_unpack(int *, int *, int);
extern void map_file_set_id(void *, int, int);
extern char map_file_movie_entry_text[];
extern char map_file_global_texture_suffix_text[];
extern char map_file_shared_transparent_suffix_text[];
extern char map_file_global_camera_suffix_text[];
extern char map_file_global_uni_suffix_text[];
extern char map_file_demo_entry_text[];
extern char map_file_transparent_suffix_text[];
extern char map_file_ded_suffix_text[];
extern char map_file_uni_suffix_text[];
extern char map_file_collision_suffix_text[];
extern char map_file_geometry_suffix_text[];
extern char map_file_kg2_suffix_text[];
extern char map_file_light_suffix_text[];
extern char map_file_lv_suffix_text[];
extern char map_file_camera_suffix_text[];
extern unsigned char map_file_debug_header_format_text[];
extern unsigned char map_file_debug_id_heading_text[];
extern unsigned char map_file_debug_group_heading_text[];
extern unsigned char map_file_debug_address_heading_text[];
extern unsigned char map_file_debug_size_heading_text[];
extern unsigned char map_file_debug_priority_heading_text[];
extern unsigned char map_file_debug_rate_heading_text[];
extern unsigned char map_file_debug_last_heading_text[];
extern const char map_file_request_line_format_text[];
extern char map_resource_remove_message_text[];
extern char map_resource_init_message_text[];
extern unsigned char map_file_request_work[];
extern int map_file_buffer_size;
extern int map_file_second_buffer;
extern int map_file_second_buffer_size;
extern int map_file_cache_is_initialized;
extern int map_file_semaphore;
extern int map_file_request_count;
extern int map_file_tracked_request_count;
extern float map_file_last_request_position_y;
extern float map_file_last_request_position_z;
extern int map_file_last_request_cell;
extern float map_file_reload_distance;
extern float map_file_requested_position;
extern float map_file_requested_position_y;
extern float map_file_requested_position_z;
extern int map_file_current_room_cell;
extern int map_file_room_buffer_side;
extern int map_file_debug_is_enabled;
extern int map_file_debug_draws_cells;
extern int map_file_debug_follows_player;
extern int map_file_debug_follows_stage;
extern int map_file_debug_stage;
extern float map_file_debug_position;
extern float map_file_debug_position_y;
extern float map_file_debug_position_z;
extern int map_file_debug_repeat;
extern int map_file_debug_watch_id;
extern int map_file_debug_watch_file_index;
extern int map_file_debug_watch_offset;
extern char map_file_debug_watch_name[];
extern char *map_file_debug_watch_name_pointer;
extern int map_file_debug_read_is_requested;
extern int map_file_debug_read_result;
extern int map_file_debug_read_id_and_group;
extern void *map_file_debug_read_buffer;
extern int map_file_debug_read_offset;
extern int map_file_debug_read_size;
extern int map_file_debug_read_unused_argument;
extern void *map_file_charge_control;
extern Link *map_file_cache_head;
extern Link *map_file_cache_tail;
extern int map_file_requested_stage;

/* Signature provisional. */ void map_file_hook_empty(void) {  }

#pragma optimization_level 0
void map_file_reset_entry(int index, int mode)
{
    extern Pool map_file_buffer_start;
    map_file_buffer_start.resources[index].resource_index = index;
    map_file_buffer_start.resources[index].address = 0;
    map_file_buffer_start.resources[index].previous_address = 0;
    map_file_buffer_start.resources[index].is_pending = 0;
}
#pragma optimization_level reset

#pragma optimization_level 0
void map_resource_clear_addresses(void)
{
    extern char map_file_buffer_start[];
    int index;
    for(index=0;index<39;++index)
    *(int *)(map_file_buffer_start+index*28+0x5b2c) = 0;
}
#pragma optimization_level reset

#pragma optimization_level 0
void map_resource_set(volatile int index, volatile int first, volatile int second)
{
    extern char map_file_buffer_start[];
    ((struct Entry_27b570 *)(map_file_buffer_start+index*28+0x5b2c))->first=first;
    ((struct Entry_27b570 *)(map_file_buffer_start+index*28+0x5b2c))->second=second;
}
#pragma optimization_level reset

#pragma optimization_level 0
void map_resource_clear_pending(void)
{
    extern char map_file_buffer_start[];
    int index;
    for(index=0;index<39;++index)
    *(int *)(map_file_buffer_start+index*28+0x5b3c) = 0;
}
#pragma optimization_level reset

#pragma optimization_level 0
void map_resource_set_pending(int i,int x) {
    extern S map_file_buffer_start; map_file_buffer_start.entries[i].a=x; }
#pragma optimization_level reset

#pragma optimization_level 0
void map_resource_init_entries(void)
{
    map_file_reset_entry(1, -1);
    map_file_reset_entry(2, -1);
    map_file_reset_entry(3, -1);
    map_file_reset_entry(4, -1);
    map_file_reset_entry(5, -1);
    map_file_reset_entry(6, -1);
    map_file_reset_entry(7, 0);
    map_file_reset_entry(8, 1);
    map_file_reset_entry(9, 2);
    map_file_reset_entry(10, 3);
    map_file_reset_entry(11, -1);
    map_file_reset_entry(12, 0);
    map_file_reset_entry(13, 1);
    map_file_reset_entry(14, 2);
    map_file_reset_entry(15, 3);
    map_file_reset_entry(16, -1);
    map_file_reset_entry(17, 0);
    map_file_reset_entry(18, 1);
    map_file_reset_entry(19, 2);
    map_file_reset_entry(20, 3);
    map_file_reset_entry(21, -1);
    map_file_reset_entry(22, 0);
    map_file_reset_entry(23, 1);
    map_file_reset_entry(24, 2);
    map_file_reset_entry(25, 3);
    map_file_reset_entry(26, -1);
    map_file_reset_entry(27, 0);
    map_file_reset_entry(28, 1);
    map_file_reset_entry(29, 2);
    map_file_reset_entry(30, 3);
    map_file_reset_entry(31, -1);
    map_file_reset_entry(32, 0);
    map_file_reset_entry(33, 1);
    map_file_reset_entry(34, 2);
    map_file_reset_entry(35, 3);
    map_file_reset_entry(36, -1);
    map_file_reset_entry(37, -1);
    map_file_reset_entry(38, -1);
}
#pragma optimization_level reset

#pragma optimization_level 0
void map_file_cache_init(void)
{
    extern Pool map_file_buffer_start;
    Link *item, *prev;
    int i, initialized;
    DIntr();
    initialized = map_file_cache_is_initialized;
    map_file_cache_is_initialized = 1;
    EIntr();
    if (!initialized) {
        map_file_semaphore = thread_import_create_sema(1, 1, 0);
        for (i = 0, prev = 0; i < 64; ++i, prev = item) {
            item = &map_file_buffer_start.cache_entries[i];
            item->room_id = 0;
            item->previous = prev;
            if (prev) prev->next = item;
            else map_file_cache_head = item;
        }
        prev->next = 0;
        map_file_cache_tail = prev;
    }
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_file_cache_unlink(Link *node)
{
    Link *before, *after;
    if (!node) return 0;
    before = node->next;
    after = node->previous;
    if (!before) map_file_cache_tail = after;
    else before->previous = after;
    if (!after) map_file_cache_head = before;
    else after->next = before;
    return 1;
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_file_cache_move_to_front(Link *p)
{
    if(map_file_cache_head==p) return 0;
    map_file_cache_unlink(p);
    if((p->next=map_file_cache_head)==0) map_file_cache_tail=p;
    else p->next->previous=p;
    p->previous=0;
    map_file_cache_head=p;
    return 1;
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_file_get_size(int id,int *out)
{
    int result;
    int info[24];
    int status=fsserve_stat((void *)id, info);
    if(out) *out=info[8];
    if(status<0) result=0;
    else result=1;
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_file_read(const char *name, int offset, void *buffer, int length)
{
    int result;
    if (*name == '*') {
        result = length;
    } else {
        if (!strcmp(name, map_file_debug_watch_name)) map_file_hook_empty();
        else map_file_hook_empty();
        result = fsserve_transfer_file(name, 0, 0, offset, buffer, length);
    }
    if (result < 0) map_file_hook_empty();
    else map_file_hook_empty();
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_file_make_name(File *file, int stage, int room, const signed char *suffix)
{
    int present, number, length, size;
    if (suffix[0] == '*') {
        switch (suffix[1]) {
        case 'd':
            length = map_path_append(file->name, suffix, 32);
            present = 1;
            size = 0x210000;
            break;
        case 'm':
            length = map_path_append(file->name, suffix, 32);
            present = 1;
            size = 0x700000;
            break;
        }
    } else {
        number = (int)map_cell_get_file_number(stage, (void *)room);
        if (!room || number) {
            length = map_path_build(file->name, stage, number, suffix, 32);
            present = map_file_get_size((int)file->name, &size);
        } else {
            file->name[0] = 0;
            present = 0;
        }
    }
    if (present) file->size = size;
    return present;
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_file_set_room(int mode)
{
    if(map_file_cache_is_initialized){
        int changed;
        thread_import_wait_sema(map_file_semaphore);
        changed=map_file_current_room_cell!=mode;
        if(changed){
            map_file_current_room_cell=mode;
            map_file_room_buffer_side=!map_file_room_buffer_side;
        }
        thread_import_signal_sema(map_file_semaphore);
        return changed;
    }
    return -1;
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_file_get_placement(int stage, int room, int *split, int *bank, int *invert)
{
    int result = 0;
    int divided, reverse, index, cell;
    int x, y;
    divided = map_is_split_stage(stage);
    if (split) *split = divided;
    if (!room) {
        result = 1;
        if (bank) *bank = -1;
        if (invert) *invert = 0;
    } else if ((result = map_cell_unpack(&x, &y, room)) != 0) {
        if (divided) {
            if (bank) {
                index = (x & 1) + ((y & 1) << 1);
                *bank = index;
            }
            if (invert) *invert = ((x ^ y) & 2) >> 1;
        } else {
            if (bank) *bank = -1;
            if (invert) {
                cell = map_find_room(stage, room);
                if (map_file_cache_is_initialized) {
                    thread_import_wait_sema(map_file_semaphore);
                    if (cell == map_file_current_room_cell) reverse = map_file_room_buffer_side != 0;
                    else reverse = map_file_room_buffer_side == 0;
                    thread_import_signal_sema(map_file_semaphore);
                }
                *invert = reverse;
            }
        }
    }
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_file_get_part_index(int a,int b)
{
    int result;
    if(!map_file_get_placement(a,b,0,&result,0)) result=-1;
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_file_build_list(Index *index, int id)
{
    int stage, room;
    int count, shared, slot, group;
    File *file;
    index->room_id = id;
    file = index->files;
    if (map_id_unpack(&stage, &room, id)) {
        shared = map_is_split_stage(stage);
        if (stage == 99) {
            if (room == 0) {
                if (map_file_make_name(file, stage, 0, (signed char *)map_file_movie_entry_text)) {
                    file->type = 2;
                    file->group = 0;
                    ++file;
                }
            }
        } else if (room == 0) {
            if (map_file_make_name(file, stage, 0, (signed char *)map_file_global_texture_suffix_text)) {
                file->type = 3;
                file->group = 0;
                ++file;
            }
            if (shared) {
                if (map_file_make_name(file, stage, 0, (signed char *)map_file_shared_transparent_suffix_text)) {
                    file->type = 4;
                    file->group = 0;
                    ++file;
                }
                if (map_file_make_name(file, stage, 0, (signed char *)map_file_global_camera_suffix_text)) {
                    file->type = 5;
                    file->group = 0;
                    ++file;
                }
                if (map_file_make_name(file, stage, room, (signed char *)map_file_global_uni_suffix_text)) {
                    file->type = 37;
                    file->group = 0;
                    ++file;
                }
            } else {
                if (map_file_make_name(file, stage, 0, (signed char *)map_file_demo_entry_text)) {
                    file->type = 1;
                    file->group = 0;
                    ++file;
                }
            }
        } else {
            slot = map_file_get_part_index(stage, room);
            group = 1;
            if (!shared) {
                if (map_file_make_name(file, stage, room, (signed char *)map_file_transparent_suffix_text)) {
                    file->type = 4;
                    file->group = group;
                    ++file;
                }
                if (map_file_make_name(file, stage, room, (signed char *)map_file_ded_suffix_text)) {
                    file->type = 36;
                    file->group = group;
                    ++file;
                }
                if (map_file_make_name(file, stage, room, (signed char *)map_file_uni_suffix_text)) {
                    file->type = 38;
                    file->group = group;
                    ++file;
                }
            }
            if (shared) group = 4;
            if (map_file_make_name(file, stage, room, (signed char *)map_file_collision_suffix_text)) {
                file->type = slot + 7;
                file->group = group;
                ++file;
            }
            if (shared) group = 3;
            if (map_file_make_name(file, stage, room, (signed char *)map_file_geometry_suffix_text)) {
                file->type = slot + 12;
                file->group = group;
                ++file;
            } else if (shared) {
                /* Empty missing-map path. Any original diagnostic is uncertain. */
                (void)0;
            }
            if (map_file_make_name(file, stage, room, (signed char *)map_file_kg2_suffix_text)) {
                file->type = slot + 17;
                file->group = group;
                ++file;
            }
            if (map_file_make_name(file, stage, room, (signed char *)map_file_light_suffix_text)) {
                file->type = slot + 22;
                file->group = group;
                ++file;
            }
            if (map_file_make_name(file, stage, room, (signed char *)map_file_lv_suffix_text)) {
                file->type = slot + 27;
                file->group = group;
                ++file;
            }
            if (shared) group = 2;
            if (map_file_make_name(file, stage, room, (signed char *)map_file_camera_suffix_text)) {
                file->type = slot + 32;
                file->group = group;
                ++file;
            }
        }
    }
    count = file - index->files;
    while (file < index->files + 8) {
        file->name[0] = 0;
        file->type = 0;
        ++file;
    }
    return count;
}
#pragma optimization_level reset

#pragma optimization_level 0
int *map_file_cache_find(int id)
{
    Link *p;
    int *result;
    for(p=map_file_cache_head;p;p=p->next){
        if(p->room_id==id) break;
    }
    if(!p){
        p=map_file_cache_tail;
        map_file_build_list((Index *)&p->room_id,id);
    }
    if(p) map_file_cache_move_to_front(p);
    if(p) result=&p->room_id;
    else result=0;
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_file_get_list(Index *out,int id)
{
    Index *p;
    int result=0;
    if(map_file_cache_is_initialized){
        thread_import_wait_sema(map_file_semaphore);
        if(out){
            p=(Index *)map_file_cache_find(id);
            if(p) *out=*p;
            result=1;
        }
        thread_import_signal_sema(map_file_semaphore);
    } else p=0;
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
unsigned map_file_list_get_group_size(const File_27c6f0 *files, void *group)
{
    extern unsigned map_file_group_alignment;
    int i;
    unsigned total = 0;
    if (files) {
        for (i = 0; i < 8; ++i) {
            if (files[i].name[0] == 0) break;
            if (files[i].group == group) {
                total += files[i].size;
                total += -total & 0x7ff;
            }
        }
        total += -total & (map_file_group_alignment - 1);
    }
    return total;
}
#pragma optimization_level reset

#pragma optimization_level 0
unsigned map_file_list_set_group_addresses(const File_27c6f0 *files, void *group, unsigned char *base)
{
    extern unsigned map_file_group_alignment;
    int i;
    unsigned total = 0;
    unsigned char *dest;
    unsigned size;
    int number;
    if (files) {
        for (i = 0; i < 8; ++i) {
            if (files[i].name[0] == 0) break;
            if (files[i].group == group) {
                if (base) {
                    dest = base;
                    dest += total;
                } else dest = 0;
                number = files[i].number;
                size = files[i].size;
                map_resource_set(number, (int)dest, size);
                total += size;
                total += -total & 0x7ff;
            }
        }
        total += -total & (map_file_group_alignment - 1);
    }
    return total;
}
#pragma optimization_level reset

#pragma optimization_level 0
unsigned map_file_list_set_group_pending(const File_27c6f0 *files, void *group, int value)
{
    extern unsigned map_file_group_alignment;
    int i;
    unsigned total = 0;
    int number;
    if (files) {
        for (i = 0; i < 8; ++i) {
            if (files[i].name[0] == 0) break;
            if (files[i].group == group) {
                number = files[i].number;
                map_resource_set_pending(number, value);
                total += files[i].size;
                total += -total & 0x7ff;
            }
        }
        total += -total & (map_file_group_alignment - 1);
    }
    return total;
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_file_get_group_size(int a,int b)
{
    char work[0x170];
    int result=0;
    if (map_file_get_list((Index *)work, a)) result=map_file_list_get_group_size((File_27c6f0 *)work, (void *)b);
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
char *map_file_get_group_address(int *info, int kind, int *reverse)
{
    extern int map_file_group_alignment;
    extern char *map_file_buffer_start;
    int first, second, split, bank, invert;
    int id, key, direction;
    char *result;
    int offset, displacement, available;
    direction = 0;
    result = 0;
    id = *info;
    if (map_id_unpack(&first, &second, id) && map_file_get_placement(first, second, &split, &bank, &invert)) {
        if (!second) offset = 0;
        else {
            key = map_id_pack(first, 0);
            offset = map_file_get_group_size(key, 0);
            available = map_file_buffer_size - offset;
            if (split) available /= 4;
            else {
                bank = 0;
                direction = invert;
            }
            available &= ~(map_file_group_alignment - 1);
            offset += available * bank;
            displacement = 0;
            switch (kind) {
            case 2: displacement += map_file_list_get_group_size((File_27c6f0 *)info, (void *)3);
            case 3: displacement += map_file_list_get_group_size((File_27c6f0 *)info, (void *)4);
            case 1: case 4: break;
            }
            available -= map_file_list_get_group_size((File_27c6f0 *)info, (void *)kind);
            if (invert) displacement = available - displacement;
            offset += displacement;
        }
        result = map_file_buffer_start + offset;
    }
    if (reverse) *reverse = direction;
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_file_read_group(int id, char *buffer, int offset, int size, int group)
{
    extern int map_file_read(signed char *, int, void *, int);
    Index index;
    int x, y;
    int total = 0, type;
    signed char *name;
    int i, length, aligned;
    if (offset < map_file_debug_watch_offset) map_file_hook_empty();
    else if (offset == map_file_debug_watch_offset) map_file_hook_empty();
    else map_file_hook_empty();
    if (map_file_get_list(&index, id)) {
        if (id == map_file_debug_watch_id) map_file_hook_empty();
        else map_file_hook_empty();
        for (i = 0; size > 0 && i < 8; i++) {
            name = index.files[i].name;
            if (i == map_file_debug_watch_file_index) map_file_hook_empty();
            else map_file_hook_empty();
            if (*name == 0) break;
            if (index.files[i].group == group) {
                length = index.files[i].size;
                if (length) {
                    aligned = length + (-length & 0x7ff);
                    if (aligned < offset) offset -= aligned;
                    else {
                        length -= offset;
                        if (size < length) length = size;
                        aligned -= offset;
                        if (size < aligned) aligned = size;
                        total += map_file_read(name, offset, buffer, length);
                        type = index.files[i].type;
                        if (type >= 16 && type < 21 && !offset) {
                            map_id_unpack(&x, &y, id);
                            map_file_set_id(buffer, x, y);
                        }
                        size -= aligned;
                        buffer += aligned;
                        offset = 0;
                    }
                }
            }
        }
    }
    if (total < 0) map_file_hook_empty();
    else map_file_hook_empty();
    return total;
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_file_read_callback(int unused1,int packed,int offset,int size,void *buffer)
{
    char *data=buffer;
    int lower=packed&0x00ff00ff;
    int upper=(packed&0x0f000000)>>24;
    return map_file_read_group(lower,data,offset,size,upper);
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_file_init(char *a, int b, char *c, int d)
{
    extern char *map_file_buffer_start;
    extern int map_file_group_alignment;
    extern float map_file_last_request_position;
    void *work = map_file_request_work;
    int bytes = 0xc000;
    map_resource_init_entries();
    map_file_cache_init();
    map_file_charge_control = fsChargeInitCtrl(0x10000, 48, map_file_read_callback, 0, a, b, c, d, work, bytes, 28);
    map_file_buffer_start = a;
    map_file_buffer_size = b;
    map_file_second_buffer = (int)c;
    map_file_second_buffer_size = d;
    map_file_group_alignment = 0x10000;
    map_file_last_request_position = 0.0f;
    map_file_last_request_position_y = 0.0f;
    map_file_last_request_position_z = 0.0f;
    map_file_last_request_cell = 0;
    map_file_current_room_cell = 0;
    map_file_room_buffer_side = 0;
    map_file_debug_watch_name_pointer = map_file_debug_watch_name;
    return 1;
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_resource_get_state(int index, int *current, int *previous)
{
    extern Pool map_file_buffer_start;
    Entry *entry;
    int result, changed, state, last;

    if (0 <= index && index < 39) entry = &map_file_buffer_start.resources[index];
    else entry = 0;
    if (entry) {
        state = entry->address;
        last = entry->previous_address;
        changed = 1;
        if (entry->is_pending && !entry->address) changed = 0;
        result = changed;
        entry->previous_address = entry->address;
        if (current) *current = state;
        if (previous) *previous = last;
    } else result = -1;
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_resource_get_size(int index)
{
    extern Pool map_file_buffer_start;
    Entry *e;
    int value;
    if (0 <= index && index < 39) e = &map_file_buffer_start.resources[index];
    else e = 0;
    if (e) {
        if (e->address) value = e->size;
        else value = 0;
    } else value = 0;
    return value;
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_resource_forget_previous(int index)
{
    extern Pool map_file_buffer_start;
    Entry *e;
    if (0 <= index && index < 39) e = &map_file_buffer_start.resources[index];
    else e = 0;
    if (e) e->previous_address = 0;
    return e != 0;
}
#pragma optimization_level reset

#pragma optimization_level 2
int map_file_debug_print_header(void)
{
    debug_text_printf((int)map_file_debug_header_format_text,(int)map_file_debug_id_heading_text,(int)map_file_debug_group_heading_text,(int)map_file_debug_address_heading_text,(int)map_file_debug_size_heading_text,(int)map_file_debug_priority_heading_text,(int)map_file_debug_rate_heading_text,(int)map_file_debug_last_heading_text);
    return 0;
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_file_add_request(unsigned key, unsigned group, unsigned flag, int a, int b, int c, int d, int e)
{
    extern void debug_text_printf(const char *, ...);
    int result = 0;
    debug_text_printf(map_file_request_line_format_text, key, group, a, b, c, d, e);
    result = fs_charge_add_request(map_file_charge_control, (key & 0xff00ff) | ((group & 15) << 24) | ((flag & 1) << 31), a, b, c, d, e);
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_file_track_request(volatile int value)
{
    extern char map_file_buffer_start[];
    int index=map_file_tracked_request_count;
    if(value>=0 && index<16) {
        map_file_tracked_request_count=index+1;
        ((int *)(map_file_buffer_start+index*4+0x5f70))[0]=value;
    } else index=-1;
    return index;
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_file_request_group(int id, int group, int offset, int count, int track, int mark)
{
    int result = -1;
    int size;
    unsigned char *dest;
    Index index;
    int reverse;
    if (count > 0 && map_file_get_list(&index, id)) {
        size = map_file_list_get_group_size((File_27c6f0 *)&index, (void *)group);
        if (size > 0) {
            dest = (unsigned char *)map_file_get_group_address((int *)&index, group, &reverse);
            if (count >= 0x10000) {
                count = 0x10000;
                if (mark) map_file_list_set_group_pending((File_27c6f0 *)&index, (void *)group, 1);
            }
            result = map_file_add_request(id, group, reverse, (int)dest, size, offset, count, track);
            if (result >= 0) map_file_request_count++;
            if (track) map_file_track_request(result);
        }
    }
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
void map_file_begin_requests(void)
{
    map_file_tracked_request_count = 0;
    map_file_request_count = 0;
    map_resource_clear_pending();
    fs_charge_clear_requests(map_file_charge_control);
}
#pragma optimization_level reset

#pragma optimization_level 0
void map_file_commit_requests(void)
{
    fs_charge_commit_requests(map_file_charge_control);
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_file_set_group_loaded(int a,int b)
{
    int result=0;
    char work[0x170];
    if (map_file_get_list((Index *)work,a)) {
        int pos=(int)map_file_get_group_address((int *)work,b,0);
        result=map_file_list_set_group_addresses((File_27c6f0 *)work,(void *)b,(unsigned char *)pos);
    }
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_file_update_requests(int repeat, int *out)
{
    extern Pool map_file_buffer_start;
    int i, job, key, group;
    int count = 0;
    int state;
    int ready, packed;
    fs_charge_update_request_status(map_file_charge_control, repeat);
    state = fs_charge_is_idle(map_file_charge_control);
    if (out) *out = state;
    map_resource_clear_addresses();
    for (i = 0; i < map_file_tracked_request_count; i++) {
        job = map_file_buffer_start.tracked_requests[i];
        if (fs_charge_get_request_status(map_file_charge_control, job, 0, 0, 0, 0, &ready) && ready) {
            fs_charge_get_request(map_file_charge_control, job, &packed, 0, 0, 0, 0, 0);
            key = packed & 0x00ff00ff;
            group = (packed & 0x0f000000) >> 24;
            map_file_set_group_loaded(key, group);
            count++;
        }
    }
    return count;
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_file_request_common(int id)
{
    int result=0;
    int value=map_id_pack(id,0);
    if(map_file_request_group(value,0,0,65536,1,1)) ++result;
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_file_request_room(int id,float x,float unused,float y)
{
    int result=0;
    int value=map_id_from_position(id,x,y);
    if(map_file_request_group(value,1,1,65536,1,1)) ++result;
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
void map_cell_set(Cell *p,int x,int z,float distance)
{
    p->x=x;
    p->z=z;
    p->distance=distance;
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_file_get_distance_rate(float x,float y,float z)
{
    float a=map_distance_to_units(x);
    float b=map_distance_to_units(y);
    return map_get_distance_rate(a,b,z);
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_file_multiply_rate(int x, int y)
{
    unsigned value;
    unsigned scale;
    if (x < 0) value = 0;
    else if (x < 0x10000) value = x;
    else value = 0x10000;

    if (y < 0) x = 0;
    else if (y < 0x10000) {
        scale = y;
        x = value = scale * value / 0x10000;
    } else x = value;
    return x;
}
#pragma optimization_level reset

/* Neighboring verified code restores floating-point argument ordering. Exact original grouping uncertain. */
/* --O0 matches the stack spills, preserved conditionals and unscheduled calls.
   The repeated callback is a no-op in this build, possibly a disabled diagnostic hook. */
typedef struct { int type, group, size; signed char name[32]; } File_27dc30;
typedef struct { int id; File_27dc30 file[8]; } Index_27dc30;
/* --O0 inferred from stack spills and unscheduled calls. Grid weights and group semantics provisional. */
typedef struct { int x, z; float distance; } Cell_27dc30;
extern void map_cell_set(Cell *p,int x,int z,float distance);

#pragma optimization_level 0
int map_file_request_nearby_cells(int stage, float x, float y, float z, int scale)
{
    extern int map_cell_from_position(float, float, float);
    extern int map_id_get_center(float *, float *, int);
    extern int map_file_get_distance_rate(float, float, float);
    extern int map_file_multiply_rate(int, int);
    Cell_27dc30 cells[13];
    int rank[13];
    int sx, code, count, key, high, full, near, i, weight;
    float dx, dz;
    int sz;
    float size;
    int gridX, gridZ, cell, current;
    float centerX, centerZ, half, offX, offZ, d0, d1, d2, d3, farX, farZ, twice;
    int doubleX, doubleZ;
    float distance;
    size = map_get_cell_size(stage);
    cell = map_cell_from_position(x, z, size);
    if (!map_cell_unpack(&gridX, &gridZ, cell)) return 0;
    current = map_id_from_position(stage, x, z);
    map_id_get_center(&centerX, &centerZ, current);
    half = size / 2.0f;
    offX = x - centerX;
    offZ = z - centerZ;
    if (offX < 0.0f) {
        sx = -1;
        dx = half + offX;
    } else {
        sx = 1;
        dx = half - offX;
    }
    if (offZ < 0.0f) {
        sz = -1;
        dz = half + offZ;
    } else {
        sz = 1;
        dz = half - offZ;
    }
    if (map_file_debug_draws_cells) debug_map_print_center_mark(offX, offZ, 256, 256);
    farX = size - dx;
    farZ = size - dz;
    rank[0] = 0;
    rank[3] = 3;
    d0 = map_get_length_xz(dx, dz);
    d3 = map_get_length_xz(farX, farZ);
    if (dx < dz) {
        d1 = map_get_length_xz(dx, farZ);
        d2 = map_get_length_xz(farX, dz);
        rank[1] = 1;
        rank[2] = 2;
        rank[5] = 4;
        if (d1 < farX) {
            rank[6] = 5;
            rank[4] = 6;
        } else {
            rank[4] = 5;
            rank[6] = 6;
        }
        if (d2 < farX) {
            rank[7] = 7;
            if (d3 < farX) {
                rank[8] = 8;
                rank[9] = 9;
            } else {
                rank[9] = 8;
                rank[8] = 9;
            }
            rank[10] = 10;
        } else {
            rank[9] = 7;
            rank[7] = 8;
            if (d3 < farZ) {
                rank[8] = 9;
                rank[10] = 10;
            } else {
                rank[10] = 9;
                rank[8] = 10;
            }
        }
        rank[12] = 11;
        rank[11] = 12;
    } else {
        d1 = map_get_length_xz(farX, dz);
        d2 = map_get_length_xz(dx, farZ);
        rank[2] = 1;
        rank[1] = 2;
        rank[4] = 4;
        if (d1 < farZ) {
            rank[7] = 5;
            rank[5] = 6;
        } else {
            rank[5] = 5;
            rank[7] = 6;
        }
        if (d2 < farZ) {
            rank[6] = 7;
            if (d3 < farZ) {
                rank[8] = 8;
                rank[10] = 9;
            } else {
                rank[10] = 8;
                rank[8] = 9;
            }
            rank[9] = 10;
        } else {
            rank[10] = 7;
            rank[6] = 8;
            if (d3 < farX) {
                rank[8] = 9;
                rank[9] = 10;
            } else {
                rank[9] = 9;
                rank[8] = 10;
            }
        }
        rank[11] = 11;
        rank[12] = 12;
    }
    map_cell_set((Cell *)(&cells[rank[0]]), 0, 0, 0.0f);
    map_cell_set((Cell *)(&cells[rank[1]]), sx, 0, dx);
    map_cell_set((Cell *)(&cells[rank[2]]), 0, sz, dz);
    map_cell_set((Cell *)(&cells[rank[3]]), sx, sz, d0);
    map_cell_set((Cell *)(&cells[rank[4]]), -sx, 0, size - dx);
    map_cell_set((Cell *)(&cells[rank[5]]), 0, -sz, size - dz);
    map_cell_set((Cell *)(&cells[rank[6]]), sx, -sz, dx < dz ? d1 : d2);
    map_cell_set((Cell *)(&cells[rank[7]]), -sx, sz, dx < dz ? d2 : d1);
    map_cell_set((Cell *)(&cells[rank[8]]), -sx, -sz, d3);
    twice = 2.0f * size;
    doubleX = sx * 2;
    doubleZ = sz * 2;
    map_cell_set((Cell *)(&cells[rank[9]]), doubleX, 0, dx + size);
    map_cell_set((Cell *)(&cells[rank[10]]), 0, doubleZ, dz + size);
    map_cell_set((Cell *)(&cells[rank[11]]), -doubleX, 0, twice - dx);
    map_cell_set((Cell *)(&cells[rank[12]]), 0, -doubleZ, twice - dz);
    count = 0;
    for (i = 0; i < 13; ++i) {
        code = map_cell_pack(gridX + cells[i].x, gridZ + cells[i].z);
        if (code) {
            key = map_id_pack(stage, code);
            distance = cells[i].distance;
            high = 0;
            weight = map_file_get_distance_rate(18.0f, 38.0f, distance);
            weight = map_file_multiply_rate(weight, scale);
            if (i < 4) {
                near = distance < map_distance_to_units(15.0f);
                full = weight > 0xe000;
            } else {
                full = 0;
                near = 0;
            }
            if (weight > 0xe000) ++high;
            if (map_file_request_group(key, 4, i * 3 + 1, weight, full, near) >= 0) ++count;
            weight = map_file_get_distance_rate(12.0f, 28.0f, distance);
            weight = map_file_multiply_rate(weight, scale);
            if (i < 4) {
                near = distance < map_distance_to_units(10.0f);
                full = weight > 0xe000;
            } else {
                full = 0;
                near = 0;
            }
            if (weight > 0xe000) ++high;
            if (map_file_request_group(key, 3, i * 3 + 2, weight, full, near) >= 0) ++count;
            weight = map_file_get_distance_rate(3.0f, 10.0f, distance);
            weight = map_file_multiply_rate(weight, scale);
            if (i < 4) {
                near = distance < map_distance_to_units(1.0f);
                full = weight > 0xe000;
            } else {
                full = 0;
                near = 0;
            }
            if (weight > 0xe000) ++high;
            if (map_file_request_group(key, 2, i * 3 + 3, weight, full, near) >= 0) ++count;
            if (map_file_debug_draws_cells) debug_map_print_cell(key, cells[i].x, cells[i].z, high);
        }
    }
    return count;
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_file_check_moved(int id, float x, float y, float z)
{
    extern float map_file_last_request_position[3];
    int changed = 0;
    int cell;
    float point[4];
    float distance;
    cell = map_id_from_position(id, x, z);
    if (map_file_last_request_cell != cell) changed = 1;
    else {
        point[0] = x;
        point[1] = y;
        point[2] = z;
        distance = map_get_distance(point, map_file_last_request_position);
        if (distance > map_file_reload_distance) changed = 1;
    }
    if (changed) {
        map_file_last_request_cell = cell;
        map_file_last_request_position[0] = x;
        map_file_last_request_position[1] = y;
        map_file_last_request_position[2] = z;
    }
    return changed;
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_file_update_at_position(int area, float x, float y, float z, int repeat, int force)
{
    int result, cell, state;
    cell = map_find_room_at_position(area, x, z);
    map_file_set_room(cell);
    debug_text_clear();
    if (area) {
        if (map_file_check_moved(area, x, y, z) || force) {
            map_file_debug_print_header();
            map_file_begin_requests();
            map_file_request_common(area);
            if (map_is_split_stage(area))
                map_file_request_nearby_cells(area, x, y, z, 0x10000);
            else
                map_file_request_room(area, x, y, z);
            map_file_commit_requests();
        }
        result = map_file_update_requests(repeat != 0, &state);
        if (state) result = 3;
        else if (result > 0) result = 1;
        else result = 0;
    } else result = 0;
    if (map_file_debug_draws_cells) debug_text_get_length(16, 480);
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_file_update(int repeat, int force)
{
    int area;
    int result;
    float x, y, z;
    float pos[4];
    fs_charge_debug_run_command();
    area = map_file_requested_stage;
    x = map_file_requested_position;
    y = map_file_requested_position_y;
    z = map_file_requested_position_z;
    if (map_file_debug_is_enabled) {
        if (map_file_debug_follows_player) {
            player_get_position(pos);
            map_file_debug_position = pos[0];
            map_file_debug_position_y = pos[1];
            map_file_debug_position_z = pos[2];
        }
        if (map_file_debug_follows_stage) map_file_debug_stage = map_get_current_stage();
        area = map_file_debug_stage;
        x = map_file_debug_position;
        y = map_file_debug_position_y;
        z = map_file_debug_position_z;
        repeat = map_file_debug_repeat;
        switch (map_file_debug_read_is_requested) {
        case 0:
            break;
        case 1:
            map_file_debug_read_result = map_file_read_callback(map_file_debug_read_unused_argument, map_file_debug_read_id_and_group, map_file_debug_read_offset, map_file_debug_read_size, map_file_debug_read_buffer);
            map_file_debug_read_is_requested = 0;

        }
        result = map_file_update_at_position(area, x, y, z, repeat, force);
    } else {
        result = map_file_update_at_position(area, x, y, z, repeat, force);
    }
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_resource_update_callback(Watch *w, int cancel)
{
    void *current[4], *previous[4];
    int result = 0, lastSize, size;
    void *key, *old, *item;
    int i;
    if (w && w->load && w->unload) {
        result = 1;
        for (i = 0; i < 4 && (key = w->key[i]) != 0; i++) {
            result &= map_resource_get_state((int)key, (int *)&current[i], (int *)&previous[i]);
            item = current[i];
            old = previous[i];
            if (item != old && item && old) map_file_hook_empty();
            else map_file_hook_empty();
            if (item != old && old && w->active) {
                item = w->last;
                lastSize = w->size;
                if (w->label[i]) debug_printf(map_resource_remove_message_text, w->label[i]);
                if (w->unload(w->context, i, item, lastSize)) {
                    w->active = 0;
                    w->last = 0;
                    w->size = 0;
                }
            }
        }
        if (!i) result = 0;
        else {
            for (i = 0; i < 4 && (key = w->key[i]) != 0; i++) {
                item = current[i];
                old = previous[i];
                if (item != old && item) {
                    if (cancel) map_resource_forget_previous((int)key);
                    else {
                        size = map_resource_get_size((int)key);
                        if (w->label[i]) debug_printf(map_resource_init_message_text, w->label[i]);
                        if (w->load(w->context, i, item, size)) {
                            w->active = 1;
                            w->last = item;
                            w->size = size;
                        }
                    }
                    break;
                }
            }
        }
    }
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_resource_update_table(Entry_27ef40 *entries,int count,void *p)
{
    int result=1;
    int i;
    for(i=0;i<count;i++){
        if(!entries->data) break;
        result &= map_resource_update_callback((Watch *)(entries++),(int)p);
    }
    if(i<=0) result=0;
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_file_set_stage(int value)
{
    int changed=map_file_requested_stage!=value;
    if(changed) map_file_requested_stage=value;
    return changed;
}
#pragma optimization_level reset

#pragma optimization_level 0
void map_file_set_position(const float *vector)
{
    map_file_requested_position = vector[0];
    map_file_requested_position_y = vector[1];
    map_file_requested_position_z = vector[2];
}
#pragma optimization_level reset
