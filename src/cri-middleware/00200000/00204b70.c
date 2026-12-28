extern int D_0037866c;
extern char D_00378670[], D_003c2838[], D_003c2850[];
extern void debug_printf(const char *, ...);
extern void memset(void *, int, int);

void candidate(void)
{
    debug_printf(D_003c2838, D_0037866c);
    if (!D_0037866c) memset(D_00378670, 0, 0x800);
    ++D_0037866c;
    debug_printf(D_003c2850);
}
