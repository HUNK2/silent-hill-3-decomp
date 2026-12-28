/* Field types and callback signatures are inferred from register use. */
extern void adxb_save_decoder_state(int);

void adxsjd_save_loop_state(unsigned char * object0)
{
    int value0;

    value0 = *(int *)(object0 + 4);
    adxb_save_decoder_state(value0);
}
