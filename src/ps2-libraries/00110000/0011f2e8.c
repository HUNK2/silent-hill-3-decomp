/* Field types and callback signatures are inferred from register use. */
extern void sceIpuRestartDMA(int);

void mpeg_default_restart_dma_callback(unsigned char * object0)
{
    int value0;

    value0 = *(int *)(object0 + 0x40);
    sceIpuRestartDMA((value0 + 0x4c));
}
