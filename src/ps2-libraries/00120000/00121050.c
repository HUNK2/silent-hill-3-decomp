/* All four components and both aligned addresses are used. */
void sceVu0ScaleVector(float *output, const float *vector, float factor)
{
    sh3_gvec_scale4(output, vector, factor);
}
