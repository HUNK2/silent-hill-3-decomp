/* Source and destination each describe four aligned lanes. */
void sceVu0ITOF0Vector(float *destination, const int *source)
{
    sh3_vu_from_int(destination, source);
}
