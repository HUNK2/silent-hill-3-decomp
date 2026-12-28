/* Matrices and vectors follow the VU library's 16-byte row layout. */
typedef struct { float v[4]; } Vector;
typedef struct { Vector row[4]; } Matrix;

extern void sceVu0UnitMatrix(Matrix *);
extern void sceVu0OuterProduct(Vector *, const Vector *, const Vector *);
extern void sceVu0Normalize(Vector *, const Vector *);
extern void sceVu0TransMatrix(Matrix *, const Matrix *, const Vector *);
extern void sceVu0InversMatrix(Matrix *, const Matrix *);

void candidate(Matrix *out, const Vector *position, const Vector *direction, const Vector *up)
{
    Matrix basis;
    Vector cross;

    sceVu0UnitMatrix(&basis);
    sceVu0OuterProduct(&cross, up, direction);
    sceVu0Normalize(&basis.row[0], &cross);
    sceVu0Normalize(&basis.row[2], direction);
    sceVu0OuterProduct(&basis.row[1], &basis.row[2], &basis.row[0]);
    sceVu0TransMatrix(&basis, &basis, position);
    sceVu0InversMatrix(out, &basis);
}
