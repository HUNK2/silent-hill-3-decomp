/* Field types and callback signatures are inferred from register use. */
extern void ADXT_StartMem2(int, int, int);

void adxt_start_mem(int arg0, int arg1)
{
    ADXT_StartMem2(arg0, arg1, 0x40000000);
}
