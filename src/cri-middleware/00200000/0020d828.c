/* Command fields and the ignored return convention are provisional. */
extern unsigned char D_01f205c0[];
extern int dtx_call_server(int, int *, int, int *, int);

void sjrmt_unget_chunk(int first, int second, const int *extra)
{
    int extraFirst = extra[0];
    int *command = (int *)D_01f205c0;
    command[0] = first;
    command[1] = second;
    command[2] = extraFirst;
    command[3] = extra[1];
    dtx_call_server(0x27, command, 4, 0, 0);
}
