/* Field types and callback signatures are inferred from register use. */
extern void srd_get_enter_fg(void);

void adxf_is_srd_server_busy(void)
{
    srd_get_enter_fg();
}
