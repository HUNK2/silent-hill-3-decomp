/* event/event_flags: 0x0016d5c0 to 0x0016d5e0. The grouping is likely. */

#include "game/event/event_flags.h"

extern void memcpy(int, void *, int);
extern int memory_clear(void *, int);

 int event_flags_clear(void) {
    extern char event_flags_0; return memory_clear(&event_flags_0, 0x390); }

void event_flags_save(char *arg0)
{
    extern unsigned char event_flags_0[];
    memcpy((int)arg0, event_flags_0, 0x390);
}

 int event_flags_load(void *p) {
    extern char event_flags_0;
    extern int memcpy(void *, void *, int); return memcpy(&event_flags_0, p, 0x390); }
