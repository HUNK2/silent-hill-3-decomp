/* Submit a single-word request and read its in-place reply. */
extern int loadfile_init(void), loadfile_is_version_mismatch(void);
extern unsigned char D_003ccf80[];
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, int, int);
extern int D_003ccd80;

int loadfile_search_module_by_address(int input)
{
    if (loadfile_init() < 0)
        return -65536;
    if (loadfile_is_version_mismatch() != 0)
        return -65540;
    D_003ccd80 = input;
    if (sceSifCallRpc(D_003ccf80, 10, 0, &D_003ccd80, 4, &D_003ccd80, 4, 0, 0) < 0)
        return -65537;
    return D_003ccd80;
}

