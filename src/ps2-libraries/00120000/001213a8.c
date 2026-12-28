/* Field types and callback signatures are inferred from register use. */
extern void sceVu0RotMatrixZ(float);
extern void sceVu0RotMatrixY(int, int, float);
extern void sceVu0RotMatrixX(int, int, float);

void sceVu0RotMatrix(int arg0, int arg1, unsigned char * object2)
{
    float value0;
    float value3;
    float value6;

    value0 = *(float *)(object2 + 8);
    sceVu0RotMatrixZ(value0);
    value3 = *(float *)(object2 + 4);
    sceVu0RotMatrixY(arg0, arg0, value3);
    value6 = *(float *)(object2);
    sceVu0RotMatrixX(arg0, arg0, value6);
}
