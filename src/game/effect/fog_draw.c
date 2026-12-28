/* effect/fog_draw: 0x001ebf00 to 0x001ec060. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "game/effect/fog_draw.h"
#include "game/cutscene/cutscene_screen_effects.h"
#include "game/effect/fog_particles.h"
#include "game/lighting/flashlight.h"
#include "game/lighting/light_manager.h"
#include "game/main/global_flags.h"
#include "game/stage/scene_environment.h"

typedef struct {
    char pad0[0xC];
    short kind;
    short id;
} Info;

typedef struct CameraResult {
    Vector value;
    float extra[4];
} CameraResult;

extern void sceVu0CopyVector(Vector *, const Vector *);
extern void sceVu0CopyMatrix(Vector *, const Vector *);
extern Info *character_get_player(void);
extern void character_get_joint_matrix(void *, int, int, int);
extern void player_get_position(void *);
extern void light_get_fog_point(CameraResult *, int);
typedef unsigned int quad __attribute__((mode(TI)));
extern quad texture_reload_get_entry(unsigned int, unsigned int);
extern void *fog_particles_find_body(unsigned long long);
extern void fog_particles_update(void);
extern void fog_particles_draw(void);
extern void fog_particles_set_screen_matrix(const Vector *);
extern void fog_particles_set_view_matrix(const Vector *);
extern void fog_particles_set_camera_position(const Vector *);
extern void fog_particles_set_spot_light(Vector *, Vector *, const Vector *, float, float, float);
extern int flashlight_get_scaled_light(Vector *);
extern int fog_draw_lit_brightness;
extern int fog_draw_unlit_brightness;
extern const Vector fog_flashlight_up_axis;
extern float fog_flashlight_projection_half_extent;
extern float fog_flashlight_projection_far;
extern float fog_player_cylinder_radius;
extern float fog_player_sphere_radius;
extern char fog_saved_joint_matrix[];
extern const Vector fog_saved_joint_position;
extern const Vector fog_saved_world_screen_matrix[];
extern char fog_saved_world_screen_matrix_alt[];
extern const Vector fog_saved_view_matrix[];
extern char fog_saved_view_matrix_alt[];
extern const Vector fog_saved_player_position;
extern char fog_saved_player_position_alt[];
extern const Vector fog_saved_eye_position;
extern char fog_saved_eye_position_alt[];
extern float fog_saved_screen_distance;
extern float fog_saved_screen_distance;
extern float fog_saved_screen_scale_x;
extern float fog_saved_screen_scale_x;
extern float fog_saved_screen_scale_y;
extern float fog_saved_screen_scale_y;
extern int fog_saved_screen_center_x;
extern unsigned int fog_saved_screen_center_x_alt;
extern int fog_saved_screen_center_y;
extern unsigned int fog_saved_screen_center_y_alt;
extern unsigned int fog_flashlight_is_enabled;

void fog_enable_light(void) {
     fog_flashlight_is_enabled = 1; }

/* Signature and global addresses provisional. */  void fog_disable_light(void) { *(int *)0x1f1d280 = 0; }

void fog_save_camera(void) {
    Info *info;

    if (global_flag_is_set(5) != 0) {
        info = character_get_player();
        character_get_joint_matrix(fog_saved_joint_matrix, info->kind, info->id, 0);
    }
    player_get_position(fog_saved_player_position_alt);
    scene_get_eye_position(fog_saved_eye_position_alt);
    scene_get_world_screen_matrix(fog_saved_world_screen_matrix_alt);
    scene_get_view_matrix(fog_saved_view_matrix_alt);
    fog_saved_screen_distance = scene_get_screen_distance();
    fog_saved_screen_scale_x = scene_get_screen_scale_x();
    fog_saved_screen_scale_y = scene_get_screen_scale_y();
    fog_saved_screen_center_x_alt = (unsigned int)scene_get_screen_center_x();
    fog_saved_screen_center_y_alt = (unsigned int)scene_get_screen_center_y();
}

void fog_draw(int special)
{
    Vector point, first, second, matrix[4], origin, focus[2], view, temporary;
    CameraResult result;
    Vector secondary;
    void *setting = fog_particles_get_texture_slot();

    if (special)
        *(long long *)setting = texture_reload_get_entry(7, 0);
    else
        *(long long *)setting = texture_reload_get_entry(6, 0);
    fog_particles_set_texture_window();
    if (((int)fog_flashlight_is_enabled)) {
        float span;
        origin = fog_flashlight_up_axis;
        fog_particles_enable_light();
        if (flashlight_is_on()) {
            flashlight_get_scaled_light(focus);
            setting = &view;
            fog_particles_set_light_position(setting);
            span = fog_flashlight_projection_half_extent;
            fog_particles_set_spot_light(setting, &temporary, &origin, span, span, fog_flashlight_projection_far);
            fog_particles_set_brightness(fog_draw_lit_brightness, fog_draw_unlit_brightness, .01f);
        } else if (light_has_fog_point()) {
            light_get_fog_point(&result, 0);
            setting = &secondary;
            fog_particles_set_light_position(setting);
            fog_particles_set_point_light(setting, result.extra[1]);
            fog_particles_set_brightness(fog_draw_lit_brightness, fog_draw_unlit_brightness, .01f);
        } else {
            fog_particles_disable_light();
        }
    } else {
        fog_particles_disable_light();
    }

    if (global_flag_is_set(5)) {
        switch (cutscene_effect_get_scene()) {
        case 1:
            fog_particles_set_brightness(140, 140, .01f);
            break;
        case 2:
            return;
        }
        sceVu0CopyVector(&point, &fog_saved_joint_position);
        point.v[3] = 1.0f;
    } else {
        sceVu0CopyVector(&point, &fog_saved_player_position);
    }
    sceVu0CopyVector(&first, &fog_saved_eye_position);
    first.v[3] = 1.0f;
    fog_particles_set_camera_position(&first);
    fog_particles_follow_position(&point);
    sceVu0CopyMatrix(matrix, fog_saved_world_screen_matrix);
    fog_particles_set_screen_matrix(matrix);
    sceVu0CopyMatrix(matrix, fog_saved_view_matrix);
    fog_particles_set_view_matrix(matrix);
    fog_particles_set_zoom(fog_saved_screen_distance);
    fog_particles_set_screen_scale(fog_saved_screen_scale_x, fog_saved_screen_scale_y);
    fog_particles_set_screen_center(fog_saved_screen_center_x, fog_saved_screen_center_y);
    sh3_transfer_quad(&point, &first);
    sh3_transfer_quad(&point, &second);
    first.v[1] -= 650.0f;
    second.v[1] -= 720.0f;
    if (!fog_particles_find_body(1)) {
        fog_particles_set_cylinder(1, &first, fog_player_cylinder_radius);
        fog_particles_set_sphere(2, &second, fog_player_sphere_radius);
    } else if (global_flag_is_set(5)) {
        fog_particles_set_cylinder(1, &first, fog_player_cylinder_radius);
        fog_particles_set_sphere(2, &second, fog_player_sphere_radius);
    } else {
        fog_particles_set_cylinder(1, &first, fog_player_cylinder_radius);
        fog_particles_set_sphere(2, &second, fog_player_sphere_radius);
    }
    fog_particles_update();
    fog_particles_draw();
}
