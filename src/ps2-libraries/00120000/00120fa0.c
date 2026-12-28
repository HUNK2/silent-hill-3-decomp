/* Both vectors are 16-byte aligned and contain four float lanes. */
void sceVu0DivVector(float *out, const float *input, float divisor)
{
    sh3_divide4(out, input, divisor);
}
