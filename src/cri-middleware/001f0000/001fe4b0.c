/* Field types and callback signatures are inferred from register use. */
extern void adxstm_set_reload_sizes(int, unsigned, unsigned);
extern void adxstm_set_end_sector(int, int);
extern void adxstm_start(int);
extern void adxt_start_sj_core(unsigned char *, int);

void adxt_start_stm_input(unsigned char * object0)
{
    short value0;
    short value1;
    int value2;
    int value5;
    int value8;
    int value11;

    value0 = *(short *)(object0 + 0x3e);
    value1 = *(short *)(object0 + 0x3c);
    value2 = *(int *)(object0 + 8);
    adxstm_set_reload_sizes(value2, ((unsigned)value0 * 0x800), ((unsigned)value1 * 0x800));
    value5 = *(int *)(object0 + 8);
    adxstm_set_end_sector(value5, 25);
    value8 = *(int *)(object0 + 8);
    adxstm_start(value8);
    value11 = *(int *)(object0 + 16);
    adxt_start_sj_core(object0, value11);
}
