/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern unsigned char D_01f205c0[];
extern unsigned char D_01f206c0[];
extern int dtx_call_server(int, int, int, int, int);

int sjrmt_get_num_data(int arg0,int arg1)
{
    (*(int *)(D_01f205c0)) = arg0;
    (*(int *)(D_01f205c0 + 4)) = arg1;
    dtx_call_server(0x29,(int)D_01f205c0,2,(int)D_01f206c0,1);
    return (*(int *)(D_01f206c0));
}
