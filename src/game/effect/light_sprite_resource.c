/* effect/light_sprite_resource: 0x003116a0 to 0x00311800. The grouping is likely. */

#include "game/effect/light_sprite_resource.h"

typedef struct {
    int offset;
    int type;
    int pad8;
    int padC;
} Entry;
typedef struct {
    int f0;
    int count;
    int pad8;
    int padC;
    Entry entries[1];
} Obj;
typedef void (*Fn)(char *);
typedef struct { int entries[16]; volatile int entry_count; } S;

extern Fn light_sprite_chunk_loader_table[];
extern int light_sprite_override_resource;
extern Obj *light_sprite_override_resource_alt;
extern int light_sprite_base_resource;
extern Obj *light_sprite_base_resource_alt;
extern int light_sprite_previous_resource;
extern Obj *light_sprite_previous_resource_alt;

void light_sprite_set_override_resource(int x) { light_sprite_previous_resource=light_sprite_override_resource; light_sprite_override_resource=x; }

void light_sprite_set_base_resource(int x) { light_sprite_previous_resource=light_sprite_base_resource; light_sprite_base_resource=x; }

void light_sprite_reset(void) { light_sprite_clear_list(); }

void light_sprite_load_empty_chunk(void) {}

int light_sprite_load_resource(int unused1) {
    Obj *o;
    Entry *e;
    int i;

    o = light_sprite_override_resource_alt != 0 ? light_sprite_override_resource_alt : light_sprite_base_resource_alt;
    if (o == 0) {
        return 0;
    }
    if (o == light_sprite_previous_resource_alt) {
        return 1;
    }
    light_sprite_reset();
    e = o->entries;
    for (i = 0; i < o->count; i++, e++) {
        light_sprite_chunk_loader_table[e->type]((char *)o + e->offset);
    }
    return 1;
}

/* Address and signature provisional. */ void light_sprite_clear_list(void) { *(int *)0x1f6a7f0 = 0; }

/* Address and signature provisional. */ int light_sprite_get_count(void) { return *(int *)0x1f6a7f0; }

 int light_sprite_get_entry(int i) {
    extern int light_sprite_entry_list[]; return light_sprite_entry_list[i]; }

void light_sprite_add_entry(int x) {
    extern S light_sprite_entry_list; light_sprite_entry_list.entries[light_sprite_entry_list.entry_count]=x; light_sprite_entry_list.entry_count++; }
