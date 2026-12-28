/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern int GsGetIMR(void);
extern int GsPutIMR(int);

int sceGsPutIMR(int arg0)
{
    int uVar1;

    uVar1 = GsGetIMR();
    GsPutIMR(arg0);
    return uVar1;
}
