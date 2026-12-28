/* Field types and callback signatures are inferred from register use. */
extern unsigned char D_003c1238[];
extern void cri_error_report(void *);

void ADXT_SetReloadSct(unsigned char * object0, int arg1)
{
    if (object0 == 0) {
        cri_error_report(D_003c1238);
        return;
    }
    *(short *)(object0 + 0x3e) = arg1;
}
