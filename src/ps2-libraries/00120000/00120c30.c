/* The request destination and timing conversion units are provisional. */
typedef struct Destination Destination;
extern int sceScfGetTimeZone(void);
extern int sceScfGetSummerTime(void);
extern void scf_clock_add_minutes(Destination *, int);

void sceScfGetLocalTimefromRTC(Destination *destination)
{
    int timing = sceScfGetTimeZone();
    int adjustment = sceScfGetSummerTime() * 60 - 540;
    scf_clock_add_minutes(destination, timing + adjustment);
}
