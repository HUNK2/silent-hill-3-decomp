/* math/effect_math: 0x001db040 to 0x001db410. The grouping is a guess. */

#include "vector.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "ps2-helpers/ee-transpose-v1.h"
#include "ps2-helpers/vu-cross-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/math/effect_math.h"
#include "game/stage/scene_environment.h"

typedef struct { Quad row[4]; } MatrixView;
typedef float Matrix_1db310[4][4] __attribute__((aligned(16)));

extern int math_matrix_multiply(void *, void *, const void *);

void effect_get_billboard_for_axis(MatrixView *result, int row)
{
    MatrixView basis;
    scene_get_view_matrix(&basis);
    sh3_vu_identity4(result);
    sh3_transfer_quad(&basis.row[row], &result->row[row]);
    sh3_transpose_basis(&basis, &basis);
    math_matrix_multiply(result, &basis, result);
}

void effect_get_axis_billboard_matrix(MatrixView *result, const MatrixView *source)
{
    MatrixView basis, orientation;
    scene_get_view_matrix(&basis);
    sh3_vu_identity4(&orientation);
    sh3_vu_transform4(&orientation.row[1], &basis, &source->row[1]);
    sh3_cross3(&orientation.row[0], &orientation.row[1], &orientation.row[2]);
    sh3_vu_normalize3(&orientation.row[0], &orientation.row[0]);
    sh3_vu_normalize3(&orientation.row[1], &orientation.row[1]);
    sh3_transpose_basis(&basis, &basis);
    math_matrix_multiply(result, &basis, &orientation);
}

void effect_build_billboard_matrix(Matrix_1db310 *matrix)
{
    scene_get_view_matrix(matrix);
    sh3_transpose_basis(matrix, matrix);
}

void effect_get_depth_biased_matrix(float arg0, char *arg1)
{
    unsigned char auStack_40 [64];

    scene_get_screen_matrix(arg1);
    scene_get_view_matrix(auStack_40);
    *(float *)((int)arg1 + 0x28) = *(float *)((int)arg1 + 0x28) + arg0;
    math_matrix_multiply((void *)arg1,(void *)arg1,auStack_40);
}

float math_remap(float a,float b,float c,float d,float x){return c+((d-c)*(x-a))/(b-a);}

float math_remap_clamped(float f12, float f13, float f14, float f15, float f16) {
    float val = f14 + (((f15 - f14) * (f16 - f12)) / (f13 - f12));
    if (f14 < f15) {
        if (val < f14) {
            val = f14;
        } else if (val > f15) {
            val = f15;
        }
    } else {
        if (val < f15) {
            val = f15;
        } else if (val > f14) {
            val = f14;
        }
    }
    return val;
}
