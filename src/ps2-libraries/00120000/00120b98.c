/* The other clock bytes are preserved through the conversion helpers. */
typedef struct {
    unsigned char reserved[2];
    unsigned char seconds;
} Clock;

extern void scf_clock_from_bcd(Clock *);
extern void scf_clock_next_hour(Clock *);
extern void scf_clock_previous_hour(Clock *);
extern void scf_clock_to_bcd(Clock *);

void scf_clock_add_minutes(Clock *clock, int offset)
{
    int seconds;
    scf_clock_from_bcd(clock);
    seconds = clock->seconds + offset;
    if (seconds >= 0) {
        while (seconds > 60) {
            seconds -= 60;
            scf_clock_next_hour(clock);
        }
        clock->seconds = seconds;
    } else {
        while (seconds < 0) {
            seconds += 60;
            scf_clock_previous_hour(clock);
        }
        clock->seconds = seconds;
    }
    scf_clock_to_bcd(clock);
}

