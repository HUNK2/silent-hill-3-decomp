/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern int Deci2Call(int, void *);

void deci2_socket_request_2(int arg0)
{
    int auStack_20 [4];

    auStack_20[0] = arg0;
    Deci2Call(2,auStack_20);
}
