/* Command 9 sends a bounded path inside a 512-byte RPC request. */
extern int loadfile_init(void), loadfile_is_version_mismatch(void);
extern unsigned char D_003ccf80[];
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, int, int);
typedef struct { int result, unknown; char path[252], trailing[252]; } Request;
extern Request D_003ccd80;
extern char *strncpy(char *, const char *, unsigned);

int loadfile_search_module_by_name(const char *path)
{
    if (loadfile_init() < 0)
        return -65536;
    if (loadfile_is_version_mismatch() != 0)
        return -65540;
    strncpy(D_003ccd80.path, path, sizeof(D_003ccd80.path));
    D_003ccd80.path[251] = 0;
    if (sceSifCallRpc(D_003ccf80, 9, 0, &D_003ccd80, sizeof(Request),
                     &D_003ccd80, 4, 0, 0) < 0)
        return -65537;
    return D_003ccd80.result;
}

