typedef float Vector[4];

void sceVu0InterVector(Vector *dst, const Vector *to, const Vector *from, float t)
{
    sh3_gvec_mix4(dst, to, from, t);
}
