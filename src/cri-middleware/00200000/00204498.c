/* Field types and callback signatures are inferred from register use. */
extern int D_0037863c;
extern void SRD_WaitForExecServer(void);

void * srd_set_host_lock_mode(int arg0)
{
    SRD_WaitForExecServer();
    D_0037863c = arg0;
    return &D_0037863c;
}
