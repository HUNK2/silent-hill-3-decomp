/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Register-based calling conventions are inferred and need review. */
extern int ADXB_DecodeHeaderAdx(int, int, int);
extern int adxb_is_spsd(int);
extern int adxb_decode_header_spsd(int, int, int);
extern int adxb_is_wav(int);
extern int adxb_decode_header_wav(int, int, int);
extern int adxb_is_aiff(int);
extern int adxb_decode_header_aiff(int, int, int);
extern int adxb_is_au(int);
extern int adxb_decode_header_au(int, int, int);
extern int adxb_is_mpeg_audio(int);
extern int adxb_decode_header_mpeg(int, int, int);

int adxb_decode_header(int arg0,int arg1,int arg2)
{
    int iVar1;

    if ((unsigned short)(*(unsigned short *)arg1 >> 8 | *(unsigned short *)arg1 << 8) == 0x8000) {
        iVar1 = ADXB_DecodeHeaderAdx(arg0,arg1,arg2);
        return iVar1;
    }
    iVar1 = adxb_is_spsd(arg1);
    if (iVar1 != 0) {
        iVar1 = adxb_decode_header_spsd(arg0,arg1,arg2);
        return iVar1;
    }
    iVar1 = adxb_is_wav(arg1);
    if (iVar1 != 0) {
        iVar1 = adxb_decode_header_wav(arg0,arg1,arg2);
        return iVar1;
    }
    iVar1 = adxb_is_aiff(arg1);
    if (iVar1 != 0) {
        iVar1 = adxb_decode_header_aiff(arg0,arg1,arg2);
        return iVar1;
    }
    iVar1 = adxb_is_au(arg1);
    if (iVar1 != 0) {
        iVar1 = adxb_decode_header_au(arg0,arg1,arg2);
        return iVar1;
    }
    iVar1 = adxb_is_mpeg_audio(arg1);
    if (iVar1 != 0) {
        iVar1 = adxb_decode_header_mpeg(arg0,arg1,arg2);
        return iVar1;
    }
    return 0;
}
