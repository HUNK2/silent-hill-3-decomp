/* Field types and callback signatures are inferred from register use. */
extern void __ieee754_pow(int, int);

void pow(int arg0, int arg1)
{
    __ieee754_pow(arg0, arg1);
}
