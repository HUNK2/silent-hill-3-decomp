typedef struct {
    unsigned kind;
    unsigned sign;
    int exponent;
    unsigned significand;
} Unpacked;

float softfloat_pack_float(const Unpacked *number)
{
    union {
        float value;
        struct {
            unsigned fraction : 23;
            unsigned exponent : 8;
            unsigned sign : 1;
        } parts;
    } packed;
    unsigned exponent = 0;
    unsigned fraction = number->significand;
    unsigned sign = number->sign;

    if ((number->kind ^ 2) == 0) {
        fraction = 0;
    } else if (fraction != 0) {
        int power = number->exponent;

        if (power < -126) {
            fraction = 0;
        } else if (power > 128 || (power == 128 && (int)fraction < 0)) {
            exponent = 255;
            fraction = 0;
        } else {
            exponent = power + 127;
            fraction >>= 7;
        }
    }

    packed.parts.fraction = fraction;
    packed.parts.exponent = exponent;
    packed.parts.sign = sign;
    return packed.value;
}









