/* Inferred producer/consumer stream. The block header is a 16-bit
   big-endian marker stored at an aligned address. State names provisional. */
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
    signed char flags,state,mode,draining;
    void *decoder;
    Channel *input,*output;
    int field;
    Block block;
    int work[6],limit,extra,trigger,cursor,field2;
    void (*callback)(void *);
    void *arg;
} Stream;
extern int adxb_get_format(void *), adxsjd_get_total_samples(Stream *), adxsjd_get_block_samples(Stream *);
extern void adxb_set_input(void *,void *,int),adxb_start_decode(void *);
void adxsjd_start_decode(Stream *s)
{
    void *decoder=s->decoder;
    Channel *in=s->input;
    int need;
    if (s->trigger>=0 && s->cursor>=s->trigger && s->callback)
        s->callback(s->arg);
    if (s->draining==1 && !in->methods->available(in,1)) {
        s->state=3;
        return;
    }
    in->methods->acquire(in,1,0x7fffffff,&s->block);
    if ((!adxb_get_format(decoder) && s->block.bytes>=2 &&
         (unsigned short)((*(unsigned short *)s->block.data<<8)|s->block.data[1])==0x8001) ||
        adxsjd_get_total_samples(s)<=s->limit) {
        s->state=3;
        in->methods->release(in,1,&s->block);
        return;
    }
    need=adxsjd_get_block_samples(s);
    if (s->output->methods->available(s->output,0)/2 < need) {
        in->methods->release(in,1,&s->block);
        return;
    }
    if (adxb_get_format(decoder)==10) in->methods->release(in,1,&s->block);
    if (adxb_get_format(decoder)==11) in->methods->release(in,1,&s->block);
    adxb_set_input(decoder,s->block.data,s->block.bytes);
    adxb_start_decode(decoder);
}
