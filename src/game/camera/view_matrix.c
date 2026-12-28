/* camera/view_matrix: 0x001b6370 to 0x001b67e0. The grouping is well supported. */

#include "vector.h"
#include "ps2-helpers/ee-matrix-v1.h"
#include "ps2-helpers/ee-pair-v1.h"
#include "ps2-helpers/ee-rigid-v1.h"
#include "ps2-helpers/ee-store-v1.h"
#include "ps2-helpers/ee-unary-v1.h"
#include "ps2-helpers/vu-components-v1.h"
#include "ps2-helpers/vu-geometry-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/camera/view_matrix.h"
#include "game/main/global_flags.h"
#include "game/stage/scene_environment.h"

typedef struct {
    Quad lanes[2];
} Pair;
typedef float MatrixView[4][4] __attribute__((aligned(16)));
typedef struct {
    unsigned int update_generation;
    unsigned char pad04[12];
    MatrixView local_matrix;
    unsigned char pad50[0x44];
    int parent;
    unsigned char pad98[0x18];
    MatrixView world_matrix;
} TransformState;
/* Copy the static matrix into the local work passed to the update routine. */

typedef struct Node {
    int generation;
    unsigned char pad04[0xc];
    MatrixView local;
    unsigned char pad50[0x44];
    struct Node *parent;
    unsigned char pad98[0x18];
    MatrixView combined;
} Node;
typedef struct {
    volatile int count;
    Node *items[1];
} Stack;

typedef Vector Matrix_1b67e0[4];
typedef struct {
    char reserved[0xb0];
    Matrix_1b67e0 pose;
} Reference;
typedef struct {
    Vector eye;
    Vector aim;
    float roll;
    Reference *parent_node;
} View;

extern void sceVu0ViewScreenMatrix(int *, float, float, float, float, float, float, float, float, float);
extern float math_sin(float);
extern float math_cos(float);
extern void math_matrix_multiply(void *, const void *, const void *);
extern void camera_node_update_chain(Node *head, int generation);
extern float camera_screen_distance;
extern float camera_screen_distance;
extern float camera_screen_width;
extern float camera_screen_width;
extern float camera_screen_height;
extern float camera_screen_height;
extern float camera_screen_center_x;
extern float camera_screen_center_x;
extern float camera_screen_center_y;
extern float camera_screen_center_y;
extern float camera_depth_min;
extern float camera_depth_min;
extern float camera_depth_max;
extern float camera_depth_max;
extern float camera_near_clip_distance;
extern float camera_near_clip_distance;
extern float camera_far_clip_distance_alt;
extern volatile float camera_far_clip_distance;
extern Stack camera_node_chain_stack;
extern int camera_screen_matrix_alt;

/* The source record and global destination are quadword aligned. */
void camera_set_view_matrix(const Pair *source)
{
    extern Pair camera_view_matrix[2];
    Pair *dest;
    sh3_copy_pair(dest = camera_view_matrix, source);
    sh3_copy_pair(dest + 1, source + 1);
}

void camera_set_screen_distance(float scale0)
{
    camera_screen_distance = scale0;
    camera_update_screen_matrix();
}

void camera_set_screen_size(float scale0, float scale1)
{
    camera_screen_width = scale0;
    camera_screen_height = scale1;
    camera_update_screen_matrix();
}

void camera_set_screen_center(float scale0, float scale1)
{
    camera_screen_center_x = scale0;
    camera_screen_center_y = scale1;
    camera_update_screen_matrix();
}

void camera_set_depth_range(float scale0, float scale1)
{
    camera_depth_min = scale0;
    camera_depth_max = scale1;
    camera_update_screen_matrix();
}

void camera_set_clip_range(float scale0, float scale1)
{
    camera_near_clip_distance = scale0;
    camera_far_clip_distance_alt = scale1;
    camera_update_world_screen_matrix();
}

 void * camera_get_view_matrix(void) {
    extern char camera_view_matrix; return &camera_view_matrix; }

 void * camera_get_screen_matrix(void) {
    extern char camera_screen_matrix; return &camera_screen_matrix; }

 void * camera_get_world_screen_matrix(void) {
    extern char camera_world_screen_matrix; return &camera_world_screen_matrix; }

/* Signature and global addresses provisional. */  float camera_get_screen_distance(void) { return *(float *)0x1e71ea0; }

/* Signature and global addresses provisional. */  float camera_get_screen_width(void) { return *(float *)0x1e71ea4; }

/* Signature and global addresses provisional. */  float camera_get_screen_height(void) { return *(float *)0x1e71ea8; }

/* Signature and global addresses provisional. */  float camera_get_depth_max(void) { return *(float *)0x1e71eb8; }

void camera_update_screen_matrix(void) {
    if (global_flag_is_set(0x10) != 0) {
        float divisor = 587.2727f;
        float raw = camera_screen_width;
        float x = raw / divisor;
        sceVu0ViewScreenMatrix(&camera_screen_matrix_alt, camera_screen_distance, x, camera_screen_height / 423.5f, camera_screen_center_x, camera_screen_center_y, camera_depth_min, camera_depth_max, camera_near_clip_distance, camera_far_clip_distance);
    } else {
        float a = scene_get_screen_scale_x();
        float b = scene_get_screen_scale_y();
        sceVu0ViewScreenMatrix(&camera_screen_matrix_alt, camera_screen_distance, a, b, camera_screen_center_x, camera_screen_center_y, camera_depth_min, camera_depth_max, camera_near_clip_distance, camera_far_clip_distance);
    }
    camera_update_world_screen_matrix();
}

void camera_node_init(int id, TransformState *state)
{
    MatrixView *base;
    state->update_generation = 0;
    base = &state->local_matrix;
    state->parent = id;
    sh3_vu_identity4(base);
    sh3_vu_identity4(&state->world_matrix);
}

void camera_update_world_screen_matrix(void)
{
    extern const Matrix camera_view_matrix;
    extern unsigned char camera_world_screen_matrix[];
    extern unsigned char camera_screen_matrix[];
    Matrix m;
    sh3_copy_matrix4(&m, &camera_view_matrix);
    math_matrix_multiply(camera_world_screen_matrix, camera_screen_matrix, &m);
}

/* Node and stack layouts are provisional. The linked parent list must fit the stack. */
void camera_node_update_chain(Node *head, int generation)
{
    MatrixView previous;
    int rebuild;
    Node *node;
    camera_node_chain_stack.count = 0;
    do {
        camera_node_chain_stack.items[camera_node_chain_stack.count] = head;
        ++camera_node_chain_stack.count;
        head = head->parent;
    } while (head);

    sh3_vu_identity4(&previous);
    rebuild = 0;
    goto check;
next:
    --camera_node_chain_stack.count;
    node = camera_node_chain_stack.items[camera_node_chain_stack.count];
    if (node->generation == generation && !rebuild) {
        sh3_store_matrix4(&node->combined, &previous);
        goto check;
    }
    rebuild = 1;
    math_matrix_multiply(&node->combined, &previous, &node->local);
    sh3_store_matrix4(&node->combined, &previous);
    node->generation = generation;
check:
    if (camera_node_chain_stack.count)
        goto next;
}

int camera_build_view_matrix(View *view)
{
    extern Matrix_1b67e0 camera_view_matrix;
    Matrix_1b67e0 rotation, basis, combined;
    Vector difference, squared;
    float distance, planar, angle;
    float x, y, z;

    camera_update_screen_matrix();
    sh3_vec_direction(&view->eye, &view->aim, &difference);
    sh3_geo_square4(&squared, &difference);
    x = squared.v[0];
    y = squared.v[1];
    z = squared.v[2];
    distance = z + (x + y);
    distance = sh3_unary_sqrt(distance);
    if (distance == 0.0f) {
        return 0;
    }
    planar = x + z;
    angle = view->roll;
    planar = sh3_unary_sqrt(planar);
    sh3_vu_identity4(&rotation);
    sh3_vu_identity4(&combined);

    if (angle != 0.0f) {
        sh3_vu_identity4(&basis);
        basis[0].v[0] = math_cos(angle);
        basis[1].v[0] = math_sin(angle);
        basis[0].v[1] = -1.0f * basis[1].v[0];
        basis[1].v[1] = basis[0].v[0];
        math_matrix_multiply(&combined, &rotation, &basis);
    }

    sh3_vu_identity4(&rotation);
    rotation[1].v[1] = planar / distance;
    rotation[2].v[2] = rotation[1].v[1];
    rotation[1].v[2] = difference.v[1] / distance;
    rotation[2].v[1] = -1.0f * rotation[1].v[2];
    math_matrix_multiply(&basis, &combined, &rotation);

    if (planar != 0.0f) {
        sh3_vu_identity4(&rotation);
        rotation[0].v[0] = difference.v[2] / planar;
        rotation[0].v[2] = difference.v[0] / planar;
        rotation[2].v[0] = -1.0f * rotation[0].v[2];
        rotation[2].v[2] = rotation[0].v[0];
        math_matrix_multiply(&combined, &basis, &rotation);
        sh3_store_matrix4(&combined, &basis);
    }

    sh3_vu_scale3(&difference, &view->eye, -1.0f);
    difference.v[3] = 1.0f;
    sh3_geo_transform_basis(&basis[3], &basis, &difference);
    if (view->parent_node) {
        camera_node_update_chain((Node *)view->parent_node, 1);
        sh3_rigid_inverse(&rotation, &view->parent_node->pose);
        math_matrix_multiply(&combined, &rotation, &basis);
        sh3_store_matrix4(&combined, &camera_view_matrix);
    } else {
        sh3_store_matrix4(&basis, &camera_view_matrix);
    }
    camera_update_world_screen_matrix();
    return 1;
}
