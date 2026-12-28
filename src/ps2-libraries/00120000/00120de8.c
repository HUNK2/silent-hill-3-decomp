typedef union { float component[4]; __int128 packed; } Vector;
typedef struct { Vector row[4]; } Matrix;

void sceVu0ApplyMatrix(Vector *dst, const Matrix *matrix, const Vector *vector)
{
    sh3_geo_transform_rows(dst, matrix, vector);
}
