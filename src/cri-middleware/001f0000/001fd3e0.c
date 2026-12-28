/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern int cvFsStopTr(int);

void adxstm_stop(int arg0)
{
    *(unsigned char *)(arg0 + 1) = 1;
    if ((*(signed char *)(arg0 + 2) == '\x01') && (*(int *)(arg0 + 8) != 0)) {
        cvFsStopTr(*(int *)(arg0 + 8));
        *(unsigned char *)(arg0 + 2) = 0;
    }
}
