/* map/map_part_transform: 0x001c2930 to 0x001c2b80. The grouping is likely. */

#include "game/map/map_part_transform.h"
#include "game/map/background_node.h"

typedef struct Block Block;

/* Matrix offsets and reset field inferred from the three operations. */
/* Lookup key and matrix-like 64-byte field are provisional. */
struct Block {
    __int128 row[4];
};
typedef struct {
    unsigned char prefix[0x60];
    Block matrix, inverse_matrix;
    unsigned char unknown[0x230];
    const Block *original_matrix;
    int matrix_is_changed;
    int reserved[2];
    Block requested_matrix;
} Object;
typedef struct {
    int w[16];
} __attribute__((aligned(16))) Mtx;
typedef struct {
    char pad0[0x310];
    int f310;
    int f314;
    int pad318[2];
    char f320[0x40];
} Node;
typedef struct {
    char pad00[0x310];
    int f310;
} Sub;

extern void sceVu0InversMatrix(Block *, const Block *);
extern int sceVu0CopyMatrix(void *, const void *);
extern void sceVu0UnitMatrix(Mtx *);
extern void sceVu0RotMatrixZ(Mtx *, Mtx *, float);
extern void sceVu0RotMatrixX(Mtx *, Mtx *, float);
extern void sceVu0RotMatrixY(Mtx *, Mtx *, float);
extern void math_matrix_multiply(char *, int, Mtx *);

void background_node_init_matrix(void *arg)
{
    Object *object = arg;
    const Block *source = object->original_matrix;
    sceVu0CopyMatrix(&object->matrix, source);
    sceVu0InversMatrix(&object->inverse_matrix, source);
    sceVu0CopyMatrix(&object->requested_matrix, source);
    object->matrix_is_changed = 0;
}

void background_part_rotate(int a0, int a1, float f12) {
    Mtx m;
    Node *n;

    n = background_node_find_by_type(3, a0);
    if (n == 0) {
        return;
    }
    sceVu0UnitMatrix(&m);
    switch (a1) {
        case 0:
            sceVu0RotMatrixX(&m, &m, f12);
            break;
        case 1:
            sceVu0RotMatrixY(&m, &m, f12);
            break;
        case 2:
        default:
            sceVu0RotMatrixZ(&m, &m, f12);
            break;
    }
    math_matrix_multiply(n->f320, n->f310, &m);
    n->f314 = 1;
}

 void background_part_rotate_y(int a, float angle) {
    background_part_rotate(a, 1, angle); }

 void background_part_rotate_z(int a, float angle) {
    background_part_rotate(a, 2, angle); }

void background_part_set_matrix(int arg0, char *arg1)
{
    Node *node = background_node_find_by_type(3, arg0);

    if (node != 0) {
        sceVu0CopyMatrix(node->f320, arg1);
        node->f314 = 1;
    }
}

int background_part_copy_base_matrix(int key, Block *out)
{
    unsigned char *record = background_node_find_by_type(3, key);
    if (!record)
        return 0;
    sceVu0CopyMatrix(out, (const Block *)(record + 0x60));
    return 1;
}

int background_part_get_matrix(int key, Block *out)
{
    unsigned char *record = background_node_find_by_type(3, key);
    if (!record)
        return 0;
    sceVu0CopyMatrix(out, (const Block *)(record + 0x320));
    return 1;
}

int background_part_get_original_matrix(int a0, void *a1) {
    Sub *s = background_node_find_by_type(3, a0);
    if (s == 0) {
        return 0;
    }
    sceVu0CopyMatrix(a1, (void *)s->f310);
    return 1;
}
