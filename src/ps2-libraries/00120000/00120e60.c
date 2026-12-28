/* Cross product of aligned vectors. The output W lane is cleared. */
void sceVu0OuterProduct(float *destination, const float *left, const float *right)
{
    sh3_vu_cross3(destination, left, right);
}
