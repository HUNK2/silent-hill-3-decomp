/* Field types and callback signatures are inferred from register use. */
extern int D_00349518;
extern void sceSifExitCmd(void);

void sceSifExitRpc(void)
{
    sceSifExitCmd();
    D_00349518 = 0;
}
