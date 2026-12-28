/* Field types and callback signatures are inferred from register use. */
extern void adxstm_read_step(unsigned char *);

void adxstm_exec_handle(unsigned char * object0)
{
    signed char value0;

    value0 = *(signed char *)(object0 + 1);
    if (value0 == 2) {
        adxstm_read_step(object0);
        return;
    }
}
