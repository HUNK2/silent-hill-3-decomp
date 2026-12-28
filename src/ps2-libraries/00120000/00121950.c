/* All three vectors are quadword aligned. The primary input supplies W. */
void sceVu0InterVectorXYZ(float *dst, const float *primary, const float *secondary, float weight)
{
    sh3_gvec_mix3(dst, primary, secondary, weight);
}
