/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern int mpeg_get_bits(int, int);
extern int mpeg_skip_extra_information(int);
extern int mpeg_parse_extensions_user_data(int);
extern int mpeg_unwrap_temporal_reference(int, int);

void mpeg_parse_picture_header(int arg0)
{
    int uVar1;
    int uVar2;
    int iVar3;
    int iVar4;

    uVar2 = mpeg_get_bits(arg0,10);
    uVar1 = mpeg_get_bits(arg0,3);
    iVar4 = (int)arg0;
    *(int *)(iVar4 + 0x150) = uVar1;
    mpeg_get_bits(arg0,0x10);
    iVar3 = *(int *)(iVar4 + 0x150);
    if (iVar3 - 2U < 2) {
        uVar1 = mpeg_get_bits(arg0,1);
        *(int *)(iVar4 + 0x154) = uVar1;
        uVar1 = mpeg_get_bits(arg0,3);
        *(int *)(iVar4 + 0x158) = uVar1;
        iVar3 = *(int *)(iVar4 + 0x150);
    }
    if (iVar3 == 3) {
        uVar1 = mpeg_get_bits(arg0,1);
        *(int *)(iVar4 + 0x15c) = uVar1;
        uVar1 = mpeg_get_bits(arg0,3);
        *(int *)(iVar4 + 0x160) = uVar1;
    }
    mpeg_skip_extra_information(arg0);
    mpeg_parse_extensions_user_data(arg0);
    mpeg_unwrap_temporal_reference(arg0,uVar2);
}
