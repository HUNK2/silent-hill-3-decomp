/* All vectors have four float lanes and 16-byte alignment. */
void sceVu0SubVector(float *destination, const float *left, const float *right)
{
    sh3_vu_difference4(destination, left, right);
}
