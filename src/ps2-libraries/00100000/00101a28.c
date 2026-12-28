typedef struct { unsigned char kind, thread; } Event;
typedef struct { int read; unsigned write; Event entry[512]; } Ring;
extern Ring D_003c9058;
extern int D_00349500, D_003c9050;
extern int _iSuspendThread(unsigned), iSignalSema(int);

int iSuspendThread(unsigned thread)
{
    unsigned current = sh3_gthread_current();
    unsigned index;

    if (current != thread) {
        return _iSuspendThread(thread);
    }
    if (current >= 256 || D_00349500 == 0) {
        return -1;
    }

    index = D_003c9058.write & 511;
    D_003c9058.write = index + 1;
    D_003c9058.entry[index].kind = 2;
    D_003c9058.entry[index].thread = current;
    iSignalSema(D_003c9050);
    return current;
}
