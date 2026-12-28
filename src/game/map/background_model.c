/* map/background_model: 0x001abb30 to 0x001aeaa0. The grouping is well supported. */

#include "basic.h"
#include "game/map/background_model.h"
#include "game/effect/room_screen_effects.h"
#include "game/effect/screen_filter.h"
#include "game/graphics/room_draw_programs.h"
#include "game/graphics/vram_setup.h"
#include "game/map/map_draw_records.h"
#include "game/map/map_part_flags.h"
#include "game/map/map_part_transform.h"
#include "game/map/map_vu_program.h"
#include "game/memory/work_buffers.h"
#include "game/texture/background_texture.h"
#include "game/texture/texture_upload.h"

typedef struct Entry Entry;
typedef union Packet Packet;
typedef struct Strip Strip;

struct Entry {
    int map_data;
    char reserved04[0x3c];
    int global_packets[8];
    int local_packets[16];
    int global_packet_quadwords[8];
    int local_packet_quadwords[16];
    unsigned char pad100[96];
    void *global_material_lists[8][16];
    void *local_material_lists[16][16];
    unsigned char transparent_list[4];
    void *nodes;
    char reserved768[0xc];
    int local_texture_table;
    short stream_marker;
    char reserved77a[0xb6];
};
/* DMA chain fields inferred from the GS and VIF packet formats. */

typedef union { unsigned words[4]; u64 halves[2]; } Quad;
#define REF(n, size, data, vif) do { \
    out[n].words[0] = 0x30000000 | (size); \
    out[n].words[1] = (unsigned)(data) & 0x7fffffff; \
    out[n].words[2] = 0; \
    out[n].words[3] = 0; \
    if ((n) <= 5) out[n].words[2] = 0x01000101; \
    out[n].words[3] = (vif); \
} while (0)
typedef struct {
    float unused[2], x, y;
} Input;
typedef struct {
    char fields[0x70];
    float x, y, rate, inverse;
} Output;
/* Inferred DMA/VIF and GIF setup. Static scale helper is the verified
 * earlier leaf, which preserves the incoming arguments. */
union Packet {
    unsigned int words[4];
    unsigned long long halves[2];
};
typedef struct { int data[4]; short id,a,b,mode; } Part;
typedef struct { int data[4],type,other[3]; float values[4]; } Batch;
/* Inferred VIF strip batching. Each full batch retains the last two
 * vertices. Counts from 001b3c20 must allow a positive stride. */
typedef union { unsigned w[4]; __int128 q; } Packet_1ac630;
struct Strip {
    int f00;
    int offset;
    int f08;
    int f0c;
    int count;
    int f14;
    int f18;
};
#define BEGIN_BATCH() do { \
    out[0].w[0]=0x10000003; \
    out[0].w[1]=0; \
    out[0].w[2]=0; \
    out[0].w[3]=0; \
    out[0].w[2]=0x01000101; \
    out[0].w[3]=0x6c038000; \
} while(0)
#define TRANSFORM_REF() do { \
    out[4].w[0]=0x30000003; \
    out[4].w[1]=(unsigned)background_material_get_vu_data(background_current_material)&0x7fffffff; \
    out[4].w[2]=0; \
    out[4].w[3]=0; \
    out[4].w[3]=0x6c038003; \
} while(0)
typedef struct { int unused,offset,data[2],count,fields[3],next,other; } Strip_1aca40;
typedef struct { int unused,offset,data[2],count,fields[3],other; } Strip_1acfc0;
typedef struct {
    char pad0[0x10];
    unsigned char type;
    char pad11[3];
    int f14;
    int f18;
} Src;
/* Inferred VIF strip batching with two vertices of overlap.
 * The original integer remainder includes a divide-by-zero break.
 * The batch size must remain above two after tail adjustment. */
typedef union { unsigned w[4]; unsigned short h[8]; unsigned char b[16]; __int128 q; } Packet_1ad5e0;
typedef struct Node {
    struct Node *next;
    int part_kind;
    int part_id;
    char padC[0x304];
    char *original_matrix;
} Node;
typedef struct Entry_1ad8d0 {
    int nextOff;
    int dataOff;
    int pad8;
    int padC;
    int f10;
    int f14;
} Entry_1ad8d0;
typedef struct {
    char pad0[0x764];
    Node *nodes;
    char pad768[0x8];
    Entry_1ad8d0 *root_record;
} Obj;
typedef struct {
    char pad0[0x14];
    int f14;
    int f18;
} Param;
typedef struct {
    char pad0[0x764];
    int nodes;
} Obj_1ad9d0;
struct Node14 {
    int f00;
    int f04;
    int f08;
    char pad0c[0x4];
    union {
        signed char byte;
        int word;
    } f10;
    char pad14[2];
    short f16;
    short f18;
};
struct Obj1A {
    char pad0[0x8];
    struct Node14 *transparent_parts;
    char pad0c[0xc];
    int transparent_group_count;
    char pad1c[0x744];
    void *transparent_list;
};
struct Rec {
    int f00;
    int f04;
    int f08;
    int f0c;
};
typedef union {
    __int128 quad;
    struct {
        volatile unsigned char a, b, c, d;
        unsigned char pad[8];
        int offset;
    } fields;
} Key;
typedef struct {
    unsigned char header[0x7c0];
    int global_textures[8];
    unsigned char tail[0x50];
} Entry_1ae590;

extern void debug_printf(const char *, ...);
extern int memset(int, int, int);
extern int sceVu0CopyVector(int, int);
extern Entry *background_free_slot(int idx);
static void background_set_ramp_fixed(const float *a,float *b);
static void background_set_ramp_range(const float *a,float *b,float high,float low);
extern void background_set_bump_params(const Input *in, Output *out);
extern Packet_1ac630 *background_write_strip(void *ctx,Strip *s,Packet_1ac630 *out);
extern Packet_1ac630 *background_write_strip_colored(void *ctx,Strip_1aca40 *s,Packet_1ac630 *out);
extern Packet_1ac630 *background_write_strip_bump(void *ctx,Strip_1acfc0 *s,Packet_1ac630 *out);
extern Packet_1ad5e0 *background_transparent_write_strip(Strip *strip,void *link,Packet_1ad5e0 *params,Packet_1ad5e0 *start);
extern Node *background_node_create(Node *);
extern void *background_node_find_packet(void *, int);
extern void background_node_free_list(void *);
extern void background_material_free_list(void *);
extern void *background_transparent_record_create(int, int, char *);
extern int map_vu_select_strip_layout(Part *, Batch *);
extern void *texture_free(void *);
extern void *texture_get_register_entry(void *,int,int);
extern unsigned texture_get_texture_function(void *, int);
extern Quad background_highlight_registers[];
extern u64 background_highlight_clamp;
extern u64 background_highlight_clamp_register;
extern u64 background_highlight_tex0;
extern Quad background_subtractive_registers[];
extern Quad background_source_boost_registers[];
extern Quad background_reverse_blend_registers[];
extern char background_moving_part_id_text[];
extern char background_transparent_part_text[];
extern Key background_transparent_key_template;
extern int background_previous_matrix_kind;
extern unsigned char background_third_texture_entry_is_set;
extern unsigned char background_strip_is_blended;
extern unsigned char background_strip_uses_bump_map;
extern unsigned char background_strip_uses_bump_map;
extern Packet background_material_call_tag;
extern Entry background_slots_alt[];
extern unsigned char background_slot_nodes[];
extern void *background_slot_nodes_alt;
extern volatile unsigned int background_matrix_call_packet;
extern void *background_current_material;

#pragma divbyzerocheck on
Packet_1ac630 *background_write_strip_colored(void *ctx,Strip_1aca40 *s,Packet_1ac630 *out)
{
    int remaining=s->count;
    int limit;
    char *source=(char *)s+s->offset;
    char *extra;
    int step,skip,words,vertices;
    int params;
    Packet_1ac630 info,end,ref,ref2,headers[4];
#define header headers[0]
#define tail headers[1]
    unsigned tag,unpack,tag2,unpack2;
    step=0;
    limit=map_vu_get_strip_limit();
    params=map_vu_get_strip_output_start();
    extra=(char *)s+s->other;
    if(remaining%(limit-1)<3)limit-=2;
    switch(limit%4){
    case 0: limit-=2; break;
    case 1: limit-=3; break;
    case 2: break;
    case 3: limit--; break;
    }
    vertices=words=limit*2;
    words=limit/4+1;
    info.w[3]=0;
    info.w[2]=limit;
    info.w[1]=map_vu_get_strip_output_second();
    info.w[0]=params;
    end.w[0]=0x10000000;
    end.w[1]=0;
    end.w[2]=0;
    end.w[3]=0;
    end.w[3]=0x17000000;
    ref.w[0]=tag=limit|0x30000000;
    ref.w[1]=0;
    ref.w[2]=0x01000203;
    ref.w[3]=unpack=vertices*65536u|0x6d008006;
    ref2.w[0]=tag2=words|0x30000000;
    ref2.w[1]=0;
    ref2.w[2]=0x01000103;
    ref2.w[3]=unpack2=(words<<18)|0x6e008008;
    header.w[3]=0;
    header.w[2]=0x412;
    header.w[1]=0x30004000|((0x3c|(background_strip_is_blended<<6))<<15);
    header.w[0]=limit|0x8000;
    tail.w[3]=0;
    tail.w[2]=0x412;
    tail.w[1]=0x303e4000;
    tail.w[0]=limit|0x8000;
    if(limit<=remaining){
        BEGIN_BATCH();
        out[1]=header;
        out[2]=info;
        out[3]=tail;
        TRANSFORM_REF();
        out[5].w[0]=tag;
        out[5].w[1]=(unsigned)source;
        out[5].w[2]=0x01000203;
        out[5].w[3]=unpack;
        out[6].w[0]=tag2;
        out[6].w[1]=(unsigned)extra;
        out[6].w[2]=0x01000103;
        out[6].w[3]=unpack2;
        out[7]=end;
        out+=8;
        remaining-=limit-2;
        step=(limit-2)*16;
        skip=(words-1)*16;
        extra+=skip;
        if(remaining>limit){
            source+=step;
            BEGIN_BATCH();
            out[1]=header;
            out[2]=info;
            out[3]=tail;
            TRANSFORM_REF();
            out[5].w[0]=tag;
            out[5].w[1]=(unsigned)source;
            out[5].w[2]=0x01000203;
            out[5].w[3]=unpack;
            out[6].w[0]=tag2;
            out[6].w[1]=(unsigned)extra;
            out[6].w[2]=0x01000103;
            out[6].w[3]=unpack2;
            out[7]=end;
            out+=8;
            remaining-=limit-2;
            extra+=skip;
            while(remaining>limit){
                source+=step;
                out[0]=ref;
                out[0].w[1]=(unsigned)source;
                out[1]=ref2;
                out[1].w[1]=(unsigned)extra;
                extra+=skip;
                out[2]=end;
                out+=3;
                remaining-=limit-2;
            }
        }
    }
    source+=step;
    header.w[0]=remaining|0x8000;
    tail.w[0]=remaining|0x8000;
    BEGIN_BATCH();
    out[1]=header;
    out[2]=info;
    out[2].w[2]=remaining;
    out[3]=tail;
    TRANSFORM_REF();
    out[5].w[0]=remaining|0x30000000;
    out[5].w[1]=(unsigned)source;
    out[5].w[2]=0x01000203;
    out[5].w[3]=(remaining<<17)|0x6d008006;
    words=remaining/4;
    if(remaining%4) words++;
    out[6].w[0]=words|0x30000000;
    out[6].w[1]=(unsigned)extra;
    out[6].w[2]=0x01000103;
    out[6].w[3]=(words<<18)|0x6e008008;
    out[7]=end;
    out[8].q=0;
    out[8].w[0]=0x60000000;
    return out+9;
}
#undef header
#undef tail
#pragma divbyzerocheck reset

unsigned char * background_get_slot(int arg0)
{
    extern unsigned char background_slots[];
    return (background_slots + ((unsigned)arg0 * 0x830));
}

/* Signature and global addresses provisional. */ int background_get_room_key(void) { return *(int *)0x1d98340; }

/* Signature provisional. */ void *background_slot_get_data(void *const *p) { return p[0]; }

/* Signature provisional. */ int background_slot_get_transparent_data(int *p) { return p[2]; }

void *background_get_data(int arg0)
{
    extern unsigned char background_slots[];
    int value0;

    value0 = *(int *)((background_slots + ((unsigned)arg0 * 0x830)));
    return (void *)value0;
}

unsigned int background_slot_get_global_texture(unsigned int *p, int i) { return p[i + 7]; }

/* Signature provisional. */ short background_slot_get_mode(short *p) { return p[956]; }

int background_get_nodes(int arg0)
{
    int value0;

    value0 = *(int *)((background_slot_nodes + ((unsigned)arg0 * 0x830)));
    return value0;
}

void background_init_slots(void)
{
    extern unsigned char background_slots[];
    int iVar1;
    int iVar2;

    iVar2 = 0;
    iVar1 = 0;
    do {
        memset((int)background_slots + iVar2,0,0x830);
        iVar1 = iVar1 + 1;
        iVar2 = iVar2 + 0x830;
    } while (iVar1 < 4);
}

Entry *background_free_slot(int idx)
{
    int i;
    int j;
    int itemOffset;
    int rowOffset;
    int indexOffset;
    Entry *entry;
    void **slot;
    void **list;
    int entryOffset = idx * sizeof(Entry);

    list = (void **)((unsigned char *)&background_slot_nodes_alt + entryOffset);
    if (*list != 0) {
        background_node_free_list(*list);
        *list = 0;
    }

    i = 0;
    rowOffset = 0;
    indexOffset = 0;
    do {
        j = 0;
        itemOffset = 0;
        do {
            Entry *record;
            record = (Entry *)(((((unsigned char *)background_slots_alt + entryOffset) + rowOffset)) + itemOffset);
            slot = &record->global_material_lists[0][0];
            entry = (Entry *)((unsigned char *)background_slots_alt + entryOffset);
            if (*slot != 0) {
                background_material_free_list(*slot);
                *slot = 0;
            }
            ++j;
            itemOffset += sizeof(void *);
        } while (j < 16);
        {
            Entry *row = (Entry *)((unsigned char *)entry + indexOffset);
            ++i;
            row->global_packets[0] = 0;
            rowOffset += sizeof(entry->global_material_lists[0]);
            row->global_packet_quadwords[0] = 0;
            indexOffset += sizeof(int);
        }
    } while (i < 8);

    {
        int columnOffset;
        int rowBytes;
        int rowIndex;
        void **resource;
        int rowCount;
        int columnCount;

        rowCount = 0;
        rowBytes = 0;
        rowIndex = 0;
        do {
            columnCount = 0;
            columnOffset = 0;
            do {
                Entry *record = (Entry *)(((unsigned char *)entry + rowBytes) + columnOffset);
                resource = &record->local_material_lists[0][0];
                if (*resource != 0) {
                    background_material_free_list(*resource);
                    *resource = 0;
                }
                ++columnCount;
                columnOffset += sizeof(void *);
            } while (columnCount < 16);
            {
                Entry *row = (Entry *)((unsigned char *)entry + rowIndex);
                ++rowCount;
                row->local_packets[0] = 0;
                rowBytes += sizeof(entry->local_material_lists[0]);
                row->local_packet_quadwords[0] = 0;
                rowIndex += sizeof(int);
            }
        } while (rowCount < 16);
    }
    return entry;
}

Quad *background_write_texture_packet(Quad *out, Quad *data)
{
    out[0].words[0] = 0x10000002;
    out[0].words[1] = 0;
    out[0].words[2] = 0x11000000;
    out[0].words[3] = 0x50000002;
    out[1].words[3] = 0;
    out[1].words[2] = 14;
    out[1].words[1] = 0x10000000;
    out[1].words[0] = 0x8001;
    out[2].halves[1] = 63;
    out[2].halves[0] = 0;
    out[3].words[0] = 0x30000002;
    out[3].words[1] = ((int)data - 16) & 0x7fffffffU;
    out[3].words[2] = 0;
    out[3].words[3] = 0;
    out[3].words[3] = 0x50000002;
    background_highlight_clamp_register = 8;
    background_highlight_clamp = 5;
    background_highlight_tex0 = highlight_texture_get_tex0();
    REF(4, 6, background_highlight_registers, 0x6c060055);
    REF(5, 1, data, 0x6c01005b);
    REF(6, 3, background_subtractive_registers, 0x6c03005c);
    REF(7, 1, data, 0x6c01005f);
    REF(8, 2, background_source_boost_registers, 0x6c020060);
    REF(9, 1, data, 0x6c010062);
    REF(10, 2, background_reverse_blend_registers, 0x6c020063);
    REF(11, 1, data, 0x6c010065);
    return out + 12;
}

void background_set_ramp_from_threshold(const float *a,float *b){float scale; b[25]=255.0f*a[0];scale=a[1]/200.0f;b[27]=b[25]/(1.0f-scale);b[26]=-b[27]*scale;b[34]=1.0f;b[35]=scale;b[33]=b[25];}

static void background_set_ramp_fixed(const float *a,float *b){float scale=0.01f;b[25]=a[0];b[24]=scale*a[1];b[27]=b[25]/0.49f;b[26]=-b[27]*scale;b[32]=b[24];b[34]=0.5f;b[35]=scale;b[33]=b[24];}

static void background_set_ramp_range(const float *a,float *b,float high,float low){float width=high-low;b[25]=a[0];b[24]=0.01f*a[1];b[27]=b[25]/width;b[26]=-b[27]*low;b[32]=b[24];b[34]=high;b[35]=low;b[33]=b[24];}

void background_set_bump_params(const Input *in, Output *out)
{
    float x = 0.02f * in->x;
    if (!(x <= 0.00001f))
        out->x = x;
    else
        out->x = 0.01f;
    out->y = in->y;
    out->inverse = out->y / 0.095f;
    out->rate = -0.005f * out->inverse;
}

Packet *background_write_material_packet(void *ctx,Part *part,Batch *batch,float *link,Packet *q)
{
    float v[4], low;
    char *base;
    texture_get_texture_function(ctx, part->id);
    background_current_material=(void *)(link);
    q[0].words[0]=0x10000002;
    q[0].words[1]=0;
    q[0].words[2]=0x10000000;
    q[0].words[3]=0x50000002;
    q[1].words[3]=0;
    q[1].words[2]=14;
    q[1].words[1]=0x10000000;
    q[1].words[0]=0x8001;
    switch(part->mode){
    case 3: q[2].halves[1]=0x47; q[2].halves[0]=0x5800d; q+=3; break;
    case 1: q[2].halves[1]=0x42; q[2].halves[0]=0x44; q+=3; break;
    default: q[2].halves[1]=0x47; q[2].halves[0]=0x5800c; q+=3; break;
    }
    if(part->mode==2||part->mode==4)background_strip_uses_bump_map=1;
    else background_strip_uses_bump_map=0;
    map_vu_select_strip_layout(part, batch);
    low=0.001f;
    v[0]=batch->values[0];
    v[1]=batch->values[1];
    v[2]=batch->values[2];
    v[3]=batch->values[3];
    v[1]*=0.25f;
    background_set_ramp_range(v,link,0.5f,low);
    if(part->mode==9||batch->type==4){
        q[0].words[0]=0x10000002;
        q[0].words[1]=0;
        q[0].words[2]=0x11000000;
        q[0].words[3]=0x50000002;
        q[1].words[3]=0;
        q[1].words[2]=14;
        q[1].words[1]=0x10000000;
        q[1].words[0]=0x8001;
        q[2].words[0]=0x30000001;
        q[2].words[1]=(unsigned)texture_get_register_entry(ctx,part->id,3)&0x7fffffff;
        q[2].words[2]=0;
        q[2].words[3]=0;
        q[2].words[3]=0x50000001;
        q[3].words[0]=0x10000002;
        q[3].words[1]=0;
        q[3].words[2]=0x11000000;
        q[3].words[3]=0x50000002;
        q[4].words[3]=0;
        q[4].words[2]=14;
        q[4].words[1]=0x10000000;
        q[4].words[0]=0x8001;
        q[5].halves[1]=0x3f;
        q[5].halves[0]=0;
        background_third_texture_entry_is_set=1;
        q+=6;
    }
    if(part->mode==1||part->mode==7||(part->mode==2&&batch->type!=2))background_strip_is_blended=1;
    else background_strip_is_blended=0;
    if(part->mode==9||batch->type==4)background_set_ramp_from_threshold(batch->values,link);
    else if(part->mode==6||batch->type==2)background_set_ramp_fixed(batch->values,link);
    if(part->mode==2)background_set_bump_params((Input *)batch->values,(Output *)link);
    else if(part->mode==4){
        background_set_ramp_fixed(batch->values,link);
        background_set_bump_params((Input *)batch->values,(Output *)link);
    }
    q[0].words[0]=0x10000000;
    q[0].words[1]=0;
    q[0].words[2]=0x03000078;
    q[0].words[3]=0x020001c4;
    q[1].words[0]=0x30000004;
    q[1].words[1]=(unsigned)(link+8)&0x7fffffff;
    q[1].words[2]=0;
    q[1].words[3]=0;
    q[1].words[2]=0x01000101;
    q[1].words[3]=0x6c040044;
    base=room_draw_get_part_packet(link);
    q[2].words[0]=0x30000006;
    q[2].words[1]=(unsigned)base&0x7fffffff;
    q[2].words[2]=0;
    q[2].words[3]=0;
    q[2].words[3]=0x6c06004d;
    q[3].words[0]=0x30000004;
    q[3].words[1]=(unsigned)(base+96)&0x7fffffff;
    q[3].words[2]=0;
    q[3].words[3]=0;
    q[3].words[3]=0x6c040067;
    background_material_call_tag.words[0]=0x10000000;
    background_material_call_tag.words[1]=0;
    background_material_call_tag.words[2]=0;
    background_material_call_tag.words[3]=0;
    background_material_call_tag.words[2]=map_vu_entry_material()|0x14000000;
    background_material_call_tag.words[3]=0x11000000;
    if(part->mode==8)screen_filter_enable_default_afterimage();
    return q+4;
}

#pragma divbyzerocheck on
Packet_1ac630 *background_write_strip(void *ctx,Strip *s,Packet_1ac630 *out)
{
    int remaining;
    int limit;
    int words;
    unsigned source; /* DMA source address */
    unsigned params;
    int step;
    unsigned tag;
    unsigned unpack;
    Packet_1ac630 records[4],headers[4];
#define info records[0]
#define end records[1]
#define ref records[2]
#define header headers[0]
#define tail headers[1]
    /* Ref and header pairs inferred from the neighboring two-stream tiler. */
    remaining=s->count;
    source=(unsigned)((char *)s+s->offset);
    step=0;
    limit=map_vu_get_strip_limit();
    params=map_vu_get_strip_output_start();
    if(remaining%(limit-1)<3)limit-=2;
    words=limit*2;
    info.w[3]=0;
    info.w[2]=limit;
    info.w[1]=map_vu_get_strip_output_second();
    info.w[0]=params;
    end.w[0]=0x10000000;
    end.w[1]=0;
    end.w[2]=0;
    end.w[3]=0;
    end.w[3]=0x17000000;
    tag=limit|0x30000000;
    ref.w[0]=tag;
    unpack=(words<<16)|0x6d008006;
    ref.w[1]=0;
    ref.w[2]=0;
    ref.w[3]=unpack;
    header.w[2]=0x412;
    header.w[1]=(((background_strip_is_blended<<6)|0x3c)<<15)|0x30004000;
    header.w[3]=0;
    header.w[0]=limit|0x8000;
    tail.w[1]=0x303e4000;
    tail.w[2]=0x412;
    tail.w[3]=0;
    tail.w[0]=limit|0x8000;
    if(limit<=remaining){
        BEGIN_BATCH();
        out[1]=header;
        out[2]=info;
        out[3]=tail;
        TRANSFORM_REF();
        out[5].w[0]=tag;
        out[5].w[1]=source;
        out[5].w[2]=0x01000203;
        out[5].w[3]=unpack;
        out[6]=end;
        out+=7;
        remaining-=limit-2;
        step=(limit-2)*16;
        if(remaining>limit){
            source+=step;
            BEGIN_BATCH();
            out[1]=header;
            out[2]=info;
            out[3]=tail;
            TRANSFORM_REF();
            out[5].w[0]=tag;
            out[5].w[1]=source;
            out[5].w[2]=0x01000203;
            out[5].w[3]=unpack;
            out[6]=end;
            out+=7;
            remaining-=limit-2;
            while(remaining>limit){
                source+=step;
                out[0]=ref;
                out[0].w[1]=source;
                out[1]=end;
                out+=2;
                remaining-=limit-2;
            }
        }
    }
    source+=step;
    header.w[0]=remaining|0x8000;
    tail.w[0]=remaining|0x8000;
    BEGIN_BATCH();
    out[1]=header;
    out[2]=info;
    out[2].w[2]=remaining;
    out[3]=tail;
    TRANSFORM_REF();
    out[5].w[0]=remaining|0x30000000;
    out[5].w[1]=source;
    out[5].w[2]=0x01000203;
    words=remaining*2;
    out[5].w[3]=(words<<16)|0x6d008006;
    out[6]=end;
    out[7].q=0;
    out[7].w[0]=0x60000000;
    return out+8;
}
#undef info
#undef end
#undef ref
#undef header
#undef tail
#pragma divbyzerocheck reset

Packet_1ac630 *background_write_strip_bump(void *ctx,Strip_1acfc0 *s,Packet_1ac630 *out)
{
    int remaining=s->count;
    int limit;
    char *source=(char *)s+s->offset;
    char *extra=(char *)s+s->other;
    int step,skip,words,vertices;
    Packet_1ac630 data[4],headers[4];
#define info data[0]
#define end data[1]
#define ref data[2]
#define header headers[0]
#define tail headers[1]
    unsigned tag,unpack;
    step=skip=0;
    limit=34;
    if(remaining%(limit-1)<3)limit-=2;
    vertices=limit*2;
    words=(limit&1)+(vertices+limit)/2;
    info.w[3]=0x72;
    info.w[1]=0x146;
    info.w[0]=0xd9;
    info.w[2]=limit;
    end.w[0]=0x10000000;
    end.w[1]=0;
    end.w[2]=0;
    end.w[3]=0;
    end.w[3]=0x17000000;
    ref.w[0]=tag=limit|0x30000000;
    ref.w[1]=0;
    ref.w[2]=0x01000203;
    ref.w[3]=unpack=(vertices<<16)|0x6d008006;
    header.w[3]=0;
    header.w[2]=0x412;
    header.w[1]=0x303e4000;
    header.w[0]=limit|0x8000;
    tail.w[3]=0;
    tail.w[2]=0x412;
    tail.w[1]=0x303e4000;
    tail.w[0]=limit|0x8000;
    if(limit<=remaining){
        BEGIN_BATCH();
        out[1]=header;
        out[2]=info;
        out[3]=tail;
        TRANSFORM_REF();
        out[5].w[0]=tag;
        out[5].w[1]=(unsigned)source;
        out[5].w[2]=0x01000203;
        out[5].w[3]=unpack;
        out[6].w[0]=words|0x30000000;
        out[6].w[1]=(unsigned)extra;
        out[6].w[2]=0x01000303;
        out[6].w[3]=(words<<17)|0x6d008072;
        out[7]=end;
        out+=8;
        remaining-=limit-2;
        step=(limit-2)*16;
        skip=(limit-2)*24;
        if(remaining>limit){
            source+=step;
            extra+=skip;
            BEGIN_BATCH();
            out[1]=header;
            out[2]=info;
            out[3]=tail;
            TRANSFORM_REF();
            out[5].w[0]=tag;
            out[5].w[1]=(unsigned)source;
            out[5].w[2]=0x01000203;
            out[5].w[3]=unpack;
            out[6].w[0]=words|0x30000000;
            out[6].w[1]=(unsigned)extra;
            out[6].w[2]=0x01000303;
            out[6].w[3]=(words<<17)|0x6d008072;
            out[7]=end;
            out+=8;
            remaining-=limit-2;
            while(remaining>limit){
                source+=step;
                extra+=skip;
                out[0]=ref;
                out[0].w[1]=(unsigned)source;
                out[1].w[0]=words|0x30000000;
                out[1].w[1]=(unsigned)extra;
                out[1].w[2]=0x01000303;
                out[1].w[3]=(words<<17)|0x6d008072;
                out[2]=end;
                out+=3;
                remaining-=limit-2;
            }
        }
    }
    source+=step;
    extra+=skip;
    header.w[0]=remaining|0x8000;
    tail.w[0]=remaining|0x8000;
    BEGIN_BATCH();
    out[1]=header;
    out[2]=info;
    out[2].w[2]=remaining;
    out[3]=tail;
    TRANSFORM_REF();
    out[5].w[0]=remaining|0x30000000;
    out[5].w[1]=(unsigned)source;
    out[5].w[2]=0x01000203;
    out[5].w[3]=(remaining*2<<16)|0x6d008006;
    words=(remaining&1)+remaining*3/2;
    out[6].w[0]=words|0x30000000;
    out[6].w[1]=(unsigned)extra;
    out[6].w[2]=0x01000303;
    out[6].w[3]=(words<<17)|0x6d008072;
    out[7]=end;
    out[8].q=0;
    out[8].w[0]=0x60000000;
    return out+9;
}
#undef info
#undef end
#undef ref
#undef header
#undef tail

void background_write_strip_call(Src *source, Src *params, Packet *volatile *next, Packet *volatile *out)
{
    unsigned int encoded = background_encode_visibility_key(params->f14, params->f18);
    unsigned int override = background_matrix_call_packet;
    Packet *previous = *out;
    Packet *p = *next;
    Packet *q;
    if (override == 0) {
        p->halves[1] = 0;
        p->words[0] = 0x20000000u;
        p->words[1] = (unsigned int)previous;
        p->words[2] = encoded & 0x3ffff;
        ++p;
    } else {
        p->halves[1] = 0;
        p->words[0] = 0x20000000u;
        p->words[1] = background_matrix_call_packet;
        p->words[2] = encoded & 0x3ffff;
        ++p;
    }

    if (background_strip_uses_bump_map == 0) {
        if (source->type != 0xa)
            q = (Packet *)background_write_strip(source, (Strip *)params, (Packet_1ac630 *)previous);
        else
            q = (Packet *)background_write_strip_colored(source, (Strip_1aca40 *)params, (Packet_1ac630 *)previous);
    } else {
        q = (Packet *)background_write_strip_bump(source, (Strip_1acfc0 *)params, (Packet_1ac630 *)previous);
    }

    q[-1].words[0] = 0x20000000u;
    q[-1].words[1] = (unsigned int)p;
    q[-1].halves[1] = 0;
    *next = p;
    *out = q;
}

#pragma divbyzerocheck on
Packet_1ad5e0 *background_transparent_write_strip(Strip *strip,void *link,Packet_1ad5e0 *params,Packet_1ad5e0 *start)
{
    char *source=(char *)strip+strip->offset;
    Packet_1ad5e0 *p=start;
    int remaining;
    unsigned step;
    int limit;
    unsigned reference;
    int single;
    Packet_1ad5e0 tag,unpack,cycle;
    Packet_1ad5e0 batches[2][2];
    remaining=strip->count;
    step=0;
    limit=map_vu_get_transparent_strip_limit(params->h[0],params->h[1]);
    if(remaining%(limit-1)<3)limit-=2;
    /* Two packet templates are prepared for calls and references.
     * Only the second call and reference are emitted by this path. */
    reference=0x30000000;
    batches[0][1].q=0;
    batches[0][1].w[0]=0x20000000;
    batches[0][1].w[1]=params->w[3];
    single=reference|1;
    tag.w[0]=limit|reference;
    unpack.w[0]=0x6d000050|(limit<<17);
    batches[1][0].w[0]=tag.w[0];
    batches[1][0].w[1]=0;
    batches[1][0].w[2]=0;
    batches[1][0].w[3]=unpack.w[0];
    batches[1][1].w[0]=tag.w[0];
    /* Set at this point only because it reproduces the original
     * instruction order; nothing depends on it earlier. */
    cycle.w[0]=0x04000000|limit;
    batches[1][1].w[1]=0;
    batches[1][1].w[2]=cycle.w[0];
    batches[1][1].w[3]=unpack.w[0];
    p[0]=*params;
    p[1].w[0]=single;
    p[1].w[1]=(unsigned)background_transparent_record_get_layout((void *)params->w[3]);
    p[1].w[2]=0x01000101;
    p[1].w[3]=0x6c010047;
    p[1].b[2]=4;
    p[2].w[0]=single;
    p[2].w[1]=(unsigned)background_transparent_record_get_ramp((void *)params->w[3])&0x7fffffff;
    p[2].w[2]=0;
    p[2].w[3]=0;
    p[2].w[3]=0x6c010037;
    p[3].w[0]=0x10000000;
    p[3].w[1]=0;
    p[3].w[2]=0;
    p[3].w[3]=0;
    p[3].w[2]=0x01000203;
    p+=4;
    if(limit<=remaining) {
        p[0].w[0]=tag.w[0];
        p[0].w[1]=(unsigned)source;
        p[0].w[2]=cycle.w[0];
        p[0].w[3]=unpack.w[0];
        p[1]=batches[0][1];
        p[1].w[2]=limit;
        p+=2;
        remaining-=limit-2;
        step=(limit-2)*16;
        if(remaining>limit) {
            source+=(int)step;
            p[0].w[0]=tag.w[0];
            p[0].w[1]=(unsigned)source;
            p[0].w[2]=cycle.w[0];
            p[0].w[3]=unpack.w[0];
            p[0].b[2]=1;
            p[1]=batches[0][1];
            p[1].w[2]=limit;
            p+=2;
            remaining-=limit-2;
            while(remaining>limit) {
                source+=(int)step;
                p[0]=batches[1][1];
                p[0].w[1]=(unsigned)source;
                p[0].b[2]=1;
                p[1]=batches[0][1];
                p[1].w[2]=limit;
                p+=2;
                remaining-=limit-2;
            }
        }
    }
    source+=(int)step;
    p[0].w[0]=remaining|reference;
    p[0].w[1]=(unsigned)source;
    p[0].w[2]=remaining|0x04000000;
    p[0].w[3]=(remaining<<17)|0x6d000050;
    p[0].b[2]=1;
    p[1]=batches[0][1];
    p[1].b[3]|=1;
    p[1].w[2]=remaining;
    p+=2;
    start->w[2]=(unsigned)p;
    start->w[1]=(unsigned)link;
    return p;
}
#pragma divbyzerocheck reset

void background_add_moving_part(Obj *o, Param *p) {
    Node *head;
    Node *n;
    Node *current;
    Entry_1ad8d0 *e;

    if (p->f14 <= 2)
        return;
    for (current = o->nodes; current != 0; current = current->next) {
        if (current->part_id == p->f18)
            goto done;
    }
    n = background_node_create(o->nodes);
    n->part_id = p->f18;
    n->part_kind = p->f14;
    o->nodes = n;
    debug_printf(background_moving_part_id_text, p->f14, p->f18);
    e = o->root_record;
    while (1) {
        if (e->f10 == p->f14 && e->f14 == p->f18) {
            n->original_matrix = (char *)e + e->dataOff;
            background_node_init_matrix(n);
            return;
        }
        if (e->nextOff != 0) {
            e = (Entry_1ad8d0 *)((char *)e + e->nextOff);
        }
    }
done:
    return;
}

/* Packet-producing states are in the range 0 through 3. */
int *background_write_matrix_change(Obj_1ad9d0 *o, Param *p, int *buf)
{
    int type = p->f14;
    int v;
    if (background_previous_matrix_kind == 3)
        goto packet;
    if (type == 3)
        goto packet;
    background_matrix_call_packet = (unsigned int)(0);
    goto finish;
packet:
    switch (type) {
    case 0:
    case 1:
    case 2:
        v = (int)background_node_find_packet((void *)o->nodes, 0);
        break;
    case 3:
        v = (int)background_node_find_packet((void *)o->nodes, p->f18);
        break;
    }
    background_matrix_call_packet = (unsigned int)(buf);
    buf[0] = 0x50000000;
    buf[1] = v;
    buf[2] = 0;
    buf[3] = 0;
    buf += 4;
finish:
    if (type != 2)
        background_previous_matrix_kind = type;
    return buf;
}

int background_encode_visibility_key(int type, int val)
{
    int lo = 0;
    int hi = 0;

    switch (type) {
    default:
        lo = 0;
        break;
    case 0:
        break;
    case 1: {
        int x = val & 0x0f;
        int y = val & 0xf0;
        if (x >= 14 && x <= 15)
            x = 0;
        else if (x <= 9 && x >= 8)
            x = 7;
        if (y <= 0xf0 && y >= 0xe0)
            y = 0;
        else if (y >= 0x80 && y <= 0x90)
            y = 0x70;
        lo = x | ((y >> 4) * 8);
        if (lo > 0x3f)
            lo = 0x3f;
        break;
    }
    case 2:
        lo = val & 0xff;
        hi = 0x10000;
        break;
    case 3:
        lo = val;
        hi = 0x20000;
        break;
    }
    return lo | hi;
}

/* Inferred hierarchical render records, relative offsets and DMA packet tags.
 * Each material group has up to sixteen section links. */
typedef union { unsigned w[4]; unsigned long long d[2]; __int128 q; } ModelPacket;
typedef struct { int more,child,next,other; short id,a,b,flags,count; } Record;
typedef struct { int more,child,next,data[2],texture; short count; } Group;
typedef struct { ModelPacket *first; int data; unsigned char flags,header; short length; } Link;
typedef struct {
    int data; Group *records;
    int other[2],count,more[2],ids[9];
    ModelPacket *start[8];
    char work2[0x40];
    unsigned length[8];
    char work3[0x40];
    Group *source[8];
    char work4[0x40];
    Link *links[8][16];
    char work5[0x418];
    short mode;
    char other2[70];
    void *texture[8];
} MaterialMap;
extern void *background_texture_get_local_entry(int,int,void *);
extern Link *background_material_create(Link *,short,int,signed char,signed char,int);
extern char background_global_texture_backward_text[];

void background_build_global_texture_parts(MaterialMap *m,ModelPacket **out __attribute__((aligned(16))),ModelPacket **data __attribute__((aligned(16))))
{
    extern ModelPacket *background_write_texture_packet(ModelPacket *,void *);
    extern ModelPacket *background_write_material_packet(void *,Record *,Record *,Link *,ModelPacket *);
    extern void background_add_moving_part(MaterialMap *,Record *);
    extern void background_write_strip_call(Record *,Record *,ModelPacket **,ModelPacket **);
    extern ModelPacket *background_write_matrix_change(MaterialMap *,Record *,ModelPacket *);
    int i,j;
    ModelPacket *w __attribute__((aligned(16)));
    ModelPacket *d __attribute__((aligned(16)));
    Group *group;
    Record *part,*batch,*draw;
    ModelPacket *start;
    w=*out;
    d=*data;
    group=m->records;
    for(i=0;i<background_texture_get_global_count();i++)m->ids[i]=-1;
    for(i=0;i<m->count;i++){
        if(group->next){
            int tex;
            if(group->texture<=-1){
                tex=group->texture+background_texture_get_global_count();
                debug_printf(background_global_texture_backward_text);
            }else tex=group->texture;
            m->ids[i]=tex;
            if(m->mode==255)m->texture[i]=texture_clone(background_texture_get_global_handle(tex),m->texture[i]);
            part=(Record *)((char *)group+group->child);
            m->start[i]=w;
            m->source[i]=group;
            w->w[0]=0x10000000;
            w->w[1]=0;
            w->w[2]=0;
            w->w[3]=0;
            w++;
            for(j=0;j<group->count;j++){
                w=background_write_texture_packet(w,m->mode==255?
                    texture_get_register_entry(m->texture[i],part->id,1):background_texture_get_global_entry(tex,part->id));
                batch=(Record *)((char *)part+part->child);
                for(;;){
                    int batchId=((volatile Record *)batch)->id;
                    start=w;
                    m->links[i][j]=background_material_create(m->links[i][j],part->flags,batchId,tex,part->id,1);
                    w=background_write_material_packet(background_texture_get_global_handle(i),part,batch,m->links[i][j],w);
                    {
                        Link *link;
                        ModelPacket *end=w;
                        link=m->links[i][j];
                        link->first=start;
                        link->header=((char *)end-(char *)link->first)>>4;
                    }
                    draw=(Record *)((char *)batch+batch->child);
                    for(;;){
                        background_add_moving_part(m,draw);
                        d=background_write_matrix_change(m,draw,d);
                        background_write_strip_call(batch,draw,&w,&d);
                        if(!draw->more)break;
                        draw=(Record *)((char *)draw+draw->next);
                    }
                    m->links[i][j]->length=((char *)w-(char *)start)>>4;
                    if(!batch->more)break;
                    batch=(Record *)((char *)batch+batch->next);
                }
                part=(Record *)((char *)part+part->next);
                background_third_texture_entry_is_set=0;
            }
            if(i==m->count-1){
                w->w[0]=0x10000000;
                w->w[1]=0;
                w->w[2]=0;
                w->w[3]=0;
                w->w[2]=0x11000000;
                w++;
            }
            w->w[0]=0x70000000;
            w->w[1]=0;
            w->d[1]=0;
            w++;
            m->length[i]=((unsigned)w-(unsigned)m->start[i])>>4;
        }
        group=(Group *)((char *)group+group->next);
    }
    *out=w;
    *data=d;
}

typedef struct {
    int data[3]; Record *local_parts;
    int global_group_count,local_group_count;
    char work[0x48];
    ModelPacket *start[8];
    char work2[0x40];
    unsigned length[8];
    char work3[0x40];
    Record *source[8];
    char work4[0x220];
    Link *links[8][16];
    char work5[0x214];
    void *local_texture_table;
} SectionMap;

void background_build_local_texture_parts(SectionMap *m,ModelPacket **out __attribute__((aligned(16))),ModelPacket **data __attribute__((aligned(16))))
{
    extern ModelPacket *background_write_texture_packet(ModelPacket *,void *);
    extern ModelPacket *background_write_material_packet(void *,Record *,Record *,Link *,ModelPacket *);
        extern void background_add_moving_part(SectionMap *,Record *);
    extern void background_write_strip_call(Record *,Record *,ModelPacket **,ModelPacket **);
    extern ModelPacket *background_write_matrix_change(SectionMap *,Record *,ModelPacket *);
    int i,j;
    ModelPacket *w __attribute__((aligned(16)));
    ModelPacket *d __attribute__((aligned(16)));
    Record *group=m->local_parts;
    Record *part,*batch,*draw;
    ModelPacket *start;
    w=*out;
    d=*data;
    for(i=0;i<m->local_group_count;i++){
        part=(Record *)((char *)group+group->child);
        m->start[i]=w;
        m->source[i]=group;
        w->w[0]=0x10000000;
        w->w[1]=0;
        w->w[2]=0;
        w->w[3]=0;
        w++;
        for(j=0;j<group->count;j++){
            w=background_write_texture_packet(w,background_texture_get_local_entry(i,part->id,m->local_texture_table));
            batch=(Record *)((char *)part+part->child);
            for(;;){
                int batchId=((volatile Record *)batch)->id;
                start=w;
                m->links[i][j]=background_material_create(m->links[i][j],part->flags,batchId,i,part->id,2);
                w=background_write_material_packet(background_texture_get_local_handle(i,m->local_texture_table),part,batch,m->links[i][j],w);
                {
                    Link *link;
                    ModelPacket *end=w;
                    link=m->links[i][j];
                    link->first=start;
                    link->header=((char *)end-(char *)link->first)>>4;
                }
                draw=(Record *)((char *)batch+batch->child);
                for(;;){
                    background_add_moving_part(m,draw);
                    d=background_write_matrix_change(m,draw,d);
                    background_write_strip_call(batch,draw,&w,&d);
                    if(!draw->more)break;
                    draw=(Record *)((char *)draw+draw->next);
                }
                m->links[i][j]->length=((char *)w-(char *)start)>>4;
                if(!batch->more)break;
                batch=(Record *)((char *)batch+batch->next);
            }
            part=(Record *)((char *)part+part->next);
            background_third_texture_entry_is_set=0;
        }
        if(i==m->local_group_count-1){
            w->w[0]=0x10000000;
            w->w[1]=0;
            w->w[2]=0;
            w->w[3]=0;
            w->w[2]=0x11000000;
            w++;
        }
        w->w[0]=0x70000000;
        w->w[1]=0;
        w->d[1]=0;
        w++;
        m->length[i]=((unsigned)w-(unsigned)m->start[i])>>4;
        group=(Record *)((char *)group+group->next);
    }
    *out=w;
    *data=d;
}

struct Rec *background_build_transparent_parts(struct Obj1A *a0, struct Rec *a1) {
    Key key;
    int s0;
    struct Node14 *s1;
    struct Node14 *s2;
    struct Node14 *s3;
    Strip *s4;
    struct Rec *s5;
    struct Rec *begin __attribute__((aligned(16)));
    volatile unsigned char *second;
    int s7;
    key = background_transparent_key_template;

    s1 = a0->transparent_parts;
    begin = s5 = a1;
    for (s7 = 0; s7 < a0->transparent_group_count; s7++) {
        s2 = (struct Node14 *)((char *)s1 + s1->f04);
        for (s0 = 0; s0 < s1->f18; s0++) {
            second = &key.fields.b;
            key.fields.a = s2->f10.byte;
            *second = *(const signed char *)&s2->f16;
            s3 = (struct Node14 *)((char *)s2 + s2->f04);
            while (1) {
                volatile unsigned char *third = &key.fields.c;
                *third = s3->f10.byte;
                key.fields.d = room_draw_set_strip_layer(key.fields.a, *second, *third);
                key.fields.offset = (int)background_transparent_record_create(s2->f16, s3->f10.word, (char *)s3 + 0x20);
                s4 = (Strip *)((char *)s3 + s3->f04);
                debug_printf(background_transparent_part_text, s2->f16, s3->f10.word);
                while (1) {
                    int v = background_encode_visibility_key(s4->f14, s4->f18);
                    s5 = (struct Rec *)background_transparent_write_strip(s4, (void *)v, (Packet_1ad5e0 *)&key, (Packet_1ad5e0 *)s5);
                    if (s4->f00 == 0) {
                        break;
                    }
                    s4 = (Strip *)((char *)s4 + s4->f08);
                }
                if (s3->f00 == 0) {
                    break;
                }
                s3 = (struct Node14 *)((char *)s3 + s3->f08);
            }
            s5->f00 = -1;
            s5->f04 = 0;
            s5++;
            s2 = (struct Node14 *)((char *)s2 + s2->f08);
        }
        if (s1->f18 != 0) {
            s5[-1].f04 = -1;
        } else {
            s5->f04 = -1;
        }
        s1 = (struct Node14 *)((char *)s1 + s1->f08);
    }
    if (s5 == begin) {
        a0->transparent_list = 0;
    } else {
        a0->transparent_list = begin;
    }
    return s5;
}

void background_slot_free_textures(int arg0)
{
    int lVar1;
    int iVar2;
    int iVar3;

    iVar3 = 0;
    iVar2 = 0;
    do {
        lVar1 = (int)*(int *)((int)arg0 + iVar3 + 0x7c0);
        if (lVar1 != 0) {
            texture_free((void *)lVar1);
            *(int *)((int)arg0 + iVar3 + 0x7c0) = 0;
        }
        iVar2 = iVar2 + 1;
        iVar3 = iVar3 + 4;
    } while (iVar2 < 8);
}

void background_init_slot_textures(void)
{
    extern Entry_1ae590 background_slots[4];
    int i, j;
    Entry_1ae590 *e;
    for (i = 0; i < 4; ++i) {
        e = &background_slots[i];
        for (j = 0; j < 8; ++j)
            e->global_textures[j] = 0;
    }
}

/* Address-based names and inferred types are provisional. */
typedef struct { unsigned char pad[0x38]; int offset; } Header;
typedef struct { Header *map_data; char unknown[0x82c]; } Slot;

/* Inferred relative resource offsets and map transform nodes. */
typedef struct { int data[5],id,root,first,third,second,unused[2],extra,other[3]; short flags,nFirst,nSecond,nThird; } ModelHeader;
typedef struct { int id,offset; } Root;
typedef struct { int next,part_kind,part_id,work[21]; float matrix[16],inverse_matrix[16]; int data[140]; float *original_matrix; int matrix_is_changed,rest[2]; float requested_matrix[16]; } TransformNode;
typedef struct {
    ModelHeader *map_data;
    void *global_parts,*transparent_parts,*local_parts;
    int global_group_count,local_group_count,transparent_group_count,work[466];
    TransformNode *nodes,*root_node;
    int part_flags;
    Root *root_record;
    void *local_texture_table;
    int rest[42];
    volatile int room_key;
} ModelMap;
extern char background_model_id_text[];
extern char background_previous_matrix_kind_alt[];
extern void sceVu0CopyMatrix(float *,float *);
extern void sceVu0InversMatrix(float *,float *);
extern int map_get_area(void);
extern int map_room_cell_from_position(float,float);

void background_build_model(void *resource,ModelMap *m,void *p,void *q,void *out,int mode)
{
    extern void memset(void *,int,int);
    extern TransformNode *background_node_create(TransformNode *);
    extern void background_build_global_texture_parts(ModelMap *,void **,void **);
    extern void background_build_local_texture_parts(ModelMap *,void **,void **);
    extern void *background_build_transparent_parts(ModelMap *, void *);
    ModelHeader *h=resource;
    TransformNode *n;
    char *matrix;
    int offset;
    m->map_data=resource;
    m->global_group_count=h->nFirst;
    m->local_group_count=h->nSecond;
    m->transparent_group_count=h->nThird;
    debug_printf(background_model_id_text,h->id);
    memset(background_previous_matrix_kind_alt,0,64);
    n=background_node_create(m->nodes);
    n->part_kind=n->part_id=0;
    matrix=(char *)h+h->root;
    offset=((Root *)matrix)->offset;
    m->root_record=(Root *)matrix;
    matrix+=offset;
    sceVu0CopyMatrix(n->matrix,(float *)matrix);
    sceVu0InversMatrix(n->inverse_matrix,(float *)matrix);
    sceVu0CopyMatrix(n->requested_matrix,(float *)matrix);
    n->matrix_is_changed=1;
    m->nodes=n;
    m->root_node=n;
    n->original_matrix=(float *)matrix;
    if(mode==1){
        m->room_key=0;
        room_draw_setup_room(0,m);
    }else{
        int area=map_get_area();
        m->room_key=(area<<16)|map_room_cell_from_position(n->matrix[12],n->matrix[14]);
        room_draw_setup_room(m->room_key,m);
        room_effect_start_room(m->room_key);
    }
    if(h->extra)background_texture_load_local((char *)h+h->extra,m->local_texture_table);
    switch(mode){
    case 0:
        if(h->second && h->nSecond){
            m->local_parts=(char *)h+h->second;
            background_build_local_texture_parts(m,&p,&q);
        }else m->local_parts=0;
        if(h->first && h->nFirst){
            m->global_parts=(char *)h+h->first;
            background_build_global_texture_parts(m,&p,&q);
        }else m->global_parts=0;
        break;
    case 1:
        if(h->first && h->nFirst){
            m->global_parts=(char *)h+h->first;
            background_build_global_texture_parts(m,&p,&q);
        }else m->global_parts=0;
        if(h->second && h->nSecond){
            m->local_parts=(char *)h+h->second;
            background_build_local_texture_parts(m,&p,&q);
        }else m->local_parts=0;
        break;
    }
    if(h->third && h->nThird){
        m->transparent_parts=(char *)h+h->third;
        background_build_transparent_parts(m, out);
    }else m->transparent_parts=0;
}

void *background_get_billboard_data(int arg0)
{
    extern Slot background_slots[];
    Header *iVar1;
    void *lVar2;

    iVar1 = background_slots[arg0].map_data;
    if (iVar1 == 0) {
        lVar2 = 0;
    }
    else if (iVar1->offset != 0) {
        lVar2 = (char *)iVar1 + iVar1->offset;
    }
    else {
        lVar2 = 0;
    }
    return lVar2;
}

void background_load_map(void *context, int kind, int id) {
    void *a0;
    int a2;
    int a1;
    Entry *s3;
    int savedId;
    int t0;

    a0 = context;
    a2 = id;
    a1 = kind;

    background_reset_part_flags();
    screen_filter_disable_default_afterimage();
    switch (a1) {
    case 1:
        s3 = background_free_slot(a2);
        s3->local_texture_table = background_texture_get_local_table(a2);
        s3->stream_marker = 0xff;
        background_slot_free_textures((int)s3);
        if (a0 != 0) {
            a1 = (int)work_buffer_get_background_chain(a2);
            savedId = a2;
            a2 = (int)work_buffer_get_background_strips(a2);
            t0 = work_buffer_get_empty_transparent_list(savedId);
            background_build_model(a0, (ModelMap *)s3, (void *)a1, (void *)a2, (void *)t0, 1);
        } else {
            s3->map_data = 0;
        }
        break;
    default:
    case 0:
        s3 = background_free_slot(0);
        s3->local_texture_table = background_texture_get_local_table(-1);
        s3->stream_marker = 0;
        if (a0 != 0) {
            a1 = (int)work_buffer_get_background_chain(0);
            a2 = (int)work_buffer_get_background_strips(0);
            t0 = work_buffer_get_empty_transparent_list(0);
            background_build_model(a0, (ModelMap *)s3, (void *)a1, (void *)a2, (void *)t0, 0);
        } else {
            s3->map_data = 0;
        }
        break;
    }
}

void background_get_corner_points(char *arg0, char *arg1)
{
    int iVar1;
    int iVar2;

    iVar1 = *(int *)((int)arg1 + 0x770);
    sceVu0CopyVector((int)arg0,iVar1 + 0x60);
    iVar2 = (int)(int)arg0;
    sceVu0CopyVector(iVar2 + 0x10,iVar1 + 0x70);
    sceVu0CopyVector(iVar2 + 0x20,iVar1 + 0xa0);
    sceVu0CopyVector(iVar2 + 0x30,iVar1 + 0xb0);
}

int background_has_streamed_slot(void)
{
    extern unsigned char background_slots[];
    int iVar1;
    int iVar2;

    iVar1 = 0;
    iVar2 = 0;
    do {
        if (*(short *)(background_slots + iVar2 + 0x778) == 0xff) {
            return 1;
        }
        iVar1 = iVar1 + 1;
        iVar2 = iVar2 + 0x830;
    } while (iVar1 < 4);
    return 0;
}
