/* Field types and callback signatures are inferred from register use. */
extern unsigned char D_003c11d8[];
extern void cri_error_report(void *);

void ADXT_SetSvrFreq(unsigned char * object0, int arg1)
{
    if (object0 == 0) {
        cri_error_report(D_003c11d8);
        return;
    }
    *(int *)(object0 + 0x38) = arg1;
}
