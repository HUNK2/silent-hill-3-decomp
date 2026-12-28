/* The inputs point to one 16-byte-aligned vector each. */
void sceVu0CopyVector(void *dst, const void *src)
{
    sh3_aligned_vector(dst, src);
}
