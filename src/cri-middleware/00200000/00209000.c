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
extern void *adxstm_open_fname_rt(char *,int);
extern int adxstm_get_file_size(void *,char *);
extern void adxstm_close(void *),lsc_report_error(char *, ...);
extern unsigned strlen(char *);
int FUN_002090d0(Queue *,char *,int,int,int);

int lsc_entry_file(Queue *q,char *name)
{
    void *f=adxstm_open_fname_rt(name,q->device);
    int bytes,sectors;
    if(!f) {
        lsc_report_error(D_003c3258,name);
        return -1;
    }
    bytes=adxstm_get_file_size(f,name);
    sectors=bytes/2048+(bytes%2048>0);
    adxstm_close(f);
    return FUN_002090d0(q,name,0,0,sectors);
}

int FUN_002090d0(Queue *q,char *name,int mode,int start,int sectors)
{
    Request *request;
    volatile Request *fields;
    unsigned i,words;
    int previous,id,index,previousIndex;
    if(!q) {
        lsc_report_error(D_003c3278);
        return -1;
    }
    if(q->count>=16) return -1;
    if(!name) {
        lsc_report_error(D_003c32a0,name);
        return -1;
    }
    index=q->write;
    previousIndex=(index+15)%16;
    request=&q->requests[index];
    request->name=name;
    previous=q->requests[previousIndex].id;
    id=previous==0x7fffffff ? 0 : previous+1;
    request->id=id;
    words=strlen(name)/4;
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





