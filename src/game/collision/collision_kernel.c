/* collision/collision_kernel: 0x0019e6c0 to 0x0019f630. The grouping is well supported. */

#include "vector.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/vu-cross-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/collision/collision_kernel.h"

typedef float VectorView[4] __attribute__((aligned(16)));
typedef struct {
    unsigned char category;
    unsigned char shape;
    VectorView vertex[4];
} Polygon;

extern float collision_point_edge_side(const VectorView *origin, const VectorView *first, const VectorView *second, const VectorView *direction);

float angle_difference(float a, float b)
{
    float difference;
    if (a < 0.0f) a += 6.2831855f;
    if (b < 0.0f) b += 6.2831855f;
    difference = a - b;
    if (!(difference < 3.1415927f)) {
        difference -= 6.2831855f;
    } else if (!(difference > -3.1415927f)) {
        difference += 6.2831855f;
    }
    return difference;
}

int collision_line_intersect_plane(void *context, const Vector *plane, const Vector *origin,
                  Vector *direction, Vector *point)
{
    float dot = sh3_fpu_dot3(&plane->f.x, &origin->f.x);
    float numerator = -dot - plane->f.w;
    float denominator = sh3_fpu_dot3(&plane->f.x, &direction->f.x);
    if (denominator == 0.0f)
        return 0;
    sh3_vu_scale4(direction, direction, numerator / denominator);
    sh3_vu_add4(point, origin, direction);
    return 1;
}

int collision_point_in_polygon(const Polygon *poly, const VectorView *point, const VectorView *direction)
{
    VectorView normal;
    unsigned char shape;
    int count;
    sh3_vu_normalize3(&normal, direction);
    shape = poly->shape;
    count = shape + 3;
    if (shape == 1) {
        int i;
        int offset;
        if ((i = 0) < count) {
            offset = 0;
            do {
            const VectorView *first = (const VectorView *)((unsigned int)poly + offset) + 1;
            const VectorView *next = &poly->vertex[(i + 1) % 4];
            if (collision_point_edge_side(first, next, point, &normal) < 0.0f)
                return 0;
                ++i;
                offset += sizeof(VectorView);
            } while (i < count);
        }
    } else {
        if (collision_point_edge_side(&poly->vertex[0], &poly->vertex[1], point, &normal) < 0.0f)
            return 0;
        if (collision_point_edge_side(&poly->vertex[1], &poly->vertex[2], point, &normal) < 0.0f)
            return 0;
        if (collision_point_edge_side(&poly->vertex[2], &poly->vertex[0], point, &normal) < 0.0f)
            return 0;
    }
    return 1;
}

float collision_point_edge_side(const VectorView *origin, const VectorView *first,
                  const VectorView *second, const VectorView *direction)
{
    VectorView edge;
    VectorView cross;
    sh3_vu_sub4(&edge, first, origin);
    sh3_vu_normalize3(&edge, &edge);
    sh3_cross3(&cross, direction, &edge);
    sh3_vu_sub4(&edge, second, origin);
    sh3_vu_normalize3(&edge, &edge);
    return sh3_fpu_dot3(edge, cross);
}
