/* Asynchronous sector reader. Channel operations and states inferred.
   Each sector is 2048 bytes. Byte limits and retry semantics provisional. */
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
    signed char active,state,pending,retries;
    Channel *out;
    void *source;
    int other[2],bytes,amount,threshold,sectors;
    Block block;
    int maximum,end,cursor;
    void (*notify)(void *);
    void *user;
    int capacity;
    signed char pause;
} Reader;
extern int D_00377680;
extern int cvFsGetStat(void *), adxstm_tell(Reader *);
extern int cvFsReqRd(void *,int,void *);
extern void adxstm_count_no_output_error(void);
extern void sj_split_chunk(Block *,int,Block *,Block *);
void adxstm_read_step(Reader *r)
{
    Channel *out=r->out;
    Block used,rest;
    if(r->pending==1) {
        int status=cvFsGetStat(r->source);
        if(status==1) {
            int size=r->sectors*2048;
            int current,end;
            sj_split_chunk(&r->block,size,&used,&rest);
            out->methods->submit(out,1,&used);
            out->methods->release(out,0,&rest);
            if(adxstm_tell(r)==r->end && r->notify) r->notify(r->user);
            r->cursor+=size;
            r->pending=0;
            current=adxstm_tell(r);
            end=r->bytes/2048+(r->bytes%2048>0);
            if(current>=end) r->state=3;
            r->retries=0;
        } else if(status==3) {
            out->methods->release(out,0,&r->block);
            if(D_00377680>=0) {
                if(r->retries>=D_00377680) r->state=4;
                else r->retries++;
            }
            r->pending=0;
        }
    } else if(!r->pending && !r->pause) {
        int fit,left,count;
        Block *b;
        if(!out || !out->methods) {
            adxstm_count_no_output_error();
            return;
        }
        if(r->capacity-out->methods->available(out,0)>=r->threshold) return;
        b=&r->block;
        out->methods->acquire(out,0,r->amount,b);
        fit=r->block.bytes/2048;
        left=r->end;
        left-=adxstm_tell(r);
        if(fit<left) left=fit;
        count=r->maximum;
        if(left<count) count=left;
        r->sectors=cvFsReqRd(r->source,count,b->data);
        if(r->sectors<=0) {
            out->methods->release(out,0,b);
            if(cvFsGetStat(r->source)==3 && D_00377680>=0) {
                if(r->retries>=D_00377680) r->state=4;
                else r->retries++;
            }
        } else r->pending=1;
    }
}
