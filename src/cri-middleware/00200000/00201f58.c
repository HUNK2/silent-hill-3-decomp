typedef struct { int reserved, active; } Slot;
extern Slot D_01f1dee0[40];

Slot *cvfs_alloc_handle(void)
{
    int i;
    for (i = 0; i < 40; ++i)
        if (!D_01f1dee0[i].active)
            break;
    if (i == 40)
        return 0;
    return &D_01f1dee0[i];
}
