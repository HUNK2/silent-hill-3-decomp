/* Table entries are 0x330 bytes; field meanings are provisional. */
extern int D_0034d0d0;
extern unsigned char D_003cff40[];
int scePad2Init(void)
{
    int p, end;
    D_0034d0d0 = 1;
    p = (int)D_003cff40;
    end = p + 0x3300;
    do {
        *(int *)(p + 0) = 0;
        *(int *)(p + 4) = 0;
        *(int *)(p + 8) = 0;
        p += 0x330;
    } while (p < end);
    return 1;
}
