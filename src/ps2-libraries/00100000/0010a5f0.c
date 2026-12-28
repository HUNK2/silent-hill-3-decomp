/* A completion packet contains two optional byte ranges. */
typedef struct {
    int first_length;
    int second_length;
    unsigned char *first_destination;
    unsigned char *second_destination;
    unsigned char first[64];
    unsigned char second[1];
} Completion;

extern int D_0034ac54;
extern void scecd_on_command_end(const int *);

void scecd_on_read_end(Completion *cached)
{
    Completion *packet = (Completion *)((unsigned)cached | 0x20000000u);
    int i;
    if (packet->first_length > 0) {
        unsigned char *out = packet->first_destination;
        for (i = 0; i < packet->first_length; ++i)
            out[i] = packet->first[i];
    }
    if (packet->second_length > 0) {
        unsigned char *out = packet->second_destination;
        for (i = 0; i < packet->second_length; ++i)
            out[i] = packet->second[i];
    }
    scecd_on_command_end(&D_0034ac54);
}
