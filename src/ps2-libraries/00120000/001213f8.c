/* Clamp each component of the aligned source vector to the scalar limits. */
void sceVu0ClampVector(void *dst, const void *src, float low, float high)
{
    sh3_gvec_clamp4(dst, src, low, high);
}
