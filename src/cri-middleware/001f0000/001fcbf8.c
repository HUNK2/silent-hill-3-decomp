/* Field meaning and word signedness are provisional. */
typedef struct { char pad[44]; int value; } State;
typedef struct { char pad[4]; State *state; } Wrapper;
int FUN_001f5070(const State *p) { return p->value; }
int adxsjd_get_loop_start_byte(const Wrapper *p) { return FUN_001f5070(p->state); }
