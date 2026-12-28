/* math/plane_slice: 0x002b96a0 to 0x002b9910. The grouping is likely. */

#include "vector.h"
#include "game/math/plane_slice.h"

typedef struct { char unknown[0x20]; short state; char tail[14]; } Entry;
/* Layout inferred from this traversal and its neighbours. */
typedef struct Node {
    short links[3];
    char pad06[0xa];
    char data[0x10];
    short visited;
    char pad22[0xe];
} Node;
/* Intersect a segment with a plane. The near-endpoint fallback uses integer distances. */

extern int abs(int);
extern void sceVu0AddVector(Vector *, const Vector *, const Vector *);
extern void sceVu0CopyVector(Vector *, const Vector *);
extern void sceVu0ScaleVectorXYZ(Vector *, const Vector *, float);
extern void math_plane_slice_reset(Entry *entries, int count);
extern void math_plane_slice_walk(char (*output)[16], int *cursor, void *context, Node *graph, int id, int parent);

int
math_plane_slice_solid(char *arg0, int arg1, char *arg2, int arg3, char *arg4)
{
    int uStack_4;

    uStack_4 = 0;
    math_plane_slice_reset((Entry *)arg2,arg3);
    math_plane_slice_walk((char (*)[16])arg0,&uStack_4,(void *)arg4,(Node *)arg2,0,-1);
    return uStack_4;
}

void math_plane_slice_reset(Entry *entries, int count)
{
    int i;
    for (i = 0; i < count; ++i) entries[i].state = 0;
}

void math_plane_slice_walk(char (*output)[16], int *cursor, void *context, Node *graph,
                int id, int parent)
{
    int i, neighbor, index;

    graph[id].visited = 1;
    if (parent == -1) {
        index = 0;
    } else {
        /* A non-root node has an incoming link to its parent. */
        int j;
        for (j = 0; j < 3; j++) {
            if (graph[id].links[j] == parent) {
                index = j;
                break;
            }
        }
    }

    for (i = 0; i < 3; i++, index++) {
        if (index >= 3)
            index = 0;
        neighbor = graph[id].links[index];
        if (graph[neighbor].visited == 0) {
            if (math_plane_cut_edge((Vector *)(output[*cursor]), (const Vector *)context, (const Vector *)(graph[id].data),
                             (const Vector *)(graph[neighbor].data))) {
                (*cursor)++;
            } else {
                math_plane_slice_walk(output, cursor, context, graph, neighbor, id);
            }
        }
    }
}

int math_plane_cut_edge(Vector *out, const Vector *plane, const Vector *first, const Vector *second)
{
    int positiveSecond;
    int positiveFirst = 1;
    int i2, i1;
    float d1 = plane->f.w + (plane->f.x * first->f.x + plane->f.y * first->f.y + plane->f.z * first->f.z);
    float d2 = plane->f.w + (plane->f.x * second->f.x + plane->f.y * second->f.y + plane->f.z * second->f.z);
    int span, first_magnitude;
    if (d1 <= 0.0f)
        positiveFirst = 0;
    positiveSecond = 1;
    if (d2 <= 0.0f)
        positiveSecond = 0;
    if (!(positiveFirst ^ positiveSecond))
        return 0;

    i1 = (int)d1;
    first_magnitude = abs(i1);
    i2 = (int)d2;
    span = first_magnitude + abs(i2);
    if ((float)span < 0.04999999701976776f) {
        int firstDistance = abs(i1);
        if (firstDistance < abs(i2))
            sceVu0CopyVector(out, first);
        else
            sceVu0CopyVector(out, second);
        return 1;
    } else {
        Vector a, b;
        float t = d1 / (d1 - d2);
        sceVu0ScaleVectorXYZ(&a, first, 1.0f - t);
        sceVu0ScaleVectorXYZ(&b, second, t);
        sceVu0AddVector(out, &a, &b);
        out->f.w = 1.0f;
        return 1;
    }
}
