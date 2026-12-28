/* Inferred RPC packet, client, semaphore and error names. Parameters and maximum lengths inferred from packet field use.
   Assumes the PS2 address alias at 0x20000000 and completion before reading the asynchronous result. */
typedef struct { int id,*out,bytes; int handle,command; char data[1024]; int first,last,len; } Packet;
typedef struct { int count,max,init,waiting,attr,option; } Semaphore;
extern int fileio_lock(int),fileio_unlock(void),sceFsInit(void);
extern int D_003495a4;
extern Packet D_003cb400;
extern int D_003cc040[];
extern char D_003ccb00[];
extern int CreateSema(Semaphore *);
extern void DeleteSema(int),WaitSema(int),sceSifWriteBackDCache(void *,int);
extern int sceSifCallRpc(void *,int,int,void *,int,void *,int,int,int);
/* Assumes this implements a device control request on file table entries and
   the command-specific output sizes and alignment guaranteed by callers. */
typedef struct { int handle,flags,extra[2]; } File;
extern File *fileio_get_descriptor(int),D_003cc900[];
extern int D_003495b4;
extern volatile int D_00349520[32];
extern void SignalSema(int);
extern int D_003495a0;
extern void *D_003cb3c8;
extern char D_003cc090[][0x440];
int sceIoctl(int fd,int command,void *buffer)
{
    Packet *p=&D_003cb400;
    int i,sem,result,status,handled=1;
    Semaphore info;
    File *file=fileio_get_descriptor(fd);
    fileio_lock(5);
    D_003cb3c8=buffer;
    if (!D_003495a4) sceFsInit();
    if (!file || !file->flags) {
        fileio_unlock();
        return -9;
    }
    p->first=0;
    p->last=0;
    switch (command) {
    case 1:
        WaitSema(D_003495b4);
        for(i=0;i<32;i++) if (D_00349520[i]!=-1) break;
        if (i==32) *(int *)D_003cb3c8=0;
        else *(int *)D_003cb3c8=1;
        SignalSema(D_003495b4);
        break;
    case 2:
        *(int *)buffer=*(int *)((unsigned)D_003cc090[D_003495a0]|0x20000000);
        break;
    case 3:
        *(long long *)buffer=*(long long *)((unsigned)D_003cc090[D_003495a0]|0x20000000);
        break;
    default:
        goto send;
    }
    if(handled) {
        fileio_unlock();
        return 0;
    }
send:
    {
        p->handle=file->handle;
        p->command=command;
        if(!buffer) p->len=0;
        else {
            p->len=1024;
            __builtin_memcpy(p->data,buffer,1024);
        }
        info.max=1;
        info.init=0;
        info.option=0;
        sem=CreateSema(&info);
        p->id=sem;
        p->out=&result;
        p->bytes=4;
        sceSifWriteBackDCache(&D_003cb400,sizeof(Packet));
        if (sceSifCallRpc(D_003ccb00,5,0,&D_003cb400,sizeof(Packet),D_003cc040,4,0,0)<0) {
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
}
