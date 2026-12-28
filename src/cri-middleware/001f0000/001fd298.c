extern void adxstm_stop(void *),cvFsClose(void *),adxstm_clear_handle(void *);

void candidate(void **p)
{
    if(p){
        adxstm_stop(p);
        if(p[2]) cvFsClose(p[2]);
        adxstm_clear_handle(p);
    }
}
