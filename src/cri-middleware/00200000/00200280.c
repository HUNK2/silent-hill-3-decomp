/* Stream resynchronization. Callback names, metadata and units inferred. */
typedef struct { char *data; int bytes,other[2]; } Chunk;
typedef struct Port Port;
typedef struct {
    void (*other[6])(void);
    void (*get)(Port *,int,int,Chunk *);
    void (*unget)(Port *,int,Chunk *);
    void (*put)(Port *,int,Chunk *);
} Ops;
struct Port { Ops *ops; };
typedef struct {
    int flags;
    void *reader;
    int other[3];
    Port *source;
    char field18[48];
    int mode;
    char field4c[76];
    char active;
    char field99[11];
    int position;
} Stream;
extern int adx_read_end_code(char *,int,short *), adx_find_sync_word(char *,int,short *);
extern void sj_split_chunk(Chunk *,int,Chunk *,Chunk *);
extern int adxsjd_get_decoded_samples(void *),adxsjd_get_status(void *),adxsjd_get_total_samples(void *);
extern void adxsjd_stop(void *),adxsjd_start(void *),adxsjd_exec_handle(void *);
extern void adxsjd_set_max_decode_samples(void *,int),adxsjd_set_trap_num_samples(void *,int),adxsjd_set_trap_bytes(void *,int),adxsjd_set_trap_count(void *,int);
void adxt_trap_next_header(Stream *s)
{
    void *reader=s->reader;
    Port *port=s->source;
    Chunk first,rest,second,tail;
    short skip,skip2;
    int offset,offset2,rc,rc2;
    if(!s->active) return;
    skip2=0;
    port->ops->get(port,1,0x7fffffff,&first);
    port->ops->get(port,1,0x7fffffff,&second);
    if(adx_read_end_code(first.data,first.bytes,&skip)){
        s->active=0;
        port->ops->unget(port,1,&second);
        port->ops->unget(port,1,&first);
        return;
    }
    offset=skip;
    rc=adx_find_sync_word(first.data+offset,first.bytes-offset,&skip);
    rc2=-1;
    if(rc) rc2=adx_find_sync_word(second.data,second.bytes,&skip2);
    offset+=skip;
    offset2=skip2;
    if(rc && rc2){
        port->ops->unget(port,1,&second);
        port->ops->unget(port,1,&first);
        s->active=0;
        return;
    }
    if(!rc){
        port->ops->unget(port,1,&second);
        sj_split_chunk(&first,offset,&first,&rest);
        port->ops->put(port,0,&first);
        port->ops->unget(port,1,&rest);
    }else{
        port->ops->put(port,0,&first);
        sj_split_chunk(&second,offset2,&second,&tail);
        port->ops->put(port,0,&second);
        port->ops->unget(port,1,&tail);
    }
    s->position+=adxsjd_get_decoded_samples(reader);
    adxsjd_stop(reader);
    adxsjd_start(reader);
    adxsjd_exec_handle(reader);
    if(adxsjd_get_status(reader)!=2){
        s->active=0;
        return;
    }
    adxsjd_set_max_decode_samples(reader,s->mode);
    adxsjd_set_trap_num_samples(reader,adxsjd_get_total_samples(reader));
    adxsjd_set_trap_bytes(reader,0);
    adxsjd_set_trap_count(reader,0);
}
