/* AIFF header reader. Assumes a complete, well-formed input allocation.
   Repeated recognized chunks advance over the header only. */
typedef unsigned char Byte;

static inline int readWord(const Byte *data)
{
    return data[0] | (data[1] << 8) | (data[2] << 16) | (data[3] << 24);
}

static inline unsigned short readHalf(const Byte *data)
{
    return data[0] | (data[1] << 8);
}

static inline int swapWord(int value)
{
    return ((value >> 24) & 0xff) | ((value >> 8) & 0xff00)
        | ((value << 8) & 0xff0000) | ((value << 24) & 0xff000000);
}

static inline unsigned short swapHalf(unsigned short value)
{
    return (value >> 8) | ((value << 8) & ~255);
}

const Byte *adxb_find_aiff_data(const Byte *input, int *rate, int *channels, int *bits,
    int *samples)
{
    int tag;
    int size;
    int type;
    int foundCommon;
    int foundSound;
    const Byte *result;
    const Byte *end;

    tag = readWord(input);
    input += 4;
    size = readWord(input);
    input += 4;
    size = swapWord(size);
    type = readWord(input);
    input += 4;
    result = 0;
    foundSound = 0;
    foundCommon = 0;
    if (tag != 0x4d524f46) {
        return 0;
    }
    if (type != 0x46464941) {
        return 0;
    }
    end = input + size - 4;
    while (input < end) {
        tag = readWord(input);
        input += 4;
        size = readWord(input);
        input += 4;
        size = swapWord(size);
        switch (tag) {
        case 0x4d4d4f43:
            if (!foundCommon) {
                unsigned int exponent;
                int mantissa;
                int value;
                unsigned short half;

                if (size < 18) {
                    return 0;
                }
                half = readHalf(input);
                input += 2;
                *channels = (half >> 8) | ((half << 8) & 0xff00);
                value = readWord(input);
                input += 4;
                *samples = ((unsigned int)value >> 24) | (value << 24)
                    | (((value << 8) & 0xff0000) | ((value >> 8) & 0xff00));
                half = readHalf(input);
                input += 2;
                *bits = (half >> 8) | ((half << 8) & 0xff00);
                exponent = swapHalf(readHalf(input));
                input += 2;
                mantissa = swapHalf(readHalf(input));
                input += 8;
                *rate = mantissa >> (0x400e - exponent);
                foundCommon = 1;
                if (foundSound) {
                    return result;
                }
            }
            break;
        case 0x444e5353:
            if (!foundSound) {
                unsigned int offset;

                offset = input[0] | (input[1] << 8) | (input[2] << 16)
                    | (input[3] << 24);
                input += 4;
                offset = (offset >> 24) | ((offset >> 8) & 0xff00)
                    | ((offset << 8) & 0xff0000) | (offset << 24);
                result = input + offset;
                foundSound = 1;
                if (foundCommon) {
                    return result;
                }
            }
            break;
        default:
            input += (size + 1) & ~1;
            break;
        }
    }
    return result;
}
