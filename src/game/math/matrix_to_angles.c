/* math/matrix_to_angles: 0x002a9770 to 0x002a9870. The grouping is well supported. */

#include "game/math/matrix_to_angles.h"

extern int float_to_double(float);
extern float double_to_float(int);
extern int asin(int);
extern float math_atan2_xy(float, float);

int math_matrix_to_angles(float *matrix, float *angles)
{
    float pitch = double_to_float(asin(float_to_double(matrix[9])));
    angles[1] = pitch;
    if (pitch < 1.5707964f) {
        if (!(pitch <= -1.5707964f)) {
            angles[0] = math_atan2_xy(matrix[5], -matrix[1]);
            angles[2] = math_atan2_xy(matrix[10], -matrix[8]);
            return 1;
        } else {
            float angle = math_atan2_xy(matrix[0], matrix[2]);
            angles[2] = 0.0f;
            angles[0] = angles[2] - angle;
            return 0;
        }
    } else {
        float angle = math_atan2_xy(matrix[0], matrix[2]);
        angles[2] = 0.0f;
        angles[0] = angle - angles[2];
        return 0;
    }
}

int math_matrix_to_angles_negated(float *matrix, float *out)
{
    float angles[4];
    int result = math_matrix_to_angles(matrix, angles);
    out[0] = -angles[1];
    out[1] = -angles[2];
    out[2] = -angles[0];
    return result;
}
