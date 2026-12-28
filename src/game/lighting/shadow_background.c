/* lighting/shadow_background: 0x00172fe0 to 0x001742a0. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/ee-distance-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-rigid-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/lighting/shadow_background.h"
#include "game/cutscene/cutscene_play.h"
#include "game/cutscene/cutscene_stream.h"
#include "game/lighting/shadow_volume.h"
#include "game/main/frame_time.h"

/* Placement loader: walks the entry and command records of one file.
   Field names are inferred from use. */

/* File header: 16 bytes of halfwords. */
typedef struct {
    unsigned short id;
    short room;
    short entryCount;
    short hasModel;
    short hasExtra;
    short reserved[2];
    short variant;
} Header;
/* One command; its size is counted in 16-byte units. */
typedef struct {
    short kind;
    short value[2];
    short size;
    short reserved[4];
} Command;
/* Entry record, followed by its transform and a list of commands. */
typedef struct {
    int name;
    short kind;
    short commandCount;
    int reserved[2];
} Entry;
typedef struct {
    short id;
    short room;
    short entryCount;
    short state;
    short flags;
    short padding;
    float nearLimit;
    float farLimit;
    short active;
    short timer;
    short option;
    short count;
    short mode;
    short override;
    Vector position;
    Vector rotation;
    Vector scale;
    const Header *data;
    struct Transform *transforms;
} Placement;

struct Transform {
    Matrix local;
    Matrix world;
};
typedef struct {
    unsigned char header[0x30];
    float position[4];
    unsigned char recalc[8];
} Anchor;
/* Inferred VIF builder. Input must contain complete groups with
 * valid indices, packet counts and space for every emitted tag. */
typedef struct { short flags,kind,count,length,extra[4]; } Header_173540;
typedef struct { int flags; short id,count; int misc[2]; } Group;
typedef struct { char data[0x64]; unsigned *packet; Header_173540 *source; char tail[20]; } Part;
typedef struct { int data[6]; short flags; char other[0x36]; Header_173540 *stream; Part *parts; } Model;
typedef struct { unsigned *base,*current; } Queue;
typedef struct {
    unsigned int code;
    unsigned int address;
    union {
        unsigned int word[2];
        unsigned long long both;
    } data;
} Packet;
typedef struct {
    unsigned char before_address[0x64];
    unsigned int address;
    unsigned int unknown;
    Packet *header;
    unsigned char reserved[0x10];
} Item;
typedef struct {
    short unknown, id, count;
    unsigned char before_items[0x4e];
    Item *items;
} Source;
typedef struct {
    unsigned int unknown;
    Packet *current;
} Output;
typedef struct {
    short id;
    short index[32];
} PatchList;
typedef float Vector_173f90[4] __attribute__((aligned(16)));
typedef struct { Vector_173f90 row[4]; } Matrix_173f90;
typedef struct { short pair[4][2]; } PairTable;
typedef struct {
    char reserved[0x60];
    PairTable pairs;
} Parameters;
typedef struct {
    Matrix_173f90 transform;
    Vector_173f90 position;
    float scale;
    int entry;
    float weight;
    char reserved[0xc];
    const Parameters *parameters;
    char tail[0x14];
} Item_173f90;
typedef struct {
    short id;
    short keys[16];
    short values[16];
} Mapping;
typedef struct { short unknown, id; } Group_173f90;
typedef struct {
    char reserved[0x6c];
    const Group_173f90 *background_casters[4];
} GlobalContext;
typedef struct {
    char reserved0[4];
    short count;
    char reserved1[6];
    float scale;
    float weight;
    char reserved2[2];
    short entry;
    char reserved3[0x3c];
    Item_173f90 *items;
} Context;
typedef struct {
    Matrix_173f90 transform;
    Vector_173f90 position;
    float scale;
    int entry;
    char reserved[0x10];
    const Parameters *parameters;
    char tail[0x14];
} Item_1742a0;
typedef struct {
    char reserved0[4];
    short count;
    char reserved1[6];
    float scale;
    char reserved2[6];
    short entry;
    char reserved3[0x3c];
    Item_1742a0 *items;
} Context_1742a0;

extern void debug_printf(const char *, ...);
extern void sceVu0TransMatrix(void *, const Matrix *, const float *);
extern void sceVu0CopyVector(Vector *, const Vector *);
extern void sceVu0CopyMatrix(void *, const void *);
extern void sceVu0UnitMatrix(Matrix *);
extern void character_get_joint_matrix(Anchor *, unsigned int, int, unsigned int);
extern void shadow_data_store_background_sizes(Placement *, const Header *);
extern int background_part_copy_base_matrix(int, Item_173f90 *);
extern const char shadow_background_no_move_matrix_text[];
extern const Mapping shadow_moved_background_parts[4];
extern const PatchList shadow_hidden_background_parts[4];
extern const GlobalContext shadow_state;
extern float shadow_cutscene_3_part_offset;
extern float shadow_cutscene_3_part_offset_y;
extern float shadow_cutscene_3_part_offset_z;

void shadow_background_init(Placement *object, const Header *data, int unused,
                  int override, const Vector *position, const Vector *rotation,
                  const Vector *scale)
{
    Header header;
    Entry entry;
    Command command;
    Matrix bias;
    Anchor anchor;
    const char *cursor;
    int stage;
    int i;
    int previousRoom, currentRoom;

    cursor = (const char *)data;
    stage = cutscene_get_id();
    object->data = data;
    header = *data;
    object->id = header.id;
    if (header.room != 0) {
        object->room = header.room;
    } else {
        shadow_get_stage_and_room(&previousRoom, &currentRoom);
        object->room = currentRoom;
    }
    object->entryCount = header.entryCount;
    object->state = 0;
    object->flags = 0;
    object->nearLimit = 6000.0f;
    object->farLimit = 10000.0f;
    object->active = 1;
    object->timer = 0;
    object->option = 0;
    object->count = 0;
    object->mode = 0;
    cursor += 0x10;
    i = -1;

    for (; header.entryCount != 0; --header.entryCount) {
        i++;
        entry = *(const Entry *)cursor;
        cursor += 0x60;
        command = *(const Command *)cursor;
        sceVu0CopyMatrix(&object->transforms[i], cursor - 0x40);
        if (stage == 3) {
            float time = cutscene_get_frame();
            if (time == 0.0f)
                time = cutscene_stream_get_frame();
            if (time == 10.0f || time == 1070.0f) {
                shadow_cutscene_3_part_offset_y = 0.0f;
                shadow_cutscene_3_part_offset = -101800.703125f;
                shadow_cutscene_3_part_offset_z = -22500.0f;
            } else if (time == 339.0f) {
                shadow_cutscene_3_part_offset_y = 400.0f;
                shadow_cutscene_3_part_offset_z = -22500.0f;
            }
            if (header.variant == 1 &&
                ((time > 100.0f && time < 300.0f) ||
                 (time > 410.0f && time < 440.0f) ||
                 (time > 1070.0f && time < 1210.0f))) {
                shadow_cutscene_3_part_offset_z += 30.0f * (200.0f * frame_get_seconds());
                sceVu0UnitMatrix(&bias);
                sceVu0TransMatrix(&object->transforms[i], &bias, &shadow_cutscene_3_part_offset);
            }
        }

        cursor += command.size * 16;
        --entry.commandCount;
        while (entry.commandCount != 0) {
            command = *(const Command *)cursor;
            cursor += command.size * 16;
            --entry.commandCount;
        }
    }

    object->override = override;
    if (stage == 0 && object->override == 0) {
        character_get_joint_matrix(&anchor, 0x100, 0, 4);
        if (sh3_distance3(position->v, anchor.position) < 200.0f)
            sceVu0CopyVector(&object->position, (const Vector *)anchor.position);
        else
            sceVu0CopyVector(&object->position, position);
    } else {
        sceVu0CopyVector(&object->position, position);
    }

    sh3_copy_quad(&object->rotation, rotation);
    sh3_copy_quad(&object->scale, scale);
    if (object->scale.v[0] > 0.5f)
        object->scale.v[0] = 0.5f;

    object->scale.v[2] = 5000.0f;
    header = *data;
    if (header.hasModel == 0 && header.hasExtra == 0)
        shadow_data_store_background_sizes(object, data);
}

void shadow_background_build_packets(Model *m, Queue *q, float unused3)
{
    Header_173540 header;
    Group group;
    Header_173540 block;
    unsigned *p=q->current;
    Header_173540 *data=m->stream;
    unsigned *first=p;
    header=*data;
    ++data;
    while(header.count) {
        group=*(Group *)data;
        m->parts[group.id].source=data;
        m->parts[group.id].packet=p;
        p[0]=0x30000004;
        p[1]=(unsigned)(data+1)&0x7fffffff;
        p[2]=0x01000101;
        p[3]=0x6d080000;
        p[4]=0x30000006;
        p[5]=(unsigned)&m->parts[group.id]&0x7fffffff;
        p[6]=0x01000101;
        p[7]=0x6c060006;
        p[8]=0x10000000;
        p[9]=0;
        p[10]=0x14000000;
        p[11]=0x11000000;
        p+=12;
        data+=6;
        shadow_stats_add_background_packet_tags(48,m);
        while(group.count) {
            block=*data;
            if(block.kind==1 || block.kind==2) {
                p[0]=0x30000002;
                p[1]=(unsigned)data;
                p[2]=0x01000101;
                p[3]=0x6d048000;
                p[4]=(block.length-2)|0x30000000;
                p[5]=(unsigned)(data+2);
                p[6]=0x01000102;
                p[7]=((block.count-3)<<16)|0x6d008005;
                p[8]=0x10000000;
                p[9]=0;
                p[10]=0;
                p[11]=0x17000000;
                p+=12;
                shadow_stats_add_background_packet_tags(48,m);
                if(block.kind==2)m->flags=1;
            }
            else if(block.kind==5 || block.kind==6) {
                p[0]=block.length|0x30000000;
                p[1]=(unsigned)data;
                p[2]=0x01000203;
                p[3]=((block.count+1)<<16)|0x6d008000;
                p[4]=0x10000000;
                p[5]=0;
                p[6]=0;
                p[7]=0x17000000;
                p+=8;
                shadow_stats_add_background_packet_tags(32,m);
            } else if(block.kind==3 || block.kind==4) {
                p[0]=0x30000001;
                p[1]=(unsigned)data;
                p[2]=0x01000101;
                p[3]=0x6d028000;
                p[4]=0x30000001;
                p[5]=(unsigned)(data+1);
                p[6]=0x01000203;
                p[7]=0x6d028002;
                p[8]=(block.length-2)|0x30000000;
                p[9]=(unsigned)(data+2);
                p[10]=0x01000102;
                p[11]=((block.count-3)<<16)|0x6d008005;
                p[12]=0x10000000;
                p[13]=0;
                p[14]=0;
                p[15]=0x17000000;
                p+=16;
                shadow_stats_add_background_packet_tags(64,m);
                if(block.kind==4)m->flags=1;
            }
            data+=block.length;
            --group.count;
        }
        p[0]=0x60000000;
        p[1]=0;
        p[2]=0;
        p[3]=0;
        p+=4;
        --header.count;
        shadow_stats_add_background_packet_tags(16,m);
    }
    q->current=p;
    shadow_stats_add_background_packets(((char *)p-(char *)first)/16*16);
}

void shadow_background_build_packets_dir(Model *m,Queue *q)
{
    Header_173540 header;
    Group group;
    Header_173540 block;
    unsigned *p=q->current;
    Header_173540 *data=m->stream;
    header=*data;
    ++data;
    while(header.count) {
        group=*(Group *)data;
        m->parts[group.id].source=data;
        m->parts[group.id].packet=p;
        p[0]=0x30000004;
        p[1]=(unsigned)(data+1)&0x7fffffff;
        p[2]=0x01000101;
        p[3]=0x6d080000;
        p[4]=0x30000006;
        p[5]=(unsigned)&m->parts[group.id]&0x7fffffff;
        p[6]=0x01000101;
        p[7]=0x6c060006;
        p[8]=0x10000000;
        p[9]=0;
        p[10]=0x14000000;
        p[11]=0x11000000;
        p+=12;
        data+=6;
        shadow_stats_add_background_packet_tags(48,m);
        while(group.count) {
            block=*data;
            if(block.kind==1 || block.kind==2) {
                p[0]=0x30000002;
                p[1]=(unsigned)data;
                p[2]=0x01000101;
                p[3]=0x6d048000;
                p[4]=(block.length-2)|0x30000000;
                p[5]=(unsigned)(data+2);
                p[6]=0x01000102;
                p[7]=((block.count-3)<<16)|0x6d008005;
                p[8]=0x10000000;
                p[9]=0;
                p[10]=0;
                p[11]=0x17000000;
                p+=12;
                shadow_stats_add_background_packet_tags(48,m);
                if(block.kind==2)m->flags=1;
            }
            if(block.kind==5 || block.kind==6) {
                p[0]=block.length|0x30000000;
                p[1]=(unsigned)data;
                p[2]=0x01000203;
                p[3]=((block.count+1)<<16)|0x6d008000;
                p[4]=0x10000000;
                p[5]=0;
                p[6]=0;
                p[7]=0x17000000;
                p+=8;
                shadow_stats_add_background_packet_tags(32,m);
            } else if(block.kind==3 || block.kind==4) {
                p[0]=0x30000001;
                p[1]=(unsigned)data;
                p[2]=0x01000101;
                p[3]=0x6d028000;
                p[4]=0x30000001;
                p[5]=(unsigned)(data+1);
                p[6]=0x01000203;
                p[7]=0x6d028002;
                p[8]=(block.length-2)|0x30000000;
                p[9]=(unsigned)(data+2);
                p[10]=0x01000102;
                p[11]=((block.count-3)<<16)|0x6d008005;
                p[12]=0x10000000;
                p[13]=0;
                p[14]=0;
                p[15]=0x17000000;
                p+=16;
                shadow_stats_add_background_packet_tags(64,m);
                if(block.kind==4)m->flags=1;
            }
            data+=block.length;
            --group.count;
        }
        p[0]=0x60000000;
        p[1]=0;
        p[2]=0;
        p[3]=0;
        p+=4;
        shadow_stats_add_background_packet_tags(16,m);
        --header.count;
    }
    q->current=p;
}

/* Packet fields and the meaning of the patch table are provisional. */
void shadow_background_build_call_chain(Source *source, Output *out)
{
    int i;
    Packet *first_item;
    Packet *current = out->current;
    int count = 0;
    Packet *start = current;
    int j, item_offset, list_offset;

    current->code = 0x30000003;
    current->address = ((unsigned int)((unsigned char *)source + 0x20)) & 0x7fffffffu;
    current->data.word[0] = 0x01000101;
    current->data.word[1] = 0x6c03000c;
    first_item = ++current;
    shadow_stats_add_background_chain_tags(16, source);

    for (i = 0; i < source->count; ++i) {
        unsigned int address;
        Item *item;
        Item *base = source->items;
        item = &base[i];
        address = item->address;
        ++count;
        item->header = current;
        current->code = 0x50000000;
        current->address = address;
        current->data.word[0] = 0;
        current->data.word[1] = 0x11000000;
        ++current;
        shadow_stats_add_background_chain_tags(16, source);
    }

    current->code = 0x70000000;
    current->address = 0;
    current->data.both = 0;
    shadow_stats_add_background_chain((((unsigned char *)current - (unsigned char *)start) / 16) * 16);

    for (i = 0, list_offset = 0; i < 4; ++i, list_offset += sizeof(PatchList)) {
        const PatchList *list = (const PatchList *)((const unsigned char *)shadow_hidden_background_parts + list_offset);
        if (source->id != list->id)
            continue;
        for (j = 0, item_offset = 0; j < 32; ++j, item_offset += sizeof(short)) {
            const unsigned char *entry = (const unsigned char *)list + item_offset;
            const short *index = (const short *)(entry + sizeof(list->id));
            if (*index == -1)
                break;
            if (*index < count)
                first_item[*index].code = 0x10000000;
            first_item[*index].address = 0;
            first_item[*index].data.word[0] = 0;
            first_item[*index].data.word[1] = 0;
        }
    }
    out->current = current;
}

void shadow_background_update(Context *context, const Vector_173f90 *position)
{
    int i, group, slot;

    cutscene_get_id();
    if (0.0f == cutscene_get_frame())
        cutscene_stream_get_frame();

    for (i = 0; i < 4; ++i) {
        if (shadow_moved_background_parts[i].id == -1)
            break;
        for (group = 0; group < 4; ++group) {
            if (shadow_state.background_casters[group] != 0 && shadow_state.background_casters[group]->id == shadow_moved_background_parts[i].id) {
                for (slot = 0; slot < 16; ++slot) {
                    if (shadow_moved_background_parts[i].keys[slot] == -1)
                        break;
                    if (!background_part_copy_base_matrix(shadow_moved_background_parts[i].values[slot], &context->items[shadow_moved_background_parts[i].keys[slot]]))
                        debug_printf(shadow_background_no_move_matrix_text);
                }
            }
        }
    }
    for (i = 0; i < context->count; ++i) {
        Matrix_173f90 inverse;
        PairTable pairs = context->items[i].parameters->pairs;

        sh3_rigid_inverse(&inverse, &context->items[i].transform);
        sh3_vu_transform4(&context->items[i].position, &inverse, position);
        if (pairs.pair[0][1] == 3) {
            if (context->scale < 8000.0f)
                context->items[i].scale = 8000.0f;
            else
                context->items[i].scale = context->scale;
        } else if (pairs.pair[0][1] == 4) {
            if (context->scale < 10000.0f)
                context->items[i].scale = 10000.0f;
            else
                context->items[i].scale = context->scale;
        } else {
            context->items[i].scale = context->scale;
        }
        context->items[i].entry = context->entry;
        context->items[i].weight = context->weight;
    }
}

/* Raises the listed items, then recomputes each item's local position. */
void shadow_background_update_directional(Context_1742a0 *context, const Vector_173f90 *position)
{
    int i;
    int group;
    int slot;
    Matrix_173f90 inverse;
    PairTable pairs;

    for (i = 0; i < 4; i++) {
        if (shadow_moved_background_parts[i].id == -1)
            break;
        for (group = 0; group < 4; group++) {
            if (shadow_state.background_casters[group] != 0 && shadow_state.background_casters[group]->id == shadow_moved_background_parts[i].id) {
                for (slot = 0; slot < 16; slot++) {
                    if (shadow_moved_background_parts[i].keys[slot] == -1)
                        break;
                    context->items[shadow_moved_background_parts[i].keys[group]].transform.row[3][0] += 500.0f;
                }
            }
        }
    }

    for (i = 0; i < context->count; i++) {
        pairs = context->items[i].parameters->pairs;
        sh3_rigid_inverse(&inverse, &context->items[i].transform);
        sh3_vu_transform4(&context->items[i].position, &inverse, position);
        if (pairs.pair[0][1] == 3) {
            if (context->scale < 8000.0f)
                context->items[i].scale = 8000.0f;
            else
                context->items[i].scale = context->scale;
        } else if (pairs.pair[0][1] == 4) {
            if (context->scale < 10000.0f)
                context->items[i].scale = 10000.0f;
            else
                context->items[i].scale = context->scale;
        } else {
            context->items[i].scale = context->scale;
        }
        context->items[i].entry = context->entry;
    }
}
