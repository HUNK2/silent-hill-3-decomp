typedef struct {
    short mode;
    short mask;
    short enabled;
    unsigned short status;
    int handler_active;
    int handler;
} Config;

extern Config *sceGsGetGParam(void);
extern int GsPutIMR(unsigned);
extern int DisableIntc(int);
extern int RemoveIntcHandler(int, int);
extern void SetGsCrt(int, int, int);

void sceGsResetGraph(short command, short mode, short mask, short enable)
{
    Config *config;

    switch (command) {
    case 0:
        config = sceGsGetGParam();
        *(volatile unsigned long long *)0x12001000 = 0x200;
        config->mode = mode;
        config->mask = mask;
        config->status = (*(volatile unsigned long long *)0x12001000 >> 16) & 0xff;
        GsPutIMR(0xff00);
        config->enabled = enable != 0;
        if (config->handler_active) {
            DisableIntc(2);
            RemoveIntcHandler(2, config->handler);
            config->handler_active = 0;
            config->handler = 0;
        }
        SetGsCrt(mode & 1, mask & 255, enable & 1);
        break;
    case 1:
        *(volatile unsigned long long *)0x12001000 = 0x100;
        break;
    case 5:
        config = sceGsGetGParam();
        config->enabled = enable != 0;
        config->mode = mode;
        config->mask = mask;
        config->status = (*(volatile unsigned long long *)0x12001000 >> 16) & 0xff;
        SetGsCrt(mode & 1, mask & 255, enable & 1);
        break;
    }
}


