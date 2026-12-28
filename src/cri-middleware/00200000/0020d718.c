/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern unsigned char D_01f205c0[];
extern unsigned char D_01f20580[];
extern unsigned char D_01f206c0[];
extern int dtx_call_server(int, int, int, int, int);

int sjrmt_get_uuid(int arg0)
{
    (*(int *)(D_01f205c0)) = arg0;
    dtx_call_server(0x24,(int)D_01f205c0,1,(int)D_01f206c0,4);
    (*(int *)(D_01f20580)) = (*(int *)(D_01f206c0));
    (*(int *)(D_01f20580 + 4)) = (*(int *)(D_01f206c0 + 4));
    (*(int *)(D_01f20580 + 8)) = (*(int *)(D_01f206c0 + 8));
    (*(int *)(D_01f20580 + 12)) = (*(int *)(D_01f206c0 + 12));
    return (int)D_01f20580;
}
