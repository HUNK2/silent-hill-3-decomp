/* Field types and callback signatures are inferred from register use. */
extern void adxb_copy_samples(int, int, int);

void adxb_wrap_mono_overflow(int arg0, int arg1, int arg2, int arg3)
{
    adxb_copy_samples(arg0, (arg0 + ((unsigned)arg1 * 2)), arg3);
}
