/* memory/thread_stacks: 0x00156630 to 0x00156b80. The grouping is well supported. */

#include "vector.h"
#include "game/memory/thread_stacks.h"

typedef struct {
    int f0;
    int f4;
    int f8;
    volatile int fc;
} Row;
typedef struct {
    int f0;
    int f4;
    Row *rows;
    int flag;
    int id;
} Obj;
/* Inferred memory pool layout and diagnostic units. The overflow
 * conversion resets the unit inside the loop as in the original. */
typedef struct { unsigned size,alignment; __int128 *address; int mark; char *name; } Item;
typedef struct { int data[3]; char *base_address; int other[2]; Item **address_order; } Pool;
typedef union { char *name[4]; __int128 quad; } Units;

/* The final descriptor refers to the stack start supplied by startup. */
typedef struct {
    unsigned bytes, alignment;
    void *address;
    int marked;
    const char *name;
} Segment;
typedef struct { int data[5]; Segment *entries; void *address_order; unsigned count; } Pool_156ac0;

extern void debug_printf(int *, ...);
extern long long float_to_double(float);
extern int thread_stack_check_guard(Obj *arg0);
extern char thread_stack_report_rule_text[];
extern int thread_stack_report_rule_text_alt;
extern int thread_stack_overrun_format_text;
extern Units thread_stack_size_unit_table;
extern char thread_stack_report_newline_text[];
extern char thread_stack_report_title_text[];
extern char thread_stack_report_header_text[];
extern char thread_stack_report_line_format_text[];
extern char thread_stack_report_oversize_format_text[];
extern char thread_stack_report_allocated_format_text[];
extern char thread_stack_report_total_format_text[];
extern Segment thread_stack_main_thread_entry;
extern int command_queue_server_object_table[];
extern int command_queue_server_ring_buffer_table[];
extern int command_queue_server_ring_capacity_table[];
extern Vector thread_stack_guard_pattern;
extern Row thread_stack_guard_pattern_alt[];
extern unsigned char EE_STACK_BASE[];
extern unsigned char *thread_stack_layout_entries;

 int command_queue_get_server_object(int i) { return command_queue_server_object_table[i]; }

 int command_queue_get_server_buffer(int i) { return command_queue_server_ring_buffer_table[i]; }

 int command_queue_get_server_length(int i) { return command_queue_server_ring_capacity_table[i]; }

int thread_stack_check_guard(Obj *arg0) {
    int ret = 0;
    if (arg0->flag != 0) {
        unsigned int i, offset;
        Row *rows;
        rows = arg0->rows;
        i = 0;
        if (rows != 0) {
            offset = 0;
            do {
                Row *a = (Row *)((char *)rows + offset);
                Row *b = (Row *)((char *)thread_stack_guard_pattern_alt + offset);
                if (a->f0 != b->f0 || a->f4 != b->f4 || a->f8 != b->f8 || a->fc != b->fc) {
                    ret = 1;
                    debug_printf(&thread_stack_report_rule_text_alt, a);
                    debug_printf(&thread_stack_overrun_format_text, arg0->id);
                    debug_printf(&thread_stack_report_rule_text_alt);
                }
                i++;
                offset += sizeof(Row);
            } while (i < 1);
        }
    }
    return ret;
}

int thread_stacks_allocate(void)
{
    extern Pool thread_stack_layout;
    extern int debug_printf(char *,...);
    Pool *pool=&thread_stack_layout;
    int i,any=0,unit,off;
    Item *p;
    unsigned cursor=(unsigned)pool->base_address;
    Item **items=pool->address_order;
    debug_printf(thread_stack_report_newline_text);
    debug_printf(thread_stack_report_rule_text);
    debug_printf(thread_stack_report_title_text);
    debug_printf(thread_stack_report_header_text);
    for(i=0,off=0;(p=*(Item **)((char *)items+off))!=0;off+=4,i++){
        if(p->size){
            unsigned rem=cursor&(p->alignment-1);
            cursor=rem?p->alignment+(cursor-rem):cursor;
            p->address=(__int128 *)cursor;
            cursor+=p->size;
            if(p->mark)*(Vector *)p->address=thread_stack_guard_pattern;
        }else p->address=0;
        {
            float amount=p->size;
            Units units=thread_stack_size_unit_table;
            unit=0;
            while(amount>=1024){
                unit++;
                amount/=1024;
            }
            {
                long long value=float_to_double(amount);
                __int128 *address=((volatile Item *)p)->address;
                debug_printf(thread_stack_report_line_format_text,p->name,address,cursor,value,units.name[unit]);
            }
            if(cursor>(unsigned)(pool->base_address+0xc000)){
                amount=cursor-((unsigned)(pool->base_address+0xc000));
                while(amount>=1024){
                    unit=0;
                    amount/=1024;
                    unit++;
                }
                debug_printf(thread_stack_report_oversize_format_text,float_to_double(amount),units.name[unit]);
            }
        }
        any=1;
    }
    /* Fixed pool marker above the ELF data segment. */
    *(Vector *)EE_STACK_BASE=thread_stack_guard_pattern;
    {
        float actual=cursor-(unsigned)pool->base_address;
        float total=0xc000;
        actual/=1024;
        total/=1024;
        debug_printf(thread_stack_report_allocated_format_text,i,float_to_double(actual));
        debug_printf(thread_stack_report_total_format_text,float_to_double(total));
    }
    debug_printf(thread_stack_report_rule_text);
    debug_printf(thread_stack_report_newline_text);
    return any;
}

int thread_stacks_check_all(void)
{
    extern unsigned char thread_stack_layout[];
    Pool_156ac0 *pool;
    unsigned i;
    unsigned offset;
    offset = 0;
    i = 0;
    pool = (Pool_156ac0 *)thread_stack_layout;
    for (; i < pool->count; ++i) {
        thread_stack_check_guard((Obj *)((Segment *)((char *)pool->entries + offset)));
        offset += sizeof(Segment);
    }
    thread_stack_main_thread_entry.address = EE_STACK_BASE;
    thread_stack_check_guard((Obj *)&thread_stack_main_thread_entry);
    return 1;
}

int thread_stack_get_address(unsigned i) {
     int r=0; int x=*(int *)(thread_stack_layout_entries+i*20+8); if(x) r=x; return r; }

int thread_stack_get_size(int i)
{
    int *p;
    int result = 0;
    i *= 5;
    p = ((int *)thread_stack_layout_entries) + i;
    if (p[2]) result = p[0];
    return result;
}
