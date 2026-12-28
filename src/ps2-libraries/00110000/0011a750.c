/* Writes the hardware register, then records an indexed table value; field meaning is provisional. */
typedef struct { char pad[0x818]; int value; } State;
extern int D_0034cf20[];
void mpeg_ipu_send_command(State *p, unsigned int word)
{
    *(volatile unsigned int *)0x10002000 = word;
    p->value = D_0034cf20[word >> 28];
}
