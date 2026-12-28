/* Uncached address alias and output slots. The source record fields are provisional. */
extern unsigned int *D_003ce728;
extern unsigned int *D_003ce72c;
extern unsigned int *D_003ce730;

void mc_get_info_end(unsigned int address)
{
    const unsigned int *record = (const unsigned int *)(address | 0x20000000u);
    if (D_003ce728 != 0)
        *D_003ce728 = record[0];
    if (D_003ce72c != 0)
        *D_003ce72c = record[1];
    if (D_003ce730 != 0)
        *D_003ce730 = record[36];
}
