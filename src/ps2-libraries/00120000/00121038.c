/* Component-wise multiplication of two aligned four-lane vectors. */
void sceVu0MulVector(float *destination, const float *left, const float *right)
{
    sh3_vu_product4(destination, left, right);
}
