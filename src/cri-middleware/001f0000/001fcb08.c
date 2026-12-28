/* Field meaning and word signedness are provisional. */
typedef struct { char pad[20]; int value; } State;
typedef struct { char pad[4]; State *state; } Wrapper;
int FUN_001f4fc0(const State *p) { return p->value; }
int adxsjd_get_sampling_rate(const Wrapper *p) { return FUN_001f4fc0(p->state); }
