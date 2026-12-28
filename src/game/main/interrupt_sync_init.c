/* main/interrupt_sync_init: 0x001dc3f0 to 0x001dc3f0. The grouping is a guess. */


#include "game/main/interrupt_sync_init.h"
#include "game/graphics/dma_interrupt_sync.h"

void interrupt_sync_init_all(void)
{
    interrupt_sync_init();
    dma_sync_init();
}
