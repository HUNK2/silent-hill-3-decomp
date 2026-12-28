/* map/map_file_path: 0x0027fca0 to 0x0027fe40. The grouping is likely. */

#include "game/map/map_file_path.h"
#include "game/map/room_lookup.h"

extern const signed char map_path_background_root_text[];
extern const signed char map_path_separator_text[];
extern const signed char map_path_hex_digits[16];

#pragma optimization_level 0
int map_path_append_hex(signed char *dst, int number, int capacity)
{
    int used = 0;
    do {
        if (used >= capacity) break;
        ++used;
        *dst++ = map_path_hex_digits[(number >> 4) & 15];
        if (used >= capacity) break;
        ++used;
        *dst++ = map_path_hex_digits[number & 15];
        if (used >= capacity) break;
        *dst = 0;
    } while (0);
    return used;
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_path_append(signed char *dst, const signed char *src, int limit)
{
    int i;
    for (i = 0; i < limit && (*dst++ = *src++) != 0; ++i) {
    }
    return i;
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_path_append_stage(int a,int b,int c)
{
    return map_path_append((signed char *)a,(const signed char *)(map_get_area_name(b)),c);
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_path_build(signed char *dst, int area, int number, const signed char *suffix, int capacity)
{
    int used = 0;
    used += map_path_append(dst + used, map_path_background_root_text, capacity - used);
    used += map_path_append_stage((int)(dst + used), area, capacity - used);
    used += map_path_append(dst + used, map_path_separator_text, capacity - used);
    used += map_path_append_stage((int)(dst + used), area, capacity - used);
    if (number)
        used += map_path_append_hex(dst + used, number, capacity - used);
    used += map_path_append(dst + used, suffix, capacity - used);
    return used;
}
#pragma optimization_level reset
