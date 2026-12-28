/* Field types and callback signatures are inferred from register use. */
extern void sceIpuStopDMA(int);

void mpeg_default_stop_dma_callback(unsigned char * object0)
{
    int value0;

    value0 = *(int *)(object0 + 0x40);
    sceIpuStopDMA((value0 + 0x4c));
}
