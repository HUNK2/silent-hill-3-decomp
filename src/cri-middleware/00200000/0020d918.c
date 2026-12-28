/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern unsigned char D_01f205c0[];
extern unsigned char D_01f206c0[];
extern int dtx_call_server(int, int, int, int, int);

int
sjrmt_is_get_chunk(int arg0,int arg1,int arg2,int *arg3)
{
    (*(int *)(D_01f205c0)) = arg0;
    (*(int *)(D_01f205c0 + 4)) = arg1;
    (*(int *)(D_01f205c0 + 8)) = arg2;
    dtx_call_server(0x2a,(int)D_01f205c0,3,(int)D_01f206c0,1);
    *arg3 = (*(int *)(D_01f206c0 + 4));
    return (*(int *)(D_01f206c0));
}
