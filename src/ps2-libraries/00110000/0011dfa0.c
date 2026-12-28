/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Register-based calling conventions are inferred and need review. */
extern int mpeg_decode_to_output(int);

int sceMpegGetPictureRAW8(int arg0,int arg1,int arg2)
{
    int iVar1;

    iVar1 = *(int *)(arg0 + 0x40);
    *(int *)(iVar1 + 0xe4) = arg2;
    *(unsigned *)(iVar1 + 0xd8) = arg1 & 0xfffffffU | 0x20000000;
    *(int *)(iVar1 + 0xb0) = 0;
    *(int *)(iVar1 + 0xe0) = 0;
    *(int *)(iVar1 + 0xdc) = 0;
    iVar1 = mpeg_decode_to_output(arg0);
    return iVar1;
}

