/* Read bit 13 of the GS control/status register for mode 1. */
extern void vblank_wait_start(int);
extern void *sceGsGetGParam(void);

int gs_wait_vblank_get_field(void)
{
    int result = 0;
    vblank_wait_start(0);
    if (*(const short *)sceGsGetGParam() == 1) {
        if ((*(volatile const unsigned long long *)0x12001000 >> 13) & 1)
            result = 1;
    } else {
        result = 1;
    }
    return result;
}
