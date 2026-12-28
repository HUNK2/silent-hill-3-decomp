/* Apply the register state around the shared system table transfer. */
typedef struct { unsigned reg, value; } Setting;
extern Setting D_0034a3e8[];
extern unsigned char D_00349c40[];
extern int kernel_is_old_osd_config(void);
extern void kernel_osd_patch_set_syscall(unsigned, unsigned);
extern void kernel_osd_patch_copy(void *, const void *, unsigned);
extern int FlushCache(int), kernel_osd_patch_get_entry_address(unsigned);

void kernel_patch_exec_ps2(void)
{
    if (kernel_is_old_osd_config()) {
        Setting *base = D_0034a3e8;
        Setting *setting = base + 2;
        unsigned index = 2;
        kernel_osd_patch_set_syscall(base[0].reg, base[0].value);
        kernel_osd_patch_copy((void *)0x80074000, D_00349c40, 0x7a8);
        FlushCache(0);
        FlushCache(2);
        {
        unsigned reg = *(volatile unsigned *)&base[1].reg;
        kernel_osd_patch_set_syscall(reg, base[1].value);
    }
        do {
            unsigned value = kernel_osd_patch_get_entry_address(setting->reg);
            ++index;
            kernel_osd_patch_set_syscall(setting->reg, value);
            ++setting;
        } while (index < 3);
    }
}
