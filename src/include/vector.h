#ifndef SH3_VECTOR_H
#define SH3_VECTOR_H

/* Four floats that the vector unit also handles as one 128-bit value. */
typedef __int128 Quad;
typedef union Vector {
    float v[4];
    __int128 quad;
    struct { float x, y, z, w; } f;
} Vector;
typedef struct Matrix {
    Vector row[4];
} Matrix;

/* The same numbers where the code only needs floats (no 16-byte alignment). */
typedef struct Vec3 {
    float x, y, z;
} Vec3;
typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

/* One 32-bit value read as a float or as raw bits. */
typedef union FloatBits {
    float f;
    unsigned int bits;
} FloatBits;

#endif
