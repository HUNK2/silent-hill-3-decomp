/* effect/fog_particles: 0x001e6b20 to 0x001ebae0. The grouping is likely. */

#include "basic.h"
#include "vector.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-length-v1.h"
#include "ps2-helpers/ee-matrix-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "ps2-helpers/ee-unary-v1.h"
#include "ps2-helpers/ee-zero-v1.h"
#include "ps2-helpers/vu-components-v1.h"
#include "ps2-helpers/vu-geometry-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/effect/fog_particles.h"
#include "game/cutscene/cutscene_play.h"
#include "game/cutscene/cutscene_stream.h"
#include "game/file/file_server_requests.h"
#include "game/file/fsserve.h"
#include "game/graphics/draw_packet_list.h"
#include "game/main/frame_time.h"
#include "game/main/global_flags.h"
#include "game/map/room_lookup.h"

typedef struct Config Config;
typedef struct Environment Environment;

#define EMIT(value) ((draw_packet_write_cursor += 1)[-1] = (value))

/* GS display list setup. Packet descriptor types and buffer roles inferred. */

typedef union { __int128 quad; u64 halves[2]; } Descriptor;
struct Config {
    short kind;
    short range;
    short b;
    short y;
    short z;
    short top;
    short depth;
    short extra;
    unsigned char id;
    unsigned char flags;
    unsigned char shift;
    unsigned char strength;
    float value;
};
typedef struct { unsigned char before[0x20]; float motion[4]; unsigned char after[0x30]; } Particle;
struct Environment {
    Particle particles[933];
    float wind_velocity[4];
    char reserved15df0[0x20];
    float top_height;
    float bottom_height;
    float extra;
    char gap[28];
    float range;
    float a;
    float particle_size;
    float zoom;
    float y;
    float value;
    float height_limit;
    short particle_count;
    short other[4];
    short strength;
    short wind_mode;
    signed char y_shift;
    char unknown[5];
    short flags;
    char unused[14];
    int wind_change_frames;
    char tail[12];
    Config *current_setting;
};

typedef struct { char data[0x60]; } Entry;

typedef struct { Vector plane, center, lower, upper; } Entry_1e8270;
typedef struct {
    Vector position, velocity;
    int kind;
    float inverse_time;
    unsigned long long key;
} Entry_1e83a0;
typedef struct {
    char earlier[0x13d80];
    Entry_1e83a0 entries[174];
    char gap[0x28];
    float transition_time;
    char tail[12];
    short body_count;
} Environment_1e83a0;
/* The table stride and the full-width key are inferred from the loads. */
typedef struct {
    unsigned char prefix[0x28];
    unsigned long long key;
} Entry_1e8540;
typedef struct {
    Entry entries[933];
    float wind_velocity[4];
    char unknown[0x5c];
    float rate;
    char height_limit[4];
    short particle_count;
} Environment_1ea480;
typedef struct { __int128 row[4]; } MatrixView;

typedef struct {
    unsigned char prefix[0x15d80];
    Vector camera_position;
    Vector unknown_vector;
    Vector focus_position;
    Vector center_position;
    unsigned char before_limit[0x15e38 - 0x15dc0];
    float range;
    unsigned char before_height[0x15e50 - 0x15e3c];
    float height_limit;
    unsigned char before_fixed_height[0x15e62 - 0x15e54];
    signed char y_shift;
    unsigned char before_flags[0x15e68 - 0x15e63];
    unsigned short flags;
} Environment_1ea6f0;
/* MWCC packs the scale exponent into bits 2 through 5 of this byte. */
typedef struct {
    unsigned char low : 2;
    unsigned char exponent : 4;
    unsigned char high : 2;
} Scale;

typedef struct {
    Vec4 r[4];
} Mat;
typedef struct {
    float m[3][4];
    Vec4 t;
} Mat_1eac50;
typedef struct {
    char reserved0[0xc];
    int type;
    char reserved1[0xc];
    const short *source;
    Vector coordinates[2];
} Entry_1eace0;
typedef struct {
    char reserved[0x10e80];
    Entry_1eace0 entries[1];
} EntryStorage;

typedef struct { Vec3 points[5]; } Placement;
/* Inferred resource update state and vector locations. */
typedef struct {
    char prefix[0x15da0];
    float position[4];
    char position_gap[16];
    float anchor[4];
    char before_state[0x93];
    signed char mode;
    char before_pending[2];
    unsigned short pending, flags;
    char before_request[10];
    int request;
    char before_resource[4];
    void *resource;
    int status;
    char before_id[8];
    int id;
    char before_buffer[0x60];
    char buffer[12];
} Environment_1eb090;
/* Inferred environment controls, scene-frame windows and spatial regions. */
typedef struct { short minX, minZ, maxX, maxZ; unsigned short index; } Region;
typedef struct { int data[2]; unsigned short count; } Header;
typedef struct {
    char work[0x15da0];
    float x,y,z;
    char data[0xbc];
    unsigned short flags;
    char other[18];
    Header *stage_header;
    Region *regions;
    Config *settings;
    short *current_setting;
    int room;
} Environment_1ebae0;

extern void SyncDCache(void *, void *);
extern void InvalidDCache(void *, void *);
extern void sceVu0MulMatrix(Mat *, Mat *, Mat *);
extern void sceVu0OuterProduct(Vec4 *, Vec4 *, Vec4 *);
extern void sceVu0Normalize(Vec4 *, Vec4 *);
extern void sceVu0InversMatrix(Mat *, Mat *);
extern void sceVu0AddVector(Vector *, const Vector *, const Vector *);
extern void sceVu0ScaleVector(void *, const void *, float);
extern void sceVu0CopyVector(void *, const void *);
extern void sceVu0UnitMatrix(void *);
extern u64 *draw_packet_end_raw(void);
extern void draw_packet_set_state(void *, int);
extern float math_wrap_angle(float);
extern float math_vector_heading(const float *);
extern void math_heading_to_vector(float *, float);
extern void math_heading_to_scaled_vector(float *, float, float);
extern float math_random_float(void);
extern void math_random_vector(float *, float);
extern float math_random_biased(float, float);
extern void math_triangle_normal(Entry_1e8270 *, const Vector *, const Vector *, const Vector *);
extern void math_vector_bounds(Vector *, Vector *, const Vector *, int);
extern void memory_clear(void *, int);
extern void memory_fill_words(void *, int, int);
extern void math_matrix_multiply(Mat_1eac50 *, Mat_1eac50 *, Mat_1eac50 *);
extern void fog_particles_apply_setting(Config *cfg);
extern void fog_particles_change_wind(unsigned mode);
extern void fog_particles_spawn_particle(Entry *);
extern void fog_particles_respawn_particle(Entry *);
extern Entry_1e8540 *fog_particles_find_body(unsigned long long key);
extern void fog_particles_load_colliders(void);
extern float fog_particles_update_constants;
extern float fog_particles_wall_contact_distance;
extern float fog_particles_wall_reach;
extern float fog_particles_inverse_wall_reach;
extern float fog_particles_opacity_noise_min;
extern float fog_particles_wrap_half_size;
extern float fog_particles_wrap_size;
extern float fog_particles_grid_cells_per_unit;
extern float fog_particles_block_scale;
extern float fog_particles_crowd_push_scale;
extern float fog_particles_inverse_fog_depth;
extern float fog_particles_target_opacity;
extern float fog_particles_grid_height_scale;
extern float fog_particles_wrap_height_above;
extern float fog_particles_wrap_height_below;
extern float fog_particles_wrap_height;
extern float D_0036b16c;
extern float fog_particles_draw_constants;
extern float fog_particles_screen_center_y;
extern float fog_particles_clip_size_scale;
extern float fog_particles_draw_particle_size;
extern float fog_particles_screen_aspect;
extern float fog_particles_screen_size_scale;
extern float fog_particles_inverse_particle_size;
extern float fog_particles_sprite_half_texture_size;
extern float fog_particles_draw_height_limit;
extern int fog_particles_lit_brightness;
extern float D_0036b1c4;
extern int fog_particles_unlit_brightness;
extern float fog_particles_draw_zoom;
extern unsigned fog_particles_uncached_packet_pointer;
extern float fog_particles_respawn_constants;
extern float fog_particles_respawn_height_scale;
extern Descriptor fog_particles_sprite_gif_tag;
extern Descriptor fog_particles_full_screen_gif_tag;
extern int fog_particles_alpha_test_reference;
extern float fog_particles_wind_mode_4_speed_max;
extern float fog_particles_wind_mode_4_spread;
extern char fog_particles_default_setting[];
extern char fog_particles_rooms_d2_ee_setting[];
extern Config fog_particles_rooms_b4_b7_setting;
extern const Placement fog_particles_room_d2_wall_bounds;
extern char fog_particles_room_9d_collider_path[];
extern u64 *draw_packet_write_cursor;
extern unsigned event_flags_0;
extern unsigned event_flags_32;
extern int fog_particles_use_normal_blend;
extern float fog_particles_updraft_strength;
extern char fog_particles_packet_buffer[];
extern u64 *fog_particles_setup_packet;
extern u64 *fog_particles_overlay_packet;
extern u64 *fog_particles_packet_texture_slot;
extern Scale fog_particles_packet_texture_slot_top_byte;
extern char fog_particles_cell_density[];
extern Entry_1e8540 fog_particles_bodies[];
extern MatrixView fog_particles_screen_matrix;
extern Quad fog_particles_camera_position;
extern const Vector fog_particles_center_position;
extern Vector fog_particles_light_position;
extern Quad fog_particles_wind_velocity[];
extern Vector D_01f1a1b0;
extern float D_01f1a1b8;
extern float fog_particles_overlay_scroll_u;
extern float fog_particles_overlay_scroll_v;
extern float fog_particles_range;
extern float fog_particles_particle_size;
extern float fog_particles_zoom;
extern float fog_particles_height_limit;
extern short fog_particles_particle_count;
extern short fog_particles_wall_count;
extern short fog_particles_body_count;
extern short fog_particles_wind_mode;
extern signed char fog_particles_y_shift;
extern unsigned short fog_particles_flags;
extern int fog_particles_color;

/* SH3_RODATA 0x003bfce0 */
static inline void random_motion(float limit, float *motion)
{
    math_random_vector(motion, limit);
}
void fog_particles_change_wind(unsigned mode)
{
    extern Environment fog_particles_state;
    float *next = ((float *)0x70003ff0);
    float *dir = ((float *)0x70003fe0);
    float speed = 0.4f;
    float jitter = 0.1f;
    float angle, prior, step;
    int i, offset;
    float magnitude;

    switch (mode) {
    case 1:
    case 3:
        ((float *)0x70003ff0)[0] = math_random_float() - 0.5f;
        ((float *)0x70003ff0)[1] = 0.0f;
        ((float *)0x70003ff0)[2] = math_random_float() - 0.5f;
        break;
    case 2:
        sh3_zero_quad(next);
        jitter = 0.0f;
        break;
    case 17:
        ((float *)0x70003ff0)[0] = math_random_float() - 0.5f;
        ((float *)0x70003ff0)[1] = 0.0f;
        ((float *)0x70003ff0)[2] = math_random_float() - 0.5f;
        speed = 0.2f;
        jitter = 0.0f;
        break;
    case 5:
        math_heading_to_vector(((float *)0x70003ff0), 3.14159274f + 3.14159274f * (math_random_float() - 0.5f) / 4.0f);
        ((float *)0x70003ff0)[1] = 0.1f * math_random_float();
        break;
    case 6:
        math_heading_to_vector(((float *)0x70003ff0), 3.14159274f * (math_random_float() - 0.5f) / 4.0f);
        ((float *)0x70003ff0)[1] = 0.1f * math_random_float();
        break;
    case 7:
        math_heading_to_vector(((float *)0x70003ff0), 3.14159274f * (math_random_float() - 0.5f) / 4.0f - 1.57079637f);
        ((float *)0x70003ff0)[1] = 0.1f * math_random_float();
        break;
    case 8:
        math_heading_to_vector(((float *)0x70003ff0), 1.57079637f + 3.14159274f * (math_random_float() - 0.5f) / 4.0f);
        ((float *)0x70003ff0)[1] = 0.1f * math_random_float();
        break;
    case 9:
        math_heading_to_vector(((float *)0x70003ff0), 2.3561945f + 3.14159274f * (math_random_float() - 0.5f) / 4.0f);
        ((float *)0x70003ff0)[1] = 0.1f * math_random_float();
        break;
    case 10:
        math_heading_to_vector(((float *)0x70003ff0), 0.785398185f + 3.14159274f * (math_random_float() - 0.5f) / 4.0f);
        ((float *)0x70003ff0)[1] = 0.1f * math_random_float();
        break;
    case 11:
        math_heading_to_vector(((float *)0x70003ff0), 3.14159274f * (math_random_float() - 0.5f) / 4.0f - 0.785398185f);
        ((float *)0x70003ff0)[1] = 0.1f * math_random_float();
        break;
    case 12:
        math_heading_to_vector(((float *)0x70003ff0), 3.14159274f * (math_random_float() - 0.5f) / 4.0f - 2.3561945f);
        ((float *)0x70003ff0)[1] = 0.1f * math_random_float();
        break;
    case 4:
        ((float *)0x70003ff0)[0] = fog_particles_wind_mode_4_spread * (math_random_float() - 0.5f);
        ((float *)0x70003ff0)[1] = fog_particles_updraft_strength * (0.5f + math_random_float());
        ((float *)0x70003ff0)[2] = fog_particles_wind_mode_4_spread * (math_random_float() - 0.5f);
        speed = fog_particles_wind_mode_4_speed_max * math_random_float();
        break;
    case 13:
        ((float *)0x70003ff0)[0] = 0.5f;
        ((float *)0x70003ff0)[1] = jitter;
        ((float *)0x70003ff0)[2] = 0.0f;
        speed = 0.2f;
        break;
    case 14:
        ((float *)0x70003ff0)[0] = -(0.2f * math_random_float()) - 0.2f;
        ((float *)0x70003ff0)[1] = 0.1f + 0.2f * math_random_float();
        ((float *)0x70003ff0)[2] = -(0.5f * math_random_float()) - 0.8f;
        speed = 1.0f;
        break;
    case 15:
        math_heading_to_vector(((float *)0x70003ff0), 2.61799383f + 0.08726646f * (math_random_float() - 0.5f));
        ((float *)0x70003ff0)[1] = -0.1f;
        speed = 0.3f;
        jitter = 0.0f;
        break;
    case 16:
        ((float *)0x70003ff0)[0] = math_random_float() - 0.5f;
        ((float *)0x70003ff0)[1] = 0.0f;
        ((float *)0x70003ff0)[2] = math_random_float() - 0.5f;
        speed = 0.1f;
        jitter = 0.0f;
        break;
    case 18:
        ((float *)0x70003ff0)[0] = 1.0f + math_random_float();
        ((float *)0x70003ff0)[1] = 0.1f * math_random_float();
        ((float *)0x70003ff0)[2] = 0.1f + 0.1f * math_random_float();
        speed = 0.7f;
        break;
    default:
        ((float *)0x70003ff0)[0] = math_random_float() - 0.5f;
        ((float *)0x70003ff0)[1] = 0.1f * math_random_float();
        ((float *)0x70003ff0)[2] = math_random_float() - 0.5f;
        break;
    }

    ((float *)0x70003ff0)[3] = 0.0f;
    sh3_vu_normalize3(next, next);
    sh3_vu_scale4(next, next, speed);
    math_random_vector(((float *)0x70003fe0), 0.5f);
    sh3_vu_normalize3(dir, dir);
    sh3_vu_scale4(dir, dir, jitter);
    sh3_vu_add4(next, next, dir);

    if (0.0f == fog_particles_state.wind_velocity[0] &&
        0.0f == fog_particles_state.wind_velocity[1] && 0.0f == fog_particles_state.wind_velocity[2])
        goto save_direction;
    {
        prior = math_vector_heading(fog_particles_state.wind_velocity);
        angle = math_wrap_angle(prior - math_vector_heading(((float *)0x70003ff0)));
        magnitude = angle;
        magnitude = sh3_unary_abs(magnitude);
        if (magnitude <= 1.04719758f)
            goto save_direction;
        {
            if (angle < 0.0f)
                step = -1.0f;
            else if (angle > 0.0f)
                step = 1.0f;
            else
                step = 0.0f;
            prior += 1.04719758f * step;
            math_heading_to_scaled_vector(((float *)0x70003fe0), prior, sh3_length_xz(next));
            ((float *)0x70003ff0)[0] = ((float *)0x70003fe0)[0];
            ((float *)0x70003ff0)[2] = ((float *)0x70003fe0)[2];
        }
    }
save_direction:
    sh3_transfer_quad(next, fog_particles_state.wind_velocity);
    fog_particles_state.wind_change_frames += (int)math_random_biased(-300.0f, 0.1f);
    magnitude = (float)fog_particles_state.wind_change_frames;
    if (magnitude < 300.0f)
        goto reset_span;
    if (magnitude <= 900.0f)
        goto start_update;
reset_span:
    fog_particles_state.wind_change_frames = 600;
start_update:

    i = 0;
    for (offset = 0; i < fog_particles_state.particle_count; ++i) {
        random_motion(0.5f, ((Particle *)((char *)fog_particles_state.particles + offset))->motion);
        offset += sizeof(Particle);
    }
}

void fog_particles_init(void)
{
    extern char fog_particles_state[];
    memory_clear(fog_particles_state, 0x15e90);
    fog_particles_build_packets();
    fog_particles_uncached_packet_pointer = (unsigned)fog_particles_packet_buffer | 0x20000000;
    fog_particles_set_color(128, 128, 128, 128);
    fog_particles_update_stage();
    fog_particles_reset();
}

void fog_particles_build_packets(void)
{
    Descriptor a = fog_particles_sprite_gif_tag;
    Descriptor b = fog_particles_full_screen_gif_tag;
    u64 *start;
    int i;
    SyncDCache(fog_particles_packet_buffer, (void *)((unsigned int)fog_particles_packet_buffer + 0x19000));
    InvalidDCache(fog_particles_packet_buffer, &fog_particles_setup_packet);
    start = (u64 *)fog_particles_packet_buffer;
    for (i = 0; i < 700; ++i) {
        draw_packet_begin_raw(start);
        draw_packet_add_tag_copy(&a);
        EMIT(0x5d);
        EMIT(0x3f80000080808080ULL);
        draw_packet_write_cursor += 2;
        EMIT(0x3f80000000808080ULL);
        draw_packet_write_cursor += 10;
        draw_packet_close_tag();
        start = draw_packet_end_raw();
    }
    fog_particles_overlay_packet = start;
    draw_packet_begin_raw(start);
    draw_packet_add_tag_copy(&b);
    EMIT(0x56);
    EMIT(0x3f80000080808080ULL);
    ++draw_packet_write_cursor;
    EMIT(0x00ffffff70007000ULL);
    ++draw_packet_write_cursor;
    EMIT(0x00ffffff90009000ULL);
    draw_packet_close_tag();
    start = draw_packet_end_raw();
    fog_particles_setup_packet = start;
    draw_packet_begin_raw(start);
    draw_packet_add_tag(0x1000000000008000ULL, 14);
    EMIT(0);
    EMIT(0x3f);
    EMIT(0);
    EMIT(0x49);
    EMIT(1);
    EMIT(0x46);
    EMIT(0x13a0001c0ULL);
    EMIT(0x4e);
    draw_packet_close_tag();
    start = draw_packet_end_raw();
    draw_packet_begin_raw(start);
    draw_packet_add_tag(0x1000000000000000ULL, 14);
    fog_particles_packet_texture_slot = draw_packet_write_cursor;
    EMIT(0);
    EMIT(6);
    EMIT(0);
    EMIT(8);
    if (fog_particles_use_normal_blend) {
        EMIT(0x44);
        EMIT(0x42);
    } else {
        EMIT(0x48);
        EMIT(0x42);
    }
    EMIT(0xffffffff00000061ULL);
    EMIT(0x14);
    EMIT(((u64)fog_particles_alpha_test_reference << 4) | 0x5000d);
    EMIT(0x47);
    draw_packet_close_tag();
    draw_packet_end_raw();
    draw_packet_set_state(start, 1);
}

void fog_particles_apply_setting(Config *cfg)
{
    extern Environment fog_particles_state;
    extern void fog_particles_change_wind(int);
    unsigned char flags;
    unsigned char reset;
    float range,twice,x,y,z,scale,half;
    int shift,old;
    if(cfg==fog_particles_state.current_setting) {
        if((fog_particles_state.wind_change_frames=fog_particles_state.wind_change_frames-frame_get_step())<=0) fog_particles_change_wind(fog_particles_state.wind_mode);
        return;
    }
    fog_particles_state.current_setting=cfg;
    if(!cfg) {
        fog_particles_state.particle_count=0;
        fog_particles_state.current_setting=0;
        return;
    }
    flags=cfg->flags;
    range=cfg->range;
    reset=0;
    if(range>2000.0f+fog_particles_state.range) reset=1;
    twice=2.0f*range;
    fog_particles_state.range=range;
    fog_particles_wrap_half_size=range;
    fog_particles_respawn_constants=range;
    fog_particles_grid_cells_per_unit=4.0f/range;
    fog_particles_wrap_size=twice;
    fog_particles_block_scale=2.0f/range;
    x=cfg->b;
    fog_particles_state.particle_size=x;
    fog_particles_update_constants=x;
    fog_particles_draw_particle_size=x;
    fog_particles_wall_contact_distance=10.0f+x;
    fog_particles_inverse_particle_size=1.0f/x;
    y=cfg->y;
    fog_particles_state.y=y;
    fog_particles_wall_reach=y;
    fog_particles_inverse_wall_reach=1.0f/y;
    z=cfg->z;
    fog_particles_state.height_limit=z;
    fog_particles_draw_height_limit=z;
    fog_particles_state.extra=cfg->extra;
    old=fog_particles_state.wind_mode;
    fog_particles_state.wind_mode=cfg->id;
    if(fog_particles_state.wind_mode!=old) fog_particles_change_wind(fog_particles_state.wind_mode);
    if(flags&1) {
        fog_particles_state.top_height=cfg->top;
        fog_particles_state.bottom_height=cfg->top-cfg->depth;
        fog_particles_inverse_fog_depth=1.0f/cfg->depth;
    } else fog_particles_state.top_height=-3.402823466e38f;
    shift=fog_particles_state.y_shift=cfg->shift;
    if(shift>1) {
        scale=1<<(shift-1);
        fog_particles_respawn_height_scale=1.0f/scale;
    } else {
        scale=1;
        fog_particles_respawn_height_scale=1.0f;
    }
    fog_particles_grid_height_scale=1<<shift;
    half=range/scale;
    fog_particles_wrap_height_above=shift<2?range:half;
    fog_particles_wrap_height_below=shift==0?range:0;
    fog_particles_wrap_height=shift==0?twice:half;
    D_0036b16c=2.0f*(shift<2?range:half);
    fog_particles_state.strength=cfg->strength;
    fog_particles_target_opacity=(unsigned)cfg->strength;
    fog_particles_opacity_noise_min=-fog_particles_target_opacity/32.0f;
    fog_particles_state.value=cfg->value;
    fog_particles_set_count(cfg->kind);
    fog_particles_state.flags=(fog_particles_state.flags&0xff00)|flags;
    if(reset) fog_particles_respawn_all();
}

void fog_particles_reset(void)
{
    fog_particles_reset_motion();
    fog_particles_respawn_all();
}

static inline void clear_quadword(Quad *destination)
{
    sh3_zero_quad(destination);
}
void fog_particles_reset_motion(void)
{
    clear_quadword(fog_particles_wind_velocity);
    fog_particles_change_wind(fog_particles_wind_mode);
    memory_fill_words(fog_particles_cell_density, 0x3f800000, 0x200);
}

void fog_particles_respawn_all(void)
{
    extern Entry fog_particles_state[];
    int count;
    Entry *entry;
    entry = fog_particles_state;
    if ((count = fog_particles_particle_count) > 0) {
        do {
            fog_particles_spawn_particle(entry++);
        } while (--count > 0);
    }
    sh3_zero_quad(&D_01f1a1b0);
    D_01f1a1b8 = -1.0f;
    fog_particles_overlay_scroll_u = math_random_float();
    fog_particles_overlay_scroll_v = math_random_float();
}

/* Signature and global addresses provisional. */  void fog_particles_clear_walls(void) { *(short *)0x1f1a1e6 = 0; }

void fog_particles_add_wall(const Vector *points)
{
    extern unsigned char fog_particles_state[];
    Vector total;
    int i;
    int index = fog_particles_wall_count++;
    Entry_1e8270 *entry = (Entry_1e8270 *)(fog_particles_state + index * sizeof(Entry_1e8270) + 0x10e80);
    math_vector_bounds(&entry->lower, &entry->upper, points, 4);
    entry->lower.v[0] -= 10.0f;
    entry->lower.v[2] -= 10.0f;
    entry->upper.v[0] += 10.0f;
    entry->upper.v[2] += 10.0f;
    entry->upper.v[3] = 0.0f;
    entry->lower.v[3] = 0.0f;

    sh3_zero_quad(&total);
    for (i = 0; i < 4; ++i)
        sh3_vu_add4(&total, &total, &points[i]);
    sh3_vu_scale4(&entry->center, &total, 0.25f);
    math_triangle_normal(entry, &points[0], &points[1], &points[2]);
}

/* Signature and global addresses provisional. */  void fog_particles_clear_bodies(void) { *(short *)0x1f1a1e8 = 0; }

void fog_particles_set_sphere(unsigned long long key, const Vector *position, float scale)
{
    extern Environment_1e83a0 fog_particles_state;
    Entry_1e83a0 *entry;
    entry = (Entry_1e83a0 *)fog_particles_find_body(key);
    if (!entry) {
        int index = fog_particles_state.body_count++;
        entry = &fog_particles_state.entries[index];
    }
    sh3_copy_quad(&entry->position, position);
    sh3_zero_quad(&entry->velocity);
    entry->position.v[3] = scale;
    entry->velocity.v[3] = fog_particles_state.transition_time;
    entry->inverse_time = 1.0f / fog_particles_state.transition_time;
    entry->key = key;
    entry->kind = 0;
}

void fog_particles_set_cylinder(unsigned long long key, const Vector *position, float scale)
{
    extern Environment_1e83a0 fog_particles_state;
    Entry_1e83a0 *entry;
    entry = (Entry_1e83a0 *)fog_particles_find_body(key);
    if (!entry) {
        int index = fog_particles_state.body_count++;
        entry = &fog_particles_state.entries[index];
    }
    sh3_copy_quad(&entry->position, position);
    sh3_zero_quad(&entry->velocity);
    entry->position.v[3] = scale;
    entry->velocity.v[3] = fog_particles_state.transition_time;
    entry->inverse_time = 1.0f / fog_particles_state.transition_time;
    entry->key = key;
    entry->kind = 1;
}

Entry_1e8540 *fog_particles_find_body(unsigned long long key)
{
    int count = fog_particles_body_count;
    Entry_1e8540 *entry = fog_particles_bodies;
    if (count > 0) {
        do {
            if (entry->key == key) return entry;
            --count;
            ++entry;
        } while (count > 0);
    }
    return 0;
}

void fog_particles_apply_draft(void)
{
    extern const Vector fog_particles_draft_target;
    Vector *delta = (Vector *)0x70003ff0;
    float scale;
    signed char y_shift;
    int x, y, z, cell, gx, gy;
    unsigned corner;

    sh3_vec_direction(&fog_particles_center_position, &fog_particles_draft_target, delta);
    scale = 4.0f / fog_particles_range;
    sh3_vu_scale4(delta, delta, scale);
    y_shift = fog_particles_y_shift;
    if (y_shift)
        delta->v[1] *= (float)(1 << y_shift);

    x = sh3_fpu_trunc_minus_sign(delta->v[0] - 0.5f) & 7;
    y = sh3_fpu_trunc_minus_sign(delta->v[1] - 0.5f) & 7;
    z = sh3_fpu_trunc_minus_sign(delta->v[2] - 0.5f) & 7;
    corner = 0;
    cell = x | (y << 3) | (z << 6);
    do {
        int row = (int)corner >> 1;
        int gz;
        gx = x + (corner & 1);
        gy = y + (row & 1);
        gz = z + ((int)corner >> 2);
        if (gx < 0 || gy < 0 || gz < 0 || 7 < gx || 7 < gy || 7 < gz)
            goto next;
        *(volatile float *)((char *)0x70000000 + cell * sizeof(float) + 0x800) -= (float)fog_particles_particle_count;
next:
        ++corner;
    } while ((int)corner < 8);
}

void fog_particles_set_color(int arg0, int arg1, int arg2, int arg3)
{
    fog_particles_color = (((unsigned)(arg3 & 0xff) << 24) | (((unsigned)(arg2 & 0xff) * 0x10000) | ((arg0 & 0xff) | ((unsigned)(arg1 & 0xff) * 0x100))));
}

void fog_particles_set_count(int count)
{
    extern Environment_1ea480 fog_particles_state;
    int offset;
    int previous;

    if (count <= 0) {
        fog_particles_state.particle_count = 0;
    } else {
        if (count > 700)
            count = 700;

        previous = fog_particles_state.particle_count;
        if (previous < count) {
            if (previous < count) {
                offset = previous * (int)sizeof(Entry);
                do {
                    fog_particles_respawn_particle((Entry *)((char *)fog_particles_state.entries + offset));
                    ++previous;
                    offset += (int)sizeof(Entry);
                } while (previous < count);
            }
        }
        fog_particles_state.particle_count = count;
        fog_particles_crowd_push_scale = fog_particles_state.rate / (float)count;
    }
}

void fog_particles_set_zoom(float scale0)
{
    float value0;

    fog_particles_zoom = scale0;
    fog_particles_draw_zoom = scale0;
    value0 = fog_particles_particle_size;
    fog_particles_screen_size_scale = (value0 * scale0);
    fog_particles_clip_size_scale = (value0 * scale0);
}

void fog_particles_set_screen_scale(float a,float b) { float x=b/a; float y=fog_particles_particle_size*fog_particles_zoom; fog_particles_screen_aspect=x; y=a*y; fog_particles_screen_size_scale=y; fog_particles_clip_size_scale=y; }

void fog_particles_set_height_limit(float x) { fog_particles_height_limit=x; fog_particles_draw_height_limit=x; }

void fog_particles_set_screen_matrix(const MatrixView *source)
{
    sh3_copy_matrix4(&fog_particles_screen_matrix, source);
}

void fog_particles_follow_position(const Vector *value)
{
    extern Vector fog_particles_focus_position;
    if (!(fog_particles_flags & 0x40))
        sh3_copy_quad(&fog_particles_focus_position, value);
}

void fog_particles_fix_position(const void *position)
{
    extern unsigned char fog_particles_focus_position[16];
    fog_particles_flags |= 0x40;
    sh3_copy_quad(fog_particles_focus_position, position);
}

void fog_particles_set_draft_target(const Quad *source)
{
    extern Quad fog_particles_draft_target;
    sh3_geo_point(&fog_particles_draft_target, source);
}

void fog_particles_clear_draft_target(void)
{
    extern Quad fog_particles_draft_target;
    sh3_zero_quad(&fog_particles_draft_target);
}

void fog_particles_set_camera_position(const Quad *source)
{
    sh3_copy_quad(&fog_particles_camera_position, source);
}

void fog_particles_update_center(void)
{
    extern Environment_1ea6f0 fog_particles_state;
    Vector delta, original;
    float length;
    /* Only set when flag 0x20 or 0x800 is on, the same flags that guard its use. */
    float slope;
    /* Helper arguments: this declaration and assignment order was chosen only
       to reproduce the original address registers. */
    const void *start;
    const void *end;
    void *difference;

    difference = &delta;
    end = &fog_particles_state.focus_position;
    start = &fog_particles_state.camera_position;
    sh3_vu_sub4(difference, end, start);
    length = sh3_length_xyz(delta.v);
    if (fog_particles_state.flags & 0x20) {
        sh3_transfer_quad(&fog_particles_state.center_position, &original);
        slope = delta.v[0] / sh3_unary_abs(delta.v[2]);
    }
    if (fog_particles_state.flags & 0x800) {
        sh3_transfer_quad(&fog_particles_state.center_position, &original);
        slope = delta.v[2] / sh3_unary_abs(delta.v[0]);
    }
    if (!(length <= 2000.0f)) {
        sceVu0ScaleVector(&delta, &delta, 2000.0f / length);
        sceVu0AddVector(&fog_particles_state.center_position, &fog_particles_state.camera_position, &delta);
    } else {
        sh3_transfer_quad(&fog_particles_state.focus_position, &fog_particles_state.center_position);
        if (fog_particles_state.y_shift)
            fog_particles_state.center_position.v[1] = fog_particles_state.height_limit;
    }

    if (fog_particles_state.flags & 0x20) {
        float limit = fog_particles_state.range;
        slope *= original.v[2] - fog_particles_state.focus_position.v[2];
        if (!(slope <= limit))
            slope = limit;
        if (slope < -limit)
            slope = -limit;
        fog_particles_state.center_position.v[2] = original.v[2];
        fog_particles_state.center_position.v[0] += slope;
        fog_particles_state.center_position.v[1] = original.v[1];
    }
    if (fog_particles_state.flags & 0x800) {
        float limit = fog_particles_state.range;
        slope *= original.v[0] - fog_particles_state.focus_position.v[0];
        if (!(slope <= limit))
            slope = limit;
        if (slope < -limit)
            slope = -limit;
        fog_particles_state.center_position.v[0] = original.v[0];
        fog_particles_state.center_position.v[1] = original.v[1];
        fog_particles_state.center_position.v[2] += slope;
    }
    sceVu0CopyVector((Vector *)0x70003ff0, &delta);
    sceVu0CopyVector((Vector *)0x70003fe0, &original);
}

void fog_particles_set_light_position(const Vector *source)
{
    sh3_copy_quad(&fog_particles_light_position, source);
    fog_particles_light_position.v[3] = 1.0f;
}

void fog_particles_enable_light(void) { fog_particles_flags |= 4; }

void fog_particles_disable_light(void) { fog_particles_flags &= ~4; }

void fog_particles_set_wind_mode(int x) { if (x<0 || x>=19) x=0; fog_particles_wind_mode=x; }

/* Signature and global addresses provisional. */  void fog_particles_set_time_step(float x) { *(float *)0x1f1a1ac = x; }

void fog_particles_set_texture_window(void)
{
    fog_particles_sprite_half_texture_size = 0.5f * (50.0f / (float)(1 << fog_particles_packet_texture_slot_top_byte.exponent));
}

void fog_particles_set_brightness(int x,int y,float f) { fog_particles_lit_brightness=x; D_0036b1c4=f; fog_particles_unlit_brightness=y; }

void fog_particles_set_screen_center(int arg0,int arg1)
{
    fog_particles_draw_constants = (float)(unsigned)arg0;
    fog_particles_screen_center_y = (float)(unsigned)arg1;
}

/* Signature and global addresses provisional. */  long long *fog_particles_get_texture_slot(void) { return *(long long **)0x1f04388; }

void fog_particles_set_spot_light(Vec4 *arg0, Vec4 *arg1, Vec4 *arg2, float f12, float f13, float f14) {
    extern Mat fog_particles_light_matrix;
    Vec4 tmp;
    Mat proj;
    Mat view;
    sceVu0UnitMatrix(&view);
    sceVu0UnitMatrix(&proj);
    sceVu0OuterProduct(&tmp, arg2, arg1);
    sceVu0OuterProduct(arg2, &tmp, arg1);
    sceVu0Normalize(&view.r[0], &tmp);
    view.r[0].w = 0.0f;
    sceVu0Normalize(&view.r[1], arg2);
    view.r[1].w = 0.0f;
    sceVu0Normalize(&view.r[2], arg1);
    view.r[2].w = 0.0f;
    sceVu0CopyVector(&view.r[3], arg0);
    view.r[3].w = 1.0f;
    sceVu0InversMatrix(&view, &view);
    {
        float w = f12 + f12;
        float h = f13 + f13;
        float n = 1.0f;
        proj.r[3].w = 0.0f;
        proj.r[0].x = 2.0f / w;
        proj.r[1].y = 2.0f / h;
        proj.r[2].w = 1.0f;
        proj.r[2].z = (f14 + n) / (f14 - n);
        proj.r[3].z = (-2.0f * (f14 * n)) / (f14 - n);
    }
    sceVu0MulMatrix(&fog_particles_light_matrix, &proj, &view);
}

void fog_particles_set_point_light(Vec4 *arg0, float arg1) {
    extern Mat_1eac50 fog_particles_light_matrix;
    Mat_1eac50 a;
    Mat_1eac50 b;
    float s = 1.2f / arg1;
    sceVu0UnitMatrix(&a);
    sceVu0UnitMatrix(&b);
    a.m[0][0] = s;
    a.m[1][1] = s;
    a.m[2][2] = s;
    sceVu0ScaleVector(&b.t, arg0, -1.0f);
    b.t.w = 1.0f;
    math_matrix_multiply(&fog_particles_light_matrix, &a, &b);
}

void fog_particles_add_wall_from_bounds(const short *source)
{
    extern EntryStorage fog_particles_state;
    Vector corner[4];
    register Vector *corner2 = corner + 2;
    float scale;
    register Vector *corner3 = corner + 3;
    float left = source[0];
    register Vector *corner1 = corner + 1;
    Vector *corner0 = corner;
    Entry_1eace0 *entry;

    corner[0].v[0] = corner2->v[0] = left;
    corner[0].v[2] = corner[2].v[2] = source[2];
    corner1->v[0] = corner3->v[0] = source[3];
    corner[1].v[2] = corner[3].v[2] = source[5];
    corner[0].v[1] = corner[1].v[1] = source[1];
    corner[2].v[1] = corner[3].v[1] = source[4];

    sh3_vu_scale4(corner0, corner0, scale = 50.0f);
    sh3_vu_scale4(corner1, corner1, scale);
    sh3_vu_scale4(corner2, corner2, scale);
    sh3_vu_scale4(corner3, corner3, scale);

    entry = &fog_particles_state.entries[fog_particles_wall_count];
    fog_particles_add_wall(corner);
    entry->type = 0;
    entry->source = source;
}

void fog_particles_setup_stages_d2_ee(int id)
{
    Vec3 point __attribute__((aligned(16)));
    Placement placements __attribute__((aligned(16)));
    fog_particles_apply_setting((Config *)fog_particles_rooms_d2_ee_setting);
    fog_particles_clear_draft_target();
    switch (id) {
    case 0xe3: {
        float height = 1000.0f;
        if (!((event_flags_0 >> 4) & 1)) {
            Vec3 *start;
            float x = -60000.0f;
            point.x = x;
            point.y = height;
            fog_particles_fix_position((start = &point, point.z = 63500.0f, start));
            fog_particles_set_draft_target((__int128 *)&point);
            fog_particles_set_brightness(0x30, 0x30, 0.01f);
        }
        /* Fall through. */
    }
    default:
        fog_particles_set_wind_mode(4);
        fog_particles_set_color(0xcf, 0x97, 0x60, 0x8a);
        break;
    case 0xd2: {
        unsigned i, offset;
        const Placement *source;
        Placement *destination;
        fog_particles_set_wind_mode(0xc);
        if (!((event_flags_32 >> 30) & 1))
            fog_particles_change_wind(0xc);
        fog_particles_set_color(0x90, 0x90, 0x90, 0x80);
        fog_particles_set_brightness(0x80, 0x80, 0.01f);
        source = &fog_particles_room_d2_wall_bounds;
        destination = &placements;
        i = 0;
        offset = 0;
        *destination = *source;
        goto check;
    submit:
        fog_particles_add_wall_from_bounds((short *)((Vec3 *)((char *)placements.points + offset)));
        offset += sizeof(Vec3);
        ++i;
    check:
        if (i < 5)
            goto submit;
        break;
    }
    }
}

void fog_particles_setup_stages_b4_b7(int a0) {
    float pos[4];

    fog_particles_apply_setting(&fog_particles_rooms_b4_b7_setting);
    fog_particles_set_color(0xA0, 0xA0, 0xA0, 0xB4);
    fog_particles_clear_draft_target();
    switch (a0) {
    case 0xB7:
        break;
    case 0xB4:
        pos[0] = 100000.0f;
        pos[1] = 0.0f;
        pos[2] = 139000.0f - (float)(fog_particles_rooms_b4_b7_setting.range + fog_particles_rooms_b4_b7_setting.b);
        fog_particles_change_wind(8);
        fog_particles_set_draft_target((__int128 *)pos);
        break;
    }
}

void fog_particles_update_stage(void)
{
    extern Environment_1eb090 fog_particles_state;
    const float *anchor;
    const float *position;
    int id=map_get_room();
    switch(fog_particles_state.mode){
    case 2:
        if(id==fog_particles_state.id) goto update;
        fog_particles_state.mode=0;
    case 0:
        fog_particles_state.resource=0;
        fog_particles_state.status=0;
        fog_particles_state.pending=0;
        fog_particles_clear_walls();
        fog_particles_clear_bodies();
        fog_particles_apply_setting((Config *)fog_particles_default_setting);
        fog_particles_set_brightness(112,32,0.125f);
        fog_particles_state.id=id;
        fog_particles_state.mode=2;
        fog_particles_state.flags&=~256;
        switch(id){
        case 0x9d:
            if(!fsserve_file_exists(fog_particles_room_9d_collider_path)) return;
            fog_particles_state.request=file_server_read_file(fog_particles_room_9d_collider_path,0,fog_particles_state.buffer);
            fog_particles_state.mode=1;
            break;
        case 0xb4: case 0xb7:
            fog_particles_setup_stages_b4_b7(id);
            break;
        case 0xd7: case 0xd3: case 0xe3: case 0xd8: case 0xe0:
        case 0xee: case 0xd6: case 0xd5: case 0xd2:
            fog_particles_setup_stages_d2_ee(id);
            break;
        default:
            memory_clear(fog_particles_state.buffer,12);
            fog_particles_set_count(200);
        }
        return;
    case 1:
        if(!file_server_is_request_done(fog_particles_state.request,0)) return;
        fog_particles_state.resource=fog_particles_state.buffer;
        fog_particles_state.mode=2;
        fog_particles_load_colliders();
        fog_particles_update_setting();
        break;
    default:
update:
        position = fog_particles_state.position;
        anchor = fog_particles_state.anchor;
        if (!(sh3_fpu_distance_xz(position, anchor) <= 500.0f)) fog_particles_load_colliders();
        fog_particles_update_setting();
        return;
    }
}

/* Region bounds are stored in units of 50 world units. */
static inline int region_cell(float position)
{
    return (int)(position / 50.0f);
}
void fog_particles_update_setting(void)
{
    extern Environment_1ebae0 fog_particles_state;
    int scene = cutscene_get_id();
    float frame = cutscene_get_frame();

    if (frame == 0)
        frame = cutscene_stream_get_frame();
    fog_particles_state.flags &= ~0x400;
    switch (fog_particles_state.room) {
    case 0xd7: case 0xd3: case 0xe3: case 0xd8: case 0xe0: case 0xee: case 0xd6: case 0xd5: case 0xd2:
        if (scene == 62
            && ((frame >= 0.0f && frame <= 29.0f)
                || (frame > 1279.0f && frame <= 2109.0f)
                || (frame > 2289.0f && frame <= 2799.0f)
                || (frame > 2947.0f && frame <= 3184.0f)
                || (frame > 3659.0f && frame <= 4667.0f)
                || (frame > 5899.0f && frame <= 6079.0f))) {
            fog_particles_set_count(0);
        } else if (scene == 63 && frame <= 114.0f) {
            fog_particles_set_count(0);
        } else if (fog_particles_state.current_setting) {
            if (global_flag_is_set(5)) fog_particles_set_count(*fog_particles_state.current_setting);
            else fog_particles_set_count(*fog_particles_state.current_setting * 3 / 2);
        }
        break;
    }
    if (fog_particles_state.regions && fog_particles_state.stage_header) {
        int i;
        int count;
        short x;
        short z;
        Region *region;

        x = region_cell(fog_particles_state.x);
        z = region_cell(fog_particles_state.z);
        count = fog_particles_state.stage_header->count;
        region = fog_particles_state.regions;
        for (i = 0; i < count; i++, region++) {
            if (x >= region->minX && x <= region->maxX
                && z >= region->minZ && z <= region->maxZ) {
                fog_particles_apply_setting(&fog_particles_state.settings[region->index]);
                return;
            }
        }
        fog_particles_apply_setting(fog_particles_state.settings);
        /* Redundant, but it keeps the original's branch layout. */
        return;
    }
}
