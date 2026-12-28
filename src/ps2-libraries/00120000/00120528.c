/* Packet cursor and field meanings are provisional. */
void sceVif1PkAddGsAD(int **p, int tag, long long value)
{
    int *q = *p;
    *q++ = (int)value;
    *p = q + 3;
    q[0] = (int)(value >> 32);
    q[1] = tag;
    q[2] = 0;
}
