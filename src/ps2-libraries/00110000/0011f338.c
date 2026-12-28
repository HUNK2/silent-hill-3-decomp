/* Clear the active count and initialize each enabled table entry. */
typedef struct { int enabled; char reserved[0x32c]; } Entry;
extern int D_0034d0d0;
extern Entry D_003cff40[16];
extern int scePad2DeleteSocket(int);

int scePad2End(void)
{
    int i = 0;
    Entry *entry = D_003cff40;
    D_0034d0d0 = 0;
    do {
        if (entry->enabled != 0) {
            int result = scePad2DeleteSocket(i);
            if (result < 0)
                return result;
        }
        ++i;
        ++entry;
    } while (i < 16);
    return 1;
}
