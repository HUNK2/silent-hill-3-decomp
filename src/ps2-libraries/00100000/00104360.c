/* SH3_RODATA 0x003bb100 */
/* Probable RPC completion callback. Packet and command names inferred from
   the matching client functions. Assumes valid pointers and counts from
   the producer, non-overlapping buffers, EE uncached alias, valid slot and
   semaphore other than INT_MIN. */
typedef struct { int first,last; char *head,*tail; char pre[64],post[64]; } Edges;
typedef struct { int fields[3],slot; } Notice;
extern int D_003495a8,D_003495a0;
extern char D_003cc080[][0x440];
extern volatile int D_00349520[32];
extern void *memcpy(void *,const void *,unsigned);
extern int iSignalSema(int);
void fileio_on_reply(Notice *note)
{
    int i,slot=0;
    char *data;
    int sem,command;
    void *out;
    unsigned len;
    void *dst;
    unsigned size;
    D_003495a0=(slot=D_003495a8?note->slot:0);
    data=(char *)((unsigned)D_003cc080[slot]|0x20000000);
    __builtin_memcpy(&sem,data,4);
    __builtin_memcpy(&command,data+4,4);
    __builtin_memcpy(&out,data+8,4);
    __builtin_memcpy(&len,data+12,4);
    if(sem>=0) memcpy(out,data+16,len);
    switch(command){
    case 2: {
        Edges *e=(Edges *)(data+20);
        char *dst;
        if(e->first>0){
            dst=e->head;
            for(i=0;i<e->first;i++) dst[i]=e->pre[i];
        }
        if(e->last>0){
            dst=e->tail;
            for(i=0;i<e->last;i++) dst[i]=e->post[i];
        }
        break;
    }
    case 11: {
        __builtin_memcpy(&dst,data+20,4);
        __builtin_memcpy(dst,data+24,324);
        break;
    }
    case 12: {
        __builtin_memcpy(&dst,data+20,4);
        __builtin_memcpy(dst,data+24,64);
        break;
    }
    case 23: case 25: case 26: {
        __builtin_memcpy(&dst,data+20,4);
        __builtin_memcpy(&size,data+24,4);
        if(size>1024) size=1024;
        memcpy(dst,data+28,size);
        break;
    }
    }
    if(sem<0){
        sem=-sem;
        for(i=0;i<32;i++){
            if(D_00349520[i]==sem){
                D_00349520[i]=-1;
                break;
            }
        }
    } else iSignalSema(sem);
}
