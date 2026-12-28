typedef struct {
    int first, second;
} Reply;

typedef struct {
    Reply reply;
    char from[252], to[252];
} Request;

extern Request D_003ccd80;
extern unsigned char D_003ccf80[];
extern int loadfile_init(void), loadfile_is_version_mismatch(void);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, int, int);
extern char *strncpy(char *, const char *, unsigned);

int loadfile_load_elf_common(const char *from, const char *to, Reply *out, int command)
{
    int first;
    if (loadfile_init() < 0)
        return -65536;
    if (loadfile_is_version_mismatch() != 0)
        return -65540;
    strncpy(D_003ccd80.from, from, sizeof(D_003ccd80.from));
    D_003ccd80.from[251] = 0;
    strncpy(D_003ccd80.to, to, sizeof(D_003ccd80.to));
    D_003ccd80.to[251] = 0;
    if (sceSifCallRpc(D_003ccf80, command, 0, &D_003ccd80, sizeof(Request),
                     &D_003ccd80, 16, 0, 0) < 0)
        return -65537;
    first = D_003ccd80.reply.first;
    if (first == 0)
        return -65539;
    out->first = first;
    out->second = D_003ccd80.reply.second;
    return 0;
}
