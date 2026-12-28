typedef struct {
    unsigned address;
    unsigned value;
} InitEntry;
extern InitEntry D_0034ab70[];
extern char D_0034a408[], D_0034ab48[];
extern void kernel_alarm_set_syscall(unsigned, unsigned);
extern void kernel_alarm_copy(unsigned, const void *, unsigned);
extern unsigned kernel_alarm_get_entry_address(unsigned);
extern void FlushCache(int);

void kernel_init_alarm(void)
{
    volatile unsigned *status = (volatile unsigned *)0x10001810u;
    if (!(*status & 0x100)) {
        InitEntry *table = D_0034ab70;
        InitEntry *entry = table + 2;
        unsigned i = 2;
        kernel_alarm_set_syscall(table[0].address, table[0].value);
        kernel_alarm_copy(0x80076000u, D_0034a408, 0x740);
        kernel_alarm_copy(0x00082000u, D_0034ab48, 0x28);
        FlushCache(0);
        FlushCache(2);
        {
            unsigned address = *(volatile unsigned *)&table[1].address;
            unsigned value = table[1].value;
            kernel_alarm_set_syscall(address, value);
        }
        do {
            unsigned value = kernel_alarm_get_entry_address(entry->address);
            kernel_alarm_set_syscall(entry->address, value);
            ++entry;
            ++i;
        } while (i < 8);
    }
}


