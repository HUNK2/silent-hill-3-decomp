/* Field types and callback signatures are inferred from register use. */
extern void dma_wait_idle(unsigned char *);

void sceDmaRecv(unsigned char * object0)
{
    int value2;

    dma_wait_idle(object0);
    value2 = *(int *)(object0);
    *(int *)(object0 + 0x20) = 0;
    *(int *)(object0) = ((((value2 & -13) | 4) & -2) | 0x100);
}
