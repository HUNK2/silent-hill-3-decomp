/* Four float inputs and four signed fixed-point outputs, both 16-byte aligned. */
void sceVu0FTOI4Vector(int *destination, const float *source)
{
    sh3_vu_to_fixed4(destination, source);
}
