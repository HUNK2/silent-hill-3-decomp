/* Field types and callback signatures are inferred from register use. */
extern float __ieee754_fmodf(float, float);

float fmodf(float scale0, float scale1)
{
    return __ieee754_fmodf(scale0, scale1);
}
