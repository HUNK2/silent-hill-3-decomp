/* main/interrupt_wrappers: 0x001e5ec0 to 0x001e5ed0. The grouping is likely. */

#include "game/main/interrupt_wrappers.h"

extern int SetAlarm(int);
extern int (*interrupt_add_handler_functions[])(int,int,int,int);

 int alarm_set(int x, int unused2, int unused3) { return SetAlarm(x); }

int interrupt_add_handler(int i, char *a, char *b, char *c, int d) { return interrupt_add_handler_functions[i]((int)a,(int)b,d,(int)c); }
