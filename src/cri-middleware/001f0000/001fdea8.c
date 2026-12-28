/* SH3_RODATA 0x003c0f28 */
/* Inferred two-channel stream structure. Caller appears to limit channels
   to two and supplies space for the per-channel and sector buffers. */
typedef struct {
    char used,mode,flags,count;
    void *reader,*other,*writer,*input,*source,*output[2];
    char *data;
    int bytes,extra;
    short *base;
    int samples,stride,rate;
    short sectors,limit,position,volume[2];
    char field46[14];
    int a,b,c;
    short d,field62;
    int e;
    short f,g;
    char enabled,ready,field6e[4],h,field73[21];
    int i,field8c,field90;
    void *decoder;
    char j,field99[19];
} Stream;
extern Stream D_0036f0f0[];
extern char D_003c0f00[];
extern void cri_error_report(char *);
extern void *memset(void *,int,int);
extern void *sj_ring_create(void *,int,int);
extern void *adxsjd_create(void *,int,void **);
extern void *adxrna_create(void **,int);
extern void *LSC_Create(void *);
extern void ADXT_Destroy(Stream *);
Stream *ADXT_Create(int channels,char *buf,int size)
{
    int i,slot;
    Stream *s;
    /* Shared initialization order inferred from store scheduling. */
    volatile Stream *state;
    char *aligned=(char *)(((unsigned)buf+63)&~63);
    int remain=size-(aligned-buf);
    if(channels<0 || !buf || size<0){
        cri_error_report(D_003c0f00);
        return 0;
    }
    for(slot=0;slot<16;slot++) if(!D_0036f0f0[slot].used) break;
    if(slot==16) return 0;
    s=&D_0036f0f0[slot];
    memset(s,0,sizeof(*s));
    s->count=channels;
    s->extra=36;
    state=s;
    state->base=(short *)aligned;
    state->samples=8192;
    state->stride=8288;
    state->data=aligned+channels*16576;
    state->bytes=(remain-channels*16576-36)/2048*2048;
    state->source=0;
    s->input=sj_ring_create(aligned+channels*16576,(remain-channels*16576-36)/2048*2048,36);
    if(!s->input) goto fail;
    for(i=0;i<channels;i++){
        s->output[i]=sj_ring_create(s->base+s->stride*i,s->samples*2,(s->stride-s->samples)*2);
        if(!s->output[i]) goto fail;
    }
    s->reader=adxsjd_create(s->input,channels,s->output);
    if(!s->reader) goto fail;
    s->writer=adxrna_create(s->output,channels);
    if(!s->writer) goto fail;
    s->decoder=LSC_Create(s->input);
    if(!s->decoder){
fail:
        ADXT_Destroy(s);
        return 0;
    }
    s->rate=60;
    s->sectors=s->bytes/2048;
    s->limit=s->sectors*0.85;
    s->position=0;
    for(i=0;i<channels;i++) s->volume[i]=-128;
    state->a=0;
    state->used=1;
    state->enabled=1;
    state->b=0;
    state->c=0;
    state->d=0;
    state->e=0;
    state->f=0;
    state->g=0;
    state->ready=1;
    state->h=0;
    state->i=0;
    state->j=0;
    return s;

}
