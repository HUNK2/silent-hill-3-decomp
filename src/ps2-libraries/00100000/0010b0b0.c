/* Inferred RPC binding, status and debug names. Reply read through EE uncached alias. */
typedef struct { int field[9],server; } Client;
extern Client D_003ce668;
extern volatile int D_0034ac24,D_0034ac34; /* Status words shared with the completion callbacks. */
extern volatile int D_0034ac28,D_0034ac2c,D_0034ac20;
extern int D_003ce450,D_0034ac50,D_0034ac3c,D_0034ac40,D_0034ac38,D_0034ac48,D_0034ac44,D_0034ac4c,D_0034ac10;
extern int D_003ce6c0,D_0034be00[];
extern char D_003bb398[],D_003bb3b8[];
extern int sceCdSyncS(int),GetThreadId(void),sceSifBindRpc(Client *,unsigned,int);
extern void sceSifInitRpc(int),sceSifWriteBackDCache(void *,int),kernel_tty_printf(const char *,...);
extern int sceSifCallRpc(Client *,int,int,void *,int,void *,int,int,int);
extern void scecd_exit_library(void),scecd_init_semaphores(void),scecd_add_power_off_handler(void);
int sceCdInit(int mode)
{
    int rc,i,first,second,status,result;
    if(sceCdSyncS(1)) return 0;
    sceSifInitRpc(0);
    D_003ce450=GetThreadId();
    D_0034ac24=1;
    D_0034ac40=-1;
    D_0034ac38=-1;
    D_0034ac48=-1;
    D_0034ac44=-1;
    D_0034ac4c=-1;
    D_0034ac3c=-1;
    D_0034ac34=0;
    D_0034ac50++;
    while(1) {
        rc=sceSifBindRpc(&D_003ce668,0x80000592,0);
        if(rc<0) {
            if(D_0034ac10>0) kernel_tty_printf(D_003bb398,rc,D_0034ac50);
            for(i=0x100000;i--;){}
        } else if(D_003ce668.server){
            D_0034ac4c=0;
            break;
        } else {
            for(i=0x100000;i--;){}
        }
    }
    D_003ce6c0=mode;
    sceSifWriteBackDCache(&D_003ce6c0,4);
    if(sceSifCallRpc(&D_003ce668,0,0,&D_003ce6c0,4,D_0034be00,16,0,0)<0) {
        D_0034ac24=0;
        return 0;
    }
    /* The reply is read through the uncached mirror. */
    first=*(int *)((unsigned)&D_0034be00[1] | 0x20000000u);
    second=*(int *)((unsigned)&D_0034be00[2] | 0x20000000u);
    status=*(int *)((unsigned)&D_0034be00[3] | 0x20000000u);
    result=1;
    if(status!=255) {
        if(status==254) D_0034ac10=1;
        else if(first/256<2 || second/256<2) result=2;
    }
    D_0034ac24=0;
    switch(mode){
    case 5:
        if(D_0034ac10>0) kernel_tty_printf(D_003bb3b8);
        scecd_exit_library();
        D_0034ac28=-1;
        D_0034ac2c=-1;
        D_0034ac20=-1;
        break;
    case 0:
    case 1:
    default:
        scecd_init_semaphores();
        scecd_add_power_off_handler();
        break;
    }
    return result;
}
