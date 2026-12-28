/* SH3_RODATA 0x003bfe20 */
extern float sqrtf(float);
extern float FUN_0012b7a8(float);

void FUN_001f6678(int cutoff, int rate, short *first, short *second)
{
    const float two = 2.0f;
    float radius = sqrtf(two);
    float distance = radius - FUN_0012b7a8((float)(cutoff * 6.2831853071795795 / rate));
    double diff = distance;
    double base = sqrtf(two) - 1.0;
    float root = sqrtf((float)((diff + base) * (diff - base)));
    double pole = (diff - root) / base;

    *first = (pole + pole) * 4096.0;
    *second = (0.0 - pole) * pole * 4096.0;
}





