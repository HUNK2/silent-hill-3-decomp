/* Field types and callback signatures are inferred from register use. */
extern void adxm_shutdown_threads(void);

void adxps2_shutdown_threads(void)
{
    adxm_shutdown_threads();
}
