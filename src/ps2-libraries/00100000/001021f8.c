/* Append a character to the diagnostic line buffer and flush full lines. */
extern char D_003c9880[128];
extern int D_00349508;
extern void kputs(const char *);

void deci2_buffer_put_char(int character)
{
    int position = D_00349508;
    if (position >= 126) {
        D_00349508 = 0;
        D_003c9880[127] = '\0';
        kputs(D_003c9880);
        position = D_00349508;
    }
    if (character == '\n') {
        D_00349508 = 0;
        D_003c9880[position] = character;
        D_003c9880[position + 1] = '\0';
        kputs(D_003c9880);
    } else {
        D_00349508 = position + 1;
        D_003c9880[position] = character;
    }
}
