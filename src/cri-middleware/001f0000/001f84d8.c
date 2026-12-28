typedef struct {
    unsigned char channel, type;
    unsigned short generation;
    int first, second, third;
} Command;

extern Command D_0036ce28[16];
extern unsigned short D_0036cf28[];
extern int D_0036cf48;

void adxf_log_command(int channel, int type, int first, int second, int third)
{
    Command *command;

    D_0036cf48 %= 16;
    command = &D_0036ce28[D_0036cf48];
    if (type == 0)
        D_0036cf28[channel]++;
    command->channel = channel;
    command->type = type;
    command->generation = D_0036cf28[channel];
    command->first = first;
    command->second = second;
    command->third = third;
    D_0036cf48++;
}
