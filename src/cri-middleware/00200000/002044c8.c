/* Field types and callback signatures are inferred from register use. */
extern int D_00378640;
extern void SRD_WaitForExecServer(void);

void * srd_set_error_lock_mode(int arg0)
{
    SRD_WaitForExecServer();
    D_00378640 = arg0;
    return &D_00378640;
}
