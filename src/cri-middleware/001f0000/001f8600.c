typedef struct Context Context;

extern int ADXF_LoadPartitionNw(Context *, int, int, int);
extern int ADXF_GetPtStat(Context *);
extern void adxm_run_main_server(void);
extern void adxf_spin_delay(void);

int FUN_001f8620(Context *context, int mode, int option, int value);

int adxf_load_partition_sync(Context *context, int mode, int value)
{
    return FUN_001f8620(context, mode, 0, value);
}

int FUN_001f8620(Context *context, int mode, int option, int value)
{
    register int ready = 3;
    register int failed = 4;
    int status = ADXF_LoadPartitionNw(context, mode, option, value);
    int result;
    if (status < 0)
        return status;

    goto poll;
    do {
        adxm_run_main_server();
        adxf_spin_delay();
poll:
        status = ADXF_GetPtStat(context);
        result = 0;
        if (status == ready)
            break;
        result = -1;
    } while (status != failed);
    return result;
}



