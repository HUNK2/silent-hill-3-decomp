/* model/model_normal_morph: 0x001d1fd0 to 0x001d2570. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/vu-fixed-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/model/model_normal_morph.h"
#include "game/character/character_packet_buffers.h"
#include "game/graphics/vif_dma_channels.h"

typedef struct Pkt1d1 Pkt1d1;
typedef struct Batch Batch;
typedef struct Channel Channel;

struct Pkt1d1 {
    unsigned int w[8];
};
struct Batch {
    char prefix[68];
    int vertices;
    int unknown;
    int count;
    int offset;
};
struct Channel {
    char before_address[128];
    int address;
};
typedef union {
    __int128 vector;
    struct { int data[3], index; } item;
} Vertex;
typedef struct { int count, offset; } Batch_1d2360;

typedef struct { char prefix[0xc]; float *weights; } Animation;

extern void dma_send_normal(Channel *, void *, int);
extern int dma_sync_channel(Channel *, int, int);
extern void SyncDCache(Quad *, Quad *);
extern Channel *sceDmaGetChan(int);
extern int sceVif0PkInit(void *, int);
extern int sceVif0PkTerminate(void *);
extern int sceVif0PkRef(void *, int, unsigned int, unsigned int, unsigned int, int);
extern void sceVif0PkCall(Pkt1d1 *, char *, int);
extern int sceVif0PkEnd(void *, int);
extern int sceVif0PkAddCode(void *, unsigned int);
extern void sceVif0PkAddData(Pkt1d1 *, unsigned int);
extern void model_normal_morph_load_base(Batch *batch);
extern void model_normal_morph_add_target(const void *source, const Batch_1d2360 *batch, float scale);
static void model_normal_morph_set_sources(Batch *model, const Animation *animation);
extern char model_normal_morph_microprogram[];
extern unsigned char *model_morphed_normals_alt;
extern unsigned char *model_normal_morph_base_normals;
extern unsigned char *model_normal_morph_base_normals;
extern unsigned char *model_normal_morph_delta_entries;
extern int model_normal_morph_program_call_is_built;
extern char model_normal_morph_program_call_packet[];
extern Quad *model_morphed_normals;

/* Locates the two output sections that follow the model's vertex data. The
   caller also passes the animation, which this routine does not read. */
static void model_normal_morph_set_sources(Batch *model, const Animation *animation)
{
    unsigned char *first = (unsigned char *)model + model->unknown;
    unsigned char *second;
    unsigned int offset;

    first += model->vertices * 6;
    offset = (unsigned int)first & 15;
    if (offset)
        first += 16 - offset;
    model_normal_morph_base_normals = first;
    second = (unsigned char *)model + model->offset;
    second += model->count * 8;
    model_normal_morph_delta_entries = second;
}

void model_normal_morph_apply(Batch *model, const Animation *animation)
{
    int vertices = model->vertices;
    Quad *output;
    int count, i, limit, converted;
    const Batch_1d2360 *entries;

    if (!vertices)
        return;
    model_normal_morph_load_program(model);
    output = model_morphed_normals = character_packet_next_normals();
    model_normal_morph_set_sources(model, animation);
    model_normal_morph_load_base(model);
    count = model->count;
    i = 0;
    entries = (const Batch_1d2360 *)((const char *)model + model->offset);
    if (0 < count) {
        do {
            float weight = animation->weights[i];
            if (weight)
                model_normal_morph_add_target(model, &entries[i], weight);
            ++i;
        } while (i < count);
    }
    i = (int)sceDmaGetChan(8);
    limit = vertices < 0x300 ? vertices : 0x300;
    converted = 0;
    if (0 < limit) {
        do {
            sh3_fixed_xyz12(&((Quad *)0x70000000)[converted]);
            ++converted;
        } while (converted < limit);
    }
    ((Channel *)i)->address = 0;
    dma_send_normal((Channel *)i, output, limit);
    for (; converted < vertices; ++converted)
        sh3_fixed_xyz12(&output[converted]);
    do {
    } while (dma_sync_channel((Channel *)i, 0, 0));
    SyncDCache(output, output + vertices);
}

void model_normal_morph_load_program(void *unused1) {
    Pkt1d1 pkt;
    if (model_normal_morph_program_call_is_built == 0) {
        sceVif0PkInit(&pkt, ((unsigned int)model_normal_morph_program_call_packet & 0x0fffffffu) | 0x20000000u);
        sceVif0PkCall(&pkt, model_normal_morph_microprogram, 0);
        sceVif0PkEnd(&pkt, 0);
        sceVif0PkTerminate(&pkt);
        model_normal_morph_program_call_is_built = 1;
    }
    vif0_dma_send(model_normal_morph_program_call_packet, 1);
}

void model_normal_morph_build_base_packet(unsigned arg0,int arg1,unsigned arg2)
{
    unsigned char auStack_20 [32];

    sceVif0PkInit(auStack_20,arg0 & 0xfffffff | 0x20000000);
    sceVif0PkRef(auStack_20,arg1,arg2 * 6 + 0xf >> 4,arg2 - 1 | 0x4000000,
                              (arg2 & 0xff) << 0x10 | 0x69000000,0);
    sceVif0PkEnd(auStack_20,0);
    sceVif0PkAddCode(auStack_20,0x14000000);
    sceVif0PkAddCode(auStack_20,0x10000000);
    sceVif0PkTerminate(auStack_20);
}

void model_normal_morph_load_base(Batch *batch)
{
    int count, total;
    unsigned char *output;
    int index;
    unsigned char *input;
    int offset;
    void *buffer;
    Channel *first;
    Channel *second;

    output = model_morphed_normals_alt;
    total = batch->vertices;
    input = model_normal_morph_base_normals;
    for (index = 0; index < total; index += count) {
        count = total - index < 256 ? total - index : 256;
        offset = (index < 768 ? index : 768) * 16;
        buffer = character_packet_next_vif0_packet();
        model_normal_morph_build_base_packet((unsigned int)buffer, (int)(input + index * 6), count);
        vif0_dma_send(buffer, 1);
        vif0_wait_idle();
        first = sceDmaGetChan(9);
        first->address = offset;
        dma_send_normal(first, (void *)0x11004000, count);
        while (dma_sync_channel(first, 0, 0)) {}
        if (index >= 768) {
            second = sceDmaGetChan(8);
            second->address = offset;
            dma_send_normal(second, output + index * 16, count);
            while (dma_sync_channel(second, 0, 0)) {}
        }
    }
}

void model_normal_morph_build_delta_packet(unsigned int a0, int s1, int s0, float f12) {
    Pkt1d1 pkt;
    union { float f; unsigned int u; } u;
    sceVif0PkInit(&pkt, (a0 & 0x0fffffffu) | 0x20000000u);
    sceVif0PkRef(&pkt, s1, (unsigned int)(s0 * 8 + 15) >> 4,
                 (unsigned int)(s0 - 1) | 0x04000000u,
                 (unsigned int)(s0 << 16) | 0x6d000000u, 0);
    sceVif0PkEnd(&pkt, 0);
    sceVif0PkAddCode(&pkt, (unsigned int)s0 | 0x60010000u);
    u.f = f12;
    sceVif0PkAddData(&pkt, u.u);
    sceVif0PkAddCode(&pkt, 0x14000002u);
    sceVif0PkAddCode(&pkt, 0x10000000u);
    sceVif0PkTerminate(&pkt);
}

void model_normal_morph_add_target(const void *source, const Batch_1d2360 *batch, float scale)
{
    unsigned int offset = batch->offset;
    const char *end_header;
    unsigned int output = ((unsigned int)model_morphed_normals);
    int count = batch->count;
    const char *entries;
    int i = 0;

    end_header = (const char *)source + offset;
    end_header += count * 8;
    entries = end_header + ((((unsigned int)end_header & 15) + 15) & ~15u);

    if (0 < count) {
        do {
            void *buffer;
            Channel *channel;
            int remaining = count - i, size;
            unsigned int address, end;
            Vertex *target;

            size = remaining < 240 ? remaining : 240;
            buffer = character_packet_next_vif0_packet();
            model_normal_morph_build_delta_packet((unsigned int)buffer, (int)(entries + i * 8), size, scale);
            vif0_dma_send(buffer, 1);
            vif0_wait_idle();
            channel = sceDmaGetChan(9);
            channel->address = 0x3000;
            dma_send_normal(channel, (void *)0x11004000, size);
            while (dma_sync_channel(channel, 0, 0)) {}
            address = 0x70003000;
            end = size << 4;
            end += address;
            if (0x70003000u < end) {
                do {
                    Vertex *packet = (Vertex *)address;
                    int index = packet->item.index;
                    if (index < 0x300)
                        target = (Vertex *)0x70000000 + index;
                    else
                        target = (Vertex *)output + index;
                    sh3_vu_add4(target, target, packet);
                    address += 16;
                } while (address < end);
            }
            i += size;
        } while (i < count);
    }
}
