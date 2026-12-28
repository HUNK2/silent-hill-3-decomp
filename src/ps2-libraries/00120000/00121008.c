/* All vectors have four float lanes and 16-byte alignment. */
void sceVu0AddVector(float *destination, const float *left, const float *right)
{
    sh3_vu_sum4(destination, left, right);
}
