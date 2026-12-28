/* camera/camera_view_setup: 0x001d9ac0 to 0x001d9b50. The grouping is likely. */

#include "vector.h"
#include "game/camera/camera_view_setup.h"
#include "game/camera/camera_modes.h"
#include "game/camera/view_matrix.h"
#include "game/stage/scene_environment.h"

typedef union { Quad align; float value[4]; int words[4]; } VectorView;
typedef struct { Quad row[4]; } MatrixView;

extern void sceVu0ApplyMatrix(VectorView *, MatrixView *, VectorView *);
extern void sceVu0InversMatrix(MatrixView *, MatrixView *);
extern int sceVu0CopyVector(void *, int);
extern void scene_set_eye_position(VectorView *);
extern void scene_set_view_direction(VectorView *);
extern int scene_set_camera_rotation(VectorView *);
extern void camera_get_position(VectorView *);
extern void camera_get_rotation(VectorView *);
extern char camera_saved_position;
extern float camera_saved_axes[3][4];
extern char camera_saved_down_direction;
extern char camera_saved_view_direction;
extern VectorView camera_local_view_axis;
extern VectorView camera_local_down_axis;

void camera_reset_axis_vectors(void)
{
    int i, j;
    float (*m)[4] = camera_saved_axes;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            if (i == j)
                m[j][i] = 1.0f;
            else
                m[j][i] = 0.0f;
        }
    }
}

 int camera_save_view_direction(int x) { return sceVu0CopyVector(&camera_saved_view_direction, x); }

 int camera_save_down_direction(int x) { return sceVu0CopyVector(&camera_saved_down_direction, x); }

 int camera_save_position(int x) { return sceVu0CopyVector(&camera_saved_position, x); }

void camera_update_with_scene(void)
{
    VectorView origin, xAxis, yAxis;
    MatrixView transform;
    float a, b, product;

    a = scene_get_depth_min();
    camera_set_depth_range(a, scene_get_depth_max());
    a = scene_get_near_distance();
    camera_set_clip_range(a, scene_get_far_distance());
    a = scene_get_screen_center_x();
    camera_set_screen_center(a, scene_get_screen_center_y());
    a = scene_get_screen_width();
    product = a * scene_get_screen_scale_x();
    b = scene_get_screen_height();
    camera_set_screen_size(product, b * scene_get_screen_scale_y());
    camera_update(0, 0, 0, 0, 0, 0, 0, 0);
    scene_set_screen_distance(camera_get_screen_distance());
    camera_get_position(&origin);
    origin.words[3] = 0;
    scene_set_eye_position(&origin);
    camera_save_position((int)&origin);
    camera_get_rotation(&origin);
    scene_set_camera_rotation(&origin);
    scene_set_view_matrix((int)camera_get_view_matrix());
    scene_set_screen_matrix((int)camera_get_screen_matrix());
    scene_set_world_screen_matrix((int)camera_get_world_screen_matrix());
    xAxis = camera_local_view_axis;
    yAxis = camera_local_down_axis;
    scene_get_view_matrix(&transform);
    sceVu0InversMatrix(&transform, &transform);
    sceVu0ApplyMatrix(&xAxis, &transform, &xAxis);
    scene_set_view_direction(&xAxis);
    camera_save_view_direction((int)&xAxis);
    sceVu0ApplyMatrix(&yAxis, &transform, &yAxis);
    camera_save_down_direction((int)&yAxis);
}
