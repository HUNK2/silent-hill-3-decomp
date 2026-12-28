/* Replace one exception handler and install the common dispatcher. */
typedef void (*Handler)(void);
extern Handler D_00349908[];
extern void kernel_exception_entry(void);
extern void SetVTLBRefillHandler(int, Handler);
extern void SetVCommonHandler(int, Handler);

unsigned int kernel_set_exception_handler(int slot, Handler handler)
{
    unsigned int index = (unsigned int)slot - 1;
    Handler previous;
    if (index >= 13)
        return 0xffffffffu;
    previous = D_00349908[slot];
    D_00349908[slot] = handler;
    if (index < 3)
        SetVTLBRefillHandler(slot, kernel_exception_entry);
    else
        SetVCommonHandler(slot, kernel_exception_entry);
    return (unsigned int)previous;
}
