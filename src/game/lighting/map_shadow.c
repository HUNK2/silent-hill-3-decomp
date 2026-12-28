/* lighting/map_shadow: 0x0020f190 to 0x00210500. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/ee-rigid-v1.h"
#include "ps2-helpers/vu-components-v1.h"
#include "ps2-helpers/vu-transform-v1.h"
#include "game/lighting/map_shadow.h"
#include "game/cutscene/cutscene_play.h"
#include "game/cutscene/cutscene_stream.h"
#include "game/lighting/shadow_settings.h"
#include "game/lighting/shadow_volume.h"
#include "game/memory/work_buffers.h"
#include "game/stage/scene_environment.h"
#include "game/unknown/room_height_overrides.h"

typedef struct Header Header;

typedef struct {
    char pad0[0x44];
    void *child;
} Item;
typedef struct {
    short object_count;
    short has_objects;
    short second_pass_is_enabled;
    short pad06;
    Item *objects[4];
} S20f2c0;
/* Provisional packet fields and item layout, based on 0020fac0 and 0020fc50. */
/* Layout inferred from packet strides and DMA words. */
struct Header {
    short fields[8];
};
typedef struct {
    unsigned char reserved[0x44];
    void *items;
    unsigned char extra[8];
} Slot;
typedef struct {
    short object_count, has_objects, reserved[2];
    Slot *slots[5];
} Queue;
typedef struct {
    unsigned char pad0[0x4];
    short second_pass_is_enabled;
    short f6;
    int objects[4];
} State;

typedef struct { Vector matrix[4]; char other[64]; } Item_20f8a0;
typedef struct {
    short kind;
    float size, range;
    short id, count;
    Vector position, a, b;
    Header *input;
    Item_20f8a0 *items;
} Object;
/* Packet field meanings and the unused first argument are provisional. */
typedef struct { short x[8]; } S8;
typedef struct { float x; short s[2]; float y, z; } H16;
typedef struct { char fields[100]; unsigned *packet; Vec4 *data; char tail[20]; } Item_20fc50;
typedef struct { char fields[64]; Vec4 *input; Item_20fc50 *items; } Object_20fc50;
typedef struct { unsigned flags; unsigned *cursor; } Output;
typedef struct {
    unsigned int w0;
    unsigned int w1;
    unsigned long long w23;
} DmaTag;
typedef struct {
    int unk0;
    DmaTag *cur;
} DmaBuf;
typedef struct {
    unsigned char pad0[0x64];
    unsigned int ref;
    unsigned int unk68;
    DmaTag *tag;
    unsigned char pad70[0x10];
} Item_20fef0;
typedef struct {
    unsigned char pad0[0xE];
    short count;
    unsigned char pad10[0x34];
    Item_20fef0 *items;
} Obj;

typedef struct {
    Matrix transform;
    Vector camera;
    float parameter;
    int key;
    float value;
    char reserved[0x24];
} Record_20ffa0;
typedef struct {
    short key, reserved;
    float parameter, value;
    short scene, count;
    Vector point;
    char padding[0x24];
    Record_20ffa0 *records;
} Context;
typedef struct {
    short room_number;
    short record_indexes[8];
    short numbers[8];
} SceneNodes;
typedef struct { short room_number, record_indexes[8], numbers[8]; } Table;

extern void sceVu0CopyMatrix(void *,void *);
extern float sinf(float);
extern void shadow_packets_init_map_block(void *);
extern void shadow_packets_set_map_block(int *, int *);
extern void shadow_packets_write_map_upload(void *,void *,void *);
extern void shadow_buffer_init(void *, void *);
extern void shadow_buffer_rewind(void *);
extern void shadow_get_spot_light(float *,float *,float *);
extern void camera_get_position(float *);
extern void *heap_create(void *, int);
extern void *heap_alloc(void *, int);
extern void heap_free(void *);
extern int background_part_copy_base_matrix(int, Matrix *);
extern int shadow_get_view_matrix(float *);
extern int shadow_get_view_clip_matrix(float *);
extern int shadow_get_world_clip_matrix(float *);
extern void shadow_get_clip_screen_matrix(float *);
extern int map_shadow_add(const Header *header, int kind, const void *position, const void *basis, float size);
extern void map_shadow_init_object(Object *object, Header *src, int kind, float size, Vector *pos, Vector *a, Vector *b);
extern void map_shadow_build_part_packets(Object_20fc50 *object, Output *out);
extern void map_shadow_build_call_chain(Obj *arg0, DmaBuf *arg1);
extern void map_shadow_update_object(Context *ctx);
extern char map_shadow_microprogram[];
extern char map_shadow_second_pass_microprogram[];
extern int map_shadow_second_pass_is_allowed;
extern int map_shadow_cutscene_66_moved_record_index;
extern float map_shadow_cutscene_66_rest_offset_x;
extern float map_shadow_cutscene_66_rest_offset_y;
extern float map_shadow_cutscene_66_rest_offset_z;
extern float map_shadow_cutscene_66_late_offset_y;
extern float map_shadow_cutscene_66_late_offset_z;
extern float map_shadow_shake_phase;
extern float map_shadow_shake_amplitude;
extern Vector map_shadow_cutscene_66_base_offset;
extern short map_shadow_moved_part_table_alt[9];
extern short map_shadow_moved_record_index_1;
extern short map_shadow_moved_record_index_2;
extern short map_shadow_moved_record_index_3;
extern short map_shadow_moved_record_index_4;
extern short map_shadow_moved_record_index_5;
extern short map_shadow_moved_record_index_6;
extern short map_shadow_moved_record_index_7;
extern short map_shadow_moved_part_numbers_alt[8];
extern short map_shadow_moved_part_number_1;
extern short map_shadow_moved_part_number_2;
extern short map_shadow_moved_part_number_3;
extern short map_shadow_moved_part_number_4;
extern short map_shadow_moved_part_number_5;
extern short map_shadow_moved_part_number_6;
extern short map_shadow_moved_part_number_7;
extern int map_shadow_view_snapshot;
extern int map_shadow_view_snapshot;
extern float map_shadow_snapshot_camera_position[];
extern float map_shadow_snapshot_view_direction[];
extern float map_shadow_snapshot_view_width;
extern float map_shadow_snapshot_view_height;
extern float map_shadow_snapshot_view_matrix[];
extern float map_shadow_snapshot_screen_matrix[];
extern float map_shadow_snapshot_view_clip_matrix[];
extern float map_shadow_snapshot_world_screen_matrix[];
extern float map_shadow_snapshot_world_clip_matrix[];
extern float map_shadow_snapshot_clip_screen_matrix[];
extern int map_shadow_heap;
extern unsigned char map_shadow_part_packet_memory[];
extern unsigned char map_shadow_chain_memory[];
extern unsigned char map_shadow_heap_memory[];
extern char map_shadow_second_pass_packet_block[];
extern int map_shadow_second_pass_packet_block_alt;
extern char map_shadow_packet_block[];
extern int map_shadow_packet_block_alt;
extern short map_shadow_has_objects;
extern short map_shadow_second_pass_is_enabled;
extern int map_shadow_second_object;
extern int map_shadow_third_object;
extern int map_shadow_fourth_object;
extern unsigned char map_shadow_part_packet_buffer[];
extern char map_shadow_part_packet_buffer_alt;
extern char map_shadow_chain_buffer_alt;

void map_shadow_init(void)
{
    extern short map_shadow_state;
    extern int map_shadow_objects;
    extern short map_shadow_moved_part_table;
    extern short map_shadow_moved_record_indexes;
    extern short map_shadow_moved_part_numbers;
    extern unsigned char map_shadow_chain_buffer[];
    map_shadow_view_snapshot = 0;
    map_shadow_state = 0;
    map_shadow_second_pass_is_enabled = 1;
    map_shadow_has_objects = 0;
    map_shadow_objects = 0;
    map_shadow_second_object = 0;
    map_shadow_third_object = 0;
    map_shadow_fourth_object = 0;
    map_shadow_heap = (int)heap_create((void *)((int)map_shadow_heap_memory), 0x1400);
    shadow_buffer_init((void *)((int)map_shadow_chain_buffer), (void *)((int)map_shadow_chain_memory));
    shadow_buffer_init((void *)((int)map_shadow_part_packet_buffer), (void *)((int)map_shadow_part_packet_memory));
    map_shadow_moved_part_table = 0xffff;
    map_shadow_moved_record_indexes = 0xffff;
    map_shadow_moved_part_numbers = 0xffff;
    map_shadow_moved_record_index_1 = 0xffff;
    map_shadow_moved_part_number_1 = 0xffff;
    map_shadow_moved_record_index_2 = 0xffff;
    map_shadow_moved_part_number_2 = 0xffff;
    map_shadow_moved_record_index_3 = 0xffff;
    map_shadow_moved_part_number_3 = 0xffff;
    map_shadow_moved_record_index_4 = 0xffff;
    map_shadow_moved_part_number_4 = 0xffff;
    map_shadow_moved_record_index_5 = 0xffff;
    map_shadow_moved_part_number_5 = 0xffff;
    map_shadow_moved_record_index_6 = 0xffff;
    map_shadow_moved_part_number_6 = 0xffff;
    map_shadow_moved_record_index_7 = 0xffff;
    map_shadow_moved_part_number_7 = 0xffff;
}

void map_shadow_reset(void) {
    extern S20f2c0 map_shadow_state;
    int i;

    map_shadow_view_snapshot = 0;
    map_shadow_state.object_count = 0;
    map_shadow_state.second_pass_is_enabled = 1;
    map_shadow_state.has_objects = 0;
    for (i = 0; i < 4; i++) {
        if (map_shadow_state.objects[i] != 0) {
            heap_free(map_shadow_state.objects[i]->child);
            map_shadow_state.objects[i]->child = 0;
            heap_free(map_shadow_state.objects[i]);
            map_shadow_state.objects[i] = 0;
        }
    }
    shadow_buffer_rewind(&map_shadow_part_packet_buffer_alt);
    shadow_buffer_rewind(&map_shadow_chain_buffer_alt);
    map_shadow_moved_part_table_alt[0] = -1;
    for (i = 0; i < 8; i++) {
        map_shadow_moved_part_table_alt[i + 1] = -1;
        map_shadow_moved_part_numbers_alt[i] = -1;
    }
}

int map_shadow_add(const Header *header, int kind, const void *position, const void *basis, float size)
{
    extern Queue map_shadow_state;
    extern Slot *map_shadow_objects[5];
    Header copy;
    char extra[16];
    int i, count;
    Slot **slot;

    if (map_shadow_state.object_count >= 4)
        return 0;
    copy = *header;
    count = copy.fields[2];
    i = 0;
    if (count <= 0)
        return 0;

    {
        int offset = 0;
scan:
        if (((Queue *)((char *)&map_shadow_state + offset))->slots[0] != 0) {
            ++i;
            offset += sizeof(Slot *);
            if (i <= 4)
                goto scan;
        }
    }
    if (i == 4)
        return 0;

    {
        Slot *allocated = heap_alloc((void *)map_shadow_heap, 0x50);
        slot = &map_shadow_objects[i];
        *slot = allocated;
    }
    (*slot)->items = heap_alloc((void *)map_shadow_heap, count << 7);
    ++map_shadow_state.object_count;
    map_shadow_init_object((Object *)*slot, (Header *)header, kind, size, (Vector *)position, (Vector *)basis, (Vector *)extra);
    map_shadow_state.has_objects = 1;
    /* The original sets no result here, and its only caller ignores it. */
}

int map_shadow_build(void)
{
    extern int map_shadow_chain_buffer;
    extern struct { short object_count, has_objects, second_pass_is_enabled, flags; void *objects[4]; int part_packet_buffer[2]; } map_shadow_state;
    int i;
    float a[4], vec[4], c[4];
    float *b;
    if (!map_shadow_view_snapshot) {
        camera_get_position(map_shadow_snapshot_camera_position);
        scene_get_view_direction(map_shadow_snapshot_view_direction);
        map_shadow_snapshot_view_width = shadow_get_view_width();
        map_shadow_snapshot_view_height = shadow_get_view_height();
        shadow_get_view_matrix(map_shadow_snapshot_view_matrix);
        shadow_get_screen_matrix(map_shadow_snapshot_screen_matrix);
        shadow_get_view_clip_matrix(map_shadow_snapshot_view_clip_matrix);
        shadow_get_world_screen_matrix(map_shadow_snapshot_world_screen_matrix);
        shadow_get_world_clip_matrix(map_shadow_snapshot_world_clip_matrix);
        shadow_get_clip_screen_matrix(map_shadow_snapshot_clip_screen_matrix);
        map_shadow_view_snapshot++;
    }
    b = vec;
    shadow_get_spot_light(a,b,c);
    for (i = 0; i < 4; ++i)
        if (map_lv_is_loaded(i)) map_shadow_add((Header *)map_lv_get_data(0),1,a,b,c[2]);
    if (!map_shadow_state.has_objects) return 0;
    for (i = 0; i < 4; ++i)
        if (map_shadow_state.objects[i]) map_shadow_apply_room_override(map_shadow_state.objects[i]);
    shadow_packets_init_map_block(map_shadow_packet_block);
    shadow_packets_write_map_upload(map_shadow_packet_block,&map_shadow_chain_buffer,map_shadow_microprogram);
    for (i = 0; i < 4; ++i)
        if (map_shadow_state.objects[i]) {
            map_shadow_build_part_packets((Object_20fc50 *)(map_shadow_state.objects[i]),(Output *)map_shadow_state.part_packet_buffer);
            map_shadow_build_call_chain((Obj *)(map_shadow_state.objects[i]),(DmaBuf *)&map_shadow_chain_buffer);
        }
    if (map_shadow_second_pass_is_allowed && map_shadow_state.second_pass_is_enabled) {
        shadow_packets_init_map_block(map_shadow_second_pass_packet_block);
        shadow_packets_write_map_upload(map_shadow_second_pass_packet_block,&map_shadow_chain_buffer,map_shadow_second_pass_microprogram);
        for (i = 0; i < 4; ++i)
            if (map_shadow_state.objects[i]) map_shadow_build_call_chain((Obj *)(map_shadow_state.objects[i]),(DmaBuf *)&map_shadow_chain_buffer);
    }
    map_shadow_update();
    return map_shadow_chain_buffer;
}

void map_shadow_update(void) {
    extern State map_shadow_state;
    int i;
    shadow_packets_set_map_block(&map_shadow_packet_block_alt, &map_shadow_view_snapshot);
    for (i = 0; i < 4; i++) {
        if (map_shadow_state.objects[i] != 0) {
            map_shadow_update_object((Context *)map_shadow_state.objects[i]);
        }
    }
    if (map_shadow_state.second_pass_is_enabled != 0) {
        shadow_packets_set_map_block(&map_shadow_second_pass_packet_block_alt, &map_shadow_view_snapshot);
    }
}

void map_shadow_init_object(Object *object, Header *src, int kind, float size, Vector *pos, Vector *a, Vector *b)
{
    Header *p = src;
    int i = -1;
    Header head;
    Vec4 rec;
    Header block;
    int first, second;
    object->input = src;
    object->kind = kind;
    object->size = size;
    object->range = 100000.0f;
    object->position = *pos;
    object->position.v[3] = 1.0f;
    object->a = *a;
    object->b = *b;
    head = *p;
    shadow_get_stage_and_room(&first, &second);
    object->id = second;
    object->count = head.fields[2];
    ++p;
    while (head.fields[2]) {
        ++i;
        rec = *(Vec4 *)p;
        p += 6;
        block = *p;
        sceVu0CopyMatrix(&object->items[i], p-4);
        p += block.fields[3];
        --((short *)&rec)[3];
        while (((short *)&rec)[3]) {
            block = *p;
            p += block.fields[3];
            --((short *)&rec)[3];
        }
        --head.fields[2];
    }
    head = *src;
    if (!head.fields[3] && !head.fields[4]) map_shadow_calc_packet_sizes((int)object, (char *)src);
}

void map_shadow_calc_packet_sizes(int dummy, char *a1) {
    char *a0 = a1;
    int a2 = 0;
    int a3 = 0;
    S8 s = *(S8 *)a0;
    a0 += 0x10;
    a3++;
    while (s.x[2] != 0) {
        H16 h = *(H16 *)a0;
        a2 += 3;
        a0 += 0x60;
        while (h.s[1] != 0) {
            S8 g = *(S8 *)a0;
            if (g.x[1] == 1 || g.x[1] == 2) {
                a2 += 3;
            } else if (g.x[1] == 5 || g.x[1] == 6) {
                a2 += 2;
            } else if (g.x[1] == 3 || g.x[1] == 4) {
                a2 += 4;
            }
            a0 += g.x[3] * 0x10;
            h.s[1]--;
        }
        a2 += 1;
        a3 += 1;
        s.x[2]--;
    }
    *(short *)(a1 + 6) = a2 << 4;
    *(short *)(a1 + 8) = a3 << 4;
}

void map_shadow_build_part_packets(Object_20fc50 *object, Output *out)
{
    unsigned *p = out->cursor; Vec4 *src = object->input;
    Header head = *(Header *)src++;
    Vec4 rec;
    Header block;
    while (head.fields[2]) {
        int index;
        rec = *src;
        index = ((short *)&rec)[2];
        object->items[index].data = src;
        object->items[index].packet = p;
        p[0] = 0x30000004;
        p[1] = (unsigned)(src+1) & 0x7fffffff;
        src += 6;
        p[2] = 0x01000101;
        p[3] = 0x6d080000;
        p[4] = 0x30000006;
        p[5] = (unsigned)&object->items[index] & 0x7fffffff;
        p[6] = 0x01000101;
        p[7] = 0x6c060006;
        p[8] = 0x10000000;
        p[9] = 0;
        p[10] = 0x14000000;
        p[11] = 0x11000000;
        p += 12;
        while (((short *)&rec)[3]) {
            block = *(Header *)src;
            if (block.fields[1] == 1 || block.fields[1] == 2) {
                p[0] = 0x30000002;
                p[1] = (unsigned)src;
                p[2] = 0x01000101;
                p[3] = 0x6d048000;
                p[4] = 0x30000000 | (block.fields[3] - 2);
                p[5] = (unsigned)(src+2);
                p[6] = 0x01000102;
                p[7] = 0x6d008005 | ((block.fields[2] - 3) << 16);
                p[8] = 0x10000000;
                p[9] = 0;
                p[10] = 0;
                p[11] = 0x17000000;
                p += 12;
            }
            src += block.fields[3];
            --((short *)&rec)[3];
        }
        p[0] = 0x60000000;
        p[1] = 0; p[2] = 0; p[3] = 0;
        p += 4;
        --head.fields[2];
    }
    out->cursor = p;
}

void map_shadow_build_call_chain(Obj *arg0, DmaBuf *arg1) {
    int i;
    DmaTag *t = arg1->cur;
    t->w0 = 0x30000003;
    t->w1 = (unsigned int)((unsigned char *)arg0 + 0x10) & 0x7FFFFFFF;
    ((unsigned int *)t)[2] = 0x01000101;
    ((unsigned int *)t)[3] = 0x6C03000C;
    t++;
    for (i = 0; i < arg0->count; i++) {
        unsigned int ref = arg0->items[i].ref;
        arg0->items[i].tag = t;
        t->w0 = 0x50000000;
        t->w1 = ref;
        ((unsigned int *)t)[2] = 0;
        ((unsigned int *)t)[3] = 0x11000000;
        t++;
    }
    t->w0 = 0x70000000;
    t->w1 = 0;
    t->w23 = 0;
    arg1->cur = t;
}

void map_shadow_update_object(Context *ctx)
{
    extern short map_shadow_state;
    extern SceneNodes map_shadow_moved_part_table;
    Matrix inverse;
    Vector correction;
    int offset;
    int sequence, i;
    float frame, timer;
    sequence = cutscene_get_id();
    timer = cutscene_get_frame();
    frame = (0.0f == timer) ? cutscene_stream_get_frame() : timer;
    if (map_shadow_state > 0) {

        offset = 0;
        if (map_shadow_moved_part_table.room_number == ctx->scene) {
            i = 0;
            do {
                SceneNodes *entry = (SceneNodes *)((char *)&map_shadow_moved_part_table + i);
                int index = entry->record_indexes[0];
                if (index == -1)
                    break;
                background_part_copy_base_matrix(entry->numbers[0], &ctx->records[index].transform);
                ++offset;
                i += sizeof(short);
            } while (offset < 8);
        }
        i = 0;
        offset = 0;
        for (; i < ctx->count; offset += sizeof(Record_20ffa0)) {
            if (sequence == 3 && ((!(frame <= 419.0f) && frame < 667.0f) ||
                                  (!(frame <= 1089.0f) && frame < 1300.0f))) {
                if (frame == 420.0f || frame == 1090.0f || frame == 1150.0f)
                    map_shadow_shake_amplitude = 9.0f;
                map_shadow_shake_amplitude -= 0.03f;
                if (map_shadow_shake_amplitude < 0.0f)
                    map_shadow_shake_amplitude = 0.0f;
                map_shadow_shake_phase += 0.104719765f;
                if (!(map_shadow_shake_phase <= 6.2831855f))
                    map_shadow_shake_phase -= 6.2831855f;
                ctx->point.v[0] += map_shadow_shake_amplitude * sinf(map_shadow_shake_phase);
            } else if (sequence == 0x42) {
                correction = map_shadow_cutscene_66_base_offset;
                if (i == map_shadow_cutscene_66_moved_record_index) {
                    if (!(frame <= 242.0f) && frame < 728.0f) {
                        correction.v[1] = 2000.0f;
                    } else if (!(frame <= 727.0f) && frame < 928.0f) {
                        correction.v[2] = -200.0f;
                    } else if (!(frame <= 927.0f) && frame < 1163.0f) {
                        correction.v[1] = -600.0f;
                        correction.v[2] = -700.0f;
                    } else if (!(frame <= 2192.0f) && frame < 2493.0f) {
                        correction.v[1] = map_shadow_cutscene_66_late_offset_y;
                        correction.v[2] = map_shadow_cutscene_66_late_offset_z;
                    } else {
                        correction.v[0] = map_shadow_cutscene_66_rest_offset_x;
                        correction.v[1] = map_shadow_cutscene_66_rest_offset_y;
                        correction.v[2] = map_shadow_cutscene_66_rest_offset_z;
                    }
                    {
                        Vector *position = &((Record_20ffa0 *)((char *)ctx->records + offset))->transform.row[3];
                        sh3_vec_add(position, &correction, position);
                    }
                }
            }
            sh3_rigid_inverse(&inverse, &((Record_20ffa0 *)((char *)ctx->records + offset))->transform);
            sh3_transform_vector(&ctx->point, &inverse, &((Record_20ffa0 *)((char *)ctx->records + offset))->camera);
            ++i;
            ((Record_20ffa0 *)((char *)ctx->records + offset))->parameter = ctx->parameter;
            ((Record_20ffa0 *)((char *)ctx->records + offset))->key = ctx->key;
            ((Record_20ffa0 *)((char *)ctx->records + offset))->value = ctx->value;
        }
    }
}

int map_shadow_claim_part_table(short arg0)
{
    extern short map_shadow_moved_part_table;
    extern short map_shadow_moved_record_indexes;
    extern short map_shadow_moved_part_numbers;
    int uVar1;

    if (map_shadow_moved_part_table == arg0) {
        uVar1 = 1;
    }
    else {
        uVar1 = 0;
        if (map_shadow_moved_part_table == -1) {
            uVar1 = 1;
            map_shadow_moved_record_indexes = 0xffff;
            map_shadow_moved_part_numbers = 0xffff;
            map_shadow_moved_part_table = arg0;
        }
    }
    return uVar1;
}

/* The observed callers reserve space and ignore the return after insertion. */
int map_shadow_move_part(short id, short key, short value)
{
    extern Table map_shadow_moved_part_table;
    extern short map_shadow_moved_record_indexes[8];
    extern short map_shadow_moved_part_numbers[8];
    int i;
    if (map_shadow_moved_part_table.room_number != id)
        return 0;
    for (i = 0; i < 8; ++i) {
        if (map_shadow_moved_part_table.record_indexes[i] == key)
            return 1;
        if (map_shadow_moved_part_table.record_indexes[i] == -1)
            break;
    }
    map_shadow_moved_record_indexes[i] = key;
    map_shadow_moved_part_numbers[i] = value;
    if (i < 7) {
        map_shadow_moved_record_indexes[i + 1] = -1;
        map_shadow_moved_part_numbers[i + 1] = -1;
    }
}
