/* Inferred RPC packet, client, semaphore and error names. Parameters and maximum lengths inferred from packet field use.
   Assumes the PS2 address alias at 0x20000000 and completion before reading the asynchronous result. */
typedef struct { int id,*out,bytes; int flags,mode; char path[1024]; int index; } Packet;
typedef struct { int count,max,init,waiting,attr,option; } Semaphore;
extern int fileio_lock(int),fileio_unlock(void),sceFsInit(void);
extern int D_003495a4;
extern Packet D_003cb400;
extern int D_003cc040[];
extern char D_003ccb00[];
extern int CreateSema(Semaphore *);
extern int DeleteSema(int),WaitSema(int),sceSifWriteBackDCache(void *,int);
extern int sceSifCallRpc(void *,int,int,void *,int,void *,int,int,int);
/* Likely file open. EE variadic ABI takes mode from the first unnamed argument slot.
   This assumes callers set that slot, even when creation mode is unused. */
extern int fileio_is_version_mismatch(void);
typedef struct { int handle,flags,extra[2]; } File;
extern File *fileio_alloc_descriptor(void),D_003cc900[];
extern int D_003495b0;
extern volatile int D_00349520[32];
extern void SignalSema(int);
int sceOpen(const char *path,int flags,...)
{
    Packet *p=&D_003cb400;
    int i,sem,result,status,mode,index;
    File *file;
    Semaphore info;
    fileio_lock(0);
    if (!D_003495a4) sceFsInit();
    if (fileio_is_version_mismatch()) {
        fileio_unlock();
        return -65540;
    }
    file=fileio_alloc_descriptor();
    if (!file) {
        fileio_unlock();
        return -19;
    }
    /* The EE ABI spills all remaining integer argument registers below the
       stack argument area. The two named parameters occupy a0 and a1. */
    mode=*(int *)((char *)__builtin_next_arg(flags)-(8-2)*sizeof(long long));
    for(i=0;i<1024;i++) if (!(p->path[i]=path[i])) break;
    if (i==1024) p->path[1023]=0;
    p->flags=flags&0x6fffffff;
    p->mode=mode;
    p->index=index=file-D_003cc900;
    info.max=1;
    info.init=0;
    info.option=0;
    sem=CreateSema(&info);
    p->id=sem;
    p->out=&result;
    p->bytes=4;
    if (sceSifCallRpc(D_003ccb00,0,0,&D_003cb400,sizeof(Packet),D_003cc040,4,0,0)<0) {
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
    if (result<0) {
        WaitSema(D_003495b0);
        file->flags=0;
        SignalSema(D_003495b0);
        return result;
    }
    status=index;
    WaitSema(D_003495b0);
    file->handle=result;
    file->flags|=flags;
    SignalSema(D_003495b0);
    return status;
}
