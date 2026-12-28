/* lighting/environment_light: 0x001c65b0 to 0x001c6af0. The grouping is likely. */

#include "vector.h"
#include "game/lighting/environment_light.h"
#include "game/graphics/gs_display.h"
#include "game/lighting/flashlight.h"
#include "game/lighting/light_manager.h"
#include "game/map/map_vu_program.h"
#include "game/stage/scene_environment.h"

typedef struct {
    Vec4 r[4];
} Mat;
/* Inferred lighting vectors and environment colors. */

extern void memset(void *, int, int);
extern void sceVu0MulMatrix(Mat *, Mat *, Mat *);
extern void sceVu0OuterProduct(Vec4 *, Vec4 *, Vec4 *);
extern void sceVu0Normalize(Vec4 *, Vec4 *);
extern void sceVu0InversMatrix(Mat *, Mat *);
extern void sceVu0AddVector(float *,float *,float *);
extern void sceVu0ScaleVector(void *, void *, float);
extern void sceVu0TransMatrix(Vec4 *, Vec4 *, Vec4 *);
extern int sceVu0CopyVector(void *, void *);
extern int sceVu0CopyMatrix(void *, void *);
extern void sceVu0UnitMatrix(Mat *);
extern int scene_get_world_spot_light(float *, int);
extern void light_add_spot_world(float *, float *, float *, float *, int);
extern void gs_display_set_clear_color(unsigned,unsigned,unsigned,unsigned);
extern Vec4 environment_spot_up_vector;
extern float environment_spot_projection_scale;
extern char environment_map_color_limit;
extern Vector environment_ambient_bias;
extern char environment_spot_matrix;
extern Mat environment_spot_matrix_alt;

 float environment_get_fog_offset(void) { return scene_get_fog_offset(); }

 float environment_get_fog_scale(void) { return scene_get_fog_scale(); }

 int environment_get_spot_matrix(void *p) { return sceVu0CopyMatrix(p, &environment_spot_matrix); }

void environment_build_spot_matrix(float arg2, float unused2, Vec4 *arg0, Vec4 *arg1) {
    Vec4 up = environment_spot_up_vector;
    Mat view;
    Mat proj;
    sceVu0UnitMatrix(&view);
    sceVu0UnitMatrix(&proj);
    sceVu0ScaleVector(&view.r[2], arg1, 1.0f);
    sceVu0OuterProduct(&view.r[0], &up, &view.r[2]);
    sceVu0OuterProduct(&view.r[1], &view.r[0], &view.r[2]);
    sceVu0Normalize(&view.r[0], &view.r[0]);
    sceVu0Normalize(&view.r[1], &view.r[1]);
    sceVu0Normalize(&view.r[2], &view.r[2]);
    sceVu0TransMatrix((Vec4 *)&view, (Vec4 *)&view, arg0);
    sceVu0InversMatrix(&view, &view);
    {
        float t = arg2 * environment_spot_projection_scale;
        proj.r[2].z = 0.0f;
        proj.r[3].w = 0.0f;
        proj.r[3].z = 1.0f;
        proj.r[2].w = 1.0f;
        proj.r[1].y = t;
        proj.r[0].x = t;
    }
    sceVu0MulMatrix(&environment_spot_matrix_alt, &proj, &view);
}

void environment_clear_colors(void)
{
    extern unsigned char environment_colors[];
    memset(environment_colors, 0, 0x50);
}

 int environment_get_map_ambient(void *p) {
    extern char environment_colors; return sceVu0CopyVector(p, &environment_colors); }

 int environment_get_character_ambient(void *p) {
    extern char environment_character_ambient; return sceVu0CopyVector(p, &environment_character_ambient); }

 int environment_get_colored_map_ambient(void *p) {
    extern char environment_colored_map_ambient; return sceVu0CopyVector(p, &environment_colored_map_ambient); }

 int environment_get_colored_map_light_scale(void *p) {
    extern char environment_colored_map_light_scale; return sceVu0CopyVector(p, &environment_colored_map_light_scale); }

 int environment_get_map_vertex_color_scale(void *p) {
    extern char environment_map_vertex_color_scale; return sceVu0CopyVector(p, &environment_map_vertex_color_scale); }

 int environment_get_map_color_limit(void *p) { return sceVu0CopyVector(p, &environment_map_color_limit); }

void environment_apply_colors(void)
{
    extern float environment_character_ambient[];
    extern float environment_colors[];
    extern float environment_colored_map_ambient[];
    extern float environment_colored_map_light_scale[];
    extern float environment_map_vertex_color_scale[];
    float v[4];
    Vector base=environment_ambient_bias;
    float rgb[4],rgba[4];
    sceVu0ScaleVector(base.v,base.v,0);
    scene_get_ambient_color(v);
    sceVu0ScaleVector(environment_character_ambient,v,2);
    environment_character_ambient[3]=127;
    sceVu0AddVector(environment_colors,v,base.v);
    sceVu0ScaleVector(v,v,0);
    v[3]=0;
    sceVu0AddVector(environment_colors,environment_colors,v);
    scene_get_colored_map_ambient(v);
    sceVu0AddVector(environment_colored_map_ambient,v,base.v);
    sceVu0ScaleVector(v,v,0);
    v[3]=0;
    sceVu0AddVector(environment_colored_map_ambient,environment_colored_map_ambient,v);
    scene_get_colored_map_light_scale(v);
    sceVu0CopyVector(environment_colored_map_light_scale,v);
    scene_get_map_vertex_color_scale(v);
    sceVu0CopyVector(environment_map_vertex_color_scale,v);
    scene_get_fog_color(rgb);
    scene_get_background_color(rgba);
    gs_display_set_clear_color(rgba[0],rgba[1],rgba[2],rgba[3]);
    gs_display_set_fog_color(rgb[0],rgb[1],rgb[2]);
    map_vu_set_light_counts(light_count_spots_world(),light_count_points_world(),flashlight_is_on());
}

void environment_update_lights(int a0) {
    float v1[4];
    float v2[4];
    float v3[4];
    float v4[4];

    light_begin_frame(a0);
    switch (a0) {
    default:
        if (scene_get_world_spot_light(v1, 0) != 0) {
            light_add_spot_world(v1, v2, v3, v4, 0);
        }
        break;
    case 1:
        flashlight_refresh();
        break;
    }
    flashlight_swap_buffers();
    light_load_directional_world();
    light_load_scene();
}
