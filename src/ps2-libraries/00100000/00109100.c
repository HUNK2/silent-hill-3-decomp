/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern int GetMemorySize(void);
extern int kernel_init_tlb_32mb(void);
extern int _InitTLB(void);

void kernel_init_tlb(void)
{
    int lVar1;

    lVar1 = GetMemorySize();
    if (lVar1 == 0x2000000) {
        kernel_init_tlb_32mb();
    }
    else {
        _InitTLB();
    }
}
