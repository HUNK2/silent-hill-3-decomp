/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Register-based calling conventions are inferred and need review. */
extern int sceMpegDemuxPssRing(int, int, int, int, int);

int sceMpegDemuxPss(int arg0,int arg1,int arg2)
{
    int iVar1;

    iVar1 = sceMpegDemuxPssRing(arg0,arg1,arg2,0,-1);
    return iVar1;
}
