/* memory/work_buffers: 0x001b0810 to 0x001b0c10. The grouping is likely. */

#include "game/memory/work_buffers.h"
#include "game/memory/memory_segments.h"

typedef struct {
    char *segment_base;
    char *f4;
    char pad8[0x10];
    char *f18;
    char pad1c[0x10];
    char *f2c;
    char pad30[0x10];
    char *f40;
    char pad44[0x10];
    char *f54;
    char pad58[0x10];
    char *f68;
    char *f6c;
    char *f70;
} G1b0850;
typedef struct { int a, list_second_word, list_third_word, list_fourth_word; unsigned char spare[0x3ff0]; } Bank;

extern void memset(void *, int, int);
extern void background_transparent_free_list_records(void *);
extern int map_lv_loaded_flags[];
extern G1b0850 map_resource_addresses;
extern int map_resource_addresses_kg2[];
extern int map_resource_addresses_lv[];
extern unsigned char work_buffer_transparent_list_second_word[];
extern unsigned char work_buffer_transparent_list_third_word[];
extern unsigned char work_buffer_transparent_list_fourth_word[];
extern unsigned char work_buffer_texture_trail[];
extern unsigned char work_buffer_background_packet[];
extern char work_buffer_background_strips[];
extern char work_buffer_background_chains[];
extern unsigned char work_buffer_character_packet[];

char *work_buffer_get(unsigned int i) { return work_buffer_background_strips + ((i+1) << 17); }

void * work_buffer_get_character_packet(void)
{
    return work_buffer_character_packet;
}

void * work_buffer_get_texture_trail(void)
{
    return work_buffer_texture_trail;
}

void work_buffer_init_map_addresses(void) {
    memset(&map_resource_addresses, 0, 0x74);
    map_resource_addresses.segment_base = memory_segment_get_address(4);
    map_resource_addresses.f4 = map_resource_addresses.segment_base;
    map_resource_addresses.f2c = map_resource_addresses.segment_base + 0x35c400;
    map_resource_addresses.f18 = map_resource_addresses.segment_base + 0x344400;
    map_resource_addresses.f40 = map_resource_addresses.segment_base + 0x35c400;
    map_resource_addresses.f54 = map_resource_addresses.segment_base + 0x358400;
    map_resource_addresses.f70 = map_resource_addresses.segment_base + 0x364400;
    map_resource_addresses.f68 = map_resource_addresses.segment_base + 0x368400;
    map_resource_addresses.f6c = map_resource_addresses.segment_base + 0x300000;
}

void map_kg2_lv_clear_loaded(void)
{
    extern unsigned char map_kg2_loaded_flags[];
    memset(map_kg2_loaded_flags, 0, 0x20);
}

 int map_kg2_is_loaded(int i) {
    extern int map_kg2_loaded_flags[]; return map_kg2_loaded_flags[i]; }

 int map_lv_is_loaded(int i) { return map_lv_loaded_flags[i]; }

void map_lv_clear_loaded(int i) { map_lv_loaded_flags[i]=0; }

void map_kg2_clear_loaded(int i) {
    extern int map_kg2_loaded_flags[]; map_kg2_loaded_flags[i]=0; }

void map_lv_set_loaded(int i) { map_lv_loaded_flags[i]=1; }

void map_kg2_set_loaded(int i) {
    extern int map_kg2_loaded_flags[]; map_kg2_loaded_flags[i]=1; }

 void *map_kg2_get_data(int i) { return (void *)(map_resource_addresses_kg2[i]); }

 int map_lv_get_data(int i) { return map_resource_addresses_lv[i]; }

void map_lv_set_data(int i,int x) { map_resource_addresses_lv[i]=x; }

void map_kg2_set_data(int i,int x) { map_resource_addresses_kg2[i]=x; }

char *work_buffer_get_background_chain(int i) { return work_buffer_background_chains + i*24576; }

/* Signature provisional. */ int work_buffer_get_background_sync_size(void) { return 0xa0000; }

char *work_buffer_get_background_strips(unsigned int i) { return work_buffer_background_strips + (i << 17); }

void * work_buffer_get_background_packet(void)
{
    return work_buffer_background_packet;
}

int work_buffer_is_transparent_list_empty(int bank)
{
    extern Bank work_buffer_transparent_lists[];
    if (work_buffer_transparent_lists[bank].a == -3 &&
        work_buffer_transparent_lists[bank].list_second_word == -3 &&
        work_buffer_transparent_lists[bank].list_third_word == -3 &&
        work_buffer_transparent_lists[bank].list_fourth_word == -3) {
        return 1;
    }
    return 0;
}

int work_buffer_get_empty_transparent_list(int arg0)
{
    extern unsigned char work_buffer_transparent_lists[];
    int lVar1;

    lVar1 = work_buffer_is_transparent_list_empty(arg0);
    if (lVar1 == 0) {
        background_transparent_free_list_records((void *)((int)((int)arg0 * 0x4000 + (int)work_buffer_transparent_lists)));
        work_buffer_clear_transparent_list(arg0);
    }
    return (int)((int)arg0 * 0x4000 + (int)work_buffer_transparent_lists);
}

void work_buffer_clear_transparent_list(unsigned index){
    extern unsigned char work_buffer_transparent_lists[];unsigned off=index*0x4000;*(int *)(work_buffer_transparent_list_fourth_word+off)=-3;*(int *)(work_buffer_transparent_list_third_word+off)=-3;*(int *)(work_buffer_transparent_list_second_word+off)=-3;*(int *)(work_buffer_transparent_lists+off)=-3;}

void work_buffer_clear_transparent_lists(void)
{
    int iVar1;

    iVar1 = 0;
    do {
        work_buffer_clear_transparent_list(iVar1);
        iVar1 = iVar1 + 1;
    } while (iVar1 < 4);
}
