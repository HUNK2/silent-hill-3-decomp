/* Initialize the interrupt-side register state from the SDK table. */
typedef struct { unsigned reg, value; } Setting;
extern Setting D_00349950[];
extern unsigned char D_003495d0[];
extern unsigned D_00349948;
extern void kernel_tlbfunc_set_syscall(unsigned, unsigned), kernel_tlbfunc_copy(void *, const void *, unsigned);
extern int FlushCache(int);
extern unsigned kernel_tlbfunc_get_entry_address(unsigned);

void kernel_init_tlb_functions(void)
{
    Setting *base = D_00349950;
    Setting *setting = base + 3;
    unsigned index = 3;
    kernel_tlbfunc_set_syscall(base[0].reg, base[0].value);
    kernel_tlbfunc_copy((void *)0x80075000, D_003495d0, 0x330);
    FlushCache(0);
    FlushCache(2);
    kernel_tlbfunc_set_syscall(base[1].reg, base[1].value);
    {
        unsigned reg = *(volatile unsigned *)&base[2].reg;
        kernel_tlbfunc_set_syscall(reg, base[2].value);
    }
    do {
        unsigned value = kernel_tlbfunc_get_entry_address(setting->reg);
        ++index;
        kernel_tlbfunc_set_syscall(setting->reg, value);
        ++setting;
    } while (index < 8);
    D_00349948 = kernel_tlbfunc_get_entry_address(3);
}
