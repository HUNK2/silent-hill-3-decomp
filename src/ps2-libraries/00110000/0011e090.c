/* Field types and callback signatures are inferred from register use. */
extern void mpeg_reset_ipu_and_dma(unsigned char *);
extern void mpeg_select_mpeg1_mode(unsigned char *);

void sceMpegReset(unsigned char * object0)
{
    unsigned char * value0;

    value0 = *(unsigned char * *)(object0 + 0x40);
    *(int *)(value0) = 0;
    *(int *)(value0 + 4) = 0;
    *(int *)(value0 + 8) = 0;
    *(int *)(object0 + 8) = 0;
    *(int *)(value0 + 0xac) = 0;
    *(int *)(value0 + 0x80) = -1;
    mpeg_reset_ipu_and_dma(value0);
    *(int *)(value0 + 0x118) = 0;
    mpeg_select_mpeg1_mode(value0);
}
