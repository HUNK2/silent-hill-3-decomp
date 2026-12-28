/* Field types and callback signatures are inferred from register use. */
extern void adxt_destroy_all(void);

void adxt_destroy_all_thunk(void)
{
    adxt_destroy_all();
}
