/* Field types and callback signatures are inferred from register use. */
extern void PS2RNA_SetStmHdInfo(void);

int adxrna_set_stream_header(void)
{
    PS2RNA_SetStmHdInfo();
    return 0;
}
