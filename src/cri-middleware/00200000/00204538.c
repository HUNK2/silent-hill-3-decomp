/* Field types and callback signatures are inferred from register use. */
extern void srd_set_trace_code(int);
extern int sceCdSync(int);

int srd_is_dvd_busy(void)
{
    int result2;

    srd_set_trace_code(0x8fc);
    result2 = sceCdSync(1);
    srd_set_trace_code(0x8fd);
    return result2;
}
