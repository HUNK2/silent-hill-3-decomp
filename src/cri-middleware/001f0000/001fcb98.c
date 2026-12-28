/* Field meaning and word signedness are provisional. */
typedef struct { char pad[28]; short value; } State;
typedef struct { char pad[4]; State *state; } Wrapper;
int FUN_001f5050(const State *p) { return p->value; }
int adxsjd_get_cutoff_frequency(const Wrapper *p) { return FUN_001f5050(p->state); }
