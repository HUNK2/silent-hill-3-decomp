/* Field types and callback signatures are inferred from register use. */
extern void adxb_restore_decoder_state(int);

void adxsjd_restore_loop_state(unsigned char * object0)
{
    int value0;

    value0 = *(int *)(object0 + 4);
    adxb_restore_decoder_state(value0);
}
