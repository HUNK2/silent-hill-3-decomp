/* effect/room_screen_effects: 0x002f5460 to 0x002fb230. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-integer-v1.h"
#include "game/effect/room_screen_effects.h"
#include "game/character/character_spawn.h"
#include "game/effect/effect_projection.h"
#include "game/effect/fog_draw.h"
#include "game/effect/screen_filter.h"
#include "game/graphics/room_draw_programs.h"
#include "game/graphics/screen_tile_layer.h"
#include "game/main/global_flags.h"
#include "game/map/room_lookup.h"
#include "game/math/effect_math.h"
#include "game/model/character_texture_layer.h"
#include "game/sound/sd_sound_control.h"
#include "game/texture/noise_texture_layers.h"
#include "game/texture/texture_particle_draw.h"

typedef union Setting Setting;

/* Timing, effect parameters and channel roles inferred from call sites. */
typedef struct { unsigned long long a:2,b:2,c:2,d:2,unused:24,fix:8; } Alpha;
typedef union { __int128 q; Alpha alpha; float f[4]; unsigned char b[16]; } Params;
typedef union { __int128 q; unsigned char b[16]; } Params_2f5b90;
/* ALPHA register selectors A, B, C, D and the fixed blend coefficient. */
typedef union {
    unsigned word[4];
    float value[4];
    unsigned long long halves[2];
} QuadView;
typedef struct { unsigned char a:2, b:2, c:2, d:2, reserved[3], fix; } Alpha_2f5be0;
typedef struct { int data[3]; unsigned short kind, id; } Item;
/* Time-driven screen effect script. Names and roles are inferred.
 * blood_footprint_draw is a verified earlier neighbour, included only because the order
 * of two independent constant loads (1.0f before 32.0f in the second fade)
 * depends on what the compiler processed earlier. File grouping is not proven. */
/* Draw effect billboard. Color, position and brightness roles inferred. */
typedef union { __int128 quad; int i[4]; float f[4]; } Vec;
typedef struct { Vec *cursor; } Stream;
typedef struct { char data[22]; unsigned short tile; } Effect;
typedef struct { Vec header, offset, fields; float angle, alpha; int shape; } Params_2f5e00;
typedef struct { Vec *points, *extra, **uv; unsigned count; int mode; } Entry;
typedef union {
    unsigned word[4];
    float value[4];
} Quad_2f5e00;
typedef struct {
    int w[4];
} __attribute__((aligned(16))) Qw;
typedef struct Node {
    int pool_index;
    unsigned int flags;
    int update_step;
    unsigned short kind;
    char padE[0x12];
    float x;
    float y;
    float z;
    char pad2C[0x90];
    struct Node *next;
} Node;
/* Contiguous predecessor using related position and effect data. Scheduling context is tentative. */

/* Inferred position and interpolated effect intensity. */
typedef struct { char pad[32]; float x,y,z; } Actor;

/* The adjacent preset shares the same graphics settings API. */
/* The temporary packet is reused by the two settings interfaces. */
/* Quadword settings are interpreted according to the setter being called. */
/* The rendering preset updates two quadword settings when detail is enabled. */
/* Screen effect parameters and packed color roles provisional. */
union Setting {
    __int128 packed;
    unsigned long long pair[2];
    unsigned int words[4];
    float components[4];
};
typedef struct { int count[4]; } Counts;
/* Blend fields share the record with the color and the position. */
typedef union {
    __int128 quad;
    struct { unsigned long long a:2,b:2,c:2,d:2; unsigned char reserved[3],fix; } blend;
    int rgba[4];
    float value[4];
} Blend_2f6150;
typedef unsigned int quad __attribute__((mode(TI)));
typedef union { quad q; unsigned long long d[2]; unsigned int w[4]; } Pkt;

extern void sceVif1PkOpenGifTag(Stream *,__int128);
extern void sceVif1PkCloseGifTag(Stream *);
extern void sceVu0MulMatrix(Vec *,Vec *,Vec *);
extern void sceVu0ScaleVector(Vec *,Vec *,float);
extern void sceVu0TransMatrix(Vec *,Vec *,Vec *);
extern void sceVu0CopyVector(Vec *,Vec *);
extern void sceVu0FTOI0Vector(Vec *,Vec *);
extern void sceVu0UnitMatrix(Vec *);
extern void sceVu0RotMatrixY(Vec *,Vec *,float);
extern Node *character_get_first(void);
extern Actor *character_get_player(void);
extern Stream *effect_packet_get_current(int);
extern void effect_project_textured_point(Vec *,Vec *,Vec *,Vec *,Vec *);
extern int effect_get_world_screen_matrix(Vec *);
extern int sound_se_play_at(int, void *, int, int, float, float);
extern int sound_se_update_at(int, float, void *, int, int, int, float);
extern unsigned char game_data_get_action_level(void);
extern int game_data_is_extra_new_game(void);
extern int option_get_life_display(void);
extern int math_random_int(void);
extern float math_random_float(void);
extern int scene_set_ambient_color(float *);
extern int scene_get_ambient_color(float *);
extern int scene_set_colored_map_ambient(Params *);
extern int scene_get_colored_map_ambient(Params *);
extern int scene_set_map_vertex_color_scale(float *);
extern int scene_get_map_vertex_color_scale(float *);
extern void scene_set_background_color(int);
extern void light_add_local_fog(void *, int, int, int);
extern int battle_is_character_dead(Node *);
extern void battle_damage_player(int, Qw *, float);
extern void screen_filter_set_afterimage_alpha(int);
extern void screen_filter_set_alpha_test_ref(int);
extern void screen_filter_set_blur_spacing(int);
extern void screen_filter_set_blur_strength(int);
extern int screen_filter_get_blur_strength(void);
extern void screen_filter_set_blur(int, int, int, int, int, int, int);
extern Item *character_find_first_by_type(int);
extern void room_draw_get_layer_blend(void *);
extern void room_draw_set_layer_blend(void *);
extern void room_draw_set_layer_blend_alpha(unsigned);
extern void room_draw_set_layer_rgba(const void *);
extern void room_draw_get_layer_offset_scale(void *);
extern void room_draw_set_layer_offset_scale(const void *);
extern void screen_tile_set_blend(Setting *);
extern void screen_tile_get_color(Setting *);
extern void screen_tile_set_color(Setting *);
extern void noise_layer_get_texture(void *);
extern void noise_layer_get_blend(Setting *);
extern void noise_layer_set_blend(const Setting *);
extern void noise_layer_get_color(Setting *);
extern void noise_layer_set_color(const Setting *);
extern int noise_layer_get_dot_count(void);
extern void noise_layer_set_dot_count(int);
extern void noise_layer_set_dot_mask(int);
extern void noise_layer_set_dot_base(int);
extern void noise_layer_set_pattern_interval(int);
extern void noise_layer_set_filter_interval(int);
extern void noise_layer_set_double_interval(int);
extern void noise_layer_set_blend_weight(int);
extern void noise_layer_set_color_ramp(int);
extern void noise_layer_select(int);
extern void noise_layer_restore(void);
extern int noise_layer_get_contrast_gain(void);
extern void noise_layer_set_contrast_gain(int);
extern void noise_layer_set_contrast_center(int);
extern int noise_layer_get_fill_level(void);
extern void noise_layer_set_fill_level(int);
extern void noise_layer_set_row_mask(int);
extern void noise_layer_set_row_base(int);
extern void noise_color_ramp_set_mode(int, int);
extern void noise_layer_set_filter_mode(int);
extern int noise_layer_get_filter_mode(void);
extern void noise_layer_set_draw_mode(int);
extern void noise_layer_set_flags(int);
extern void texture_layer_set_texture(Params *);
extern void texture_layer_get_blend(void *);
extern void texture_layer_set_blend(void *);
extern void texture_layer_set_color(QuadView *);
extern void texture_layer_get_texcoord_transform(void *);
extern void texture_layer_set_texcoord_transform(void *);
extern void texture_layer_select(unsigned, unsigned);
extern void *texture_layer_set_enabled_by_id(unsigned short, int, int);
extern void texture_particle_select(int);
extern void texture_particle_set_force_point(float, float, float, float);
extern void texture_particle_set_draw_kind(int);
extern int texture_particle_get_intensity(void);
extern void texture_particle_set_line_style(int);
extern int texture_particle_get_motion_kind(void);
extern void texture_particle_set_motion_kind(int);
extern void texture_particle_set_copy_count(int);
extern int texture_particle_get_count(void);
extern void texture_particle_set_scatter_count(int);
extern void texture_particle_set_scatter_dots(int);
extern void texture_particle_set_scatter_mode(int);
static int blood_footprint_draw(Effect *e, Params_2f5e00 *p);
extern Vec *blood_get_color(void);
extern void room_effect_set_screen_filter(int, int, int, int, int, int, int);
extern void room_effect_set_noise_mode(int, int, int);
extern void room_effect_set_noise_levels(int arg0,int arg1,int arg2,int arg3, int arg4,unsigned arg5);
extern void room_effect_set_noise_pattern(int, int, int, int, int);
extern void room_effect_set_noise_ranges(int, int, int);
extern void room_effect_set_particles(int, int, int, int, int, int);
extern void room_effect_set_particle_forces(float, float, float, float, float);
extern void room_effect_set_particle_scatter(int, int, int);
extern void room_effect_clear_particles(void);
extern void loading_noise_pick_color(int mode, int unused, Qw *out);
extern float blood_footprint_fog_offset_scale;
extern float blood_footprint_fog_depth_scale;
extern float blood_footprint_brightness_scale;
extern Entry blood_footprint_shape_table[];
extern __int128 blood_footprint_draw_gif_tag;
extern Params room_effect_cutscene_73_layer_color;
extern QuadView room_effect_model_noise_layer_color;
extern unsigned char room_effect_room_205_flash_contrast_gain;
extern float room_effect_room_259_fog_position[];
extern float room_effect_room_259_fog_range[];
extern float room_effect_room_259_fog_color[];
extern float room_effect_room_255_fog_position[];
extern float room_effect_room_255_fog_range[];
extern float room_effect_room_255_fog_color[];
extern Vector room_effect_room_131_sound_position;
extern float room_effect_room_131_sound_volume;
extern Vector room_effect_room_137_sound_position;
extern float room_effect_room_137_sound_volume;
extern Setting room_effect_room_108_noise_color;
extern Pkt room_effect_room_29_layer_color;
extern Qw loading_noise_type_5_colors[];
extern Qw loading_noise_type_4_colors[];
extern Qw loading_noise_default_colors[];
extern unsigned char room_effect_room_243_start_contrast_gain;
extern Counts room_effect_noise_warmup_counts;
extern unsigned event_flags_0;
extern unsigned event_flags_704;
extern unsigned int event_flags_704;
extern unsigned event_flags_800;
extern unsigned int event_flags_800;
extern unsigned char room_effect_step_counter;
extern unsigned char room_effect_room_205_phase_frames;
extern Qw room_effect_scroll_damage_position;
extern unsigned char room_effect_room_243_phase;
extern unsigned char room_effect_room_243_frame_count;
extern unsigned char room_effect_room_205_phase;
extern unsigned char room_effect_room_205_full_noise_step_count;
extern Vector room_effect_distance_damage_position;
extern int room_effect_sound_handle;
extern int room_effect_sound_id;
extern unsigned char room_effect_room_sound_was_started;
extern unsigned char room_effect_room_sound_was_started;
extern unsigned char D_01f6a11d;

static inline int limit(int high, int low, int value)
{
    return sh3_int_clamp(value, low, high);
}
void room_effect_update_room_243(void)
{
    ++room_effect_room_243_frame_count;
    noise_layer_select(0);
    switch (room_effect_room_243_phase) {
    case 0:
        screen_filter_set_blur_strength(0);
        if (room_effect_room_243_frame_count % 90 == 0) {
            int level = noise_layer_get_contrast_gain() - 1;
            noise_layer_set_contrast_gain(level);
            if (level < 129) {
                room_effect_room_243_frame_count = 0;
                room_effect_room_243_phase = 1;
            }
        }
        break;
    case 1: {
        int level;
        int fade = screen_filter_get_blur_strength() + 1;
        if (fade < 91) {
            screen_filter_set_blur_strength(fade);
        }
        level = noise_layer_get_contrast_gain() - 1;
        if (room_effect_room_243_frame_count % 90 == 0 && level >= 127) {
            noise_layer_set_contrast_gain(level);
        }
        if (!room_effect_has_live_enemy(243)) {
            room_effect_room_243_frame_count = 0;
            room_effect_room_243_phase = 2;
            noise_layer_set_contrast_gain(133);
        }
        break;
    }
    case 2: {
        int level, fade, volume;
        int high, low, volumeHigh, volumeLow;
        float amount;
        texture_particle_select(0);
        room_effect_set_noise_pattern(0, 0, 0, 0, 0);
        level = sh3_int_min(255, noise_layer_get_contrast_gain() + 2);
        amount = math_remap_clamped(133.0f, 147.0f, 0.7f, 0.0f, level);
        fade = screen_filter_get_blur_strength() - 2;
        fade = limit(high = 90, low = 0, fade);
        if (level > 135 && room_effect_room_243_frame_count % 2 == 0) {
            volume = texture_particle_get_count() - 1;
            volume = limit(volumeHigh = 130, volumeLow = 0, volume);
            texture_particle_set_count(volume);
            if (volume < 64) {
                screen_filter_set_blur_strength(fade);
                room_effect_sound_set_volume(0x3cf4, amount);
                if (volume == 0) {
                    screen_filter_set_blur_spacing(0);
                }
            }
        }
        if (amount > 0.005f) {
            room_effect_sound_set_volume(0x3cf4, amount);
        } else {
            room_effect_sound_stop(0x3cf4);
        }
        if (room_effect_room_243_frame_count % 90 == 0) {
            noise_layer_set_contrast_gain(level);
        }
        break;
    }
    case 3:
        if (room_effect_room_243_frame_count % 45 == 0) {
            if (math_random_float() <= 0.9f) {
                noise_layer_set_contrast_gain(127);
            } else {
                noise_layer_set_contrast_gain(129);
            }
        }
        break;
    }
    noise_layer_restore();
}

void room_effect_init_rooms_243_263(int arg0,int arg1,int arg2,int arg3)
{
    Setting settings;

    noise_layer_select(arg0);
    room_effect_set_noise_mode(6, 0, arg1);
    noise_color_ramp_set_mode(4, 5);
    room_effect_set_noise_levels(4,1,0,arg2,0x3c,0x8c);
    room_effect_set_noise_pattern(5, 0, 0, 1, 1);
    room_effect_set_noise_ranges(0xfe, 0xff, 0);
    settings.pair[1] = 0x42;
    settings.pair[0] = 0x3000000064ULL;
    noise_layer_set_blend(&settings);
    texture_particle_select(arg0);
    room_effect_set_particles(0x7f, 1, 3, 0, 0xff, 0);
    room_effect_set_particle_forces(1.0f, 1500.0f, 10.0f, 0.0f, 0.0f);
    room_effect_set_particle_scatter(0, 0, 0);
    noise_layer_restore();
    if (arg3 != 0) {
        room_effect_set_screen_filter(arg3, 10, 0x5a, 0xb4, 1, 1, 1);
    }
}

void room_effect_init_noise_layer_131(int arg0)
{
    noise_color_ramp_set_mode(4, 7);
    noise_layer_select(arg0);
    room_effect_set_noise_mode(6, 0, 0);
    room_effect_set_noise_levels(4,1,0,0x7e,0x77,0x77);
    room_effect_set_noise_pattern(0x32, 0x7f, 1, 1, 1);
    room_effect_set_noise_ranges(0xfd, 0xff, 0);
    texture_particle_select(arg0);
    room_effect_set_particles(0x50, 1, 3, 1, 0xff, 0);
    room_effect_set_particle_forces(0.8f, 900.0f, 0.0f, 10.0f, 0.0f);
    room_effect_set_particle_scatter(1, 0x14, 3);
    noise_layer_restore();
}

void room_effect_init_room_126(void)
{
    room_effect_clear_particles();
    noise_layer_select(1);
    room_effect_set_noise_mode(2, 0, 0);
    room_effect_set_noise_levels(0,1,0,0x7f,0,0);
    room_effect_set_noise_pattern(0x46, 0x52, 1, 1, 1);
    room_effect_set_noise_ranges(0, 0xff, 0);
    texture_particle_select(1);
    room_effect_set_particles(100, 1, 3, 1, 0xb2, 0);
    room_effect_set_particle_forces(0.8f, 1340.0f, 10.0f, 0.0f, 0.0f);
    noise_layer_restore();
}

void room_effect_init_room_137(void)
{
    room_effect_clear_particles();
    noise_color_ramp_set_mode(4, 7);
    noise_layer_select(0);
    room_effect_set_noise_mode(6, 0, 0);
    room_effect_set_noise_levels(4,1,0,0x7e,0x7e,0x7e);
    room_effect_set_noise_pattern(0, 0x7f, 1, 1, 1);
    texture_particle_select(0);
    room_effect_set_particles(0x96, 1, 3, 1, 0xff, 0);
    room_effect_set_particle_forces(1.0f, 700.0f, 0.0f, 20.0f, 0.0f);
    noise_layer_restore();
    room_draw_enable_layers();
    room_effect_set_screen_filter(3, 10, 0x40, 0xbc, 0, 1, 1);
}

static inline void setFog(float scale, float lower, float far, float near)
{
    room_effect_set_particle_forces(scale, far, near, lower, 0.0f);
}
void room_effect_init_room_197_flagged(void) {
    float lower;
    room_effect_clear_particles();
    room_effect_init_layer_rooms_72_76(2, 0, 0xA0, 0xC8);
    noise_layer_select(1);
    room_effect_set_noise_mode(6, 0, 0);
    room_effect_set_noise_levels(5, 1, 0, 0x7D, 0xFF, 0);
    room_effect_set_noise_pattern(0, 0x7F, 1, 1, 1);
    texture_particle_select(1);
    room_effect_set_particles(6, 2, 3, 1, 0, 0);
    setFog(1.195f, lower = 20.0f, 550.0f, 0.0f);
    noise_layer_restore();
    room_effect_set_screen_filter(2, 6, 0xDC, 0xC3, 1, 1, 1);
}

void room_effect_init_room_205(void)
{
    extern void room_effect_set_noise_levels(int, int, int, int, int, int);
    extern void noise_color_ramp_set_mode(int, int);
    float y, z;

    room_effect_room_205_phase_frames = 0;
    room_effect_room_205_phase = 0;
    room_effect_clear_particles();

    noise_layer_select(0);
    room_effect_set_noise_mode(5, 0, 0);
    room_effect_set_noise_levels(4, 0, 0, 126, 90, 0);
    room_effect_set_noise_pattern(0, 255, 1, 1, 1);
    room_effect_set_noise_ranges(128, 255, 0);
    texture_particle_select(0);
    room_effect_set_particles(80, 5, 3, 1, 127, 0);
    room_effect_set_particle_forces(0.87f, 900.0f, 0.0f, 0.0f, 0.0f);
    room_effect_set_particle_scatter(0, 0, 0);
    texture_particle_set_spawn_point(64, 64);
    texture_particle_set_force_point(64.0f, 64.0f, 0.0f, 11.0f);
    texture_particle_set_respawn_chance(0.75f);
    noise_layer_restore();

    noise_layer_select(4);
    room_effect_set_noise_mode(5, 0, 0);
    noise_color_ramp_set_mode(4, 5);
    room_effect_set_noise_levels(4, 1, 0, 110, 0, 0);
    room_effect_set_noise_pattern(0, 255, 1, 1, 1);
    room_effect_set_noise_ranges(128, 33, 0);
    texture_particle_select(4);
    room_effect_set_particles(140, 5, 3, 1, 127, 0);
    y = z = 0.0f;
    room_effect_set_particle_forces(0.77f, 1500.0f, -1.5f, y, z);
    room_effect_set_particle_scatter(0, 0, 0);
    texture_particle_set_spawn_point(250, 250);
    texture_particle_set_force_point(250.0f, 256.0f, 0.0f, 11.0f);
    texture_particle_respawn_all(4);
    texture_particle_set_respawn_chance(1.0f);
    noise_layer_restore();

    noise_layer_select(1);
    room_effect_set_noise_mode(5, 0, 0);
    room_effect_set_noise_levels(4, 1, 0, 126, 255, 0);
    room_effect_set_noise_pattern(0, 255, 1, 1, 1);
    room_effect_set_noise_ranges(128, 255, 0);
    texture_particle_select(1);
    room_effect_set_particles(60, 4, 3, 1, 127, 0);
    room_effect_set_particle_forces(0.855f, 720.0f, 0.0f, 0.0f, 0.0f);
    room_effect_set_particle_scatter(0, 0, 0);
    texture_particle_set_force_point(135.0f, 135.0f, 0.0f, -20.0f);
    texture_particle_set_respawn_chance(0.1f);
    noise_layer_restore();

    noise_layer_select(2);
    room_effect_set_noise_mode(5, 0, 0);
    room_effect_set_noise_levels(4, 1, 0, 126, 255, 0);
    room_effect_set_noise_pattern(0, 255, 1, 1, 1);
    room_effect_set_noise_ranges(128, 255, 0);
    texture_particle_select(2);
    room_effect_set_particles(60, 7, 3, 1, 127, 0);
    room_effect_set_particle_forces(0.855f, 720.0f, 3.0f, 0.0f, 0.0f);
    room_effect_set_particle_scatter(0, 0, 0);
    texture_particle_set_spawn_point(127, 127);
    texture_particle_set_force_point(96.0f, 32.0f, 0.0f, -20.0f);
    texture_particle_set_respawn_chance(0.9f);
    noise_layer_restore();
    room_effect_set_screen_filter(3, 9, 0, 196, 1, 1, 1);
}

/* Parameter meanings are inferred. The two levels and this parameter order
 * reproduce the order in which the original loads its float constants. */
static inline void setFogRange(float scale, float far, float lower, float extra, float near)
{
    room_effect_set_particle_forces(scale, far, near, lower, extra);
}
static inline void setFog_2f9980(float scale)
{
    setFogRange(scale, 1500.0f, 10.0f, 0.0f, 0.0f);
}
void room_effect_init_rooms_194_200(int a0, int a1, int a2, int a3) {
    extern void room_effect_set_noise_levels(int, int, int, int, int, int);
    extern void noise_color_ramp_set_mode(int, int);
    room_effect_clear_particles();
    noise_layer_select(1);
    room_effect_set_noise_mode(5, 0, 0);
    room_effect_set_noise_levels(4, 1, 0x21, 0x7F, 0, 0x21);
    noise_color_ramp_set_mode(4, 5);
    room_effect_set_noise_pattern(0, 0x7F, 1, 1, 1);
    room_effect_set_noise_ranges(0, 0xFF, 0);
    texture_particle_select(1);
    room_effect_set_particles(0xBE, 1, 3, 1, 0xE9, 0);
    setFog_2f9980(0.655f);
    room_effect_set_particle_scatter(0, 0, 0);
    noise_layer_restore();
    room_effect_set_screen_filter(a1, a2, a3, 0xC3, 1, 1, 1);
    room_draw_enable_layers();
    if (a0 != 0) {
        if (!((event_flags_704 >> 3) & 1)) {
            room_effect_init_added_layer(2, 0x96);
        } else {
            noise_layer_select(2);
            room_effect_set_noise_mode(0, 0, 0);
            noise_layer_restore();
        }
    }
}

void room_effect_init_added_layer(int arg0,int arg1)
{
    extern void noise_layer_select(int);
    extern void room_effect_set_noise_mode(int, int, int);
    extern void room_effect_set_noise_levels(int, int, int, int, int, int);
    extern void room_effect_set_noise_pattern(int, int, int, int, int);
    extern void texture_particle_select(int);
    extern void room_effect_set_particles(int, int, int, int, int, int);
    extern void room_effect_set_particle_forces(float, float, float, float, float);
    extern void noise_layer_restore(void);
    noise_layer_select(arg0);
    noise_color_ramp_set_mode(4, 5);
    room_effect_set_noise_mode(6, 0, 0);
    room_effect_set_noise_levels(4,1,0,0x7e,0x7e,0x7e);
    room_effect_set_noise_pattern(0, 0x7f, 1, 1, 1);
    texture_particle_select(arg0);
    room_effect_set_particles(arg1, 1, 3, 1, 0xff, 0);
    room_effect_set_particle_forces(1.0f, 700.0f, 0.0f, 20.0f, 0.0f);
    noise_layer_restore();
}

void room_effect_init_enemy_20b_noise(void)
{
    Setting settings;

    noise_layer_select(0);
    room_effect_set_noise_mode(7, 2, 2);
    room_effect_set_noise_levels(8,1,0,0x7f,0,0x30);
    noise_color_ramp_set_mode(8, 8);
    room_effect_set_noise_pattern(0x1e, 0xff, 1, 6, 0xc);
    room_effect_set_noise_ranges(0, 0xff, 0);
    texture_particle_select(0);
    room_effect_set_particles(0x1e, 1, 3, 0, 0xc4, 0);
    room_effect_set_particle_forces(0.9f, 1000.0f, 0.0f, 10.0f, 0.0f);
    room_effect_set_particle_scatter(0, 0, 0);
    settings.pair[1] = 0x42;
    settings.pair[0] = 0x1000000064ULL;
    noise_layer_set_blend(&settings);
    noise_layer_restore();
}

static inline void setValues_2f9e10(float amount, float range, float x, float y, float z)
{
    room_effect_set_particle_forces(amount, range, x, y, z);
}
static inline void applySetting(float amount)
{
    setValues_2f9e10(amount, 1200.0f, 0.0f, 15.0f, 0.0f);
}
void room_effect_init_room_235(void)
{
    int iVar1;

    room_effect_clear_particles();
    iVar1 = 0;
    do {
        noise_layer_select(iVar1);
        room_effect_set_noise_mode(0, 0, 0);
        noise_layer_restore();
        iVar1 = iVar1 + 1;
    } while (iVar1 < 3);
    noise_layer_select(2);
    room_effect_set_noise_mode(5, 0, 0);
    room_effect_set_noise_levels(4,1,0,0x7f,0,0);
    room_effect_set_noise_pattern(0, 1, 1, 1, 1);
    texture_particle_select(2);
    applySetting(0.7f);
    room_effect_set_particles(0x32, 1, 3, 1, 0x7f, 0);
    room_effect_set_particle_scatter(1, 10, 3);
    noise_layer_restore();
    noise_color_ramp_set_mode(0, 0);
}

static inline void setFog_2f9fc0(float scale, float span, float far, float near)
{
    room_effect_set_particle_forces(scale, far, near, span, 0.0f);
}
void room_effect_init_room_234(void)
{
    Setting setting;
    float span;
    room_draw_select_layer(0);
    room_draw_get_layer_offset_scale(&setting);
    setting.components[2] = 1.0f;
    room_draw_set_layer_offset_scale(&setting);
    room_draw_set_layer_noise(0);
    room_draw_set_layer_source(2);
    room_draw_restore_layer();
    room_draw_select_layer(1);
    room_draw_get_layer_offset_scale(&setting);
    setting.components[2] = 4.0f;
    room_draw_set_layer_offset_scale(&setting);
    room_draw_set_layer_noise(0);
    room_draw_set_layer_source(1);
    room_draw_restore_layer();

    room_draw_init_layers(2);
    room_effect_clear_particles();
    noise_layer_select(0);
    room_effect_set_noise_mode(6, 0, 2);
    room_effect_set_noise_levels(0, 1, 0, 0x7f, 0x32, 0);
    noise_color_ramp_set_mode(0, 5);
    room_effect_set_noise_pattern(0, 0x52, 1, 1, 1);
    setting.pair[1] = 0x42;
    setting.pair[0] = 0x4000000064ULL;
    noise_layer_set_blend(&setting);
    texture_particle_select(0);
    room_effect_set_particles(0x78, 3, 3, 1, 0x96, 0);
    setFog_2f9fc0(0.98f, span = 4.0f, 660.0f, -4.0f);
    texture_particle_set_force_point(0.0f, 126.0f, 0.0f, -6.0f);
}

void room_effect_init_layer_255_259(int arg0,int arg1)
{
    extern void room_effect_set_noise_pattern(int, int, int, int, int);
    extern void room_effect_set_noise_ranges(int, int, int);
    extern void room_effect_set_particles(int, int, int, int, int, int);
    extern void room_effect_set_particle_forces(float, float, float, float, float);
    extern void room_effect_set_particle_scatter(int, int, int);
    extern void noise_layer_restore(void);
    noise_layer_select(arg0);
    room_effect_set_noise_mode(4, 0, 0);
    room_effect_set_noise_levels(0,1,0,0x7f,0,0);
    noise_color_ramp_set_mode(0, 3);
    room_effect_set_noise_pattern(0xbe, 0x7f, 1, 1, 1);
    room_effect_set_noise_ranges(0xfe, 0xff, 0);
    texture_particle_select(arg0);
    room_effect_set_particles(0x1e, 1, 3, 1, arg1, 0);
    room_effect_set_particle_forces(1.5f, 1000.0f, 0.0f, 15.0f, 0.0f);
    room_effect_set_particle_scatter(1, 10, 5);
    noise_layer_restore();
}

/* SH3_RODATA 0x003a2d20 */
void loading_noise_set_pattern(int frame, float unused2)
{
    extern void noise_color_ramp_set_mode(int, int);
    extern void room_effect_set_noise_levels(int,int,int,int,int,int);
    extern void loading_noise_pick_color(int,int,Setting *);
    extern void noise_layer_set_color(Setting *);
    extern void noise_layer_set_blend(Setting *);
    Setting color;
    typedef union { unsigned char bytes[8]; unsigned long long packed; } Sequence;
    static const Sequence base = {{7, 5, 6, 4, 7, 5, 6, 4}};
    Sequence types = base;
    int type = types.bytes[(frame >> 7) & 7];
    int mode = 2;
    room_effect_clear_particles();
    noise_layer_disable_all();
    noise_layer_select(0);
    noise_color_ramp_set_mode(7, 1);
    room_effect_set_noise_levels(7, 1, 4, 127, 1, 0);
    switch (type) {
    case 5:
        room_effect_set_noise_pattern(100, 127, 0, 0, (int)(4.0f + 8.0f * math_random_float()));
        room_effect_set_noise_ranges(16, 255, 0);
        mode = 0;
        break;
    case 4:
        room_effect_set_noise_pattern(0, 255, 0, 0, (int)(4.0f + 8.0f * math_random_float()));
        room_effect_set_noise_ranges(64, 255, 0);
        mode = 0;
        break;
    case 6:
        room_effect_set_noise_pattern(40, 127, 0, 0, 0);
        room_effect_set_noise_ranges(0, 255, 0);
        texture_particle_select(0);
        room_effect_set_particles(60, 1, 3, 1, 155, 0);
        room_effect_set_particle_forces(0.5f, 1500.0f, 0.0f, 0.0f, 0.0f);
        room_effect_set_particle_scatter(1, 40, 4);
        mode = 0;
        break;
    default:
        room_effect_set_noise_pattern(40, 127, 0, 1 + (math_random_int() & 1), (int)(4.0f + 8.0f * math_random_float()));
        room_effect_set_noise_ranges(0, 255, 0);
        break;
    }
    room_effect_set_noise_mode(type, mode, 2);
    loading_noise_pick_color(type, 0, &color);
    noise_layer_set_color(&color);
    color.pair[1] = 66;
    color.pair[0] = ((unsigned long long)128 << 32) | 100;
    noise_layer_set_blend(&color);
    noise_layer_restore();
}

void room_effect_sound_reset(void) {
    extern int room_effect_sound_volume; D_01f6a11d=0; room_effect_sound_handle=room_effect_sound_id=(room_effect_room_sound_was_started=0); room_effect_sound_volume=0; }

void room_effect_sound_play(int arg0, float scale0)
{
    extern float room_effect_sound_volume;
    int result0;

    room_effect_sound_id = arg0;
    room_effect_sound_volume = scale0;
    result0 = sound_se_play(arg0, scale0, 0.0f);
    room_effect_sound_handle = result0;
}

void room_effect_sound_set_volume(int arg0, float scale0)
{
    extern float room_effect_sound_volume;
    int value0;

    room_effect_sound_volume = scale0;
    value0 = room_effect_sound_handle;
    sound_se_set_volume_pan(arg0, value0, scale0, 0.0f);
}

void room_effect_sound_stop(int arg0)
{
    int value0;

    value0 = room_effect_sound_handle;
    sound_se_stop(arg0, value0);
}

void room_effect_sound_play_at(int id, void *position, float volume, float range)
{
    int result0;

    result0 = sound_se_play_at(id, position, 0, 0, volume, range);
    room_effect_sound_id = id;
    room_effect_sound_handle = result0;
}

void room_effect_sound_update_at(int arg0, float scale0, float scale1)
{
    int value0;
    int value1;

    value0 = room_effect_sound_id;
    value1 = room_effect_sound_handle;
    sound_se_update_at(value0, scale0, (void *)arg0, 0, 0, value1, scale1);
}

void room_effect_set_screen_filter(int arg0,int arg1,int arg2,int arg3,int arg4,int arg5,int arg6)
{
    screen_filter_set_blur(arg0, arg1, arg2, arg3, arg4, arg5, arg6);
    screen_filter_enable_side_bars();
}

void room_effect_run_cutscene_72(float time)
{
    extern void texture_layer_get_blend(Params *);
    Params p;
    Alpha *b;
    float frame,value;
    texture_layer_select(0x100,0);
    frame=1.0f+time;
    if (frame>11150.0f && frame<12550.0f) {
        texture_layer_select(0x100,0);
        texture_layer_set_enabled(1);
        texture_layer_set_type(2);
        texture_layer_set_noise_layer(1);
        texture_layer_set_texture_source(1);
        noise_layer_select(1);
        noise_layer_get_texture(&p);
        texture_layer_set_texture(&p);
        noise_layer_restore();
        texture_layer_get_blend(&p);
        b=(Alpha *)&p;
        b->a=2;
        b->b=0;
        b->c=2;
        b->d=1;
        if (frame<11250.0f) {
            value=math_remap(11150.0f,11180.0f,0.0f,16.0f,frame);
        } else if (frame>12510.0f) {
            value=math_remap(12510.0f,12550.0f,16.0f,0.0f,frame);
        } else value=16.0f;
        if (value<0.0f) value=0.0f;
        else if (value>16.0f) value=16.0f;
        b->fix=(unsigned char)value;
        texture_layer_set_blend(&p);
        texture_layer_get_texcoord_transform(&p);
        p.f[2]=1.25f;
        texture_layer_set_texcoord_transform(&p);
    } else {
        texture_layer_set_enabled(0);
    }
    texture_layer_restore();
}

void room_effect_run_cutscene_40(float a0) {
    float buf[4];
    float t;

    scene_get_ambient_color(buf);
    t = 1.0f + a0;
    if (t > 3262.0f && t <= 3826.0f) {
        buf[2] = 0.65f;
        buf[1] = 0.65f;
        buf[0] = 0.65f;
    } else {
        buf[2] = 0.0f;
        buf[1] = 0.0f;
        buf[0] = 0.0f;
    }
    scene_set_ambient_color(buf);
}

void room_effect_set_layer_alpha(int id, int key, int alpha)
{
    Params_2f5b90 p;
    texture_layer_select(id, key);
    texture_layer_get_blend(&p);
    p.b[4] = alpha;
    texture_layer_set_blend(&p);
    texture_layer_set_enabled(1);
    texture_layer_restore();
}

void room_effect_run_cutscene_73(float time)
{
    Params blend;
    Alpha *b;
    Params color=room_effect_cutscene_73_layer_color;
    Params p;
    float frame,value;
    texture_particle_select(1);
    noise_layer_select(1);
    texture_layer_select(0x100,0);
    texture_layer_set_enabled(1);
    texture_layer_set_color((QuadView *)&color);
    texture_layer_set_noise_layer(1);
    texture_layer_set_texture_source(1);
    texture_layer_set_type(2);
    texture_layer_get_texcoord_transform(&p);
    texture_layer_get_blend(&blend);
    b = (Alpha *)&blend;
    b->a=2;
    b->b=0;
    b->c=2;
    b->d=1;
    b->fix=64;
    p.f[2]=2.0f;
    texture_layer_set_texcoord_transform(&p);
    noise_layer_get_texture(&p);
    texture_layer_set_texture(&p);
    frame=1.0f+time;
    if (frame<30.0f) {
        noise_layer_set_blend_weight(8);
        b->fix=4;
        texture_particle_set_count(0);
    } else if (frame<210.0f) {
        value=math_remap(30.0f,50.0f,4.0f,64.0f,time);
        if(value<0.0f) value=0.0f;
        else if(value>64.0f) value=64.0f;
        b->fix=(unsigned char)value;
        value=math_remap(50.0f,160.0f,1.0f,160.0f,time);
        if(value<1.0f) value=1.0f;
        else if(value>160.0f) value=160.0f;
        texture_particle_set_count((int)value);
        noise_layer_set_blend_weight(0);
    }
    texture_layer_set_blend(&blend);
    noise_layer_set_fill_level(84);
    noise_layer_restore();
    texture_layer_restore();
    texture_particle_set_line_style(1);
    texture_particle_set_intensity(9);
}

void room_effect_setup_model_noise(void)
{
    extern void texture_layer_set_texture(QuadView *);
    QuadView color = room_effect_model_noise_layer_color;
    QuadView data, q;
    Item *item = character_find_first_by_type(0x1039);
    Alpha_2f5be0 *alpha;
    texture_layer_select(item->kind, item->id);
    texture_layer_set_enabled(1);
    texture_layer_set_color(&color);
    texture_layer_set_noise_layer(1);
    texture_layer_set_texture_source(1);
    texture_layer_get_texcoord_transform(&data);
    data.value[2] = 1.0f;
    texture_layer_get_blend(&q);
    alpha = (Alpha_2f5be0 *)&q;
    alpha->a = 2;
    alpha->b = 0;
    alpha->c = 2;
    alpha->d = 1;
    alpha->fix = 128;
    texture_layer_set_texcoord_transform(&data);
    texture_layer_set_blend(&q);
    noise_layer_select(1);
    noise_layer_get_texture(&q);
    texture_layer_set_texture(&q);
    noise_layer_restore();
    texture_layer_restore();
}

void room_effect_setup_cutscene_74_layer(void)
{
    QuadView q;
    Alpha_2f5be0 *alpha;
    texture_layer_select(0x102, 0);
    texture_layer_get_texcoord_transform(&q);
    q.value[2] = 3.25f;
    texture_layer_set_texcoord_transform(&q);
    texture_layer_get_blend(&q);
    alpha = (Alpha_2f5be0 *)&q;
    alpha->a = 2;
    alpha->b = 0;
    alpha->c = 2;
    alpha->d = 1;
    alpha->fix = 128;
    texture_layer_set_blend(&q);
    q.word[0] = q.word[3] = 128;
    q.word[1] = q.word[2] = 160;
    texture_layer_set_color(&q);
    texture_layer_set_draw_mode(0);
    texture_layer_set_noise_layer(0);
    texture_layer_set_texture_source(1);
    texture_layer_restore();
}

static int blood_footprint_draw(Effect *e, Params_2f5e00 *p)
{
    Vec local[4], screen[4], clip[4], color, tex, xyz, rgba;
    Stream *s;
    int index;
    Vec *points, *uv;
    unsigned count, i;
    Entry *shape = blood_footprint_shape_table + p->shape;
    points = shape->points;
    uv = shape->uv[e->tile];
    count = shape->count;
    index = 0;
    if (map_get_area() == 12) index = 2;
    s = effect_packet_get_current(index);
    color.quad = blood_get_color()->quad;
    color.f[3] = 128.0f * p->alpha;
    effect_get_world_screen_matrix(screen);
    sceVu0UnitMatrix(local);
    sceVu0RotMatrixY(local,local,p->angle);
    sceVu0TransMatrix(local,local,&p->offset);
    sceVu0MulMatrix(screen,screen,local);
    effect_get_clip_matrix(clip);
    sceVu0MulMatrix(clip,clip,local);
    sceVif1PkOpenGifTag(s,blood_footprint_draw_gif_tag);
    for (i = 0; i < count; ++i) {
        sceVu0CopyVector(&tex,uv+i);
        effect_project_textured_point(&xyz,&tex,screen,clip,points+i);
        if (i == 0) {
            float light = blood_footprint_fog_offset_scale * effect_get_fog_offset() + blood_footprint_fog_depth_scale * (tex.f[2] * effect_get_fog_scale());
            light *= blood_footprint_brightness_scale;
            light = effect_clamp_float(light,0.0f,255.0f)/255.0f;
            if (map_get_area() == 12) light *= 0.3f;
            sceVu0ScaleVector(&color,&color,light);
            sceVu0FTOI0Vector(&rgba,&color);
        }
        xyz.i[2] += 160;
        s->cursor[0].quad = tex.quad;
        s->cursor[1].quad = rgba.quad;
        s->cursor[2].quad = xyz.quad;
        s->cursor += 3;
    }
    sceVif1PkCloseGifTag(s);
    return 0;
}

void room_effect_run_cutscene_74_late(float time)
{
    extern void texture_layer_select(unsigned, unsigned);
    extern void texture_layer_get_texcoord_transform(Quad_2f5e00 *);
    extern void texture_layer_set_texcoord_transform(Quad_2f5e00 *);
    Quad_2f5e00 p;
    float frame;
    texture_particle_select(0);
    frame=1.0f+time;
    if (frame > 3360.0f && frame <= 3557.0f) {
        noise_layer_select(0);
        texture_particle_set_count((int)math_remap_clamped(3360.0f,3557.0f,1.0f,200.0f,time));
        noise_layer_set_blend_weight((int)math_remap_clamped(3360.0f,3557.0f,32.0f,1.0f,time));
        room_effect_set_layer_alpha(0x102,0,(int)math_remap_clamped(3360.0f,3557.0f,0.0f,65.0f,time));
        noise_layer_restore();
    } else if (frame > 3557.0f && frame <= 4039.0f) {
        return;
    } else if (frame <= 5245.0f && frame > 4039.0f) {
        texture_particle_set_copy_count(1);
    } else if (frame > 5245.0f && frame <= 5248.0f) {
        texture_layer_select(0x102,0);
        texture_layer_set_enabled(0);
        room_effect_set_layer_alpha(0x102,0,0);
        texture_layer_set_type(1);
        texture_layer_set_texture_source(1);
        texture_layer_set_noise_layer(2);
        texture_layer_get_texcoord_transform(&p);
        p.value[2]=0.8f;
        texture_layer_set_texcoord_transform(&p);
        texture_layer_restore();
    } else if (frame > 5545.0f && frame <= 5548.0f) {
        texture_layer_select(0x102,0);
        texture_layer_set_enabled(1);
        texture_layer_restore();
    }
}

void room_effect_run_cutscene_74_end(float arg0)
{
    if (!(arg0 + 1.0f <= 4039.0f)) {
        texture_layer_select(0x101f,0);
        texture_layer_set_enabled(1);
        texture_layer_restore();
        if (arg0 < 4042.0f) {
            room_effect_init_added_layer(2,0x7d);
        }
    }
}

static inline Blend_2f6150 *blendFields(Blend_2f6150 *q)
{
    q->blend.a=2;
    q->blend.b=0;
    q->blend.c=2;
    q->blend.d=1;
    q->blend.fix=0;
    return q;
}
static inline Blend_2f6150 *fixedBlend(Blend_2f6150 *q, float level)
{
    q->blend.fix=(int)level;
    return q;
}
/* The fade level runs from 0 to 48. Keeping the named bounds in this helper,
   low first, selects the original registers for them. */
static inline float limitLevel(float value)
{
    float low = 0.0f;
    float high = 48.0f;

    value = sh3_fpu_clamp(value, low, high);
    return value;
}
void room_effect_run_cutscene_74(float time)
{
    float frame=1.0f+time;
    Blend_2f6150 q;
    float level;

    if(frame<3.0f){
        texture_layer_disable_all();
        room_draw_disable_layers();
        texture_layer_select(256,0);
        texture_layer_get_texcoord_transform(&q);
        q.value[2]=2.0f;
        texture_layer_set_texcoord_transform(&q);
        texture_layer_get_blend(&q);
        texture_layer_set_blend(blendFields((Blend_2f6150 *)(unsigned)&q));
        room_effect_setup_model_noise();
        noise_layer_select(1);
        noise_layer_set_blend_weight(1);
        noise_layer_set_fill_level(50);
        noise_layer_restore();
        texture_particle_select(1);
        texture_particle_set_line_style(1);
        texture_particle_set_count(200);
        texture_particle_set_intensity(200);
        noise_layer_get_texture(&q);
        texture_layer_set_texture((Params *)&q);
        texture_layer_restore();
        room_effect_setup_cutscene_74_layer();
    } else if(!(frame<960.0f) && frame<1531.5f){
        {
            float to = 48.0f;
            level = math_remap(960.0f, 1100.0f, 0.0f, to, time);
        }
        level = limitLevel(level);
        texture_layer_select(256,0);
        texture_layer_get_blend(&q);
        texture_layer_set_blend(fixedBlend((Blend_2f6150 *)(unsigned)&q,level));
        texture_layer_set_enabled(1);
        texture_layer_get_texcoord_transform(&q);
        q.value[2]=2.0f;
        texture_layer_set_texcoord_transform(&q);
        texture_layer_set_noise_layer(1);
        texture_layer_set_texture_source(1);
        texture_layer_set_type(2);
        q.rgba[0]=q.rgba[1]=q.rgba[2]=128;
        q.rgba[3]=160;
        texture_layer_set_color((QuadView *)&q);
        texture_layer_restore();
    } else if(!(frame<1684.5f) && frame<1964.5f){
        noise_layer_select(1);
        noise_layer_set_fill_level(63);
        noise_layer_restore();
        {
            float last = 1876.5f;
            float to = 0.0f;
            level = math_remap(1726.5f, last, 48.0f, to, time);
        }
        level = limitLevel(level);
        texture_layer_select(256,0);
        texture_layer_set_enabled(1);
        texture_layer_get_blend(&q);
        {
            Blend_2f6150 *blend=(Blend_2f6150 *)(unsigned)&q;
            texture_layer_set_blend(fixedBlend(blend,level));
            texture_layer_restore();
            if(blend->blend.fix)
                goto done;
            noise_layer_select(1);
            noise_layer_set_fill_level(0);
            noise_layer_restore();
        }
    } else if(frame<2179.5f){
        texture_layer_select(256,0);
        texture_layer_set_enabled(0);
        texture_layer_restore();
    } else if(frame>3150.0f && frame<3152.0f){
        noise_layer_select(1);
        noise_layer_set_filter_mode(0);
        noise_layer_restore();
        texture_particle_select(1);
        texture_particle_set_count(0);
        noise_layer_select(0);
        noise_layer_set_filter_mode(5);
        noise_layer_set_blend_weight(100);
        noise_layer_restore();
        texture_particle_select(0);
        texture_particle_set_count(1);
    }
done:
    room_effect_run_cutscene_74_late(time);
    room_effect_run_cutscene_74_end(time);
}

void room_effect_run_cutscene_27(float time)
{
    Params draw;
    Params color;
    float frame;
    float level;
    Alpha_2f5be0 *blend;
    float low;

    noise_layer_select(0);
    texture_particle_select(0);
    frame = 1.0f + time;
    if (frame > 487.0f && frame <= 537.0f) {
        room_draw_disable_layers();
        room_effect_set_noise_pattern(60, 127, 1, 1, 1);
        if (texture_particle_get_motion_kind() == 5) {
            room_effect_set_particles(150, 1, 0, 1, 127, 0);
            {
                float near = 10.0f;
                float upper = 0.0f;
                float scale = 1.0f;
                room_effect_set_particle_forces(scale, 1100.0f, near, 0.0f, upper);
            }
            texture_particle_respawn_all(4);
            room_draw_select_layer(0);
            room_draw_get_layer_offset_scale(&draw);
            draw.f[2] = 5.0f;
            draw.f[1] = 0.0f;
            draw.f[0] = 0.0f;
            room_draw_set_layer_offset_scale(&draw);
            room_draw_restore_layer();
        }
        noise_layer_set_blend_weight(0);
    } else if (frame > 415.0f && frame <= 537.0f) {
        room_draw_select_layer(0);
        room_draw_get_layer_offset_scale(&draw);
        draw.f[0] = -0.6f;
        draw.f[1] = -0.1875f;
        draw.f[2] = 5.0f;
        room_draw_set_layer_offset_scale(&draw);
        room_draw_restore_layer();
        texture_particle_set_motion_kind(5);
    } else if (frame > 537.0f) {
        room_draw_enable_layers();
        room_effect_set_particles(150, 1, 3, 1, 127, 0);
        noise_layer_set_blend_weight(1);
        room_draw_select_layer(0);
        room_draw_get_layer_blend(&draw);
        blend = (Alpha_2f5be0 *)&draw;
        blend->a = 2;
        blend->b = 0;
        blend->c = 2;
        blend->d = 1;
        low = 0.0f;
        level = math_remap(567.0f, 777.0f, low, 64.0f, time);
        level = sh3_fpu_clamp(level, low, 64.0f);
        blend->fix = (int)level;
        room_draw_set_layer_blend(&draw);
        room_draw_restore_layer();
        room_effect_set_noise_pattern(80, 127, 1, 1, 1);
        if (frame > 756.0f) {
            scene_get_colored_map_ambient(&color);
            color.f[0] = color.f[1] = color.f[2] = 0.65f;
            scene_set_colored_map_ambient(&color);
        }
    }

    if (time < 738.0f) {
        texture_layer_set_enabled_by_id(0x1050, 0, 0);
        texture_layer_select(0x1050, 0);
        texture_layer_set_enabled(2);
        texture_layer_set_noise_layer(0);
        texture_layer_set_texture_source(2);
        texture_layer_restore();
    } else {
        texture_layer_set_enabled_by_id(0x1050, 0, 1);
    }
    noise_layer_restore();
}

void room_effect_run_cutscene_30(float frame)
{
    extern void noise_layer_set_blend_weight(unsigned);
    union { unsigned char color[16]; __int128 packed; } block;
    noise_layer_select(0);
    texture_particle_select(0);
    if (1.0f + frame < 108.0f) {
        float opacity, zero;
        opacity=150.0f - 1.53f * frame;
        opacity=sh3_fpu_clamp(opacity,zero=0.0f,150.0f);
        room_effect_set_particles(sh3_fpu_to_int(opacity), 1, 3, 1, 127, 0);
        room_effect_set_noise_pattern(sh3_fpu_to_int(sh3_fpu_clamp(50.0f - 0.52f * frame, zero, 50.0f)), 127, 1, 1, 1);
        noise_layer_set_blend_weight(1.0f + 20.0f * (0.01f * frame));
        room_draw_select_layer(0);
        room_draw_get_layer_blend(&block);
        block.color[4] = 128;
        room_draw_set_layer_blend(&block);
        room_draw_restore_layer();
    } else {
        room_effect_set_particles(0, 1, 3, 1, 127, 0);
        room_effect_set_noise_pattern(0, 0, 1, 1, 1);
        room_draw_disable_layers();
        texture_layer_select(256, 0);
        texture_layer_set_enabled(0);
        texture_layer_restore();
        noise_layer_set_filter_mode(0);
    }
    noise_layer_restore();
}

int room_effect_is_step_due(int x) { if ((unsigned char)(room_effect_step_counter+1) <= x) { room_effect_step_counter+=2; return 0; } room_effect_step_counter=0; return 1; }

void room_effect_setup_noise_overlay(void) {
    unsigned long long pair[2];
    pair[1] = 0x42;
    pair[0] = 0x52;
    texture_layer_select(0x100, 0);
    texture_layer_set_fade_start(-40.0f);
    texture_layer_set_fade_end(0.0f);
    texture_layer_set_texture_source(1);
    texture_layer_set_noise_layer(4);
    texture_layer_set_blend(pair);
    texture_layer_restore();
}

void room_effect_scroll_layer(unsigned int a0, int a1, float f) {
    extern void texture_layer_select(unsigned short, int);
    float x;
    float y;
    Qw q;

    unsigned short item = a0;
    texture_layer_set_enabled_by_id(item, a1, 1);
    texture_layer_select(item, a1);
    texture_layer_set_draw_mode(1);
    x = f + texture_layer_get_fade_start();
    y = 0.5f * f + texture_layer_get_fade_end();
    if (x < -640.0f) {
        x = -640.0f;
    }
    if (y < -200.0f) {
        y = -200.0f;
    }
    texture_layer_set_fade_start(x);
    texture_layer_set_fade_end(y);
    texture_layer_restore();
    q = room_effect_scroll_damage_position;
    battle_damage_player(0xDE, &q, 0.00045f);
}

int room_effect_has_live_enemy(int a0) {
    Node *n;

    for (n = character_get_first(); n != 0; n = n->next) {
        unsigned int kind = n->kind;
        if ((n->flags & 8) && kind >= 0x200U && kind <= 0x215U) {
            if (a0 == map_find_room_at(0, n->x, n->z) && battle_is_character_dead(n) == 0) {
                return 1;
            }
        }
    }
    return 0;
}

unsigned char room_effect_get_room_205_phase(void) { return room_effect_room_205_phase; }

void room_effect_update_room_205(void)
{
    int i,dir,amount,x,y;
    int levels[5];
    float chance;
    texture_layer_set_enabled_by_id(384, 0, 1);
    texture_layer_set_enabled_by_id(256, 0, 0);
    for(i=0;i<5;i++){
        texture_particle_select(i);
        levels[i]=texture_particle_get_count();
    }
    switch(room_effect_room_205_phase){
    case 0:
        for(i=0;i<5;i++){
            texture_particle_select(i);
            texture_particle_set_count(0);
        }
        texture_particle_select(1);
        texture_particle_set_count(120);
        texture_particle_set_motion_kind(1);
        room_effect_room_205_phase_frames++;
        if(room_effect_room_205_phase_frames>=240)room_effect_room_205_phase=1;
        break;
    case 1:
        texture_particle_select(1);
        texture_particle_set_motion_kind(4);
        room_effect_setup_noise_overlay();
        if(room_effect_is_step_due(10)){
            dir=-1;
            for(i=1;i<3;i++){
                texture_particle_select(i);
                texture_particle_set_count_respawn(levels[i]+dir*2);
                dir*=dir;
            }
            if(levels[1]<=0)room_effect_room_205_phase=2;
        }
        break;
    case 2:
        if(room_effect_is_step_due(10)){
            dir=-1;
            for(i=2;i>=0;i-=2){
                texture_particle_select(i);
                texture_particle_set_count_respawn(levels[i]+dir*2);
                dir*=dir;
            }
            if(levels[2]<=0)room_effect_room_205_phase=3;
        }
        break;
    case 3:
        if(room_effect_is_step_due(10)){
            dir=-1;
            for(i=0,amount=1;i<=4;i+=4,amount++){
                texture_particle_select(i);
                texture_particle_set_count_respawn(levels[i]+dir*amount);
                dir*=dir;
            }
            noise_layer_select(4);
            noise_layer_set_blend_weight(1);
            noise_layer_restore();
            if(levels[0]<=0)room_effect_room_205_phase=4;
        }
        break;
    case 4:
        texture_particle_select(4);
        texture_particle_set_motion_kind(1);
        texture_particle_set_force(2000.0f);
        noise_layer_select(4);
        if(noise_layer_get_filter_mode()==6)room_effect_scroll_layer(256,0,-0.5f);
        if(room_effect_is_step_due(10)){
            noise_layer_select(0);
            room_effect_set_noise_pattern(300, 255, 1, 1, 1);
            room_effect_set_noise_ranges(126, 255, 0);
            noise_layer_restore();
            x=noise_layer_get_fill_level()+3;
            y=noise_layer_get_dot_count()+15;
            if(y<=450)noise_layer_set_dot_count(y);
            noise_layer_set_dot_base(110);
            noise_layer_set_dot_mask(0);
            if(x<112){
                if(x>127)x=127;
                noise_layer_set_fill_level(x);
                noise_layer_set_contrast_center(x);
            }else{
                texture_particle_set_line_style(1);
                x=texture_particle_get_intensity()+3;
                noise_layer_set_filter_mode(6);
                if(x<258){
                    x=x>255?255:x;
                    texture_particle_set_intensity(x);
                    if(x>=253){
                        noise_layer_select(0);
                        noise_layer_set_blend_weight(1);
                        noise_layer_restore();
                    }
                    room_effect_room_205_full_noise_step_count=0;
                }else{
                    noise_layer_set_dot_count(0);
                    noise_layer_set_contrast_gain(127);
                    noise_layer_set_contrast_center(60);
                    if(room_effect_room_205_full_noise_step_count<5){
                        chance=0.3f;
                        room_effect_room_205_full_noise_step_count++;
                    }else chance=0.1f;
                    if(math_random_float()<chance){
                        noise_layer_set_contrast_gain(room_effect_room_205_flash_contrast_gain);
                        texture_particle_set_line_style(0);
                    }
                }
                y=screen_filter_get_blur_strength()+8;
                if(y<=88)screen_filter_set_blur_strength(y);
            }
            noise_layer_restore();
        }
        break;
    }
}

void room_effect_set_fog_color(int arg0, int arg1, int arg2) {
    extern void sceVu0ScaleVector(float, void *, int);
    char sp40[16];
    sceVu0ScaleVector(0.0078125f, sp40, arg0);
    light_add_local_fog(sp40, arg1, arg2, 0);
    scene_set_background_color(arg0);
}

void room_effect_update_room_131(void) {
    extern void room_effect_sound_play_at(int, Vector *, float, float);
    Vector v;

    v = room_effect_room_131_sound_position;
    switch (room_effect_room_sound_was_started) {
    case 0:
        room_effect_set_screen_filter(3, 8, 0x40, 0xBE, 0, 0, 1);
        room_draw_enable_layers();
        room_effect_sound_play_at(0x34BE, &v, room_effect_room_131_sound_volume, 1800.0f);
        room_effect_room_sound_was_started = 1;
        break;
    case 1:
        room_effect_sound_update_at((int)&v, room_effect_room_131_sound_volume, 1800.0f);
        break;
    }
}

void room_effect_update_room_137(void) {
    extern void room_effect_sound_play_at(int, Vector *, float, float);
    Vector v;

    v = room_effect_room_137_sound_position;
    switch (room_effect_room_sound_was_started) {
    case 0:
        room_effect_set_screen_filter(3, 8, 0x40, 0xbe, 0, 0, 1);
        room_effect_sound_play_at(0x34be, &v, room_effect_room_137_sound_volume, 1500.0f);
        room_effect_room_sound_was_started = 1;
        break;
    case 1:
        room_effect_sound_update_at((int)&v, room_effect_room_137_sound_volume, 1500.0f);
        break;
    }
}

void room_effect_update_distance_noise(int room)
{
    float from, last, first;
    Actor *p;
    float level;
    float v[4];
    room_draw_select_layer(0);
    p=character_get_player();
    level=0;
    switch(room){
    case 72:
        level=math_remap_clamped(0.0f, -4100.0f, from = 2.5f, 4.0f, p->y);
        scene_get_map_vertex_color_scale(v);
        v[0]=v[1]=v[2]=level;
        scene_set_map_vertex_color_scale(v);
        scene_get_ambient_color(v);
        v[0]=v[1]=v[2]=0;
        scene_set_ambient_color(v);
        if(p->y < -0.01f) level=math_remap_clamped(0.0f, last = -4100.0f, from = 48.0f, 0.0f, p->y);
        else {
            float to = 128.0f;
            float from = 48.0f;
            level=math_remap_clamped(22000.0f, 10000.0f, from, to, p->z);
        }
        room_draw_set_layer_blend_alpha(level);
        break;
    case 73:
        level=math_remap_clamped(first = 54800.0f, last = 64050.0f, 128.0f, 0.0f, p->x);
        room_draw_set_layer_blend_alpha(level);
        break;
    case 75:
        if(p->x>=-19300){
            if(p->x<=-14600) level=math_remap_clamped(-19300,-14600,0,32,p->x);
            else level=math_remap_clamped(-14600.0f, -11000.0f, 32.0f, 128.0f, p->x);
        } else if(p->z < -20500){
            if(p->z > -24000) level=math_remap_clamped(first = -20500.0f, -25500.0f, from = 0.0f, 32.0f, p->z);
            else level=math_remap_clamped(-25500,-28000,32,128,p->z);
        }
        room_draw_set_layer_blend_alpha(level);
        break;
    case 76:
        level=96;
        break;
    }
    if(level<1) room_draw_disable_layers();
    else {
        Vector pos=room_effect_distance_damage_position;
        float gain=math_remap_clamped(4.0f, 128.0f, 0.0f, 0.001f, level);
        if(game_data_get_action_level()==3) battle_damage_player(223,(Qw *)&pos,gain);
        else if(game_data_get_action_level()>3) battle_damage_player(223,(Qw *)&pos,gain);
        room_draw_enable_layers();
    }
    room_draw_restore_layer();
}

void room_effect_set_room_ambient(int a0) {
    float col[4];

    scene_get_ambient_color(col);
    if (global_flag_is_set(5) != 0) {
        col[2] = 0.15f;
        col[1] = 0.15f;
        col[0] = 0.15f;
        scene_set_ambient_color(col);
        return;
    }
    switch (a0) {
    case 0x98:
        col[2] = 0.4f;
        col[1] = 0.4f;
        col[0] = 0.4f;
        break;
    case 0x96:
        col[2] = 0.3f;
        col[1] = 0.3f;
        col[0] = 0.3f;
        break;
    }
    scene_set_ambient_color(col);
}

void room_effect_update_room(void)
{
    int id;
    if(global_flag_is_set(2)) return;
    id=room_draw_get_room();
    switch(id) {
    case 0x4c: case 0x4b: case 0x49: case 0x48:
        if(game_data_is_extra_new_game()) room_effect_update_distance_noise(id);
        break;
    case 0x89:
        room_effect_update_room_137();
        break;
    case 0x83:
        if((event_flags_0>>19)&1) room_effect_update_room_131();
        break;
    case 0xeb:
        texture_layer_set_enabled_by_id(0x215, 0x18d, 1);
        break;
    case 0xc8:
        if(!((event_flags_704>>3)&1)){
            texture_layer_set_enabled_by_id(0x203, 0x152, 1);
            texture_layer_set_enabled_by_id(0x101f, 0x151, 1);
        }
        break;
    case 0xcb:
        break;
    case 0xcd:
        if(!((event_flags_704>>11)&1)) room_effect_update_room_205();
        break;
    case 0x98: case 0x96:
        room_effect_set_room_ambient(id);
        break;
    case 0xf3:
        if((event_flags_800>>28)&1) room_effect_update_room_243();
        break;
    case 0x107:
        room_effect_set_filter_room_263();
        break;
    case 0x108:
        texture_layer_disable_all();
        break;
    case 0xfe:
        break;
    case 0xff:
        room_effect_set_fog_color((int)room_effect_room_255_fog_color,(int)room_effect_room_255_fog_range,(int)room_effect_room_255_fog_position);
        break;
    case 0x103:
        room_effect_set_fog_color((int)room_effect_room_259_fog_color,(int)room_effect_room_259_fog_range,(int)room_effect_room_259_fog_position);
        break;
    }
}

void room_effect_update(int a0, int unused2, float f12) {
    switch (a0) {
    case 0x28:
        room_draw_enable_layers();
        room_effect_run_cutscene_40(f12);
        return;
    case 0x1b:
        room_effect_run_cutscene_27(f12);
        break;
    case 0x1e:
        room_effect_run_cutscene_30(f12);
        break;
    case 0x48:
        room_effect_run_cutscene_72(f12);
        break;
    case 0x49:
        room_effect_run_cutscene_73(f12);
        break;
    case 0x4a:
        room_effect_run_cutscene_74(f12);
        break;
    default:
        room_effect_update_room();
        if (a0 != 0) {
            texture_layer_disable_all();
        }
        break;
    }
}

void room_effect_set_noise_mode(int arg0, int arg1, int arg2)
{
    noise_layer_set_filter_mode(arg0);
    noise_layer_set_flags(arg1);
    noise_layer_set_draw_mode(arg2);
}

void room_effect_set_noise_levels(int arg0,int arg1,int arg2,int arg3,
                                  int arg4,unsigned arg5)
{
    noise_layer_set_color_ramp(arg0);
    noise_layer_set_blend_weight(arg1);
    noise_layer_set_fill_level(arg2);
    noise_layer_set_contrast_gain(arg3);
    noise_layer_set_contrast_center(arg4);
    noise_layer_fill_pixels(arg5 & 0xff);
}

void room_effect_set_noise_pattern(int arg0,int arg1,int arg2,int arg3,
                                  int arg4)
{
    noise_layer_set_dot_count(arg0);
    noise_layer_set_dot_mask(arg1);
    noise_layer_set_pattern_interval(arg2);
    noise_layer_set_filter_interval(arg3);
    noise_layer_set_double_interval(arg4);
}

void room_effect_set_noise_ranges(int arg0, int arg1, int arg2)
{
    noise_layer_set_dot_base(arg0);
    noise_layer_set_row_mask(arg1);
    noise_layer_set_row_base(arg2);
}

void room_effect_set_particles(int arg0,int arg1,int arg2,int arg3,
                                  int arg4,int arg5)
{
    texture_particle_set_count(arg0);
    texture_particle_set_motion_kind(arg1);
    texture_particle_set_draw_kind(arg2);
    texture_particle_set_line_style(arg3);
    texture_particle_set_intensity(arg4);
    texture_particle_set_copy_count(arg5);
}

void room_effect_set_particle_forces(float arg0,float arg1,float arg2,float arg3,float arg4)
{
    texture_particle_set_drag(arg0);
    texture_particle_set_force(arg1);
    texture_particle_set_wind(arg2, arg3, arg4);
}

void room_effect_set_particle_scatter(int a,int b,int c){texture_particle_set_scatter_mode((unsigned char)a);texture_particle_set_scatter_count((unsigned char)b);texture_particle_set_scatter_dots((unsigned char)c);}

void room_effect_clear_particles(void){int i; for(i=0;i<5;i++){texture_particle_select(i);texture_particle_set_count(0);texture_particle_set_scatter_mode(0);}}

void room_effect_init_preset_layered(void)
{
    Setting config;
    room_effect_clear_particles();
    room_draw_init_layers(3);
    noise_layer_select(0);
    room_effect_set_noise_mode(5, 0, 0);
    room_effect_set_noise_levels(6, 2, 255, 127, 0, 255);
    room_effect_set_noise_pattern(4, 0, 1, 1, 1);
    texture_particle_select(0);
    room_effect_set_particles(80, 2, 3, 1, 4, 0);
    {
        float far = 100.0f;
        float near = 0.0f;
        room_effect_set_particle_forces(1.0f, far, near, 15.0f, 0.0f);
    }
    config.pair[1] = 66;
    config.pair[0] = ((unsigned long long)34 << 32) | 104;
    screen_tile_set_blend(&config);
    screen_tile_get_color(&config);
    config.words[0] = config.words[1] = config.words[2] = 145;
    screen_tile_set_color(&config);
    noise_grain_show();
    noise_layer_restore();

    noise_layer_select(1);
    room_effect_set_noise_mode(5, 0, 0);
    room_effect_set_noise_levels(6, 2, 255, 127, 0, 255);
    room_effect_set_noise_pattern(4, 0, 1, 1, 1);
    texture_particle_select(1);
    room_effect_set_particles(50, 2, 3, 1, 4, 0);
    {
        float far = 400.0f;
        room_effect_set_particle_forces(0.8f, far, 9.0f, 12.0f, 0.0f);
    }
    noise_layer_restore();

    noise_layer_select(2);
    room_effect_set_noise_mode(6, 0, 0);
    room_effect_set_noise_levels(6, 2, 255, 123, 255, 255);
    room_effect_set_noise_pattern(255, 7, 1, 1, 1);
    texture_particle_select(2);
    room_effect_set_particles(0, 2, 3, 1, 4, 0);
    room_effect_set_particle_forces(0.8f, 400.0f, 9.0f, 12.0f, 0.0f);
    noise_layer_restore();
}

void room_effect_init_preset_single(void)
{
    room_effect_clear_particles();
    room_draw_init_layers(1);
    noise_layer_select(1);
    room_effect_set_noise_mode(1, 0, 0);
    room_effect_set_noise_levels(4,2,0xff,0x7f,0,0xff);
    room_effect_set_noise_pattern(0, 0, 1, 1, 1);
    texture_particle_select(1);
    room_effect_set_particles(0x5a, 1, 3, 1, 0x7f, 0);
    {
        float far = 1100.0f;
        room_effect_set_particle_forces(1.0f, far, 10.0f, 0.0f, 0.0f);
    }
    noise_layer_restore();
}

void room_effect_init_room_264(void)
{
    room_effect_clear_particles();
    room_draw_init_layers(1);
    noise_layer_select(1);
    room_effect_set_noise_mode(5, 0, 0);
    room_effect_set_noise_levels(1,1,0,0x7f,0,0);
    room_effect_set_noise_pattern(0, 0, 1, 1, 1);
    texture_particle_select(1);
    room_effect_set_particles(200, 1, 3, 1, 200, 0);
    {
        float far = 1100.0f;
        room_effect_set_particle_forces(1.0f, far, 10.0f, 0.0f, 0.0f);
    }
    noise_layer_restore();
    noise_layer_select(0);
    room_effect_set_noise_mode(0, 0, 0);
    room_effect_set_noise_levels(4,1,0,0x7f,0,0);
    room_effect_set_noise_pattern(0, 0, 1, 1, 1);
    texture_particle_select(0);
    room_effect_set_particles(0, 1, 3, 1, 200, 0);
    {
        float far = 1000.0f;
        float near = 0.0f;
        room_effect_set_particle_forces(0.6f, far, near, 15.0f, 0.0f);
    }
    noise_layer_restore();
}

static inline void setValues(float scale, float far, float near, float lower, float upper)
{
    room_effect_set_particle_forces(scale, far, near, lower, upper);
}
static inline void setDefaultFog(float scale)
{
    setValues(scale, 1100.0f, 10.0f, 0.0f, 0.0f);
}
static inline void setPlainFog(float far, float scale)
{
    setValues(scale, far, 0.0f, 0.0f, 0.0f);
}
void room_effect_init_room_108(void)
{
    extern void room_effect_set_noise_levels(int, int, int, int, int, int);
    extern void noise_layer_set_blend(const Setting *);
    Setting value;
    float far;

    value = room_effect_room_108_noise_color;
    room_effect_clear_particles();
    noise_layer_select(0);
    room_effect_set_noise_mode(5, 0, 2);
    room_effect_set_noise_levels(4, 1, 0, 0x7f, 0, 0);
    room_effect_set_noise_pattern(0, 0x7f, 1, 1, 1);
    texture_particle_select(0);
    room_effect_set_particles(0, 1, 3, 1, 0x7f, 0);
    setDefaultFog(1.0f);

    noise_layer_set_color(&value);
    noise_layer_get_blend(&value);
    value.pair[1] = 0x42;
    value.pair[0] = 0x1800000064ULL;
    noise_layer_set_blend(&value);
    noise_layer_set_blend_weight(0);
    setPlainFog(far = 1000.0f, 0.8f);
    room_effect_set_particles(0x50, 0, 3, 1, 0x7f, 0);
    texture_particle_set_respawn_chance(1.0f);
    texture_particle_respawn_all(5);
    texture_particle_set_force_point(64.0f, 64.0f, 0.0f, 3.0f);
    noise_layer_restore();

    room_draw_init_layers(1);
    room_draw_select_layer(0);
    room_draw_get_layer_offset_scale(&value);
    value.components[2] = 4.0f;
    room_draw_set_layer_offset_scale(&value);
    room_draw_set_layer_noise(0);
    room_draw_set_layer_source(2);
    value.words[3] = 0x80;
    value.words[2] = 0x80;
    value.words[1] = 0x80;
    value.words[0] = 0x80;
    room_draw_set_layer_rgba(&value);
    room_draw_restore_layer();
}

void room_effect_init_room_131(void) {
    Setting p;
    room_effect_init_room_108();
    noise_color_ramp_set_mode(4, 7);
    noise_layer_select(0);
    texture_particle_select(0);
    room_draw_select_layer(0);
    room_effect_set_particles(0x96, 1, 0, 1, 0x7f, 0);
    room_effect_set_particle_forces(1.0f, 1100.0f, 10.0f, 0.0f, 0.0f);
    texture_particle_respawn_all(4);
    room_draw_select_layer(0);
    room_draw_get_layer_offset_scale(&p);
    p.words[1] = 0;
    p.words[0] = 0;
    p.components[2] = 5.0f;
    room_draw_set_layer_offset_scale(&p);
    room_draw_restore_layer();
    room_draw_get_layer_offset_scale(&p);
    p.components[2] = 10.0f;
    room_draw_set_layer_offset_scale(&p);
    room_draw_set_layer_noise(0);
    room_draw_set_layer_source(2);
    p.words[3] = 0x80;
    p.words[2] = 0x80;
    p.words[1] = 0x80;
    p.words[0] = 0x80;
    room_draw_set_layer_rgba(&p);
    room_draw_restore_layer();
    noise_layer_restore();
}

void room_effect_apply_room_131_noise(int x){if(!x){room_effect_clear_particles();noise_layer_select(0);room_effect_set_noise_mode(0, 0, 0);noise_layer_restore();}room_effect_init_noise_layer_131(1);}

void room_effect_init_room_197(void)
{
    extern void room_effect_clear_particles(void);
    extern void noise_layer_restore(void);
    room_effect_clear_particles();
    noise_layer_select(1);
    room_effect_set_noise_mode(4, 0, 0);
    room_effect_set_noise_levels(6,1,0,0x7f,0,0);
    room_effect_set_noise_pattern(200, 0x7f, 1, 1, 1);
    room_effect_set_noise_ranges(0xff, 0xff, 0);
    noise_layer_restore();
    room_draw_enable_layers();
    room_effect_set_screen_filter(2, 9, 0x9b, 0x9f, 1, 1, 1);
}

void room_effect_init_layer_rooms_72_76(int arg0,int arg1,int arg2,int arg3)
{
    extern void room_effect_set_noise_levels(int, int, int, int, int, int);
    extern void noise_layer_restore(void);
    noise_layer_select(arg0);
    room_effect_set_noise_mode(5, 0, arg1);
    room_effect_set_noise_levels(1,1,0,0x7f,0,0);
    room_effect_set_noise_pattern(0, 0x7f, 1, 1, 1);
    texture_particle_select(arg0);
    room_effect_set_particles(arg2, 1, 3, 1, arg3, 0);
    room_effect_set_particle_forces(0.785f, 1300.0f, 0.0f, 0.0f, 0.0f);
    noise_layer_restore();
}

void room_effect_init_room_208(void)
{
    room_effect_clear_particles();
    noise_layer_select(0);
    room_effect_set_noise_mode(4, 0, 0);
    room_effect_set_noise_levels(0,1,0,0x7e,0xff,0xff);
    room_effect_set_noise_pattern(0xf, 4, 1, 1, 1);
    room_effect_set_noise_ranges(0x3e, 0xff, 0);
    noise_color_ramp_set_mode(0, 0);
    texture_particle_select(0);
    room_effect_set_particles(0, 1, 3, 1, 0x28, 0);
    noise_layer_restore();
    noise_layer_select(1);
    room_effect_set_noise_mode(5, 0, 0);
    room_effect_set_noise_levels(4,1,0,0x7f,0,0);
    room_effect_set_noise_pattern(0, 1, 1, 1, 1);
    texture_particle_select(1);
    room_effect_set_particles(0x46, 1, 3, 1, 0x7f, 0);
    {
        float far = 1500.0f;
        float lower = 0.0f;
        room_effect_set_particle_forces(0.855f, far, 10.0f, lower, 0.0f);
    }
    room_effect_set_particle_scatter(1, 10, 5);
    noise_layer_restore();
    room_effect_set_screen_filter(2, 9, 0x8c, 0xaa, 1, 1, 1);
}

void room_effect_init_room_203(void)
{
    extern void room_effect_clear_particles(void);
    extern void noise_layer_restore(void);
    room_effect_clear_particles();
    noise_layer_select(0);
    room_effect_set_noise_mode(4, 0, 0);
    room_effect_set_noise_levels(6,1,0,0x7e,0xff,0xff);
    room_effect_set_noise_pattern(0x100, 0xff, 1, 1, 1);
    room_effect_set_noise_ranges(0x80, 0xff, 0);
    noise_layer_restore();
    room_effect_set_screen_filter(2, 8, 0x50, 0xa1, 0, 0, 1);
}

void room_effect_init_room_241(int arg0,int arg1,int arg2,int arg3)
{
    room_effect_clear_particles();
    noise_layer_select(arg0);
    room_effect_set_noise_mode(4, 0, arg1);
    room_effect_set_noise_levels(0,1,0,0x7f,0,0);
    noise_color_ramp_set_mode(0, 3);
    room_effect_set_noise_pattern(0x10e, 0x7f, 1, 1, 1);
    room_effect_set_noise_ranges(0xfe, 0xff, 0);
    texture_particle_select(arg0);
    room_effect_set_particles(0x19, 1, 3, 1, 0x29, 0);
    room_effect_set_particle_forces(0.8f, 500.0f, 0.0f, 10.0f, 0.0f);
    room_effect_set_particle_scatter(0, 0, 0);
    noise_layer_restore();
    room_effect_set_screen_filter(1, 10, arg2, arg3, 1, 1, 1);
}

void room_effect_init_overlay_241(int arg0,int arg1)
{
    Setting settings;

    noise_layer_select(arg0);
    room_effect_set_noise_mode(6, 0, arg1);
    room_effect_set_noise_levels(4,1,0,0x7e,1,0);
    noise_color_ramp_set_mode(4, 1);
    room_effect_set_noise_pattern(0xfa, 0xf9, 1, 1, 1);
    room_effect_set_noise_ranges(0, 0xff, 0);
    settings.pair[1] = 0x42;
    settings.pair[0] = 0x1400000064ULL;
    noise_layer_set_blend(&settings);
    noise_layer_restore();
}

void room_effect_init_room_29(void) {
    Pkt pkt;
    pkt = room_effect_room_29_layer_color;
    room_draw_select_layer(0);
    room_draw_set_layer_noise(0);
    room_draw_set_layer_source(0);
    room_draw_set_layer_rgba(&pkt);
    pkt.d[1] = 0x42;
    pkt.d[0] = (0x80ULL << 32) | 0x28;
    room_draw_set_layer_blend(&pkt);
    room_draw_get_layer_offset_scale(&pkt);
    pkt.w[2] = 0x40a8f5c3;
    room_draw_set_layer_offset_scale(&pkt);
    room_draw_restore_layer();
}

void room_effect_init_rooms_255_259(void)
{
    room_effect_init_layer_255_259(0, 0x7f);
    room_effect_set_screen_filter(1, 11, 0xa0, 0xaf, 0, 0, 1);
}

void room_effect_init_room_252(void)
{
    room_effect_clear_particles();
    noise_layer_select(0);
    room_effect_set_noise_mode(6, 0, 0);
    room_effect_set_noise_levels(4,1,0,0x7e,0x79,0x79);
    room_effect_set_noise_pattern(0, 0x7f, 1, 1, 1);
    texture_particle_select(0);
    room_effect_set_particles(0x96, 1, 3, 1, 0xe8, 0);
    room_effect_set_particle_forces(0.75f, 1310.0f, 0.0f, 15.0f, 0.0f);
    room_effect_set_particle_scatter(0, 0, 0);
    noise_layer_restore();
    room_effect_set_screen_filter(2, 10, 0x56, 0xa4, 1, 1, 1);
    noise_color_ramp_set_mode(4, 5);
}

void room_effect_init_rooms_243_265(int arg0)
{
    noise_color_ramp_set_mode(7, 7);
    noise_layer_select(arg0);
    room_effect_set_noise_mode(6, 0, 0);
    room_effect_set_noise_levels(7,1,0,0x7e,0x7e,0x7e);
    room_effect_set_noise_pattern(10, 0xff, 1, 1, 1);
    room_effect_set_noise_ranges(0x41, 0xff, 0);
    texture_particle_select(arg0);
    room_effect_set_particles(0x96, 1, 3, 1, 0xff, 0);
    {
        float near = 0.0f;
        float far = 700.0f;
        room_effect_set_particle_forces(1.0f, far, near, 20.0f, 0.0f);
    }
    room_effect_set_particle_scatter(0, 0, 0);
    noise_layer_restore();
    room_effect_set_screen_filter(3, 10, 0x40, 0xbc, 0, 1, 1);
}

void room_effect_set_filter_room_263(void)
{
    extern void room_effect_set_screen_filter(int, int, int, int, int, int, int);
    int lVar1;

    room_effect_set_screen_filter(3, 10, 0x5a, 200, 1, 1, 1);
    screen_filter_set_afterimage_alpha(0x3c);
    screen_filter_set_dest_alpha_test(0);
    screen_filter_set_alpha_test(1);
    screen_filter_set_alpha_test_method(5);
    screen_filter_set_alpha_test_ref(0xc5);
    lVar1 = option_get_life_display();
    if (lVar1 == 0) {
        screen_filter_set_mode(7);
    }
    else {
        screen_filter_set_mode(3);
    }
}

void room_effect_init_rooms_254_258(int arg0,int arg1)
{
    extern void room_effect_set_noise_levels(int, int, int, int, int, int);
    extern void room_effect_set_noise_pattern(int, int, int, int, int);
    extern void room_effect_set_particles(int, int, int, int, int, int);
    extern void room_effect_set_particle_forces(float, float, float, float, float);
    extern void noise_layer_restore(void);
    noise_layer_select(arg0);
    room_effect_set_noise_mode(6, 0, arg1);
    room_effect_set_noise_levels(5,1,0,0x7e,0xff,0xff);
    room_effect_set_noise_pattern(0, 1, 1, 1, 1);
    texture_particle_select(arg0);
    room_effect_set_particles(0x41, 1, 3, 1, 0x28, 0);
    room_effect_set_particle_forces(0.855f, 1800.0f, 10.0f, 0.0f, 0.0f);
    noise_layer_restore();
    room_effect_set_screen_filter(2, 10, 0x9b, 0xa7, 1, 1, 1);
}

void room_effect_init_overlay_263(int arg0,int arg1,int arg2,int arg3)
{
    Setting settings;

    noise_layer_select(arg0);
    room_effect_set_noise_mode(5, 0, arg1);
    room_effect_set_noise_levels(2,1,0,0x7e,0xff,0);
    noise_color_ramp_set_mode(2, arg2);
    room_effect_set_noise_pattern(100, 1, 1, 0, 1);
    room_effect_set_noise_ranges(1, 0xff, 0);
    texture_particle_select(arg0);
    room_effect_set_particles(0x96, 1, 3, 1, 0xff, 0);
    {
        float lower = 0.0f;
        room_effect_set_particle_forces(0.855f, 1500.0f, 10.0f, lower, 0.0f);
    }
    if (arg1 != 0) {
        settings.pair[1] = 0x42;
        settings.pair[0] = 0x2000000064ULL;
        noise_layer_set_blend(&settings);
        if (arg1 != 0) {
            noise_layer_get_color(&settings);
            settings.words[2] = arg3;
            settings.words[1] = arg3;
            settings.words[0] = arg3;
            noise_layer_set_color(&settings);
        }
    }
    noise_layer_restore();
}

void room_effect_init_overlay_126(int arg0,int arg1,float arg2,float arg3)
{
    extern void noise_layer_restore(void);
    noise_layer_select(arg0);
    room_effect_set_noise_mode(5, 0, 0);
    room_effect_set_noise_levels(4,1,0,0x7e,0xff,0);
    noise_color_ramp_set_mode(4, 0);
    room_effect_set_noise_pattern(0, 1, 1, 0, 1);
    room_effect_set_noise_ranges(0, 0xff, 0);
    texture_particle_select(arg0);
    room_effect_set_particles(arg1, 1, 3, 1, 0x7f, 0);
    room_effect_set_particle_forces(arg2, arg3, 0.0f, 0.0f, 0.0f);
    room_effect_set_particle_scatter(1, arg1, 6);
    noise_layer_restore();
}

static inline void setFog_2fa860(float scale, float upper, float lower, float far, float near)
{
    room_effect_set_particle_forces(scale, far, near, lower, upper);
}
void room_effect_init_overlay_76(int slot, int detail, int light)
{
    Setting setting;
    float far, near, lower;
    noise_layer_select(slot);
    room_effect_set_noise_mode(5, 0, detail);
    room_effect_set_noise_levels(2, 1, 4, 0x7e, 0xff, 0);
    room_effect_set_noise_pattern(0, 1, 1, 0, 1);
    room_effect_set_noise_ranges(0, 0xff, 0);
    if (detail != 0) {
        noise_layer_get_color(&setting);
        setting.words[2] = 0x80;
        setting.words[1] = 0x80;
        setting.words[0] = 0x80;
        noise_layer_set_color(&setting);
        setting.pair[1] = 0x42;
        setting.pair[0] = 0x2000000064ULL;
        noise_layer_set_blend(&setting);
    }
    texture_particle_select(slot);
    room_effect_set_particles(light, 2, 3, 1, 0xef, 0);
    setFog_2fa860(0.8f, 0.0f, lower = 15.0f, far = 600.0f, near = 0.0f);
    room_effect_set_particle_scatter(0, 0, 0);
    noise_layer_restore();
}

void loading_noise_pick_color(int mode, int unused, Qw *out) {
    int r;

    r = math_random_int() >> 6;
    switch (mode) {
    case 5:
        *out = loading_noise_type_5_colors[r & 1];
        break;
    case 4:
        *out = loading_noise_type_4_colors[r & 3];
        break;
    default:
        *out = loading_noise_default_colors[r & 3];
        break;
    }
}

void room_effect_init_rooms_87_98(void)
{
    extern void room_effect_clear_particles(void);
    extern void room_effect_set_noise_mode(int, int, int);
    extern void room_effect_set_noise_levels(int, int, int, int, int, int);
    extern void room_effect_set_noise_pattern(int, int, int, int, int);
    extern void room_effect_set_particles(int, int, int, int, int, int);
    extern void noise_layer_restore(void);
    room_effect_clear_particles();
    noise_layer_select(1);
    room_effect_set_noise_mode(5, 0, 0);
    room_effect_set_noise_levels(6,2,0xff,0x7b,0xff,0xff);
    room_effect_set_noise_pattern(0, 0, 1, 1, 1);
    room_effect_set_particles(0, 3, 3, 1, 0x96, 0);
    noise_layer_restore();
}

int room_effect_get_event_noise(int id, int *out0, int *out1) {
    switch (id) {
    case 0xc8:
    case 0xc2:
        *out0 = 1;
        *out1 = 1;
        goto success;
    case 0xc5:
        if ((event_flags_704 >> 1) & 1) {
            *out0 = 2;
            *out1 = 1;
            screen_filter_set_mode(0);
            goto success;
        }
        return 0;
    case 0xfc:
        *out0 = 0;
        *out1 = 1;
        goto success;
    case 0xf3:
        if ((event_flags_800 >> 28) & 1) {
            *out0 = 0;
            *out1 = 2;
            goto success;
        }
        *out0 = 1;
        *out1 = 1;
        goto success;
    case 0x109:
        *out0 = 1;
        *out1 = 1;
        goto success;
    case 0xfe:
        if ((event_flags_800 >> 30) & 1) {
            *out0 = 0;
            *out1 = 2;
            goto success;
        }
        return 0;
    case 0x102:
        if ((event_flags_800 >> 30) & 1) {
            *out0 = 1;
            *out1 = 1;
            goto success;
        }
        return 0;
    case 0x107:
        break;
    }
    return 0;
success:
    return 1;
}

void room_effect_init_noise_plain(int arg0,int arg1)
{
    Setting settings;

    noise_layer_select(arg0);
    room_effect_set_noise_mode(6, 0, arg1);
    room_effect_set_noise_levels(4,1,4,0x7e,0x79,0x78);
    room_effect_set_noise_pattern(100, 0xc4, 0, 1, 1);
    room_effect_set_noise_ranges(0xb2, 0xff, 0);
    settings.pair[1] = 0x42;
    settings.pair[0] = 0x3000000064ULL;
    noise_layer_set_blend(&settings);
    texture_particle_select(arg0);
    room_effect_set_particles(0x96, 1, 3, 1, 0xe9, 0);
    room_effect_set_particle_forces(0.88f, 120.0f, 10.0f, 0.0f, 0.0f);
    room_effect_set_particle_scatter(0, 0, 0);
    noise_layer_restore();
}

void room_effect_init_noise_scattered(int arg0,int arg1,int arg2,int arg3,int arg4,float arg5,
                                  float arg6)
{
    Setting settings;

    noise_layer_select(arg0);
    room_effect_set_noise_mode(6, 0, arg1);
    room_effect_set_noise_levels(0,1,4,0x7f,0,0);
    room_effect_set_noise_pattern(0, 0xff, 1, 1, 1);
    settings.pair[1] = 0x42;
    settings.pair[0] = 0x2000000064ULL;
    noise_layer_set_blend(&settings);
    texture_particle_select(arg0);
    room_effect_set_particles(arg2, 1, 3, 1, 0x7f, 0);
    room_effect_set_particle_forces(arg5, arg6, 10.0f, 0.0f, 0.0f);
    room_effect_set_particle_scatter(1, arg3, arg4);
    noise_layer_restore();
}

int room_effect_init_event_noise(int a0, int *a1, int *a2) {
    int i;
    int ret;

    if (a0 == 0x9D) {
        return 0;
    }
    room_draw_disable_layers();
    for (i = 0; i < 3; i++) {
        noise_layer_disable(i);
    }
    room_effect_clear_particles();
    *a1 = 0;
    *a2 = 2;
    if (math_random_int() & 0x10) {
        room_effect_init_noise_scattered(0, 2, 0x37, 0x32, 5, 1.0f, 670.0f);
        ret = 2;
    } else {
        room_effect_init_noise_plain(0, 2);
        ret = 1;
    }
    screen_filter_set_mode(0);
    return ret;
}

void room_effect_start_room(unsigned key)
{
    unsigned room=map_find_room_by_cell(key>>16,key&65535);
    int mode=0,i;
    loading_noise_stop();
    room_draw_disable_layers();
    noise_color_ramp_set_mode(0, 0);
    noise_color_ramp_set_mode(4, 0);
    screen_filter_set_mode(0);
    noise_layer_reset_first_blend();
    screen_filter_enable_side_bars_room();
    room_effect_clear_particles();
    room_effect_sound_reset();
    fog_disable_light();
    for(i=0;i<3;i++) noise_layer_disable(i);
    noise_layer_disable(4);
    switch(room){
    case 0x1d:
        room_effect_init_room_29();
        room_draw_enable_layers();
        break;
    case 0x9b: room_effect_init_preset_layered(); mode=3; break;
    case 0x108: room_effect_init_room_264(); texture_layer_disable_all(); room_draw_disable_layers(); break;
    case 0x6c: room_effect_init_room_108(); texture_layer_disable_all(); room_draw_disable_layers(); break;
    case 0x4b: case 0x49: case 0x48:
        if(game_data_is_extra_new_game()){
            mode=1;
            room_effect_init_layer_rooms_72_76(1,0,200,230);
            room_draw_enable_layers();
        } else room_draw_disable_layers();
        break;
    case 0x4c:
        if(game_data_is_extra_new_game()){
            mode=1;
            room_effect_init_layer_rooms_72_76(1,0,200,230);
            room_effect_init_overlay_76(0,2,120);
            room_draw_enable_layers();
            room_effect_set_screen_filter(1, 11, 180, 170, 1, 1, 1);
        } else room_draw_disable_layers();
        break;
    case 0x83:
        if((event_flags_0>>19)&1) room_effect_apply_room_131_noise(0);
        else {
            room_effect_init_room_131();
            room_effect_apply_room_131_noise(1);
        }
        room_draw_enable_layers();
        break;
    case 0x89: room_effect_init_room_137(); mode=1; break;
    case 0x7e:
        room_effect_init_room_126();
        {
            float range = 390.0f;
            float scale = 1.2f;
            room_effect_init_overlay_126(2, 13, scale, range);
        }
        room_effect_init_noise_scattered(0,0,30,15,15,0.71f,370.0f);
        room_draw_enable_layers();
        break;
    case 0xbd: room_effect_init_rooms_87_98(); break;
    case 0xeb: room_effect_init_room_235(); break;
    case 0xea: room_effect_init_room_234(); break;
    case 0xd7: case 0xd3: case 0xe3: case 0xd8: case 0xe0: case 0xee:
        room_draw_disable_layers(); fog_enable_light(); break;
    case 0xd6: case 0xd2: case 0xd5:
        room_effect_init_preset_single();
        room_draw_enable_layers();
        if(room==0xd2) fog_disable_light(); else fog_enable_light();
        break;
    case 0xc8: noise_layer_disable(0); room_effect_init_rooms_194_200(1,3,10,64); mode=1; break;
    case 0xd0: room_effect_init_room_208(); room_draw_enable_layers(); break;
    case 0xcb: room_effect_init_room_203(); room_draw_enable_layers(); break;
    case 0xcd:
        if((event_flags_704>>11)&1) room_draw_disable_layers();
        else { room_effect_init_room_205(); room_draw_enable_layers(); }
        break;
    case 0xc5:
        if((event_flags_704>>1)&1) room_effect_init_room_197_flagged();
        else room_effect_init_room_197();
        noise_color_ramp_set_mode(0, 0);
        room_draw_enable_layers(); mode=1; break;
    case 0xc2: room_effect_init_rooms_194_200(0,3,10,64); mode=1; break;
    case 0xfc: room_effect_init_room_252(); room_draw_enable_layers(); mode=1; break;
    case 0xf3:
        room_effect_clear_particles();
        room_effect_room_243_phase=0;
        room_effect_room_243_frame_count=0;
        if((event_flags_800>>28)&1){
            if(room_effect_has_live_enemy(0xf3)){
                room_effect_room_243_frame_count=80;
                room_effect_init_rooms_243_263(0,2,room_effect_room_243_start_contrast_gain,2);
                room_effect_sound_play(0x3cf4,0.7f);
            } else {
                room_effect_room_243_phase=3;
                room_effect_init_rooms_243_263(0,2,127,2);
                {
                    float scale = 0.4f;
                    room_effect_sound_play(0x3cf4, scale);
                }
            }
            room_draw_enable_layers();
        } else room_effect_init_rooms_243_265(1);
        mode=1;
        break;
    case 0x107:
        room_effect_clear_particles();
        room_effect_init_rooms_243_263(1,0,127,3);
        room_effect_init_overlay_263(0,2,4,64);
        room_effect_set_filter_room_263(); room_draw_enable_layers(); mode=1; break;
    case 0x109: room_effect_clear_particles(); room_effect_init_rooms_243_265(1); mode=1; break;
    case 0xfe:
        if((event_flags_800>>30)&1){
            room_effect_init_rooms_254_258(0,2);
            room_draw_enable_layers();
            mode=1;
            room_effect_sound_play(0x3d56,0.4f);
        } else room_draw_disable_layers();
        break;
    case 0x102:
        if((event_flags_800>>30)&1){
            noise_layer_disable(0);
            room_effect_init_rooms_254_258(1,0);
            room_draw_enable_layers();
            mode=1;
            room_effect_sound_play(0x3d56,0.4f);
        } else room_draw_disable_layers();
        break;
    case 0xf1:
        if((event_flags_800>>28)&1){
            noise_layer_disable(0);
            room_effect_init_room_241(1,0,160,170);
            room_effect_init_overlay_241(2,2);
            room_draw_enable_layers();
            mode=2;
        } else room_draw_disable_layers();
        break;
    case 0x103: case 0xff:
        room_effect_init_rooms_255_259(); room_draw_enable_layers(); mode=1; break;
    default: noise_layer_disable_all(); screen_tile_disable_noise(); texture_layer_disable_all(); break;
    }
    if(room>=0x57 && room<0x63) room_effect_init_rooms_87_98();
    else if(room>=0xbe && room<0xd1 && character_placement_is_in_room(0x20b)){
        room_effect_init_enemy_20b_noise();
        texture_layer_set_enabled_by_kind(0x20b,1);
    }
    if(mode){
        Counts list=room_effect_noise_warmup_counts;
        for(i=0;i<list.count[mode];i++) noise_layers_update();
    }
}
