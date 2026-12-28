/* Inferred RPC packet, client, semaphore and error names. Parameters and maximum lengths inferred from callers and field use.
   Assumes the PS2 address alias at 0x20000000 and completion before reading the asynchronous result. */
typedef struct { int id,*out,bytes; char path[1024],name[1024],data[1024]; int len; } Packet;
typedef struct { int count,max,init,waiting,attr,option; } Semaphore;
extern void fileio_lock(int),fileio_unlock(void),sceFsInit(void);
extern int D_003495a4;
extern Packet D_003cb400;
extern int D_003cc040[];
extern char D_003ccb00[];
extern int CreateSema(Semaphore *);
extern void DeleteSema(int),WaitSema(int),sceSifWriteBackDCache(void *,int);
extern int sceSifCallRpc(void *,int,int,void *,int,void *,int,int,int);
int sceFormat(const char *path,const char *name,const char *data,int len)
{
    Packet *p=&D_003cb400;
    int i,sem,result,status;
    Semaphore info;
    fileio_lock(14);
    if (!D_003495a4) sceFsInit();
    for(i=0;i<1024;i++) if (!(p->path[i]=path[i])) break;
    if (i==1024) p->path[1023]=0;
    if (!name) p->name[0]=0;
    else {
        for(i=0;i<1024;i++) if (!(p->name[i]=name[i])) break;
        if (i==1024) p->name[1023]=0;
    }
    if (len>1024) {
        fileio_unlock();
        return -7;
    }
    for(i=0;i<len;i++) p->data[i]=data[i];
    p->len=len;
    info.max=1;
    info.init=0;
    info.option=0;
    sem=CreateSema(&info);
    p->id=sem;
    p->out=&result;
    p->bytes=4;
    sceSifWriteBackDCache(&D_003cb400,sizeof(Packet));
    if (sceSifCallRpc(D_003ccb00,14,0,&D_003cb400,sizeof(Packet),D_003cc040,4,0,0)<0) {
        DeleteSema(sem);
        fileio_unlock();
        return -11;
    }
    status=*(int *)((unsigned)D_003cc040|0x20000000);
    fileio_unlock();
    if (!status) {
        DeleteSema(sem);
        return -11;
    }
    WaitSema(sem);
    DeleteSema(sem);
    return result;
}
