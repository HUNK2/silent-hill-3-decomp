/* Field types and callback signatures are inferred from register use. */
extern void adxb_copy_samples(int, int, int);

void adxb_wrap_stereo_overflow(int arg0, int arg1, int arg2, int arg3)
{
    adxb_copy_samples(arg0, (arg0 + ((unsigned)arg1 * 2)), arg3);
    adxb_copy_samples((arg0 + ((unsigned)arg2 * 2)), (arg0 + ((unsigned)(arg2 + arg1) * 2)), arg3);
}
