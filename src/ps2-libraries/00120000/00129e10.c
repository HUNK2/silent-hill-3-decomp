/* fdlibm __kernel_cosf: cosine on [-pi/4, pi/4], y is the tail of x. */
typedef union {
    float value;
    int word;
} FloatWord;

float __kernel_cosf(float x, float y)
{
    const float
        one = 1.0f,
        C1 = 0x1.555554p-5f,
        C2 = -0x1.6c16c0p-10f,
        C3 = 0x1.a01a00p-16f,
        C4 = -0x1.27e4f6p-22f,
        C5 = 0x1.1ee9eap-29f,
        C6 = -0x1.8fae9cp-37f;
    float a, hz, z, r, qx;
    int ix;

    do {
        FloatWord u;
        u.value = x;
        ix = u.word;
    } while (0);
    ix &= 0x7fffffff;
    if (ix < 0x32000000) {
        if (((int)x) == 0)
            return one;
    }
    z = x * x;
    r = z * (C1 + z * (C2 + z * (C3 + z * (C4 + z * (C5 + z * C6)))));
    if (ix < 0x3e99999a)
        return one - (0.5f * z - (z * r - x * y));
    if (ix > 0x3f480000) {
        qx = 0.28125f;
    } else {
        do {
            FloatWord u;
            u.word = ix - 0x01000000;
            qx = u.value;
        } while (0);
    }
    hz = 0.5f * z - qx;
    a = one - qx;
    return a - (hz - (z * r - x * y));
}
