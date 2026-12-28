/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern int Deci2Call(int, void *);

void sceDeci2Poll(int arg0)
{
    int auStack_20 [4];

    auStack_20[0] = arg0;
    Deci2Call(4,auStack_20);
}
