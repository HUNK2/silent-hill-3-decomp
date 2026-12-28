/* model/model_part_visibility: 0x001d3790 to 0x001d37e0. The grouping is a guess. */

#include "game/model/model_part_visibility.h"

/* Flags passed as a full-width mask. The bit indices range from 0 to 63. */
typedef struct { unsigned char data[0x300]; __int128 *model_instance; } Object;

extern void model_change_part_mask(__int128 *, __int128, __int128);

long long model_set_visible_parts(Object *p, int a, int b, int c, int d)
{
    __int128 bits = (1ULL << (long)d) | ((1ULL << (long)c) | (((1ULL << (long)a) | 1ULL) | (1ULL << (long)b)));
    model_change_part_mask(p->model_instance, -1, bits);
    return (int)bits;
}
