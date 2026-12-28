/* Units and signedness of these counters are provisional. */
typedef struct { char pad[8]; unsigned long long limit; char pad2[24]; int count; } State;
int htci_get_num_transfer_low(State *p)
{
    unsigned long long scaled = (unsigned long long)(long long)p->count << 11;
    unsigned long long n = p->limit < scaled ? p->limit : scaled;
    return (int)(n & 0xffffffffULL);
}
