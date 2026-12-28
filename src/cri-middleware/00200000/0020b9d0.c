typedef struct { signed char active; unsigned char fields[0x57]; } Slot;
extern Slot D_00380d40[16];
extern void ps2rna_enter_exec(void);
extern void ps2rna_restart_transfer(Slot *);
extern void ps2rna_leave_exec(void);
extern void dtr_exec_server(void);
extern void sjx_exec_server(void);

void ps2rna_exec_server(void)
{
    Slot *slot;
    int index = 15;
    ps2rna_enter_exec();
    slot = D_00380d40;
    do {
        if (slot->active == 1)
            ps2rna_restart_transfer(slot);
        --index;
        ++slot;
    } while (index >= 0);
    ps2rna_leave_exec();
    dtr_exec_server();
    sjx_exec_server();
}
