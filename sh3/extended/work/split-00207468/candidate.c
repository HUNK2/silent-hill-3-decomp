extern void (*D_0037a4dc)(int,int,int); extern int D_0037a4e0;
/* SH3_CONTEXT 0x00206f40 */
void FUN_00206f40(int stream, const char *message)
{
    if (D_0037a4dc)
        D_0037a4dc(D_0037a4e0, (int)message, stream);
}

/* Likely returns a cached length or seeks to the end of a file.
   Error handling, the two special file descriptors, and log codes inferred. */
typedef struct { int descriptor,size; } Lookup;
extern const char D_0037a7c0[];
extern int D_0037a904;
extern const char D_003c2da8[],D_003c2dd8[],D_003c2df8[],D_003c2e20[],D_003c2e58[],
            D_003c2e80[],D_003c2eb8[],D_003c2ee8[];
extern void FUN_00208a28(const char *, void *), FUN_00208080(const char *,char *);
extern void FUN_002070a8(void), FUN_00204430(void), FUN_00204450(void);
extern void FUN_00204758(int);
extern int FUN_002070c0(int);
extern int FUN_00100590(const char *,...),FUN_00104b10(const char *,int,...);
extern int FUN_00104d98(int),FUN_00104f18(int,int,int);
static inline int finish(int fd)
{
    int result;
    FUN_00204430();
    FUN_00204758(3400);
    result=FUN_00104d98(fd);
    FUN_00204758(3401);
    FUN_00204450();
    return result;
}
int FUN_00207468(const char *name)
{
    Lookup entry;
    int fd,size;
    if (!name) {
        FUN_00206f40(0,D_003c2da8);
        return 0;
    }
    FUN_00208a28(name,&entry);
    if (entry.size) {
        size=entry.size;
        goto done;
    }
    FUN_00208080(name,D_0037a7c0);
    FUN_002070a8();
    FUN_00204430();
    FUN_00204758(2800);
    fd=FUN_00104b10(D_0037a7c0,1);
    FUN_00204758(2801);
    FUN_00204450();
    if (fd<0) {
        if (D_0037a904!=2) FUN_00100590(D_003c2dd8,D_0037a7c0);
        FUN_00206f40(0,D_003c2df8);
        return 0;
    }
    if (fd==0x10004) {
        if (D_0037a904!=2) FUN_00100590(D_003c2e20);
        FUN_00206f40(0,D_003c2e58);
        return 0;
    }
    if (fd==19) {
        if (D_0037a904!=2) FUN_00100590(D_003c2e80);
        FUN_00206f40(0,D_003c2e58);
        return 0;
    }
    FUN_002070c0(fd);
    FUN_00204430();
    FUN_00204758(3000);
    size=FUN_00104f18(fd,0,2);
    FUN_00204758(3001);
    FUN_00204450();
    if (size<0) {
        FUN_002070c0(fd);
        FUN_00206f40(0,D_003c2eb8);
        FUN_00204430();
        FUN_00204758(2900);
        FUN_00104d98(fd);
        FUN_00204758(2901);
        FUN_00204450();
        return 0;
    }
    FUN_002070c0(fd);
    if (finish(fd)<0) {
        FUN_00206f40(0,D_003c2ee8);
        return 0;
    }
done:
    return size;
}
