/* Field types and callback signatures are inferred from register use. */
extern float __ieee754_sqrtf(float);

float sqrtf(float scale0)
{
    return __ieee754_sqrtf(scale0);
}
