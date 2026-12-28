/* The timeout diagnostic identifies the execution-server wait. */
extern volatile unsigned int D_00378648;
extern volatile int D_00378634;
extern const char D_003c2618[];
extern void debug_printf(const char *, ...);

void SRD_WaitForExecServer(void)
{
    D_00378648 = 0;
    while (D_00378634 == 1) {
        ++D_00378648;
        if (D_00378648 > 0x19640000u) {
            debug_printf(D_003c2618);
            break;
        }
    }
}
