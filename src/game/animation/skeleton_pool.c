/* animation/skeleton_pool: 0x00140c60 to 0x001410b0. The grouping is well supported. */

#include "vector.h"
#include "ps2-helpers/ee-matrix-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-rigid-v1.h"
#include "ps2-helpers/ee-transpose-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "ps2-helpers/vu-xyz-v1.h"
#include "game/animation/skeleton_pool.h"

typedef struct Node2 Node2;

/* Initialize the fixed-size free list and its accounting fields. */
typedef struct Node {
    int reserved;
    struct Node *next;
    char data[0xd8];
} Node;
struct Node2 {
    Node2 *related;
    Node2 *next;
};
typedef struct { char nodes[0x15e00]; Node2 *free_node_head; unsigned free_node_count; } Pool;
/* 0x15e00 bytes hold 11200 nodes. */
typedef struct {
    Node2 nodes[11200];
    Node2 *free_node_head;
    int free_node_count;
} NodePool;

typedef struct Node_140f60 {
    struct Node_140f60 *parent;
    struct Node_140f60 *next;
    unsigned char reserved[8];
    Matrix transform;
    Vector position;
    unsigned char reserved60[0x40];
    Vector localPosition;
} Node_140f60;
typedef struct {
    unsigned char reserved[8];
    const Matrix *transforms;
} TransformList;

extern void debug_printf(const char *, ...);
extern void *memset(void *, int, unsigned);
extern void math_matrix_rotate_x(Matrix *, const Matrix *, float);
extern void math_matrix_rotate_y(Matrix *, const Matrix *, float);
extern void math_matrix_rotate_z(Matrix *, const Matrix *, float);
extern void math_matrix_multiply(Matrix *, const Matrix *, const Matrix *);
extern const char skeleton_pool_alloc_log_text[];
extern const Vector skeleton_basis_rotation_angles;
extern Node *skeleton_free_node_head;
extern unsigned int skeleton_free_node_count;

void skeleton_pool_init(void)
{
    extern Node skeleton_node_pool[];
    Node *node;
    int i;
    memset(skeleton_node_pool, 0, 0x15e10);
    skeleton_free_node_count = (unsigned int)(400);
    node = skeleton_node_pool;
    i = 0;
    skeleton_free_node_head = node;
    do {
        node->next = node + 1;
        ++node;
        ++i;
    } while (i < 399);
    node->next = 0;
}

void skeleton_pool_free(Node2 *first)
{
    extern Pool skeleton_node_pool;
    if (first != 0) {
        Node2 *node = first;
        Node2 **head = &skeleton_node_pool.free_node_head;
        Node2 *original = *head;
        skeleton_node_pool.free_node_head = first;
        while (node->next) {
            ++skeleton_node_pool.free_node_count;
            node = node->next;
        }
        ++skeleton_node_pool.free_node_count;
        node->next = original;
    }
}

void skeleton_pool_reserve(char *x) {
     skeleton_free_node_count-=(int)x; }

void skeleton_pool_unreserve(unsigned int x) {
     skeleton_free_node_count+=x; }

/* Takes count nodes from the free list and links each to its related node.
   Index 0xff means no relation. */
Node2 *skeleton_pool_alloc(int count, const unsigned char *indices)
{
    extern NodePool skeleton_node_pool[];
    Node2 *current;
    Node2 *first;
    Node2 *last;
    Node2 *related;
    int i;
    int index;

    if (skeleton_node_pool[0].free_node_count < count || count == 0)
        return 0;
    skeleton_node_pool[0].free_node_count -= count;
    last = 0;
    first = current = skeleton_node_pool[0].free_node_head;
    for (i = 0; i < count; i++, indices++) {
        index = *indices;
        if (index == 0xff) {
            current->related = 0;
        } else {
            related = first;
            while (index > 0 && related) {
                related = related->next;
                index--;
            }
            current->related = related;
        }
        last = current;
        current = current->next;
    }
    debug_printf(skeleton_pool_alloc_log_text, count, skeleton_node_pool[0].free_node_count);
    skeleton_node_pool[0].free_node_head = last->next;
    last->next = 0;
    return first;
}

void skeleton_get_basis_matrix(Matrix *matrix)
{
    Vector angles = skeleton_basis_rotation_angles;

    sh3_vu_identity4(matrix);
    math_matrix_rotate_z(matrix, matrix, angles.v[2]);
    math_matrix_rotate_y(matrix, matrix, angles.v[1]);
    math_matrix_rotate_x(matrix, matrix, angles.v[0]);
    sh3_transpose4(matrix, matrix);
}

void skeleton_set_rest_pose(Node_140f60 *node, const void *data)
{
    Matrix basis;
    int index;
    /* The untyped parameter is a guess; a separate typed local is needed. */
    const TransformList *list = data;

    skeleton_get_basis_matrix(&basis);
    for (index = 0; node; node = node->next, ++index) {
        sh3_copy_matrix4(&node->transform, &list->transforms[index]);
        math_matrix_multiply(&node->transform, &basis, &node->transform);
        sh3_copy_quad(&node->position, &node->transform.row[3]);
        if (node->parent) {
            Matrix parentInverse;
            sh3_rigid_inverse(&parentInverse, &node->parent->transform);
            parentInverse.row[3].v[2] = 0.0f;
            parentInverse.row[3].v[1] = 0.0f;
            parentInverse.row[3].v[0] = 0.0f;
            sh3_xyz_sub(&node->localPosition, &node->position, &node->parent->position);
            sh3_vu_transform4(&node->localPosition, &parentInverse, &node->localPosition);
        }
    }
}

/* Signature and global addresses provisional. */ int skeleton_pool_get_free_count(void) { return *(int *)0x484674; }
