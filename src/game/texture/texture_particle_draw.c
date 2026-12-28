/* texture/texture_particle_draw: 0x00270530 to 0x00273a90. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/ee-blend-bytes-v1.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-iabs-v1.h"
#include "ps2-helpers/ee-integer-v1.h"
#include "ps2-helpers/ee-planar-v1.h"
#include "ps2-helpers/ee-sign-v1.h"
#include "ps2-helpers/vu-components-v1.h"
#include "ps2-helpers/vu-scale-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "ps2-helpers/vu-xyz-v1.h"
#include "game/texture/texture_particle_draw.h"
#include "game/cutscene/cutscene_play.h"
#include "game/cutscene/cutscene_screen_effects.h"
#include "game/cutscene/cutscene_stream.h"
#include "game/effect/noise_filter.h"
#include "game/main/frame_time.h"
#include "game/texture/texture_particle_trails.h"

typedef struct Cell Cell;
typedef struct Grid Grid;
typedef struct Point Point;
typedef union VectorView VectorView;
typedef struct Entry2 Entry2;
typedef struct Parameters Parameters;

typedef struct {
    int w[4];
} __attribute__((aligned(16))) Qw;
typedef struct {
    float unk0[3];
    float unkC;
    Qw unk10;
    Qw unk20;
    float unk30;
    float unk34;
    unsigned char pad38[0x5];
    char unk3D;
    char unk3E;
    char unk3F;
} Obj;
/* Particle fields and vector roles are inferred from the callers. */
union VectorView {
    float axis[4];
    int i[4];
    __int128 packed;
};
typedef struct {
    VectorView pos, prior, velocity;
    float speed, rate;
    short links[3];
    unsigned char edge, active;
} Particle;
/* Adjust the current count by the amount actually moved. */
struct Parameters {
    char data[2];
    unsigned char motion_kind;
    char draw_kind[0x1];
    unsigned char position_index;
    unsigned char intensity;
    char line_style;
    unsigned char copy_count;
    unsigned short particle_count;
    char unuseda[10];
    short image_max_x;
    char reserved16[0x2];
    short image_max_y;
    char reserved1a[0x3];
    unsigned char noise_layer;
    short first_particle;
    int unused20;
    float respawn_chance;
    short x;
    short y;
};
typedef struct {
    unsigned char pad0[0x14];
    short image_max_x;
    short f16;
    short image_max_y;
    short f1a;
    unsigned char scatter_mode;
    signed char noise_layer;
    unsigned char pad1e[0x52];
} Group;
typedef struct {
    unsigned char pad0[0x38];
    short next;
    short prev;
    unsigned char pad3c[4];
} Node;
typedef struct { unsigned char header[0x10]; Node node; } NodeView;
struct Cell {
    VectorView point[2];
    VectorView rate;
    float threshold;
    float angle;
    short next;
    char reserved3a[0x4];
    unsigned char crossed;
    char reserved3f;
};
struct Grid {
    VectorView unused;
    Cell cell[1];
};
typedef struct {
    int unused;
    unsigned char position_index;
    char pad05[7];
    float drag;
    float force;
    short image_max_x;
    short pad16;
    short image_max_y;
    char pad1a[4];
    short first_particle;
} State;
/* Linked particle integration with wrapped double-buffered positions.
   Field names and force semantics inferred. */
typedef struct {
    float pos[2][4], velocity[4], params, weight;
    short next;
    unsigned char data[4], flags, state;
} Particle_270d50;
typedef struct {
    int header; unsigned char position_index, mode[7];
    float drag, force;
    short image_max_x, dx, image_max_y, dy, count, first_particle;
    char extra[32];
    float wind[4];
} Emitter;
typedef struct {
    int unused;
    unsigned char position_index;
    char pad05[7];
    float drag, force;
    short image_max_x, pad16, image_max_y;
    char pad1a[4];
    short first_particle;
    char pad20[0x20];
    VectorView drift, origin;
} State_270f70;
/* Clips a segment and draws it (Bresenham). */
struct Point {
    int x;
    int y;
};
/* Inferred triangle scan conversion. Caller supplies a 128 x 128 byte map. */
typedef float Vec_271420[4];
typedef int Point_271420[4];
/* Field names are inferred. The blend weights are eight signed halfwords. */
typedef struct {
    unsigned char reserved[0x1c];
    unsigned char scatter_mode;
    unsigned char padding[0x53];
} TextureState;
typedef struct {
    short value[8];
} __attribute__((aligned(16))) Block;
typedef struct {
    unsigned char pad0[0x38];
    short next;
    unsigned char pad3a[4];
    unsigned char f3e;
    unsigned char pad3f;
} Node_271de0;
typedef struct { VectorView row[4]; } Pattern;
typedef struct {
    VectorView endpoint[2];
    VectorView velocity;
    float speed;
    float rate;
    short next;
    short other[2];
    unsigned char edge;
    unsigned char active;
} Particle_271e90;
typedef struct {
    short x, y;
    unsigned char skip, tag;
} Vertex;
typedef struct {
    const Vertex *vertices;
    unsigned count;
    unsigned short end;
} Stroke;
typedef struct {
    char unused[0x14];
    short image_max_x;
    short unused16;
    short image_max_y;
    char unused1a[3];
    unsigned char noise_layer;
} Parameters_272590;
typedef union {
    Point position;
    __int128 aligned;
} Point_272590;
/* The node pool includes a 16-byte prefix. Field roles are inferred. */
typedef float Vector_2727a0[4] __attribute__((aligned(16)));
typedef struct {
    Vector_2727a0 positions[3];
    int reserved30, reserved34;
    short next;
    unsigned char tail[6];
} Node_2727a0;
typedef struct {
    unsigned char reserved[16];
    Node_2727a0 nodes[1];
} Pool;
typedef struct {
    unsigned char prefix[4];
    unsigned char position_index, intensity;
    unsigned char reserved06[2];
    unsigned short particle_count;
    unsigned char reserved0a[10];
    short image_max_x;
    unsigned char reserved16[2];
    short image_max_y;
    unsigned char reserved1a[4];
    short first_particle;
} Parameters_2727a0;
typedef struct {
    char pad00[4];
    unsigned char position_index;
    unsigned char intensity;
    char pad06[0xe];
    short image_max_x;
    short pad16;
    short image_max_y;
    char pad1a[4];
    short first_particle;
    char pad20[2];
    unsigned char scatter_count;
    unsigned char scatter_dots;
} State_2728a0;
typedef struct {
    unsigned char pad0[0x4];
    unsigned char position_index;
    unsigned char intensity;
    unsigned char pad6[0xe];
    short image_max_x;
    unsigned char pad16[0x2];
    short image_max_y;
    unsigned char pad1a[0x4];
    short first_particle;
    unsigned char pad20[0x2];
    unsigned char scatter_count;
    unsigned char scatter_dots;
} Arg;

typedef struct {
    Vec4 f0[3];
    float f30;
    unsigned char pad34[0x4];
    short f38;
    char pad3a[6];
} Entry;
struct Slot272 {
    char pad0[0x2];
    unsigned char motion_kind;
    unsigned char draw_kind;
    char pad04[0x2];
    unsigned char line_style;
    char pad07[0x15];
    unsigned char scatter_mode;
    unsigned char noise_layer;
    char pad1e[0x52];
};
/* Provisional trail history and screen coordinates. */
typedef struct { short x, y, x2, y2; } Edge;
typedef int Point_272d80[4] __attribute__((aligned(16)));
typedef union { Point_272d80 coords; __int128 packed; } Packet;
typedef struct { VectorView col[4]; } MatrixView;
typedef struct { short coord[8]; } Sample;
typedef union { int v[4]; __int128 q; } Pixel;
typedef struct { int part[2][3]; } PartTable;
typedef struct {
    char pad0[0x14];
    short image_max_x;
    char pad16[8];
    short first_particle;
} Manager;
struct Entry2 {
    char data[56];
    short next;
    char padding[6];
};
typedef struct {
    char pad0[0x10];
    Entry2 entry;
} SlotView;
typedef struct {
    char fields[8];
    short next;
    char reserved[54];
} Entry_2738e0;
typedef struct {
    int unknown, free_count;
    union { int index; short low; } first_free;
    char fields[52];
    Entry_2738e0 entries[];
} Pool_2738e0;
typedef struct Tex0 {
    unsigned long long pad0 : 26;
    unsigned long long tw : 4;
    unsigned long long th : 4;
    unsigned long long pad1 : 30;
    unsigned long long pad2;
} Tex0;
typedef struct Item {
    char pad0[2];
    unsigned char motion_kind;
    char pad1[0x11];
    short image_max_x;
    short f16;
    short image_max_y;
    short f1a;
    char scatter_mode[1];
    unsigned char noise_layer;
    short first_particle;
    char pad3[0x50];
} Item;

extern void memset(void *, int, int);
extern void sceVu0ApplyMatrix(VectorView *, const MatrixView *, const VectorView *);
extern void sceVu0MulMatrix(MatrixView *, const MatrixView *, const MatrixView *);
extern void sceVu0OuterProduct(VectorView *, const VectorView *, const VectorView *);
extern float sceVu0InnerProduct(const VectorView *, const VectorView *);
extern void sceVu0Normalize(VectorView *, const VectorView *);
extern void sceVu0AddVector(void *, void *, void *);
extern void sceVu0SubVector(VectorView *, const VectorView *, const VectorView *);
extern void sceVu0ScaleVector(float *,float *,float);
extern void sceVu0CopyVector(void *, const void *);
extern void sceVu0FTOI0Vector(void *, const void *);
extern void sceVu0ITOF0Vector(Vector_2727a0, Point_272d80);
extern void sceVu0UnitMatrix(MatrixView *);
extern float math_random_float(void);
extern void math_random_vector(void *, float);
extern Sample *work_buffer_get(int);
extern int background_part_copy_base_matrix(int, MatrixView *);
extern void matrix_invert_in_place(float *, int, void *, void *);
extern void noise_layer_get_texture(Tex0 *);
extern void noise_layer_select(unsigned char);
extern void noise_layer_restore(void);
extern void texture_particle_init(Obj *arg0, int arg1, float arg2);
extern void texture_particle_place(Particle *p,int kind,Parameters *r,float size);
extern void texture_particle_move_random(State *state, float amount);
extern void texture_particle_move_wind(Emitter *e, float dt);
extern void texture_particle_move_to_point(State_270f70 *state, unsigned int flags, float timestep);
static void texture_particle_draw_line(Point *p0, Point *p1, int value, unsigned char *buffer, int max_x, int max_y);
static unsigned int texture_image_get_clip_flags(const float *position, float maxX, float maxY);
extern void texture_particle_respawn_crossed(Parameters *arg0);
extern void texture_particle_draw_gradient_lines(unsigned char *buffer, const Parameters *params);
extern void texture_particle_draw_flat_lines(unsigned char *buffer, const Parameters *params);
extern void texture_particle_draw_trails(unsigned char *buffer, const Parameters_272590 *params);
extern void texture_particle_draw_dots(unsigned char *pixels, const Parameters_2727a0 *parameters);
extern void texture_particle_draw_scatter(unsigned char *buffer, const State_2728a0 *state);
extern void texture_particle_draw_axis_scatter(unsigned char *buf, Arg *arg);
extern void texture_image_draw_ribbon(int first, int second, Edge history[][2], int head, int count, int index);
extern unsigned int texture_particle_add(Parameters *obj, unsigned int count, int mode);
extern int texture_particle_remove(Parameters *handle, unsigned limit);
extern void texture_trail_record_group(Item *);
extern int texture_trail_get_group(void);
extern int texture_trail_get_count(void);
extern const Stroke *texture_trail_get(int);
extern Block texture_image_border_blend_weights;
extern int texture_image_border_mode;
extern const Pattern texture_particle_gradient_line_mirrors;
extern const Pattern texture_particle_flat_line_mirrors;
extern Packet texture_image_ribbon_point_template;
extern const VectorView cutscene_object_trail_part_points[];
extern const VectorView cutscene_object_trail_surface_points[];
extern const VectorView cutscene_object_trail_surface_image_points[];
extern const VectorView cutscene_object_trail_image_offset;
extern float cutscene_object_trail_image_scale;
extern volatile int cutscene_object_trail_intensity;
extern volatile int cutscene_object_trail_length;
extern float cutscene_object_trail_last_frame;
extern float cutscene_object_trail_bend_height;
extern float cutscene_object_trail_bend_x_factor;
extern float cutscene_object_trail_bend_y_factor;
extern short cutscene_object_trail_mirror_width;
extern volatile int cutscene_object_trail_head;
extern float texture_particle_second_group_wind_x;
extern float texture_particle_second_group_wind_y;
extern int texture_particle_second_group_wind_z;
extern short texture_particle_fifth_group_max_x;
extern short texture_particle_fifth_group_max_y;
extern float texture_particle_fifth_group_respawn_chance;
extern int texture_particle_free_count;
extern int texture_particle_free_count;
extern int texture_particle_first_free;
extern int texture_particle_first_free;
extern int texture_particle_last_free;
extern short texture_particle_first_previous_index;
extern short texture_particle_last_next_index;

/* Cohen-Sutherland clipping for a 2D segment. The horizontal branch
 * only updates x in the original; the other lanes of t are unspecified.
 * Local helper reproduces the preceding verified outcode routine. */
static unsigned int texture_image_get_clip_flags(const float *position, float maxX, float maxY)
{
    unsigned int flags = 0;
    if (position[0] > maxX) flags |= 4;
    else if (position[0] < 0.0f) flags |= 8;
    if (position[1] > maxY) flags |= 1;
    else if (position[1] < 0.0f) flags |= 2;
    return flags;
}

void texture_image_draw_clipped_line(float *p,float *q,int color,int style,float w,float h)
{
    float a[4],b[4],t[4];
    int u[4],v[4];
    unsigned ca,cb,c;
    sceVu0CopyVector(a,p);
    sceVu0CopyVector(b,q);
    ca=texture_image_get_clip_flags(a,w,h);
    cb=texture_image_get_clip_flags(b,w,h);
    for(;;){
        if(!ca&&!cb){
            sceVu0FTOI0Vector(u,a);
            sceVu0FTOI0Vector(v,b);
            texture_particle_draw_line((Point *)u,(Point *)v,color,(unsigned char *)style,(int)w,(int)h);
            return;
        }
        if(ca&cb)return;
        c=ca?ca:cb;
        if(a[0]==b[0]){
            if(b[1]<0)t[1]=0; else if(b[1]>h)t[1]=h;
            if(a[1]<0)t[1]=0; else if(a[1]>h)t[1]=h;
            t[0]=a[0];
        }else if(c&8){
            t[0]=0;
            t[1]=a[1]+(-a[0]*(b[1]-a[1]))/(b[0]-a[0]);
        }else if(c&4){
            t[0]=w;
            t[1]=a[1]+((b[1]-a[1])*(w-a[0]))/(b[0]-a[0]);
        }else if(a[1]==b[1]){
            if(b[0]<0)t[0]=0; else if(b[0]>w)t[0]=w;
            if(a[0]<0)t[0]=0; else if(a[0]>w)t[0]=w;
        }else if(c&2){
            t[1]=0;
            t[0]=a[0]+(-a[1]*(b[0]-a[0]))/(b[1]-a[1]);
        }else if(c&1){
            t[1]=h;
            t[0]=a[0]+((b[0]-a[0])*(h-a[1]))/(b[1]-a[1]);
        }
        if(c==ca){
            sceVu0CopyVector(a,t);
            ca=texture_image_get_clip_flags(a,w,h);
        }else{
            sceVu0CopyVector(b,t);
            cb=texture_image_get_clip_flags(b,w,h);
        }
    }
}

/* SH3_RODATA 0x00394c70 */
static const PartTable partTable = {{{2, 3, 4}, {2, 3, 4}}};
void cutscene_draw_object_trails(void *packet)
{
    MatrixView transform;
    VectorView point;
    PartTable table = partTable;
    MatrixView basis, projected;
    VectorView normal, edges[2], result;
    struct { VectorView corners[3]; float ordinary[9]; } geometry;
    Pixel output[2];
    int lane;
    Sample *samples;
    int sourceOffset, cornerOffset, coordOffset;
    const int *part;
    int pair, tableOffset, pointBase;
    float plane, time;
    float *adjustY;
    VectorView *edge;
    float *matrixData;

    time = cutscene_get_frame();
    if (0.0f == time)
        time = cutscene_stream_get_frame();
    samples = work_buffer_get(0);
    if (-1.0f == cutscene_object_trail_last_frame || !(cutscene_object_trail_last_frame <= time)) {
        int i;
        int byteOffset;
        cutscene_object_trail_head = 0;
        cutscene_object_trail_last_frame = -1.0f;
        i = 63 - cutscene_object_trail_length;
        byteOffset = i * sizeof(Sample);
        for (; i < 64; ++i, byteOffset += sizeof(Sample)) {
            Sample *sample = (Sample *)((char *)samples + byteOffset);
            sample->coord[0] = 11;
            sample->coord[1] = 52;
            sample->coord[2] = 48;
            sample->coord[3] = 53;
            sample->coord[4] = 56;
            sample->coord[5] = 52;
            sample->coord[6] = 93;
            sample->coord[7] = 53;
        }
    }
    pair = 0;
    tableOffset = 0;
    pointBase = 0;
    coordOffset = 0;
    do {
        lane = 0;
        sourceOffset = 0;
        cornerOffset = 0;
        do {
            sceVu0CopyVector((VectorView *)((char *)geometry.corners + cornerOffset), &cutscene_object_trail_surface_points[*(const int *)((const char *)(part = (const int *)((char *)&table + tableOffset)) + sourceOffset)]);
            ++lane;
            sourceOffset += sizeof(int);
            cornerOffset += sizeof(VectorView);
        } while (lane < 3);
        sceVu0SubVector(&edges[0], &geometry.corners[1], &geometry.corners[0]);
        edge = &edges[1];
        sceVu0SubVector(edge, &geometry.corners[2], &geometry.corners[0]);
        sceVu0OuterProduct(&normal, edge, &edges[0]);
        sceVu0Normalize(&normal, &normal);
        plane = -sceVu0InnerProduct(&normal, &geometry.corners[0]);
        matrixData = geometry.ordinary;
        cornerOffset = (int)&geometry.ordinary[8];
        *matrixData = edges[0].axis[0];
        geometry.ordinary[3] = edge->axis[0];
        geometry.ordinary[6] = normal.axis[0];
        geometry.ordinary[1] = edges[0].axis[1];
        geometry.ordinary[4] = edges[1].axis[1];
        geometry.ordinary[7] = normal.axis[1];
        geometry.ordinary[2] = edges[0].axis[2];
        geometry.ordinary[5] = edges[1].axis[2];
        *(float *)cornerOffset = normal.axis[2];
        matrix_invert_in_place(matrixData, 3, 0, 0);
        sceVu0UnitMatrix(&basis);
        basis.col[0].axis[0] = *matrixData;
        basis.col[1].axis[0] = geometry.ordinary[3];
        basis.col[2].axis[0] = geometry.ordinary[6];
        basis.col[0].axis[1] = geometry.ordinary[1];
        basis.col[1].axis[1] = geometry.ordinary[4];
        basis.col[2].axis[1] = geometry.ordinary[7];
        basis.col[0].axis[2] = geometry.ordinary[2];
        basis.col[1].axis[2] = geometry.ordinary[5];
        basis.col[2].axis[2] = *(float *)cornerOffset;
        sceVu0UnitMatrix(&projected);
        sceVu0SubVector(&projected.col[0], &cutscene_object_trail_surface_image_points[part[1]], &cutscene_object_trail_surface_image_points[part[0]]);
        sceVu0SubVector(&projected.col[1], &cutscene_object_trail_surface_image_points[part[2]], &cutscene_object_trail_surface_image_points[part[0]]);
        sceVu0CopyVector(&projected.col[3], &cutscene_object_trail_surface_image_points[part[0]]);
        sceVu0MulMatrix(&projected, &projected, &basis);
        if (background_part_copy_base_matrix(pair + 3, &transform)) {
            sourceOffset = 0;
            lane = 0;
            do {
                float height;
                sceVu0ApplyMatrix(&point, &transform, &cutscene_object_trail_part_points[sourceOffset + pointBase]);
                height = plane + sceVu0InnerProduct(&normal, &point);
                sh3_scale_xyz(&normal, &result, height);
                result.axis[3] = 1.0f;
                sh3_xyz_sub(&point, &point, &result);
                sh3_xyz_sub(&result, &point, &geometry.corners[0]);
                sceVu0ApplyMatrix(&result, &projected, &result);
                sh3_xyz_add(&result, &result, &cutscene_object_trail_image_offset);
                sh3_scale_xyz(&result, &result, 128.0f * cutscene_object_trail_image_scale);
                adjustY = &result.axis[1];
                if (*adjustY < cutscene_object_trail_bend_height) {
                    float pull = -*adjustY + cutscene_object_trail_bend_height;
                    result.axis[0] += pull * cutscene_object_trail_bend_x_factor;
                    *adjustY += pull * cutscene_object_trail_bend_y_factor;
                }
                sceVu0FTOI0Vector((Pixel *)((char *)output + lane), &result);
                ++sourceOffset;
                lane += sizeof(Pixel);
            } while (sourceOffset < 2);
            if (cutscene_effect_is_particle_mirrored()) {
                output[0].v[0] = cutscene_object_trail_mirror_width - output[0].v[0];
                output[1].v[0] = cutscene_object_trail_mirror_width - output[1].v[0];
            }
            *(short *)((char *)samples + cutscene_object_trail_head * 16 + coordOffset) = output[0].v[0];
            *(short *)((char *)samples + cutscene_object_trail_head * 16 + coordOffset + 2) = output[0].v[1];
            *(short *)((char *)samples + cutscene_object_trail_head * 16 + coordOffset + 4) = output[1].v[0];
            *(short *)((char *)samples + cutscene_object_trail_head * 16 + coordOffset + 6) = output[1].v[1];
            {
                int fade = cutscene_object_trail_intensity;
                int writeIndex = cutscene_object_trail_head;
                int historyCount = cutscene_object_trail_length;
                texture_image_draw_ribbon((int)packet, fade, (Edge (*)[2])samples, writeIndex, historyCount, pair);
            }
        }
        ++pair;
        tableOffset += sizeof(table.part[0]);
        pointBase += 2;
        coordOffset += 8;
    } while (pair < 2);
    if (cutscene_object_trail_last_frame != time) {
        cutscene_object_trail_last_frame = time;
        ++cutscene_object_trail_head;
        cutscene_object_trail_head &= 63;
    }
}

char *texture_particle_get(int i) {
    extern char texture_particle_pool[]; return texture_particle_pool + i*64 + 16; }

/* Ghidra draft. Types, field offsets and prototypes are provisional. */

void texture_particle_group_set_defaults(int arg0)
{
    *(int *)(arg0 + 0xc) = 0x3fc00000;
    *(int *)(arg0 + 0x10) = 0x43480000;
    *(unsigned char *)(arg0 + 5) = 0x7f;
    *(unsigned char *)(arg0 + 0x60) = 0x78;
    *(unsigned char *)(arg0 + 0x61) = 0x23;
    *(unsigned char *)(arg0 + 0x62) = 0x3c;
    *(unsigned char *)(arg0 + 99) = 0x37;
    *(int *)(arg0 + 0x48) = 0;
    *(int *)(arg0 + 0x40) = 0;
    *(int *)(arg0 + 0x44) = 0x41700000;
    *(unsigned short *)(arg0 + 0x2a) = 0x40;
    *(unsigned short *)(arg0 + 0x28) = 0x40;
    *(int *)(arg0 + 0x24) = 0x3e99999a;
    *(short *)(arg0 + 0x20) = -1;
    *(short *)(arg0 + 0x1e) = -1;
}

void texture_particle_init(Obj *arg0, int arg1, float arg2) {
    float half = 0.5f * arg2;
    float v[4];
    int i;
    v[0] = half;
    v[1] = half;
    v[2] = half;
    arg0->unk3D = arg1;
    arg0->unk3F = 1;
    arg0->unk34 = 1.0f / (16.0f * (0.4f + 0.6f * math_random_float()));
    arg0->unk30 = 6.0f * (0.2f + 0.8f * math_random_float());
    math_random_vector(arg0, half);
    sceVu0AddVector(arg0, arg0, v);
    for (i = 0; i < 3; ++i) {
        float low = 0.0f;
        float value = arg0->unk0[i];
        arg0->unk0[i] = sh3_fpu_clamp(value, low, arg2);
    }
    arg0->unk10 = *(Qw *)arg0->unk0;
    math_random_vector(&arg0->unk20, 0.0001f);
    arg0->unk3E = 1;
}

void texture_particle_place(Particle *p,int kind,Parameters *r,float size)
{
    VectorView center;
    float half = size * .5f;
    float roll;
    int i;
    center.axis[0] = half;
    center.axis[1] = half;
    center.axis[2] = half;
    p->active = 1;
    p->rate = 1.0f / (16.0f * (0.4f + 0.6f * math_random_float()));
    p->speed = 6.0f * (0.2f + 0.8f * math_random_float());
    math_random_vector(&p->pos,half);
    switch(kind) {
    case 4:
    case 6:
        sceVu0AddVector(&p->pos,&p->pos,&center);
        for (i = 0; i < 3; ++i) {
            float low = 0.0f;
            float value = p->pos.axis[i];
            p->pos.axis[i] = sh3_fpu_clamp(value, low, size);
        }
        break;
    case 5:
        p->pos.axis[0]=r->x;
        p->pos.axis[1]=r->y;
        p->pos.axis[2]=0;
        break;
    case 7:
        roll=math_random_float();
        sceVu0AddVector(&p->pos,&p->pos,&center);
        for (i = 0; i < 3; ++i) {
            p->pos.axis[i] = sh3_fpu_clamp(p->pos.axis[i], 0.0f, size);
        }
        if(roll<.25f) p->pos.axis[0]=r->x-1;
        else if(roll<.5f) p->pos.axis[0]=1;
        else if(roll<.75f) p->pos.axis[1]=r->y-1;
        else p->pos.axis[1]=1;
        p->pos.axis[2]=0;
        break;
    }
    p->prior.packed = p->pos.packed;
    math_random_vector(&p->velocity,0.0001f);
    p->edge=0;
}

void texture_particle_init_all(void) {
    extern unsigned char texture_particle_pool[];
    extern Group texture_particle_groups[5];
    int i, groupOffset, nodeOffset, j;

    memset(texture_particle_pool, 0, 0x5A10);
    i = 0;
    groupOffset = 0;
    do {
        Group *p = (Group *)((char *)texture_particle_groups + groupOffset);
        memset(p, 0, 0x70);
        texture_particle_group_set_defaults((int)p);
        p->noise_layer = i;
        p->image_max_x = 0x7f;
        p->image_max_y = 0x7f;
        groupOffset += sizeof(Group);
    } while (++i < 5);
    texture_particle_fifth_group_respawn_chance = 1.0f;
    texture_particle_fifth_group_max_x = 0xFF;
    texture_particle_fifth_group_max_y = 0xFF;
    j = 0;
    nodeOffset = 0;
    do {
        NodeView *view = (NodeView *)(texture_particle_pool + nodeOffset);
        texture_particle_init((Obj *)&view->node, j, 127.0f);
        view->node.next = j + 1;
        view->node.prev = j - 1;
        nodeOffset += sizeof(Node);
    } while (++j < 0x168);
    texture_particle_second_group_wind_z = 0;
    texture_particle_second_group_wind_x = 9.0f;
    texture_particle_second_group_wind_y = 12.0f;
    texture_particle_free_count = 0x168;
    texture_particle_first_free = 0;
    texture_particle_last_free = 0x167;
    texture_particle_first_previous_index = 0x167;
    texture_particle_last_next_index = 0;
    texture_trail_init();
}

void texture_particle_move_random(State *state, float amount)
{
    extern Grid texture_particle_pool;
    VectorView step, drag, forward;
    float scale = amount;
    int raw_width = state->image_max_x;
    float turn = state->force;
    int raw_height = state->image_max_y;
    float friction = state->drag;
    unsigned current = state->position_index;
    float width = raw_width;
    float height = raw_height;
    unsigned next = current ^ 1;
    int index;
    Cell *cell;

    for (index = state->first_particle; index >= 0; index = cell->next) {
        VectorView *end;
        float x, y;

        cell = &texture_particle_pool.cell[index];

        math_random_vector(&forward, turn * cell->angle);
        sh3_scale_xyzw(&forward, &step, scale);
        sh3_scale_xyzw(&cell->rate, &drag, -friction * scale);
        sh3_vu_add4(&step, &step, &drag);
        sh3_vu_add4(&cell->rate, &cell->rate, &step);
        sh3_scale_xyzw(&cell->rate, &step, scale);
        end = &cell->point[next];
        sh3_vu_add4(end, &cell->point[current], &step);

        cell->crossed = 0;
        x = end->axis[0];
        if (x < 0.0f) {
            end->axis[0] = x + width;
            cell->crossed |= 8;
        } else if (!(x <= width)) {
            end->axis[0] = x - width;
            cell->crossed |= 4;
        }
        y = end->axis[1];
        if (y < 0.0f) {
            end->axis[1] = y + height;
            cell->crossed |= 2;
        } else if (!(y <= height)) {
            end->axis[1] = y - height;
            cell->crossed |= 1;
        }
    }
    state->position_index ^= 1;
}

void texture_particle_move_wind(Emitter *e, float dt)
{
    extern struct { char header[16]; Particle_270d50 list[1]; } texture_particle_pool;
    int cur, next;
    Particle_270d50 *p;
    float *position;
    float wind[4], change[4], damping[4], drift[4];
    float force = e->force;
    float drag = e->drag;
    float width = e->image_max_x;
    float height = e->image_max_y;
    int i;
    cur = e->position_index;
    next = cur ^ 1;
    sceVu0CopyVector(wind,e->wind);
    for (i = e->first_particle; i >= 0; i = p->next) {
        p = &texture_particle_pool.list[i];
        math_random_vector(drift, force * p->weight);
        sceVu0AddVector(drift, drift, wind);
        sceVu0ScaleVector(change, drift, dt);
        sceVu0ScaleVector(damping, p->velocity, -drag * dt);
        sceVu0AddVector(change, change, damping);
        sceVu0AddVector(p->velocity,p->velocity,change);
        sceVu0ScaleVector(change,p->velocity,dt);
        position = p->pos[next];
        sceVu0AddVector(position,p->pos[cur],change);
        p->flags = 0;
        if (position[0] < 0.0f) {
            position[0] += width;
            p->flags |= 8;
        } else if (position[0] > width) {
            position[0] -= width;
            p->flags |= 4;
        }
        if (position[1] < 0.0f) {
            position[1] += height;
            p->flags |= 2;
        } else if (position[1] > height) {
            position[1] -= height;
            p->flags |= 1;
        }
    }
    e->position_index ^= 1;
}

void texture_particle_move_to_point(State_270f70 *state, unsigned int flags, float timestep)
{
    extern Grid texture_particle_pool;
    VectorView origin, drift, displacement, drag, forward;
    unsigned int current, next, drift_enabled, threshold_test;
    int raw_width, raw_height;
    float turn, friction;

    float step = timestep;
    float width, height;

    float strength;
    int index;
    Cell *cell;

    threshold_test = flags & 0xf0;
    drift_enabled = flags & 0xf;
    raw_width = state->image_max_x;
    turn = state->force;
    raw_height = state->image_max_y;
    friction = state->drag;
    current = state->position_index;
    width = (float)raw_width;
    next = current ^ 1;
    height = (float)raw_height;
    sceVu0CopyVector(&origin, &state->origin);
    strength = state->origin.axis[3];
    sceVu0CopyVector(&drift, &state->drift);

    index = state->first_particle;
    if (index >= 0) {
        do {
            const VectorView *point;
            VectorView *end;
            float distance, coordinate;
            cell = &texture_particle_pool.cell[index];
            math_random_vector(&forward, turn * cell->angle);
            point = &cell->point[current];
            sh3_vec_direction(&origin, point, &displacement);
            distance = sh3_planar_distance_xy(point->axis, origin.axis);
            sh3_vu_scale3(&displacement, &displacement, strength / distance);
            sh3_vu_add4(&forward, &forward, &displacement);
            if (drift_enabled)
                sh3_vu_add4(&forward, &forward, &drift);
            sh3_scale_xyzw(&forward, &displacement, step);
            sh3_scale_xyzw(&cell->rate, &drag, -friction * step);
            sh3_vu_add4(&displacement, &displacement, &drag);
            sh3_vu_add4(&cell->rate, &cell->rate, &displacement);
            sh3_scale_xyzw(&cell->rate, &displacement, step);
            end = &cell->point[next];
            sh3_vu_add4(end, point, &displacement);

            cell->crossed = 0;
            coordinate = end->axis[0];
            if (coordinate < 0.0f) {
                end->axis[0] = coordinate + width;
                cell->crossed |= 8;
            } else if (!(coordinate <= width)) {
                end->axis[0] = coordinate - width;
                cell->crossed |= 4;
            }
            coordinate = end->axis[1];
            if (coordinate < 0.0f) {
                end->axis[1] = coordinate + height;
                cell->crossed |= 2;
            } else if (!(coordinate <= height)) {
                end->axis[1] = coordinate - height;
                cell->crossed |= 1;
            }
            if (threshold_test && distance < cell->threshold && !cell->crossed)
                cell->crossed = 0x10;
            index = cell->next;
        } while (index >= 0);
    }
    state->position_index ^= 1;
}

static void texture_particle_draw_line(Point *p0, Point *p1, int value,
                  unsigned char *buffer, int max_x, int max_y)
{
    /* The declaration order of these locals was chosen to fit the registers. */
    int x;
    int y;
    int y1;
    int adx;
    int dx;
    int stride;
    int ady;
    int i;
    int dy;
    int error;
    int x1;
    int lower;

    stride = max_x + 1;
    x = sh3_int_clamp(p0->x, 0, max_x);
    p0->x = x;
    /* The named zeros here and below were chosen to fit the registers. */
    lower = 0;
    y = sh3_int_clamp(p0->y, lower, max_y);
    p0->y = y;
    x1 = sh3_int_clamp(p1->x, lower, max_x);
    p1->x = x1;
    {
        int y_min = 0;
        y1 = sh3_int_clamp(p1->y, y_min, max_y);
    }
    p1->y = y1;

    dx = p1->x - p0->x;
    adx = sh3_iabs(dx);
    dy = p1->y - p0->y;
    ady = sh3_iabs(dy);
    dx = sh3_integer_sign(dx);
    dy = sh3_integer_sign(dy);

    buffer[x + y * stride] = value;
    if (adx >= ady) {
        error = -adx;
        for (i = 0; i < adx; i++) {
            buffer[x + y * stride] = value;
            error += ady * 2;
            x += dx;
            if (error >= 0) {
                y += dy;
                error -= adx * 2;
            }
        }
    } else {
        error = -ady;
        for (i = 0; i < ady; i++) {
            buffer[x + y * stride] = value;
            error += adx * 2;
            y += dy;
            if (error >= 0) {
                x += dx;
                error -= ady * 2;
            }
        }
    }
}

static inline int clampColumn(int x, int width)
{
    int last = width - 1;

    return sh3_int_clamp(x, 0, last);
}
static inline int edgeColumn(const int *origin, float step, int y)
{
    return origin[0] + step * (y - origin[1]);
}
void texture_image_fill_triangle(float *a,float *b,float *c,int value,unsigned char *dst,int width,int height)
{
    Vec_271420 v[3];
    Vec_271420 tmp;
    Point_271420 p[3];
    float slope[3];
    int offset;
    int i,j,x2,y,end;
    sceVu0CopyVector(v[0],a);
    sceVu0CopyVector(v[1],b);
    sceVu0CopyVector(v[2],c);
    for(i=0;i<2;i++){
        for(j=i;j<3;j++){
            if(v[i][1]>v[j][1]){
                sceVu0CopyVector(tmp,v[i]);
                sceVu0CopyVector(v[i],v[j]);
                sceVu0CopyVector(v[j],tmp);
            }
        }
    }
    for(i=0;i<3;i++) sceVu0FTOI0Vector(p[i],v[i]);
    slope[0]=(float)(p[1][0]-p[0][0])/(p[1][1]-p[0][1]);
    slope[1]=(float)(p[2][0]-p[1][0])/(p[2][1]-p[1][1]);
    slope[2]=(float)(p[2][0]-p[0][0])/(p[2][1]-p[0][1]);
    for (i = 0; i < 2; i++) {
        y = p[i][1] < 0 ? 0 : p[i][1];
        end = p[i + 1][1] >= height ? height - 1 : p[i + 1][1];
        for (; y <= end; y++) {
            offset = y * width;
            j = edgeColumn(p[i], slope[i], y);
            x2 = edgeColumn(p[0], slope[2], y);
            j = clampColumn(j, width);
            x2 = clampColumn(x2, width);
            if (j >= x2) {
                for (; x2 <= j; x2++)
                    (dst + offset)[x2] = value;
            } else {
                for (; j <= x2; j++)
                    (dst + offset)[j] = value;
            }
        }
    }
}

void texture_image_draw_wrapped_line(float *p, float *q, int a2, int a3, unsigned char flags, float dx, float dy) {
    float v0[4];
    float v1[4];
    float *y;
    sceVu0CopyVector(v0, q);
    sceVu0CopyVector(v1, p);
    if (flags & 8) {
        v0[0] -= dx;
        v1[0] += dx;
    } else if (flags & 4) {
        v0[0] += dx;
        v1[0] -= dx;
    }
    if (flags & 2) {
        *(y = &v0[1]) -= dy;
        v1[1] += dy;
    } else if (flags & 1) {
        *(y = &v0[1]) += dy;
        v1[1] -= dy;
    }
    texture_image_draw_clipped_line(v0, p, a2, a3, dx, dy);
}

/* Mode 1 blends the first and penultimate rows into the last row, then copies
 * the penultimate byte of each earlier row to its final position. Mode 2 copies
 * the second row to the first and the penultimate row to the last. */
void texture_image_blend_borders(unsigned char *image, int stride, int rows, int texture)
{
    extern TextureState texture_particle_groups[];
    Block weights = texture_image_border_blend_weights;
    TextureState *state = &texture_particle_groups[texture];
    Block *last;
    int i;
    Block *second;
    Block *first;
    Block *previous;

    if (state->scatter_mode) {
        return;
    }
    last = (Block *)(image + stride * (rows - 1));
    previous = (Block *)(image + stride * (rows - 2));
    first = (Block *)image;
    if (texture_image_border_mode == 1) {
        for (i = 0; i < stride >> 4; i++, first++, last++, previous++) {
            void *out;
            const void *from;
            const void *current;

            /* These locals only affect address register choice. */
            out = last;
            current = first;
            from = previous;
            sh3_blend_bytes(out, current, from, weights.value);
        }
        for (i = stride - 1; i < stride * rows - 1; i += stride) {
            image[i] = image[i - 1];
        }
    } else if (texture_image_border_mode == 2) {
        second = (Block *)((unsigned char *)first + (stride & -16));
        for (i = 0; i < stride >> 4; i++, previous++, last++, second++, first++) {
            *last = *previous;
            *first = *second;
        }
    }
}

void texture_particle_respawn_crossed(Parameters *arg0) {
    extern Node_271de0 texture_particle_pool[];
    int idx;
    int i;
    idx = arg0->first_particle;
    i = 0;
    if (idx >= 0) {
        do {
            Node_271de0 *n = (Node_271de0 *)((unsigned char *)&texture_particle_pool[idx] + 0x10);
            if (n->f3e != 0) {
                texture_trail_stop(arg0->noise_layer, i);
                if (math_random_float() < arg0->respawn_chance) {
                    texture_particle_place((Particle *)n, arg0->motion_kind, arg0, (float)arg0->image_max_x);
                }
            }
            idx = n->next;
            i++;
        } while (idx >= 0);
    }
}

#pragma divbyzerocheck on
void texture_particle_draw_gradient_lines(unsigned char *buffer, const Parameters *params)
{
    extern unsigned char texture_particle_pool[];
    /* The declaration order of these locals was chosen to fit the registers. */
    unsigned endpoint;
    int value, sample;
    Pattern pattern = texture_particle_gradient_line_mirrors;
    int gradient;
    int samples;
    int divisor;

    endpoint = params->position_index;
    gradient = params->intensity;
    samples = params->copy_count;
    divisor = params->particle_count;
    if (samples == 0) {
        int index;
        for (index = params->first_particle; index >= 0;) {
            unsigned char *entry = texture_particle_pool + index * 64;
            Particle_271e90 *p = (Particle_271e90 *)(entry + 16);
            unsigned char edge;

            value = gradient * index / divisor;

            if (value >= 0x80)
                value = 0x17f - value;
            if (((edge = p->edge) & 0xf) == 0) {
                VectorView a;
                VectorView b;
                sceVu0FTOI0Vector(&a, &p->endpoint[endpoint]);
                sceVu0FTOI0Vector(&b, &p->endpoint[endpoint ^ 1]);
                texture_particle_draw_line(((Point *)(&a)), ((Point *)(&b)), value, buffer, params->image_max_x, params->image_max_y);
            } else {
                texture_image_draw_wrapped_line((float *)(&p->endpoint[endpoint ^ 1]), (float *)(&p->endpoint[endpoint]),
                             value, (int)buffer, edge, params->image_max_x, params->image_max_y);
            }

            if (params->motion_kind >= 4) {
                if (params->motion_kind < 6) {
                    if (p->edge && math_random_float() < params->respawn_chance)
                        texture_particle_place((Particle *)p, params->motion_kind, (Parameters *)params, params->image_max_x);
                } else if (p->edge == 0x10 && math_random_float() < params->respawn_chance) {
                    texture_particle_place((Particle *)p, params->motion_kind, (Parameters *)params, params->image_max_x);
                }
            }
            index = p->next;
        }
    } else {
        Particle_271e90 *p;
        int index;
        for (index = params->first_particle; index >= 0;) {
            unsigned char *entry = texture_particle_pool + index * 64;
            p = (Particle_271e90 *)(entry + 16);

            if (entry[0x4e] == 0) {
                VectorView a;
                VectorView b;
                const VectorView *first;
                const VectorView *second;
                value = gradient * index / divisor;

                if (value >= 0x80)
                    value = 0x17f - value;
                first = &p->endpoint[endpoint];
                sceVu0FTOI0Vector(&a, first);
                second = &p->endpoint[endpoint ^ 1];
                sceVu0FTOI0Vector(&b, second);
                texture_particle_draw_line(((Point *)(&a)), ((Point *)(&b)), value, buffer, params->image_max_x, params->image_max_y);
                for (sample = 0; sample < samples; ++sample) {
                    const VectorView *offset = &pattern.row[(index + sample) & 3];

                    sh3_vu_sub4(&a, offset, first);
                    sh3_vec_abs4(&a, &a);
                    sh3_vu_sub4(&b, offset, second);
                    sh3_vec_abs4(&b, &b);
                    sh3_vec_to_int(&a, &a);
                    sh3_vec_to_int(&b, &b);
                    texture_particle_draw_line(((Point *)(&a)), ((Point *)(&b)), value, buffer, params->image_max_x, params->image_max_y);
                }
            }
            index = p->next;
        }
    }
}
#pragma divbyzerocheck reset

void texture_particle_draw_flat_lines(unsigned char *buffer, const Parameters *params)
{
    extern unsigned char texture_particle_pool[];
    Pattern pattern = texture_particle_flat_line_mirrors;
    unsigned endpoint = params->position_index;
    int samples = params->copy_count;
    unsigned value = params->intensity;

    if (samples == 0) {
        int index;
        for (index = params->first_particle; index >= 0;) {
            unsigned char *entry = texture_particle_pool + index * 64;
            unsigned char edge = entry[0x4e];
            Particle_271e90 *p = (Particle_271e90 *)(entry + 16);

            if (edge & 0xf) {
                texture_image_draw_wrapped_line((float *)(&p->endpoint[endpoint ^ 1]), (float *)(&p->endpoint[endpoint]),
                             value, (int)buffer, edge, params->image_max_x, params->image_max_y);
            } else {
                VectorView a;
                VectorView b;
                sceVu0FTOI0Vector(&a, &p->endpoint[endpoint]);
                sceVu0FTOI0Vector(&b, &p->endpoint[endpoint ^ 1]);
                texture_particle_draw_line(((Point *)(&a)), ((Point *)(&b)), value, buffer, params->image_max_x, params->image_max_y);
            }
            if (params->motion_kind >= 4) {
                if (params->motion_kind < 6) {
                    if (p->edge && math_random_float() < params->respawn_chance)
                        texture_particle_place((Particle *)p, params->motion_kind, (Parameters *)params, params->image_max_x);
                } else if (p->edge == 0x10 && math_random_float() < params->respawn_chance) {
                    texture_particle_place((Particle *)p, params->motion_kind, (Parameters *)params, params->image_max_x);
                }
            }
            index = p->next;
        }
    } else {
        int sample;
        int index;
        for (index = params->first_particle; index >= 0;) {
            unsigned char *entry = texture_particle_pool + index * 64;
            Particle_271e90 *p = (Particle_271e90 *)(entry + 16);

            if (entry[0x4e] == 0) {
                VectorView a;
                VectorView b;
                const VectorView *first;
                const VectorView *second;

                first = &p->endpoint[endpoint];
                sceVu0FTOI0Vector(&a, first);
                second = &p->endpoint[endpoint ^ 1];
                sceVu0FTOI0Vector(&b, second);
                texture_particle_draw_line((Point *)((Point *)(&a)), (Point *)((Point *)(&b)), value, (unsigned char *)buffer, params->image_max_x, params->image_max_y);
                for (sample = 0; sample < samples; ++sample) {
                        const VectorView *offset = &pattern.row[(index + sample) & 3];
                        sh3_vu_sub4(&a, offset, first);
                        sh3_vec_abs4(&a, &a);
                        sh3_vu_sub4(&b, offset, second);
                        sh3_vec_abs4(&b, &b);
                        sh3_vec_to_int(&a, &a);
                        sh3_vec_to_int(&b, &b);
                        texture_particle_draw_line((Point *)((Point *)(&a)), (Point *)((Point *)(&b)), value, buffer, params->image_max_x, params->image_max_y);
                }
            }
            index = p->next;
        }
    }
}

#pragma divbyzerocheck on
void texture_particle_draw_trails(unsigned char *buffer, const Parameters_272590 *params)
{
    /* The declaration order of these locals was chosen to fit the registers. */
    int i;
    int modulus;
    unsigned index;
    int strokeCount;
    unsigned style;
    Point_272590 start;
    Point_272590 end;

    strokeCount = texture_trail_get_count();
    modulus = texture_trail_get_length();
    style = params->noise_layer;
    if (style != texture_trail_get_group() || strokeCount == 0)
        return;

    for (i = 0; i < strokeCount; i++) {
        const Stroke *stroke = texture_trail_get(i);
        unsigned count = stroke->count;
        const Vertex *vertices = stroke->vertices;

        if (count >= 2) {
            unsigned short first = stroke->end;

            if (count == first) {
                /* The buffer has not wrapped: draw from the oldest vertex. */
                for (index = 0; index < (unsigned)(stroke->end - 1); index++) {
                    if (vertices[index + 1].skip == 0) {
                        /* Writing through this pointer was chosen to fit the code order. */
                        Point *endpoint = (Point *)&end;
                        start.position.x = vertices[index].x;
                        start.position.y = vertices[index].y;
                        endpoint->x = vertices[index + 1].x;
                        end.position.y = vertices[index + 1].y;
                        texture_particle_draw_line(&start.position, endpoint, 127, buffer,
                                     params->image_max_x, params->image_max_y);
                    }
                }
            } else {
                /* Ring buffer: start just past the end and walk round to it. */
                unsigned last;

                index = (first + 1) % modulus;
                last = first;
                while (index != stroke->end) {
                    if (vertices[index].skip == 0) {
                        /* Writing through this pointer was chosen to fit the code order. */
                        Point *endpoint = (Point *)&end;
                        start.position.x = vertices[last].x;
                        start.position.y = vertices[last].y;
                        endpoint->x = vertices[index].x;
                        end.position.y = vertices[index].y;
                        texture_particle_draw_line(&start.position, endpoint, 127, buffer,
                                     params->image_max_x, params->image_max_y);
                    }
                    last = index;
                    index = (index + 1) % modulus;
                }
            }
        }
    }
}
#pragma divbyzerocheck reset

#pragma divbyzerocheck on
void texture_particle_draw_dots(unsigned char *pixels, const Parameters_2727a0 *parameters)
{
    extern Pool texture_particle_pool;
    int index = parameters->first_particle;
    int position = parameters->position_index;
    int intensity = parameters->intensity;
    int divisor = parameters->particle_count;

    while (index >= 0) {
        Node_2727a0 *node = &texture_particle_pool.nodes[index];
        int coordinate[4] __attribute__((aligned(16)));
        int maxX, maxY, y, x, color, lower;
        sceVu0FTOI0Vector(coordinate, node->positions[position]);
        maxX = parameters->image_max_x;
        lower = 0;
        x = coordinate[0];
        maxY = parameters->image_max_y;
        x = sh3_int_clamp(x, lower, maxX);
        y = coordinate[1];
        y = sh3_int_clamp(y, lower, maxY);
        color = intensity * index / divisor;
        (pixels + x)[y * (maxX + 1)] = color;
        index = node->next;
    }
}
#pragma divbyzerocheck reset

void texture_particle_draw_scatter(unsigned char *buffer, const State_2728a0 *state)
{
    extern Grid texture_particle_pool;
    int count = state->scatter_count;
    int i = 0;
    int samples = state->scatter_dots;
    unsigned current = state->position_index;
    int width = state->image_max_x;
    int height = state->image_max_y;
    int stride = width + 1;
    int cell_index = state->first_particle;

    for (; i < count && cell_index >= 0; ++i) {
        int j = 0;
        const Cell *cell = &texture_particle_pool.cell[cell_index];
        if (0 < samples) {
            do {
                VectorView point, pixel;
                int *y;
                point.axis[0] = noise_random_gaussian();
                point.axis[1] = noise_random_gaussian();
                sh3_vu_scale4(&point, &point, cell->threshold);
                sh3_vu_add4(&point, &point, &cell->point[current]);
                sh3_vec_to_int(&point, &pixel);
                if (pixel.i[0] < 0)
                    pixel.i[0] += width;
                else if (width < pixel.i[0])
                    pixel.i[0] -= width;
                y = &pixel.i[1];
                if (*y < 0)
                    *y += height;
                else if (height < *y)
                    *y -= height;
                buffer[pixel.i[0] + *y * stride] = state->intensity;
                ++j;
            } while (j < samples);
        }
        cell_index = cell->next;
    }
}

void texture_particle_draw_axis_scatter(unsigned char *buf, Arg *arg) {
    extern unsigned char texture_particle_pool[];
    int i, axis, j;
    Entry *e;
    int h, w, count;
    int maxI, stride, idx;
    i = 0;
    maxI = arg->scatter_count;
    w = arg->image_max_x;
    count = arg->scatter_dots;
    axis = arg->position_index;
    h = arg->image_max_y;
    idx = arg->first_particle;
    stride = w + 1;
    for (; i < maxI && idx >= 0; i++) {
        e = (Entry *)(texture_particle_pool + idx * sizeof(Entry) + 0x10);
        for (j = 0; j < count; j++) {
            float off = e->f30 * noise_random_gaussian();
            unsigned int r = noise_random_next() >> 23;
            unsigned int y, x;
            if (i & 1) {
                x = r & w;
                y = (unsigned int)(off + e->f0[axis].y);
                if (y > (unsigned int)h) {
                    y -= h;
                }
            } else {
                x = (unsigned int)(off + e->f0[axis].x);
                y = r & h;
                if (x > (unsigned int)w) {
                    x -= w;
                }
            }
            buf[y * stride + x] = arg->intensity;
        }
        idx = e->f38;
    }
}

void texture_particle_draw_group(void *a0, int a1) {
    extern struct Slot272 texture_particle_groups[];
    struct Slot272 *s0 = &texture_particle_groups[a1];
    if (s0->draw_kind < 2) {
        return;
    }
    if (s0->draw_kind < 4) {
        switch (s0->line_style) {
        case 0:
            texture_particle_draw_gradient_lines((unsigned char *)a0, (const Parameters *)s0);
            break;
        case 1:
            texture_particle_draw_flat_lines((unsigned char *)a0, (const Parameters *)s0);
            break;
        case 2:
            texture_particle_draw_trails((unsigned char *)a0, (const Parameters_272590 *)s0);
            if (s0->motion_kind >= 4) {
                texture_particle_respawn_crossed((Parameters *)s0);
            }
            break;
        }
    } else {
        texture_particle_draw_dots((unsigned char *)a0, (const Parameters_2727a0 *)s0);
    }
    if (s0->scatter_mode == 1) {
        texture_particle_draw_scatter((unsigned char *)a0, (const State_2728a0 *)s0);
    } else if (s0->scatter_mode == 2) {
        texture_particle_draw_axis_scatter((unsigned char *)a0, (Arg *)s0);
    }
    if (cutscene_effect_get_scene() == 0x28 && s0->noise_layer == 0) {
        cutscene_draw_object_trails(a0);
    }
}

void texture_image_draw_ribbon(int first, int second, Edge history[][2], int head, int count, int index)
{
    Vector_2727a0 vertices[3];
#define a vertices[0]
#define b vertices[1]
#define c vertices[2]
    Packet temp = texture_image_ribbon_point_template;
#define point temp.coords
#define AT_EDGE(base, i) ((Edge *)((unsigned)(base) + (i) * 8))
#define PRIOR AT_EDGE((unsigned)history + previous * 16, index)
    int i;
    float *third;
    for (i = 0; i < count - 1; ++i) {
        int current = (head - i) & 63;
        int previous = (current - 1) & 63;
        Edge *now = (Edge *)((unsigned)history + current * 16);
        point[0] = AT_EDGE(now, index)->x;
        point[1] = AT_EDGE(now, index)->y;
        sceVu0ITOF0Vector(a, point);
        point[0] = AT_EDGE(now, index)->x2;
        point[1] = AT_EDGE(now, index)->y2;
        sceVu0ITOF0Vector(b, point);
        if (AT_EDGE(now, index)->x == PRIOR->x && AT_EDGE(now, index)->y == PRIOR->y) {
            point[0] = PRIOR->x;
            point[1] = PRIOR->y - 1;
        } else {
            point[0] = PRIOR->x;
            point[1] = PRIOR->y;
        }
        third = c;
        sceVu0ITOF0Vector(third, point);
        texture_image_fill_triangle((float *)a, (float *)b, third, second, (unsigned char *)first, 128, 128);
        if (AT_EDGE(now, index)->x2 == PRIOR->x2 && AT_EDGE(now, index)->y2 == PRIOR->y2) {
            point[0] = PRIOR->x2;
            point[1] = PRIOR->y2 - 1;
        } else {
            point[0] = PRIOR->x2;
            point[1] = PRIOR->y2;
        }
        sceVu0ITOF0Vector(a, point);
        texture_image_fill_triangle((float *)a, (float *)b, third, second, (unsigned char *)first, 128, 128);
    }
}

void texture_particle_select(int arg0)
{
    extern unsigned char texture_particle_groups[];
    extern unsigned char * texture_particle_current_group;
    texture_particle_current_group = (texture_particle_groups + ((unsigned)arg0 * 0x70));
}

void texture_particle_set_respawn_chance(float x) {
    extern float *texture_particle_current_group; texture_particle_current_group[9] = x; }

void texture_particle_respawn_all(int mode)
{
    extern Manager *volatile texture_particle_current_group;
    extern char texture_particle_pool[];
    int index = texture_particle_current_group->first_particle;
    if (index >= 0) {
        do {
            Manager *manager = texture_particle_current_group;
            float scale = (float)manager->image_max_x;
            Entry2 *entry = (Entry2 *)(texture_particle_pool + index * sizeof(Entry2) + 0x10);
            texture_particle_place((Particle *)entry, mode, (Parameters *)manager, scale);
            index = entry->next;
        } while (index >= 0);
    }
}

void texture_particle_set_wind(float scale0, float scale1, float scale2)
{
    extern unsigned char * texture_particle_current_group;
    unsigned char * value0;
    unsigned char * value1;
    unsigned char * value2;

    value0 = texture_particle_current_group;
    *(float *)(value0 + 0x40) = scale0;
    value1 = texture_particle_current_group;
    *(float *)(value1 + 0x44) = scale1;
    value2 = texture_particle_current_group;
    *(float *)(value2 + 0x48) = scale2;
}

void texture_particle_set_force_point(float scale0, float scale1, float scale2, float scale3)
{
    extern unsigned char * texture_particle_current_group;
    unsigned char * value0;
    unsigned char * value1;
    unsigned char * value2;
    unsigned char * value3;

    value0 = texture_particle_current_group;
    *(float *)(value0 + 0x50) = scale0;
    value1 = texture_particle_current_group;
    *(float *)(value1 + 0x54) = scale1;
    value2 = texture_particle_current_group;
    *(float *)(value2 + 0x58) = scale2;
    value3 = texture_particle_current_group;
    *(float *)(value3 + 0x5c) = scale3;
}

/* Global type and signature provisional. */ unsigned char texture_particle_get_draw_kind(void) { return (*(unsigned char **)0x1f468f8)[3]; }

/* Global type and signature provisional. */ void texture_particle_set_draw_kind(char x) { (*(char **)0x1f468f8)[3] = x; }

/* Global type and signature provisional. */ unsigned char texture_particle_get_intensity(void) { return (*(unsigned char **)0x1f468f8)[5]; }

void texture_particle_set_intensity(unsigned arg0) {
    extern int texture_particle_current_group; if (arg0 >= 256) arg0=0xff; *(signed char *)(texture_particle_current_group+5)=(signed char)arg0; }

/* Global type and signature provisional. */ void texture_particle_set_line_style(char x) { (*(char **)0x1f468f8)[6] = x; }

/* Global type and signature provisional. */ unsigned char texture_particle_get_motion_kind(void) { return (*(unsigned char **)0x1f468f8)[2]; }

/* Global type and signature provisional. */ void texture_particle_set_motion_kind(char x) { (*(char **)0x1f468f8)[2] = x; }

void texture_particle_set_drag(float x) {
    extern float *texture_particle_current_group; texture_particle_current_group[3] = x; }

void texture_particle_set_force(float x) {
    extern float *texture_particle_current_group; texture_particle_current_group[4] = x; }

/* Global type and signature provisional. */ void texture_particle_set_copy_count(char x) { (*(char **)0x1f468f8)[7] = x; }

/* Global type and signature provisional. */ unsigned short texture_particle_get_count(void) { return (*(unsigned short **)0x1f468f8)[4]; }

/* Global type and signature provisional. */ void texture_particle_set_scatter_count(char x) { (*(char **)0x1f468f8)[34] = x; }

/* Global type and signature provisional. */ void texture_particle_set_scatter_dots(char x) { (*(char **)0x1f468f8)[35] = x; }

/* Global type and signature provisional. */ void texture_particle_set_scatter_mode(char x) { (*(char **)0x1f468f8)[28] = x; }

void texture_particle_set_spawn_point(int x,int y) {
    extern short *texture_particle_current_group; texture_particle_current_group[20]=x; texture_particle_current_group[21]=y; }

unsigned int texture_particle_add(Parameters *obj, unsigned int count, int mode)
{
    extern char texture_particle_pool[];
    unsigned int i = 0;
    goto condition;
repeat:
    {
        int index = texture_particle_first_free;
        SlotView *slot;
        short previous;
        if (index < 0)
            goto done;
        previous = obj->first_particle;
        slot = (SlotView *)(texture_particle_pool + index * 0x40);
        obj->first_particle = index;
        texture_particle_first_free = slot->entry.next;
        slot->entry.next = previous;
        if (mode != 0) {
            texture_particle_place((Particle *)&slot->entry, mode, obj, (float)obj->image_max_x);
        }
        --texture_particle_free_count;
        ++i;
    }
condition:
    if (i < count)
        goto repeat;
done:
    return i;
}

int texture_particle_remove(Parameters *handle, unsigned limit)
{
    extern Pool_2738e0 texture_particle_pool;
    unsigned count = 0;
    goto check;
next:
    {
        int index = handle->first_particle;
        Entry_2738e0 *entry;
        if (index < 0)
            goto done;
        entry = &texture_particle_pool.entries[index];
        ++count;
        handle->first_particle = entry->next;
        entry->next = texture_particle_pool.first_free.low;
        texture_particle_pool.first_free.index = index;
        ++texture_particle_pool.free_count;
    }
check:
    if (count < limit)
        goto next;
done:
    return -(int)count;
}

void texture_particle_set_count(int value)
{
    extern Parameters *texture_particle_current_group;
    int change = 0;
    if (value < 0 || 358 < value) return;
    if (texture_particle_current_group->particle_count < value)
        change = texture_particle_add(texture_particle_current_group, value - texture_particle_current_group->particle_count, 0);
    else if (value < texture_particle_current_group->particle_count)
        change = texture_particle_remove(texture_particle_current_group, texture_particle_current_group->particle_count - value);
    texture_particle_current_group->particle_count += (unsigned short)change;
}

void texture_particle_set_count_respawn(int value)
{
    extern Parameters *texture_particle_current_group;
    int change = 0;
    if (value < 0 || 358 < value) return;
    if (texture_particle_current_group->particle_count < value)
        change = texture_particle_add(texture_particle_current_group, value - texture_particle_current_group->particle_count, texture_particle_current_group->motion_kind);
    else if (value < texture_particle_current_group->particle_count)
        change = texture_particle_remove(texture_particle_current_group, texture_particle_current_group->particle_count - value);
    texture_particle_current_group->particle_count += (unsigned short)change;
}

/* SH3_RODATA 0x003c5e90 */
void texture_particle_update_all(void) {
    extern Item texture_particle_groups[5];
    int i;
    Tex0 t;
    for (i = 0; i < 5; i++) {
        Item *s = &texture_particle_groups[i];
        if (s->first_particle >= 0) {
            noise_layer_select(s->noise_layer);
            noise_layer_get_texture(&t);
            s->f16 = 0;
            s->f1a = 0;
            s->image_max_y = (1 << t.th) - 1;
            s->image_max_x = (1 << t.tw) - 1;
            switch (s->motion_kind) {
            case 1:
                texture_particle_move_random((State *)s, frame_get_seconds());
                break;
            case 2:
                texture_particle_move_wind((Emitter *)s, frame_get_seconds());
                break;
            case 3:
                texture_particle_move_to_point((State_270f70 *)s, 1, frame_get_seconds());
                break;
            case 4:
            case 5:
                texture_particle_move_to_point((State_270f70 *)s, 1, frame_get_seconds());
                break;
            case 6:
            case 7:
                texture_particle_move_to_point((State_270f70 *)s, 0x11, frame_get_seconds());
                break;
            }
            noise_layer_restore();
            texture_trail_record_group(s);
        }
    }
}
