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
extern int FUN_001fbc98(int), FUN_001fcb20(int);
extern void FUN_001f65f8(void), FUN_001f6638(void);
extern void FUN_0020d2d8(Block *,unsigned,Block *,Block *);
extern void *FUN_00110668(void *,int,unsigned);
extern void FUN_001fbc50(int,int), FUN_001fbc68(int,int), FUN_0020b740(int,int);

void FUN_00200af0(Stream *s)
{
    Block blocks[2], rest[2];
    int i, count, maximum;
    unsigned samples;
    D_00378218 = FUN_001fbc98(s->device);
    count = FUN_001fcb20(s->source);
    FUN_001f65f8();
    samples = s->limit;
    for (i=0; i<count; ++i) {
        Channel *ch = s->channels[i];
        ch->methods->acquire(ch,0,samples*2,&blocks[i]);
        if (blocks[i].bytes/2 < samples)
            samples = blocks[i].bytes/2;
    }
    for (i=0; i<count; ++i) {
        FUN_0020d2d8(&blocks[i],samples*2,&blocks[i],&rest[i]);
        FUN_00110668(blocks[i].data,0,blocks[i].bytes);
        s->channels[i]->methods->submit(s->channels[i],1,&blocks[i]);
        s->channels[i]->methods->release(s->channels[i],0,&rest[i]);
    }
    s->cursor += samples;
    FUN_001f6638();
    maximum = 0;
    for (i=0; i<count; ++i) {
        Channel *ch = s->channels[i];
        int available = ch->methods->available(ch,1)/2;
        if (available >= maximum) maximum = available;
    }
    if ((int)(maximum + FUN_001fbc98(s->device) - s->cursor) <= 0) {
        FUN_001fbc50(s->device,0);
        FUN_001fbc68(s->device,0);
        FUN_0020b740(s->device,1);
        s->state=5;
    }
}
