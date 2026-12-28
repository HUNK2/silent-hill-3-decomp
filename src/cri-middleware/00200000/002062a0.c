typedef struct { char pad[20]; int value; } S;
int dvci_get_num_transfer_low(S *p) { unsigned long long v=(unsigned long long)((long long)p->value*2048); return (int)(v & 0xffffffffULL); }
