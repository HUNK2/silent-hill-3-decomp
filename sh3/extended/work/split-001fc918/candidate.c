/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern int FUN_001f52b8(int);
extern int FUN_001fc490(int);
extern int FUN_001f5880(int);
extern int FUN_001fc6c0(int);
extern int FUN_001fc888(int);

void FUN_001fc918(int arg0)
{
    int iVar1;
    int lVar2;

    iVar1 = *(int *)((int)arg0 + 4);
    lVar2 = FUN_001f52b8(iVar1);
    if (lVar2 == 0) {
        FUN_001fc490(arg0);
    }
    FUN_001f5880(iVar1);
    lVar2 = FUN_001f52b8(iVar1);
    if (lVar2 == 3) {
        FUN_001fc6c0(arg0);
    }
    if ((*(short *)(iVar1 + 0x98) != 10) && (*(short *)(iVar1 + 0x98) != 0x14)) {
        return;
    }
    FUN_001fc888(arg0);
}
