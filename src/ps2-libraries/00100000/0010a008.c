/* Inferred RPC dispatch, callback and packet fields. Variadic argument
   homes use the GNU EE ABI, with seven argument slots available. */
typedef struct { int result,arg[15]; } Packet;
typedef struct { unsigned short code,count; int extra; } Header;
extern Packet D_003ce3c0;
extern char D_003ce400[];
extern int D_0034abc0,D_0034abd4,D_0034abd8,D_0034abdc;
extern int D_0034abe0,D_0034abe4,D_0034abe8;
extern int sceSifCallRpc(void *,int,int,void *,int,void *,int,int,void *);
int sceSdRemote(int wait,...)
{
    int callback=0,mode,old,command,i;
    struct {
        unsigned char reserved[16];
        int result;
    } reply;
    char *ap=(char *)__builtin_next_arg(wait)-56;
    D_003ce3c0.result=(int)&D_003ce3c0;
    ap+=8;
    command=*(int *)(ap-8);
    for(i=0;i<6;i++){
        ap+=8;
        D_003ce3c0.arg[i]=*(int *)(ap-8);
    }
    mode=0;
    if(!wait) {
        mode=1;
        callback=D_0034abc0;
    }
    old=0;
    if(command==0x8160) {
        if(!D_003ce3c0.arg[0]){
            old=D_0034abd4;
            D_0034abd4=D_003ce3c0.arg[1];
            D_0034abe0=D_003ce3c0.arg[2];
        } else {
            old=D_0034abd8;
            D_0034abd8=D_003ce3c0.arg[1];
            D_0034abe4=D_003ce3c0.arg[2];
        }
    } else if(command==0x8170) {
        old=D_0034abdc;
        D_0034abdc=D_003ce3c0.arg[0];
        D_0034abe8=D_003ce3c0.arg[1];
    }
    reply.result=0;
    if(command==0x8130 || command==0x81a0 || command==0x81b0) {
        sceSifCallRpc(D_003ce400,command|D_003ce3c0.arg[0],mode,
            (void *)D_003ce3c0.arg[1],64,&D_003ce3c0,64,callback,(void *)D_003ce3c0.result);
        reply.result=D_003ce3c0.result;
    } else if(command==0x8140){
        sceSifCallRpc(D_003ce400,command|D_003ce3c0.arg[0],mode,
            &D_003ce3c0,64,(void *)D_003ce3c0.arg[1],64,callback,(void *)D_003ce3c0.arg[1]);
    } else if(command==0x81c0 || command==0x81d0) {
        Header *header=(Header *)D_003ce3c0.arg[0];
        void *out;
        int length;
        header->count=D_003ce3c0.arg[1];
        if(command==0x81d0) header->extra=D_003ce3c0.arg[4];
        out=(void *)D_003ce3c0.arg[2];
        length=D_003ce3c0.arg[3];
        if(!out) {
            out=&reply.result;
            length=4;
        }
        sceSifCallRpc(D_003ce400,command,mode,(void *)D_003ce3c0.arg[0],
            (D_003ce3c0.arg[1]+1)*8,out,length,callback,&D_003ce3c0);
        if(D_003ce3c0.arg[2]) reply.result=*(int *)D_003ce3c0.arg[2];
    } else if(command>=0x9000 && command<=0x90f0) {
        sceSifCallRpc(D_003ce400,command,mode,(void *)D_003ce3c0.arg[0],
            D_003ce3c0.arg[1],&D_003ce3c0,16,callback,&D_003ce3c0);
        reply.result=D_003ce3c0.result;
    } else {
        sceSifCallRpc(D_003ce400,command,mode,&D_003ce3c0,64,&D_003ce3c0,16,callback,&D_003ce3c0);
        reply.result=D_003ce3c0.result;
    }
    if(command==0x8160 || command==0x8170) reply.result=old;
    return reply.result;
}

