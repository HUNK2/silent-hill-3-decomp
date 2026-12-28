/* Inferred scatter/gather stream output. Assumes valid vectors spanning the
   residual count, size bounded by INT_MAX and conventional buffer flags. */
typedef struct {
    char *cursor;
    int read_space, write_space;
    short flags,number;
    char *base;
    int capacity,line_space;
    void *cookie;
    int (*read)(void *,char *,int);
    int (*write)(void *,const char *,int);
} Stream;
typedef struct { const char *base; unsigned length; } Part;
typedef struct { Part *parts; int count; unsigned residual; } Output;
extern int FUN_00115628(Stream *), FUN_0010e9e8(Stream *);
extern void *FUN_00110560(void *,const void *,unsigned);
extern char *FUN_00110338(const void *,int,unsigned);
int FUN_0010f268(Stream *s,Output *out)
{
    int w;
    unsigned len;
    const char *p;
    Part *v;
    if(!(len=out->residual)) return 0;
    if((!(s->flags&8) || !s->base) && FUN_00115628(s)) return -1;
    v=out->parts;
    len=0;
    if(s->flags&2) {
        do {
            while(!len) {
                p=v->base;
                len=v->length;
                ++v;
            }
            w=s->write(s->cookie,p,len<1024?len:1024);
            if(w<=0) goto error;
            p+=w;
            len-=w;
        } while((out->residual-=w)!=0);
    } else if(!(s->flags&1)) {
        do {
            while(!len) {
                p=v->base;
                len=v->length;
                ++v;
            }
            w=s->write_space;
            if(s->flags&0x200) {
                if(len<(unsigned)w) w=len;
                FUN_00110560(s->cursor,p,w);
                s->write_space-=w;
                s->cursor+=w;
                w=len;
            } else if(s->cursor>s->base && (unsigned)w<len) {
                FUN_00110560(s->cursor,p,w);
                s->cursor+=w;
                if(FUN_0010e9e8(s)) goto error;
            } else if(len>=(unsigned)(w=s->capacity)) {
                w=s->write(s->cookie,p,w);
                if(w<=0) goto error;
            } else {
                w=len;
                FUN_00110560(s->cursor,p,w);
                s->write_space-=w;
                s->cursor+=w;
            }
            p+=w;
            len-=w;
        } while((out->residual-=w)!=0);
    } else {
        int have_line=0,upto;
        unsigned distance;
        const char *newline;
        do {
            if(!len) {
                have_line=0;
                do {
                    p=v->base;
                    len=v->length;
                    ++v;
                } while(!len);
            }
            if(!have_line) {
                newline=FUN_00110338(p,10,len);
                distance=newline ? newline-p+1 : len+1;
                have_line=1;
            }
            upto=len<distance?len:distance;
            w=s->write_space+s->capacity;
            if(s->cursor>s->base && w<upto){
                FUN_00110560(s->cursor,p,w);
                s->cursor+=w;
                if(FUN_0010e9e8(s)) goto error;
            } else if(upto>=(w=s->capacity)) {
                w=s->write(s->cookie,p,w);
                if(w<=0) goto error;
            } else {
                w=upto;
                FUN_00110560(s->cursor,p,w);
                s->write_space-=w;
                s->cursor+=w;
            }
            distance-=w;
            if(!distance){
                if(FUN_0010e9e8(s)) goto error;
                have_line=0;
            }
            p+=w;
            len-=w;
        } while((out->residual-=w)!=0);
    }
    return 0;
error:
    s->flags|=0x40;
    return -1;
}
