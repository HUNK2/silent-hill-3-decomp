/* lighting/shadow_character: 0x00174540 to 0x00176700. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/ee-distance-v1.h"
#include "ps2-helpers/vu-scale-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/lighting/shadow_character.h"
#include "game/lighting/shadow_volume.h"

typedef struct Header Header;
typedef struct Part Part;
typedef struct Model2 Model2;
typedef struct Queue Queue;

/* Inferred source configuration and transform layout. Names provisional. */
typedef union { float f[4]; int i[4]; __int128 bits; } VectorView;
typedef union { short s[8]; signed char b[16]; } Settings;
typedef struct { int unknown[3]; unsigned short kind,id; } Source;
typedef struct {
    Source *src;
    unsigned short type,flags;
    signed char mode,active,kind,reserved;
    short a,b;
    int unknown,tag;
    short c,d,e,f;
    signed char state;
    VectorView user;
    signed char status,option;
    VectorView pos,dir,scale,other[4];
    Settings *data;
} Object;
/* DMA packet chain builder. Block headers and matrix metadata inferred from accesses. */
typedef struct { unsigned word[4]; } QuadView;
/* Inferred VIF packet builder. Assume valid nonnegative counts,
   matching part lookup, and enough space for the variable-length stream. */
struct Header {
    short flags;
    short kind;
    short count;
    short length;
    short extra[4];
};
typedef union { float v[4]; Header header; } Section;
typedef struct { int fields[24]; QuadView *setup, *chain; int reserved[2]; short kind, data[7]; } MatrixView;
typedef struct { int header[8]; unsigned char ready; char extra[159]; QuadView *source; MatrixView *matrices; } Object_174770;
typedef struct { int id; QuadView *head; } Packet;
typedef struct {
    char reserved[0xc0];
    short *mesh;
    unsigned char *cache;
} Model;
typedef struct {
    int reserved;
    unsigned *next;
} Packet_174f40;
/* Packet words, entry stride and rule table inferred from accesses.
   The final packet follows the last entry. The fields after its tag
   are cleared even when the selector search reaches the end.
   Assume
   an aligned packet queue with space for all parts and the terminator. */
typedef union {
    unsigned word[4];
    unsigned long long pair[2];
} Packet_1750c0;
struct Part {
    char pad[96];
    unsigned int firstAddress;
    unsigned int address;
    int unknown;
    Packet_1750c0 *packet;
    short id;
    char tail[14];
};
struct Model2 {
    int unknown;
    unsigned short type;
    unsigned short id;
    unsigned char count;
    unsigned char pad[71];
    unsigned char data[116];
    Part *parts;
};
struct Queue {
    Packet_1750c0 *start;
    Packet_1750c0 *current;
};
typedef struct { unsigned short type; short id, parts[22]; } Rule;
typedef float Vector_1758a0[4] __attribute__((aligned(16)));
typedef struct { Vector_1758a0 row[4]; } Matrix_1758a0;
typedef struct {
    Matrix_1758a0 transform;
    Vector_1758a0 point;
    float value;
    int tag;
    float weight;
    char reserved[20];
    short index;
    char tail[14];
} Joint;
typedef struct {
    char reserved[0x14];
    float scaleX, scaleY, scaleZ;
} Model_1758a0;
typedef struct {
    const Model_1758a0 *model;
    unsigned short kind, id;
    unsigned char jointCount;
    char reserved1[7];
    float value, weight;
    char reserved2[2];
    short tag;
    char reserved3[0x14];
    Vector_1758a0 translation;
    char reserved4[0x84];
    Joint *joints;
} Actor;
typedef struct {
    unsigned short kind;
    short id;
    short indices[22];
} Adjustment;
typedef struct {
    char reserved[0xc];
    short flags;
    char reservedModel[6];
    float scaleX, scaleY, scaleZ;
} Model_175bb0;
typedef struct {
    const Model_175bb0 *model;
    unsigned short kind, id;
    unsigned char jointCount;
    char reserved1[3];
    short state, mode;
    float value, weight;
    char reserved2[2];
    short tag;
    char reserved3[0x14];
    Vector_1758a0 translation;
    char reserved4[0x84];
    Joint *joints;
} Actor_175bb0;
typedef struct {
    Matrix_1758a0 transform;
    Vector_1758a0 point;
    float auxiliary[4];
    char reserved[0x10];
    short index;
    char tail[14];
} Joint_175f30;
typedef struct {
    int reserved0;
    unsigned short kind, id;
    unsigned char jointCount;
    char reserved1[11];
    float value;
    char reserved2[24];
    Vector_1758a0 translation;
    char reserved3[0x84];
    Joint_175f30 *joints;
} Actor_175f30;
typedef struct { int flags; short id,count; int misc[2]; } Group;
typedef struct { char data[0x64]; Packet_1750c0 *packet; int extra[2]; short id; char tail[14]; } Part_176120;
typedef struct { int unknown; unsigned short type; char pad[0x7a]; char matrix[0x44]; Part_176120 *parts; } Model_176120;
typedef struct {
    int w[4];
} __attribute__((aligned(16))) Qw;
typedef struct {
    Qw q[4];
} Mat;
typedef struct {
    Mat unk0;
    Mat unk40;
    unsigned char pad80[0x10];
} __attribute__((aligned(16))) Item;
typedef struct {
    unsigned char pad0[0x4];
    short unk4;
    short unk6;
    unsigned char unk8;
    unsigned char pad9[0xBB];
    unsigned char *items;
} Obj;
typedef struct {
    char pad0[0x70];
    short f70;
    char pad72[0xE];
} Entry;
typedef struct {
    char pad0[0x4];
    short f4;
    short f6;
    unsigned char count;
    char pad9[0xBB];
    Entry *entries;
} Obj_176520;

extern int softfloat_is_double_greater(double, double);
extern void sceVu0ApplyMatrix(Vector_1758a0 *, const Matrix_1758a0 *, const Vector_1758a0 *);
extern void sceVu0InversMatrix(Matrix_1758a0 *, const Matrix_1758a0 *);
extern void sceVu0CopyVector(VectorView *,VectorView *);
extern void sceVu0CopyMatrix(void *, const void *);
extern void sceVu0UnitMatrix(Matrix *);
extern double float_to_double(float);
extern double fabs(double);
extern void character_get_joint_matrix(void *, short, short, int);
extern void shadow_character_get_height_range(Obj_176520 *o, float *outMin, float *outMax, unsigned short unused4, unsigned short unused5);
extern void shadow_data_store_packet_sizes(Settings *);
extern const Adjustment shadow_moved_joint_lists[4];
extern Rule shadow_hidden_part_lists[];

void shadow_character_init(Object *o, Source *src, Settings *data, int option, VectorView *pos, VectorView *dir, VectorView *scale, int kind)
{
    Settings first;
    o->src=src;
    o->data=data;
    o->a=0;
    o->b=0;
    o->tag=0x4e6e6b28;
    o->c=1;
    o->d=0;
    o->e=1;
    o->f=1;
    o->state=0;
    first=*data;
    o->type=src->kind;
    o->flags=src->id;
    o->mode=first.b[4];
    o->active=1;
    o->kind=kind;
    o->user.i[0]=0; o->user.i[1]=0; o->user.i[2]=0; o->user.i[3]=0;
    o->status=0;
    o->option=option;
    if (!o->option && o->type!=256) {
        VectorView matrix[4];
        character_get_joint_matrix(matrix,256,0,4);
        if (sh3_distance3(pos->f,matrix[3].f)<200.0f)
            sceVu0CopyVector(&o->pos,&matrix[3]);
        else sceVu0CopyVector(&o->pos,pos);
    } else sceVu0CopyVector(&o->pos,pos);
    sceVu0CopyVector(&o->dir,dir);
    sceVu0CopyVector(&o->scale,scale);
    if (o->scale.f[0]>0.5f) o->scale.f[0]=0.5f;
    o->scale.f[2]=5000.0f;
    {
        Settings last=*data;
        if (!last.s[0] && !last.s[3]) shadow_data_store_packet_sizes(data);
    }
}

void shadow_character_build_packets_from_data(Object_174770 *obj, Packet *packet, void *data)
{
    Header main;
    Section section;
    Header part;
    QuadView *out = packet->head;
    QuadView *source = data;
    int i = -1;
    main = *(Header *)data;
    ++source;
    while (main.count) {
        section = *(Section *)source;
        ++i;
        obj->matrices[i].chain = out;
        obj->matrices[i].kind = section.header.count;
        out[0].word[0] = 0x30000001;
        out[0].word[1] = (unsigned)(source + 1) & 0x7fffffff;
        out[0].word[2] = 0x01000101;
        out[0].word[3] = 0x6d020000;
        out[1].word[0] = 0x30000006;
        out[1].word[1] = (unsigned)&obj->matrices[i];
        out[1].word[2] = 0x01000101;
        out[1].word[3] = 0x6c060006;
        out[2].word[0] = 0x10000000;
        out[2].word[1] = 0;
        out[2].word[2] = 0x14000000;
        out[2].word[3] = 0x11000000;
        source += 6;
        out += 3;
        shadow_stats_add_character_packet_tags(48);
        while (section.header.length) {
            part = *(Header *)source;
            if (part.kind == 5 || part.kind == 6) {
                out[0].word[0] = 0x30000000 | part.length;
                out[0].word[1] = (unsigned)source;
                out[0].word[2] = 0x01000203;
                out[0].word[3] = 0x6d008000 | ((part.count + 1) << 16);
                out[1].word[0] = 0x10000000;
                out[1].word[1] = 0;
                out[1].word[2] = 0;
                out[1].word[3] = 0x17000000;
                out += 2;
                shadow_stats_add_character_packet_tags(32);
            }
            source += part.length;
            --section.header.length;
        }
        out->word[0] = 0x60000000;
        out->word[1] = 0;
        out->word[2] = 0;
        out->word[3] = 0;
        ++out;
        shadow_stats_add_character_chain_tags(16);
        --main.count;
    }
    packet->head = out;
}

void shadow_character_build_packets(Object_174770 *obj, Packet *packet)
{
    Header main;
    Section section;
    Header part;
    QuadView *out = packet->head;
    QuadView *source = obj->source;
    QuadView *begin = out;
    int i = -1;
    main = *(Header *)source;
    ++source;
    while (main.count) {
        section = *(Section *)source;
        ++i;
        obj->matrices[i].chain = out;
        obj->matrices[i].kind = section.header.count;
        out[0].word[0] = 0x30000001;
        out[0].word[1] = (unsigned)(source + 1) & 0x7fffffff;
        out[0].word[2] = 0x01000101;
        out[0].word[3] = 0x6d020000;
        out[1].word[0] = 0x30000006;
        out[1].word[1] = (unsigned)&obj->matrices[i];
        out[1].word[2] = 0x01000101;
        out[1].word[3] = 0x6c060006;
        out[2].word[0] = 0x10000000;
        out[2].word[1] = 0;
        out[2].word[2] = 0x14000000;
        out[2].word[3] = 0x11000000;
        source += 6;
        out += 3;
        shadow_stats_add_character_packet_tags(48);
        while (section.header.length) {
            part = *(Header *)source;
            if (part.kind == 5 || part.kind == 6) {
                out[0].word[0] = 0x30000000 | part.length;
                out[0].word[1] = (unsigned)source;
                out[0].word[2] = 0x01000203;
                out[0].word[3] = 0x6d008000 | ((part.count + 1) << 16);
                out[1].word[0] = 0x10000000;
                out[1].word[1] = 0;
                out[1].word[2] = 0;
                out[1].word[3] = 0x17000000;
                out += 2;
                shadow_stats_add_character_packet_tags(32);
            }
            source += part.length;
            --section.header.length;
        }
        out->word[0] = 0x60000000;
        out->word[1] = 0;
        out->word[2] = 0;
        out->word[3] = 0;
        ++out;
        shadow_stats_add_character_packet_tags(16);
        --main.count;
    }
    packet->head = out;
    obj->ready = 1;
    shadow_stats_add_character_packets((out - begin) * 16);
}

void shadow_character_build_split_packets(Object_174770 *obj, Packet *packet)
{
    Header main;
    Section section;
    Header part;
    QuadView *out = packet->head;
    QuadView *source = obj->source;
    QuadView *begin = out;
    int i = -1;
    main = *(Header *)source;
    ++source;
    while (main.count) {
        ++i;
        section = *(Section *)source;
        obj->matrices[i].setup = out;
        obj->matrices[i].kind = section.header.count;
        out[0].word[0] = 0x30000001;
        out[0].word[1] = (unsigned)(source + 1) & 0x7fffffff;
        source += 6;
        out[0].word[2] = 0x01000101;
        out[0].word[3] = 0x6d020000;
        out[1].word[0] = 0x30000006;
        out[1].word[1] = (unsigned)&obj->matrices[i];
        out[1].word[2] = 0x01000101;
        out[1].word[3] = 0x6c060006;
        out[2].word[0] = 0x10000000;
        out[2].word[1] = 0;
        out[2].word[2] = 0x14000000;
        out[2].word[3] = 0x11000000;
        out[3].word[0] = 0x60000000;
        out[3].word[1] = 0;
        out[3].word[2] = 0;
        out[3].word[3] = 0;
        out += 4;
        shadow_stats_add_character_packet_tags(64);
        obj->matrices[i].chain = out;
        while (section.header.length) {
            part = *(Header *)source;
            if (part.kind == 5 || part.kind == 6) {
                out[0].word[0] = 0x30000000 | part.length;
                out[0].word[1] = (unsigned)source;
                out[0].word[2] = 0x01000203;
                out[0].word[3] = 0x6d008000 | ((part.count + 1) << 16);
                out[1].word[0] = 0x10000000;
                out[1].word[1] = 0;
                out[1].word[2] = 0;
                out[1].word[3] = 0x17000000;
                out += 2;
                shadow_stats_add_character_packet_tags(32);
            }
            source += part.length;
            --section.header.length;
        }
        out->word[0] = 0x60000000;
        out->word[1] = 0;
        out->word[2] = 0;
        out->word[3] = 0;
        ++out;
        shadow_stats_add_character_packet_tags(16);
        --main.count;
    }
    packet->head = out;
    obj->ready = 1;
    shadow_stats_add_character_packets((out - begin) * 16);
}

void shadow_character_build_shared_setup(Model *model, Packet_174f40 *packet)
{
    unsigned *out, *start;
    short *mesh;
    short header[8];
    int offset, i;
    short *dst;
    volatile short *src;
    short *count;

    mesh = model->mesh;
    out = packet->next;
    src = mesh;
    dst = header;
    start = out;
    i = 4;
    do {
        short a = src[0];
        short b = src[1];
        dst[0] = a;
        src += 2;
        dst[1] = b;
        dst += 2;
    } while (--i > 0);
    mesh += 8;
    offset = -0x80;
    while (count = &header[2], *count != 0) {
        offset += 0x80;
        *(unsigned **)(model->cache + offset + 0x60) = out;
        out[0] = 0x30000001;
        out[1] = (unsigned)(mesh + 8) & 0x7fffffff;
        out[2] = 0x01000101;
        out[3] = 0x6d020000;
        mesh += 48;
        out[4] = 0x30000006;
        out[5] = (unsigned)(model->cache + offset);
        out[6] = 0x01000101;
        out[7] = 0x6c060006;
        out[8] = 0x10000000;
        out[9] = 0;
        out[10] = 0x14000000;
        out[11] = 0x11000000;
        out[12] = 0x60000000;
        out[13] = 0;
        out[14] = 0;
        out[15] = 0;
        out += 16;
        shadow_stats_add_character_packet_tags(0x40);
        --*count;
    }
    packet->next = out;
    shadow_stats_add_character_packets(((char *)out - (char *)start) / 16 * 16);
}

void shadow_character_build_plain_call_chain(Model2 *model, Queue *queue)
{
    unsigned address;
    int i;
    Packet_1750c0 *p = queue->current;
    int count = 0;
    Packet_1750c0 *first;
    int j;
    int k;

    p->word[0] = 0x30000003;
    p->word[1] = (unsigned)model->data & 0x7fffffff;
    p->word[2] = 0x01000101;
    p->word[3] = 0x6c03000c;
    ++p;
    first = p;
    shadow_stats_add_character_chain_tags(16);
    for (i = 0; i < model->count; ++i) {
        Part *part = &model->parts[i];
        address = part->address;
        part->packet = p;
        p->word[0] = 0x50000000;
        p->word[1] = address;
        p->word[2] = 0;
        p->word[3] = 0x11000000;
        ++p;
        ++count;
        shadow_stats_add_character_chain_tags(16);
    }
    p->word[0] = 0x70000000;
    p->word[1] = 0;
    p->pair[1] = 0;
    queue->current = p;

    for (i = 0; i < 4; ++i) {
        if (model->type == shadow_hidden_part_lists[i].type && model->id == shadow_hidden_part_lists[i].id) {
            if (shadow_hidden_part_lists[i].parts[0] == 999) {
                for (j = 0; j < count; ++j) first[j].word[0] = 0x10000000;
                first[j].word[1] = 0;
                first[j].word[2] = 0;
                first[j].word[3] = 0;
            } else {
                for (k = 0; k < 22; ++k) {
                    if (shadow_hidden_part_lists[i].parts[k] == -1) break;
                    for (j = 0; j < model->count; ++j) {
                        int partId = model->parts[j].id;
                        if (partId == shadow_hidden_part_lists[i].parts[k]) break;
                    }
                    if (j < count) first[j].word[0] = 0x10000000;
                    first[j].word[1] = 0;
                    first[j].word[2] = 0;
                    first[j].word[3] = 0;
                }
            }
        }
    }
}

void shadow_character_build_call_chain(Model2 *model, Queue *queue)
{
    unsigned address;
    int type;
    int i;
    Packet_1750c0 *p = queue->current;
    int count = 0;
    Packet_1750c0 *first;
    int j;
    int k;

    p->word[0] = 0x30000003;
    p->word[1] = (unsigned)model->data & 0x7fffffff;
    p->word[2] = 0x01000101;
    p->word[3] = 0x6c03000c;
    ++p;
    first = p;
    shadow_stats_add_character_chain_tags(16);
    for (i = 0; i < model->count; ++i) {
        Part *part = &model->parts[i];
        address = part->address;
        part->packet = p;
        p->word[0] = 0x50000000;
        p->word[1] = address;
        p->word[2] = 0;
        p->word[3] = 0x11000000;
        ++p;
        ++count;
        shadow_stats_add_character_chain_tags(16);
    }
    p->word[0] = 0x70000000;
    p->word[1] = 0;
    p->pair[1] = 0;
    queue->current = p;
    shadow_stats_add_character_chain(((p - first) + 1) * 16);

    for (i = 0; (type = shadow_hidden_part_lists[i].type) && i < 4; ++i) {
        Rule *rule = &shadow_hidden_part_lists[i];
        if (model->type == type && model->id == rule->id) {
            if (rule->parts[0] == 999) {
                for (j = 0; j < count; ++j) first[j].word[0] = 0x10000000;
                first[j].word[1] = 0;
                first[j].word[2] = 0;
                first[j].word[3] = 0;
            } else {
                for (k = 0; k < 22; ++k) {
                    if (rule->parts[k] == -1) break;
                    for (j = 0; j < model->count; ++j) {
                        int partId = model->parts[j].id;
                        if (partId == rule->parts[k]) break;
                    }
                    if (j < count) first[j].word[0] = 0x10000000;
                    first[j].word[1] = 0;
                    first[j].word[2] = 0;
                    first[j].word[3] = 0;
                }
            }
        }
    }
}

void shadow_character_build_split_call_chain(Model2 *model, Queue *queue)
{
    unsigned address, secondAddress;
    int i;
    Packet_1750c0 *p = queue->current;
    int count = 0;
    Packet_1750c0 *first;
    int j;
    int k;

    p->word[0] = 0x30000003;
    p->word[1] = (unsigned)model->data & 0x7fffffff;
    p->word[2] = 0x01000101;
    p->word[3] = 0x6c03000c;
    ++p;
    first = p;
    shadow_stats_add_character_chain_tags(16);
    for (i = 0; i < model->count; ++i) {
        Part *part = &model->parts[i];
        address = part->firstAddress;
        secondAddress = part->address;
        part->packet = p;
        p->word[0] = 0x50000000;
        p->word[1] = address;
        p->word[2] = 0;
        p->word[3] = 0x11000000;
        p[1].word[0] = 0x50000000;
        p[1].word[1] = secondAddress;
        p[1].word[2] = 0;
        p[1].word[3] = 0;
        p += 2;
        ++count;
        shadow_stats_add_character_chain_tags(32);
    }
    p->word[0] = 0x70000000;
    p->word[1] = 0;
    p->pair[1] = 0;
    queue->current = p;
    shadow_stats_add_character_chain(((p - first) + 1) * 16);

    for (i = 0; i < 4; ++i) {
        if (model->type == shadow_hidden_part_lists[i].type && model->id == shadow_hidden_part_lists[i].id) {
            if (shadow_hidden_part_lists[i].parts[0] == 999) {
                int n;
                for (j = 0, n = 0; j < count; ++j, n += 2) {
                    first[n].word[0] = 0x10000000;
                    first[n].word[1] = 0;
                    first[n].word[2] = 0;
                    first[n].word[3] = 0;
                    first[n + 1].word[0] = 0x10000000;
                    first[n + 1].word[1] = 0;
                    first[n + 1].word[2] = 0;
                    first[n + 1].word[3] = 0;
                }
            } else {
                for (k = 0; k < 22; ++k) {
                    if (shadow_hidden_part_lists[i].parts[k] == -1) break;
                    for (j = 0; j < model->count; ++j) {
                        int partId = model->parts[j].id;
                        if (partId == shadow_hidden_part_lists[i].parts[k]) break;
                    }
                    if (j < count) {
                        first[j * 2].word[0] = 0x10000000;
                        first[j * 2].word[1] = 0;
                        first[j * 2].word[2] = 0;
                        first[j * 2].word[3] = 0;
                        first[j * 2 + 1].word[0] = 0x10000000;
                        first[j * 2 + 1].word[1] = 0;
                        first[j * 2 + 1].word[2] = 0;
                        first[j * 2 + 1].word[3] = 0;
                    }
                }
            }
        }
    }
}

void shadow_character_update_mode_4(Actor *actor, const Vector_1758a0 *point)
{
    int joint;
    int scaled = 0;
    int slot, i, j;
    Matrix_1758a0 inverse;

    if (softfloat_is_double_greater(fabs(float_to_double(actor->model->scaleX - 1.0f)), (double)0.01f) ||
        softfloat_is_double_greater(fabs(float_to_double(actor->model->scaleY - 1.0f)), (double)0.01f) ||
        softfloat_is_double_greater(fabs(float_to_double(actor->model->scaleZ - 1.0f)), (double)0.01f))
        scaled = 1;

    for (joint = 0; joint < actor->jointCount; ++joint) {
        character_get_joint_matrix(&actor->joints[joint].transform, actor->kind, actor->id, actor->joints[joint].index);
        if (scaled) {
            sceVu0CopyMatrix(&inverse, &actor->joints[joint].transform);
            shadow_invert_matrix((Matrix *)&inverse, (Matrix *)&inverse);
        } else {
            sceVu0InversMatrix(&inverse, &actor->joints[joint].transform);
        }
        sceVu0ApplyMatrix(&actor->joints[joint].point, &inverse, point);
        actor->joints[joint].value = actor->value;
        actor->joints[joint].tag = actor->tag;
        actor->joints[joint].weight = actor->weight;
    }

    for (joint = 0; joint < 4; ++joint) {
        if (actor->kind == shadow_moved_joint_lists[joint].kind && actor->id == shadow_moved_joint_lists[joint].id) {
            if (shadow_moved_joint_lists[joint].indices[0] == 999) {
                for (i = 0; i < actor->jointCount; ++i) {
                    sh3_vu_add4(&actor->joints[i].transform.row[3], &actor->joints[i].transform.row[3], &actor->translation);
                }
            } else {
                for (slot = 0; slot < 22; ++slot) {
                    short index = shadow_moved_joint_lists[joint].indices[slot];
                    if (index == -1)
                        break;
                    for (j = 0; j < actor->jointCount; ++j) {
                        int candidate = actor->joints[j].index;
                        if (candidate == index)
                            break;
                    }
                    if (j < actor->jointCount) {
                        sh3_vu_add4(&actor->joints[j].transform.row[3], &actor->joints[j].transform.row[3], &actor->translation);
                    }
                }
            }
        }
    }
}

static inline int special_model(const Model_175bb0 *model)
{
    return (model->flags >> 8) == 2 ? 1 : 0;
}
void shadow_character_update_mode_0(Actor_175bb0 *actor, const Vector_1758a0 *point)
{
    int joint;
    int scaled = 0;
    int slot, i, j;
    Matrix_1758a0 inverse;
    if (softfloat_is_double_greater(fabs(float_to_double(actor->model->scaleX - 1.0f)), (double)0.01f) ||
        softfloat_is_double_greater(fabs(float_to_double(actor->model->scaleY - 1.0f)), (double)0.01f) ||
        softfloat_is_double_greater(fabs(float_to_double(actor->model->scaleZ - 1.0f)), (double)0.01f))
        scaled = 1;
    for (joint = 0; joint < actor->jointCount; ++joint) {
        character_get_joint_matrix(&actor->joints[joint].transform, actor->kind, actor->id, actor->joints[joint].index);
        if (scaled) {
            sceVu0CopyMatrix(&inverse, &actor->joints[joint].transform);
            shadow_invert_matrix((Matrix *)&inverse, (Matrix *)&inverse);
        } else {
            sceVu0InversMatrix(&inverse, &actor->joints[joint].transform);
        }
        sceVu0ApplyMatrix(&actor->joints[joint].point, &inverse, point);
        if (special_model(actor->model) && shadow_character_model_check_true(actor->model) &&
            actor->state == 0 && actor->mode == 0) {
            actor->joints[joint].value = 300.0f;
            actor->joints[joint].tag |= 4;
        } else {
            actor->joints[joint].value = actor->value;
            actor->joints[joint].tag = actor->tag;
        }
        actor->joints[joint].weight = actor->weight;
    }
    for (joint = 0; joint < 4; ++joint) {
        if (actor->kind == shadow_moved_joint_lists[joint].kind && actor->id == shadow_moved_joint_lists[joint].id) {
            if (shadow_moved_joint_lists[joint].indices[0] == 999) {
                for (i = 0; i < actor->jointCount; ++i) {
                    sh3_vu_add4(&actor->joints[i].transform.row[3], &actor->joints[i].transform.row[3], &actor->translation);
                }
            } else {
                for (slot = 0; slot < 22; ++slot) {
                    short index = shadow_moved_joint_lists[joint].indices[slot];
                    if (index == -1)
                        break;
                    for (j = 0; j < actor->jointCount; ++j) {
                        int candidate = actor->joints[j].index;
                        if (candidate == index)
                            break;
                    }
                    if (j < actor->jointCount) {
                        sh3_vu_add4(&actor->joints[j].transform.row[3], &actor->joints[j].transform.row[3], &actor->translation);
                    }
                }
            }
        }
    }
}

void shadow_character_update_directional(Actor_175f30 *actor, const Vector_1758a0 *point)
{
    Matrix_1758a0 inverse;
    int i, j, k, slot;

    for (i = 0; i < actor->jointCount; i++) {
        character_get_joint_matrix(&actor->joints[i].transform, actor->kind, actor->id,
                    actor->joints[i].index);
        sceVu0InversMatrix(&inverse, &actor->joints[i].transform);
        sceVu0ApplyMatrix(&actor->joints[i].point, &inverse, point);
        actor->joints[i].auxiliary[2] = actor->value;
    }

    for (i = 0; i < 4; i++) {
        if (actor->kind == shadow_moved_joint_lists[i].kind && actor->id == shadow_moved_joint_lists[i].id) {
            if (shadow_moved_joint_lists[i].indices[0] == 999) {
                for (j = 0; j < actor->jointCount; j++) {
                    sh3_vu_add4(&actor->joints[j].transform.row[3],
                                &actor->joints[j].transform.row[3],
                                &actor->translation);
                }
            } else {
                for (slot = 0; slot < 22; slot++) {
                    if (shadow_moved_joint_lists[i].indices[slot] == -1)
                        break;
                    for (k = 0; k < actor->jointCount; k++) {
                        if (actor->joints[k].index == shadow_moved_joint_lists[i].indices[slot])
                            break;
                    }
                    if (k < actor->jointCount) {
                        sh3_vu_add4(&actor->joints[k].transform.row[3],
                                    &actor->joints[k].transform.row[3],
                                    &actor->translation);
                    }
                }
            }
        }
    }
}

void shadow_character_build_area_packets(Model_176120 *model, Queue *queue, Header *source)
{
    Header header;
    Group group;
    Header block;
    Packet_1750c0 *p=queue->current;
    Header *data=source;
    short part=-1;
    int index;
    header=*source;
    ++data;
    while(header.count) {
        ++part;
        group=*(Group *)data;
        index=shadow_character_get_part_slot(model->type,group.id);
        if(index==-1)index=part;
        model->parts[index].packet=p;
        model->parts[index].id=group.id;
        p->word[0]=0x30000001;
        p->word[1]=(unsigned)(data+1)&0x7fffffff;
        p->word[2]=0x01000101;
        p->word[3]=0x6d020000;
        ++p;
        data+=6;
        p->word[0]=0x30000004;
        p->word[1]=(unsigned)model->matrix&0x7fffffff;
        p->word[2]=0x01000101;
        p->word[3]=0x6c04000c;
        ++p;
        p->word[0]=0x30000006;
        p->word[1]=(unsigned)&model->parts[index]&0x7fffffff;
        p->word[2]=0x01000101;
        p->word[3]=0x6c060006;
        ++p;
        p->word[0]=0x10000000;
        p->word[1]=0;
        p->word[2]=0x14000000;
        p->word[3]=0x11000000;
        ++p;
        while(group.count) {
            block=*data;
            if(block.kind==5 || block.kind==6) {
                p->word[0]=0x30000001;
                p->word[1]=(unsigned)data;
                p->word[2]=0x01000101;
                p->word[3]=0x6d028000;
                ++p;
                p->word[0]=0x30000001;
                p->word[1]=(unsigned)(data+1);
                p->word[2]=0x01000101;
                p->word[3]=0x6d028002;
                ++p;
                p->word[0]=(block.length-2)|0x30000000;
                p->word[1]=(unsigned)(data+2);
                p->word[2]=0x01000101;
                p->word[3]=((block.count-3)<<16)|0x6d008004;
                ++p;
                p->word[0]=0x10000000;
                p->word[1]=0;
                p->word[2]=0;
                p->word[3]=0x17000000;
                ++p;
            }
            data+=block.length;
            --group.count;
        }
        p->word[0]=0x60000000;
        p->word[1]=0;
        p->word[2]=0;
        p->word[3]=0;
        ++p;
        --header.count;
    }
    queue->current=p;
}

void shadow_character_update_area(Obj *arg0, Mat *arg1, float arg2) {
    extern void shadow_character_get_height_range(Obj *, float *, float *, unsigned short, unsigned short);
    float a;
    float b;
    int i;
    Mat m;
    shadow_character_get_height_range(arg0, &a, &b, (unsigned short)arg0->unk4, (unsigned short)arg0->unk6);
    b = 0.0f;
    a = -700.0f;
    for (i = 0; i < arg0->unk8; i++) {
        unsigned char *it;
        character_get_joint_matrix(arg0->items + i * 0x80, arg0->unk4, arg0->unk6, *(short *)(arg0->items + i * 0x80 + 0x70));
        sceVu0InversMatrix((Matrix_1758a0 *)&m, (const Matrix_1758a0 *)(arg0->items + i * 0x80));
        sceVu0ApplyMatrix((Vector_1758a0 *)(arg0->items + i * 0x80 + 0x40), (const Matrix_1758a0 *)&m, (const Vector_1758a0 *)arg1);
        it = arg0->items + i * 0x80;
        *(float *)(it + 0x50) = a;
        *(float *)(arg0->items + i * 0x80 + 0x54) = b;
        *(float *)(arg0->items + i * 0x80 + 0x5C) = arg2;
    }
}

void shadow_character_get_height_range(Obj_176520 *o, float *outMin, float *outMax, unsigned short unused4, unsigned short unused5) {
    float buf[16];
    float maxV;
    float minV;
    int i;

    maxV = -10000.0f;
    minV = 10000.0f;
    for (i = 0; i < o->count; i++) {
        character_get_joint_matrix(buf, o->f4, o->f6, o->entries[i].f70);
        if (maxV < buf[13]) {
            maxV = buf[13];
        }
        if (minV > buf[13]) {
            minV = buf[13];
        }
    }
    *outMax = maxV;
    *outMin = minV;
}

/* Only the observed event selector delegates to the handler. */
int shadow_character_get_part_slot(unsigned short event, int argument)
{
    int result;
    switch (event) {
    case 0x202:
        result = shadow_character_get_aid_part_slot(argument);
        break;
    default:
        return -1;
    }
    return result;
}

/* SH3_RODATA 0x003be790 */
/* Call only for the mapped IDs below. The original does not set a
   return value for other IDs. */
int shadow_character_get_aid_part_slot(int id)
{
    switch (id) {
    case 7: return 0;
    case 9: return 1;
    case 3: return 2;
    case 5: return 3;
    case 14: return 4;
    case 15: return 5;
    case 16: return 6;
    case 17: return 7;
    case 12: return 8;
    case 13: return 9;
    case 1: return 10;
    case 0: return 11;
    case 2: return 12;
    case 11: return 13;
    case 6: return 14;
    case 4:
    case 8:
    case 10:
        break;
    }
}

static inline void exchange(Vector *a, Vector *b, Vector *scratch)
{
    scratch->quad = a->quad;
    a->quad = b->quad;
    b->quad = scratch->quad;
}
static inline void eliminate(Vector *row, Vector *inverse, const Vector *pivot,
                             const Vector *inversePivot, Vector *scratch, float coefficient)
{
    if (0.0f != coefficient) {
        float factor = -coefficient;
        sh3_scale_xyzw(pivot, scratch, factor);
        sh3_vu_add4(row, row, scratch);
        sh3_scale_xyzw(inversePivot, scratch, factor);
        sh3_vu_add4(inverse, inverse, scratch);
    }
}
/* Gauss-Jordan elimination with a first-nonzero pivot search. */
int shadow_invert_matrix(Matrix *result, const Matrix *input)
{
    Matrix work, inverse;
    Vector scratch;
    int pivot;
    float diagonal, factor;

    sceVu0CopyMatrix(&work, input);
    sceVu0UnitMatrix(&inverse);

    if (0.0f != work.row[0].v[0])
        pivot = 0;
    else if (0.0f != work.row[1].v[0])
        pivot = 1;
    else if (0.0f != work.row[2].v[0])
        pivot = 2;
    else if (0.0f != work.row[3].v[0])
        pivot = 3;
    else
        return 0;
    if (pivot != 0) {
        exchange(&work.row[0], &work.row[pivot], &scratch);
        exchange(&inverse.row[0], &inverse.row[pivot], &scratch);
    }
    factor = 1.0f / work.row[0].v[0];
    sh3_vu_scale4(&work.row[0], &work.row[0], factor);
    sh3_vu_scale4(&inverse.row[0], &inverse.row[0], factor);
    eliminate(&work.row[1], &inverse.row[1], &work.row[0], &inverse.row[0], &scratch, work.row[1].v[0]);
    eliminate(&work.row[2], &inverse.row[2], &work.row[0], &inverse.row[0], &scratch, work.row[2].v[0]);
    eliminate(&work.row[3], &inverse.row[3], &work.row[0], &inverse.row[0], &scratch, work.row[3].v[0]);

    if (0.0f != work.row[1].v[1])
        pivot = 1;
    else if (0.0f != work.row[2].v[1])
        pivot = 2;
    else if (0.0f != work.row[3].v[1])
        pivot = 3;
    else
        return 0;
    if (pivot != 1) {
        exchange(&work.row[1], &work.row[pivot], &scratch);
        exchange(&inverse.row[1], &inverse.row[pivot], &scratch);
    }
    factor = 1.0f / work.row[1].v[1];
    sh3_vu_scale4(&work.row[1], &work.row[1], factor);
    sh3_vu_scale4(&inverse.row[1], &inverse.row[1], factor);
    eliminate(&work.row[0], &inverse.row[0], &work.row[1], &inverse.row[1], &scratch, work.row[0].v[1]);
    eliminate(&work.row[2], &inverse.row[2], &work.row[1], &inverse.row[1], &scratch, work.row[2].v[1]);
    eliminate(&work.row[3], &inverse.row[3], &work.row[1], &inverse.row[1], &scratch, work.row[3].v[1]);

    if (0.0f != work.row[2].v[2])
        pivot = 2;
    else if (0.0f != work.row[3].v[2])
        pivot = 3;
    else
        return 0;
    if (pivot != 2) {
        exchange(&work.row[2], &work.row[pivot], &scratch);
        exchange(&inverse.row[2], &inverse.row[pivot], &scratch);
    }
    factor = 1.0f / work.row[2].v[2];
    sh3_vu_scale4(&work.row[2], &work.row[2], factor);
    sh3_vu_scale4(&inverse.row[2], &inverse.row[2], factor);
    eliminate(&work.row[0], &inverse.row[0], &work.row[2], &inverse.row[2], &scratch, work.row[0].v[2]);
    eliminate(&work.row[1], &inverse.row[1], &work.row[2], &inverse.row[2], &scratch, work.row[1].v[2]);
    eliminate(&work.row[3], &inverse.row[3], &work.row[2], &inverse.row[2], &scratch, work.row[3].v[2]);

    diagonal = work.row[3].v[3];
    if (0.0f == diagonal)
        return 0;
    if (1.0f != diagonal) {
        factor = 1.0f / diagonal;
        sh3_vu_scale4(&work.row[3], &work.row[3], factor);
        sh3_vu_scale4(&inverse.row[3], &inverse.row[3], factor);
    }
    eliminate(&work.row[0], &inverse.row[0], &work.row[3], &inverse.row[3], &scratch, work.row[0].v[3]);
    eliminate(&work.row[1], &inverse.row[1], &work.row[3], &inverse.row[3], &scratch, work.row[1].v[3]);
    eliminate(&work.row[2], &inverse.row[2], &work.row[3], &inverse.row[3], &scratch, work.row[2].v[3]);

    sceVu0CopyMatrix(result, &inverse);
    return 1;
}
