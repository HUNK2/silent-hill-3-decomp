/* Inferred RPC packet, client, semaphore and error names. Parameters and maximum lengths inferred from packet field use.
   Assumes the PS2 address alias at 0x20000000 and completion before reading the asynchronous result. */
typedef struct { int id; long long *out; int bytes,handle; long long offset; int origin,index; } Packet;
typedef struct { int count,max,init,waiting,attr,option; } Semaphore;
extern int fileio_lock(int),fileio_unlock(void),sceFsInit(void);
extern int D_003495a4;
extern Packet D_003cb400;
extern int D_003cc040[];
extern char D_003ccb00[];
extern int CreateSema(Semaphore *);
extern void DeleteSema(int),WaitSema(int),sceSifWriteBackDCache(void *,int);
extern int sceSifCallRpc(void *,int,int,void *,int,void *,int,int,int);
/* Assumes this pair implements 32/64 bit seek on file table entries and
   semaphore handles are positive. Volatile semaphore table inferred from shared access. 0x8000 appears to request async service. */
typedef struct { int handle,flags,extra[2]; } File;
extern File *fileio_get_descriptor(int),D_003cc900[];
extern int D_003495b4;
extern volatile int D_00349520[32];
extern void SignalSema(int);
long long sceLseek64(int fd,long long offset,int origin)
{
    Packet *p=&D_003cb400;
    int i,sem,status,flags;
    long long result;
    Semaphore info;
    File *file=fileio_get_descriptor(fd);
    fileio_lock(22);
    if (!D_003495a4) {
        fileio_unlock();
        return -1;
    }
    if (!file || !file->flags) {
        fileio_unlock();
        return -9;
    }
    flags=file->flags;
    p->handle=file->handle;
    p->offset=offset;
    p->origin=origin;
    p->index=file-D_003cc900;
    info.max=1;
    info.init=0;
    info.option=0;
    sem=CreateSema(&info);
    p->id=sem;
    p->out=&result;
    p->bytes=8;
    if (flags&0x8000) {
        WaitSema(D_003495b4);
        for(i=0;i<32;i++) {
            if (D_00349520[i]==-1) {
                D_00349520[i]=p->id;
                p->id=-p->id;
                break;
            }
        }
        SignalSema(D_003495b4);
    }
    if (sceSifCallRpc(D_003ccb00,22,0,&D_003cb400,sizeof(Packet),D_003cc040,4,0,0)<0) {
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
    if (flags&0x8000) {
        DeleteSema(sem);
        return 0;
    }
    WaitSema(sem);
    DeleteSema(sem);
    return result;
}
