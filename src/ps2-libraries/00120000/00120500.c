/* Cursor writes a 64-bit value in low-word/high-word order. */
void sceVif1PkAddGsData(int **p, long long x)
{
    int *q = *p;
    *q++ = (int)x;
    *p = q + 1;
    *q = (int)(x >> 32);
}
