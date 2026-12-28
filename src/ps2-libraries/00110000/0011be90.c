typedef struct {
    unsigned char reserved0[0x70];
    int synthesize;
    long long factor;
    int clock;
    long long interval;
    int phase;
    unsigned char reserved1[0x5c];
    long long override_time;
    int override_mode;
} Timing;

typedef struct {
    unsigned char reserved0[0x18];
    long long timestamp;
    long long auxiliary;
    int reserved1;
    int field_2c;
    int field_30;
    int field_34;
    int field_38;
    int field_3c;
    int field_40;
} Header;

extern long long multiply_int64(long long, long long);

/* Recover a missing timestamp and assemble the packet flags. */
void mpeg_set_output_time_stamp(Timing *timing, const Header *header, long long *timestamp,
                  long long *auxiliary, unsigned long long *packed)
{
    if (timing->synthesize) {
        long long saved = header->timestamp;
        if (saved < 0) {
            int clock = timing->clock;
            if (clock >= 0) {
                int interval = (int)timing->interval;
                long long odd = interval & 1;
                long long product = multiply_int64(odd, timing->factor & 1);
                int phase = timing->phase;
                int rounding = (int)multiply_int64(product, phase & 1);
                int increment = (int)(multiply_int64(timing->factor, interval) >> 1);
                *timestamp = clock + (increment + rounding);
                if (multiply_int64(odd, timing->factor & 1))
                    timing->phase = phase + 1;
            } else {
                *timestamp = saved;
            }
        } else {
            *timestamp = saved;
        }
    } else {
        *timestamp = header->timestamp;
    }
    if (timing->override_mode == 2 && timing->override_time >= 0) {
        *timestamp = timing->override_time;
        timing->override_mode = 0;
        timing->override_time = -1;
    }
    {
        unsigned long long mode, kind, flags;

        mode = ((unsigned long long)header->field_40 << 5) | ((unsigned long long)header->field_3c << 6);
        kind = ((unsigned long long)header->field_34 << 8) | ((unsigned long long)header->field_2c);
        *auxiliary = header->auxiliary;
        flags = ((unsigned long long)header->field_38 << 7) | ((unsigned long long)header->field_30 << 3);
        *packed = kind | mode | flags;
    }
}
