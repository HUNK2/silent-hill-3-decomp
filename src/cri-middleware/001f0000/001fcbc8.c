/* Field meaning and word signedness are provisional. */
typedef struct { char pad[32]; int value; } State;
typedef struct { char pad[4]; State *state; } Wrapper;
int FUN_001f5058(const State *p) { return p->value; }
int adxsjd_get_loop_first_field(const Wrapper *p) { return FUN_001f5058(p->state); }
