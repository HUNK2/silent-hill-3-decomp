/* math/quaternion: 0x00329dc0 to 0x0032a160. The grouping is well supported. */

#include "vector.h"
#include "ps2-helpers/ee-magnitude-v1.h"
#include "ps2-helpers/vu-quaternion-v1.h"
#include "game/math/quaternion.h"

/* Writes the three basis columns and preserves the translation column. */

/* The vector helpers read a 16-byte vector at each supplied address. */

extern void sceVu0InterVector(Vector *, const Vector *, const Vector *, float);
extern void sceVu0ScaleVector(Vector *, const Vector *, float);
extern void sceVu0CopyVector(Vector *, const Vector *);
extern void math_quaternion_normalize(const Vector *, Vector *);
extern float math_quaternion_dot(const Vector *, const Vector *);

void math_quaternion_to_rotation_columns(Vector *out, const Vector *quaternion)
{
    sh3_quat_rotation(out, quaternion, 0);
}

/* Rotation matrix to quaternion. Matrix orientation provisional. */
void math_quaternion_from_matrix(float q[4], float m[4][4])
{
    float s, root;
    int i;

    s = m[0][0] + m[1][1];
    s = m[2][2] + s;
    s = 1.0f + s;
    if (s > 0.1f) {
        root = sh3_magnitude_sqrt(s);
        q[3] = root / 2.0f;
        s = 0.5f / root;
        q[0] = s * (m[1][2] - m[2][1]);
        q[1] = s * (m[2][0] - m[0][2]);
        q[2] = s * (m[0][1] - m[1][0]);
    } else {
        /* Use the largest diagonal element. */
        i = 0;
        if (m[0][0] < m[1][1])
            i = 1;
        if (m[i][i] < m[2][2])
            i = 2;
        switch (i) {
        case 0:
            s = sh3_magnitude_sqrt(m[0][0] - m[1][1] - m[2][2] + 1.0f);
            q[0] = s / 2.0f;
            if (s != 0.0f)
                s = 0.5f / s;
            q[1] = s * (m[0][1] + m[1][0]);
            q[2] = s * (m[2][0] + m[0][2]);
            q[3] = s * (m[1][2] - m[2][1]);
            break;
        case 1:
            s = sh3_magnitude_sqrt(m[1][1] - m[2][2] - m[0][0] + 1.0f);
            q[1] = s / 2.0f;
            if (s != 0.0f)
                s = 0.5f / s;
            q[0] = s * (m[0][1] + m[1][0]);
            q[2] = s * (m[1][2] + m[2][1]);
            q[3] = s * (m[2][0] - m[0][2]);
            break;
        case 2:
            s = sh3_magnitude_sqrt(m[2][2] - m[0][0] - m[1][1] + 1.0f);
            q[2] = s / 2.0f;
            if (s != 0.0f)
                s = 0.5f / s;
            q[0] = s * (m[2][0] + m[0][2]);
            q[1] = s * (m[1][2] + m[2][1]);
            q[3] = s * (m[0][1] - m[1][0]);
            break;
        }
    }
}

void math_quaternion_blend(Vector *out, const Vector *left, const Vector *right, float t)
{
    float dot;
    Vector adjusted;
    dot = math_quaternion_dot(left, right);
    if (dot < 0.0f) {
        sceVu0ScaleVector(&adjusted, right, -1.0f);
    } else {
        sceVu0CopyVector(&adjusted, right);
    }
    sceVu0InterVector(out, &adjusted, left, t);
    math_quaternion_normalize(out, out);
}
