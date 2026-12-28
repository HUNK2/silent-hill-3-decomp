typedef struct { char pad[20]; int value; } S;
int dvci_get_num_transfer_high(S *p) { return (int)(((long long)p->value * 2048) >> 32); }
