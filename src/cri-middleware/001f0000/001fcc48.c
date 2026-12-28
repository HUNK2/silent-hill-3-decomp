/* Field meaning and word signedness are provisional. */
typedef struct { char pad[13]; signed char value; } State;
typedef struct { char pad[4]; State *state; } Wrapper;
int FUN_001f4fd0(const State *p) { return p->value; }
int adxsjd_get_bits_per_sample(const Wrapper *p) { return FUN_001f4fd0(p->state); }
