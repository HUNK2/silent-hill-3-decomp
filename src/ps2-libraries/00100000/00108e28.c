/* Register the same callback for three handler slots. Its argument types are provisional. */
typedef void (*Handler)(int, int, int, int, int, int, int, int);
extern void kernel_tlb_exception_entry(int, int, int, int, int, int, int, int);
extern int SetVTLBRefillHandler(int, Handler);
extern unsigned D_00349900;

unsigned kernel_set_tlb_exception_handler(unsigned value)
{
    Handler handler = kernel_tlb_exception_entry;
    D_00349900 = value;
    SetVTLBRefillHandler(1, handler);
    SetVTLBRefillHandler(2, handler);
    SetVTLBRefillHandler(3, handler);
    return value;
}
