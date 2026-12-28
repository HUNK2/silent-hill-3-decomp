/* Field types and callback signatures are inferred from register use. */

void sceVu0CopyVectorXYZ(unsigned char * object0, unsigned char * object1)
{
    float value0;
    float value1;
    float value2;

    value0 = *(float *)(object1);
    *(float *)(object0) = value0;
    value1 = *(float *)(object1 + 4);
    *(float *)(object0 + 4) = value1;
    value2 = *(float *)(object1 + 8);
    *(float *)(object0 + 8) = value2;
}
