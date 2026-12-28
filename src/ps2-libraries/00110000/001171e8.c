/* Field types and callback signatures are inferred from register use. */
extern int GsGetIMR(void);

int sceGsGetIMR(void)
{
    return GsGetIMR();
}
