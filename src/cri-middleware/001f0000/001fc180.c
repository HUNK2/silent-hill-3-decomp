/* Field types and callback signatures are inferred from register use. */
extern void adxsjd_clear_counters(unsigned char *);

void adxsjd_start(unsigned char * object0)
{
    adxsjd_clear_counters(object0);
    *(signed char *)(object0 + 1) = 1;
}
