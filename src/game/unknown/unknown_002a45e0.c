/* unknown/unknown_002a45e0: 0x002a45e0 to 0x002a45e0. The grouping is a guess. */

#include "game/unknown/unknown_002a45e0.h"

/* Field types and callback signatures are inferred from register use. */

void map_file_set_id(unsigned char * object0, int arg1, int arg2)
{
    *(short *)(object0) = arg1;
    *(short *)(object0 + 2) = arg2;
}
