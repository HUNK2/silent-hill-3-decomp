/* lighting/character_lights: 0x001c2cf0 to 0x001c4f10. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-spatial-v1.h"
#include "ps2-helpers/vu-scale-v1.h"
#include "game/lighting/character_lights.h"
#include "game/character/character_core.h"
#include "game/character/current_character.h"
#include "game/graphics/character_visibility.h"
#include "game/graphics/room_draw_programs.h"
#include "game/lighting/environment_light.h"
#include "game/lighting/flashlight.h"
#include "game/lighting/flashlight_position.h"
#include "game/lighting/light_manager.h"
#include "game/lighting/shadow_light_queue.h"
#include "game/main/global_flags.h"
#include "game/stage/scene_environment.h"

typedef struct Obj Obj;

typedef struct Destination Destination;
typedef struct Descriptor Descriptor;
typedef struct Tab Tab;

/* The row stride is 64 bytes. Three four-component vectors precede a word at +48. The caller provides a free row. */

typedef struct { Vec4 a, b, c; int flags, unknown[3]; } Row;
typedef struct { int header[4], directional_count; char data[0x65c]; Row rows[]; } State;
typedef struct {
    unsigned char prefix[0x14];
    int specular_count;
    unsigned char fields[0x7d8];
    __int128 second;
    __int128 first;
} State_1c2ed0;
typedef struct {
    int id;
    unsigned char reserved04[0xc];
    unsigned char f10[0x10];
    float f20, f24;
    unsigned char reserved28[8];
    unsigned char f30[0x40];
    volatile float f70, f74;
    float f78, f7c;
    float f80, f84, f88, f8c, f90, f94;
} Entry;
typedef struct {
    unsigned value;
    char pad04[12];
    __int128 quad10;
    volatile float bounds[4];
    __int128 quad30, quad40;
    char pad50[32];
    float edges[4];
    float scale0, offset0, scale1, offset1, depth, ratio;
    char pad98[8];
} Entry_1c3020;
typedef struct {
    volatile unsigned count;
    char pad04[20];
    volatile unsigned local_light_count;
    char pad1c[20];
    Entry_1c3020 entries[];
} State_1c3020;

typedef struct {
    union {
        unsigned int flags;
        unsigned char kind;
    } info;
    unsigned char pad04[8];
    float strength; /* attenuated output, 0 to 1 */
    unsigned char pad10[0x10];
    float bias;
    unsigned char pad24[0xc];
    Vector origin;
    Vector direction;
    unsigned char pad50[0x30];
    float distanceScale;
    float distanceOffset;
    float directionScale;
    float directionOffset;
} Source;
typedef struct {
    unsigned char pad0[0x10];
    unsigned char f10[0x10];
    unsigned char f20[0x20];
} Item;
/* Inferred lighting entries, flags and scratch buffers. Assumes per-group counts fit the destination arrays. */
/* Inferred light flags. The original copies the total count of pointers even when fewer are sorted, so unused entries can be indeterminate. Assumes no more than 10 light records and 12 sorted pointers. */

struct Obj {
    int count;
    char reserved04[0xc];
    int directional_count;
    char reserved14[0x4];
    int local_light_count;
    char reserved1c[0x654];
    Item items[1];
    char reserved6b0[0x3f0];
    Vector axis;
};
typedef struct {
    char pad0[0x14];
    int specular_count;
    int local_light_count;
    char pad1C[0x14];
    char items[12][0xA0];
    char pad7B0[0x40];
    char base[0x40];
} Obj_1c33f0;
typedef union { float v[16]; __int128 align[4]; } MatrixView;
typedef struct {
    float color[4];
    char reserved10[16];
    float axis[3];
    char reserved2c[4];
    unsigned char type;
    char reserved31[15];
} Light;
typedef struct {
    float axis[3][4];
    char reserved30[16];
    float color[4][4];
} Group;
typedef struct {
    char reserved00[16];
    int directional_count;
    char reserved14[0x65c];
    Light lights[9];
    char reserved8b0[32];
    Group groups[2];
} Setup;
/* Transform and vector fields inferred from argument use. */
typedef float VectorView[4];
typedef struct {
    VectorView data[127];
    VectorView pose[3];
    VectorView extra[11];
    VectorView transform[3];
    VectorView state[16];
    VectorView center;
    float distance, params[3];
    VectorView first[4], second[4];
} Object;
typedef struct { Vector color,dir; } Directional;
typedef struct { Vector color,range,point; } Point;
typedef struct { Vector color,range,light_position,light_direction; } Spot;

typedef struct {
    Vector initial, first, second, center, extra[2], direction;
} Source_1c4030;
typedef struct {
    float axis[3][4];
    char gap[16];
    Vector position[4];
} Entries;
typedef struct { int flags,data[2]; float weight; Vector fields[9]; } Light_1c41a0;
struct Destination {
    char reserved00[0x10];
    int count;
    char reserved14[0x4];
    int count_18;
    int unknown;
    int used;
    int data[3];
    Light_1c41a0 lights[10];
    char reserved670[0x260];
    Entries near_group;
    Entries far_group;
    Light_1c41a0 *order[12];
};
typedef struct { Vector data[3],source,other,transformed,fields[4]; } Point_1c4400;
typedef struct { Vector data,source,transformed,other; } Directional_1c4400;
typedef struct {
    int fields[4],numDir,reserved,numPoint,info[5];
    Point_1c4400 points[10];
    Directional_1c4400 directions[13];
    Vector extra[16];
} Lights_1c4400;
typedef struct {
    char prefix[0x30];
    volatile int type;
    Vector direction;
    char gap[0x20];
    Vector position;
    char tail[0x20];
} Entry_1c4620;
typedef struct { int pool_index, flags; } Player;
typedef struct {
    unsigned char pad0[0x10];
    int directional_count;
    int f14;
    int local_light_count;
} Obj_1c4890;
/* Inferred descriptor table. Only observed type bits affect the scan. */
struct Descriptor {
    unsigned int flags;
    char reserved04[0xc];
    char f10[16];
    char pad1[48];
    char f50[16];
    char f60[16];
    char pad2[24];
    float f88;
    float f8c;
    float f90;
    float f94;
};
/* The field's meaning is provisional. */
struct Tab {
    char reserved00[0x10];
    int value;
    char reserved14[0xc];
    int count;
    char reserved24[2476];
    Descriptor *items[1];
};

extern void qsort(void *,int,int,int (*)(const void *,const void *));
extern void sceVu0ApplyMatrix(void *, const void *, const void *);
extern void sceVu0OuterProduct(float *, float *, float *);
extern float sceVu0InnerProduct(const void *, const void *);
extern void sceVu0Normalize(void *, const void *);
extern void sceVu0TransposeMatrix(VectorView *, VectorView *);
extern void sceVu0InversMatrix(Matrix *, const Matrix *);
extern void sceVu0AddVector(float *, float *, float *);
extern void sceVu0SubVector(void *, const void *, const void *);
extern void sceVu0ScaleVector(Vector *, const Vector *, float);
extern int sceVu0CopyVector(void *, const void *);
extern int sceVu0CopyMatrix(void *, void *);
extern Player *character_get_player(void);
extern void character_lights_add_spot(State_1c3020 *state, const __int128 *param1, const __int128 *param2, const __int128 *param3, const float *bounds, unsigned type);
extern void character_lights_directional_to_view(Obj *arg0);
extern void character_lights_local_to_view(Obj_1c33f0 *o);
extern void character_lights_build_matrices(Setup *setup);
extern int character_lights_add_local_as_direction(Destination *destination, Source_1c4030 *source, const Vector *target);
extern void character_lights_select_for_character(Destination *p);
extern Descriptor *character_lights_get_shadow_caster(int index);
extern void light_get_directional_char_by_room(Directional *,int *);
extern void light_get_directional_world(Directional *,int *);
extern int light_get_points_world(Point *,int *);
extern void light_get_points_simple(Point *,int *);
extern void light_get_points_shadow(Point *,int *);
extern int light_get_points_char_by_room(Point *,int *);
extern void light_get_spots_character(Spot *,int *);
extern void light_get_spots_world(Spot *,int *);
extern void light_get_spots_simple(Spot *,int *);
extern void light_get_spots_shadow(Spot *,int *);
extern void *current_character_get(void);
extern int flashlight_get_scaled_light(Spot *);
extern float character_lights_specular_up_axis[];
extern float character_lights_view_forward_axis[];
extern float character_lights_identity_translation[];
extern float character_lights_specular_luminance_weights[];
extern float character_lights_specular_map_center[];
extern Vector character_lights_specular_light_color;
extern float character_lights_flashlight_dim_scale;
extern const Vector character_lights_ambient_luminance_weights;
extern float character_lights_fill_ambient_scale;
extern const Vector character_lights_flashlight_fill_color;
extern int character_lights_gray_specular_color;
extern int character_lights_player_set_point_count;
extern int D_01ea61e8;
extern int D_01ea61ec;
extern int character_lights_player_set_directional_count;
extern int character_lights_player_set_local_light_count;
extern int D_01ea61fc;
extern int character_lights_npc_set_point_count;
extern int D_01ea6c98;
extern int D_01ea6c9c;
extern int character_lights_npc_set_directional_count;
extern int character_lights_npc_set_local_light_count;
extern int D_01ea6cac;
extern int character_lights_mirror_set_point_count;
extern int D_01ea7748;
extern int D_01ea774c;
extern int character_lights_mirror_set_directional_count;
extern int character_lights_mirror_set_local_light_count;
extern int D_01ea775c;
extern int character_lights_default_set_point_count;
extern int D_01ea81f8;
extern int D_01ea81fc;
extern int character_lights_default_set_directional_count;
extern int character_lights_default_set_specular_count;
extern int character_lights_default_set_local_light_count;
extern int D_01ea820c;
extern __int128 character_lights_default_set_first_group_colors[4];
extern __int128 character_lights_default_set_second_group_colors[4];
extern float sqrtf(float);

 void * character_lights_get_default_set(void) {
    extern char character_lights_default_set; return &character_lights_default_set; }

 void * character_lights_get_mirror_set(void) {
    extern char character_lights_mirror_set; return &character_lights_mirror_set; }

 void * character_lights_get_npc_set(void) {
    extern char character_lights_npc_set; return &character_lights_npc_set; }

 void * character_lights_get_player_set(void) {
    extern char character_lights_player_set; return &character_lights_player_set; }

void character_lights_clear_sets(void)
{
    extern int character_lights_default_set;
    extern int character_lights_mirror_set;
    extern int character_lights_npc_set;
    extern int character_lights_player_set;
    int i;
    volatile __int128 *a = character_lights_default_set_first_group_colors;
    volatile __int128 *b = character_lights_default_set_second_group_colors;
    character_lights_default_set = 0;
    character_lights_default_set_point_count = 0;
    D_01ea81f8 = 0;
    D_01ea81fc = 0;
    character_lights_default_set_directional_count = 0;
    character_lights_default_set_local_light_count = 0;
    D_01ea820c = 0;
    for (i = 0; i < 4; ++i) {
        a[i] = 0;
        b[i] = 0;
    }
    character_lights_mirror_set = 0;
    character_lights_mirror_set_point_count = 0;
    D_01ea7748 = 0;
    D_01ea774c = 0;
    character_lights_mirror_set_directional_count = 0;
    character_lights_mirror_set_local_light_count = 0;
    D_01ea775c = 0;
    character_lights_npc_set = 0;
    character_lights_npc_set_point_count = 0;
    D_01ea6c98 = 0;
    D_01ea6c9c = 0;
    character_lights_npc_set_directional_count = 0;
    character_lights_npc_set_local_light_count = 0;
    D_01ea6cac = 0;
    character_lights_player_set = 0;
    character_lights_player_set_point_count = 0;
    D_01ea61e8 = 0;
    D_01ea61ec = 0;
    character_lights_player_set_directional_count = 0;
    character_lights_player_set_local_light_count = 0;
    D_01ea61fc = 0;
    character_lights_default_set_specular_count = 0;
}

void character_lights_add_directional(void *user, const Vec4 *a, const Vec4 *b, int flags)
{
    State *state = user;
    int i = state->directional_count;
    sceVu0CopyVector(&state->rows[i].b, a);
    sceVu0CopyVector(&state->rows[i].a, b);
    state->rows[i].flags = flags;
    state->directional_count = i + 1;
}

void character_lights_set_specular(void *object, const __int128 *first, const void *secondVector)
{
    State_1c2ed0 *state;
    int count;
    const __int128 *second;

    state = object;
    second = secondVector;
    count = state->specular_count;
    sceVu0CopyVector(&state->first, first);
    sceVu0CopyVector(&state->second, second);
    state->specular_count = count + 1;
}

void character_lights_add_point(unsigned char *context, const void *secondVector,
                  const void *firstVector, float high, float low, int id)
{
    int index = *(int *)(context + 0x18);
    Entry *entry;
    int used;
    unsigned int offset;
    float start, end, inverse, slope;

    offset = (unsigned int)index * 5u;
    *(volatile int *)(context + 0x18) = index + 1;
    used = *(volatile int *)(context + 4);
    entry = (Entry *)(context + (offset << 5) + 0x30);
    *(int *)(context + 4) = used + 1;
    sceVu0CopyVector(entry->f10, firstVector);
    sceVu0CopyVector(entry->f30, secondVector);

    entry->f20 = high;
    entry->f24 = low;
    entry->f70 = high;
    entry->f74 = low;
    entry->id = id;
    start = entry->f70;
    end = entry->f74;
    inverse = 1.0f / (start - end);
    entry->f80 = inverse;
    entry->f84 = -(inverse * end);

    start = entry->f70;
    end = entry->f74;
    slope = start / (start - end);
    entry->f94 = slope;
    entry->f90 = -slope * entry->f74;
}

static inline Entry_1c3020 *reserve(State_1c3020 *state, unsigned type)
{
    unsigned index = state->local_light_count++;
    unsigned count = state->count;
    state->count = count + 1;
    {
        Entry_1c3020 *entry = &state->entries[index];
        entry->value = type;
        return entry;
    }
}
void character_lights_add_spot(State_1c3020 *state, const __int128 *param1,
                 const __int128 *param2, const __int128 *param3,
                 const float *bounds, unsigned type)
{
    Entry_1c3020 *entry;
    float one, near, far, scale, depthNear, depthFar;

    sceVu0CopyVector(&(entry = reserve(state, type))->quad40, param2);
    sceVu0CopyVector(&entry->quad10, param3);
    sceVu0CopyVector(&entry->quad30, param1);

    entry->bounds[0] = bounds[1];
    one = 1.0f;
    entry->bounds[1] = bounds[3];
    entry->bounds[2] = bounds[0];
    entry->bounds[3] = bounds[2];
    entry->edges[0] = entry->bounds[2];
    entry->edges[1] = entry->bounds[3];
    entry->edges[2] = entry->bounds[1];
    entry->edges[3] = entry->bounds[0];
    near = entry->bounds[2];
    far = entry->bounds[3];
    entry->ratio = near / (near - far);
    depthNear = entry->bounds[2];
    depthFar = entry->bounds[3];
    entry->depth = (depthFar * depthNear) / (depthFar - depthNear);
    scale = one / (entry->bounds[1] - entry->bounds[0]);
    entry->scale1 = scale;
    entry->offset1 = -scale * entry->bounds[0];
    scale = one / (entry->bounds[2] - entry->bounds[3]);
    entry->scale0 = scale;
    entry->offset0 = -scale * entry->bounds[3];
}

/* Attenuates a source by distance and, for directional kinds, by its cone. */
void character_lights_calc_strength(void *input, const Vector *point)
{
    Vector difference;
    Source *source;
    int kind;
    float dot, bias, distance, value, factor;
    float orthogonal, projected;

    source = (Source *)input;
    kind = source->info.kind;
    sceVu0SubVector(&difference, point, &source->origin);
    if (!(source->info.flags & 0x200))
        distance = sqrtf(sceVu0InnerProduct(&difference, &difference)) - 800.0f;
    else
        distance = sqrtf(sceVu0InnerProduct(&difference, &difference)) - 1500.0f;

    value = source->distanceOffset + source->distanceScale * distance;
    if (value < 0.0f)
        value = 0.0f;
    source->strength = value;

    if ((kind >= 13 && kind < 17) || kind == 4) {
        dot = sceVu0InnerProduct(&difference, &source->direction);
        bias = character_visibility_get_radius();
        if (bias < -1.1f) {
            source->strength = 1.0f;
            return;
        }
        sceVu0Normalize(&difference, &difference);
        value = sceVu0InnerProduct(&difference, &source->direction);
        factor = source->directionOffset + source->directionScale * value;
        if (factor < 0.0f) {
            orthogonal = sqrtf(1.0f - source->bias * source->bias);
            distance += 800.0f;
            projected = bias + dot * source->bias;
            orthogonal *= distance;
            if (orthogonal < projected)
                factor = 1.0f;
            else
                factor = 0.0f;
        } else if (!(factor <= 1.0f)) {
            factor = 1.0f;
        }
        source->strength *= factor;
    }
}

void character_lights_directional_to_view(Obj *arg0) {
    char sp50[0x40];
    int count;
    int i;
    scene_get_view_matrix(sp50);
    count = arg0->directional_count;
    for (i = 0; i < count; i++) {
        Item *item = &arg0->items[i];
        sceVu0ApplyMatrix(item->f20, sp50, item->f10);
    }
}

void character_lights_local_to_view(Obj_1c33f0 *o) {
    MatrixView mat;
    int count;

    int i;
    char *p;
    unsigned int offset;

    scene_get_view_matrix(mat.v);
    if (o->specular_count != 0) {
        char *base = o->base;
        sceVu0ApplyMatrix(base + 0x20, mat.v, base + 0x10);
    }
    count = o->local_light_count;
    if (0 < count) {
        i = 0;
        offset = 0;
        do {
            p = (char *)((unsigned int)o + offset) + 0x30;
            sceVu0ApplyMatrix(p + 0x60, mat.v, p + 0x40);
            sceVu0ApplyMatrix(p + 0x50, mat.v, p + 0x30);
            ++i;
            offset += sizeof(o->items[0]);
        } while (i < count);
    }
}

void character_lights_build_matrices(Setup *setup)
{
    float matrix[16];
    int count, i, first;
    scene_get_view_matrix(matrix);
    count = setup->directional_count;
    first = 3 < count ? 3 : count;
    for (i = 0; i < first; ++i) {
        Light *light = &setup->lights[i];
        setup->groups[0].axis[0][i] = light->axis[0];
        setup->groups[0].axis[1][i] = light->axis[1];
        setup->groups[0].axis[2][i] = light->axis[2];
        if (light->type < 5) {
            setup->groups[0].color[i][0] = light->color[0];
            setup->groups[0].color[i][1] = light->color[1];
            setup->groups[0].color[i][2] = light->color[2];
        } else {
            setup->groups[0].color[i][0] = setup->groups[0].color[i][1] =
                setup->groups[0].color[i][2] = 0.000001f;
        }
        setup->groups[0].color[i][3] = light->color[3];
    }
    for (i = 3; i < count; ++i) {
        int j = i - 3;
        Light *light = &setup->lights[i];
        setup->groups[1].axis[0][j] = light->axis[0];
        setup->groups[1].axis[1][j] = light->axis[1];
        setup->groups[1].axis[2][j] = light->axis[2];
        if (light->type < 5) {
            setup->groups[1].color[j][0] = light->color[0];
            setup->groups[1].color[j][1] = light->color[1];
            setup->groups[1].color[j][2] = light->color[2];
        } else {
            setup->groups[1].color[j][0] = setup->groups[1].color[j][1] =
                setup->groups[1].color[j][2] = 0.000001f;
        }
        setup->groups[1].color[j][3] = light->color[3];
    }
}

void character_lights_build_specular(void *obj)
{
    VectorView world[4], transposed[4], normal, a, b, up;
    Object *o = obj;
    VectorView *p = o->pose;
    scene_get_view_matrix(world);
    sceVu0TransposeMatrix(transposed, world);
    transposed[1][3] = transposed[2][3] = 0.0f;
    sceVu0CopyVector(normal, transposed[2]);
    sceVu0AddVector(a, p[1], normal);
    sceVu0Normalize(a, a);
    sceVu0AddVector(b, p[2], character_lights_view_forward_axis);
    sceVu0Normalize(b, b);
    o->transform[0][3] = b[0];
    o->transform[1][3] = b[1];
    o->transform[2][3] = b[2];
    o->distance = sceVu0InnerProduct(p[0], character_lights_specular_luminance_weights);
    sceVu0CopyVector(up, transposed[1]);
    if (0.0f == a[0] && 0.0f == a[1] && 0.0f == a[2]) a[0] = 1.0f;
    sceVu0OuterProduct(o->first[0], up, a);
    sceVu0OuterProduct(o->first[1], a, o->first[0]);
    sceVu0Normalize(o->first[0], o->first[0]);
    sceVu0Normalize(o->first[1], o->first[1]);
    sceVu0CopyVector(o->first[2], a);
    sceVu0CopyVector(o->first[3], character_lights_identity_translation);
    sceVu0TransposeMatrix(o->first, o->first);
    sceVu0CopyVector(o->first[3], character_lights_specular_map_center);
    if (0.0f == b[0] && 0.0f == b[1] && 0.0f == b[2]) b[0] = 1.0f;
    sceVu0OuterProduct(o->second[0], character_lights_specular_up_axis, b);
    sceVu0OuterProduct(o->second[1], b, o->second[0]);
    sceVu0Normalize(o->second[0], o->second[0]);
    sceVu0Normalize(o->second[1], o->second[1]);
    sceVu0CopyVector(o->second[2], b);
    sceVu0CopyVector(o->second[3], character_lights_identity_translation);
    sceVu0TransposeMatrix(o->second, o->second);
    sceVu0CopyVector(o->second[3], character_lights_specular_map_center);
    sceVu0CopyVector(o->center, p[0]);
}

void character_lights_set_ambient(char *arg0, char *arg1)
{
    sceVu0CopyVector((void *)((arg0 + 0xaa0)), (void *)arg1);
}

void character_lights_build_sets(void)
{
    extern __int128 character_lights_default_set[];
    extern __int128 character_lights_mirror_set[];
    extern __int128 character_lights_npc_set[];
    extern __int128 character_lights_player_set[];
    Vector ambient;
    Directional dir[3];
    Point a[6];
    int fa[6];
    Point b[3],c[3],d[2];
    Spot e[2],f[2],g,h[2],extra;
    int flags[3],fb[3],fc[3],fd[2],fe[2],ff[2],fh[2],fg;
    int selected=0,total=0;
    int i,n;
    __int128 *p,*first,*second,*third;
    character_lights_clear_sets();
    shadow_light_queue_clear_override();
    p=character_lights_default_set;
    n=light_count_directional_character();
    if(n) light_get_directional_char_by_room(dir,flags);
    for(i=0;i<n;i++,total++){
        if(total>=7) break;
        character_lights_add_directional(p,(Vec4 *)&dir[i].dir,(Vec4 *)&dir[i].color,flags[i]);
        if(i==n-1 && !selected){
            character_lights_set_specular(p,(__int128 *)&dir[i].dir,&character_lights_specular_light_color);
            ++selected;
        }
    }
    n=light_count_directional_world();
    if(n) light_get_directional_world(dir,flags);
    for(i=0;i<n;i++,total++){
        if(total>=7) break;
        character_lights_add_directional(p,(Vec4 *)&dir[i].dir,(Vec4 *)&dir[i].color,(flags[i]&0xf00)|2);
        if(i==n-1 && !selected){
            character_lights_set_specular(p,(__int128 *)&dir[i].dir,&character_lights_specular_light_color);
            ++selected;
        }
    }
    n=light_count_points_character();
    if(n){
        n=light_get_points_char_by_room(a,fa);
        for(i=0;i<n;i++) character_lights_add_point((unsigned char *)p,&a[i].point,&a[i].color,a[i].range.v[0],a[i].range.v[1],(fa[i]&0xf00)|10);
    }
    n=light_count_points_world();
    if(n){
        light_get_points_world(b,fb);
        for(i=0;i<n;i++) character_lights_add_point((unsigned char *)p,&b[i].point,&b[i].color,b[i].range.v[0],b[i].range.v[1],(fb[i]&0xf00)|11);
    }
    n=light_count_points_simple();
    if(n<4 && total<6){
        light_get_points_simple(c,fc);
        for(i=0;i<n;i++) character_lights_add_point((unsigned char *)p,&c[i].point,&c[i].color,c[i].range.v[0],c[i].range.v[1],(fc[i]&0xf00)|3);
        total+=n;
    }
    n=light_count_points_shadow();
    if(n){
        light_get_points_shadow(d,fd);
        for(i=0;i<n;i++) character_lights_add_point((unsigned char *)p,&d[i].point,&d[i].color,d[i].range.v[0],d[i].range.v[1],780);
    }
    n=light_count_spots_character();
    if(n){
        light_get_spots_character(e,fe);
        for(i=0;i<n;i++){
            character_lights_add_spot((State_1c3020 *)p,(__int128 *)&e[i].light_position,(__int128 *)&e[i].light_direction,(__int128 *)&e[i].color,(float *)&e[i].range,(fe[i]&0xf00)|13);
        }
    }
    n=light_count_spots_world();
    if(n){
        light_get_spots_world(f,ff);
        for(i=0;i<n;i++){
            f[i].light_direction.v[3]=0.0f;
            character_lights_add_spot((State_1c3020 *)p,(__int128 *)&f[i].light_position,(__int128 *)&f[i].light_direction,(__int128 *)&f[i].color,(float *)&f[i].range,(ff[i]&0xf00)|14);
        }
    }
    if(light_count_spots_simple()==1 && total<6){
        light_get_spots_simple(&g,&fg);
        character_lights_add_spot((State_1c3020 *)p,(__int128 *)&g.light_position,(__int128 *)&g.light_direction,(__int128 *)&g.color,(float *)&g.range,(fg&0xf00)|4);
    }
    n=light_count_spots_shadow();
    if(n){
        light_get_spots_shadow(h,fh);
        for(i=0;i<n;i++){
            h[i].light_direction.v[3]=0.0f;
            character_lights_add_spot((State_1c3020 *)p,(__int128 *)&h[i].light_position,(__int128 *)&h[i].light_direction,(__int128 *)&h[i].color,(float *)&h[i].range,783);
        }
    }
    if(flashlight_is_on()){
        flashlight_get_scaled_light(&extra);
        extra.light_direction.v[3]=0.0f;
        if(global_flag_is_set(5)) sceVu0ScaleVector(&extra.color,&extra.color,character_lights_flashlight_dim_scale);
        character_lights_add_spot((State_1c3020 *)p,(__int128 *)&extra.light_position,(__int128 *)&extra.light_direction,(__int128 *)&extra.color,(float *)&extra.range,16);
        if(!selected || !global_flag_is_set(5)) character_lights_set_specular(p,(__int128 *)&extra.light_direction,&character_lights_specular_light_color);
    }
    character_lights_directional_to_view((Obj *)p);
    character_lights_local_to_view((Obj_1c33f0 *)p);
    character_lights_build_matrices((Setup *)p);
    character_lights_build_specular(p);
    environment_get_character_ambient(&ambient);
    character_lights_set_ambient((void *)p, (void *)(&ambient));
    first=character_lights_mirror_set;
    second=character_lights_npc_set;
    third=character_lights_player_set;
    for(i=0;i<171;i++){
        *first++=*p;
        *second++=*p;
        *third++=*p++;
    }
    character_lights_build_player_set(character_lights_player_set);
    character_lights_build_mirror_set();
    character_lights_build_npc_set(character_lights_npc_set);
}

/* Ghidra draft. Types, field offsets and prototypes are provisional. */

int character_lights_compare_strength(const void *arg0,const void *arg1)
{
    return *(const float *)((const char *)arg0 + 0xc) >= *(const float *)((const char *)arg1 + 0xc);
}

int character_lights_add_local_as_direction(Destination *destination, Source_1c4030 *source, const Vector *target)
{
    Matrix transform;
    Vector relative, point;
    int index;

    scene_get_view_matrix(&transform);
    index = destination->count;
    if (index >= 5)
        return 0;
    sceVu0ScaleVector(&point, &source->first, source->initial.v[3]);
    sceVu0SubVector(&relative, target, &source->center);
    relative.v[3] = 0.0f;
    sceVu0ApplyMatrix(&relative, &transform, &relative);
    sh3_spatial_normalize3(&relative, &source->direction);
    if (index < 3) {
        destination->near_group.axis[0][index] = source->direction.v[0];
        destination->near_group.axis[1][index] = source->direction.v[1];
        destination->near_group.axis[2][index] = source->direction.v[2];
        destination->near_group.position[index].v[0] = point.v[0];
        destination->near_group.position[index].v[1] = point.v[1];
        destination->near_group.position[index].v[2] = point.v[2];
        destination->near_group.position[index].v[3] = 1.0f;
    } else {
        index -= 3;
        destination->far_group.axis[0][index] = source->direction.v[0];
        destination->far_group.axis[1][index] = source->direction.v[1];
        destination->far_group.axis[2][index] = source->direction.v[2];
        destination->far_group.position[index].v[0] = point.v[0];
        destination->far_group.position[index].v[1] = point.v[1];
        destination->far_group.position[index].v[2] = point.v[2];
        destination->near_group.position[index].v[3] = 1.0f;
    }
    return ++destination->count;
}

void character_lights_select_for_character(Destination *p)
{
    int i,n,used=0;
    int enabled=0;
    int active;
    Vector origin;
    Light_1c41a0 *order[12];
    active=current_character_get_light_origin(&origin);
    n=p->count_18;
    for(i=0;i<n;i++){
        Light_1c41a0 *l=&p->lights[i];
        int group=l->flags&0xf00;
        int type=l->flags&255;
        character_lights_calc_strength(l,(Vector *)&origin);
        if(!active && group==0x200) l->weight=0.1f+i;
        if(l->weight>1.1920929e-7f){
            if(group!=0x300){
                if(type>=10) order[used++]=l;
                else {
                    character_lights_add_local_as_direction(p,(Source_1c4030 *)l,&origin);
                    enabled=1;
                }
            } else shadow_light_queue_set_override(l);
        }
    }
    p->used=used;
    if(used){
        qsort(order,used,4,character_lights_compare_strength);
        for(i=0;i<n;i++) p->order[i]=order[i];
        character_set_lit((void *)(current_character_get()), 1);
    } else character_set_lit((void *)(current_character_get()), enabled);
}

void character_lights_build_mirror_set(void)
{
    Matrix view,inverse;
    Vector v;
    int room,i;
    Lights_1c4400 *p,*source;
    p=character_lights_get_mirror_set();
    source=character_lights_get_player_set();
    room=room_draw_get_room();
    if(room==0xcd || room==3){
        *p=*source;
        scene_get_view_matrix(&view);
        sceVu0InversMatrix(&inverse,&view);
        switch(room){
        case 3:
            for(i=0;i<p->numDir;i++){
                Directional_1c4400 *d=&p->directions[i];
                sceVu0CopyVector(&v,&d->source);
                v.v[0]*=-1.0f;
                sceVu0ApplyMatrix(&d->transformed,&view,&v);
            }
            for(i=0;i<p->numPoint;i++){
                Point_1c4400 *light=&p->points[i];
                light->source.v[0]=-122000.0f-light->source.v[0];
                sceVu0ApplyMatrix(&light->transformed,&view,&light->source);
            }
            break;
        case 0xcd:
            for(i=0;i<p->numDir;i++){
                Directional_1c4400 *d=&p->directions[i];
                sceVu0CopyVector(&v,&d->source);
                v.v[2]*=-1.0f;
                sceVu0ApplyMatrix(&d->transformed,&view,&v);
            }
            for(i=0;i<p->numPoint;i++){
                Point_1c4400 *light=&p->points[i];
                light->source.v[2]=122900.0f-light->source.v[2];
                sceVu0ApplyMatrix(&light->transformed,&view,&light->source);
            }
            break;
        }
        character_lights_build_matrices((Setup *)p);
    }
}

void character_lights_build_player_set(void *unused1)
{
    Vector pos, dir, reference;
    Matrix basis;
    int i;
    int changed = 0;
    Obj *state = character_lights_get_player_set();
    Player *player = character_get_player();
    int offset;
    Entry_1c4620 *entry;
    volatile int *type;
    Vector *axis;
    float dot;

    if (state->count) {
        i = 0;
        offset = 0;
        goto check;
body:
        entry = (Entry_1c4620 *)((char *)state + offset);
        type = &entry->type;
        if (*type == 16 && !(player->flags & 0x200)) {
            sceVu0ScaleVector(&pos, &entry->position, -1.0f);
            sceVu0ScaleVector(&dir, &entry->direction, 0.25f);
            character_lights_add_directional(state, (Vec4 *)&pos, (Vec4 *)&dir, 1);
            *type = 0;
            ++changed;
            --state->count;
            --state->local_light_count;
        }
        offset += sizeof(Entry_1c4620);
        ++i;
check:
        if (i < state->local_light_count)
            goto body;
    }
    if (!global_flag_is_set(5)) {
        reference = character_lights_ambient_luminance_weights;
        if (sceVu0InnerProduct(&state->axis, &reference) <= 0.3002f) {
            scene_get_view_matrix(&basis);
            sceVu0InversMatrix(&basis, &basis);
            flashlight_get_light(&dir, &pos);
            axis = &basis.row[2];
            dot = sh3_fpu_dot3(pos.v, axis->v);
            sceVu0ScaleVector(&state->axis, &state->axis, character_lights_fill_ambient_scale);
            if (!(dot <= 0.0f) || !changed) {
                if (changed)
                    sh3_scale_xyzw(&character_lights_flashlight_fill_color, &dir, dot);
                else {
                    const void *src;
                    void *out;

                    /* This assignment order only affects address register choice. */
                    src = &character_lights_flashlight_fill_color;
                    out = &dir;
                    sh3_scale_xyzw(src, out, 0.75f);
                }
                basis.row[2].v[1] = 0.0f;
                sceVu0Normalize(axis, axis);
                character_lights_add_directional(state, (Vec4 *)axis, (Vec4 *)&dir, 1);
                ++changed;
            }
        }
    }
    if (changed) {
        character_lights_directional_to_view(state);
        character_lights_build_matrices((Setup *)state);
    }
}

void character_lights_build_npc_set(void *unused1) {
    Obj_1c4890 *o = character_lights_get_npc_set();
    int i;
    for (i = 0; i < o->directional_count; i++) {
    }
    for (i = 0; i < o->local_light_count; i++) {
    }
    for (i = 0; i < o->f14; i++) {
    }
}

Descriptor *character_lights_get_shadow_caster(int index)
{
    extern Tab *character_lights_current_set;
    Tab *state = character_lights_current_set;
    Descriptor *entry;

    if (index < state->count) {
        entry = state->items[index];

        switch (entry->flags & 0xf00) {
        case 0:
        case 0x300:
        case 0x400:
            return entry;
        case 0x200:
        case 0x100:
            return character_lights_get_shadow_caster(index + 1);
        default:
            return 0;
        }
    }
    return 0;
}

void character_lights_keep_character_type(unsigned char *arg0, int arg1) {
    int i, limit, count;
    count = *(int *)(arg0 + 0x10);
    limit = count;
    if (count > 3)
        limit = 3;
    {
    int sourceOffset, outputOffset;
    if (0 < limit) {
    i = 0;
    sourceOffset = 0;
    outputOffset = 0;
    do {
        unsigned char *s = arg0 + sourceOffset;
        unsigned char t = s[0x6A0];
        if (t > 5) {
            if (t == arg1) {
                *(float *)(arg0 + outputOffset + 0x910) = *(float *)(s + 0x670);
                *(float *)(arg0 + outputOffset + 0x920) = *(float *)(s + 0x674);
                *(float *)(arg0 + outputOffset + 0x930) = *(float *)(s + 0x678);
            } else {
                *(float *)(arg0 + outputOffset + 0x910) = 0.0f;
                *(float *)(arg0 + outputOffset + 0x920) = 0.0f;
                *(float *)(arg0 + outputOffset + 0x930) = 0.0f;
            }
        }
        ++i;
        sourceOffset += 0x40;
        outputOffset += 4;
    } while (i < limit);
    }
    }
    {
    int j, sourceOffset;
    unsigned char *s;
    int i;
    if (count > 3) {
    i = 3;
    sourceOffset = 0xc0;
    do {
        unsigned char t;
        s = arg0 + sourceOffset;
        t = s[0x6A0];
        j = i - 3;
        if (t > 5) {
            if (t == arg1) {
                *(float *)(arg0 + j * 4 + 0x990) = *(float *)(s + 0x670);
                *(float *)(arg0 + j * 4 + 0x9A0) = *(float *)(s + 0x674);
                *(float *)(arg0 + j * 4 + 0x9B0) = *(float *)(s + 0x678);
            } else {
                *(float *)(arg0 + j * 4 + 0x990) = 0.0f;
                *(float *)(arg0 + j * 4 + 0x9A0) = 0.0f;
                *(float *)(arg0 + j * 4 + 0x9B0) = 0.0f;
            }
        }
        ++i;
        sourceOffset += 0x40;
    } while (i < count);
    }
    }
    if (*(int *)(arg0 + 0x14) != 0) {
        sceVu0CopyVector(arg0 + 0xA00, &character_lights_gray_specular_color);
    }
}

void character_lights_set_current(int arg0)
{
    extern int character_lights_current_set;
    character_lights_current_set = arg0;
    character_lights_select_for_character((Destination *)arg0);
}

void character_lights_select_set(int id)
{
    switch (id) {
    case 0x100:
        character_lights_set_current((int)character_lights_get_player_set());
        character_lights_keep_character_type(character_lights_get_player_set(), 6);
        break;
    case 0x180:
        character_lights_set_current((int)character_lights_get_mirror_set());
        character_lights_keep_character_type(character_lights_get_mirror_set(), 6);
        break;
    case 0x101:
        character_lights_set_current((int)character_lights_get_npc_set());
        character_lights_keep_character_type(character_lights_get_default_set(), 7);
        break;
    case 0x102:
        character_lights_set_current((int)character_lights_get_npc_set());
        character_lights_keep_character_type(character_lights_get_default_set(), 8);
        break;
    case 0x103:
        character_lights_set_current((int)character_lights_get_npc_set());
        character_lights_keep_character_type(character_lights_get_default_set(), 9);
        break;
    default:
        if (((int)id & 0x80) == 0) {
            character_lights_set_current((int)character_lights_get_default_set());
        } else if ((int)id >= 0x800 && (int)id < 0x982) {
            character_lights_set_current((int)character_lights_get_player_set());
            character_lights_keep_character_type(character_lights_get_player_set(), 6);
        } else {
            character_lights_set_current((int)character_lights_get_mirror_set());
        }
        break;
    }
}

 int character_lights_get_directions_1(void *p) { return sceVu0CopyMatrix(p, *(char **)0x1ea8ca0 + 0x8d0); }

 int character_lights_get_directions_2(void *p) { return sceVu0CopyMatrix(p, *(char **)0x1ea8ca0 + 0x950); }

 int character_lights_get_colors_2(void *p) { return sceVu0CopyMatrix(p, *(char **)0x1ea8ca0 + 0x990); }

 int character_lights_get_colors_1(void *p) { return sceVu0CopyMatrix(p, *(char **)0x1ea8ca0 + 0x910); }

/* Global type and signature provisional. */ int character_lights_get_local_count(void) { return (*(int **)0x1ea8ca0)[8]; }

int character_lights_has_second_group(void)
{
    extern Tab *character_lights_current_set;
    int result;
    if (3 < character_lights_current_set->value) result = 1;
    else result = 0;
    return result;
}

void character_lights_get_local(void *a0, void *a1, void *a2, float *a3, int t0) {
    extern Tab *character_lights_current_set;
    Descriptor *s = character_lights_current_set->items[t0];
    sceVu0CopyVector(a0, s->f50);
    sceVu0CopyVector(a1, s->f60);
    sceVu0CopyVector(a2, s->f10);
    a3[0] = s->f90;
    a3[1] = s->f94;
    a3[2] = s->f88;
    a3[3] = s->f8c;
}

unsigned int character_lights_get_local_type(int i) {
    extern unsigned char **character_lights_current_set; return *character_lights_current_set[i+628]; }

 int character_lights_get_specular_matrix(void *p) { return sceVu0CopyMatrix(p, *(char **)0x1ea8ca0 + 0xa60); }

float character_lights_get_specular_level(void) {
    extern float *character_lights_current_set; return character_lights_current_set[644]; }

 int character_lights_get_specular_color(void *p) {
     return sceVu0CopyVector(p, *(char **)0x1ea8ca0 + 0xa00); }

void character_lights_set_ambient_w_layered(void) {
    extern float *character_lights_current_set; character_lights_current_set[683] = 127.0f; }

void character_lights_set_ambient_w_plain(void) {
    extern float *character_lights_current_set; character_lights_current_set[683] = 124.0f; }

void character_lights_get_ambient(void *arg0)
{
    extern unsigned char *character_lights_current_set;
    extern void *current_character_get(void);
    unsigned char *iVar1;
    int lVar2;

    iVar1 = current_character_get();
    lVar2 = global_flag_is_set(5);
    if (!((lVar2 == 0) && (*(unsigned short *)(iVar1 + 0xc) < 0x981))) {
        sceVu0CopyVector(arg0,character_lights_current_set + 0xaa0);
    }
    else {
        room_draw_get_room();
        sceVu0CopyVector(arg0,character_lights_current_set + 0xaa0);
    }
}
