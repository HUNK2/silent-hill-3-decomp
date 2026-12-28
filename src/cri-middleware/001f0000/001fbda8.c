/* Field semantics are unknown; offset and width are established by the helper. */
typedef struct { int fields[10]; int value; } State;
extern int FUN_0020bbc8(const State *);
int adxrna_get_sampling_rate(const State *p) { return FUN_0020bbc8(p); }
int FUN_0020bbc8(const State *p) { return p->value; }
