typedef struct { int flag, span, row, col; } Slot;
int pad_build_button_layout(unsigned char *bits, Slot *slots) {
    int bit = 0, row = 0, i, col = 0;
    for (i = 0; i < 40; i++) {
        if ((*bits >> bit) & 1) {
            slots->flag = 1;
            slots->row = row;
            slots->col = col;
            if ((unsigned)(i - 16) < 16 || (unsigned)(i - 35) < 4) {
                slots->span = 8;
                row++;
            } else {
                slots->span = 1;
                col++;
                if ((col & 7) == 0) {
                    row++;
                    col = 0;
                }
            }
        } else {
            slots->flag = 0;
            slots->row = 0;
            slots->col = 0;
        }
        bit++;
        if ((bit & 7) == 0) {
            bits++;
            bit = 0;
        }
        slots++;
    }
    return 1;
}
