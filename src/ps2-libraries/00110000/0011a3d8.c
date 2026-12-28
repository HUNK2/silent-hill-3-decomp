/* Interpret the position in paired units when the caller requests it. */
int mpeg_apply_motion_delta(int *position, int shift, int direction, int delta, int paired)
{
    int limit = 16 << shift;
    int value = *position;
    int result;
    if (paired)
        value >>= 1;
    if (direction > 0) {
        value += 1 + (((direction - 1) << shift) + delta);
        if (value >= limit)
            value -= limit * 2;
    } else if (direction < 0) {
        value -= 1 + (((~direction) << shift) + delta);
        if (value < -limit)
            value += limit * 2;
    }
    result = value * 2;
    if (!paired)
        result = value;
    *position = result;
    return result;
}

