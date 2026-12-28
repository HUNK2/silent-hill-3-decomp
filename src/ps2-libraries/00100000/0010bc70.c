/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern unsigned char D_0034c680[];
extern unsigned char D_003cfcc0[];
extern int D_0034c684;
extern unsigned char D_003ce700[];

int mc_get_work_areas(int *arg0,int *arg1)
{
    *arg0 = (int)D_003cfcc0;
    *arg1 = D_0034c680;
    (*(int *)(D_003cfcc0 + 60)) = D_0034c684;
    return (int)D_003ce700;
}
