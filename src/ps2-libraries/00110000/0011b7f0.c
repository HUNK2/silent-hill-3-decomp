/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern int mpeg_output_frame_picture(int, int, int);
extern int mpeg_output_field_pair(int, int, int, int);

void mpeg_output_picture(int arg0,int arg1,int arg2)
{
    int uVar1;
    int uVar2;
    int iVar3;
    int iVar4;

    iVar4 = (int)arg0;
    if (arg2 != 0) {
        if (*(int *)(iVar4 + 0x174) == 3) {
            if (*(int *)(iVar4 + 0x150) == 3) {
                uVar1 = *(int *)(iVar4 + 0x1c4);
            }
            else {
                uVar1 = *(int *)(iVar4 + 0x1b8);
            }
            mpeg_output_frame_picture(arg0,uVar1,arg1 + -1);
            iVar3 = *(int *)(iVar4 + 0xf8);
            goto block_0011b860;
        }
        if (*(int *)(iVar4 + 0x150) == 3) {
            uVar1 = *(int *)(iVar4 + 0x1d4);
            uVar2 = *(int *)(iVar4 + 0x1e4);
        }
        else {
            uVar1 = *(int *)(iVar4 + 0x1c8);
            uVar2 = *(int *)(iVar4 + 0x1d8);
        }
        mpeg_output_field_pair(arg0,uVar1,uVar2,arg1 + -1);
    }
    iVar3 = *(int *)(iVar4 + 0xf8);
block_0011b860:
    if (iVar3 == 1) {
        *(int *)(iVar4 + 0xf8) = 2;
    }
}
