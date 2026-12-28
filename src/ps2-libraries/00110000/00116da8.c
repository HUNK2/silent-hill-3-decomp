/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Register-based calling conventions are inferred and need review. */
extern int sceGsPutDispEnv(int);
extern int sceGsPutDrawEnv(int);

int sceGsSwapDBuff(int arg0,int arg1)
{
    int iVar1;

    sceGsPutDispEnv((arg1 & 1U) * 0x28 + arg0);
    if ((arg1 & 1U) != 0) {
        iVar1 = sceGsPutDrawEnv(arg0 + 0x140);
    }
    else {
        iVar1 = sceGsPutDrawEnv(arg0 + 0x50);
    }
    return iVar1;
}
