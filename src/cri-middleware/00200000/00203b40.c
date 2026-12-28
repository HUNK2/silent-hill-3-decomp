/* Field types and callback signatures are inferred from register use. */
extern void srd_set_trace_code(int);
extern void sceCdSync(int);

void srd_wait_dvd(void)
{
    srd_set_trace_code(0x514);
    sceCdSync(0);
    srd_set_trace_code(0x515);
}
