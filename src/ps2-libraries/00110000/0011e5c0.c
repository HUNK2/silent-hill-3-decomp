/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Register-based calling conventions are inferred and need review. */
extern int mpeg_decode_frame_picture(int, int, int);
extern int mpeg_decode_field_pair(int, int, int);

int mpeg_decode_frame_or_fields(int arg0,int arg1,int arg2)
{
    int iVar1;

    if (*(int *)(*(int *)(arg0 + 0x40) + 0x174) != 3) {
        iVar1 = mpeg_decode_field_pair(arg0,arg1,arg2);
    }
    else {
        iVar1 = mpeg_decode_frame_picture(arg0,arg1,arg2);
    }
    return iVar1;
}
