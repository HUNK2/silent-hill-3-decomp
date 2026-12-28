/* The counters' units and signedness are provisional. */
typedef struct { char pad[8]; unsigned long long limit; char pad2[24]; int count; } State;
int htci_get_num_transfer_high(State *p)
{
    unsigned long long scaled = (unsigned long long)(long long)p->count << 11;
    return (int)((p->limit < scaled ? p->limit : scaled) >> 32);
}
