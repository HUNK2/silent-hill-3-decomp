/* Field types and callback signatures are inferred from register use. */
extern unsigned char D_003c04c8[];
extern void cri_error_report(void *);

void ADXF_SetReqRdSct(unsigned char * object0, int arg1)
{
    signed char value0;

    value0 = *(signed char *)(object0 + 1);
    if (value0 == 2) {
        cri_error_report(D_003c04c8);
        return;
    }
    *(int *)(object0 + 0x2c) = arg1;
}
