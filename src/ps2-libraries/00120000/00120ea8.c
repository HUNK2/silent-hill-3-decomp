/* Normalize a 16-byte-aligned XYZ direction and clear its output W. */
typedef union { __int128 alignment; float axis[4]; } Vector;

void sceVu0Normalize(Vector *out, const Vector *direction)
{
    sh3_sqrt_normalize(out, direction, 0);
}
