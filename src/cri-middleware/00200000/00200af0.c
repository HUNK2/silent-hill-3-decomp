/* Stream interface and fields inferred. The caller supplies at most two
   channels. Sizes are in bytes, while the cursor counts 16-bit samples. */
typedef struct { void *data; unsigned bytes; } Block;
typedef struct Channel Channel;
typedef struct {
    void (*reserved[6])(void);
    void (*acquire)(Channel *,int,unsigned,Block *);
    void (*release)(Channel *,int,Block *);
    void (*submit)(Channel *,int,Block *);
    unsigned (*available)(Channel *,int);
} Methods;
struct Channel { Methods *methods; };
typedef struct {
    unsigned char enabled,state;
    int source,info,device,other[2];
    Channel *channels[2];
    int fields[10];
    unsigned limit;
    int counters[23];
    unsigned cursor;
} Stream;
extern int D_00378218;
extern int adxrna_get_num_data(int), adxsjd_get_num_channels(int);
extern void cri_lock_enter(void), cri_lock_leave(void);
extern void sj_split_chunk(Block *,unsigned,Block *,Block *);
extern void *memset(void *,int,unsigned);
extern void adxrna_set_transfer_switch(int,int), adxrna_set_play_switch(int,int), ps2rna_set_stop_flag(int,int);

void adxt_stat_decend(Stream *s)
{
    Block blocks[2], rest[2];
    int i, count, maximum;
    unsigned samples;
    D_00378218 = adxrna_get_num_data(s->device);
    count = adxsjd_get_num_channels(s->source);
    cri_lock_enter();
    samples = s->limit;
    for (i=0; i<count; ++i) {
        Channel *ch = s->channels[i];
        ch->methods->acquire(ch,0,samples*2,&blocks[i]);
        if (blocks[i].bytes/2 < samples)
            samples = blocks[i].bytes/2;
    }
    for (i=0; i<count; ++i) {
        sj_split_chunk(&blocks[i],samples*2,&blocks[i],&rest[i]);
        memset(blocks[i].data,0,blocks[i].bytes);
        s->channels[i]->methods->submit(s->channels[i],1,&blocks[i]);
        s->channels[i]->methods->release(s->channels[i],0,&rest[i]);
    }
    s->cursor += samples;
    cri_lock_leave();
    maximum = 0;
    for (i=0; i<count; ++i) {
        Channel *ch = s->channels[i];
        int available = ch->methods->available(ch,1)/2;
        if (available >= maximum) maximum = available;
    }
    if ((int)(maximum + adxrna_get_num_data(s->device) - s->cursor) <= 0) {
        adxrna_set_transfer_switch(s->device,0);
        adxrna_set_play_switch(s->device,0);
        ps2rna_set_stop_flag(s->device,1);
        s->state=5;
    }
}
