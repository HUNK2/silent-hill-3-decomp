/* Field meaning and word signedness are provisional. */
typedef struct { char pad[52]; int value; } State;
typedef struct { char pad[4]; State *state; } Wrapper;
int FUN_001f5080(const State *p) { return p->value; }
int adxsjd_get_loop_end_byte(const Wrapper *p) { return FUN_001f5080(p->state); }
