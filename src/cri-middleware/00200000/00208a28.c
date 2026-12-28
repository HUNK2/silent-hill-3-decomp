/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern unsigned char D_0037a8f0[];
extern int htci_find_cached_file(int, int, void *, void *);

void htci_lookup_file(int arg0,int arg1)
{
    *(int *)arg1 = 0;
    ((int *)arg1)[1] = 0;
    if ((*(int *)(D_0037a8f0)) != 0) {
        htci_find_cached_file(arg1,arg0,(*(int *)(D_0037a8f0)),(*(int *)(D_0037a8f0 + 4)));
        return;
    }
}
