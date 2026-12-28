/* Field types and callback signatures are inferred from register use. */
extern void libc_init_lock_semaphores(void);
extern void kernel_find_syscall_table(void);
extern void kernel_init_alarm(void);
extern void InitThread(void);
extern void kernel_patch_exec_ps2(void);
extern void kernel_init_tlb_functions(void);

void kernel_init_system(void)
{
    libc_init_lock_semaphores();
    kernel_find_syscall_table();
    kernel_init_alarm();
    InitThread();
    kernel_patch_exec_ps2();
    kernel_init_tlb_functions();
}
