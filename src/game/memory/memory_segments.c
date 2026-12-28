/* memory/memory_segments: 0x00155e30 to 0x00156480. The grouping is well supported. */

#include "vector.h"
#include "game/memory/memory_segments.h"

typedef struct Obj Obj;
typedef struct Pool Pool;

typedef struct {
    int f0;
    int f4;
    int f8;
    int fc;
} Row;
struct Obj {
    unsigned char *ptr;
    int f4;
    int active;
    int flag;
    int id;
};
/* Inferred memory pool layout and diagnostic units. The overflow
 * conversion resets the unit inside the loop as in the original. */
typedef struct { unsigned size,alignment; __int128 *address; int mark; char *name; } Item;
struct Pool {
    int data[3];
    char *base_address;
    char index[0x4];
    char *entries;
    Item **address_order;
    unsigned int count;
};
typedef struct { int a, b, c, d, e; } Entry;
typedef struct {
    Entry **entry_tables;
    int **order_tables;
    unsigned *count_table;
    int base_address;
    int index;
    Entry *entries;
    int *address_order;
    unsigned count;
} Pool_155f70;
typedef union { char *name[4]; __int128 quad; } Units;

typedef struct {
    char pad0[0x14];
    Obj *entries;
    int address_order;
    unsigned int count;
} Manager;

extern void debug_printf(int *, ...);
extern long long float_to_double(float);
extern int memory_segment_check_guard(Obj *arg0);
static void memory_segments_clear_addresses(void);
extern Manager memory_segment_layout_alt;
extern int *memory_segment_layout_address_order;
extern char memory_segment_report_rule_text[];
extern int memory_segment_report_rule_text_alt;
extern int memory_segment_overrun_format_text;
extern Units memory_segment_size_unit_table;
extern char memory_segment_report_newline_text[];
extern char memory_segment_report_title_text[];
extern char memory_segment_report_header_text[];
extern char memory_segment_report_line_format_text[];
extern char memory_segment_report_oversize_format_text[];
extern char memory_segment_report_allocated_format_text[];
extern char memory_segment_report_total_format_text[];
extern char memory_size_report_rule_text[];
extern char memory_size_report_free_format_text[];
extern char memory_size_report_ee_text_format_text[];
extern char memory_size_report_vu_text_format_text[];
extern char memory_size_report_data_format_text[];
extern char memory_size_report_bss_format_text[];
extern char memory_size_report_overlay_format_text[];
extern Vector memory_segment_guard_pattern;
extern Row memory_segment_guard_pattern_alt[4];
extern Vector memory_segment_guard_pattern_quad_1;
extern Vector memory_segment_guard_pattern_quad_2;
extern Vector memory_segment_guard_pattern_quad_3;
extern char EE_BSS_SIZE[];
extern char EE_DATA_SIZE[];
extern char EE_HEAP_BASE[];
extern char EE_STAGE_BASE[];
extern char EE_STAGE_SIZE[];
extern char EE_TEXT_SIZE[];
extern char EE_VU_TEXT_SIZE[];
extern unsigned char *memory_segment_layout_entries;

int memory_segment_check_guard(Obj *arg0) {
    int ret = 1;
    if (arg0->flag != 0) {
        Row *rows = (Row *)((int)arg0->active + (int)arg0->ptr);
        unsigned int i;
        for (i = 0; i < 4; i++) {
            Row *b = &memory_segment_guard_pattern_alt[i];
            Row *a = &rows[i];
            if (!(a->f0 == b->f0 && a->f4 == b->f4 && a->f8 == b->f8 && *(volatile const int *)&a->fc == *(volatile const int *)&b->fc)) {
                ret = 0;
                debug_printf(&memory_segment_report_rule_text_alt, a);
                debug_printf(&memory_segment_overrun_format_text, arg0->id);
                debug_printf(&memory_segment_report_rule_text_alt);
            }
        }
    }
    return ret;
}

static void memory_segments_clear_addresses(void) {
    extern volatile Pool memory_segment_layout; volatile Pool *p=&memory_segment_layout; unsigned i=0, off=0; while(i<p->count) { *(int *)(p->entries+off+8)=0; i++; off+=20; } }

int memory_segments_select_layout(int index)
{
    extern Pool_155f70 memory_segment_layout;
    Pool_155f70 *pool = &memory_segment_layout;
    int *attribute = memory_segment_layout_address_order;
    unsigned i;
    for (i = 0; attribute[i]; ++i) {
    }
    memory_segments_clear_addresses();
    pool->index = index;
    pool->entries = pool->entry_tables[index];
    pool->address_order = pool->order_tables[index];
    pool->count = pool->count_table[index];
    return 1;
}

int memory_segments_assign_addresses(void)
{
    extern Pool memory_segment_layout;
    extern int debug_printf(char *,...);
    Pool *pool=&memory_segment_layout;
    int i,any=0,unit,off;
    Item *p;
    unsigned cursor=(unsigned)pool->base_address;
    Item **items=pool->address_order;
    memory_segments_clear_addresses();
    debug_printf(memory_segment_report_newline_text);
    debug_printf(memory_segment_report_rule_text);
    debug_printf(memory_segment_report_title_text);
    debug_printf(memory_segment_report_header_text);
    for(i=0,off=0;(p=*(Item **)((char *)items+off))!=0;off+=4,i++){
        if(p->size){
            unsigned rem=cursor&(p->alignment-1);
            cursor=rem?p->alignment+(cursor-rem):cursor;
            p->address=(__int128 *)cursor;
            cursor+=p->size;
            if(p->mark){
                rem=cursor&15;
                cursor=rem?(cursor-rem)+16:cursor;
                ((Vector *)cursor)[0]=memory_segment_guard_pattern;
                ((Vector *)cursor)[1]=memory_segment_guard_pattern_quad_1;
                ((Vector *)cursor)[2]=memory_segment_guard_pattern_quad_2;
                ((Vector *)cursor)[3]=memory_segment_guard_pattern_quad_3;
                cursor+=64;
            }
        }else p->address=0;
        {
            float amount=p->size;
            Units units=memory_segment_size_unit_table;
            unit=0;
            while(amount>=1024){
                unit++;
                amount/=1024;
            }
            {
                long long value=float_to_double(amount);
                __int128 *address=((volatile Item *)p)->address;
                debug_printf(memory_segment_report_line_format_text,p->name,address,cursor-64,value,units.name[unit]);
            }
            if(cursor>(unsigned)(pool->base_address+0x1750400)){
                amount=cursor-((unsigned)(pool->base_address+0x1750400));
                while(amount>=1024){
                    unit=0;
                    amount/=1024;
                    unit++;
                }
                debug_printf(memory_segment_report_oversize_format_text,float_to_double(amount),units.name[unit]);
            }
        }
        any=1;
    }
    {
        float actual=cursor-(unsigned)pool->base_address;
        float total=0x1750400;
        actual/=1048576;
        total/=1048576;
        debug_printf(memory_segment_report_allocated_format_text,i,float_to_double(actual));
        debug_printf(memory_segment_report_total_format_text,float_to_double(total));
    }
    debug_printf(memory_segment_report_rule_text);
    debug_printf(memory_segment_report_newline_text);
    return any;
}

 int memory_segments_init(int x) { return memory_segments_select_layout(x); }

int memory_segments_allocate(void) { return memory_segments_assign_addresses(); }

int memory_segments_check_all(void) {
    Manager *m = &memory_segment_layout_alt;
    unsigned int i;

    for (i = 0; i < m->count; i++) {
        if (m->entries[i].active != 0) {
            memory_segment_check_guard(&m->entries[i]);
        }
    }
    return 1;
}

void *memory_segment_get_address(unsigned i) {
     int r=0; int x=*(int *)(memory_segment_layout_entries+i*20+8); if(x) r=x; return (void *)r; }

int memory_segment_get_size(int i)
{
    int *p;
    int result = 0;
    i *= 5;
    p = ((int *)memory_segment_layout_entries) + i;
    if (p[2]) result = p[0];
    return result;
}

/* The original reports 28-bit EE addresses and sizes in whole KiB. */
static inline long long address28(const char *p)
{
    unsigned long long address = (unsigned int)p;
    address &= 0x0fffffff;
    return address;
}
int memory_print_segment_sizes(void)
{
    extern int debug_printf(const char *, ...);
    long long overlay, stage, heap;
    long long first, second;

    stage = address28(EE_STAGE_BASE);
    overlay = address28(EE_STAGE_SIZE);
    heap = address28(EE_HEAP_BASE);
    stage += overlay;
    stage = heap - stage;

    debug_printf(memory_size_report_rule_text);
    debug_printf(memory_size_report_free_format_text, stage / 1024);
    debug_printf(memory_size_report_rule_text);
    first = address28(EE_TEXT_SIZE);
    second = address28(EE_VU_TEXT_SIZE);
    debug_printf(memory_size_report_rule_text);
    debug_printf(memory_size_report_ee_text_format_text, first / 1024);
    debug_printf(memory_size_report_vu_text_format_text, second / 1024);
    debug_printf(memory_size_report_rule_text);
    first = address28(EE_DATA_SIZE);
    second = address28(EE_BSS_SIZE);
    debug_printf(memory_size_report_rule_text);
    debug_printf(memory_size_report_data_format_text, first / 1024);
    debug_printf(memory_size_report_bss_format_text, second / 1024);
    debug_printf(memory_size_report_rule_text);
    debug_printf(memory_size_report_rule_text);
    debug_printf(memory_size_report_overlay_format_text, overlay / 1024);
    debug_printf(memory_size_report_rule_text);
    return 1;
}
