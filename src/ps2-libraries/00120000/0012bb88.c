/* Field types and callback signatures are inferred from register use. */
extern float __ieee754_powf(float, float);

float powf(float scale0, float scale1)
{
    return __ieee754_powf(scale0, scale1);
}
