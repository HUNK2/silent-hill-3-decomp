/* effect/effect_system: 0x001c1de0 to 0x001c2240. The grouping is well supported. */

#include "game/effect/effect_system.h"
#include "game/effect/effect_projection.h"
#include "game/effect/effect_work_buffers.h"
#include "game/memory/memory_segments.h"

typedef struct {
    __int128 a;
    __int128 b;
    __int128 c;
} Vec3;
typedef struct {
    int id;
    int f4;
    int f8;
    int fc;
    Vec3 f10;
} Entry;
typedef struct {
    int f0;
    int f4;
    int f8;
    int fc;
    Vec3 f10;
} Param;

extern void debug_printf(const char *, ...);
extern unsigned char **effect_packet_get_current(unsigned int);
extern int effect_objects_submit_request(void *, const Param *);
extern int effect_objects_update(void *);
extern int effect_objects_init_state(void *);
extern int effect_objects_set_request_memory(void *, unsigned, unsigned);
extern int effect_objects_set_class_tables(void *, const void *, void *, void *, void *);
extern int effect_objects_set_entry_memory(void *, int, int, int);
extern int effect_objects_reset(void *);
extern int effect_objects_delete_all_of_class(void *, int);
extern unsigned effect_work_buffers_init(void *, const void *, unsigned, void *);
extern __int128 effect_get_test_register(void);
extern __int128 effect_make_frame_register(int);
extern int map_get_room(void);
extern unsigned char effect_class_handler_table[];
extern unsigned char effect_class_work_buffer_layouts[];
extern Entry effect_room_start_table[0x27];
extern const char effect_system_log_separator_text[];
extern const char effect_system_work_size_text[];
extern unsigned char effect_class_step_order[];
extern Param effect_room_start_request_template;
extern int effect_system_manager_alt;
extern unsigned char effect_class_work_buffers[];

/* Using this for the final area only keeps its +0xfc ahead of the prints;
   the two earlier alignments match when written in place. */
static inline unsigned align64(unsigned address)
{
    unsigned remainder = address & 63;

    if (remainder)
        return address - remainder + 64;
    return address;
}
void effect_system_allocate(unsigned address)
{
    extern unsigned char effect_system_manager[];
    unsigned char *state = effect_system_manager;
    /* Declaration order only affects register choice. */
    unsigned start, next, second;

    address = effect_work_buffers_init(effect_class_work_buffers, effect_class_work_buffer_layouts, 63, (void *)address);
    start = address;
    effect_objects_init_state(state);
    effect_objects_set_request_memory(state, address, 700);
    if (address & 63)
        address = address - (address & 63) + 64;
    second = address + 0xaf00;
    effect_objects_set_class_tables(state, effect_class_handler_table, effect_class_work_buffers, effect_class_step_order, (void *)63);
    address = second;
    if (address & 63)
        address = address - (address & 63) + 64;
    next = address + 0x4b00;
    effect_objects_set_entry_memory(state, second, next, 600);
    next = align64(next) + 0xfc;
    debug_printf(effect_system_log_separator_text);
    debug_printf(effect_system_work_size_text, (next - start) >> 10);
    debug_printf(effect_system_log_separator_text);
    effect_objects_reset(state);
}

void effect_system_add_begin_state(void) {
    unsigned int i;
    for (i = 0; i < 4U; i++) {
        unsigned char **pp = effect_packet_get_current(i);
        unsigned long long *p = (unsigned long long *)(*pp);
        p[0] = 0x1000000000000006ULL;
        p[1] = 0xE;
        *(__int128 *)(p + 2) = effect_get_test_register();
        *(__int128 *)(p + 4) = effect_make_frame_register(0xFF000000);
        *(__int128 *)(p + 6) = effect_make_zbuf_register(1);
        p[8] = 0x8000000044ULL;
        p[9] = 0x42;
        p[10] = 0x1000180160ULL;
        p[11] = 0x14;
        p[12] = 5;
        p[13] = 8;
        *pp = (unsigned char *)(p + 14);
    }
}

void effect_system_add_end_state(void) {
    unsigned int i;
    for (i = 0; i < 4U; i++) {
        unsigned char **pp = effect_packet_get_current(i);
        unsigned long long *p = (unsigned long long *)(*pp);
        p[0] = 0x1000000000000005ULL;
        p[1] = 0xE;
        *(__int128 *)(p + 2) = effect_get_test_register();
        *(__int128 *)(p + 4) = effect_make_frame_register(0);
        *(__int128 *)(p + 6) = effect_make_zbuf_register(0);
        p[8] = 0x8000000044ULL;
        p[9] = 0x42;
        p[10] = 5;
        p[11] = 8;
        *pp = (unsigned char *)(p + 12);
    }
}

 int effect_create(char *x) {
    extern char effect_system_manager; return effect_objects_submit_request(&effect_system_manager, (const Param *)x); }

 int effect_class_delete_all(int x) {
    extern char effect_system_manager; return effect_objects_delete_all_of_class(&effect_system_manager, x); }

void effect_system_update(void)
{
    extern unsigned char effect_system_manager[];
    effect_update_camera_matrices();
    effect_system_add_begin_state();
    effect_objects_update(effect_system_manager);
    effect_system_add_end_state();
}

int effect_system_init(void)
{
    int result0;

    result0 = (int)memory_segment_get_address(5);
    effect_system_allocate(result0);
    return 1;
}

void effect_system_start_stage_effects(void) {
    unsigned int i;
    int cur = map_get_room();
    for (i = 0; i < 0x27U; i++) {
        Entry *e = &effect_room_start_table[i];
        if (e->id == cur) {
            Param p = effect_room_start_request_template;
            p.f4 = e->f4;
            p.f8 = 0;
            p.fc = 0;
            if (e->f8 != 0) {
                p.f10 = e->f10;
            }
            effect_objects_submit_request(&effect_system_manager_alt, &p);
        }
    }
}

 void * effect_system_get(void) {
    extern char effect_system_manager; return &effect_system_manager; }

int effect_class_is_available(int arg0)
{
    return effect_work_buffers_has_class(effect_class_work_buffers, 0x3f, arg0);
}
