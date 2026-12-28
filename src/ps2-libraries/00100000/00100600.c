/* Field types and callback signatures are inferred from register use. */
extern int softfloat_compare_double(int, int);

int softfloat_is_double_greater_equal(int arg0, int arg1)
{
    int result0;

    result0 = softfloat_compare_double(arg0, arg1);
    return ((result0 < 0) ^ 1);
}
