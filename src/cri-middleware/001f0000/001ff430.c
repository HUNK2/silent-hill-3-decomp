/* Field types and callback signatures are inferred from register use. */
extern unsigned char D_003c13f0[];
extern void cri_error_report(void *);

void ADXT_SetLpFlg(unsigned char * object0, int arg1)
{
    if (object0 == 0) {
        cri_error_report(D_003c13f0);
        return;
    }
    *(signed char *)(object0 + 0x6c) = arg1;
}
