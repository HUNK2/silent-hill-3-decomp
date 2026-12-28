/* Four signed fixed-point inputs and four float outputs, both 16-byte aligned. */
void sceVu0ITOF4Vector(float *destination, const int *source)
{
    sh3_vu_from_fixed4(destination, source);
}
