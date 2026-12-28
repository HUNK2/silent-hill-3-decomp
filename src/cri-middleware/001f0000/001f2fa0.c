/* Field types and callback signatures are inferred from register use. */
extern void cri_peak_meter_process(unsigned char *);

void cri_peak_meter_exec_handle(unsigned char * object0)
{
    signed char value0;

    value0 = *(signed char *)(object0 + 1);
    if (value0 == 2) {
        cri_peak_meter_process(object0);
        return;
    }
}
