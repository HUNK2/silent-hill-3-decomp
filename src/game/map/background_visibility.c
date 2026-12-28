/* map/background_visibility: 0x001a9b60 to 0x001ab190. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/vu-cross-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/map/background_visibility.h"
#include "game/map/background_node.h"
#include "game/map/map_part_flags.h"
#include "game/map/map_vu_program.h"
#include "game/stage/scene_environment.h"
#include "game/texture/background_texture.h"

typedef struct Block Block;
typedef struct Obj Obj;

/* Both 16-byte patterns are constant, with byte values 16 and 32. */

/* Average four points and snap to the 20000-unit grid. Negative axes
   are adjusted even at exact multiples, matching the signed division. */
typedef float VectorView[4];
typedef float Vector_1a9dd0[4] __attribute__((aligned(16)));
typedef Vector_1a9dd0 MatrixView[4];
typedef VectorView Matrix_1a9f80[4];
/* Initialize two DMA descriptors, flush their range and start the channel.
   The immediately preceding static wait routine polls the same channel
   register before and after starting the transfer. */
typedef struct { unsigned command; const void *address; unsigned long long extra; } Tag;
/* Each 16-byte command selects a map value or a visibility bit.
   These indices are assumed to be in the corresponding 64 or 32 entry range. */
typedef struct { unsigned char first[3], state, rest[4]; unsigned short index; unsigned char mode, data[5]; } Item;
typedef struct Group { Item *items; unsigned char fields[5], start; unsigned short end; struct Group *next; } Group;
typedef struct { unsigned char fields[24]; short count; } Params;
typedef struct {
    unsigned char state[0x76c];
    unsigned mask;
    unsigned char reserved[8];
    short enabled;
    unsigned char other[6], map[64];
} Object;
/* The two 4 KiB banks are in the EE scratchpad. */
typedef struct {
    unsigned char *current, *next;
    int fields[4], bank;
    unsigned char state[0x44];
    unsigned char buffers[2][4096];
} Work;
/* Quadword fields are opaque and require 16-byte alignment. */

struct Block {
    int unk0[16];
};
struct Obj {
    unsigned char pad0[16];
    int count;
    unsigned char pad14[44];
    int unk40[24];
    int unkA0[24];
    int unk100[24];
    Block unk160[24];
    unsigned char pad760[96];
    int unk7C0[8];
    int unk7E0[8];
    int unk800[8];
};
typedef struct {
    unsigned char pad0[0x764];
    void *f764;
    int f768;
    int f76c;
} Obj_1ab190;

extern void debug_printf(int *, int, int);
extern void SyncDCache(void *, void *);
extern int abs(int);
extern void sceVu0ApplyMatrix(VectorView, Matrix_1a9f80, VectorView);
extern void sceVu0MulMatrix(MatrixView *, const MatrixView *, const MatrixView *);
extern void sceVu0InversMatrix(MatrixView *, const MatrixView *);
extern void sceVu0AddVector(VectorView, VectorView, VectorView);
extern void sceVu0SubVector(float *, float *, const float *);
extern void sceVu0ScaleVector(VectorView, VectorView, float);
extern void sceVu0TransMatrix(MatrixView *, const MatrixView *, const Vector_1a9dd0 *);
extern void sceVu0CopyVector(float *, float *);
extern void sceVu0FTOI0Vector(int *, float *);
extern void sceVu0UnitMatrix(void *);
extern void sceVu0RotMatrixY(Matrix_1a9f80, Matrix_1a9f80, float);
extern void dma_server_queue_packet(int, int);
extern void background_get_grid_origin(VectorView *points, float *center);
extern void background_get_view_triangle(VectorView *points);
extern void background_get_view_cell_bounds(float *origin, VectorView *points, int *bounds, int cell);
extern int background_is_cell_in_view(void *, VectorView *, void *);
static void background_wait_vif0_dma(void);
extern void background_prepare_visibility_work(register int *p);
extern void background_apply_visibility(Object *object, Group **groups, Params *params);
extern Obj_1ab190 *background_get_slot(int);
extern int background_slot_get_data(Obj_1ab190 *);
extern int background_slot_get_global_texture(Obj *, int);
extern unsigned int background_slot_get_mode(Obj_1ab190 *);
extern void background_get_corner_points(VectorView *, void *);
extern int background_node_write_call(int, int);
extern void background_node_update_all(void *);
extern void map_vu_write_group_link(void *, int, int, int);
extern void texture_upload(int, int, int *, int *);
extern int transfer_channel_queue_packet(void *, int, int);
extern void room_draw_run_background_hook(Obj_1ab190 *);
extern unsigned char background_visibility_vu0_program[];
extern unsigned int background_culling_is_enabled;
extern const Vector background_all_hidden_cells;
extern const Vector background_all_visible_cells;
extern const Vector_1a9dd0 background_view_up_vector;
extern float background_view_width_margin;
extern int background_block_check_failed_text;
extern Tag background_vu0_dma_chain;
extern Tag background_vu0_end_tag;
extern int background_room_culling_is_enabled;
extern Work *background_scratchpad_work;

#pragma optimization_level 2
void background_clear_visible_cells(Vector *map)
{
    Vector first = background_all_hidden_cells;
    Vector second = background_all_visible_cells;
    if (!background_is_culling_enabled()) {
        map[0] = second;
        map[1] = second;
        map[2] = second;
        map[3] = second;
    } else {
        map[0] = first;
        map[1] = first;
        map[2] = first;
        map[3] = first;
    }
}
#pragma optimization_level reset

#pragma optimization_level 2
void background_get_grid_origin(VectorView *points, float *center)
{
    int i, z;
    int grid[4];
    sceVu0ScaleVector(center, center, 0.0f);
    for (i = 0; i < 4; ++i)
        sceVu0AddVector(center, center, points[i]);
    sceVu0ScaleVector(center, center, 0.25f);
    sceVu0FTOI0Vector(grid, center);
    i = grid[0] / 20000;
    z = grid[2] / 20000;
    if (grid[0] < 0) --i;
    if (grid[2] < 0) --z;
    center[0] = 20000.0f * i;
    center[1] = 0.0f;
    center[2] = 20000.0f * z;
    center[3] = 1.0f;
}
#pragma optimization_level reset

#pragma optimization_level 2
int background_get_camera_cell(const float *origin)
{
    VectorView pos;
    int x, z;
    scene_copy_eye_position(pos);
    pos[3] = 1.0f;
    sceVu0SubVector(pos, pos, origin);
    z = (int)(pos[2] / 2500.0f);
    x = (int)(pos[0] / 2500.0f);
    return x + z * 8;
}
#pragma optimization_level reset

#pragma optimization_level 2
void background_set_view_matrix(void)
{
    extern MatrixView background_cull_matrix;
    Vector_1a9dd0 eye;
    MatrixView view;
    float extent;
    float near_plane;
    float far_plane;
    float depth_sum;
    float *eye_height;
    float scale;
    float range;
    const Vector_1a9dd0 *up;
    Vector_1a9dd0 *side;
    Vector_1a9dd0 *forward;
    Vector_1a9dd0 *eye_vector;

    near_plane = scene_get_near_distance();
    far_plane = scene_get_far_distance();
    extent = scene_get_view_width();

    sceVu0UnitMatrix(&background_cull_matrix);
    sceVu0UnitMatrix(&view);
    scene_get_view_direction(&eye);
    eye_height = &eye[1];
    *eye_height = 0.0f;
    forward = &view[2];
    eye_vector = &eye;
    sh3_vu_normalize3(forward, eye_vector);
    side = &view[0];
    up = &background_view_up_vector;
    sh3_cross3(side, forward, up);
    sh3_copy_quad(&view[1], up);

    scene_get_eye_position(&eye);
    *eye_height = -1125.0f;
    sceVu0TransMatrix(&view, &view, &eye);
    sceVu0InversMatrix(&view, &view);

    scale = (2.0f * near_plane) / (extent + extent);
    background_cull_matrix[0][0] = scale;
    background_cull_matrix[1][1] = scale;
    depth_sum = far_plane + near_plane;
    range = far_plane - near_plane;
    background_cull_matrix[2][2] = depth_sum / range;
    background_cull_matrix[3][2] = (-2.0f * (far_plane * near_plane)) / range;
    background_cull_matrix[2][3] = 1.0f;
    background_cull_matrix[3][3] = 0.0f;
    sceVu0MulMatrix(&background_cull_matrix, &background_cull_matrix, &view);
}
#pragma optimization_level reset

#pragma optimization_level 2
void background_get_view_triangle(VectorView *points)
{
    Matrix_1a9f80 matrix;
    VectorView position;
    float distance, width;
    int i;
    sceVu0UnitMatrix(matrix);
    scene_get_camera_rotation(position);
    sceVu0RotMatrixY(matrix, matrix, position[1]);
    distance = scene_get_far_distance();
    width = 512.0f * distance / scene_get_screen_distance();
    for (i = 0; i < 3; ++i)
        sceVu0ScaleVector(points[i], points[i], 0.0f);
    points[1][0] = 0.5f * width * background_view_width_margin;
    points[1][2] = distance;
    points[2][0] = -0.5f * width * background_view_width_margin;
    points[2][2] = distance;
    scene_get_eye_position(position);
    for (i = 0; i < 3; ++i) {
        sceVu0ApplyMatrix(points[i], matrix, points[i]);
        sceVu0AddVector(points[i], points[i], position);
        points[i][1] = 0.0f;
    }
}
#pragma optimization_level reset

#pragma optimization_level 2
void background_get_view_cell_bounds(float *origin, VectorView *points, int *bounds, int cell)
{
    VectorView local[3];
    int grid[3][4];
    int i, j, temp, x, z;
    for (i = 0; i < 3; i++) {
        sceVu0SubVector(local[i], points[i], origin);
        sceVu0ScaleVector(local[i], local[i], 0.0004f);
        sceVu0FTOI0Vector(grid[i], local[i]);
        if (grid[i][0] < 0) --grid[i][0];
        if (grid[i][2] < 0) --grid[i][2];
    }
    for (i = 0; i < 2; i++) {
        for (j = i + 1; j < 3; j++) {
            if (grid[i][0] < grid[j][0]) {
                temp = grid[i][0];
                grid[i][0] = grid[j][0];
                grid[j][0] = temp;
            }
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = i + 1; j < 3; j++) {
            if (grid[i][2] < grid[j][2]) {
                temp = grid[i][2];
                grid[i][2] = grid[j][2];
                grid[j][2] = temp;
            }
        }
    }
    x = cell % 8;
    z = cell / 8;
    i = abs(grid[0][0] - x);
    j = abs(grid[2][0] - x);
    if (i > j) --grid[2][0];
    else ++grid[0][0];
    i = abs(grid[0][2] - z);
    j = abs(grid[2][2] - z);
    if (i > j) --grid[2][2];
    else ++grid[0][2];
    bounds[0] = grid[0][0];
    bounds[1] = grid[2][0];
    bounds[2] = grid[0][2];
    bounds[3] = grid[2][2];
}
#pragma optimization_level reset

#pragma optimization_level 2
void background_mark_visible_cells(float *start, void *input, int *bounds, unsigned char *map)
{
    extern char background_cull_matrix[];
    VectorView p[4], position;
    float *origin = start;
    void *region = input;
    int x, cx, cz;
    int maxX = bounds[0], minX = bounds[1], maxZ = bounds[2], z = bounds[3];
    if (maxX >= 8) maxX = 7;
    if (minX < 0) minX = 0;
    if (maxZ >= 8) maxZ = 7;
    if (z < 0) z = 0;
    p[0][0] = minX * 2500;
    p[0][1] = 0.0f;
    p[0][2] = z * 2500;
    p[0][3] = 0.0f;
    sceVu0AddVector(p[0], p[0], origin);
    sceVu0CopyVector(p[1], p[0]);
    p[1][2] += 2500.0f;
    sceVu0CopyVector(p[2], p[0]);
    p[2][0] += 2500.0f;
    sceVu0CopyVector(p[3], p[0]);
    p[3][0] += 2500.0f;
    p[3][2] += 2500.0f;
    for (; z <= maxZ; ++z) {
        for (x = minX; x <= maxX; ++x) {
            if (background_is_cell_in_view(background_cull_matrix, p, region)) {
                int index = x + z * 8;
                map[index] = 32;
            }
            sceVu0CopyVector(p[0], p[2]);
            sceVu0CopyVector(p[1], p[3]);
            p[2][0] += 2500.0f;
            p[3][0] += 2500.0f;
        }
        p[0][2] = p[1][2];
        p[2][2] = p[3][2];
        p[1][2] += 2500.0f;
        p[3][2] += 2500.0f;
        p[1][0] = p[0][0] = origin[0] + minX * 2500;
        p[3][0] = p[2][0] = 2500.0f + p[0][0];
    }
    scene_copy_eye_position(position);
    position[3] = 1.0f;
    sceVu0SubVector(position, position, origin);
    cz = position[2] / 2500.0f;
    cx = position[0] / 2500.0f;
    for (z = cz - 1; z <= cz + 1; ++z) {
        if (z < 0 || z >= 8) continue;
        for (x = cx - 1; x <= cx + 1; ++x) {
            if (x < 0 || x >= 8) continue;
            map[x + z * 8] = 32;
        }
    }
}
#pragma optimization_level reset

/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Register-based calling conventions are inferred and need review. */
/* Volatile device register widths are inferred from the observed accesses. */

static void background_wait_vif0_dma(void)
{
    unsigned uVar1;

    do {
        uVar1 = (*(volatile unsigned int *)0x10008000);
    } while ((uVar1 & 0x100) != 0);
}

#pragma optimization_level 2
void background_load_vu0_program(void)
{
    extern unsigned char background_view_triangle[];
    background_vu0_dma_chain.command = 0x50000000;
    background_vu0_dma_chain.address = background_visibility_vu0_program;
    background_vu0_dma_chain.extra = 0;
    background_vu0_end_tag.command = 0x70000000;
    background_vu0_end_tag.address = 0;
    background_vu0_end_tag.extra = 0;
    SyncDCache(&background_vu0_dma_chain, background_view_triangle);
    background_wait_vif0_dma();
    *(volatile unsigned *)0x10008030 = (unsigned)&background_vu0_dma_chain;
    *(volatile unsigned *)0x10008020 = 0;
    *(volatile unsigned *)0x10008000 = 0x145;
    background_wait_vif0_dma();
}
#pragma optimization_level reset

#pragma optimization_level 2
void background_update_visibility(unsigned char *object)
{
    extern VectorView background_view_triangle[];
    VectorView origin;
    VectorView points[4];
    int bounds[4];
    int cell;
    background_get_corner_points(points, object);
    background_clear_visible_cells((Vector *)(object + 0x780));
    background_get_grid_origin(points, origin);
    cell = background_get_camera_cell(origin);
    background_get_view_cell_bounds(origin, background_view_triangle, bounds, cell);
    background_mark_visible_cells(origin, (void *)background_view_triangle, bounds, object + 0x780);
    background_prepare_visibility_work((register int *)object);
}
#pragma optimization_level reset

#pragma optimization_level 0
void background_update_view_triangle(void)
{
    extern unsigned char background_view_triangle[];
    background_get_view_triangle((float (*)[4])((int)background_view_triangle));
}
#pragma optimization_level reset

#pragma optimization_level 2
void background_prepare_visibility_work(register int *p)
{
    background_init_scratchpad_work(p);
    background_copy_visibility_to_scratchpad((unsigned char *)p);
    p[0x76c/4]=background_get_part_flags();
}
#pragma optimization_level reset

#pragma optimization_level 2
void background_apply_visibility(Object *object, Group **groups, Params *params)
{
    Item *items;
    int j;
    unsigned char *map;
    int i;
    int count;
    Group *group;
    Item *item;
    map = object->map;
    count = params->count;
    for (i = 0; i < count; ++i) {
        for (group = groups[i]; group; group = group->next) {
            items = group->items;
            for (j = group->end - 1; j >= group->start; --j) {
                item = &items[j];
                switch (item->mode) {
                case 0:
                default:
                    if (!object->enabled) goto next;
                    item->state = map[item->index];
                    break;
                case 1:
                    if (object->mask & (1u << item->index))
                        item->state = 0x21;
                    else item->state = 0x11;
                    break;
                case 2:
                case 3:
                    break;
                }
            }
next:
            ;
        }
    }
}
#pragma optimization_level reset

#pragma optimization_level 2
void background_init_scratchpad_work(void *object)
{
    background_scratchpad_work = (Work *)0x70001000;
    background_scratchpad_work->bank = 0;
    background_scratchpad_work->current = background_scratchpad_work->buffers[background_scratchpad_work->bank];
    background_scratchpad_work->next = background_scratchpad_work->buffers[background_scratchpad_work->bank ^ 1];
}
#pragma optimization_level reset

#pragma optimization_level 1
void background_copy_visibility_to_scratchpad(unsigned char *p)
{
    Vector *d = (Vector *)(((unsigned char *)background_scratchpad_work) + 0x20);
    Vector *s = (Vector *)(p + 0x780);
    d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3];
}
#pragma optimization_level reset

#pragma optimization_level 0
unsigned int background_is_culling_enabled(void) { return background_culling_is_enabled; }
#pragma optimization_level reset

int
background_send_group(int arg0,int arg1,int arg2,int arg3,int arg4
                        )
{
    int auStack_10 [4];

    auStack_10[0] = (int)arg2;
    map_vu_write_group_link(auStack_10, arg3, arg4 + -1, 0);
    transfer_channel_queue_packet((void *)arg2, arg0, arg1);
    return auStack_10[0];
}

int background_draw_streamed_local_parts(void *input, int initialResult)
{
    int i = 0;
    char *object = input;
    int result = initialResult;
    int matrixOffset = 0;
    int offset = 0;
    for (; i < *(int *)(object + 0x14); ++i) {
        int context = *(int *)(object + 0x774);
        char *matrix;
        char *entry;
        int source, destination;
        background_texture_upload_local(i, (void *)context);
        matrix = object + matrixOffset + 0x360;
        map_vu_build_lists(matrix);
        entry = object + offset;
        background_apply_visibility((Object *)object, (Group **)matrix, (Params *)(*(int *)(entry + 0x120)));
        source = background_texture_get_local_transfer(i, (void *)context);
        destination = background_texture_get_local_channel(i, (void *)context);
        result = background_send_group(source, destination, result, *(int *)(entry + 0x60), *(int *)(entry + 0xc0));
        matrixOffset += 0x40;
        offset += 4;
    }
    return result;
}

int background_draw_streamed_global_parts(void *input, int start)
{
    int i;
    Obj *object;
    int count;
    int arrayOffset;
    int blockOffset;
    Obj *entry;
    Block *block;

    i = 0;
    object = (Obj *)input;
    count = start;
    arrayOffset = 0;
    blockOffset = 0;
    while (i < object->count) {
        entry = (Obj *)((unsigned char *)object + arrayOffset);
        texture_upload(entry->unk7C0[0], 0, &entry->unk7E0[0], &entry->unk800[0]);
        block = &((Obj *)((unsigned char *)object + blockOffset))->unk160[0];
        map_vu_build_lists(block);
        background_apply_visibility((Object *)object, (Group **)block, (Params *)entry->unk100[0]);
        count = background_send_group(entry->unk7E0[0], entry->unk800[0], count, entry->unk40[0], entry->unkA0[0]);
        arrayOffset += sizeof(int);
        blockOffset += sizeof(Block);
        ++i;
    }
    return count;
}

int background_draw_room_local_parts(void *input, int initialResult)
{
    int i = 0;
    char *object = input;
    int result = initialResult;
    int matrixOffset = 0;
    int offset = 0;
    for (; i < *(int *)(object + 0x14); ++i) {
        int context = *(int *)(object + 0x774);
        char *matrix;
        char *entry;
        int source, destination;
        background_texture_upload_local(i, (void *)context);
        matrix = object + matrixOffset + 0x360;
        map_vu_build_lists(matrix);
        entry = object + offset;
        background_apply_visibility((Object *)object, (Group **)matrix, (Params *)(*(int *)(entry + 0x120)));
        source = background_texture_get_local_transfer(i, (void *)context);
        destination = background_texture_get_local_channel(i, (void *)context);
        result = background_send_group(source, destination, result, *(int *)(entry + 0x60), *(int *)(entry + 0xc0));
        matrixOffset += 0x40;
        offset += 4;
    }
    return result;
}

int background_draw_room_global_parts(void *input, int initialResult)
{
    int i = 0;
    Obj *object = input;
    int result = initialResult;
    int blockOffset = 0;
    int entryOffset = 0;
    int handle;
    Block *block;
    Obj *entry;
    int source, destination;

    for (; i < object->count; ++i) {
        handle = background_slot_get_global_texture(object, i);
        background_texture_upload_global(handle);
        block = (Block *)((unsigned char *)object + blockOffset + 0x160);
        map_vu_build_lists(block);
        entry = (Obj *)((unsigned char *)object + entryOffset);
        background_apply_visibility((Object *)object, (Group **)block, (Params *)entry->unk100[0]);
        source = background_texture_get_global_transfer(handle);
        destination = background_texture_get_global_channel(handle);
        result = background_send_group(source, destination, result, entry->unk40[0], entry->unkA0[0]);
        blockOffset += sizeof(Block);
        entryOffset += sizeof(int);
    }
    return result;
}

int background_draw(int arg0) {
    int i;
    int mask;
    int flag;
    Obj_1ab190 *o;
    int buf;
    void *previous;
    background_load_vu0_program();
    mask = 3;
    i = 0;
    do {
        o = background_get_slot(i);
        if (background_slot_get_data(o) != 0) {
            flag = (background_slot_get_mode(o) != 0);
            mask &= ~(1 << flag);
            if (mask == 0) {
                debug_printf(&background_block_check_failed_text, i, flag);
            }
            o->f76c = background_get_part_flags();
            previous = o->f764;
            buf = (int)&o->f764;
            background_node_clear_updated(previous);
            background_node_update_all(*(void **)buf);
            buf = background_node_write_call(o->f768, arg0);
            dma_server_queue_packet(1, arg0);
            if (flag != 0) {
                background_update_view_triangle();
                background_update_visibility((unsigned char *)o);
                arg0 = background_draw_streamed_local_parts(o, background_draw_streamed_global_parts(o, buf));
            } else {
                if (background_room_culling_is_enabled != 0) {
                    background_update_view_triangle();
                    background_update_visibility((unsigned char *)o);
                }
                room_draw_run_background_hook(o);
                arg0 = background_draw_room_global_parts(o, background_draw_room_local_parts(o, buf));
            }
        }
        ++i;
    } while (i < 4);
    return arg0;
}
