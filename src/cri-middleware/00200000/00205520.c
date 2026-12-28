typedef struct { signed char active; unsigned char fields[0x43]; } Slot;
extern Slot D_00378e90[8];
extern int D_00378e8c;
extern void dtx_destroy(Slot *);

void dtx_finish(void)
{
    Slot *slot;
    int index;
    if (--D_00378e8c == 0) {
        int active = 1;
        index = 7;
        slot = D_00378e90;
        do {
            if (slot->active == active)
                dtx_destroy(slot);
            --index;
            ++slot;
        } while (index >= 0);
    }
}

