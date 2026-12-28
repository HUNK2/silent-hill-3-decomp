/* Field types and callback signatures are inferred from register use. */
extern void sj_unlock(void);

void lsc_unlock(void)
{
    sj_unlock();
}
