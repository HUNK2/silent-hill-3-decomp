/* Field types and callback signatures are inferred from register use. */
extern void adxb_notify_mpeg_input_end(int);

void adxsjd_notify_input_end(unsigned char * object0)
{
    int value0;

    value0 = *(int *)(object0 + 4);
    adxb_notify_mpeg_input_end(value0);
}
