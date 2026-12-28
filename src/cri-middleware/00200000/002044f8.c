/* Field types and callback signatures are inferred from register use. */
extern int D_00378644;
extern void SRD_WaitForExecServer(void);

void * srd_set_error_check(int arg0)
{
    SRD_WaitForExecServer();
    D_00378644 = arg0;
    return &D_00378644;
}
