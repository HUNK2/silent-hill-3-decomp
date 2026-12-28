/* Compute a percentage from two counters supplied by the stream context. */
extern void ADXT_GetTime(void *, int *, int *);

int adxt_get_time_centisec(void *context)
{
    int count, total;
    ADXT_GetTime(context, &count, &total);
    return (int)(((double)count / (double)total) * 100.0);
}
