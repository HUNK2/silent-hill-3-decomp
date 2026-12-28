/* camera/camera_modes: 0x001bf720 to 0x001c0ee0. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-matrix-v1.h"
#include "ps2-helpers/ee-position-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "ps2-helpers/ee-zero-v1.h"
#include "ps2-helpers/vu-geometry-v1.h"
#include "ps2-helpers/vu-scale-v1.h"
#include "ps2-helpers/vu-transform-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "ps2-helpers/vu-xyz-scale-v1.h"
#include "ps2-helpers/vu-xyz-v1.h"
#include "game/camera/camera_modes.h"
#include "game/camera/camera_control.h"
#include "game/camera/view_info.h"
#include "game/camera/view_matrix.h"
#include "game/input/pad_manager.h"
#include "game/main/frame_time.h"

/* The block's element type is uncertain, only its size and alignment are visible. */
typedef struct {
    __int128 data[21];
} Block;

typedef float Vector_1bfd40[4] __attribute__((aligned(16)));

typedef struct Sub {
    char pad0[0x60];
    float f60;
} Sub;

extern int strcpy(int, int);
extern unsigned long long float_to_double(float);
extern unsigned long long softfloat_divide_double(unsigned long long, unsigned long long);
extern float double_to_float(unsigned long long);
extern unsigned long long tan(unsigned long long);
extern void player_get_joint_matrix(int *, int);
extern void player_get_joint_local_matrix(int *, int);
extern void pad_get_mode(int, int *);
extern void player_get_position(Vector_1bfd40 *);
extern void player_get_rotation(int *);
extern void player_get_speed(float *);
extern void player_get_turn_speed(int *);
extern void player_get_move_direction(int *);
extern void player_get_ground_height(int *);
extern void player_get_head_pitch(int *);
extern void player_get_head_yaw(int *);
extern float math_wrap_angle(float);
extern float math_atan2_xy(float, float);
extern float math_sin(float);
extern float math_cos(float);
extern void math_matrix_multiply(int *, int *, int *);
extern void camera_force_look_at(const void *, const void *, float, int);
extern void camera_force_goal_position(float *, void *, int);
extern void camera_set_look_at(void *, void *, float, float);
extern void camera_rotate_matrix_by_angles(const void *, void *);
extern void camera_get_position(Vector *);
extern void camera_get_rotation(Vector *);
extern void camera_set_pose_matrix(int, const Vector *);
extern unsigned char camera_debug_data_file_name[];
extern char camera_default_region_list;
extern int camera_default_region_list_alt;
extern unsigned char camera_null_data_file_name_text[];
extern float camera_debug_orbit_distance;
extern const Vector camera_debug_free_step_vector;
extern const Vector camera_orbit_viewer_step_vector;
extern volatile int camera_goal_speeds;
extern volatile int camera_goal_vertical_acceleration;
extern volatile int camera_goal_horizontal_max_speed;
extern volatile int camera_goal_vertical_max_speed;
extern volatile int camera_look_at_speeds;
extern volatile int camera_look_at_yaw_acceleration;
extern volatile int camera_look_at_pitch_max_speed;
extern volatile int camera_look_at_yaw_max_speed;
extern volatile int camera_shake_wave_time;
extern int camera_player_state_position;
extern int camera_player_rotation;
extern int camera_player_state_turn_speed_x;
extern int camera_player_state_turn_speed;
extern int camera_player_state_turn_speed_z;
extern float camera_player_state_speed;
extern int camera_player_state_move_direction;
extern volatile int camera_work;
extern char *camera_region_lists;
extern int camera_flags;
extern volatile int camera_flags_alt;
extern volatile int camera_entry_view_is_requested;
extern volatile int camera_shake_strength;
extern volatile float camera_min_player_distance;
extern volatile float camera_look_at_max_y;
extern float camera_framing_height_shift;
extern Sub *camera_current_region_alt;
extern int camera_player_focus_joint_matrix;
extern int camera_player_focus_joint_local_matrix;
extern const Matrix camera_player_focus_matrix;
extern int camera_player_focus_matrix_alt;
extern int camera_player_state_head_pitch;
extern int camera_player_state_head_yaw;
extern int camera_player_state_ground_height;
extern float camera_debug_orbit_yaw;
extern float camera_debug_orbit_roll;
extern float camera_debug_orbit_height_offset;
extern float camera_orbit_viewer_screen_distance;
extern int camera_callback_frames_left;
extern int camera_callback_ends_with_cut;
extern int camera_debug_control_is_disabled;
extern int D_01e77a18;
extern int D_01e77a1c;
extern float D_01e77b20;
extern float D_01e77b24;
extern int camera_mode;
extern int camera_motion_is_continuous;
extern int camera_previous_motion_is_continuous;
extern int camera_player_low_point_raise;
extern int camera_view_node;
extern Vector_1bfd40 camera_view_node_local_matrix[4];
extern int camera_view_node_parent;
extern Vector camera_shown_rotation;
extern int camera_region_lists_alt;
extern int camera_mode;
extern int camera_motion_is_continuous;
extern int camera_player_low_point_raise;
extern void (*camera_callback)(float *, int *, float *, int *, float *);

void camera_reset(int arg0)
{
    extern const Block camera_default_region;
    extern Block camera_current_region;
    if (arg0 != 0) {
        camera_region_lists_alt = arg0;
    }
    camera_current_region = camera_default_region;
    camera_activate();
    camera_mode = 0;
    camera_motion_is_continuous = 0;
    camera_player_low_point_raise = 0;
    camera_flags_alt |= 0x1c;
    camera_flags_alt &= ~3;
    camera_framing_height_shift = -200.0f;
}

void camera_init(void) {
    extern const __int128 camera_default_region[0x15];
    extern __int128 camera_current_region[0x15];
    int i;
    __int128 *dst;
    const __int128 *src;
    camera_mode = 0;
    camera_motion_is_continuous = 0;
    camera_player_low_point_raise = 0;
    camera_init_view();
    camera_work = 0;
    camera_region_lists_alt = (int)&camera_default_region_list_alt;
    camera_shake_strength = 0;
    src = camera_default_region;
    dst = camera_current_region;
    i = 0x15;
    do {
        *dst++ = *src++;
    } while (--i > 0);
    camera_entry_view_is_requested = 0;
    camera_min_player_distance = -1.0f;
    camera_shake_wave_time = 0;
    camera_look_at_max_y = 50000.0f;
    camera_look_at_speeds = 0;
    camera_look_at_yaw_acceleration = 0;
    camera_look_at_pitch_max_speed = 0;
    camera_look_at_yaw_max_speed = 0;
    camera_goal_speeds = 0;
    camera_goal_vertical_acceleration = 0;
    camera_goal_horizontal_max_speed = 0;
    camera_goal_vertical_max_speed = 0;
}

void camera_init_debug_state(void)
{
    camera_debug_control_is_disabled = 0;
    D_01e77b20 = -0.5f;
    D_01e77a18 = 1;
    D_01e77b24 = -180.0f;
    D_01e77a1c = 1;
    strcpy((int)camera_debug_data_file_name,(int)camera_null_data_file_name_text);
}

 int camera_is_last_motion_continuous(void) { if (camera_mode==1) return camera_previous_motion_is_continuous; return camera_motion_is_continuous; }

 void camera_update(int unused1, int unused2, int unused3, int unused4, int unused5, int unused6, int unused7, int unused8) { camera_run_mode(); }

/* SH3_RODATA 0x003bf930 */
void camera_run_mode(void) {
    if (camera_mode == 1) {
        return;
    }
    camera_read_player_state();
    switch (camera_mode) {
    case 2:
        if (camera_callback_frames_left != 999999) {
            camera_callback_frames_left--;
        }
        if (camera_callback_frames_left < 0) {
            camera_end_callback(camera_callback_ends_with_cut);
        } else {
            float v1[4];
            float v2[4];
            int p1, p2;
            float f;
            camera_callback(v1, &p1, v2, &p2, &f);
            camera_force_goal_position(v1, 0, p1);
            camera_force_look_at(v2, 0, f, p2);
        }
    case 0:
        camera_motion_is_continuous = camera_update_follow();
        break;
    case 5:
        camera_update_debug_orbit();
        break;
    case 3:
        camera_update_debug_free(0);
        camera_update_screen_matrix();
        break;
    case 4:
        camera_update_debug_free(1);
        camera_update_screen_matrix();
        break;
    case 7:
        camera_update_debug_free(2);
        camera_update_screen_matrix();
        break;
    case 8:
        camera_update_orbit_viewer();
        break;
    case 1:
        return;
    }
    camera_update_view();
}

void camera_read_player_state(void) {
    player_get_position((Vector_1bfd40 *)&camera_player_state_position);
    player_get_rotation(&camera_player_rotation);
    camera_player_state_turn_speed_x = 0;
    player_get_turn_speed(&camera_player_state_turn_speed);
    camera_player_state_turn_speed_z = 0;
    player_get_speed(&camera_player_state_speed);
    camera_player_state_speed = (500.0f * camera_player_state_speed) * frame_time_get_rate();
    player_get_move_direction(&camera_player_state_move_direction);
    player_get_ground_height(&camera_player_state_ground_height);
    player_get_head_pitch(&camera_player_state_head_pitch);
    player_get_head_yaw(&camera_player_state_head_yaw);
    player_get_joint_matrix(&camera_player_focus_joint_matrix, 6);
    player_get_joint_local_matrix(&camera_player_focus_joint_local_matrix, 6);
    math_matrix_multiply(&camera_player_focus_matrix_alt, &camera_player_focus_joint_matrix, &camera_player_focus_joint_local_matrix);
}

void camera_get_player_focus_point(Vector *destination)
{
    Matrix transform;
    Vector basis;
    sh3_copy_matrix4(&transform, &camera_player_focus_matrix);
    sh3_zero_quad(&basis);
    basis.v[1] = -50.0f;
    sh3_geo_transform_basis(&basis, &transform, &basis);
    sh3_vu_add4(destination, &basis, &transform.row[3]);
    destination->v[1] += -150.0f;
    destination->v[3] = 1.0f;
}

 void camera_set_data(char *p) { if (p) camera_region_lists=p; else camera_region_lists=&camera_default_region_list; }

void camera_apply_cutscene_view(int arg0,int arg1,float arg2,float arg3)
{
    float fVar1;

    fVar1 = camera_angle_to_screen_distance(arg3);
    camera_set_look_at((void *)arg0, (void *)arg1, arg2, fVar1);
}

float camera_angle_to_screen_distance(float arg0)
{
    unsigned long long uVar1;
    unsigned long long uVar2;
    float fVar3;

    uVar1 = float_to_double(arg0);
    uVar1 = tan(uVar1);
    uVar2 = float_to_double(290.9091f);
    uVar1 = softfloat_divide_double(uVar2,uVar1);
    fVar3 = double_to_float(uVar1);
    return fVar3;
}

void camera_update_debug_orbit(void)
{
    int mode;
    Vector_1bfd40 center, angles;
    volatile float *yaw, *roll;
    float bearing, xOffset, y, tilt, yawAngle;

    player_get_position(&center);
    if (camera_debug_control_is_disabled)
        return;
    pad_get_mode(1, &mode);
    if (mode != 4)
        return;

    if (pad_is_button_on(1, 0, 0x1000))
        camera_debug_orbit_distance -= 50.0f;
    if (pad_is_button_on(1, 0, 0x2000))
        camera_debug_orbit_distance += 50.0f;
    if (pad_is_button_on(1, 0, 0x4000))
        camera_debug_orbit_yaw -= 0.05235987901687622f;
    if (pad_is_button_on(1, 0, 0x8000))
        camera_debug_orbit_yaw += 0.05235987901687622f;
    if (pad_is_button_on(1, 0, 0x100))
        camera_debug_orbit_height_offset -= 50.0f;
    if (pad_is_button_on(1, 0, 0x400))
        camera_debug_orbit_height_offset += 50.0f;
    if (pad_is_button_on(1, 1, 0x800))
        camera_debug_orbit_roll -= 0.05235987901687622f;
    if (pad_is_button_on(1, 1, 0x200))
        camera_debug_orbit_roll += 0.05235987901687622f;

    camera_debug_orbit_yaw = math_wrap_angle(camera_debug_orbit_yaw);
    if (camera_debug_orbit_distance < 250.0f)
        camera_debug_orbit_distance = 250.0f;
    camera_view_node = 0;
    camera_view_node_parent = 0;
    tilt = math_atan2_xy(camera_debug_orbit_distance, -camera_debug_orbit_height_offset);
    yawAngle = camera_debug_orbit_yaw;
    yaw = &angles[1];
    roll = &angles[2];
    angles[0] = -tilt;
    *yaw = yawAngle;
    *roll = camera_debug_orbit_roll;
    angles[3] = 1.0f;
    angles[0] = math_wrap_angle(angles[0]);
    *yaw = math_wrap_angle(*yaw);
    *roll = math_wrap_angle(*roll);
    sh3_vu_identity4(camera_view_node_local_matrix);
    camera_rotate_matrix_by_angles(&angles, camera_view_node_local_matrix);

    bearing = math_wrap_angle(3.14159274f + camera_debug_orbit_yaw);
    xOffset = math_sin(bearing) * camera_debug_orbit_distance;
    xOffset = center[0] + xOffset;
    y = -500.0f + center[1];
    camera_view_node_local_matrix[3][0] = xOffset;
    camera_view_node_local_matrix[3][1] = y + camera_debug_orbit_height_offset;
    camera_view_node_local_matrix[3][2] = center[2] + camera_debug_orbit_distance * math_cos(bearing);
}

void camera_update_debug_free(int mode)
{
    Vector angles, position;
    Vector camera[4];
    Vector offset = camera_debug_free_step_vector;
    Vector rotation[4];
    int status;
    float scale, step, movement;
    float *angle;
    int port;

    if (mode == 2) {
        port = 0;
    } else {
        if (camera_debug_control_is_disabled)
            return;
        pad_get_mode(1, &status);
        if (status != 4)
            return;
        port = 1;
    }

    camera_get_position(&position);
    scale = 500.0f;
    sh3_xyzscale_reciprocal(&position, &position, scale);
    camera_get_rotation(&angles);
    if (mode == 1)
        step = 0.05235987901687622f;
    else
        step = 0.01745329238474369f;

    if (pad_is_button_on(port, 0, 0x100)) {
        angles.v[0] += step;
        if (!(angles.v[0] <= 1.5707963705062866f))
            angles.v[0] = 1.5707963705062866f;
    }
    if (pad_is_button_on(port, 0, 0x400)) {
        angles.v[0] -= step;
        if (angles.v[0] < -1.5707963705062866f)
            angles.v[0] = -1.5707963705062866f;
    }
    if (pad_is_button_on(port, 0, 0x200))
        angles.v[1] += step;
    if (pad_is_button_on(port, 0, 0x800))
        angles.v[1] -= step;

    if (pad_is_button_on(port, 0, 0x40)) {
        if (mode == 1) {
            position.v[1] -= .1f;
        } else {
            offset.v[1] = -.1f;
            sh3_vu_identity4(rotation);
            camera_rotate_matrix_by_angles(&angles, rotation);
            sh3_transform_vector(&offset, rotation, &offset);
            sh3_xyz_add(&position, &position, &offset);
        }
    }
    if (pad_is_button_on(port, 0, 0x10)) {
        if (mode == 1) {
            position.v[1] += .1f;
        } else {
            offset.v[1] = .1f;
            sh3_vu_identity4(rotation);
            camera_rotate_matrix_by_angles(&angles, rotation);
            sh3_transform_vector(&offset, rotation, &offset);
            sh3_xyz_add(&position, &position, &offset);
        }
    }
    if (pad_is_button_on(port, 0, 0x1000)) {
        if (mode == 1) {
            angle = &angles.v[1];
            movement = .1f * math_sin(*angle);
            position.v[0] += movement;
            movement = .1f * math_cos(*angle);
            position.v[2] += movement;
        } else {
            offset.v[2] = .1f;
            sh3_vu_identity4(rotation);
            camera_rotate_matrix_by_angles(&angles, rotation);
            sh3_transform_vector(&offset, rotation, &offset);
            sh3_xyz_add(&position, &position, &offset);
        }
    }
    if (pad_is_button_on(port, 0, 0x2000)) {
        if (mode == 1) {
            angle = &angles.v[1];
            movement = .1f * math_sin(3.1415927410125732f + *angle);
            position.v[0] += movement;
            movement = .1f * math_cos(3.1415927410125732f + *angle);
            position.v[2] += movement;
        } else {
            offset.v[2] = -.1f;
            sh3_vu_identity4(rotation);
            camera_rotate_matrix_by_angles(&angles, rotation);
            sh3_transform_vector(&offset, rotation, &offset);
            sh3_xyz_add(&position, &position, &offset);
        }
    }
    if (pad_is_button_on(port, 0, 0x4000)) {
        angle = &angles.v[1];
        movement = .1f * math_sin(1.5707963705062866f + *angle);
        position.v[0] += movement;
        movement = .1f * math_cos(1.5707963705062866f + *angle);
        position.v[2] += movement;
    }
    if (pad_is_button_on(port, 0, 0x8000)) {
        angle = &angles.v[1];
        movement = .1f * math_sin(*angle - 1.5707963705062866f);
        position.v[0] += movement;
        movement = .1f * math_cos(*angle - 1.5707963705062866f);
        position.v[2] += movement;
    }

    angles.v[0] = math_wrap_angle(angles.v[0]);
    angle = &angles.v[1];
    *angle = math_wrap_angle(*angle);
    angle = &angles.v[2];
    *angle = math_wrap_angle(*angle);
    sh3_vu_identity4(camera);
    camera_rotate_matrix_by_angles(&angles, camera);
    sh3_scale_xyz(&position, &camera[3], scale);
    camera_set_pose_matrix(0, camera);
}

void camera_update_orbit_viewer(void)
{
    extern const Vector camera_orbit_viewer_center;
    extern Vector camera_view_position;
    Vector angles, position;
    Vector camera[4];
    Vector offset = camera_orbit_viewer_step_vector;
    Vector rotation[4];
    float *angle;
    float distance_increase, distance_decrease;
    float orbit_yaw, horizontal, depth;
    float adjusted;

    camera_get_position(&position);
    camera_get_rotation(&angles);
    if (pad_is_button_on(0, 0, 0x100)) {
        angles.v[0] += 0.01745329238474369f;
        if (!(angles.v[0] <= 1.5707963705062866f))
            angles.v[0] = 1.5707963705062866f;
    }
    if (pad_is_button_on(0, 0, 0x400)) {
        angles.v[0] -= 0.01745329238474369f;
        if (angles.v[0] < -1.5707963705062866f)
            angles.v[0] = -1.5707963705062866f;
    }
    if (pad_is_button_on(0, 0, 0x200)) {
        /* The local only selects the address register of the distance helper. */
        const float *located;
        angles.v[1] -= 0.0872664675116539f;
        located = position.v;
        distance_decrease = sh3_fpu_distance_xz(camera_orbit_viewer_center.v, located);
        orbit_yaw = math_wrap_angle(3.1415927410125732f + angles.v[1]);
        adjusted = distance_decrease * math_sin(orbit_yaw);
        position.v[0] = camera_orbit_viewer_center.v[0] + adjusted;
        adjusted = distance_decrease * math_cos(orbit_yaw);
        position.v[2] = camera_orbit_viewer_center.v[2] + adjusted;
    } else if (pad_is_button_on(0, 0, 0x800)) {
        const float *located;
        angles.v[1] += 0.0872664675116539f;
        located = position.v;
        distance_increase = sh3_fpu_distance_xz(camera_orbit_viewer_center.v, located);
        orbit_yaw = math_wrap_angle(3.1415927410125732f + angles.v[1]);
        horizontal = distance_increase * math_sin(orbit_yaw);
        position.v[0] = camera_orbit_viewer_center.v[0] + horizontal;
        depth = distance_increase * math_cos(orbit_yaw);
        position.v[2] = camera_orbit_viewer_center.v[2] + depth;
    } else if (pad_is_button_on(0, 0, 0x1000)) {
        offset.v[2] = 50.0f;
        sh3_vu_identity4(rotation);
        camera_rotate_matrix_by_angles(&angles, rotation);
        sh3_transform_vector(&offset, rotation, &offset);
        sh3_xyz_add(&position, &position, &offset);
    } else if (pad_is_button_on(0, 0, 0x2000)) {
        offset.v[2] = -50.0f;
        sh3_vu_identity4(rotation);
        camera_rotate_matrix_by_angles(&angles, rotation);
        sh3_transform_vector(&offset, rotation, &offset);
        sh3_xyz_add(&position, &position, &offset);
    }

    if (pad_is_button_on(0, 0, 0x40))
        position.v[1] -= 50.0f;
    if (pad_is_button_on(0, 0, 0x10))
        position.v[1] += 50.0f;
    if (pad_is_button_on(0, 0, 0x80)) {
        float step = 10.0f;
        float fov = camera_orbit_viewer_screen_distance;
        adjusted = fov + step;
        camera_orbit_viewer_screen_distance = adjusted;
        if (!(adjusted <= 3000.0f))
            camera_orbit_viewer_screen_distance = 3000.0f;
    } else if (pad_is_button_on(0, 0, 0x20)) {
        adjusted = camera_orbit_viewer_screen_distance - 10.0f;
        camera_orbit_viewer_screen_distance = adjusted;
        if (adjusted < 50.0f)
            camera_orbit_viewer_screen_distance = 50.0f;
    }
    camera_set_screen_distance(camera_orbit_viewer_screen_distance);
    pad_is_button_on(0, 0, 0x4000);
    pad_is_button_on(0, 0, 0x8000);

    angles.v[0] = math_wrap_angle(angles.v[0]);
    angle = &angles.v[1];
    *angle = math_wrap_angle(*angle);
    angle = &angles.v[2];
    *angle = math_wrap_angle(*angle);
    sh3_vu_identity4(camera);
    camera_rotate_matrix_by_angles(&angles, camera);
    {
        /* An untyped local for the same reason as above. */
        const void *from;
        from = &position;
        sh3_position_copy(&camera[3], from);
    }
    camera_set_pose_matrix(0, camera);
    sh3_transfer_quad(&position, &camera_view_position);
    sh3_transfer_quad(&angles, &camera_shown_rotation);
}

/* SH3_RODATA 0x003bf960 */
void camera_set_mode(unsigned int a0, Vec4 *a1) {
    extern Vec4 camera_view_position;
    extern Vec4 camera_orbit_viewer_center;
    camera_mode = a0;
    switch (a0) {
    case 0:
        camera_start_zoom(0, camera_current_region_alt->f60);
        break;
    case 1:
        camera_motion_is_continuous = 0;
        camera_previous_motion_is_continuous = 0;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        break;
    case 7:
    case 8:
        camera_motion_is_continuous = 0;
        camera_player_low_point_raise = 0;
        camera_init_view();
        camera_reset_with_data(0);
        camera_activate();
        camera_start_zoom(0, 0.0f);
        camera_flags |= 0x40;
        switch (a0) {
        case 7:
            if (a1) {
                sh3_copy_quad(&camera_view_position, a1);
                camera_view_position.w = 1.0f;
            }
            break;
        case 8:
            if (a1) {
                sh3_copy_quad(&camera_orbit_viewer_center, a1);
                camera_orbit_viewer_center.w = 1.0f;
                camera_orbit_viewer_screen_distance = 448.0f;
                a1->y -= 500.0f;
                a1->z -= 2250.0f;
                sh3_copy_quad(&camera_view_position, a1);
                camera_view_position.w = 1.0f;
            }
            break;
        }
        break;
    }
}

/* Signature and global addresses provisional. */  int camera_get_mode(void) { return *(int *)0x1e77b30; }

void camera_set_callback(void (*callback)(float *, int *, float *, int *, float *), int arg1, int arg2)
{
    camera_callback = callback;
    camera_callback_frames_left = arg1;
    camera_mode = 2;
    camera_callback_ends_with_cut = arg2;
}

void camera_end_callback(int arg0)
{
    camera_set_mode(0,0);
    camera_flags = camera_flags & 0xfffffffc;
    if (arg0 != 0) {
        camera_flags = camera_flags | 0x1c;
    }
}
