/* unknown/unknown_001d1d80: 0x001d1d80 to 0x001d1d80. The grouping is a guess. */

#include "game/unknown/unknown_001d1d80.h"
#include "game/memory/memory_segments.h"

extern void memset(void *, int, int);
extern int character_data_segment_address;

void character_data_store_segment_address(void)
{
    int result2;

    memset(&character_data_segment_address, 0, 8);
    result2 = (int)memory_segment_get_address(1);
    character_data_segment_address = result2;
}
