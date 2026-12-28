/* Inferred RPC query and client structures. EE uncached aliases assumed.
   Retry delay may have used explicit pipeline waits. */
typedef struct { int id, size; char name[28]; } Info;
typedef struct Request { Info info; char name[256]; struct Request *self; int option; } Request;
typedef struct { int data[9]; int server; } Client;
extern volatile int D_0034ac28;
extern int D_0034ac1c,D_0034ac40,D_0034ac10,D_003ce450,D_003ce600;
extern char D_003ce458[],D_003bb288[],D_003bb2a8[],D_003bb2c0[],D_003bb2d0[],D_003bb2e0[];
extern Client D_003ce640;
extern Request D_003ce4c0;
extern void scecd_init_semaphores(void),ReferThreadStatus(int,void *),sceSifInitRpc(int),SignalSema(int);
extern int PollSema(int),sceCdSync(int),sceSifBindRpc(Client *,unsigned,int);
extern void sceSifWriteBackDCache(void *,int);
extern void kernel_tty_printf(const char *,...);
extern int sceSifCallRpc(Client *,int,int,void *,int,void *,int,int,int);
int scecd_search_file_on_layer(Info *out,char *name,int option)
{
    int i,result,delay;
    scecd_init_semaphores();
    if(D_0034ac28!=PollSema(D_0034ac28)) return 0;
    D_0034ac1c=1;
    ReferThreadStatus(D_003ce450,D_003ce458);
    if(sceCdSync(1)) {
        SignalSema(D_0034ac28);
        return 0;
    }
    sceSifInitRpc(0);
    if(D_0034ac40<0) {
        for(;;){
            if(sceSifBindRpc(&D_003ce640,0x80000597,0)<0) {
                if(D_0034ac10>0) kernel_tty_printf(D_003bb288);
                for(delay=0x100000;delay--;){}
            } else {
                if(D_003ce640.server) {
                    D_0034ac40=0;
                    break;
                }
                for(delay=0x100000;delay--;){}
            }
        }
    }
    for(i=0;i<256;i++) if(!(D_003ce4c0.name[i]=name[i])) break;
    if(i==256) D_003ce4c0.name[255]=0;
    if(D_0034ac10>0) kernel_tty_printf(D_003bb2a8,D_003ce4c0.name);
    D_003ce4c0.option=option;
    D_003ce4c0.self=&D_003ce4c0;
    sceSifWriteBackDCache(&D_003ce4c0,300);
    if(sceSifCallRpc(&D_003ce640,0,0,&D_003ce4c0,300,&D_003ce600,4,0,0)<0){
        SignalSema(D_0034ac28);
        return 0;
    }
    __builtin_memcpy(out,(void *)((unsigned)&D_003ce4c0|0x20000000),sizeof(Info));
    if(D_0034ac10>0) kernel_tty_printf(D_003bb2c0,out->name);
    if(D_0034ac10>0) kernel_tty_printf(D_003bb2d0,out->size);
    if(D_0034ac10>0) kernel_tty_printf(D_003bb2e0,out->id);
    result=*(int *)((unsigned)&D_003ce600|0x20000000);
    SignalSema(D_0034ac28);
    return result;
}
