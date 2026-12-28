/* Push a byte into the active 512-entry notification ring. */
typedef struct { unsigned char active, value; } Entry;
typedef struct { int reserved; unsigned write; Entry entry[512]; } Ring;
extern Ring D_003c9058;
extern int D_00349500, D_003c9050;
extern int iSignalSema(int);

int iRotateThreadReadyQueue(unsigned value)
{
    unsigned index;
    if (value >= 128 || D_00349500 == 0)
        return -1;
    index = D_003c9058.write & 511;
    D_003c9058.write = index + 1;
    D_003c9058.entry[index].active = 1;
    D_003c9058.entry[index].value = value;
    iSignalSema(D_003c9050);
    return value;
}
