/* Apply the XYZ offset to an aligned transform, retaining translation W. */
void sceVu0TransMatrix(void *out, const void *matrix, const void *offset)
{
    sh3_gmatrix_translate(out, matrix, offset);
}
