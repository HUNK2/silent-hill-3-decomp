/* Both matrices contain four aligned rows of four 32-bit elements. */
void sceVu0TransposeMatrix(void *dst, const void *src)
{
    sh3_transpose4(dst, src);
}
