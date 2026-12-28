#ifndef SH3_HIT_H
#define SH3_HIT_H

#include "vector.h"

/* What a collision query found. kind is 0 when nothing was hit. */
typedef struct Hit {
    int kind;
    int unk04[3];
    Vector point;
    Vector normal;
    void *surface;
    int unk34[3];
} Hit;

#endif
