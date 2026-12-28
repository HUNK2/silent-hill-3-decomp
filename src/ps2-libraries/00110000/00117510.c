/* Mode zero waits for the device. Mode one samples the busy bit. */
int sceIpuSync(int mode)
{
    int result = 0;
    switch (mode) {
    case 0:
        while (*(volatile int *)0x10002010 < 0) {
        }
        result = 0;
        break;
    case 1:
        result = (unsigned)*(volatile int *)0x10002010 >> 31;
        break;
    }
    return result;
}


