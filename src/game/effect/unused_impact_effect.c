/* effect/unused_impact_effect: 0x00281120 to 0x00281150. The grouping is a guess. */


#include "game/effect/unused_impact_effect.h"
#include "game/effect/muzzle_flash.h"

void muzzle_flash_request_default(char *arg0, char *arg1, int unused3)
{
    muzzle_flash_request((void *)arg0, (void *)arg1, 0);
}

/* Field types and callback signatures are inferred from register use. */

int effect_empty_class_begin(void)
{
    return 1;
}

int effect_empty_class_end(void) { return 0x1; }

void effect_empty_class_step(void) {}
