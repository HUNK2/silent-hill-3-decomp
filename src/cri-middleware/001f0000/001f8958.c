/* Field types and callback signatures are inferred from register use. */
extern int D_0036cf50;
extern int D_0036cf54;
extern int D_0036cf4c;
extern int D_0036cf5c;
extern void adxf_close(int);

void adxf_end_partition_load(void)
{
    int value0;

    value0 = D_0036cf50;
    adxf_close(value0);
    D_0036cf50 = 0;
    D_0036cf54 = -1;
    D_0036cf4c = 0;
    D_0036cf5c = 0;
}
