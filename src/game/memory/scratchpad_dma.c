/* memory/scratchpad_dma: 0x0013a120 to 0x0013a240. The grouping is well supported. */

#include "game/memory/scratchpad_dma.h"

extern volatile unsigned scratchpad_dma_from_control_register;
extern volatile unsigned scratchpad_dma_from_memory_address_register;
extern volatile unsigned scratchpad_dma_from_quadword_count_register;
extern volatile unsigned scratchpad_dma_from_scratchpad_address_register;
extern volatile unsigned scratchpad_dma_to_control_register;
extern volatile unsigned scratchpad_dma_to_memory_address_register;
extern volatile unsigned scratchpad_dma_to_quadword_count_register;
extern volatile unsigned scratchpad_dma_to_scratchpad_address_register;

#pragma optimization_level 2
/* Wait for the PS2 DMA channel to clear its active flag. */
void scratchpad_dma_wait_to(int limit)
{
    int polls = 0;
    if (!limit)
        limit = 0x1000000;
    while (*(volatile unsigned int *)0x1000d400 & 0x100) {
        if (++polls > limit)
            break;
    }
}
#pragma optimization_level reset

#pragma optimization_level 2
/* Wait for the PS2 DMA channel to clear its active flag. */
void scratchpad_dma_wait_from(int limit)
{
    int polls = 0;
    if (!limit)
        limit = 0x1000000;
    while (*(volatile unsigned int *)0x1000d000 & 0x100) {
        if (++polls > limit)
            break;
    }
}
#pragma optimization_level reset

#pragma optimization_level 2
void scratchpad_dma_start_to(unsigned a,unsigned b,unsigned c)
{
    scratchpad_dma_wait_to(0);
    scratchpad_dma_to_quadword_count_register=a;
    scratchpad_dma_to_scratchpad_address_register=b&0x3ff0;
    scratchpad_dma_to_memory_address_register=c&0xfffffff;
    scratchpad_dma_to_control_register=0x100;
}
#pragma optimization_level reset

#pragma optimization_level 2
void scratchpad_dma_start_from(unsigned a, unsigned b, char *c)
{
    scratchpad_dma_wait_from(0);
    scratchpad_dma_from_quadword_count_register=a;
    scratchpad_dma_from_scratchpad_address_register=b&0x3ff0;
    scratchpad_dma_from_memory_address_register=(int)c&0xfffffff;
    scratchpad_dma_from_control_register=0x100;
}
#pragma optimization_level reset
