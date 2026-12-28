/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern int D_0037aa38;
extern int D_0037aa3c;
extern int D_0037aa40;

void lsc_set_queue_end_callback(int arg0,int arg1,int arg2)
{
    if (arg0 == 0) {
        D_0037aa38 = 0;
        D_0037aa3c = 0;
        D_0037aa40 = 0;
        return;
    }
    D_0037aa38 = (int)arg0;
    D_0037aa3c = arg1;
    D_0037aa40 = arg2;
}
