/* Provisional demultiplexer layout: positions in bits, callback offsets
   in bytes. The 0x1ba and 0x1b9 start codes delimit packs. */
typedef unsigned long long U64;
typedef struct {
    U64 bits;
    unsigned char *cursor,*start;
    unsigned count;
    U64 position;
    unsigned char *base,*end;
    int length;
} Stream;
typedef struct { int tag; char *first,*second; int length; U64 pts,dts; } Event;
typedef int (*Callback)(void *,Event *,void *);
typedef struct { U64 code,mask; Callback cb; void *user; } Entry;
typedef struct { int unknown[17]; Entry *entries; int count; } Table;
typedef struct { int unknown[16]; Table *table; } Owner;
typedef struct { U64 id,flags,pts,dts; int offset,length,start; } Packet;
typedef struct { U64 pack[3]; Packet p; } Header;
extern void mpeg_bits_init(Stream *,unsigned char *,unsigned char *,int);
extern int mpeg_bits_peek(Stream *,int);
extern char *mpeg_bits_get_address(Stream *,int);
extern void mpeg_demux_pack_header(Stream *,Header *);
extern int mpeg_demux_pes_packet(Table *,Stream *,Packet *);
int sceMpegDemuxPssRing(Owner *owner,unsigned char *start,int size,unsigned char *base,int length)
{
    Stream stream;
    Header header;
    Stream *s;
    Header *h=&header;
    Event e;
    Callback fallback=0;
    void *user=0;
    Table *table=owner->table;
    Entry *entries=table->entries;
    int done;
    int go=1;
    int i;
    mpeg_bits_init(&stream,start,base,length);
    s=&stream;
    done=0;
    for(i=0;!fallback && i<table->count;i++) {
        if(entries[i].code==0xbdff000000ULL) {
            fallback=entries[i].cb;
            user=entries[i].user;
        }
    }
    for(;;) {
        if(mpeg_bits_peek(s,32)==0x1ba)
            mpeg_demux_pack_header(s,h);
        while(mpeg_bits_peek(s,24)==1 && mpeg_bits_peek(s,32)!=0x1ba &&
              mpeg_bits_peek(s,32)!=0x1b9 && s->position<(size<<3) && go) {
            mpeg_demux_pes_packet(table,s,&h->p);
            if(s->position>(size<<3)) continue;
            for(i=0;i<table->count;i++) {
                if(entries[i].code==(h->p.id&entries[i].mask)) {
                    void *data;
                    Callback cb;
                    int startBit=h->p.start;
                    e.tag=6;
                    e.first=mpeg_bits_get_address(s,startBit);
                    e.second=mpeg_bits_get_address(s,h->p.offset);
                    e.pts=h->p.pts;
                    e.length=h->p.length;
                    e.dts=h->p.dts;
                    data=entries[i].user;
                    cb=entries[i].cb;
                    go=cb(owner,&e,data);
                    break;
                }
            }
            if(i==table->count && fallback) {
                int startBit=h->p.start;
                e.tag=6;
                e.first=mpeg_bits_get_address(s,startBit);
                e.second=mpeg_bits_get_address(s,h->p.offset);
                e.length=h->p.length;
                e.pts=h->p.pts;
                e.dts=h->p.dts;
                go=fallback(owner,&e,user);
            }
            if(go) done=s->position>>3;
        }
        if(s->position>(size<<3)||mpeg_bits_peek(s,32)!=0x1ba) break;
    }
    return done;
}

