/* Field types and callback signatures are inferred from register use. */
extern float __ieee754_atan2f(float, float);

float atan2f(float scale0, float scale1)
{
    return __ieee754_atan2f(scale0, scale1);
}
