/* Shared counter and status read are inferred; the status value is discarded. */
extern volatile int D_00386eb0;
extern int D_00386eb4;
extern void DTX_Init(void);

void sjrmt_init(void)
{
    int *counter = &D_00386eb4;
    int previous = *counter;
    (void)D_00386eb0;
    if (previous == 0)
        DTX_Init();
    ++*counter;
}
