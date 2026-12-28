/* Field types and callback signatures are inferred from register use. */
extern void mpeg_ipu_set_mpeg1(int);

void mpeg_select_mpeg1_mode(unsigned char * object0)
{
    *(int *)(object0 + 0x848) = 0;
    mpeg_ipu_set_mpeg1(1);
}
