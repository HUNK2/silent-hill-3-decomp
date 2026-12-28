/* Source and destination each describe four aligned lanes. */
void sceVu0FTOI0Vector(int *destination, const float *source)
{
    sh3_vu_to_int(destination, source);
}
