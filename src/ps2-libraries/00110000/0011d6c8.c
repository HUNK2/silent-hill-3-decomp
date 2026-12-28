/* SH3_RODATA 0x003bbf80 */
/* Inferred MPEG PES header reader. Position and packet offsets are
   in bits. The payload length and skip counts are in bytes. */
typedef unsigned long long U64;
typedef struct { U64 bits; unsigned base,cursor,state; U64 position; } Stream;
typedef struct {
    U64 id;
    unsigned size,scramble;
    U64 pts,dts;
    unsigned offset,length,start;
} Packet;
extern unsigned mpeg_bits_read(Stream *,int);
extern void mpeg_bits_read_bit(Stream *);
extern void mpeg_bits_skip_bytes(Stream *,int);
extern void mpeg_report_error(void *,char *);
extern char D_003bbf90[];
int mpeg_demux_pes_packet(void *ctx,Stream *s,Packet *p)
{
    p->start=s->position;
    {
        unsigned char widths[16]={0,16,8,24,8,24,16,32,24,40,32,48,32,48,40,56};
        mpeg_bits_read(s,24);
        p->id=(U64)mpeg_bits_read(s,8)<<32;
        p->size=mpeg_bits_read(s,16);
        p->pts=p->dts=-1;
        if(p->id!=0xbc00000000ULL && p->id!=0xbe00000000ULL &&
           p->id!=0xbf00000000ULL && p->id!=0xf000000000ULL &&
           p->id!=0xf100000000ULL && p->id!=0xff00000000ULL &&
           p->id!=0xf200000000ULL && p->id!=0xf800000000ULL) {
            unsigned timeFlags,escr,options,extension,length,remain;
            int pos;
            mpeg_bits_read(s,2);
            p->scramble=mpeg_bits_read(s,2);
            mpeg_bits_read(s,4);
            timeFlags=mpeg_bits_read(s,2);
            escr=mpeg_bits_read(s,1);
            options=mpeg_bits_read(s,4);
            extension=mpeg_bits_read(s,1);
            length=mpeg_bits_read(s,8);
            pos=s->position;
            if(timeFlags&2) {
                unsigned hi,mid,lo;
                mpeg_bits_read(s,4);
                hi=mpeg_bits_read(s,3);
                mpeg_bits_read_bit(s);
                mid=mpeg_bits_read(s,15);
                mpeg_bits_read_bit(s);
                lo=mpeg_bits_read(s,15);
                mpeg_bits_read_bit(s);
                p->pts=((U64)((hi>>2)&1)<<32)|((hi<<30)|(mid<<15)|lo);
            }
            if(timeFlags==3) {
                unsigned hi,mid,lo;
                mpeg_bits_read(s,4);
                hi=mpeg_bits_read(s,3);
                mpeg_bits_read_bit(s);
                mid=mpeg_bits_read(s,15);
                mpeg_bits_read_bit(s);
                lo=mpeg_bits_read(s,15);
                mpeg_bits_read_bit(s);
                p->dts=((U64)((hi>>2)&1)<<32)|((hi<<30)|(mid<<15)|lo);
            }
            if(escr==1) mpeg_bits_read(s,48);
            if(options) mpeg_bits_read(s,widths[options]);
            if(extension==1) {
                unsigned privateData,pack,sequence,buffer,ext;
                privateData=mpeg_bits_read(s,1);
                pack=mpeg_bits_read(s,1);
                sequence=mpeg_bits_read(s,1);
                buffer=mpeg_bits_read(s,1);
                mpeg_bits_read(s,3);
                ext=mpeg_bits_read(s,1);
                if(privateData==1) {
                    mpeg_bits_read(s,48);
                    mpeg_bits_read(s,48);
                    mpeg_bits_read(s,32);
                }
                if(pack==1) {
                    mpeg_report_error(ctx,D_003bbf90);
                    return 0;
                }
                if(sequence==1) mpeg_bits_read(s,16);
                if(buffer==1) mpeg_bits_read(s,16);
                if(ext==1) {
                    unsigned i,count;
                    mpeg_bits_read_bit(s);
                    count=mpeg_bits_read(s,7);
                    for(i=0;i<count;i++) mpeg_bits_read(s,8);
                }
            }
            remain=length-((s->position-pos)>>3);
            if(remain) mpeg_bits_skip_bytes(s,remain);
            remain=p->size-length-3;
            p->length=remain;
            p->offset=s->position;
            if(p->id==0xbd00000000ULL) {
                p->id|=mpeg_bits_read(s,32);
                remain-=4;
            }
            if(remain) mpeg_bits_skip_bytes(s,remain);
        } else if(p->id==0xbc00000000ULL || p->id==0xbf00000000ULL ||
                  p->id==0xf000000000ULL || p->id==0xf100000000ULL ||
                  p->id==0xff00000000ULL || p->id==0xf200000000ULL ||
                  p->id==0xf800000000ULL) {
            unsigned remain=p->size;
            if(p->id==0xbf00000000ULL) {
                p->id|=mpeg_bits_read(s,32);
                remain-=4;
            }
            if(remain) mpeg_bits_skip_bytes(s,remain);
        } else if(p->id==0xbe00000000ULL) {
            if(p->size) mpeg_bits_skip_bytes(s,p->size);
        }
    }
    return 1;
}
