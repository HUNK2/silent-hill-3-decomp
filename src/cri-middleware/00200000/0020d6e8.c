/* Field types and callback signatures are inferred from register use. */
extern int D_01f205c0;
extern void dtx_call_server(int, void *, int, int, int);

void sjrmt_destroy(int arg0)
{
    D_01f205c0 = arg0;
    dtx_call_server(0x23, &D_01f205c0, 1, 0, 0);
}
