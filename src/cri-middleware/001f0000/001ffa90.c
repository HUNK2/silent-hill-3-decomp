/* Field types and callback signatures are inferred from register use. */
extern unsigned char D_003c1548[];
extern void cri_error_report(void *);
extern void adxsjd_set_key_string(int);

void ADXT_SetKeyString(unsigned char * object0)
{
    int value2;

    if (object0 == 0) {
        cri_error_report(D_003c1548);
        return;
    }
    value2 = *(int *)(object0 + 4);
    adxsjd_set_key_string(value2);
}
