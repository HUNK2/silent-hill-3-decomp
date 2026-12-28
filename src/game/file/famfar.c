/* file/famfar: 0x00171970 to 0x00172520. The grouping is well supported. */

#include "game/file/famfar.h"

struct S { int a; char *end; int c,d; };
/* The entries contain two leading string fields. */
typedef struct { const signed char *prefix,*suffix; } Entry;
typedef struct { const signed char *prefix,*suffix; int index,id; } Entry_171bc0;
typedef struct { int unknown; signed char *storage; int count,sorted; Entry_171bc0 entries[]; } Table;
/* Inferred option header. Assumes a readable 504-byte header or earlier
   form feed, decimal values fitting int and a valid -o option for the shift. */
typedef struct {
    const signed char *name;
    int bytes,order,stride,length;
    int unknown[2],offset,other;
    const signed char *header;
} Options;
typedef struct { const signed char *prefix,*suffix; int position,tag; } Entry_1720f0;
typedef struct {
    const signed char *name;
    int dataSize,unknown,alignment,cursor,fileCount,chunkSize,dataOffset,totalFiles;
    const signed char *data;
} Archive;
typedef struct { int name,position,unused,tag; } HeaderEntry;
typedef struct { int a,b,value,c; char data[]; } S_1722b0;
/* Filename lookup. The delimiter helper preserves local caller registers. Structure names provisional. */
typedef struct { int info[2], count, sorted; Entry_171bc0 entries[1]; } Table_1722f0;
/* The header and slot sizes appear to be 16 bytes each. */
typedef struct { unsigned size; unsigned char *next; unsigned count; } Header;

extern void debug_printf(const char *,...);
extern void *bsearch(const void *,const void *,unsigned,unsigned,int (*)(const void *,const void *));
extern void qsort(void *,int,int,int (*)(const void *,const void *));
extern int string_copy_get_length(signed char *,const signed char *);
extern int string_copy_limited(signed char *, const signed char *, int);
extern int string_find_char(signed char *, int);
static int famfar_is_name_delimiter(const signed char *p);
static int famfar_get_char_sort_key(int a);
static int famfar_compare_names(const void *a,const signed char *b);
static int famfar_compare_prefix(const void *a,const void *b);
static int famfar_compare_entries(const void *a,const void *b);
extern const signed char *famfar_find_suffix_string_none(Table *unused1,const signed char *unused2);
extern const signed char *famfar_find_prefix_string(Table *t,const signed char *key);
extern Entry_171bc0 *famfar_add_entry(void *table,const void *name);
extern const char famfar_location_format_text[];
extern const char famfar_source_file_name_text[];
extern const char famfar_header_offset_format_text[];

 struct S *famfar_init(struct S *p,int x) { p->a=x; p->end=(char *)p+x; p->c=0; p->d=0; return p; }

static int famfar_is_name_delimiter(const signed char *p)
{
    int c=*p;
    switch (c) {
    case '/':
    case '%':
    case '\0':
    case '\t':
    case '\r':
    case '\n':
    case '\f':
        return 1;
    default:
        return 0;
    }
}

static int famfar_get_char_sort_key(int a){if(a==12) goto space; if(a==10) goto space; if(a==13) goto space; if(a==9) goto space; if(a=='%') goto pct; if(a=='/') goto slash; return a; slash: a+=0x10000;goto done; pct:a+=0x20000;goto done; space:a=0; done:return a; }

static int famfar_compare_names(const void *a,const signed char *b){const signed char *p=a;int r,x,y;if(!p){return b==0?0:-1;}if(!b)return 1; if(p==b)return 0;do {x=famfar_get_char_sort_key(*p++);y=famfar_get_char_sort_key(*b++);if(x!=y){r=x-y;goto done;}r=0;}while(x);done:return r;}

static int famfar_compare_prefix(const void *a,const void *b)
{
    const signed char *const *s=a,*const *t=b;
    if (a==0) return b==0?0:-1;
    else if (b==0) return 1;
    else return famfar_compare_names(*s,*t);
}

static int famfar_compare_entries(const void *a,const void *b){const Entry *p=(const Entry *)a,*q=(const Entry *)b;int r;if(!p){return q==0?0:-1;}if(!q)return 1;r=famfar_compare_names(p->prefix,q->prefix);if(r!=0)return r;return famfar_compare_names(p->suffix,q->suffix);}

const signed char *famfar_find_suffix_string_none(Table *unused1,const signed char *unused2) { return 0; }

const signed char *famfar_find_prefix_string(Table *t,const signed char *key)
{
    Entry_171bc0 lookup;
    Entry_171bc0 *entries;
    int sorted;
    Entry_171bc0 *match;
    /* The comparison callback reads only the leading string field. */
    lookup.prefix=key;
    sorted=t->sorted;
    entries=t->entries;
    if (sorted>0) {
        match=bsearch(&lookup,entries,sorted,sizeof(Entry_171bc0),famfar_compare_prefix);
        if (match) return match->prefix;
    }
    {
        Entry_171bc0 *rest=entries+sorted;
        int count=t->count-sorted;
        int i,offset;
        i=0;
        if (i<count) {
            offset=0;
            do {
                if (famfar_compare_prefix(&lookup,(const char *)rest+offset)==0) return rest[i].prefix;
                ++i;
                offset+=sizeof(Entry_171bc0);
            } while (i<count);
        }
    }
    return 0;
}

Entry_171bc0 *famfar_add_entry(void *table,const void *name)
{
    signed char prefix[512];
    Table *t;
    int tail;
    const signed char *text;
    int cut;
    const signed char *a,*b;
    Entry_171bc0 *e;
    signed char *pool;
    signed char *buf;
    text=name;
    t=table;
    cut=string_copy_limited(prefix,text,511);
    tail=0;
    while (tail<cut && !famfar_is_name_delimiter(text+cut-tail-1)) ++tail;
    cut-=tail;
    text+=cut;
    prefix[cut]=0;
    buf=prefix;
    if ((a=famfar_find_suffix_string_none(t,text))!=0) tail=-1;
    if ((b=famfar_find_prefix_string(t,buf))!=0) cut=-1;
    e=t->entries;
    e+=t->count++;
    pool=t->storage;
    if (tail>=0) {
        pool-=tail+1;
        a=pool;
    }
    if (cut>=0) {
        pool-=cut+1;
        b=pool;
    }
    t->storage=pool;
    if (tail>=0) string_copy_get_length(pool+cut+1,text);
    if (cut>=0) string_copy_get_length(pool,buf);
    e->prefix=b;
    e->suffix=a;
    return e;
}

int famfar_read_header_options(void *unused,Options *out,const signed char *name,const signed char *header)
{
    const signed char *p;
    int state,blocks,order,value;

    int c;
    value=0;
    order=0;
    blocks=0;
    state=0;
    p=header;
    goto check_length;
parse:
    {
        c=*p++;
        if(c=='\f') {
            --p;
            goto done;
        }
        switch(state) {
        case 0:
            switch(c) {
            case ' ': case '\t': ++state; break;
            }
            break;
        case 1:
            switch(c) {
            case '-': ++state; break;
            case ' ': case '\t': break;
            default: state=0;
            }
            break;
        case 2:
            switch(c) {
            case 'b': state=10; break;
            case 'o': state=20; break;
            default:
                if(!(c>='a' && c<='z') && !(c>='A' && c<='Z')) {
                    state=0;
                    --p;
                }
            }
            break;
        case 10: case 20:
            switch(c) {
            case ' ': case '\t': break;
            default:
                if(c>='0' && c<='9') {
                    value=c-'0';
                    ++state;
                } else state=0;
            }
            break;
        case 11: case 21:
            switch(c) {
            case ' ': case '\t':
                state/=10;
                switch(state) {
                case 1:
                    if(value<1) value=1;
                    blocks=value;
                    break;
                case 2:
                    if(value<1) value=1;
                    if(value>3) value=3;
                    order=value;
                    break;
                }
                --p;
                state=0;
                break;
            default:
                if(c>='0' && c<='9') {
                    c-='0';
                    value*=10;
                    value+=c;
                }
                else {
                    --p;
                    state=0;
                }
            }
            break;
        }
    }
check_length:
    c=p-header;
    if((unsigned)c<504)
        goto parse;
done:
    c=p-header;
    out->bytes=blocks<<9;
    out->order=order;
    out->stride=64>>(order-1);
    out->length=c;
    out->offset=0;
    out->header=header;
    out->name=name;
    return c;

}

int famfar_add_archive_entries(void *registry,Archive *a)
{
    signed char buffer[512];
    const signed char *name;
    int alignment,cursor,size,base;
    const signed char *data,*header;
    int files,chunk;
    int i,position,n,offset;
    cursor=a->cursor;
    size=a->dataSize;
    alignment=a->alignment;
    base=a->dataOffset;
    data=a->data;
    name=a->name;
    while (data[cursor++]!=12) {}
    alignment-=1;
    cursor+=9;
    cursor+=alignment;
    cursor &= ~alignment;
    header=data+cursor;
    debug_printf(famfar_location_format_text,famfar_source_file_name_text,0x21d);
    debug_printf(famfar_header_offset_format_text,(int)((header-16)-data));
    base+=size;
    files=*(const int *)(header-8);
    chunk=*(const int *)(header-4);
    a->fileCount=files;
    a->chunkSize=chunk;
    i=0;
    if (i<files) {
        offset=0;
        do {
            const HeaderEntry *item=(const HeaderEntry *)(header+offset);
            int tag;
            const signed char *leaf;
            Entry_1720f0 *entry;
            n=0;
            position=item->position;
            tag=item->tag;
            leaf=data+item->name;
            n+=string_copy_get_length(buffer,name);
            buffer[n]=37;
            string_copy_get_length(buffer+(n+1),leaf);
            entry=(Entry_1720f0 *)famfar_add_entry(registry,buffer);
            entry->position=position+(position<0?0:base);
            entry->tag=tag;
            ++i;
            offset+=sizeof(HeaderEntry);
        } while (i<files);
    }
    a->totalFiles+=files;
    a->dataOffset=base+chunk;
    a->cursor=0;
    return chunk;
}

int famfar_sort_entries(S_1722b0 *p) {
    int v=p->value; qsort(p->data,v,16,famfar_compare_entries); return v; }

int famfar_lookup_path(Table_1722f0 *table, signed char *src, signed char *dst, int size, int *index, int *id)
{
    extern Entry_171bc0 *bsearch(Entry_171bc0 *, Entry_171bc0 *, int, int, int (*)(const void *,const void *));
    Entry_171bc0 key;
    signed char *out = dst;
    Entry_171bc0 *base, *found, *entries;
    int left, ix, result, value, trailing, n, i;
    n = string_copy_limited(dst, src, size - 1);
    for (trailing = 0; trailing < n && !famfar_is_name_delimiter(dst + n - trailing - 1); ++trailing) {}
    n -= trailing;
    dst[n] = 0;
    dst = src + n;
    key.prefix = out;
    key.suffix = dst;
    entries = table->entries;
    base = entries + table->sorted;
    left = table->count - table->sorted;
    if (table->sorted > 0) found = bsearch(&key, entries, table->sorted, sizeof(Entry_171bc0), famfar_compare_entries);
    else found = 0;
    if (!found) {
        for (i = 0; i < left; ++i) {
            if (!famfar_compare_entries(&key, &base[i])) {
                found = &base[i];
                break;
            }
        }
    }
    if (!found) {
        out[string_copy_limited(out, src, size - 1)] = 0;
        result = -1;
        ix = result;
        value = result;
    } else {
        ix = found->index;
        value = found->id;
        result = string_find_char(src, '%');
        if (result < 0) {
            dst[string_copy_limited(dst, src, size - 1)] = 0;
            result = 0;
        } else {
            if (ix < 0) {
                for (trailing = 0; trailing < result && !famfar_is_name_delimiter(out + result - trailing - 1); ++trailing) {}
                result -= trailing;
                result += string_copy_limited(out + result, dst, size - result);
            }
            out[result] = 0;
        }
    }
    if (index) *index = ix;
    if (id) *id = value;
    return result;
}

int famfar_get_usage(Header *hdr, int mode, int unused, unsigned *value)
{
    int result = 0;
    switch (mode) {
    case 0: *value = hdr->size - 16; break;
    case 1: *value = (unsigned)hdr + hdr->size - (unsigned)hdr->next; break;
    case 2: *value = hdr->count << 4; break;
    case 3: *value = hdr->count; break;
    default: result = -1;
    }
    return result;
}
