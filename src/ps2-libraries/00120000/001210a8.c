/* Snapshot all four aligned rows before writing the destination. */
void sceVu0CopyMatrix(void *dst, const void *src)
{
    sh3_aligned_matrix(dst, src);
}
