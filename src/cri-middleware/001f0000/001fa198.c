/* Field types and callback signatures are inferred from register use. */
extern int D_0036f0d0;
extern void adxt_init(void);

void adxt_force_init(void)
{
    D_0036f0d0 = 0;
    adxt_init();
}
