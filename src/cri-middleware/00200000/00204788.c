/* DMA between stream channels. Field names and callback signatures inferred.
   Unit must be positive. The second submit can update the first descriptor
   through an alias, so its byte count is read again afterwards. */
typedef struct { unsigned char *data; int bytes; } Block;
typedef struct Channel Channel;
typedef struct {
    void (*reserved[6])(void);
    void (*acquire)(Channel *,int,int,Block *);
    void (*release)(Channel *,int,Block *);
    void (*submit)(Channel *,int,Block *);
    int (*available)(Channel *,int);
} Methods;
struct Channel { Methods *methods; };
typedef struct { unsigned src; void *dst; int size,flags; } Dma;
typedef struct {
    signed char flags,state,busy;
    Channel *in,*out;
    Block sent,received;
    Dma dma;
    int id,info[2],unit,total;
} Transfer;
extern char D_003c2748[],D_003c2768[],D_003c2790[],D_003c27c0[],D_003c27e8[],D_003c2810[];
extern int debug_printf(char *,...),sceSifDmaStat(int),sceSifSetDma(Dma *,int);
extern void sj_split_chunk(Block *,int,Block *,Block *),SyncDCache(void *,void *);
void DTR_ExecHndl(Transfer *t)
{
    Block a,unusedA,b,unusedB;
    int n;
    if(t->state!=1) return;
    if(t->busy==1 && sceSifDmaStat(t->id)<0) {
        t->in->methods->submit(t->in,0,&t->sent);
        t->sent.data=0;
        t->sent.bytes=0;
        t->out->methods->submit(t->out,1,&t->received);
        t->received.data=0;
        t->received.bytes=0;
        t->busy=0;
        t->total+=t->sent.bytes;
        if(t->sent.bytes) {
            debug_printf(D_003c2748);
            for(;;) {}
        }
    }
    if(t->busy) return;
    t->in->methods->acquire(t->in,1,0x7fffffff,&a);
    t->out->methods->acquire(t->out,0,0x7fffffff,&b);
    n=a.bytes<b.bytes ? a.bytes:b.bytes;
    n=n/t->unit*t->unit;
    sj_split_chunk(&a,n,&a,&unusedA);
    t->in->methods->release(t->in,1,&unusedA);
    sj_split_chunk(&b,n,&b,&unusedB);
    t->out->methods->release(t->out,0,&unusedB);
    if(n<=0) return;
    if(a.bytes&63) {
        debug_printf(D_003c2768);
        debug_printf(D_003c2790,a.data,b.data,a.bytes);
        for(;;) {}
    }
    if((unsigned)a.data&63) {
        debug_printf(D_003c27c0);
        debug_printf(D_003c2790,a.data,b.data,a.bytes);
        for(;;) {}
    }
    if((unsigned)b.data&63) {
        debug_printf(D_003c27e8);
        debug_printf(D_003c2790,a.data,b.data,a.bytes);
        for(;;) {}
    }
    SyncDCache(a.data,a.data+a.bytes-1);
    t->dma.src=(unsigned)a.data&0x0fffffff;
    t->dma.dst=b.data;
    t->dma.size=a.bytes;
    t->dma.flags=0;
    t->id=sceSifSetDma(&t->dma,1);
    if(!t->id) {
        debug_printf(D_003c2810);
        t->in->methods->release(t->in,1,&a);
        t->out->methods->release(t->out,0,&b);
    } else {
        t->sent=a;
        t->received=b;
        t->busy=1;
    }
}
