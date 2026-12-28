/* Field types and callback signatures are inferred from register use. */
extern unsigned char D_003c1450[];
extern void cri_error_report(void *);

void ADXT_SetWaitPlayStart(unsigned char * object0, int arg1)
{
    if (object0 == 0) {
        cri_error_report(D_003c1450);
        return;
    }
    *(signed char *)(object0 + 0x70) = arg1;
}
