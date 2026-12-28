/* Inferred file request queue. The first entry point assumes a valid queue.
   The checksum reads complete little-endian words from an aligned name.
   Command and status field names remain provisional. */
typedef struct {
    int id;
    char *name;
    unsigned sum;
    int mode,start,sectors,status,progress;
} Request;
typedef struct {
    char flags,state;
    int work,device,fields[4];
    int write,read,count,other[4];
    Request requests[16];
} Queue;
extern char D_003c3258[],D_003c3278[],D_003c32a0[];
extern void *FUN_001fd1c8(char *,int);
extern int FUN_001fd880(void *,char *);
extern void FUN_001fd298(void *),FUN_002098a8(char *, ...);
extern unsigned FUN_00112e90(char *);
int FUN_002090d0(Queue *,char *,int,int,int);

int FUN_00209000(Queue *q,char *name)
{
    void *f=FUN_001fd1c8(name,q->device);
    int bytes,sectors;
    if(!f) {
        FUN_002098a8(D_003c3258,name);
        return -1;
    }
    bytes=FUN_001fd880(f,name);
    sectors=bytes/2048+(bytes%2048>0);
    FUN_001fd298(f);
    return FUN_002090d0(q,name,0,0,sectors);
}

int FUN_002090d0(Queue *q,char *name,int mode,int start,int sectors)
{
    Request *request;
    volatile Request *fields;
    unsigned i,words;
    int previous,id,index,previousIndex;
    if(!q) {
        FUN_002098a8(D_003c3278);
        return -1;
    }
    if(q->count>=16) return -1;
    if(!name) {
        FUN_002098a8(D_003c32a0,name);
        return -1;
    }
    index=q->write;
    previousIndex=(index+15)%16;
    request=&q->requests[index];
    request->name=name;
    previous=q->requests[previousIndex].id;
    id=previous==0x7fffffff ? 0 : previous+1;
    request->id=id;
    words=FUN_00112e90(name)/4;
    request->sum=0;
    for(i=0;i<words;i++) request->sum+=((unsigned *)name)[i];
    fields=request;
    fields->start=start;
    fields->sectors=sectors;
    fields->progress=0;
    fields->status=0;
    fields->mode=mode;
    q->write=(q->write+1)%16;
    q->count++;
    if(q->state==1) q->state=2;
    return id;
}





