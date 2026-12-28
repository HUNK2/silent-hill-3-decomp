/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern int dtx_call_server(int, void *, int, int, int);

void sjx_destroy(unsigned char *arg0)
{
    int auStack_20 [4];

    auStack_20[0] = *(int *)(arg0 + 0x10);
    dtx_call_server(1,auStack_20,1,0,0);
    *arg0 = 0;
}
