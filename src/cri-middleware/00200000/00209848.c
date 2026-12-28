/* Field types and callback signatures are inferred from register use. */
extern void sj_lock(void);

void lsc_lock(void)
{
    sj_lock();
}
