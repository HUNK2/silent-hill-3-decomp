/* lighting/shadow_settings: 0x001ca620 to 0x001cad90. The grouping is likely. */

#include "game/lighting/shadow_settings.h"
#include "game/graphics/gs_display.h"
#include "game/stage/scene_environment.h"

typedef union { __int128 q; unsigned int u[4]; } Vec4i;
typedef struct { unsigned char a0, a1, a2, a3, a4, a5; } Param;
/* Scale RGB with an 8-bit fractional factor, alpha directly as a float. The factors stay within the unsigned conversion range. */
typedef struct { unsigned r, g, b, a; } Color;
typedef unsigned int quad __attribute__((mode(TI)));
typedef unsigned int Q __attribute__((mode(TI)));
typedef struct {
    float f00;
    unsigned char pad04[0x10];
    float f14;
    unsigned char pad18[0x18];
    float f30, f34;
} State;

extern Vec4i shadow_base_color;
extern unsigned char shadow_blur_count;
extern unsigned char shadow_map_blur_count;
extern volatile signed char shadow_blend_mode;
extern signed char shadow_blend_mode_alt;
extern signed char shadow_buffers_are_half_resolution;
extern signed char shadow_half_resolution_is_on;
extern signed char shadow_half_resolution_is_on;
extern unsigned long long shadow_alpha_register_address;
extern long long shadow_test_register_alt;
extern unsigned long long shadow_test_register_address;
extern long long shadow_test_register_address_alt;
extern Color shadow_scaled_color;
extern unsigned long long shadow_map_alpha_register_address;
extern long long shadow_map_test_register_alt;
extern unsigned long long shadow_map_test_register_address;
extern long long shadow_map_test_register_address_alt;
extern Color shadow_scaled_map_color;

void shadow_load_settings(Param *p) {
    extern Vec4i shadow_color;
    extern Vec4i shadow_map_color;
    extern float shadow_color_strength;
    extern float shadow_map_color_strength;
    extern unsigned long long shadow_alpha_register;
    extern unsigned long long shadow_test_register;
    extern unsigned long long shadow_map_alpha_register;
    extern unsigned long long shadow_map_test_register;
    Vec4i v;
    v = shadow_base_color;
    if (p->a0) v.u[3] = p->a0; else v.u[3] = 0x50;
    shadow_color = v;
    if (p->a4) v.u[3] = p->a4; else v.u[3] = 0xd5;
    shadow_map_color = v;
    if (p->a1) shadow_blur_count = p->a1; else shadow_blur_count = 3;
    if (p->a2) shadow_map_blur_count = p->a2; else shadow_map_blur_count = 3;
    {
        int mode = p->a5;
        if (mode >= 3)
            shadow_blend_mode = 0;
        else
            shadow_blend_mode = mode;
    }
    shadow_alpha_register_address = 0x42;
    shadow_map_alpha_register_address = 0x42;
    shadow_alpha_register = (0x80ULL << 32) | 0x46;
    shadow_map_alpha_register = (0x80ULL << 32) | 0x49;
    shadow_color_strength = 1.0f;
    shadow_map_color_strength = 1.0f;
    switch (shadow_blend_mode) {
    case 0:
        shadow_test_register_address = 0x47;
        shadow_map_test_register_address = 0x47;
        shadow_test_register = 0x30002ULL;
        shadow_map_test_register = 0x30002ULL;
        break;
    case 1:
        shadow_map_test_register_address = 0x47;
        shadow_map_test_register = 0x3800dULL;
        shadow_test_register_address = 0x47;
        shadow_test_register = 0x3c002ULL;
        break;
    case 2:
        shadow_test_register_address = 0x47;
        shadow_test_register = 0x34002ULL;
        shadow_map_test_register_address = 0x47;
        shadow_map_test_register = 0x30002ULL;
        break;
    }
}

Color *shadow_get_scaled_color(void)
{
    extern volatile float shadow_color_strength;
    extern Color shadow_color;
    unsigned factor = (unsigned)(shadow_color_strength * 256.0f);
    shadow_scaled_color.r = shadow_color.r * factor >> 8;
    shadow_scaled_color.g = shadow_color.g * factor >> 8;
    shadow_scaled_color.b = shadow_color.b * factor >> 8;
    shadow_scaled_color.a = (unsigned)(shadow_color.a * shadow_color_strength);
    return &shadow_scaled_color;
}

Color *shadow_get_scaled_map_color(void)
{
    extern volatile float shadow_map_color_strength;
    extern Color shadow_map_color;
    unsigned factor = (unsigned)(shadow_map_color_strength * 256.0f);
    shadow_scaled_map_color.r = shadow_map_color.r * factor >> 8;
    shadow_scaled_map_color.g = shadow_map_color.g * factor >> 8;
    shadow_scaled_map_color.b = shadow_map_color.b * factor >> 8;
    shadow_scaled_map_color.a = (unsigned)(shadow_map_color.a * shadow_map_color_strength);
    return &shadow_scaled_map_color;
}

/* Signature provisional. */ void graphics_init_hook_empty(void) {  }

void shadow_set_half_resolution(int a0) {
    shadow_half_resolution_is_on = a0;
    if (shadow_half_resolution_is_on != shadow_buffers_are_half_resolution) {
        switch (a0) {
            case 0:
                gs_display_use_large_shadow_buffer();
                break;
            case 1:
                gs_display_use_small_shadow_buffer();
                break;
        }
    }
    shadow_buffers_are_half_resolution = shadow_half_resolution_is_on;
    shadow_half_resolution_is_on = a0;
    switch (shadow_blend_mode_alt) {
        case 1:
            shadow_map_test_register_address_alt = 0x47LL;
            shadow_map_test_register_alt = 0x3800DLL;
            shadow_test_register_address_alt = 0x47LL;
            shadow_test_register_alt = 0x3C002LL;
            break;
        case 2:
            shadow_test_register_address_alt = 0x47LL;
            shadow_test_register_alt = 0x34002LL;
            break;
    }
}

/* Signature and global addresses provisional. */  signed char shadow_is_half_resolution(void) { return *(signed char *)0x1ed2597; }

/* Signature and global addresses provisional. */  signed char shadow_get_blend_mode(void) { return *(signed char *)0x1ed2595; }

 void * shadow_get_alpha_state(void) {
    extern char shadow_alpha_register; return &shadow_alpha_register; }

 void * shadow_get_test_state(void) {
    extern char shadow_test_register; return &shadow_test_register; }

void shadow_get_color(quad *p) {
    extern quad shadow_color; *p = shadow_color; }

 void shadow_set_color(Q x) {
    extern Q shadow_color; shadow_color=x; }

/* Signature and global addresses provisional. */  void shadow_set_map_blur_count(char x) { *(char *)0x1ed2592 = x; }

/* Signature and global addresses provisional. */  signed char shadow_get_map_blur_count(void) { return *(signed char *)0x1ed2592; }

/* Signature and global addresses provisional. */  signed char shadow_get_blur_count(void) { return *(signed char *)0x1ed2591; }

 void * shadow_get_map_alpha_state(void) {
    extern char shadow_map_alpha_register; return &shadow_map_alpha_register; }

 void * shadow_get_map_test_state(void) {
    extern char shadow_map_test_register; return &shadow_map_test_register; }

 void shadow_set_map_color(Q x) {
    extern Q shadow_map_color; shadow_map_color=x; }

 float shadow_get_near_distance(void) { return scene_get_near_distance(); }

 float shadow_get_view_width(void) { return scene_get_view_width(); }

 float shadow_get_view_height(void) { return scene_get_view_height(); }

 int shadow_get_view_matrix(char *x) { return scene_get_view_matrix((void *)x); }

 int shadow_get_view_clip_matrix(char *x) { return scene_get_view_clip_matrix((void *)x); }

 int shadow_get_world_clip_matrix(char *x) { return scene_get_world_clip_matrix((void *)x); }

void shadow_get_screen_matrix(float *arg0)
{
    scene_get_screen_matrix(arg0);
    if (shadow_half_resolution_is_on == '\x01') {
        float scale = 0.5f;
        arg0[0] *= scale;
        arg0[5] *= scale;
    }
}

void shadow_get_world_screen_matrix(float *arg0)
{
    scene_get_world_screen_matrix(arg0);
    if (shadow_half_resolution_is_on == '\x01') {
        float scale = 0.5f;
        arg0[0] *= scale;
        arg0[5] *= scale;
    }
}

static inline void scale_pair(float *x, float *y, float center, float scale)
{
    float dy = scale * (*y - center);
    float dx = scale * (*x - center);

    *x = center + dx;
    *y = center + dy;
}
void shadow_get_clip_screen_matrix(State *state)
{
    scene_get_clip_screen_matrix(state);
    if (shadow_half_resolution_is_on == 1) {
        state->f00 *= 0.5f;
        state->f14 *= 0.5f;
        scale_pair(&state->f30, &state->f34, 2048.0f, 0.5f);
    }
}
