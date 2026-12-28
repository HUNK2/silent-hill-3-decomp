/* The accepted sample rate is stored at offset 0x28. */
typedef struct {
    unsigned char reserved[40];
    int frequency;
} AudioRequest;

extern const char D_003c3b08[];
extern void debug_printf(const char *, ...);

void ps2rna_set_sfreq(AudioRequest *request, int frequency)
{
    if (48000 % frequency != 0) {
        debug_printf(D_003c3b08, frequency);
        for (;;) {
        }
    }
    if (frequency != 48000 && ((48000 / frequency) & 1) != 0) {
        debug_printf(D_003c3b08, frequency);
        for (;;) {
        }
    }
    request->frequency = frequency;
}
