/* Invert the orthonormal transform stored as four aligned vectors. */
void sceVu0InversMatrix(void *dst, const void *src)
{
    sh3_gmatrix_inverse(dst, src);
}
