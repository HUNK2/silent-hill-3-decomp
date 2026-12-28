/* camera/view_info: 0x001c1830 to 0x001c1950. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/ee-matrix-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "ps2-helpers/ee-zero-v1.h"
#include "game/camera/view_info.h"

typedef struct { __int128 row[4]; } MatrixView;

extern void camera_node_init(int, void *);
extern int camera_build_view_matrix(Quad *);
extern void camera_set_pose_from_angles(void *, void *, Vector *);
extern void camera_matrix_to_angles(Quad *, const Quad *);
extern unsigned char camera_work[];
extern unsigned char camera_eye_position[];
extern float camera_player_heading;
extern Vector camera_view_aim;
extern float camera_view_aim_z;
extern int camera_view_roll;
extern void *camera_view_parent_node;
extern MatrixView camera_view_node_local_matrix;
extern int camera_view_node_parent;
extern Quad camera_view_node_world_matrix;
extern Quad camera_view_node_world_position;

void camera_init_view(void)
{
    extern Vector camera_view;
    extern unsigned char camera_view_node[];
    Vector local;

    sh3_zero_quad(&camera_view);
    sh3_zero_quad(&camera_view_aim);
    camera_view_aim_z = 1.0f;
    camera_view_roll = 0;
    camera_view_parent_node = camera_view_node;
    camera_node_init(0, camera_view_node);

    sh3_zero_quad(&local);
    local.v[1] = camera_player_heading;
    camera_set_pose_from_angles(camera_work, camera_eye_position, &local);
    camera_update_view();
}

void camera_get_position(Quad *destination)
{
    extern const Quad camera_view_position;
    sh3_copy_quad(destination, &camera_view_position);
}

void camera_get_rotation(Quad *destination)
{
    extern const Quad camera_shown_rotation;
    sh3_copy_quad(destination, &camera_shown_rotation);
}

void camera_update_view(void)
{
    extern Quad camera_view;
    extern Quad camera_view_position;
    extern Quad camera_shown_rotation;
    camera_build_view_matrix(&camera_view);
    sh3_transfer_quad(&camera_view_node_world_position, &camera_view_position);
    camera_matrix_to_angles(&camera_shown_rotation, &camera_view_node_world_matrix);
}

void camera_set_pose_matrix(int mode, const MatrixView *source)
{
    extern int camera_view_node;
    camera_view_node_parent = mode;
    camera_view_node = 0;
    sh3_copy_matrix4(&camera_view_node_local_matrix, source);
}
