/* model/skeleton_rest_pose: 0x00150ea0 to 0x00151040. The grouping is a guess. */

#include "vector.h"
#include "ps2-helpers/ee-pair-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-transpose-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/model/skeleton_rest_pose.h"


typedef struct Node Node;
struct Node {
    int type;
    Node *next;
    char pad08[8];
    Matrix current;
    Vector position;
    Matrix backup;
    Vector savedPosition;
    char padb0[16];
    Vector motion;
};
typedef struct {
    char pad[8];
    Matrix *transforms;
} Source;
typedef struct {
    char pad00[0x260];
    Node *body_joints;
    char pad264[0x9c];
    Source *model_instance;
} Model;

typedef struct Mat4 {
    Vector r0, r1, r2, r3;
} Mat4;
typedef struct Node151040 {
    int f00;
    struct Node151040 *f04;
    char pad08[8];
    Mat4 f10;
    Vector f50;
    Mat4 f60;
    Vector fa0;
} Node151040;
typedef struct Sub151040 {
    char pad00[8];
    Mat4 *f08;
} Sub151040;
typedef struct S151040 {
    char pad00[0x260];
    Node151040 *body_joints;
    char pad264[0x9c];
    Sub151040 *model_instance;
} S151040;

extern void math_matrix_rotate_x(Matrix *, const Matrix *, float);
extern void math_matrix_rotate_y(Matrix *, const Matrix *, float);
extern void math_matrix_rotate_z(Matrix *, const Matrix *, float);
extern void memory_clear(void *, int);
extern void math_matrix_multiply(Matrix *, const Matrix *, const Matrix *);
extern const Vector skeleton_rest_rotation_angles;

void skeleton_get_rest_rotation(Matrix *matrix)
{
    Vector angles = skeleton_rest_rotation_angles;

    sh3_vu_identity4(matrix);
    math_matrix_rotate_z(matrix, matrix, angles.v[2]);
    math_matrix_rotate_y(matrix, matrix, angles.v[1]);
    math_matrix_rotate_x(matrix, matrix, angles.v[0]);
    sh3_transpose4(matrix, matrix);
}

void skeleton_reset_rest_pose(Model *model, float unused2)
{
    Node *node = model->body_joints;
    Source *source = model->model_instance;
    Matrix adjustment;
    unsigned i = 0;

    skeleton_get_rest_rotation(&adjustment);
    while (node) {
        const Matrix *transform = &source->transforms[i];
        sh3_copy_pair(&node->current.row[0], &transform->row[0]);
        sh3_copy_pair(&node->current.row[2], &transform->row[2]);
        math_matrix_multiply(&node->current, &adjustment, &node->current);
        sh3_copy_pair(&node->backup.row[0], &node->current.row[0]);
        sh3_copy_pair(&node->backup.row[2], &node->current.row[2]);
        sh3_copy_quad(&node->position, &node->current.row[3]);
        sh3_copy_quad(&node->savedPosition, &node->backup.row[3]);
        memory_clear(&node->motion, sizeof(Vector));
        node = node->next;
        ++i;
    }
}

void skeleton_copy_source_pose(S151040 *a0, float unused2) {
    Sub151040 *a1 = a0->model_instance;
    Node151040 *p = a0->body_joints;
    int i = 0;
    while (p != 0) {
        Mat4 *source = &a1->f08[i];
        sh3_copy_pair(&p->f10.r0, &source->r0);
        sh3_copy_pair(&p->f10.r2, &source->r2);
        source = &a1->f08[i];
        sh3_copy_pair(&p->f60.r0, &source->r0);
        sh3_copy_pair(&p->f60.r2, &source->r2);
        sh3_copy_quad(&p->f50, &p->f10.r3);
        sh3_copy_quad(&p->fa0, &p->f60.r3);
        p = p->f04;
        i++;
    }
}
