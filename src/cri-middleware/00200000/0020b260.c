/* Session allocation for one or two channels. The caller must supply
   a first channel even when no acquisition loop runs. Slot and request
   field names are provisional. */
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
typedef struct {
    char state;
    Channel *a,*b;
    void *pair;
    Block storage;
} Slot;
typedef struct {
    signed char busy;
    int count;
    Slot *slots[2];
    void *transfers[2];
    Channel *inputs[2];
    int handle;
    char state,flags,channels,limit;
    int work[2],first,second,read[2],write[2];
    char option,enabled,finished,pending;
    int position,capacity,chunk;
} Session;
extern Session D_00380d40[16];
extern Slot *ps2rna_alloc_psj(void);
extern void ps2rna_free_psj(Slot *);
extern void *memset(void *,int,unsigned);
extern int debug_printf(char *,...),dtx_call_server(int,int *,int,int *,int);
extern char D_003c39f8[],D_003c3a20[],D_003c3a48[];
extern void *dtr_create(Channel *,Channel *);
extern void dtr_destroy(void *);
Session *ps2rna_create(Channel **sources,int count)
{
    Session *s;
    int i;
    int request[4],reply;
    for(i=0;i<16;i++) {
        s=&D_00380d40[i];
        if(!s->busy) break;
    }
    if(i==16) return 0;
    memset(s,0,sizeof(*s));
    s->count=count;
    for(i=0;i<count;i++) {
        s->slots[i]=ps2rna_alloc_psj();
        if(!s->slots[i]) {
            int j;
            debug_printf(D_003c39f8);
            for(j=0;j<count;j++) if(s->slots[j]) ps2rna_free_psj(s->slots[j]);
            return 0;
        }
    }
    request[0]=count;
    request[1]=0;
    for(i=0;i<count;i++) request[i+2]=(int)s->slots[i]->a;
    s->handle=dtx_call_server(8,request,4,&reply,1);
    if(!s->handle) {
        debug_printf(D_003c3a20);
        return 0;
    }
    for(i=0;i<count;i++) {
        s->transfers[i]=dtr_create(sources[i],s->slots[i]->b);
        if(!s->transfers[i]) {
            int j;
            debug_printf(D_003c3a48);
            for(j=0;j<count;j++) {
                if(s->transfers[j]) dtr_destroy(s->transfers[j]);
                if(s->handle) {
                    request[0]=s->handle;
                    dtx_call_server(9,request,1,0,0);
                }
                if(s->slots[j]) ps2rna_free_psj(s->slots[j]);
            }
            return 0;
        }
    }
    for(i=0;i<count;i++) s->inputs[i]=sources[i];
    s->state=0;
    s->flags=0;
    s->channels=count;
    s->limit=count;
    s->first=0;
    s->second=0;
    s->pending=0;
    s->finished=0;
    for(i=0;i<count;i++) {
        s->read[i]=0;
        s->write[i]=0;
    }
    s->option=0;
    s->enabled=1;
    s->position=0;
    s->capacity=sources[0]->methods->available(sources[0],1)+
                sources[0]->methods->available(sources[0],0);
    s->chunk=0x4000;
    s->busy=1;
    return s;
}
