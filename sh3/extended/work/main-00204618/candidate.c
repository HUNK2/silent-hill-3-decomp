/* Mode and result meanings are provisional. */
extern signed char D_003785f9;
extern int FUN_00204538(void);
extern int FUN_00204578(void);
int FUN_00204618(void) {
    int mode = D_003785f9;
    if (mode == 1) {
        return FUN_00204538() << 1;
    }
    if (mode == 2) {
        return FUN_00204578();
    }
    return 0;
}
