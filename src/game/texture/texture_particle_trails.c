/* texture/texture_particle_trails: 0x00334b50 to 0x00334ec0. The grouping is likely. */

#include "game/texture/texture_particle_trails.h"
#include "game/memory/work_buffers.h"

/* Descriptor field roles are inferred from access widths. */
typedef struct {
    char *start;
    unsigned int position;
    unsigned short size;
    unsigned char index, reserved;
} Descriptor;
typedef struct {
    char *point_buffer;
    unsigned short count, point_capacity;
    unsigned short reserved08;
    unsigned char particle_group;
    unsigned char reserved0b[5];
    Descriptor descriptor[1];
} State;
typedef struct { int value; short mode; unsigned char reserved, active; int spare; } Entry;
typedef struct { int point_buffer; unsigned short count; unsigned char reserved[14]; Entry table[1]; } State_334c50;
/* Inferred ring buffer and descriptor layout. */
typedef struct {
    short x, y;
    unsigned char type;
    unsigned char reserved;
} Entry_334ca0;
typedef struct {
    Entry_334ca0 *entries;
    int count;
    unsigned short writeIndex;
    unsigned char reserved;
    unsigned char stopped;
} Ring;
typedef struct {
    char prefix[0x10];
    Ring ring;
} Root;
typedef struct { char pad[0x1b]; unsigned char ready; } Entry_334e50;

extern int memset(int, int, int);
extern State texture_trail_state_alt;
extern unsigned short texture_trail_point_capacity;
extern unsigned char texture_trail_stopping_is_enabled;
extern unsigned char texture_trail_particle_group;

void texture_trail_init(void)
{
    extern unsigned char texture_trail_state[400];
    extern short texture_trail_count;
    memset((int)texture_trail_state,0,400);
    *(int *)texture_trail_state = (int)work_buffer_get_texture_trail();
    texture_trail_setup(0x10,0,0);
    texture_trail_count = 0;
}

#pragma divbyzerocheck on
void texture_trail_setup(int count, int maximum, unsigned char mode)
{
    int length, quotient;
    char *start;
    int i;

    start = texture_trail_state_alt.point_buffer;
    length = 0xc800 / count;
    length -= length & 0xf;
    if (maximum < length) {
        if (maximum > 0)
            length = maximum - (maximum & 0x15);
    }

    texture_trail_state_alt.particle_group = mode;
    texture_trail_state_alt.count = count;
    texture_trail_state_alt.point_capacity = (unsigned int)length / 6;
    for (i = 0; i < count; ++i, start += length) {
        Descriptor *entry = &texture_trail_state_alt.descriptor[i];
        entry->start = start;
        entry->size = 0;
        entry->position = 0;
        entry->index = i;
    }
}
#pragma divbyzerocheck reset

void texture_trail_clear(void)
{
    extern State_334c50 texture_trail_state;
    int i;
    for (i = 0; i < texture_trail_state.count; ++i) {
        Entry *entry = &texture_trail_state.table[i];
        entry->mode = 0;
        entry->value = 0;
        entry->active = 0;
    }
}

#pragma divbyzerocheck on
void texture_trail_add_point(short x, short y, unsigned char type, int channel)
{
    extern unsigned char texture_trail_state[];
    unsigned int rootAddress = (unsigned int)texture_trail_state + channel * sizeof(Ring);
    Root *root = (Root *)rootAddress;
    Ring *ring = (Ring *)(rootAddress + 0x10);
    if (!root->ring.stopped) {
        unsigned short index = ring->writeIndex;
        Entry_334ca0 *entry = ring->entries;
        entry += index;
        ring->writeIndex = (index + 1) % texture_trail_point_capacity;
        entry->x = x;
        entry->y = y;
        entry->type = type;
        ring->count++;
        if (texture_trail_stopping_is_enabled && ring->count != ring->writeIndex) {
            ring->stopped = 1;
        }
    }
}
#pragma divbyzerocheck reset

/* Address and signature provisional. */ unsigned char texture_trail_get_group(void) { return *(unsigned char *)0x1f6d3da; }

/* Address and signature provisional. */ unsigned short texture_trail_get_count(void) { return *(unsigned short *)0x1f6d3d4; }

void texture_trail_stop(unsigned arg0,int arg1)
{
    extern unsigned char texture_trail_state[];
    extern unsigned short texture_trail_count;
    if (((texture_trail_stopping_is_enabled != '\0') && (arg1 < (int)(unsigned)texture_trail_count)) && (arg0 == texture_trail_particle_group)
          ) {
        ((Entry_334e50 *)(texture_trail_state+arg1*12))->ready = 1;
    }
}

unsigned int texture_trail_get_length(void) { return texture_trail_point_capacity; }

unsigned char * texture_trail_get(int arg0)
{
    extern unsigned char texture_trail_state[];
    return ((texture_trail_state + ((unsigned)arg0 * 12)) + 16);
}
