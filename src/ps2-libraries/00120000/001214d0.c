/* The transform and vectors must be aligned to 16 bytes for the VU callees. */
typedef struct { float axis[4]; } Vector;
typedef struct { Vector row[4]; } Matrix;
extern void sceVu0ScaleVector(Vector *, const Vector *, float);
extern void sceVu0Normalize(Vector *, const Vector *);
extern void sceVu0TransposeMatrix(Matrix *, const Matrix *);

void sceVu0NormalLightMatrix(Matrix *out, const Vector *x, const Vector *y, const Vector *z)
{
    Vector direction;
    float scale = -1.0f;
    float zero, one;
    sceVu0ScaleVector(&direction, x, scale);
    sceVu0Normalize(&out->row[0], &direction);
    sceVu0ScaleVector(&direction, y, scale);
    sceVu0Normalize(&out->row[1], &direction);
    sceVu0ScaleVector(&direction, z, scale);
    sceVu0Normalize(&out->row[2], &direction);
    zero = 0.0f;
    one = 1.0f;
    out->row[3].axis[2] = zero;
    out->row[3].axis[3] = one;
    out->row[3].axis[1] = zero;
    out->row[3].axis[0] = zero;
    sceVu0TransposeMatrix(out, out);
}
