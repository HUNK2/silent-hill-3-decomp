typedef union { float f[4]; int i[4]; } Vector;

void sceVu0RotTransPers(Vector *out, const Vector *matrix, const Vector *src,
                  int integer_depth)
{
    sh3_gproject_load(matrix);
    sh3_gproject_point(out, src, integer_depth);
}
