/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Register-based calling conventions are inferred and need review. */
extern int loadfile_load_module_common(int, int, int, int, int);

int sceSifLoadModule(int arg0,int arg1,int arg2)
{
    int iVar1;
    unsigned char auStack_20 [16];

    iVar1 = loadfile_load_module_common(arg0,arg1,arg2,(int)auStack_20,0);
    return iVar1;
}
