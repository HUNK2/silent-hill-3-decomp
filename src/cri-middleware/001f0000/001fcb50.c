/* Field meaning and word signedness are provisional. */
typedef struct { char pad[16]; int value; } State;
typedef struct { char pad[4]; State *state; } Wrapper;
int FUN_001f5038(const State *p) { return p->value; }
int adxsjd_get_block_samples(const Wrapper *p) { return FUN_001f5038(p->state); }
