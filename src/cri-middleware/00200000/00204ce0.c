/* Field types and callback signatures are inferred from register use. */
extern void sj_lock(void);
extern void sj_unlock(void);

void dtr_destroy(unsigned char * object0)
{
    sj_lock();
    *(signed char *)(object0) = 0;
    sj_unlock();
}
