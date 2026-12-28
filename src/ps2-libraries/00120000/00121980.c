typedef struct { float axis[4]; } Vector;

/* Both vectors are aligned and the w lane is preserved. */
void sceVu0ScaleVectorXYZ(Vector *result, const Vector *vector, float factor)
{
    sh3_gvec_scale3(result, vector, factor);
}
