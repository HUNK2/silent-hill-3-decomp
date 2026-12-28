/* Field meaning and word signedness are provisional. */
typedef struct { char pad[15]; signed char value; } State;
typedef struct { char pad[4]; State *state; } Wrapper;
int FUN_001f5040(const State *p) { return p->value; }
int adxsjd_get_block_length(const Wrapper *p) { return FUN_001f5040(p->state); }
