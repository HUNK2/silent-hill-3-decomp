/* cutscene/cutscene_screen_effects: 0x002d7620 to 0x002ddf70. The grouping is well supported. */

#include "vector.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-integer-v1.h"
#include "ps2-helpers/vu-xyz-scale-v1.h"

/* Two GS control groups separated by an external DMA reference tag. */
typedef union { __int128 data; unsigned word[4]; unsigned long long half[2]; } Tag;
typedef struct { char pad[0x10]; } Item;
/* Provisional timeline callbacks and record type. */
typedef struct { unsigned words[4]; } Record;
/* Packet storage is aligned to a quadword. Helper roles and buffer layouts are provisional. */
typedef union {
    unsigned int words[68];
    unsigned long long pairs[34];
    __int128 quadwords[17];
} Packet;
typedef struct { __int128 rows[4]; } MatrixView;
typedef struct {
    int word[4];
} Projection;
/* Cursor and 16-byte record interpretation provisional. */
typedef struct { int value[4]; } Row;
typedef struct {
    int f0;
    char f4;
    char pad5[0xB];
} Info;
typedef struct S2dc360 {
    int f00;
    unsigned char f04;
    char pad05[0xb];
} S2dc360;
typedef struct {
    int unknown[2];
    float offset;
} State;
typedef struct Node {
    char pad0[0xC];
    unsigned short kind;
    short id;
    char pad10[0xAC];
    struct Node *next;
} Node;

extern void memset(void *, int, int);
extern void sceVu0RotTransPers(Projection *, const MatrixView *, const void *, int);
extern float cutscene_get_frame(void);
extern int cutscene_get_id(void);
extern int math_random_int(void);
extern int global_flag_is_set(int);
extern int dma_server_queue_packet(int, void *);
extern void scene_set_near_distance(float);
extern void scene_copy_eye_position(Vec4 *);
extern int scene_get_screen_matrix(MatrixView *);
extern unsigned char *screen_grid_get_gray_7f_list(unsigned char *);
extern int gs_display_get_zbuf_page(void);
extern const Tag *gs_display_get_full_frame_reg(void);
extern const Tag *gs_display_get_frame_reg_alpha(void);
extern float math_remap(float, float, float, float, float);
extern float math_remap_clamped(float,float,float,float,float);
extern void screen_filter_set_mode(int);
extern int screen_filter_get_mode(void);
extern void screen_filter_set_afterimage_alpha(int);
extern void screen_filter_set_point_sampling(int);
extern void screen_filter_set_alpha_test(int);
extern void screen_filter_set_dest_alpha_test(int);
extern void screen_filter_set_blur_dest_test(int);
extern void screen_filter_set_blur_dest_mode(int);
extern void screen_filter_set_blur_count(int);
extern void screen_filter_set_blur_spacing(int);
extern void screen_filter_set_blur_strength(int);
extern void screen_filter_set_blur_alpha_ref(int);
extern void screen_filter_set_blur_test_mode(int);
extern void screen_filter_set_blur(int, int, int, int, int, int, int);
extern void screen_filter_set_blur_depth(unsigned int);
extern void lens_flare_set_intensity_scale(float);
extern void lens_flare_disable(int);
extern void lens_flare_enable(int);
extern void character_visibility_hide_kind(int, int);
extern void character_visibility_hide_type(int,int);
extern void room_draw_select_layer(int);
extern void room_draw_restore_layer(void);
extern void room_draw_get_layer_blend(Info *);
extern void room_draw_set_layer_blend(Info *);
extern void room_draw_enable_layers(void);
extern void room_draw_disable_layers(void);
extern int room_draw_get_room(void);
extern void screen_tile_reset_blend_color(void);
extern void screen_tile_reset_blend(void);
extern void screen_tile_set_draw_mode(int);
extern void screen_tile_enable_grain(void);
extern void screen_tile_disable_grain(void);
extern void screen_tile_disable_noise(void);
extern void screen_tile_set_repeat_level(int);
extern void screen_tile_set_noise_layer(int);
extern void screen_tile_get_blend(void *);
extern void screen_tile_set_blend(void *);
extern void screen_tile_get_color(char *);
extern void screen_tile_request_alt_palette(int);
extern void screen_tile_set_strength(int);
extern int screen_tile_get_current_strength(void);
extern void noise_layer_disable_all(void);
static int noise_grain_is_enabled(void);
extern void noise_grain_start(void);
extern void texture_layer_set_enabled(int);
extern void texture_layer_restore(void);
extern void texture_layer_disable_all(void);
extern void texture_particle_select(int);
extern void texture_particle_set_count(int);
extern float cutscene_stream_get_frame(void);
extern int cutscene_effect_clear_alpha(Tag *p);
extern void cutscene_effect_set_blur(int arg0,int arg1,int arg2,int arg3);
extern void cutscene_effect_blur_clear_alpha(int a0, int a1, int a2, int a3);
extern void cutscene_effect_set_depth_blur(int arg0,int arg1,int arg2,int arg3, int arg4,int arg5);
extern void cutscene_effect_blur_near(char *a0, int a1, int a2, int a3, int t0, int t1, int t2);
extern void cutscene_effect_blur_far(void *a0, int a1, int a2, int a3, int t0, int t1, int t2);
static int cutscene_effect_frame_in_range(float first, float last, float frame);
extern int cutscene_effect_build_depth_mask(Packet *packet, const void *position);
extern void cutscene_68_effects_early(float unused1);
extern void cutscene_1_effects_late(float frame, int mode);
extern void cutscene_2_effects_early(void);
extern void cutscene_3_effects_early(float frame);
extern void cutscene_4_effects_early(float frame);
extern void cutscene_7_effects_early(float frame);
extern void cutscene_12_effects_early(float);
extern void cutscene_13_effects_early(float);
extern void cutscene_14_effects_early(float frame);
extern void cutscene_27_effects_early(float);
extern void cutscene_31_effects_early(float frame);
extern void cutscene_35_effects_early(float f12);
extern void cutscene_36_effects_early(float);
extern void cutscene_37_effects_early(float frame);
extern void cutscene_39_effects_early(float frame);
extern void cutscene_43_effects_early(float frame);
extern void cutscene_44_effects_early(float f12);
extern void cutscene_47_effects_early(float);
extern void cutscene_48_effects_early(float);
extern void cutscene_49_effects_early(float);
extern void cutscene_50_effects_early(float);
extern void cutscene_52_effects_early(float frame);
extern void cutscene_62_effects_early(float);
extern void cutscene_66_effects_early(float frame);
extern void cutscene_42_effects_early(float frame);
extern void cutscene_70_effects_early(float);
extern void cutscene_72_effects_early(float frame);
extern void cutscene_74_hide_characters(float frame);
extern void cutscene_74_effects_early(float);
extern void cutscene_64_effects_early(float a0);
extern void cutscene_78_effects_early(float);
extern void cutscene_65_effects_early(float frame);
extern void cutscene_16_effects_early(float arg0);
extern void cutscene_19_effects_early(float arg0);
extern void cutscene_79_effects_early(float arg0);
extern void cutscene_80_effects_early(float f12);
extern void cutscene_81_effects_early(float);
extern void cutscene_82_effects_early(float);
extern void cutscene_2_effects_late(float f12);
extern void cutscene_38_effects_early(float arg0);
extern void cutscene_38_effects_late(float f12);
extern void cutscene_20_effects_late(int mode, float frame);
extern void cutscene_5_effects_early(float);
extern void cutscene_4_effects_late(float);
extern void cutscene_5_effects_late(float, int);
extern void cutscene_12_effects_late(int enabled, float frame);
extern void cutscene_35_effects_late(float arg0);
extern void cutscene_36_effects_late(float frame);
extern void cutscene_37_effects_late(float f);
extern void cutscene_40_effects_late(float frame);
extern void cutscene_41_effects_late(float frame);
extern void cutscene_62_effects_late(float);
extern void cutscene_70_effects_late(float arg0);
extern void cutscene_72_effects_late(float arg0);
extern void cutscene_74_effects_late(float arg0);
extern void room_d0_update_blur_alpha(void);
extern void room_f7_update_depth_blur(void);
extern void room_update_blur(int mode);
extern void room_effect_update(int, int, float);
extern float cutscene_blur_depth_distance;
extern float cutscene_blur_depth_distance;
extern char cutscene_1_blur_depth_point[];
extern float cutscene_1_blur_fade_start_frame;
extern float cutscene_1_blur_fade_end_frame;
extern unsigned char cutscene_2_alt_palette_strength;
extern float cutscene_38_blur_depth_distance;
extern float cutscene_20_afterimage_end_frame;
extern float cutscene_20_afterimage_fade_start_frame;
extern float cutscene_35_blur_depth_distance;
extern float cutscene_36_blur_depth_distance;
extern float cutscene_37_blur_depth_distance;
extern unsigned char cutscene_40_blur_alpha_ref;
extern unsigned char cutscene_40_blur_strength;
extern signed char cutscene_40_blur_spacing;
extern signed char cutscene_40_blur_count;
extern signed char cutscene_40_blur_dest_test;
extern float cutscene_41_blur_depth_distance;
extern float cutscene_62_first_focus_shift_frame;
extern float cutscene_62_second_focus_shift_frame;
extern float cutscene_62_blur_depth_distance;
extern float cutscene_70_blur_depth_distance;
extern float cutscene_72_blur_depth_distance;
extern float cutscene_74_blur_depth_distance;
extern float room_f7_blur_depth_distance;
extern unsigned char noise_first_layer_grain_is_enabled;
extern float cutscene_effect_state_alt;
extern int cutscene_effect_current_number;
extern int cutscene_effect_current_number;
extern unsigned short cutscene_effect_alpha_mask_is_used;
extern short cutscene_effect_alpha_mask_is_used_alt;
extern short cutscene_effect_particles_are_mirrored;
extern unsigned char cutscene_effect_default_noise_is_allowed;
extern char cutscene_effect_default_noise_is_allowed_alt;

void cutscene_3_effects_early(float frame)
{
    float level;
    if (frame < 301.0f) {
        level = math_remap(0.0f, 300.0f, 64.0f, 0.0f, frame);
        if (level < 0.0f)
            level = 0.0f;
        else if (level > 64.0f)
            level = 64.0f;
        cutscene_effect_set_blur(3, 8, (int)level, 0xff);
    } else {
        screen_filter_set_mode(0);
    }
}

void cutscene_16_effects_early(float arg0)
{
    int iVar1;

    iVar1 = cutscene_effect_frame_in_range(552.0f,100000.0f,arg0);
    if (iVar1 != 0) {
        screen_filter_set_mode(1);
        screen_filter_set_alpha_test(0);
        screen_filter_set_dest_alpha_test(0);
        screen_filter_set_afterimage_alpha(0x1e);
    }
}

void cutscene_19_effects_early(float arg0)
{
    int iVar1;

    iVar1 = cutscene_effect_frame_in_range(126.0f,183.0f,arg0);
    if (iVar1 != 0) {
        screen_filter_set_mode(1);
        screen_filter_set_alpha_test(0);
        screen_filter_set_dest_alpha_test(0);
        screen_filter_set_afterimage_alpha(0x1e);
    }
}

/* Provisional frame timeline and control callbacks. */
static int cutscene_effect_frame_in_range(float first, float last, float frame)
{
    if (first < frame && frame <= last) return 1;
    return 0;
}

void cutscene_2_effects_early(void)
{
    extern Row cutscene_effect_packet_buffer[];
    extern unsigned short cutscene_effect_packet_quadword_count;
    extern unsigned short cutscene_effect_clear_alpha(Row *);
    unsigned short step = cutscene_effect_clear_alpha(&cutscene_effect_packet_buffer[cutscene_effect_packet_quadword_count]);
    cutscene_effect_packet_quadword_count += step;
    cutscene_effect_alpha_mask_is_used = 1;
}

static inline int through(float end, float start, float frame)
{
    return cutscene_effect_frame_in_range(start, end, frame);
}

void cutscene_4_effects_early(float frame)
{
    extern Row cutscene_effect_packet_buffer[];
    extern unsigned short cutscene_effect_packet_quadword_count;
    extern unsigned short cutscene_effect_clear_alpha(Row *);
    unsigned short count = cutscene_effect_clear_alpha(&cutscene_effect_packet_buffer[cutscene_effect_packet_quadword_count]);
    cutscene_effect_alpha_mask_is_used = 1;
    cutscene_effect_packet_quadword_count += count;
    {
        float endFrame = 658.0f;
        if (cutscene_effect_frame_in_range(366.0f, endFrame, frame))
            cutscene_effect_set_blur(3, 12, 64, 127);
        else if (cutscene_effect_frame_in_range(1398.0f, 1459.0f, frame))
            cutscene_effect_set_blur(3, 12, 64, 127);
        else if (cutscene_effect_frame_in_range(1582.0f, 1672.0f, frame) != 0)
            cutscene_effect_set_blur(3, 13, 64, 127);
        else if (cutscene_effect_frame_in_range(1815.0f, 1897.0f, frame))
            cutscene_effect_set_blur(3, 12, 64, 127);
        else if (cutscene_effect_frame_in_range(3173.0f, 3277.0f, frame))
            cutscene_effect_set_blur(3, 6, 32, 127);
        else if (cutscene_effect_frame_in_range(3277.0f, 3403.0f, frame))
            cutscene_effect_set_blur(3, 8, 64, 127);
        else if (through(endFrame = 3624.0f, 3403.0f, frame))
            cutscene_effect_set_blur(2, 6, 40, 127);
        else if (cutscene_effect_frame_in_range(3624.0f, 1000000.0f, frame))
            cutscene_effect_set_blur(2, 4, 32, 127);
        else screen_filter_set_mode(0);
    }
}

void cutscene_7_effects_early(float frame)

{
    extern void cutscene_effect_blur_clear_alpha(int,int,unsigned,int);

if (cutscene_effect_frame_in_range(820.0f, 984.0f, frame)) {
    cutscene_effect_blur_clear_alpha(2,8,0x40,0x7f);
  } else { if (cutscene_effect_frame_in_range(984.0f, 99999.0f, frame)) {
      screen_filter_set_mode(0);
    }
  }
if (cutscene_effect_frame_in_range(-1.0f, 325.0f, frame)) {
    cutscene_effect_default_noise_is_allowed = 1;
  }
  return;
}

void cutscene_12_effects_early(float frame)

{

  
if (through(1540.0f, 1185.0f, frame)) {
    cutscene_effect_blur_clear_alpha(3,6,0x20,0x7f);
  } else {
    screen_filter_set_mode(0);
  }
  return;
}

void cutscene_13_effects_early(float frame)

{

  
if (through(312.0f, 163.0f, frame)) {
    cutscene_effect_blur_clear_alpha(2,6,0x20,0x7f);
  } else { if (cutscene_effect_frame_in_range(435.0f, 1000000.0f, frame)) {
      cutscene_effect_blur_clear_alpha(3,8,0x40,0x7f);
    } else {
      screen_filter_set_mode(0);
    }
  }
  return;
}

void cutscene_14_effects_early(float frame)
{
    float endpoint;
    if (!cutscene_effect_frame_in_range(-1.0f, 90.0f, frame)) {
    if (through(375.0f, endpoint = 217.0f, frame)) {
        cutscene_effect_blur_clear_alpha(2, 6, 0x30, 0x7f);
        return;
    }
    if (cutscene_effect_frame_in_range(890.0f, 1402.0f, frame)) {
        cutscene_effect_blur_clear_alpha(2, 4, 0x10, 0x7f);
    } else if (cutscene_effect_frame_in_range(1820.0f, 2420.0f, frame)) {
        cutscene_effect_blur_clear_alpha(2, 3, 10, 0x7f);
    } else if (through(endpoint = 2635.0f, 2420.0f, frame)) {
        cutscene_effect_blur_clear_alpha(2, 6, 0x30, 0x7f);
    } else if (through(3714.0f, endpoint = 3232.0f, frame))
        cutscene_effect_blur_clear_alpha(3, 8, 0x34, 0x7f);
    else
        screen_filter_set_mode(0);
    }
}

void cutscene_27_effects_early(float frame)

{

  
if (through(415.0f, 292.0f, frame)) {
    cutscene_effect_blur_clear_alpha(3,6,0x40,0x7f);
  } else { if (through(486.0f, 415.0f, frame)) {
      cutscene_effect_set_blur(2,6,0x20,0xff);
    } else {
      screen_filter_set_mode(0);
    }
  }
  return;
}

static inline float fade(float first, float from, float frame)
{
    return math_remap(first, 1650.0f, from, 48.0f, frame);
}

static inline int through_2d8f70(float last, float first, float frame)
{
    return cutscene_effect_frame_in_range(first, last, frame);
}

void cutscene_31_effects_early(float frame)
{
    float endpoint;
    lens_flare_disable(0);
    if (cutscene_effect_frame_in_range(1019.0f, 1170.0f, frame))
        cutscene_effect_blur_clear_alpha(3, 8, 64, 127);
    else if (cutscene_effect_frame_in_range(1170.0f, 1710.0f, frame) != 0) {
        float first, from;
        float level = fade(first = 1169.0f, from = 4.0f, frame);
        if (level < 0.0f) level = 0.0f;
        else if (level > 48.0f) level = 48.0f;
        cutscene_effect_blur_clear_alpha(3, 4, (int)level, 127);
    /* The reversed interval is present in the original. */
    } else if (through_2d8f70(endpoint = 2780.0f, 2815.0f, frame))
        cutscene_effect_blur_clear_alpha(2, 6, 48, 127);
    else if (cutscene_effect_frame_in_range(3500.0f, 3653.0f, frame))
        cutscene_effect_blur_clear_alpha(3, 4, 48, 127);
    else if (through_2d8f70(endpoint = 4134.0f, 3913.0f, frame))
        cutscene_effect_blur_clear_alpha(2, 4, 10, 127);
    else if (cutscene_effect_frame_in_range(4134.0f, 4255.0f, frame))
        cutscene_effect_blur_clear_alpha(2, 4, 32, 127);
    else if (cutscene_effect_frame_in_range(4255.0f, 100000.0f, frame))
        cutscene_effect_blur_clear_alpha(3, 4, 48, 127);
    else screen_filter_set_mode(0);
}

static inline int frameWindow(float end,float start,float frame)
{
    return cutscene_effect_frame_in_range(start,end,frame);
}

void cutscene_35_effects_early(float f12) {
    float start,end;
    if (frameWindow(end=770.0f,669.0f,f12)) {
        cutscene_effect_blur_clear_alpha(3, 8, 0x40, 0x7f);
        return;
    }
    if (cutscene_effect_frame_in_range(start=920.0f, end=1064.0f, f12)) {
        cutscene_effect_blur_clear_alpha(3, 6, 0x30, 0x7f);
        return;
    }
    if (frameWindow(end=1240.0f,1064.0f,f12)) {
        return;
    }
    if (cutscene_effect_frame_in_range(end, 1321.0f, f12)) {
        cutscene_effect_blur_clear_alpha(3, 8, 0x40, 0x7f);
    } else if (!cutscene_effect_frame_in_range(start=2785.0f, 2835.0f, f12)) {
        screen_filter_set_mode(0);
    }
}

/* The small fade helpers named after an address are inferred. Only the order in which the
   constants are loaded shows them; their names and parameter order are provisional. */
static inline float fade_d9300_23(float frame, float end, float from, float start, float to)
{
    return math_remap_clamped(start, end, from, to, frame);
}

void cutscene_36_effects_early(float frame)
{
    float endpoint, limit;
    extern int screen_brightness_unscale_value(int);
    int flag = 0;
    float value;
    screen_filter_set_dest_alpha_test(0);
    screen_filter_set_alpha_test(0);
    if (cutscene_effect_frame_in_range(753.0f, 870.0f, frame)) {
        cutscene_effect_blur_clear_alpha(2, 4, 16, 127);
    } else if (through(limit = 1975.0f, 1835.0f, frame)) {
        cutscene_effect_blur_clear_alpha(2, 6, 48, 127);
    } else if (cutscene_effect_frame_in_range(1975.0f, 2148.0f, frame)) {
        cutscene_effect_blur_clear_alpha(3, 4, 48, 127);
    } else if (cutscene_effect_frame_in_range(2148.0f, 2180.0f, frame)) {
        value = fade_d9300_23(frame, 2180.0f, 80.0f, 2168.0f, 0.0f);
        cutscene_effect_blur_clear_alpha(3, 6, 48, 127);
        screen_filter_set_afterimage_alpha((int)value);
    } else if (cutscene_effect_frame_in_range(endpoint = 2180.0f, 2269.0f, frame)) {
        flag = 1;
        screen_filter_set_afterimage_alpha(screen_brightness_unscale_value(80));
        screen_filter_set_mode(1);
    } else if (cutscene_effect_frame_in_range(2228.0f, 2398.0f, frame)) {
        screen_filter_set_mode(0);
        flag = 1;
    } else if (through(limit = 2476.0f, endpoint = 2398.0f, frame)) {
        flag = 0;
    } else if (cutscene_effect_frame_in_range(limit, endpoint = 2632.0f, frame)) {
        flag = 1;
        cutscene_effect_blur_clear_alpha(2, 6, 32, 127);
    } else {
        screen_filter_set_mode(0);
        if (frame >= 2633.0f) flag = 1;
    }
    if (cutscene_effect_frame_in_range(2175.0f, 2180.0f, frame)) {
        screen_filter_set_afterimage_alpha(0);
    } else if (cutscene_effect_frame_in_range(2228.0f, 2398.0f, frame)) {
        value = math_remap_clamped(2390.0f, 2398.0f, 80.0f, 48.0f, frame);
        screen_filter_set_afterimage_alpha(screen_brightness_unscale_value((int)value));
        screen_filter_set_mode(1);
    }
    character_visibility_hide_kind(0x211, flag);
}

void cutscene_2_effects_late(float f12) {
    extern void screen_tile_get_blend(S2dc360 *);
    extern void screen_tile_set_blend(S2dc360 *);
    unsigned char sp30[16] __attribute__((aligned(16)));
    char sp40[16];
    S2dc360 *config;
    float end, limit;

    screen_filter_set_mode(0);
    screen_filter_set_point_sampling(0);
    if (through(210.0f, limit = 150.0f, f12) != 0) {
        screen_filter_set_mode(7);
        screen_filter_set_afterimage_alpha(0x23);
        return;
    }
    if (through(end = 268.0f, 210.0f, f12) != 0) {
        screen_filter_set_mode(0);
        return;
    }
    if (through(end = 404.0f, 371.0f, f12) != 0) {
        screen_filter_set_mode(7);
        screen_filter_set_afterimage_alpha(0x23);
    } else if (cutscene_effect_frame_in_range(end, limit = 10000.0f, f12) != 0) {
        screen_tile_get_blend((S2dc360 *)sp30);
        screen_tile_get_color(sp40);
        noise_grain_start();
        screen_tile_enable_grain();
        config = (S2dc360 *)sp30;
        config->f04 = 0xdc;
        screen_tile_set_blend(config);
        if (448.0f <= f12) {
            if (math_random_int() & 0x1000) {
                config->f04 = 0xdc;
            } else {
                screen_tile_request_alt_palette(1);
                config->f04 = cutscene_2_alt_palette_strength;
            }
            screen_tile_set_blend((S2dc360 *)sp30);
        }
    }
}

int cutscene_effect_clear_alpha(Tag *p)
{
    unsigned count, address;
    p[0].word[0] = 0x10000005;
    p[0].word[1] = 0;
    p[0].word[2] = 0;
    p[0].word[3] = 0x50000005;
    p[1].word[3] = 0;
    p[1].word[2] = 14;
    p[1].word[1] = 0x10000000;
    p[1].word[0] = 0x8004;
    p[2].half[1] = 0x4e;
    p[2].half[0] = (long long)gs_display_get_zbuf_page() | 0x13a000000ULL;
    p[3].half[1] = 0x47;
    p[3].half[0] = 0x38002;
    p[4] = *gs_display_get_frame_reg_alpha();
    p[5].half[1] = 0;
    p[5].half[0] = 0x106;
    address = (unsigned)screen_grid_get_gray_7f_list((unsigned char *)&count);
    p[6].word[0] = count | 0x30000000;
    p[6].word[1] = address & 0x7fffffff;
    p[6].word[2] = 0;
    p[6].word[3] = 0;
    p[6].word[3] = count | 0x50000000;
    p[7].word[0] = 0x10000003;
    p[7].word[1] = 0;
    p[7].word[2] = 0;
    p[7].word[3] = 0x50000003;
    p[8].word[3] = 0;
    p[8].word[2] = 14;
    p[8].word[1] = 0x10000000;
    p[8].word[0] = 0x8002;
    p[9] = *gs_display_get_full_frame_reg();
    p[10].half[1] = 0x4e;
    p[10].half[0] = (long long)gs_display_get_zbuf_page() | 0x3a000000;
    p[11].word[0] = 0x70000000;
    p[11].word[1] = 0;
    p[11].half[1] = 0;
    dma_server_queue_packet(1, (void *)((unsigned)p));
    return 12;
}

void cutscene_effect_set_blur(int arg0,int arg1,int arg2,int arg3)
{
    screen_filter_set_mode(4);
    screen_filter_set_blur_count(arg0);
    screen_filter_set_blur_spacing(arg1);
    screen_filter_set_blur_strength(arg2);
    screen_filter_set_blur_test_mode(2);
    screen_filter_set_blur_alpha_ref(arg3);
    screen_filter_set_blur_dest_test(1);
    screen_filter_set_blur_dest_mode(0);
}

void cutscene_effect_blur_clear_alpha(int a0, int a1, int a2, int a3) {
    extern Item cutscene_effect_packet_buffer[];
    extern unsigned short cutscene_effect_packet_quadword_count;
    cutscene_effect_packet_quadword_count += cutscene_effect_clear_alpha((Tag *)&cutscene_effect_packet_buffer[cutscene_effect_packet_quadword_count]);
    cutscene_effect_alpha_mask_is_used = 1;
    cutscene_effect_set_blur(a0, a1, a2, a3);
}

void cutscene_effect_set_depth_blur(int arg0,int arg1,int arg2,int arg3,
                                  int arg4,int arg5)
{
    screen_filter_set_mode(6);
    screen_filter_set_blur_count(arg0);
    screen_filter_set_blur_spacing(arg1);
    screen_filter_set_blur_strength(arg2);
    screen_filter_set_blur_alpha_ref(arg3);
    screen_filter_set_blur_dest_test(arg4);
    screen_filter_set_blur_dest_mode(arg5);
}

void cutscene_effect_blur_near(char *a0, int a1, int a2, int a3, int t0, int t1, int t2) {
    extern Item cutscene_effect_packet_buffer[];
    extern unsigned short cutscene_effect_packet_quadword_count;
    Item *p = &cutscene_effect_packet_buffer[cutscene_effect_packet_quadword_count];
    int n = cutscene_effect_build_depth_mask((Packet *)p, (void *)a0);
    dma_server_queue_packet(1, p);
    cutscene_effect_packet_quadword_count += (unsigned short)n;
    cutscene_effect_set_depth_blur(a1, a2, a3, t0, t1, t2);
    screen_filter_set_blur_test_mode(2);
}

void cutscene_effect_blur_far(void *a0, int a1, int a2, int a3, int t0, int t1, int t2) {
    extern Item cutscene_effect_packet_buffer[];
    extern unsigned short cutscene_effect_packet_quadword_count;
    Item *p = &cutscene_effect_packet_buffer[cutscene_effect_packet_quadword_count];
    int n = cutscene_effect_build_depth_mask((Packet *)p, a0);
    dma_server_queue_packet(1, p);
    cutscene_effect_packet_quadword_count += (unsigned short)n;
    cutscene_effect_set_depth_blur(a1, a2, a3, t0, t1, t2);
    screen_filter_set_blur_test_mode(1);
}

/* Signature and global addresses provisional. */  unsigned short cutscene_effect_uses_alpha_mask(void) { return *(unsigned short *)0x1f69708; }

/* Signature and global addresses provisional. */  int cutscene_effect_get_scene(void) { return *(int *)0x1f69704; }

/* Signature and global addresses provisional. */  float cutscene_effect_get_frame(void) { return *(float *)0x1f69700; }

void cutscene_effect_init(void)
{
    extern unsigned char cutscene_effect_state[];
    memset(cutscene_effect_state, 0, 16);
}

int cutscene_effect_allows_default_noise(void) { if (global_flag_is_set(5)) return cutscene_effect_default_noise_is_allowed; return 1; }

void cutscene_effect_update(void) {
    extern short cutscene_effect_packet_quadword_count;
    int scene = cutscene_get_id();
    float frame = cutscene_get_frame();

    if (frame == 0.0f) {
        frame = cutscene_stream_get_frame();
    }
    cutscene_effect_state_alt = frame;
    cutscene_effect_packet_quadword_count = 0;
    cutscene_effect_alpha_mask_is_used_alt = 0;
    cutscene_effect_default_noise_is_allowed_alt = 0;

    if (scene != cutscene_effect_current_number) {
        if (scene == 0) {
            screen_filter_set_mode(0);
            character_visibility_hide_kind(0x100, 1);
            lens_flare_enable(0);
            screen_filter_set_point_sampling(0);
        } else if (cutscene_effect_current_number != 0) {
            screen_filter_set_mode(0);
        }
        if (cutscene_effect_current_number == 0x29) {
            room_draw_disable_layers();
            texture_layer_disable_all();
            noise_layer_disable_all();
            screen_tile_disable_noise();
            screen_tile_set_strength(0);
        }
        if (scene == 3) {
            screen_tile_reset_blend_color();
            screen_tile_disable_grain();
        }
    }
    room_effect_update(scene, cutscene_effect_current_number, 1.0f + cutscene_effect_state_alt);
    cutscene_effect_current_number = scene;
}

void cutscene_effect_run_early(void)
{
    extern Record cutscene_effect_packet_buffer[];
    extern float cutscene_effect_state;
    extern short cutscene_effect_packet_quadword_count;
    extern void cutscene_2_effects_early(float);
    extern void cutscene_68_effects_early(float unused1);
    Record *start = cutscene_effect_packet_buffer;
    switch (cutscene_effect_current_number) {
    case 2:
        cutscene_2_effects_early(1.0f + cutscene_effect_state);
        break;
    case 3:
        cutscene_3_effects_early(1.0f + cutscene_effect_state);
        break;
    case 4:
        cutscene_4_effects_early(1.0f + cutscene_effect_state);
        break;
    case 5:
        cutscene_5_effects_early(1.0f + cutscene_effect_state);
        break;
    case 7:
        cutscene_7_effects_early(1.0f + cutscene_effect_state);
        break;
    case 12:
        cutscene_12_effects_early(1.0f + cutscene_effect_state);
        break;
    case 13:
        cutscene_13_effects_early(1.0f + cutscene_effect_state);
        break;
    case 14:
        cutscene_14_effects_early(1.0f + cutscene_effect_state);
        break;
    case 27:
        cutscene_27_effects_early(1.0f + cutscene_effect_state);
        break;
    case 31:
        cutscene_31_effects_early(1.0f + cutscene_effect_state);
        break;
    case 35:
        cutscene_35_effects_early(1.0f + cutscene_effect_state);
        break;
    case 36:
        cutscene_36_effects_early(1.0f + cutscene_effect_state);
        break;
    case 37:
        cutscene_37_effects_early(1.0f + cutscene_effect_state);
        break;
    case 38:
        cutscene_38_effects_early(1.0f + cutscene_effect_state);
        break;
    case 39:
        cutscene_39_effects_early(1.0f + cutscene_effect_state);
        break;
    case 43:
        cutscene_43_effects_early(1.0f + cutscene_effect_state);
        break;
    case 44:
        cutscene_44_effects_early(1.0f + cutscene_effect_state);
        break;
    case 47:
        cutscene_47_effects_early(1.0f + cutscene_effect_state);
        break;
    case 48:
        cutscene_48_effects_early(1.0f + cutscene_effect_state);
        break;
    case 49:
        cutscene_49_effects_early(1.0f + cutscene_effect_state);
        break;
    case 50:
        cutscene_50_effects_early(1.0f + cutscene_effect_state);
        break;
    case 52:
        cutscene_52_effects_early(1.0f + cutscene_effect_state);
        break;
    case 62:
        cutscene_62_effects_early(1.0f + cutscene_effect_state);
        break;
    case 66:
        cutscene_66_effects_early(1.0f + cutscene_effect_state);
        break;
    case 68:
        cutscene_68_effects_early(1.0f + cutscene_effect_state);
        break;
    case 70:
        cutscene_70_effects_early(1.0f + cutscene_effect_state);
        break;
    case 72:
        cutscene_72_effects_early(1.0f + cutscene_effect_state);
        break;
    case 74:
        cutscene_74_hide_characters(1.0f + cutscene_effect_state);
        cutscene_74_effects_early(1.0f + cutscene_effect_state);
        break;
    case 78:
        cutscene_78_effects_early(1.0f + cutscene_effect_state);
        break;
    case 16:
        cutscene_16_effects_early(1.0f + cutscene_effect_state);
        break;
    case 19:
        cutscene_19_effects_early(1.0f + cutscene_effect_state);
        break;
    case 42:
        cutscene_42_effects_early(1.0f + cutscene_effect_state);
        break;
    case 64:
        cutscene_64_effects_early(1.0f + cutscene_effect_state);
        break;
    case 65:
        cutscene_65_effects_early(1.0f + cutscene_effect_state);
        break;
    case 79:
        cutscene_79_effects_early(1.0f + cutscene_effect_state);
        break;
    case 80:
        cutscene_80_effects_early(1.0f + cutscene_effect_state);
        break;
    case 81:
        cutscene_81_effects_early(1.0f + cutscene_effect_state);
        break;
    case 82:
        cutscene_82_effects_early(1.0f + cutscene_effect_state);
        break;
    }
    cutscene_effect_packet_quadword_count = start - cutscene_effect_packet_buffer;
}

int cutscene_effect_build_depth_mask(Packet *packet, const void *position)
{
    extern const __int128 *gs_display_get_frame_reg_alpha(void);
    extern const __int128 *gs_display_get_full_frame_reg(void);
    MatrixView matrix;
    Projection projection;
    volatile int *depth;
    unsigned int count;
    const void *start;

    scene_get_screen_matrix(&matrix);
    sceVu0RotTransPers(&projection, &matrix, position, 1);
    depth = &projection.word[2];
    screen_filter_set_blur_depth(*depth);
    packet->words[0x00/4] = 0x10000006;
    packet->words[0x04/4] = 0;
    packet->words[0x08/4] = 0;
    packet->words[0x0c/4] = 0x50000006;
    packet->words[0x1c/4] = 0;
    packet->words[0x18/4] = 0xe;
    packet->words[0x14/4] = 0x10000000;
    packet->words[0x10/4] = 0x8005;
    packet->quadwords[0x20/16] = *gs_display_get_frame_reg_alpha();
    packet->pairs[0x38/8] = 0x47;
    packet->pairs[0x30/8] = 0x38002;
    packet->pairs[0x48/8] = 0x4e;
    packet->pairs[0x40/8] = 0x13a0001c0ULL;
    packet->pairs[0x58/8] = 0x4a;
    packet->pairs[0x50/8] = 0;
    packet->pairs[0x68/8] = 0;
    packet->pairs[0x60/8] = 0x106;
    start = screen_grid_get_gray_7f_list((unsigned char *)&count);
    packet->words[0x70/4] = count | 0x30000000;
    packet->words[0x74/4] = (unsigned int)start & 0x7fffffff;
    packet->words[0x78/4] = 0;
    packet->words[0x7c/4] = 0;
    packet->words[0x7c/4] = count | 0x50000000;
    packet->words[0x80/4] = 0x10000007;
    packet->words[0x84/4] = 0;
    packet->words[0x88/4] = 0;
    packet->words[0x8c/4] = 0x50000007;
    packet->pairs[0x90/8] = 0x6003400000008001ULL;
    packet->pairs[0x98/8] = 0xee551e;
    packet->pairs[0xa8/8] = 0x47;
    packet->pairs[0xa0/8] = 0x58002;
    packet->words[0xb0/4] = 0x80;
    packet->words[0xb4/4] = 0x80;
    packet->words[0xb8/4] = 0x80;
    packet->words[0xbc/4] = 0xff;
    packet->pairs[0xc0/8] = 0x700000007000ULL;
    packet->pairs[0xc8/8] = *depth;
    packet->pairs[0xd0/8] = 0x900000009000ULL;
    packet->pairs[0xd8/8] = *depth;
    packet->pairs[0xe8/8] = 0x4e;
    packet->pairs[0xe0/8] = 0x3a0001c0;
    packet->quadwords[0xf0/16] = *gs_display_get_full_frame_reg();
    packet->words[0x100/4] = 0x70000000;
    packet->words[0x104/4] = 0;
    packet->pairs[0x108/8] = 0;
    return 0x11;
}

void cutscene_68_effects_early(float unused1)
{
    lens_flare_disable(0);
}

static inline int inRange(float last, float first, float frame)
{
    return cutscene_effect_frame_in_range(first, last, frame);
}

void cutscene_1_effects_late(float frame, int mode)
{
    extern unsigned short cutscene_effect_packet_quadword_count;
    extern char cutscene_effect_packet_buffer[];
    extern int cutscene_effect_build_depth_mask(char *, char *);
    char *packet = cutscene_effect_packet_buffer + (cutscene_effect_packet_quadword_count << 4);
    if (inRange(343.0f, -100.0f, frame)) {
        float start;
        screen_filter_set_mode(4);
        screen_filter_set_blur_count(2);
        screen_filter_set_blur_spacing(10);
        screen_filter_set_blur_test_mode(0);
        start = cutscene_1_blur_fade_start_frame;
        if (!(frame < 1.0f + start)) {
            float end = cutscene_1_blur_fade_end_frame;
            float delta = frame - start;
            int high, low, volume;
            low = 0;
            high = 64;
            volume = sh3_fpu_to_int(64.0f + (-64.0f * delta) / (end - start));
            screen_filter_set_blur_strength(sh3_int_clamp(volume, low, high));
        } else {
            screen_filter_set_blur_strength(64);
        }
        return;
    }
    if (inRange(588.0f, 343.0f, frame)) {
        int count = cutscene_effect_build_depth_mask(packet, cutscene_1_blur_depth_point);
        dma_server_queue_packet(1, packet);
        cutscene_effect_packet_quadword_count += (unsigned short)count;
        screen_filter_set_mode(6);
        screen_filter_set_blur_count(3);
        screen_filter_set_blur_spacing(12);
        screen_filter_set_blur_strength(64);
        screen_filter_set_blur_test_mode(2);
        screen_filter_set_blur_alpha_ref(0xfe);
        screen_filter_set_blur_dest_test(0);
        screen_filter_set_blur_dest_mode(0);
        return;
    }
    if (inRange(1048.0f, 588.0f, frame)) {
        int count = cutscene_effect_build_depth_mask(packet, cutscene_1_blur_depth_point);
        dma_server_queue_packet(1, packet);
        cutscene_effect_packet_quadword_count += (unsigned short)count;
        screen_filter_set_mode(6);
        screen_filter_set_blur_count(3);
        screen_filter_set_blur_spacing(10);
        screen_filter_set_blur_strength(64);
        screen_filter_set_blur_test_mode(0);
        screen_filter_set_blur_dest_test(1);
        screen_filter_set_blur_dest_mode(1);
        return;
    }
    if (inRange(100000.0f, 1180.0f, frame))
        cutscene_effect_default_noise_is_allowed = 1;
    if (mode == 6)
        screen_filter_set_mode(0);
}

void cutscene_37_effects_early(float frame)
{
    float endpoint;
    if (through(endpoint = 238.0f, -100.0f, frame))
        return;
    if (cutscene_effect_frame_in_range(499.0f, endpoint = 819.0f, frame))
        cutscene_effect_blur_clear_alpha(2, 6, 0x30, 0x7f);
    else if (cutscene_effect_frame_in_range(819.0f, 925.0f, frame))
        cutscene_effect_blur_clear_alpha(2, 8, 0x40, 0x7f);
    else
        screen_filter_set_mode(0);
}

static inline int inWindow(float last, float first, float frame)
{
    return cutscene_effect_frame_in_range(first, last, frame);
}

void cutscene_39_effects_early(float frame)
{
    float endpoint;
    if (inWindow(endpoint = 330.0f, 265.0f, frame))
        cutscene_effect_blur_clear_alpha(2, 6, 0x20, 0x7f);
    else
        screen_filter_set_mode(0);
}

static inline int through_2d9780(float end, float start, float frame)
{
    return cutscene_effect_frame_in_range(start, end, frame);
}

void cutscene_43_effects_early(float frame)
{
    float endpoint;
    if (through_2d9780(endpoint = 3340.0f, 2981.0f, frame))
        cutscene_effect_blur_clear_alpha(2, 6, 0x20, 0x7f);
    else
        screen_filter_set_mode(0);
}

static inline float fade_2d97f0(float start, float to, float from, float end, float frame)
{
    return math_remap(start, end, from, to, frame);
}

void cutscene_44_effects_early(float f12) {
    float endpoint;
    if (through(endpoint = 1907.0f, 1000.0f, f12)) {
        cutscene_effect_blur_clear_alpha(2, 6, 0x30, 0x7f);
        goto interpolate;
    }
    if (cutscene_effect_frame_in_range(1907.0f, 2000.0f, f12)) {
        cutscene_effect_blur_clear_alpha(2, 6, 0x20, 0x7f);
        goto interpolate;
    }
    if (through(endpoint = 3136.0f, 2850.0f, f12)) {
        cutscene_effect_blur_clear_alpha(2, 8, 0x40, 0x7f);
    } else {
        screen_filter_set_mode(0);
    }
interpolate:
    if (cutscene_effect_frame_in_range(235.0f, 350.0f, f12)) {
        float v, from, to;
        if (f12 <= 300.0f) {
            v = math_remap(250.0f, 300.0f, 0.0f, 0.05f, f12);
        } else {
            v = fade_2d97f0(301.0f, to = 1.0f, from = 0.05f, 351.0f, f12);
        }
        if (v < 0.0f) {
            v = 0.0f;
        } else if (v > 1.0f) {
            v = 1.0f;
        }
        lens_flare_set_intensity_scale(v);
    }
}

void cutscene_47_effects_early(float frame)
{
    extern const Vec4 cutscene_47_light_tint_low, cutscene_47_light_tint_normal, cutscene_47_light_tint_lowest, cutscene_47_light_tint_high;
    extern int light_get_point_pointers_character(Vec4 **);
    Vec4 *actors[4], *actor;
    int count, i;

    if (through(972, 572, frame))
        cutscene_effect_blur_clear_alpha(2, 4, 28, 127);
    else
        screen_filter_set_mode(0);

    count = light_get_point_pointers_character(actors);
    if (cutscene_effect_frame_in_range(-30.0f, 444.0f, frame)) {
        for (i = 0; i < count; ++i) {
            actor = actors[i];
            sh3_xyzscale_axes(actor, &cutscene_47_light_tint_low, actor);
        }
    } else if (cutscene_effect_frame_in_range(444.0f, 972.0f, frame)) {
        for (i = 0; i < count; ++i) {
            actor = actors[i];
            sh3_xyzscale_axes(actor, &cutscene_47_light_tint_high, actor);
        }
    } else if (cutscene_effect_frame_in_range(972.0f, 1101.0f, frame)) {
        for (i = 0; i < count; ++i) {
            actor = actors[i];
            sh3_xyzscale_axes(actor, &cutscene_47_light_tint_normal, actor);
        }
    } else if (cutscene_effect_frame_in_range(1101.0f, 1240.0f, frame)) {
        for (i = 0; i < count; ++i) {
            actor = actors[i];
            sh3_xyzscale_axes(actor, &cutscene_47_light_tint_lowest, actor);
        }
    } else {
        for (i = 0; i < count; ++i) {
            actor = actors[i];
            sh3_xyzscale_axes(actor, &cutscene_47_light_tint_normal, actor);
        }
    }
}

void cutscene_48_effects_early(float frame)
{
    if (cutscene_effect_frame_in_range(1032.0f, 1500.0f, frame)) {
        cutscene_effect_blur_clear_alpha(2, 6, 48, 127);
        return;
    }
    if (cutscene_effect_frame_in_range(1500.0f, 1685.0f, frame)) {
        cutscene_effect_blur_clear_alpha(2, 6, 48, 127);
        return;
    }
    screen_filter_set_mode(0);
}

void cutscene_49_effects_early(float frame)
{
    if (cutscene_effect_frame_in_range(190.0f, 266.0f, frame)) {
        cutscene_effect_blur_clear_alpha(2, 6, 64, 127);
        return;
    }
    if (cutscene_effect_frame_in_range(1220.0f, 2085.0f, frame)) {
        cutscene_effect_blur_clear_alpha(2, 6, 64, 127);
        return;
    }
    screen_filter_set_mode(0);
}

static inline float fade_d9d40_27(float end, float to, float from, float start, float frame)
{
    return math_remap_clamped(start, end, from, to, frame);
}

static inline float fade_d9d40_43(float from, float start, float frame)
{
    return math_remap_clamped(start, 720.0f, from, 64.0f, frame);
}

static inline float fade_d9d40_33(float frame, float to, float from, float start, float end)
{
    return math_remap_clamped(start, end, from, to, frame);
}

void cutscene_50_effects_early(float frame)
{
    float endpoint, limit;
    extern float math_random_float(void);
    extern void screen_fade_set_override(int, float);
    float chance, roll;
    unsigned power,level;
    if(cutscene_effect_frame_in_range(limit = 440.0f, 727.0f, frame)) {
        chance=fade_d9d40_27(720.0f, 0.9f, 0.0f, endpoint = 440.0f, frame);
        if(math_random_float()<chance) {
            power=12.0f+70.0f*(chance*math_random_float());
            level=fade_d9d40_43(16.0f, 440.0f, frame);
            screen_filter_set_blur(3,power,level,0,0,0,0);
        } else screen_filter_set_mode(0);
        roll=math_random_float();
        if(roll<math_remap_clamped(440.0f, 720.0f, endpoint = 0.0f, limit = 0.25f, frame))
            screen_fade_set_override(5,0.05f+0.3f*math_random_float());
    } else if(cutscene_effect_frame_in_range(endpoint = 727.0f, 940.0f, frame)) {
        chance=math_remap_clamped(727, 900.0f, 0.9f, 0.0f, frame);
        if(math_random_float()<chance) {
            power=12.0f+70.0f*(chance*math_random_float());
            level=fade_d9d40_33(frame, 16.0f, 64.0f, 727.0f, 900.0f);
            screen_filter_set_blur(3,power,level,0,0,0,0);
        } else screen_filter_set_mode(0);
        roll=math_random_float();
        if(roll<math_remap_clamped(endpoint = 727.0f, 900.0f, 0.25f, 0.0f, frame))
            screen_fade_set_override(5,0.05f+0.3f*math_random_float());
    }
}

void cutscene_52_effects_early(float frame)

{

if (cutscene_effect_frame_in_range(3231.0f, 3431.0f, frame)) {
    cutscene_effect_blur_clear_alpha(2,6,0x40,0x7f);
  } else {
    screen_filter_set_mode(0);
  }
  return;
}

void cutscene_62_effects_early(float frame)
{
    lens_flare_enable(0);
    character_visibility_hide_kind(256, 1);
    if (cutscene_effect_frame_in_range(396.0f, 710.0f, frame))
        cutscene_effect_blur_clear_alpha(3, 12, 64, 127);
    else if (cutscene_effect_frame_in_range(2110.0f, 2290.0f, frame))
        cutscene_effect_blur_clear_alpha(2, 6, 64, 127);
    else if (cutscene_effect_frame_in_range(2295.0f, 2799.0f, frame)) {
        lens_flare_disable(0);
        screen_filter_set_mode(0);
    } else if (cutscene_effect_frame_in_range(2948.0f, 3185.0f, frame)) {
        cutscene_effect_blur_clear_alpha(2, 6, 32, 127);
        character_visibility_hide_kind(256, 0);
    } else if (cutscene_effect_frame_in_range(3187.0f, 3189.0f, frame))
        screen_filter_set_mode(0);
    else if (cutscene_effect_frame_in_range(3660.0f, 4499.0f, frame)) {
        lens_flare_disable(0);
        cutscene_effect_blur_clear_alpha(2, 6, 32, 127);
    } else if (cutscene_effect_frame_in_range(4499.0f, 4668.0f, frame))
        cutscene_effect_blur_clear_alpha(2, 6, 64, 127);
    else screen_filter_set_mode(0);
    if (cutscene_effect_frame_in_range(6870.0f, 6910.0f, frame)) lens_flare_disable(0);
}

void cutscene_66_effects_early(float frame)

{

  if (frame < 244.0f) {
    screen_filter_set_mode(0);
  }
  else { if (cutscene_effect_frame_in_range(4293.0f, 4683.0f, frame)) {
      cutscene_effect_blur_clear_alpha(2,8,0x40,0x7f);
    } else {
      screen_filter_set_mode(0);
    }
  }
  return;
}

void cutscene_42_effects_early(float frame)

{
  if (!(frame < 221.0f)) {
    cutscene_effect_blur_clear_alpha(2,6,0x40,0x7f);
  }
  else {
    screen_filter_set_mode(0);
  }
  return;
}

void cutscene_70_effects_early(float frame)
{
    float endpoint, limit;
    if (cutscene_effect_frame_in_range(-1.0f, limit = 180.0f, frame)) return;
    if (through(endpoint = 1260.0f, 977.0f, frame) != 0)
        cutscene_effect_blur_clear_alpha(2, 6, 32, 127);
    else if (cutscene_effect_frame_in_range(2910.0f, 4130.0f, frame))
        cutscene_effect_blur_clear_alpha(2, 4, 20, 127);
    else if (through(5200.0f, 4594.0f, frame))
        cutscene_effect_blur_clear_alpha(2, 8, 64, 127);
    else if (cutscene_effect_frame_in_range(5200.0f, 5285.0f, frame))
        cutscene_effect_blur_clear_alpha(2, 4, 20, 127);
    else if (cutscene_effect_frame_in_range(5285.0f, 5900.0f, frame))
        cutscene_effect_blur_clear_alpha(2, 8, 64, 127);
    else if (cutscene_effect_frame_in_range(6224.0f, 6353.0f, frame))
        cutscene_effect_blur_clear_alpha(2, 6, 32, 127);
    else if (cutscene_effect_frame_in_range(6353.0f, 6430.0f, frame))
        cutscene_effect_blur_clear_alpha(3, 12, 64, 127);
    else if (cutscene_effect_frame_in_range(6430.0f, 10000000.0f, frame))
        cutscene_effect_blur_clear_alpha(2, 6, 48, 127);
    else screen_filter_set_mode(0);
}

void cutscene_72_effects_early(float frame)
{
    if (frame < 371.00000000f)
        return;
    if (630.49902344f <= frame && frame < 1070.49902344f)
        cutscene_effect_blur_clear_alpha(2, 2, 8, 127);
    else if (2380.49902344f <= frame && frame < 3189.49902344f)
        screen_filter_set_mode(0);
    else if (3360.49902344f <= frame && frame < 3420.49902344f)
        screen_filter_set_mode(0);
    else if (3420.49902344f <= frame && frame < 3690.49902344f)
        cutscene_effect_blur_clear_alpha(2, 4, 16, 127);
    else if (4600.49902344f <= frame && frame < 5660.49902344f)
        screen_filter_set_mode(0);
    else if (6655.49902344f <= frame && frame < 7000.49902344f)
        cutscene_effect_blur_clear_alpha(2, 4, 16, 127);
    else if (7407.49902344f <= frame && frame < 8470.49902344f)
        cutscene_effect_blur_clear_alpha(2, 4, 16, 127);
    else if (8470.49902344f <= frame && frame < 8560.49902344f)
        cutscene_effect_blur_clear_alpha(2, 6, 48, 127);
    else if (8560.49902344f <= frame && frame < 9112.49902344f)
        screen_filter_set_mode(0);
    else if (9317.49902344f <= frame && frame < 9480.49902344f)
        screen_filter_set_mode(0);
    else if (9480.49902344f <= frame && frame < 10100.49902344f)
        cutscene_effect_blur_clear_alpha(2, 4, 32, 127);
    else if (10225.49902344f <= frame && frame < 10405.49902344f)
        screen_filter_set_mode(0);
    else if (11080.49902344f <= frame && frame < 12290.49902344f)
        screen_filter_set_mode(0);
    else
        cutscene_effect_blur_clear_alpha(2, 6, 32, 127);
}

void cutscene_74_hide_characters(float frame)
{
    float limit;

    character_visibility_hide_kind(0x100,1);
    character_visibility_hide_kind(0x102,1);
    character_visibility_hide_kind(0x103,1);
    character_visibility_hide_kind(0x1033,1);
    if (cutscene_effect_frame_in_range(0.0f, 4893.0f, frame)) character_visibility_hide_kind(0x101f,0);
    if (cutscene_effect_frame_in_range(-100.0f, 1018.0f, frame)) {
        character_visibility_hide_kind(0x103,0);
        character_visibility_hide_kind(0x1033,0);
    } else if (cutscene_effect_frame_in_range(1435.0f, 4159.0f, frame)) {
        character_visibility_hide_kind(0x103,0);
        character_visibility_hide_kind(0x1033,0);
        if (cutscene_effect_frame_in_range(3850.0f, 4039.0f, frame)) character_visibility_hide_kind(0x100,0);
        else if (cutscene_effect_frame_in_range(4039.0f, 1000000.0f, frame)) character_visibility_hide_kind(0x102,0);
    } else if (cutscene_effect_frame_in_range(limit = 4259.0f, 4350.0f, frame)) {
        character_visibility_hide_kind(0x103,0);
        character_visibility_hide_kind(0x1033,0);
    } else if (cutscene_effect_frame_in_range(4350.0f, 4582.0f, frame)) {
        character_visibility_hide_kind(0x1033,0);
        character_visibility_hide_kind(0x100,0);
        if (cutscene_effect_frame_in_range(4416.0f, 4582.0f, frame)) character_visibility_hide_kind(0x103,0);
    } else if (through(200000.0f, 4893.0f, frame)) {
        character_visibility_hide_kind(0x103,0);
        character_visibility_hide_kind(0x1033,0);
    }
}

void cutscene_effect_sync_tile_alpha(void) { char s[16]; screen_tile_get_blend(s); s[4]=screen_tile_get_current_strength(); screen_tile_set_blend(s); }

static inline float fade_dae10_0(float frame, float to, float end, float from)
{
    return math_remap_clamped(3975.0f, end, from, to, frame);
}

static inline float fade_dae10_1(float start, float end, float to, float from, float frame)
{
    return math_remap_clamped(start, end, from, to, frame);
}

static inline float fade_dae10_2(float start, float frame)
{
    return math_remap_clamped(start, 5661.0f, 0.3f, 0.15f, frame);
}
#pragma divbyzerocheck on
void cutscene_74_effects_early(float frame)
{
    float endpoint, limit;
    extern float math_random_float(void);
    extern float scene_get_screen_distance(void);
    extern void screen_fade_set_override(int, float);
    extern void screen_filter_set_shift_alpha(unsigned);
    extern void screen_filter_set_shift_offset(int, int);
    extern void screen_filter_set_shift_dest_alpha_test(int, int);
    extern void texture_layer_select(int, int);
    extern short cutscene_74_shift_peak_offset_x, cutscene_74_shift_peak_offset_y, cutscene_74_blur_spacing_random_range, cutscene_74_blur_spacing_base, cutscene_74_afterimage_ramp_alpha;
    extern float cutscene_74_shift_peak_frame, cutscene_74_flicker_fade_amount;
    if(cutscene_effect_frame_in_range(-100.0f, 120.0f, frame)) cutscene_effect_blur_clear_alpha(2,6,32,127);
    else if(cutscene_effect_frame_in_range(120.0f, 300.0f, frame)) cutscene_effect_blur_clear_alpha(2,6,32,127);
    else if(cutscene_effect_frame_in_range(400.0f, 953.0f, frame)) cutscene_effect_blur_clear_alpha(2,6,32,127);
    else if(through(limit = 1020, 953, frame)) cutscene_effect_blur_clear_alpha(2,6,48,127);
    else if(cutscene_effect_frame_in_range(1530.0f, 1685.0f, frame)) cutscene_effect_blur_clear_alpha(2,4,32,127);
    else if(cutscene_effect_frame_in_range(limit = 2085.0f, 2180.0f, frame)) cutscene_effect_blur_clear_alpha(2,6,48,127);
    else if(cutscene_effect_frame_in_range(2650.0f, 2857.0f, frame)) cutscene_effect_blur_clear_alpha(2,6,48,127);
    else if(cutscene_effect_frame_in_range(endpoint = 3360.0f, limit = 3558.0f, frame)) cutscene_effect_blur_clear_alpha(2,8,64,127);
    else if(cutscene_effect_frame_in_range(limit, endpoint = 3940.0f, frame)) cutscene_effect_blur_clear_alpha(2,6,32,127);
    else if(cutscene_effect_frame_in_range(3940, 4039, frame)){
        float x,y,intensity;
        scene_get_screen_distance();
        intensity=50.0f;
        if(frame<=3975.0f){
            x=fade_dae10_0(frame, 0.0f, 3940.0f, 661.0f);
            y=math_remap_clamped(3975.0f, 3940, 1322, 0.0f, frame);
        }else{
            x=math_remap_clamped(cutscene_74_shift_peak_frame, 3975.0f, cutscene_74_shift_peak_offset_x, 661.0f, frame);
            y=math_remap_clamped(cutscene_74_shift_peak_frame, 3975, cutscene_74_shift_peak_offset_y, 1322, frame);
            if(frame<4021.0f) intensity=math_remap_clamped(cutscene_74_shift_peak_frame, 3975.0f, 24, 50, frame);
            else intensity=fade_dae10_1(4035.0f, 4021.0f, 24.0f, 0.0f, frame);
        }
        screen_filter_set_shift_offset((int)x,(int)y);
        screen_filter_set_shift_alpha((unsigned)intensity);
        screen_filter_set_mode(2);
        screen_filter_set_shift_dest_alpha_test(0,0);
        cutscene_effect_alpha_mask_is_used=1;
    }else if(cutscene_effect_frame_in_range(4039.0f, endpoint = 4159.0f, frame)) cutscene_effect_blur_clear_alpha(2,6,48,127);
    else if(through(limit = 4350.0f, endpoint = 4259.0f, frame)) cutscene_effect_blur_clear_alpha(2,8,64,127);
    else if(cutscene_effect_frame_in_range(4350.0f, 5572, frame)){
        screen_filter_set_afterimage_alpha(35);
        screen_filter_set_dest_alpha_test(0);
        screen_filter_set_alpha_test(0);
        if(cutscene_effect_frame_in_range(5532.0f, 5545.0f, frame)){
            screen_filter_set_blur(3,16,64,200,0,0,1);
        }else if(cutscene_effect_frame_in_range(5545.0f, 5572, frame)){
            int level;
            int amount=cutscene_74_blur_spacing_base+math_random_int()%cutscene_74_blur_spacing_random_range;
            level=(unsigned)math_remap_clamped(endpoint = 5445.0f, 5571.0f, 80.0f, 48.0f, frame);
            screen_filter_set_blur(3,amount,level,180,0,0,1);
            texture_layer_select(258,0);
            texture_layer_set_enabled(1);
            texture_layer_restore();
            if(math_random_float()<0.3f){
                screen_filter_set_blur(3,amount,level,180,0,0,0);
                screen_fade_set_override(5,cutscene_74_flicker_fade_amount);
            }
            if(cutscene_effect_frame_in_range(5545.0f, 5555, frame)){
                screen_filter_set_afterimage_alpha((int)(48.0f*math_random_float()+math_remap_clamped(5545.0f, 5550.0f, 0.0f, cutscene_74_afterimage_ramp_alpha, frame)));
            }else if(cutscene_effect_frame_in_range(5555.0f, 5557.0f, frame)){
                if(math_random_float()<0.8f) screen_fade_set_override(5,0.5f);
            }else screen_filter_set_afterimage_alpha((int)(16.0f+48.0f*math_random_float()));
            screen_filter_set_mode(7);
        }else screen_filter_set_mode(0);
    }else if(cutscene_effect_frame_in_range(5572.0f, 5661.0f, frame)){
        unsigned char state[16],settings[16];
        float random,amount,level;
        screen_tile_get_blend(state);
        screen_tile_get_color((char *)settings);
        noise_grain_start();
        state[4]=180;
        level=64.0f*math_random_float();
        amount=math_random_float()*math_remap_clamped(5572, 5661.0f, 32, 16.0f, frame);
        random=math_random_float();
        if(random<fade_dae10_2(5572.0f, frame))
            screen_filter_set_blur(3,(unsigned)amount,(unsigned)level,0,0,0,0);
        screen_tile_set_blend(state);
    }else if(through(5787, 5661, frame)){
        cutscene_effect_blur_clear_alpha(2,6,32,127);
        cutscene_effect_sync_tile_alpha();
    }else if(through(5841.0f, 5787.0f, frame)) cutscene_effect_blur_clear_alpha(2,4,32,127);
    else screen_filter_set_mode(0);
}
#pragma divbyzerocheck reset

void cutscene_64_effects_early(float a0) {
    float alpha;
    int i;
    Info info;

    alpha = math_remap(75.0f, 150.0f, 0.0f, 128.0f, a0);
    if (alpha < 0.0f) {
        alpha = 0.0f;
    } else if (alpha > 128.0f) {
        alpha = 128.0f;
    }
    room_draw_enable_layers();
    for (i = 0; i < 2; i++) {
        room_draw_select_layer(i);
        room_draw_get_layer_blend(&info);
        info.f4 = (char)(int)alpha;
        room_draw_set_layer_blend(&info);
        room_draw_restore_layer();
    }
    screen_filter_set_mode(0);
}

void cutscene_78_effects_early(float f12) {
    if (cutscene_effect_frame_in_range(974.0f, 1178.0f, f12) != 0) {
        cutscene_effect_blur_clear_alpha(2, 4, 0x20, 0x7f);
        return;
    }
    if (cutscene_effect_frame_in_range(1178.0f, 1247.0f, f12) != 0) {
        cutscene_effect_blur_clear_alpha(2, 8, 0x30, 0x7f);
        return;
    }
    if (cutscene_effect_frame_in_range(1374.0f, 1463.0f, f12) != 0) {
        cutscene_effect_blur_clear_alpha(2, 4, 0x18, 0x7f);
        return;
    }
    if (cutscene_effect_frame_in_range(1463.0f, 1604.0f, f12) != 0) {
        cutscene_effect_blur_clear_alpha(2, 4, 0x10, 0x7f);
        return;
    }
    if (cutscene_effect_frame_in_range(1984.0f, 2189.0f, f12) != 0) {
        cutscene_effect_blur_clear_alpha(2, 4, 0x20, 0x7f);
        return;
    }
    if (cutscene_effect_frame_in_range(2189.0f, 2354.0f, f12) != 0) {
        cutscene_effect_blur_clear_alpha(2, 4, 0x18, 0x7f);
    } else if (cutscene_effect_frame_in_range(2354.0f, 2459.0f, f12) != 0) {
        cutscene_effect_blur_clear_alpha(2, 4, 0x20, 0x7f);
    } else {
        screen_filter_set_mode(0);
    }
}

static inline float tween(float start, float from, float end, float to, float frame)
{
    return math_remap_clamped(start, end, from, to, frame);
}

void cutscene_65_effects_early(float frame)
{
    extern void cutscene_effect_blur_clear_alpha(int,int,unsigned,int);
    float openingEnd, finalEnd;
    texture_layer_set_enabled(1);
    texture_layer_restore();
    if (through(openingEnd = 650.0f, -1.0f, frame)) {
        float start;
        float strength = tween(start = 360.0f, 0.0f, 650.0f, 64.0f, frame);
        screen_filter_set_afterimage_alpha(30);
        screen_filter_set_dest_alpha_test(0);
        screen_filter_set_alpha_test(0);
        cutscene_effect_blur_clear_alpha(3,6,strength,127);
        screen_filter_set_mode(7);
        character_visibility_hide_kind(0x215,0);
    } else if (cutscene_effect_frame_in_range(712.0f,762.0f,frame)) {
        character_visibility_hide_kind(0x215,0);
        cutscene_effect_blur_clear_alpha(3,10,64,127);
    } else if (cutscene_effect_frame_in_range(762.0f,849.0f,frame)) {
        cutscene_effect_blur_clear_alpha(2,4,32,127);
    } else if (cutscene_effect_frame_in_range(849.0f,992.0f,frame)) {
        cutscene_effect_blur_clear_alpha(3,8,64,127);
        character_visibility_hide_type(0x209,0);
    } else if (through(finalEnd = 100000.0f, 992.0f, frame)) {
        cutscene_effect_blur_clear_alpha(2,6,32,127);
        character_visibility_hide_type(0x209,0);
    } else screen_filter_set_mode(0);
}

void cutscene_79_effects_early(float arg0)
{
    extern void cutscene_effect_blur_clear_alpha(int, int, int, int);
    int iVar1;

    iVar1 = cutscene_effect_frame_in_range(417.0f,612.0f,arg0);
    if (iVar1 != 0) {
        cutscene_effect_blur_clear_alpha(2,4,0x20,0x7f);
    }
}

void cutscene_80_effects_early(float f12) {
    screen_filter_set_alpha_test(0);
    screen_filter_set_dest_alpha_test(0);
    screen_filter_set_afterimage_alpha(0x28);
    if (cutscene_effect_frame_in_range(-50.0f, 297.0f, f12) != 0) {
        screen_filter_set_mode(1);
        return;
    }
    if (cutscene_effect_frame_in_range(297.0f, 310.0f, f12) != 0) {
        screen_filter_set_blur(3, 0xc, 0x40, 0, 0, 0, 0);
        return;
    }
    if (cutscene_effect_frame_in_range(310.0f, 438.0f, f12) != 0) {
        screen_filter_set_mode(1);
    } else if (cutscene_effect_frame_in_range(438.0f, 458.0f, f12) != 0) {
        screen_filter_set_blur(3, 0xc, 0x40, 0, 0, 0, 0);
    } else if (cutscene_effect_frame_in_range(458.0f, 640.0f, f12) != 0) {
        screen_filter_set_mode(1);
    } else if (cutscene_effect_frame_in_range(640.0f, 1000000.0f, f12) != 0) {
        screen_filter_set_blur(3, 0xc, 0x40, 0, 0, 0, 0);
    }
}

static inline float fade_dbff0_122(float end, float frame)
{
    return math_remap_clamped(175.0f, end, 1.0f, 64.0f, frame);
}

void cutscene_81_effects_early(float f) {
    unsigned int r;

    screen_filter_set_alpha_test(0);
    screen_filter_set_dest_alpha_test(0);
    screen_filter_set_afterimage_alpha(0x1E);
    if (cutscene_effect_frame_in_range(90.0f, 999999.0f, f) != 0) {
        r = (unsigned int)fade_dbff0_122(185.0f, f);
        screen_filter_set_blur(3, 0xC, r, 0, 0, 0, 0);
        screen_filter_set_mode(7);
        return;
    }
    screen_filter_set_mode(0);
}

static inline float fade_dc0f0_7(float frame, float start, float to, float from, float end)
{
    return math_remap(start, end, from, to, frame);
}

static inline float fade_dc0f0_2(float to, float from, float end, float start, float frame)
{
    return math_remap(start, end, from, to, frame);
}

static inline float fade_dc0f0_23(float end, float start, float to, float from, float frame)
{
    return math_remap(start, end, from, to, frame);
}

void cutscene_82_effects_early(float frame)
{
    float endpoint;
    extern float math_random_float(void);
    extern void screen_fade_set_override(int, float);
    float p;
    if (cutscene_effect_frame_in_range(-50.0f, 145.0f, frame)) {
        p = math_remap(0.0f, 145.0f, 0.0f, 0.3f, frame);
        if (math_random_float() < p)
            screen_filter_set_blur(3,6,(unsigned)math_remap(endpoint = 0.0f, 145.0f, 16.0f, 64.0f, frame),0,0,0,0);
        else screen_filter_set_mode(0);
    } else {
        if (frame < 218.0f) {
            p = fade_dc0f0_7(frame, 145.0f, 0.4f, 0.2f, 200.0f);
            if (math_random_float() < p) screen_fade_set_override(5,0.5f);
        }
        p = fade_dc0f0_2(0.8f, 0.3f, endpoint = 200.0f, 145.0f, frame);
        if (math_random_float() < p)
            screen_filter_set_blur(3,(unsigned)fade_dc0f0_23(endpoint = 200.0f, 145.0f, 18.0f, 6.0f, frame),64,0,0,0,0);
        else screen_filter_set_mode(0);
    }
}

void cutscene_38_effects_early(float arg0) {
    extern Row cutscene_effect_packet_buffer[];
    extern unsigned short cutscene_effect_packet_quadword_count;
    extern unsigned short cutscene_effect_clear_alpha(Row *);
    unsigned short count = cutscene_effect_clear_alpha(&cutscene_effect_packet_buffer[cutscene_effect_packet_quadword_count]);
    cutscene_effect_alpha_mask_is_used = 1;
    cutscene_effect_packet_quadword_count += count;
    if (cutscene_effect_frame_in_range(2610.0f, 2746.0f, arg0) != 0) {
        cutscene_effect_set_blur(2, 6, 0x30, 0x7F);
    }
}

void cutscene_38_effects_late(float f12) {
    extern char cutscene_blur_depth_point[];
    extern void cutscene_effect_blur_near(char *a0, int a1, int a2, int a3, int t0, int t1, int t2);
    float endpoint;
    if (cutscene_effect_frame_in_range(669.0f, 1140.0f, f12) != 0) {
        screen_filter_set_mode(4);
        screen_filter_set_blur_count(3);
        screen_filter_set_blur_spacing(0xc);
        screen_filter_set_blur_test_mode(2);
        screen_filter_set_blur_alpha_ref(0x7f);
        screen_filter_set_blur_dest_test(1);
        screen_filter_set_blur_dest_mode(0);
        screen_filter_set_blur_strength(0x40);
        return;
    }
    if (cutscene_effect_frame_in_range(3431.0f, 3682.0f, f12) != 0) {
        screen_filter_set_mode(4);
        screen_filter_set_blur_count(3);
        screen_filter_set_blur_spacing(0xc);
        screen_filter_set_blur_test_mode(2);
        screen_filter_set_blur_alpha_ref(0x7f);
        screen_filter_set_blur_dest_test(1);
        screen_filter_set_blur_dest_mode(0);
        screen_filter_set_blur_strength(0x40);
        return;
    }
    if (through(endpoint = 1000000.0f, 3682.0f, f12) != 0) {
        cutscene_blur_depth_distance = cutscene_38_blur_depth_distance;
        cutscene_effect_blur_near((void *)cutscene_blur_depth_point, 2, 6, 0x20, 0xfe, 0, 0);
        return;
    }
    if (screen_filter_get_mode() == 4) {
        screen_filter_set_mode(0);
    }
}

static int noise_grain_is_enabled(void)
{
    return noise_first_layer_grain_is_enabled;
}

void cutscene_20_effects_late(int mode, float frame)
{
    int amount = 98;

    if (frame < 69.0f || frame > cutscene_20_afterimage_end_frame) {
        if (mode == 1) {
            screen_filter_set_mode(0);
            screen_filter_set_point_sampling(0);
        }
    } else {
        screen_filter_set_mode(1);
        screen_filter_set_point_sampling(1);
        switch (noise_grain_is_enabled()) {
        case 0:
            break;
        default:
            amount = 40;
            break;
        }
        if (frame < cutscene_20_afterimage_fade_start_frame) {
            screen_filter_set_afterimage_alpha(amount);
        } else {
            screen_filter_set_afterimage_alpha((int)(amount + -amount * (frame - cutscene_20_afterimage_fade_start_frame) / (cutscene_20_afterimage_end_frame - cutscene_20_afterimage_fade_start_frame)));
        }
    }
}

static inline float fade_dc810_0(float end, float to, float frame)
{
    return math_remap(624.0f, end, 32.0f, to, frame);
}

void cutscene_5_effects_early(float frame)
{
    float endpoint, limit;
    if(cutscene_effect_frame_in_range(1080.0f, endpoint = 1212.0f, frame)||cutscene_effect_frame_in_range(1451.0f, 1550.0f, frame)){
        if(screen_filter_get_mode()==4) screen_filter_set_mode(0);
        cutscene_effect_alpha_mask_is_used=0;
    }else if(cutscene_effect_frame_in_range(-30.0f, 194.0f, frame)) cutscene_effect_blur_clear_alpha(2,6,32,127);
    else if(cutscene_effect_frame_in_range(194.0f, 256.0f, frame)) cutscene_effect_blur_clear_alpha(2,6,32,127);
    else if(cutscene_effect_frame_in_range(limit = 256.0f, endpoint = 623.0f, frame)) cutscene_effect_blur_clear_alpha(2,6,32,127);
    else if(through(endpoint = 735.0f, 623.0f, frame)){
        float level;
        cutscene_effect_blur_clear_alpha(2,8,48,127);
        screen_filter_set_dest_alpha_test(0);
        screen_filter_set_alpha_test(0);
        screen_filter_set_mode(1);
        if(frame<673) level=fade_dc810_0(673.0f, 90.0f, frame);
        else level=math_remap(endpoint = 674.0f, 700.0f, limit = 90.0f, 16.0f, frame);
        if(level<16) level=16;
        else if(!(level<=90.0f)) level=76;
        screen_filter_set_afterimage_alpha((int)level);
    }else cutscene_effect_blur_clear_alpha(2,10,64,127);
}

void cutscene_4_effects_late(float frame)
{
    float endpoint, limit;
    extern Item cutscene_effect_packet_buffer[];
    extern unsigned short cutscene_effect_packet_quadword_count;
    extern Vec4 cutscene_4_first_blur_depth_point, cutscene_4_second_blur_depth_point, cutscene_4_third_blur_depth_point, cutscene_4_fourth_blur_depth_point, cutscene_4_fifth_blur_depth_point;
    extern void sceVu0CopyVector(Vec4 *, const Vec4 *);
    Item *packet = &cutscene_effect_packet_buffer[cutscene_effect_packet_quadword_count];
    Vec4 position;
    int active = 0, strength = 64;
    int size;
    if (cutscene_effect_frame_in_range(1172.0f, 1398.0f, frame)) {
        active = 1;
        sceVu0CopyVector(&position, &cutscene_4_first_blur_depth_point);
        screen_filter_set_blur_count(2);
        screen_filter_set_blur_spacing(8);
        screen_filter_set_blur_test_mode(2);
        screen_filter_set_blur_dest_test(0);
    } else if (through(1915.0f, 1723.0f, frame)) {
        sceVu0CopyVector(&position, &cutscene_4_second_blur_depth_point);
        active = 1;
        screen_filter_set_blur_count(2);
        screen_filter_set_blur_spacing(8);
        screen_filter_set_blur_test_mode(1);
        screen_filter_set_blur_dest_test(0);
    } else if (cutscene_effect_frame_in_range(1815.0f, 1897.0f, frame)) {
    } else if (through(2286.0f, limit = 2145.0f, frame)) {
        sceVu0CopyVector(&position, &cutscene_4_third_blur_depth_point);
        active = 1;
        strength = 32;
        screen_filter_set_blur_count(2);
        screen_filter_set_blur_spacing(6);
        screen_filter_set_blur_test_mode(1);
        screen_filter_set_blur_dest_test(0);
    } else if (cutscene_effect_frame_in_range(2286.0f, 3020.0f, frame)) {
        sceVu0CopyVector(&position, &cutscene_4_fourth_blur_depth_point);
        active = 1;
        screen_filter_set_blur_count(2);
        screen_filter_set_blur_spacing(8);
        screen_filter_set_blur_test_mode(1);
        screen_filter_set_blur_dest_test(0);
    } else if (through(endpoint = 3173.0f, 3020.0f, frame)) {
        sceVu0CopyVector(&position, &cutscene_4_fifth_blur_depth_point);
        active = 1;
        screen_filter_set_blur_count(3);
        screen_filter_set_blur_spacing(4);
        screen_filter_set_blur_test_mode(2);
        screen_filter_set_blur_dest_test(0);
    }
    if (active) {
        size = cutscene_effect_build_depth_mask((Packet *)packet, &position);
        dma_server_queue_packet(1, packet);
        cutscene_effect_packet_quadword_count += (unsigned short)size;
        screen_filter_set_blur_alpha_ref(254);
        screen_filter_set_mode(6);
        screen_filter_set_blur_strength(strength);
        screen_filter_set_blur_dest_mode(0);
    }
}

void cutscene_5_effects_late(float f12, int a0) {
    float endpoint;
    extern Item cutscene_effect_packet_buffer[];
    extern unsigned short cutscene_effect_packet_quadword_count;
    extern const char cutscene_5_blur_depth_point[];
    if (cutscene_effect_frame_in_range(endpoint = 1080.0f, 1212.0f, f12) != 0 || cutscene_effect_frame_in_range(1451.0f, 1550.0f, f12) != 0) {
        Item *p = &cutscene_effect_packet_buffer[cutscene_effect_packet_quadword_count];
        int n = cutscene_effect_build_depth_mask((Packet *)p, cutscene_5_blur_depth_point);
        dma_server_queue_packet(1, p);
        cutscene_effect_packet_quadword_count += (unsigned short)n;
        screen_filter_set_mode(6);
        screen_filter_set_blur_count(3);
        screen_filter_set_blur_spacing(10);
        screen_filter_set_blur_strength(0x40);
        screen_filter_set_blur_test_mode(2);
        screen_filter_set_blur_alpha_ref(0xdc);
        screen_filter_set_blur_dest_test(0);
    } else if (a0 == 6) {
        screen_filter_set_mode(0);
    }
}

static inline float fade_2dce40(float to, float end, float start, float from, float frame)
{
    return math_remap_clamped(start, end, from, to, frame);
}

void cutscene_12_effects_late(int enabled, float frame)
{
    float start, end, to;
    if (!through(end = 1958.0f, start = 1774.0f, frame)) {
        if (enabled == 1) {
            screen_filter_set_mode(0);
            screen_filter_set_point_sampling(0);
        }
    } else {
        screen_filter_set_mode(1);
        screen_filter_set_point_sampling(1);
        screen_filter_set_afterimage_alpha((unsigned int)fade_2dce40(to = 30.0f, end = 1958.0f, start = 1774.0f, 16.0f, frame));
    }
}

void cutscene_35_effects_late(float arg0)
{
    extern unsigned char cutscene_blur_depth_point[];
    if ((1065.0f <= arg0) && (arg0 < 1241.0f)) {
        cutscene_blur_depth_distance = cutscene_35_blur_depth_distance;
        cutscene_effect_blur_near((void *)((int)cutscene_blur_depth_point), 2, 4, 0x20, 0xfe, 0, 0);
    }
}

void cutscene_36_effects_late(float frame) {
    extern State cutscene_blur_depth_point;
    float endpoint;
    if (through_2d9780(endpoint = 2476.0f, 2398.0f, frame)) {
        cutscene_blur_depth_point.offset = cutscene_36_blur_depth_distance;
        cutscene_effect_blur_far(&cutscene_blur_depth_point, 2, 6, 0x20, 0xfe, 0, 0);
    }
}

static inline float fade_2dd030(float to, float from, float end, float start, float frame)
{
    return math_remap_clamped(start, end, from, to, frame);
}

void cutscene_37_effects_late(float f) {
    extern char cutscene_blur_depth_point;
    extern void cutscene_effect_blur_far(void *, int, unsigned int, unsigned int, int, int, int);
    float b;
    float a;
    float from, to;
    const float end = 239.0f;

    if (f >= 238.499f) {
        return;
    }
    a = fade_2dd030(to = 24.0f, from = 64.0f, end, 0.0f, f);
    b = fade_2dd030(to = 4.0f, 9.0f, end, 0.0f, f);
    cutscene_blur_depth_distance = cutscene_37_blur_depth_distance;
    cutscene_effect_blur_far(&cutscene_blur_depth_point, 2, (unsigned int)b, (unsigned int)a, 0xFE, 0, 0);
}

/* Signature and global addresses provisional. */  unsigned short cutscene_effect_is_particle_mirrored(void) { return *(unsigned short *)0x1f6970c; }

void cutscene_40_effects_late(float frame)
{
    screen_filter_set_mode(4);
    screen_filter_set_blur_dest_mode(1);
    screen_filter_set_blur_test_mode(1);
    screen_filter_set_blur_alpha_ref(cutscene_40_blur_alpha_ref);
    screen_tile_set_repeat_level(-1);
    screen_tile_set_noise_layer(2);
    texture_particle_select(0);
    texture_particle_set_count(80);
    if (frame < 1222.0f) {
        screen_filter_set_blur_count(cutscene_40_blur_count);
        screen_filter_set_blur_spacing(cutscene_40_blur_spacing);
        screen_filter_set_blur_dest_test(cutscene_40_blur_dest_test);
        screen_filter_set_blur_strength(cutscene_40_blur_strength);
        if (noise_grain_is_enabled()) screen_tile_set_draw_mode(4);
        else screen_tile_set_draw_mode(2);
        cutscene_effect_particles_are_mirrored = 0;
    } else if (frame < 2262.0f) {
        screen_filter_set_blur_count(2);
        screen_filter_set_blur_spacing(12);
        screen_filter_set_blur_dest_test(1);
        screen_filter_set_blur_strength(64);
        if (noise_grain_is_enabled()) screen_tile_set_draw_mode(1);
        else screen_tile_set_draw_mode(0);
        cutscene_effect_particles_are_mirrored = 1;
        texture_particle_set_count(20);
    } else if (frame < 2588.0f) {
        screen_filter_set_blur_count(cutscene_40_blur_count);
        screen_filter_set_blur_spacing(cutscene_40_blur_spacing);
        screen_filter_set_blur_dest_test(cutscene_40_blur_dest_test);
        screen_filter_set_blur_strength(cutscene_40_blur_strength);
        if (noise_grain_is_enabled()) screen_tile_set_draw_mode(4);
        else screen_tile_set_draw_mode(2);
        cutscene_effect_particles_are_mirrored = 0;
    } else if (frame < 3262.0f) {
        screen_filter_set_blur_count(2);
        screen_filter_set_blur_spacing(12);
        screen_filter_set_blur_dest_test(1);
        screen_filter_set_blur_strength(64);
        if (noise_grain_is_enabled()) screen_tile_set_draw_mode(1);
        else screen_tile_set_draw_mode(0);
        cutscene_effect_particles_are_mirrored = 1;
    } else if (frame < 3826.0f) {
        screen_filter_set_blur_count(cutscene_40_blur_count);
        screen_filter_set_blur_spacing(cutscene_40_blur_spacing);
        screen_filter_set_blur_dest_test(cutscene_40_blur_dest_test);
        screen_filter_set_blur_strength(cutscene_40_blur_strength);
        if (noise_grain_is_enabled()) screen_tile_set_draw_mode(4);
        else screen_tile_set_draw_mode(2);
        cutscene_effect_particles_are_mirrored = 0;
    } else if (frame < 4078.0f) {
        screen_filter_set_blur_count(2);
        screen_filter_set_blur_spacing(12);
        screen_filter_set_blur_dest_test(1);
        screen_filter_set_blur_strength(64);
        if (noise_grain_is_enabled()) screen_tile_set_draw_mode(1);
        else screen_tile_set_draw_mode(0);
        cutscene_effect_particles_are_mirrored = 1;
    } else if (frame < 4551.0f) {
        screen_filter_set_blur_count(cutscene_40_blur_count);
        screen_filter_set_blur_spacing(cutscene_40_blur_spacing);
        screen_filter_set_blur_dest_test(cutscene_40_blur_dest_test);
        screen_filter_set_blur_strength(cutscene_40_blur_strength);
        if (noise_grain_is_enabled()) screen_tile_set_draw_mode(4);
        else screen_tile_set_draw_mode(2);
        cutscene_effect_particles_are_mirrored = 0;
    } else if (frame < 4622.0f) {
        screen_filter_set_blur_count(2);
        screen_filter_set_blur_spacing(12);
        screen_filter_set_blur_dest_test(1);
        screen_filter_set_blur_strength(64);
        if (noise_grain_is_enabled()) screen_tile_set_draw_mode(1);
        else screen_tile_set_draw_mode(0);
        cutscene_effect_particles_are_mirrored = 1;
    } else if (frame < 6975.0f) {
        screen_filter_set_blur_count(cutscene_40_blur_count);
        screen_filter_set_blur_spacing(cutscene_40_blur_spacing);
        screen_filter_set_blur_dest_test(cutscene_40_blur_dest_test);
        screen_filter_set_blur_strength(cutscene_40_blur_strength);
        if (noise_grain_is_enabled()) screen_tile_set_draw_mode(4);
        else screen_tile_set_draw_mode(2);
        cutscene_effect_particles_are_mirrored = 0;
    } else if (frame < 7162.0f) {
        screen_filter_set_blur_count(2);
        screen_filter_set_blur_spacing(12);
        screen_filter_set_blur_dest_test(1);
        screen_filter_set_blur_strength(64);
        if (noise_grain_is_enabled()) screen_tile_set_draw_mode(1);
        else screen_tile_set_draw_mode(0);
        cutscene_effect_particles_are_mirrored = 1;
    } else if (frame < 7742.0f) {
        screen_filter_set_blur_count(cutscene_40_blur_count);
        screen_filter_set_blur_spacing(cutscene_40_blur_spacing);
        screen_filter_set_blur_dest_test(cutscene_40_blur_dest_test);
        screen_filter_set_blur_strength(cutscene_40_blur_strength);
        if (noise_grain_is_enabled()) screen_tile_set_draw_mode(4);
        else screen_tile_set_draw_mode(2);
        cutscene_effect_particles_are_mirrored = 0;
    } else if (frame < 8612.0f) {
        screen_filter_set_blur_count(2);
        screen_filter_set_blur_spacing(12);
        screen_filter_set_blur_dest_test(1);
        screen_filter_set_blur_strength(64);
        if (noise_grain_is_enabled()) screen_tile_set_draw_mode(1);
        else screen_tile_set_draw_mode(0);
        cutscene_effect_particles_are_mirrored = 1;
    } else {
        screen_filter_set_blur_count(cutscene_40_blur_count);
        screen_filter_set_blur_spacing(cutscene_40_blur_spacing);
        screen_filter_set_blur_dest_test(cutscene_40_blur_dest_test);
        screen_filter_set_blur_strength(cutscene_40_blur_strength);
        if (noise_grain_is_enabled()) screen_tile_set_draw_mode(4);
        else screen_tile_set_draw_mode(2);
        cutscene_effect_particles_are_mirrored = 0;
    }
}

void cutscene_41_effects_late(float frame){
    extern unsigned char cutscene_blur_depth_point[];
    room_draw_disable_layers();texture_layer_disable_all();noise_layer_disable_all();screen_tile_disable_noise();screen_tile_set_strength(0);screen_tile_reset_blend();if(!(frame<1903.0f)){cutscene_blur_depth_distance=cutscene_41_blur_depth_distance;cutscene_effect_blur_near((void *)((int)cutscene_blur_depth_point), 3, 4, 0x18, 0xfe, 0, 0);}}

static inline float end_fade(float end, float gain_end, float start,
                             float gain_start, float frame)
{
    return math_remap(start, end, gain_start, gain_end, frame);
}

void cutscene_62_shift_focus(int style, float f12, float f13, float f14) {
    extern char cutscene_blur_depth_point[];
    cutscene_blur_depth_distance = f13;
    if (f12 < 48.0f) {
        float v = math_remap(0.0f, 48.0f, f14, 0.0f, f12);
        if (v < 0.0f) {
            v = 0.0f;
        } else if (v > f14) {
            v = f14;
        }
        cutscene_effect_blur_far(cutscene_blur_depth_point, style, 6, (unsigned int)v, 0xfe, 0, 0);
    } else if (f12 > 52.0f) {
        float upper;
        float zero;
        float v = end_fade(upper = 100.0f, f14, 52.0f, zero = 0.0f, f12);
        if (v < 0.0f) {
            v = 0.0f;
        } else if (v > f14) {
            v = f14;
        }
        cutscene_effect_blur_near((void *)((int)cutscene_blur_depth_point), style, 6, (unsigned int)v, 0xfe, 0, 0);
    }
}

void cutscene_62_effects_late(float f12) {
    float endpoint;
    if (through(6080.0f, -50.0f, f12)) {
        return;
    }
    if (cutscene_effect_frame_in_range(6080.0f, cutscene_62_first_focus_shift_frame - 30.0f, f12)) {
        cutscene_62_shift_focus(2, 0.0f, cutscene_62_blur_depth_distance, 48.0f);
        return;
    }
    if (cutscene_effect_frame_in_range(cutscene_62_first_focus_shift_frame - 30.0f, 30.0f + cutscene_62_first_focus_shift_frame, f12)) {
        float v = math_remap_clamped(cutscene_62_first_focus_shift_frame - 30.0f, 30.0f + cutscene_62_first_focus_shift_frame, 0.0f, endpoint = 100.0f, f12);
        cutscene_62_shift_focus(2, v, cutscene_62_blur_depth_distance, 48.0f);
    } else if (cutscene_effect_frame_in_range(30.0f + cutscene_62_first_focus_shift_frame, cutscene_62_second_focus_shift_frame - 30.0f, f12)) {
        cutscene_62_shift_focus(2, 100.0f, cutscene_62_blur_depth_distance, 48.0f);
    } else if (cutscene_effect_frame_in_range(cutscene_62_first_focus_shift_frame - 30.0f, 1000000.0f, f12)) {
        float v = math_remap_clamped(cutscene_62_second_focus_shift_frame - 30.0f, 30.0f + cutscene_62_second_focus_shift_frame, 100.0f, endpoint = 0.0f, f12);
        cutscene_62_shift_focus(2, v, cutscene_62_blur_depth_distance, 48.0f);
    }
}

void cutscene_70_effects_late(float arg0)
{
    extern unsigned char cutscene_blur_depth_point[];
    if (arg0 < 1500.0f) {
        scene_set_near_distance(200.0f);
        if (arg0 < 181.0f) {
            cutscene_blur_depth_distance = cutscene_70_blur_depth_distance;
            cutscene_effect_blur_near((void *)((int)cutscene_blur_depth_point), 2, 6, 0x30, 0xfe, 0, 0);
        }
    }
    else {
        scene_set_near_distance(100.0f);
    }
}

void cutscene_72_effects_late(float arg0)
{
    extern unsigned char cutscene_blur_depth_point[];
    if (arg0 < 371.0f) {
        cutscene_blur_depth_distance = cutscene_72_blur_depth_distance;
        cutscene_effect_blur_far(cutscene_blur_depth_point,2,4,0x10,0xfe,0,0);
    }
}

void cutscene_74_effects_late(float arg0)
{
    extern unsigned char cutscene_blur_depth_point[];
    int iVar1;

    iVar1 = cutscene_effect_frame_in_range(2857.0f,3360.0f,arg0);
    if (iVar1 != 0) {
        cutscene_blur_depth_distance = cutscene_74_blur_depth_distance;
        cutscene_effect_blur_near((void *)((int)cutscene_blur_depth_point), 2, 4, 0x20, 0xfe, 0, 0);
    }
}

static inline float fade_dddd0_0(float from, float to, float start, float end, float frame)
{
    return math_remap_clamped(start, end, from, to, frame);
}

void room_d0_update_blur_alpha(void) {
    extern Node *character_get_first(void);
    extern void character_get_joint_matrix(float *, short, short, int);
    float buf[16];
    Node *n;

    for (n = character_get_first(); n != 0; n = n->next) {
        if (n->kind == 0x101F) {
            character_get_joint_matrix(buf, (short)n->kind, n->id, 0x18);
            screen_filter_set_blur_alpha_ref((int)fade_dddd0_0(190.0f, 160.0f, 20286.58f, 20142.91f, buf[12]));
            return;
        }
    }
}

void room_f7_update_depth_blur(void) {
    extern float cutscene_blur_depth_point[];
    Vec4 v;
    scene_copy_eye_position(&v);
    if (v.y >= -520.0f) {
        cutscene_blur_depth_point[2] = room_f7_blur_depth_distance;
        cutscene_effect_blur_near((void *)((int)cutscene_blur_depth_point), 3, 12, 48, 254, 0, 0);
    } else {
        screen_filter_set_mode(0);
    }
}

void room_update_blur(int mode)
{
    extern unsigned short cutscene_effect_packet_quadword_count;
    if (global_flag_is_set(2) == 0) {
        switch (room_draw_get_room()) {
        case 0xd0:
            room_d0_update_blur_alpha();
            break;
        case 0xf7:
            cutscene_effect_packet_quadword_count = 0;
            room_f7_update_depth_blur();
            break;
        }
    }
}

void cutscene_effect_run_late(void)
{
    extern float cutscene_effect_state;
    int mode = screen_filter_get_mode();
    switch (cutscene_effect_current_number) {
    case 1: cutscene_1_effects_late(1.0f + cutscene_effect_state, mode); break;
    case 2: cutscene_2_effects_late(1.0f + cutscene_effect_state); break;
    case 4: cutscene_4_effects_late(1.0f + cutscene_effect_state); break;
    case 5: cutscene_5_effects_late(1.0f + cutscene_effect_state, mode); break;
    case 12: cutscene_12_effects_late(mode, 1.0f + cutscene_effect_state); break;
    case 35: cutscene_35_effects_late(1.0f + cutscene_effect_state); break;
    case 36: cutscene_36_effects_late(1.0f + cutscene_effect_state); break;
    case 37: cutscene_37_effects_late(1.0f + cutscene_effect_state); break;
    case 38: cutscene_38_effects_late(1.0f + cutscene_effect_state); break;
    case 40: cutscene_40_effects_late(1.0f + cutscene_effect_state); break;
    case 41: cutscene_41_effects_late(1.0f + cutscene_effect_state); break;
    case 62: cutscene_62_effects_late(1.0f + cutscene_effect_state); break;
    case 70: cutscene_70_effects_late(1.0f + cutscene_effect_state); break;
    case 72: cutscene_72_effects_late(1.0f + cutscene_effect_state); break;
    case 74: cutscene_74_effects_late(1.0f + cutscene_effect_state); break;
    case 20: cutscene_20_effects_late(mode, 1.0f + cutscene_effect_state); break;
    case 0: room_update_blur(mode); break;
    }
}
