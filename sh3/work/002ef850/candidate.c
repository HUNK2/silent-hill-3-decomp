/* Provisional menu state and callback types. */
extern struct {
    signed char active, state, editing, timer, key;
    signed char options[3], x, y, values[23], level, selection, mode, brightness;
    signed char work[19];
    unsigned flags;
} D_01f69f80;
extern void FUN_002f17c0(int, int, int, int);
extern int FUN_002f1d50(int);
extern void FUN_0015dc20(int, float, float);
extern void FUN_001de5b0(void (*)(void *), void *, int);
extern void FUN_0016f2d0(int, char *, int);
extern unsigned char FUN_0019a1c0(void);
extern void FUN_001cda10(int);
extern void FUN_002f2280(void *), FUN_002f2860(void *);
extern char D_003a2778[];
extern void FUN_0019b4b0(int);
extern struct {
    short x, y;
    signed char right, left;
} D_01f69f70;

void FUN_002ef850(void)
{
    if (D_01f69f80.active == 4) {
        if (!D_01f69f80.editing) {
            FUN_002f17c0(65, 4, 5, 1);
            if (D_01f69f80.key == 1) {
                FUN_0015dc20(10002, 1.0f, 0.0f);
                D_01f69f80.timer = 1;
            }
        } else {
            if (D_01f69f80.key == 2) {
                D_01f69f80.timer = 0;
                if (D_01f69f80.brightness == FUN_0019a1c0()) D_01f69f80.flags &= ~16;
                else D_01f69f80.flags |= 16;
            }
            if (D_01f69f80.key == 5 && D_01f69f80.brightness < 7) {
                FUN_0015dc20(10004, 1.0f, 0.62831855f);
                ++D_01f69f80.brightness;
                FUN_001cda10(D_01f69f80.brightness);
            }
            if (D_01f69f80.key == 6 && 0 < D_01f69f80.brightness) {
                FUN_0015dc20(10004, 1.0f, -0.62831855f);
                --D_01f69f80.brightness;
                FUN_001cda10(D_01f69f80.brightness);
            }
            FUN_001de5b0(FUN_002f2280, 0, 1);
            D_01f69f70.x = 67;
            D_01f69f70.y = -1136;
            D_01f69f70.right = D_01f69f80.brightness != 7;
            D_01f69f70.left = D_01f69f80.brightness != 0;
            FUN_001de5b0(FUN_002f2860, &D_01f69f70, 1);
            FUN_002f17c0(66, 4, 5, 1);
            FUN_0016f2d0(0, D_003a2778, D_01f69f80.brightness);
            FUN_002f17c0(67, 4, 2, 1);
            FUN_0019b4b0(3);
        }
    }
    FUN_002f17c0(64, 4, 2, FUN_002f1d50(4));
}
