/* Ring buffer layout is inferred from offsets; divisor must be nonzero. */
typedef struct { char pad[20]; char *buffer; int count; char pad2[8]; int cursor; } State;
char *sif_rpc_next_ring_packet(State *p)
{
    int n = p->cursor % p->count;
    char *result = p->buffer + n * 64;
    p->cursor = n + 1;
    return result;
}
