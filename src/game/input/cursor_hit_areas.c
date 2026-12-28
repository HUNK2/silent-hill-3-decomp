/* input/cursor_hit_areas: 0x002a45f0 to 0x002a47c0. The grouping is likely. */

#include "game/input/cursor_hit_areas.h"

typedef struct Area Area;

/* Use zero to allocate an area or an existing one-based area id to replace it. */
/* Return the first active area containing the point. */
struct Area {
    unsigned short id;
    unsigned short mode;
    float x;
    float y;
    float width;
    float height;
};

extern int memory_clear(int, int);

void cursor_areas_clear(void)
{
    extern unsigned char cursor_area_table[];
    int iVar1;
    int iVar2;

    iVar2 = 0;
    iVar1 = 0;
    do {
        memory_clear((int)cursor_area_table + iVar2,0x14);
        iVar1 = iVar1 + 1;
        iVar2 = iVar2 + 0x14;
    } while (iVar1 < 0x80);
}

int cursor_areas_add(int id, float x, float y, float width, float height)
{
    extern Area cursor_area_table[128];
    int index = 0;
    int slot;
    if (id) {
        slot = (unsigned short)id - 1;
    } else {
        const Area *areas;
        int offset;
        int capacity;
        slot = 128;
        offset = 0;
        capacity = slot;
        do {
            const Area *area = (const Area *)((const char *)(areas = cursor_area_table) + offset);
            if (!area->id) {
                if (slot == capacity)
                    slot = index;
            } else if (x == area->x && y == area->y &&
                       width == area->width && height == area->height) {
                return areas[index].id;
            }
            ++index;
            offset += sizeof(Area);
        } while (index < 128);
    }

    if (slot >= 128 || width <= 0.0f || height <= 0.0f)
        return 0;

    cursor_area_table[slot].id = slot + 1;
    cursor_area_table[slot].mode = 2;
    cursor_area_table[slot].x = x;
    cursor_area_table[slot].y = y;
    cursor_area_table[slot].width = width;
    cursor_area_table[slot].height = height;
    return cursor_area_table[slot].id;
}

int cursor_areas_find_at(float x, float y)
{
    extern Area cursor_area_table[];
    const Area *areas;
    int index, offset;
    offset = index = 0;
    do {
        const Area *area = (const Area *)((const char *)(areas = cursor_area_table) + offset);
        if (area->id && !(x < area->x) && x <= area->x + area->width &&
            !(y < area->y) && y <= area->y + area->height)
            return areas[index].id;
        offset += sizeof(Area);
        } while (++index < 128);
    return 0;
}
